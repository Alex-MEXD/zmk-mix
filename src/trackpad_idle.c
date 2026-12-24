// SPDX-License-Identifier: MIT
#include <zephyr/device.h>
#include <zephyr/init.h>
#include <zephyr/input/input.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zmk/activity.h>

/* Exported by geeksville/cirque-input-module. Sleep keeps touch sensing
 * enabled. The driver itself handles shutdown during ZMK deep sleep. */
extern int pinnacle_set_sleep(const struct device *dev, bool enabled);

#define PAD DEVICE_DT_GET(DT_NODELABEL(glidepoint))
#define IDLE_MS 300000U
static atomic_t last_input;
static bool sleeping;
static void update(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(timer, update);

/* Use the same system queue as the Pinnacle SPI worker. Only this handler
 * changes the chip mode. New input may queue a wake while SPI is busy. */
static void update(struct k_work *work) {
    if (zmk_activity_get_state() == ZMK_ACTIVITY_SLEEP) {
        return;
    }
    uint32_t elapsed = k_uptime_get_32() - (uint32_t)atomic_get(&last_input);
    bool idle = elapsed >= IDLE_MS;
    if (idle != sleeping) {
        if (pinnacle_set_sleep(PAD, idle) < 0) {
            k_work_schedule(&timer, K_SECONDS(1));
            return;
        }
        sleeping = idle;
    }
    if (!idle) {
        /* Do not replace a newer wake queued by the input thread. */
        k_work_schedule(&timer, K_MSEC(IDLE_MS - elapsed));
    }
}

static void pad_input(struct input_event *event) {
    if (event->sync) {
        atomic_set(&last_input, k_uptime_get_32());
        k_work_reschedule(&timer, K_NO_WAIT);
    }
}
INPUT_CALLBACK_DEFINE(PAD, pad_input);

static int start_timer(void) {
    if (!device_is_ready(PAD)) {
        return -ENODEV;
    }
    atomic_set(&last_input, k_uptime_get_32());
    k_work_reschedule(&timer, K_MSEC(IDLE_MS));
    return 0;
}
SYS_INIT(start_timer, APPLICATION, CONFIG_APPLICATION_INIT_PRIORITY);
