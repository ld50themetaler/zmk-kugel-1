/*
 * Copyright (c) 2027 ld50themetaler
 *
 * SPDX-License-Identifier: MIT
 */

#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/util.h>

#if IS_ENABLED(CONFIG_ZMK_CUSTOM_SETTINGS)
#include <cormoran/zmk/custom_settings.h>
#include <zmk/event_manager.h>
#if IS_ENABLED(CONFIG_ZMK_STUDIO_RPC)
#include <zmk/studio/custom.h>
#endif

#include "paw3204_control.h"
#if IS_ENABLED(CONFIG_KUGEL_INDICATOR)
#include "kugel_indicator.h"
#endif

LOG_MODULE_REGISTER(kugel_dya_settings, CONFIG_ZMK_LOG_LEVEL);

static bool s_pushing_from_driver;

#if IS_ENABLED(CONFIG_ZMK_STUDIO_RPC)
static struct zmk_rpc_custom_subsystem_meta kugel_tb_custom_settings_meta = {
    ZMK_RPC_CUSTOM_SUBSYSTEM_UI_URLS(),
    .security = ZMK_STUDIO_RPC_HANDLER_UNSECURED,
};

static bool kugel_tb_handle_request(const zmk_custom_CallRequest *req, pb_callback_t *res) {
    ARG_UNUSED(req);
    ARG_UNUSED(res);
    return false;
}

ZMK_RPC_CUSTOM_SUBSYSTEM(kugel_tb, &kugel_tb_custom_settings_meta, kugel_tb_handle_request);
#endif /* IS_ENABLED(CONFIG_ZMK_STUDIO_RPC) */

/* 1. Pointer Speed (1..16, default 8) */
static const struct zmk_custom_setting_value speed_option_values[] = {
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 1},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 2},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 3},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 4},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 5},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 6},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 7},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 8},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 9},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 10},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 11},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 12},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 13},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 14},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 15},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 16},
};

static const char *const speed_option_labels[] = {
    "1 (2.50x)", "2 (2.25x)", "3 (2.00x)", "4 (1.75x)",
    "5 (1.50x)", "6 (1.25x)", "7 (1.125x)", "8 (1.00x Default)",
    "9 (0.875x)", "10 (0.75x)", "11 (0.625x)", "12 (0.50x)",
    "13 (0.375x)", "14 (0.31x)", "15 (0.25x)", "16 (0.19x)",
};

#define SPEED_OPTIONS_CONSTRAINT                                                                   \
    {                                                                                              \
        .type = ZMK_CUSTOM_SETTING_CONSTRAINT_OPTIONS,                                             \
        .options = {                                                                               \
            .values = speed_option_values,                                                         \
            .labels = speed_option_labels,                                                         \
            .count = ARRAY_SIZE(speed_option_values),                                              \
        },                                                                                         \
    }

ZMK_CUSTOM_SETTING_DEFINE(kugel_speed_setting, "kugel_tb", "speed",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32,
                          ZMK_CUSTOM_SETTING_VALUE_INT32(8),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          SPEED_OPTIONS_CONSTRAINT);

/* 2. Scroll Sensitivity (1..6, default 3) */
static const struct zmk_custom_setting_value scroll_option_values[] = {
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 1},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 2},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 3},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 4},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 5},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 6},
};

static const char *const scroll_option_labels[] = {
    "1 (Slow / div36)", "2 (div28)", "3 (Normal / div20)",
    "4 (div15)", "5 (div10)", "6 (Fast / div6)",
};

#define SCROLL_OPTIONS_CONSTRAINT                                                                  \
    {                                                                                              \
        .type = ZMK_CUSTOM_SETTING_CONSTRAINT_OPTIONS,                                             \
        .options = {                                                                               \
            .values = scroll_option_values,                                                        \
            .labels = scroll_option_labels,                                                        \
            .count = ARRAY_SIZE(scroll_option_values),                                             \
        },                                                                                         \
    }

ZMK_CUSTOM_SETTING_DEFINE(kugel_scroll_setting, "kugel_tb", "scroll",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32,
                          ZMK_CUSTOM_SETTING_VALUE_INT32(3),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          SCROLL_OPTIONS_CONSTRAINT);

/* 3. Acceleration Enabled (bool, default true) */
ZMK_CUSTOM_SETTING_DEFINE(kugel_accel_en_setting, "kugel_tb", "accel_en",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_BOOL,
                          ZMK_CUSTOM_SETTING_VALUE_BOOL(true),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_NO_CONSTRAINT);

/* 4. Acceleration Level (1..5, default 3) */
static const struct zmk_custom_setting_value accel_lvl_option_values[] = {
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 1},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 2},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 3},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 4},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 5},
};

static const char *const accel_lvl_option_labels[] = {
    "1: Gentle (2.0x)", "2: Mild (2.75x)", "3: Normal (3.5x)",
    "4: Swift (4.5x)", "5: Ultra (6.0x)",
};

