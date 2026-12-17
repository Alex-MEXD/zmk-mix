// SPDX-License-Identifier: MIT
#include <zephyr/kernel.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/printk.h>
#include <zmk/split/bluetooth/uuid.h>
#include "mix_battery.h"

static const struct device *const port = DEVICE_DT_GET(DT_NODELABEL(mix_battery_uart));
static const struct bt_uuid *const sample_uuid = MIX_SAMPLE;

#include <zmk/events/battery_state_changed.h>
#include <zmk/events/position_state_changed.h>

/* v0.3 only links the event implementation when the central has a battery. */
#if !IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING)
ZMK_EVENT_IMPL(zmk_peripheral_battery_state_changed);
#endif
extern int peripheral_slot_index_for_conn(struct bt_conn *conn);
static atomic_t levels[2], sides[2];

static int observe(const zmk_event_t *event) {
    const struct zmk_peripheral_battery_state_changed *bat =
        as_zmk_peripheral_battery_state_changed(event);
    if (bat && bat->source < 2 && bat->state_of_charge <= 100) {
        atomic_set(&levels[bat->source], bat->state_of_charge + 1);
    }
    const struct zmk_position_state_changed *key = as_zmk_position_state_changed(event);
    if (key && key->source < 2 && key->position < 60 && key->state) {
        atomic_set(&sides[key->source], key->position % 12 < 6 ? 'L' : 'R');
    }
    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(mix_observer, observe);
ZMK_SUBSCRIPTION(mix_observer, zmk_peripheral_battery_state_changed);
ZMK_SUBSCRIPTION(mix_observer, zmk_position_state_changed);

/* Discover handles instead of running an ATT Read By Type for an optional
 * service. Keep per-connection request storage alive until completion. */
struct query {
    struct bt_gatt_discover_params discover;
    struct bt_gatt_read_params read;
    uint16_t bas, sample;
    char side;
    int pct, mv;
    atomic_t busy;
    struct k_sem done;
};
static struct query queries[CONFIG_BT_MAX_CONN];

static void finish(struct query *q) {
    k_sem_give(&q->done);
    atomic_clear(&q->busy);
}

static uint8_t receive(struct bt_conn *conn, uint8_t err, struct bt_gatt_read_params *params,
                       const void *data, uint16_t len) {
    struct query *q = CONTAINER_OF(params, struct query, read);
    const uint8_t *v = data;
    if (!err && v && q->sample && len == 4 && (v[0] == 'L' || v[0] == 'R')) {
        q->side = v[0];
        if (v[1] <= 100 && sys_get_le16(v + 2)) {
            q->pct = v[1];
            q->mv = sys_get_le16(v + 2);
        }
    } else if (!err && v && !q->sample && len == 1 && v[0] <= 100) {
        q->pct = v[0];
    }
    finish(q);
    return BT_GATT_ITER_STOP;
}

static uint8_t identify(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                        struct bt_gatt_discover_params *params) {
    struct query *q = CONTAINER_OF(params, struct query, discover);
    if (attr) {
        const struct bt_gatt_chrc *ch = attr->user_data;
        if (!bt_uuid_cmp(ch->uuid, BT_UUID_DECLARE_128(ZMK_SPLIT_BT_INPUT_EVENT_UUID))) {
            q->side = 'R';
        } else if (!bt_uuid_cmp(ch->uuid, sample_uuid)) {
            q->sample = ch->value_handle;
        } else if (!bt_uuid_cmp(ch->uuid, BT_UUID_BAS_BATTERY_LEVEL)) {
            q->bas = ch->value_handle;
        } else if (!q->side && !bt_uuid_cmp(ch->uuid,
                   BT_UUID_DECLARE_128(ZMK_SPLIT_BT_CHAR_POSITION_STATE_UUID))) {
            q->side = 'L';
        }
        return BT_GATT_ITER_CONTINUE;
    }
    uint16_t handle = q->sample ? q->sample : q->bas;
    q->read = (struct bt_gatt_read_params){
        .handle_count = 1, .single.handle = handle, .func = receive,
    };
    if (!handle || bt_gatt_read(conn, &q->read)) {
        finish(q);
    }
    return BT_GATT_ITER_STOP;
}
static bool connected(struct bt_conn *conn) {
    struct bt_conn_info info;
    return !bt_conn_get_info(conn, &info) && info.role == BT_CONN_ROLE_CENTRAL &&
           info.state == BT_CONN_STATE_CONNECTED;
}

struct peers {
    struct bt_conn *list[2];
    int count;
};

static void collect(struct bt_conn *conn, void *arg) {
    struct peers *peers = arg;
    if (peers->count < 2 && connected(conn)) {
        peers->list[peers->count++] = bt_conn_ref(conn);
    }
}

static void send_text(const char *s) {
    while (*s) {
        uart_poll_out(port, *s++);
    }
}

K_MSGQ_DEFINE(requests, 9, 1, 1);
K_MSGQ_DEFINE(replies, 80, 1, 1);

static void worker(void *a, void *b, void *c) {
    char token[9];
    while (true) {
        k_msgq_get(&requests, token, K_FOREVER);
        struct peers peers = {0};
        char line[80] = {0};
        int pos = snprintk(line, sizeof(line), "MIXBAT1 %s", token);
        bt_conn_foreach(BT_CONN_TYPE_LE, collect, &peers);
        for (int i = 0; i < peers.count; i++) {
            struct bt_conn *conn = peers.list[i];
            int slot = peripheral_slot_index_for_conn(conn);
            int pct = -1, mv = -1;
            char side = 0;
            struct query *q = &queries[bt_conn_index(conn)];
            if (slot >= 0 && slot < 2 && bt_conn_get_security(conn) >= BT_SECURITY_L2) {
                side = atomic_get(&sides[slot]);
                pct = atomic_get(&levels[slot]) - 1;
                if (atomic_cas(&q->busy, 0, 1)) {
                    k_sem_init(&q->done, 0, 1);
                    q->bas = q->sample = 0;
                    q->side = side;
                    q->pct = q->mv = -1;
                    q->discover = (struct bt_gatt_discover_params){
                        .start_handle = 1, .end_handle = 0xffff,
                        .type = BT_GATT_DISCOVER_CHARACTERISTIC, .func = identify,
                    };
                    if (bt_gatt_discover(conn, &q->discover)) {
                        atomic_clear(&q->busy);
                    } else if (!k_sem_take(&q->done, K_SECONDS(3))) {
                        side = q->side;
                        if (q->pct >= 0) {
                            pct = q->pct;
                            mv = q->mv;
                        }
                    }
                }
            }
            if (connected(conn)) {
                pos += snprintk(line + pos, sizeof(line) - pos, " %c,%d,%d",
                                side ? side : '?', pct, mv);
            }
            bt_conn_unref(conn);
        }
        k_msgq_put(&replies, line, K_NO_WAIT);
    }
}

K_THREAD_DEFINE(mix_query_thread, 4096, worker, NULL, NULL, NULL, 8, 0, 0);
/* Announce the port before the client writes anything. Only accept an
 * eight-digit request token. No settings or keyboard commands are supported. */
static void reader(void *a, void *b, void *c) {
    if (!device_is_ready(port)) {
        return;
    }
    char token[9] = {0};
    int used = 0;
    int64_t next = 0;
    for (;;) {
        k_sleep(K_MSEC(100));
        uint32_t dtr = 0;
        if (uart_line_ctrl_get(port, UART_LINE_CTRL_DTR, &dtr) || !dtr) {
            used = 0;
            next = 0;
            continue;
        }
        if (k_uptime_get() >= next) {
            send_text("MIXBAT1 READY\n");
            /* Passive fallback, independent of any active GATT request. */
            struct peers active = {0};
            bt_conn_foreach(BT_CONN_TYPE_LE, collect, &active);
            char status[64];
            int n = snprintk(status, sizeof(status), "MIXSTAT");
            for (int i = 0; i < active.count; i++) {
                int slot = peripheral_slot_index_for_conn(active.list[i]);
                if (slot >= 0 && slot < 2 && bt_conn_get_security(active.list[i]) >= BT_SECURITY_L2) {
                    int hand = atomic_get(&sides[slot]);
                    int pct = atomic_get(&levels[slot]) - 1;
                    n += snprintk(status + n, sizeof(status) - n, " %d,%c,%d", slot,
                                  hand ? hand : '?', pct);
                }
                bt_conn_unref(active.list[i]);
            }
            send_text(status);
            send_text("\n");
            next = k_uptime_get() + 750;
        }
        char line[80];
        if (!k_msgq_get(&replies, line, K_NO_WAIT)) {
            send_text(line);
            send_text("\n");
        }
        uint8_t ch;
        for (int i = 0; i < 32 && !uart_poll_in(port, &ch); i++) {
            if (ch == '\n' && used == 8) {
                k_msgq_put(&requests, token, K_NO_WAIT);
                used = 0;

                break;
            }
            if (ch >= '0' && ch <= '9' && used < 8) {
                token[used++] = ch;
            } else {
                used = 0;
            }
        }
    }
}

K_THREAD_DEFINE(mix_battery_thread, 2048, reader, NULL, NULL, NULL, 9,
                0, 0);
