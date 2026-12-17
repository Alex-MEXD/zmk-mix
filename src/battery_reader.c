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

/* Exactly one outstanding request, owned by the dedicated reader thread.
 * The Bluetooth callbacks finish it before the storage can be reused. */
static K_SEM_DEFINE(done, 0, 1);
static struct bt_gatt_read_params read_req;
static struct bt_gatt_discover_params discovery;
static uint8_t value[4], size;
static char legacy_side;

static uint8_t receive(struct bt_conn *conn, uint8_t err, struct bt_gatt_read_params *params,
                       const void *data, uint16_t len) {
    if (!err && data && len <= sizeof(value)) {
        memcpy(value, data, len);
        size = len;
    }
    k_sem_give(&done);
    return BT_GATT_ITER_STOP;
}

static int read_uuid(struct bt_conn *conn, const struct bt_uuid *uuid) {
    read_req = (struct bt_gatt_read_params){
        .func = receive,
        .handle_count = 0,
        .by_uuid = {.start_handle = 1, .end_handle = 0xffff, .uuid = uuid},
    };
    size = 0;
    if (bt_gatt_read(conn, &read_req)) {
        return -1;
    }
    k_sem_take(&done, K_FOREVER);
    return size;
}

/* Old MIX firmware exposes the Cirque split input characteristic only on
 * the right. Never assume that BLE connection order determines handedness. */
static uint8_t identify(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                        struct bt_gatt_discover_params *params) {
    if (!attr) {
        k_sem_give(&done);
        return BT_GATT_ITER_STOP;
    }
    const struct bt_gatt_chrc *ch = attr->user_data;
    if (!bt_uuid_cmp(ch->uuid, BT_UUID_DECLARE_128(ZMK_SPLIT_BT_INPUT_EVENT_UUID))) {
        legacy_side = 'R';
    } else if (legacy_side == '?' &&
               !bt_uuid_cmp(ch->uuid, BT_UUID_DECLARE_128(ZMK_SPLIT_BT_CHAR_POSITION_STATE_UUID))) {
        legacy_side = 'L';
    }
    return BT_GATT_ITER_CONTINUE;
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

static void report(const char *token) {
    struct peers peers = {0};
    char line[80];
    int pos = snprintk(line, sizeof(line), "MIXBAT1 %s", token);
    bt_conn_foreach(BT_CONN_TYPE_LE, collect, &peers);
    for (int i = 0; i < peers.count; i++) {
        struct bt_conn *conn = peers.list[i];
        int pct = -1, mv = -1;
        char side = '?';
        if (bt_conn_get_security(conn) >= BT_SECURITY_L2) {
            if (read_uuid(conn, sample_uuid) == 4 && (value[0] == 'L' || value[0] == 'R')) {
                side = value[0];
                if (value[1] <= 100 && sys_get_le16(value + 2)) {
                    pct = value[1];
                    mv = sys_get_le16(value + 2);
                }
            } else if (read_uuid(conn, BT_UUID_BAS_BATTERY_LEVEL) == 1 && value[0] <= 100) {
                pct = value[0];
                legacy_side = '?';
                discovery = (struct bt_gatt_discover_params){
                    .start_handle = 1, .end_handle = 0xffff,
                    .type = BT_GATT_DISCOVER_CHARACTERISTIC, .func = identify,
                };
                if (!bt_gatt_discover(conn, &discovery)) {
                    k_sem_take(&done, K_FOREVER);
                    side = legacy_side;
                }
            }
        }
        if (connected(conn)) {
            pos += snprintk(line + pos, sizeof(line) - pos, " %c,%d,%d", side, pct, mv);
        }
        bt_conn_unref(conn);
    }
    send_text(line);
    send_text("\n");
}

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
            next = k_uptime_get() + 750;
        }
        uint8_t ch;
        for (int i = 0; i < 32 && !uart_poll_in(port, &ch); i++) {
            if (ch == '\n' && used == 8) {
                report(token);
                used = 0;
                k_sleep(K_SECONDS(1));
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

K_THREAD_DEFINE(mix_battery_thread, 2048, reader, NULL, NULL, NULL, K_LOWEST_APPLICATION_THREAD_PRIO,
                0, 0);
