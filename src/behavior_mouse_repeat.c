/* SPDX-License-Identifier: MIT */
#define DT_DRV_COMPAT mix_behavior_mouse_repeat
#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <drivers/behavior.h>
#include <zmk/behavior.h>
#include <dt-bindings/zmk/pointing.h>

#if DT_HAS_COMPAT_STATUS_OKAY(DT_DRV_COMPAT)
#define HALF_PERIOD (DT_INST_PROP(0, period_ms) / 2)
BUILD_ASSERT(HALF_PERIOD > 0);
K_MUTEX_DEFINE(repeat_lock);
static struct k_work_delayable repeat_work;
static bool active, down;
static int64_t next_edge;
static struct zmk_behavior_binding_event saved_event;

static int mouse_edge(bool pressed) {
    struct zmk_behavior_binding mouse = {
        .behavior_dev = DEVICE_DT_NAME(DT_NODELABEL(mkp)),
        .param1 = LCLK,
    };
    struct zmk_behavior_binding_event event = saved_event;
    event.timestamp = k_uptime_get();
    return zmk_behavior_invoke_binding(&mouse, event, pressed);
}

static void repeat_tick(struct k_work *work) {
    ARG_UNUSED(work);
    k_mutex_lock(&repeat_lock, K_FOREVER);
    if (active) {
        int64_t now = k_uptime_get();
        if (now >= next_edge) {
            if (mouse_edge(!down) >= 0) {
                down = !down;
            }
            next_edge = k_uptime_get() + HALF_PERIOD;
        }
        k_work_reschedule(&repeat_work, K_MSEC(MAX(1, next_edge - k_uptime_get())));
    }
    k_mutex_unlock(&repeat_lock);
}

static int repeat_press(struct zmk_behavior_binding *binding,
                        struct zmk_behavior_binding_event event) {
    if (binding->param1 != LCLK) {
        return -EINVAL;
    }
    k_mutex_lock(&repeat_lock, K_FOREVER);
    if (active) {
        k_mutex_unlock(&repeat_lock);
        return -EBUSY;
    }
    saved_event = event;
    int rc = mouse_edge(true);
    if (rc >= 0) {
        active = down = true;
        next_edge = k_uptime_get() + HALF_PERIOD;
        k_work_reschedule(&repeat_work, K_MSEC(HALF_PERIOD));
    }
    k_mutex_unlock(&repeat_lock);
    return rc;
}

static int repeat_release(struct zmk_behavior_binding *binding,
                          struct zmk_behavior_binding_event event) {
    ARG_UNUSED(binding);
    k_mutex_lock(&repeat_lock, K_FOREVER);
    int rc = 0;
    if (active && saved_event.position == event.position) {
        active = false;
        k_work_cancel_delayable(&repeat_work);
        if (down) {
            rc = mouse_edge(false);
        }
        down = false;
    }
    k_mutex_unlock(&repeat_lock);
    return rc;
}

static int repeat_init(const struct device *dev) {
    ARG_UNUSED(dev);
    k_work_init_delayable(&repeat_work, repeat_tick);
    return 0;
}

#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
static const struct behavior_parameter_value_metadata values[] = {
    {.display_name = "Left Click", .type = BEHAVIOR_PARAMETER_VALUE_TYPE_VALUE, .value = LCLK},
};
static const struct behavior_parameter_metadata_set sets[] = {{
    .param1_values = values, .param1_values_len = ARRAY_SIZE(values),
}};
static const struct behavior_parameter_metadata metadata = {
    .sets = sets, .sets_len = ARRAY_SIZE(sets),
};
#endif

static const struct behavior_driver_api api = {
    .binding_pressed = repeat_press,
    .binding_released = repeat_release,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .parameter_metadata = &metadata,
#endif
};

BEHAVIOR_DT_INST_DEFINE(0, repeat_init, NULL, NULL, NULL, POST_KERNEL,
                        CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &api);

/* ZMK v0.3 hold-tap derives the Studio fields from the two child behaviors.
 * Give the tap child no parameters. The core still passes a second cell
 * (zero or a legacy LCLK); never use it to choose a mouse button. */
#define MLR_LEFT DT_NODELABEL(mlr_left)
static int fixed_left_press(struct zmk_behavior_binding *binding,
                            struct zmk_behavior_binding_event event) {
    struct zmk_behavior_binding left = *binding;
    left.param1 = LCLK;
    return repeat_press(&left, event);
}

static const struct behavior_driver_api fixed_left_api = {
    .binding_pressed = fixed_left_press,
    .binding_released = repeat_release,
#if IS_ENABLED(CONFIG_ZMK_BEHAVIOR_METADATA)
    .get_parameter_metadata = zmk_behavior_get_empty_param_metadata,
#endif
};

/* Reuse the original repeat worker and expose this helper to hold-tap only.
 * No Studio local ID: keep the existing standalone Mouse Repeat unchanged. */
DEVICE_DT_DEFINE(MLR_LEFT, NULL, NULL, NULL, NULL, POST_KERNEL,
                 CONFIG_KERNEL_INIT_PRIORITY_DEFAULT, &fixed_left_api);
static const STRUCT_SECTION_ITERABLE(zmk_behavior_ref, mix_mlr_left_ref) =
    ZMK_BEHAVIOR_REF_INITIALIZER(MLR_LEFT, DEVICE_DT_GET(MLR_LEFT));
#endif
