/* SPDX-License-Identifier: MIT */
#define DT_DRV_COMPAT mix_behavior_battery_check

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>

#if !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
#include <zephyr/drivers/gpio.h>
#include <zmk/battery.h>

BUILD_ASSERT(IS_ENABLED(CONFIG_ZMK_BATTERY_REPORTING), "MIX needs local battery samples");
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_NODELABEL(blue_led), gpios);

/* Both handlers run on the system workqueue. A new press restarts the sequence. */
static uint8_t remaining;
static bool rapid;
static bool lit;
static void tick(struct k_work *work);
static K_WORK_DELAYABLE_DEFINE(blink, tick);

static void tick(struct k_work *work) {
    if (!remaining && !lit) {
        return;
    }
    lit = !lit;
    gpio_pin_set_dt(&led, lit);
    if (lit) {
        remaining--;
    }
    if (lit || remaining) {
        k_work_reschedule(&blink, K_MSEC(rapid ? 100 : (lit ? 200 : 300)));
    }
}

static void start(struct k_work *work) {
    uint8_t percent = zmk_battery_state_of_charge();
    bool restart = lit;
    k_work_cancel_delayable(&blink);
    gpio_pin_set_dt(&led, 0);
    lit = false;
    rapid = percent <= 10;
    remaining = rapid ? 15 : DIV_ROUND_UP(percent, 20);
    k_work_reschedule(&blink, restart ? K_MSEC(300) : K_NO_WAIT);
}

static K_WORK_DEFINE(request, start);

static int led_init(const struct device *dev) {
    if (!gpio_is_ready_dt(&led)) {
        return -ENODEV;
    }
    return gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
}
#define BATCHECK_INIT led_init
#else
#define BATCHECK_INIT NULL
#endif

static int pressed(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
#if !IS_ENABLED(CONFIG_ZMK_SPLIT_ROLE_CENTRAL)
    k_work_submit(&request);
#endif
    return ZMK_BEHAVIOR_OPAQUE;
}

static int released(struct zmk_behavior_binding *binding, struct zmk_behavior_binding_event event) {
    return ZMK_BEHAVIOR_OPAQUE;
}

static const struct behavior_driver_api api = {
    .locality = BEHAVIOR_LOCALITY_GLOBAL,
    .binding_pressed = pressed,
    .binding_released = released,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

BEHAVIOR_DT_INST_DEFINE(0, BATCHECK_INIT, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &api);