#define ACCEL_LVL_OPTIONS_CONSTRAINT                                                               \
    {                                                                                              \
        .type = ZMK_CUSTOM_SETTING_CONSTRAINT_OPTIONS,                                             \
        .options = {                                                                               \
            .values = accel_lvl_option_values,                                                     \
            .labels = accel_lvl_option_labels,                                                     \
            .count = ARRAY_SIZE(accel_lvl_option_values),                                          \
        },                                                                                         \
    }

ZMK_CUSTOM_SETTING_DEFINE(kugel_accel_lvl_setting, "kugel_tb", "accel_lvl",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32,
                          ZMK_CUSTOM_SETTING_VALUE_INT32(3),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ACCEL_LVL_OPTIONS_CONSTRAINT);

/* 5. Soft Smoothing EMA Filter (bool, default false) */
ZMK_CUSTOM_SETTING_DEFINE(kugel_smooth_setting, "kugel_tb", "smooth",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_BOOL,
                          ZMK_CUSTOM_SETTING_VALUE_BOOL(false),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_NO_CONSTRAINT);

/* 6. Rotation Angle (-180..180 deg, 10-deg steps, default 0) */
ZMK_CUSTOM_SETTING_DEFINE(kugel_rot_deg_setting, "kugel_tb", "rot_deg",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32,
                          ZMK_CUSTOM_SETTING_VALUE_INT32(0),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_RANGE_INT32(-180, 180));

/* 7. Auto-Mouse Layer Enabled (bool, default false) */
ZMK_CUSTOM_SETTING_DEFINE(kugel_am_en_setting, "kugel_tb", "am_en",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_BOOL,
                          ZMK_CUSTOM_SETTING_VALUE_BOOL(false),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_NO_CONSTRAINT);

/* 8. Auto-Mouse Timeout (200..3000 ms, default 800) */
ZMK_CUSTOM_SETTING_DEFINE(kugel_am_time_setting, "kugel_tb", "am_time",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32,
                          ZMK_CUSTOM_SETTING_VALUE_INT32(800),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_RANGE_INT32(200, 3000));

/* 9. Auto-Mouse LED Mode (0..2, default 1 = DIM) */
static const struct zmk_custom_setting_value am_led_option_values[] = {
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 0},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 1},
    {.type = ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32, .int32_value = 2},
};

static const char *const am_led_option_labels[] = {
    "0: OFF", "1: DIM", "2: BREATHE",
};

#define AM_LED_OPTIONS_CONSTRAINT                                                                  \
    {                                                                                              \
        .type = ZMK_CUSTOM_SETTING_CONSTRAINT_OPTIONS,                                             \
        .options = {                                                                               \
            .values = am_led_option_values,                                                        \
            .labels = am_led_option_labels,                                                        \
            .count = ARRAY_SIZE(am_led_option_values),                                             \
        },                                                                                         \
    }

ZMK_CUSTOM_SETTING_DEFINE(kugel_am_led_setting, "kugel_tb", "am_led",
                          ZMK_CUSTOM_SETTING_VALUE_TYPE_INT32,
                          ZMK_CUSTOM_SETTING_VALUE_INT32(1),
                          ZMK_CUSTOM_SETTING_CONFIDENTIALITY_RPC_PUBLIC,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          ZMK_CUSTOM_SETTING_PERMISSION_UNSECURE,
                          AM_LED_OPTIONS_CONSTRAINT);

static void push_int32_if_changed(const struct zmk_custom_setting *setting, int32_t new_val) {
    int32_t cur = 0;
    if (zmk_custom_setting_get_int32(setting, &cur) == 0 && cur == new_val) {
        return;
    }
    zmk_custom_setting_set_int32(setting, new_val, ZMK_CUSTOM_SETTING_WRITE_MODE_PERSIST);
}

static void push_bool_if_changed(const struct zmk_custom_setting *setting, bool new_val) {
    bool cur = false;
    if (zmk_custom_setting_get_bool(setting, &cur) == 0 && cur == new_val) {
        return;
    }
    zmk_custom_setting_set_bool(setting, new_val, ZMK_CUSTOM_SETTING_WRITE_MODE_PERSIST);
}

void kugel_dya_settings_push_tb(void) {
    if (s_pushing_from_driver) {
        return;
    }
    s_pushing_from_driver = true;
    push_int32_if_changed(&kugel_speed_setting, (int32_t)paw3204_control_get_speed_level());
    push_int32_if_changed(&kugel_scroll_setting, (int32_t)paw3204_control_get_scroll_level());
    push_bool_if_changed(&kugel_accel_en_setting, paw3204_control_is_acceleration_enabled());
    push_int32_if_changed(&kugel_accel_lvl_setting, (int32_t)paw3204_control_get_accel_level());
    push_bool_if_changed(&kugel_smooth_setting, paw3204_control_is_smoothing_enabled());
    push_int32_if_changed(&kugel_rot_deg_setting, (int32_t)paw3204_control_get_rotation_angle());
    push_bool_if_changed(&kugel_am_en_setting, paw3204_control_is_automouse_enabled());
    push_int32_if_changed(&kugel_am_time_setting, (int32_t)paw3204_control_get_automouse_time());
    s_pushing_from_driver = false;
}

