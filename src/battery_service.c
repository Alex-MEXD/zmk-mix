// SPDX-License-Identifier: MIT
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/sys/byteorder.h>
#include "mix_battery.h"

/* Read the last ZMK sample, without starting a second ADC conversion. */
static ssize_t sample_read(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                           void *buf, uint16_t len, uint16_t offset) {
    const struct device *dev = DEVICE_DT_GET(DT_CHOSEN(zmk_battery));
    struct sensor_value voltage, charge;
    if (!device_is_ready(dev) ||
        sensor_channel_get(dev, SENSOR_CHAN_GAUGE_VOLTAGE, &voltage) ||
        sensor_channel_get(dev, SENSOR_CHAN_GAUGE_STATE_OF_CHARGE, &charge)) {
        return BT_GATT_ERR(BT_ATT_ERR_UNLIKELY);
    }
    int mv = voltage.val1 * 1000 + voltage.val2 / 1000;
    uint8_t data[4] = {IS_ENABLED(CONFIG_SHIELD_MIX_LEFT) ? 'L' : 'R', 255, 0, 0};
    if (mv > 0 && mv <= UINT16_MAX && charge.val1 >= 0 && charge.val1 <= 100) {
        data[1] = charge.val1;
        sys_put_le16(mv, data + 2);
    }
    return bt_gatt_attr_read(conn, attr, buf, len, offset, data, sizeof(data));
}

BT_GATT_SERVICE_DEFINE(mix_battery_svc, BT_GATT_PRIMARY_SERVICE(MIX_SERVICE),
    BT_GATT_CHARACTERISTIC(MIX_SAMPLE, BT_GATT_CHRC_READ, BT_GATT_PERM_READ_ENCRYPT,
                           sample_read, NULL, NULL));