void kugel_dya_settings_push_led(void) {
#if IS_ENABLED(CONFIG_KUGEL_INDICATOR)
    if (s_pushing_from_driver) {
        return;
    }
    s_pushing_from_driver = true;
    push_int32_if_changed(&kugel_am_led_setting, (int32_t)kugel_indicator_get_am_led_mode());
    s_pushing_from_driver = false;
#endif
}

static void apply_setting(const struct zmk_custom_setting *setting, bool persist) {
    int32_t iv = 0;
    bool bv = false;

    if (setting == &kugel_speed_setting) {
        if (zmk_custom_setting_get_int32(setting, &iv) == 0) {
            paw3204_control_set_speed_level((uint8_t)CLAMP(iv, 1, 16), persist);
        }
    } else if (setting == &kugel_scroll_setting) {
        if (zmk_custom_setting_get_int32(setting, &iv) == 0) {
            paw3204_control_set_scroll_level((uint8_t)CLAMP(iv, 1, 6), persist);
        }
    } else if (setting == &kugel_accel_en_setting) {
        if (zmk_custom_setting_get_bool(setting, &bv) == 0) {
            paw3204_control_set_acceleration_enabled(bv, persist);
        }
    } else if (setting == &kugel_accel_lvl_setting) {
        if (zmk_custom_setting_get_int32(setting, &iv) == 0) {
            paw3204_control_set_accel_level((uint8_t)CLAMP(iv, 1, 5), persist);
        }
    } else if (setting == &kugel_smooth_setting) {
        if (zmk_custom_setting_get_bool(setting, &bv) == 0) {
            paw3204_control_set_smoothing_enabled(bv, persist);
        }
    } else if (setting == &kugel_rot_deg_setting) {
        if (zmk_custom_setting_get_int32(setting, &iv) == 0) {
            paw3204_control_set_rotation_angle((int16_t)CLAMP(iv, -180, 180), persist);
        }
    } else if (setting == &kugel_am_en_setting) {
        if (zmk_custom_setting_get_bool(setting, &bv) == 0) {
            paw3204_control_set_automouse_enabled(bv, persist);
        }
    } else if (setting == &kugel_am_time_setting) {
        if (zmk_custom_setting_get_int32(setting, &iv) == 0) {
            paw3204_control_set_automouse_time((uint16_t)CLAMP(iv, 200, 3000), persist);
        }
    } else if (setting == &kugel_am_led_setting) {
#if IS_ENABLED(CONFIG_KUGEL_INDICATOR)
        if (zmk_custom_setting_get_int32(setting, &iv) == 0) {
            kugel_indicator_set_am_led_mode((uint8_t)CLAMP(iv, 0, 2), persist);
        }
#endif
    }
}

static void apply_all_settings(void) {
    apply_setting(&kugel_speed_setting, false);
    apply_setting(&kugel_scroll_setting, false);
    apply_setting(&kugel_accel_en_setting, false);
    apply_setting(&kugel_accel_lvl_setting, false);
    apply_setting(&kugel_smooth_setting, false);
    apply_setting(&kugel_rot_deg_setting, false);
    apply_setting(&kugel_am_en_setting, false);
    apply_setting(&kugel_am_time_setting, false);
    apply_setting(&kugel_am_led_setting, false);
}

static int kugel_dya_settings_listener(const zmk_event_t *eh) {
    if (s_pushing_from_driver) {
        return ZMK_EV_EVENT_BUBBLE;
    }

    if (as_zmk_custom_settings_initialized(eh) != NULL) {
        apply_all_settings();
        return ZMK_EV_EVENT_BUBBLE;
    }

    const struct zmk_custom_setting_changed *ev = as_zmk_custom_setting_changed(eh);
    if (ev != NULL && ev->setting != NULL) {
        bool persist = (ev->kind == ZMK_CUSTOM_SETTING_CHANGED_SAVED);
        apply_setting(ev->setting, persist);
    }

    return ZMK_EV_EVENT_BUBBLE;
}

ZMK_LISTENER(kugel_dya_settings, kugel_dya_settings_listener);
ZMK_SUBSCRIPTION(kugel_dya_settings, zmk_custom_settings_initialized);
ZMK_SUBSCRIPTION(kugel_dya_settings, zmk_custom_setting_changed);

#endif /* IS_ENABLED(CONFIG_ZMK_CUSTOM_SETTINGS) */
