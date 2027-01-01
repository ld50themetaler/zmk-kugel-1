/*
 * Bit Trade One ADTB7M (PAW3204) Advanced Trackball Control Subsystem
 * Copyright (c) 2024 The ZMK Contributors
 * SPDX-License-Identifier: MIT
 */

#ifndef ZEPHYR_DRIVERS_SENSOR_PAW3204_CONTROL_H_
#define ZEPHYR_DRIVERS_SENSOR_PAW3204_CONTROL_H_

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Layer IDs (must match kugel.keymap)
#define MOUSE_LAYER_ID 4
#define SNIPE_LAYER_ID 5
#define SCROLL_LAYER_ID 6

// Initialization
void paw3204_control_init(void);

// Motion Hook: called on each motion event from paw3204.c
void paw3204_control_on_motion(int8_t dx, int8_t dy);

// Speed & Mode Queries
void paw3204_control_calculate_motion(int dx, int dy, int *out_dx, int *out_dy);
int paw3204_control_get_effective_div(int8_t dx, int8_t dy);
int paw3204_control_get_scroll_div(void);
bool paw3204_control_is_sniper_active(void);
bool paw3204_control_is_scroll_mode(void);
void paw3204_control_set_scroll_mode(bool enable);
void paw3204_control_toggle_scroll_mode(void);

// Dynamic Pointer Speed Control (Level 1: 2.50x to Level 16: 0.19x, Level 8: 1.00x default)
void paw3204_control_speed_up(void);
void paw3204_control_speed_down(void);
uint8_t paw3204_control_get_speed_level(void);

// Dynamic Scroll Sensitivity Control (Level 1: div 36 (Slow/Smooth) to Level 6: div 8 (Fast))
void paw3204_control_scroll_speed_up(void);
void paw3204_control_scroll_speed_down(void);
uint8_t paw3204_control_get_scroll_level(void);

// Auto-Mouse Layer Control
void paw3204_control_toggle_automouse(void);
bool paw3204_control_is_automouse_enabled(void);
void paw3204_control_automouse_time_up(void);
void paw3204_control_automouse_time_down(void);
void paw3204_control_automouse_time_reset(void);
uint16_t paw3204_control_get_automouse_time(void);

// Acceleration Control
void paw3204_control_toggle_acceleration(void);
bool paw3204_control_is_acceleration_enabled(void);
void paw3204_control_accel_up(void);
void paw3204_control_accel_down(void);
void paw3204_control_accel_reset(void);
uint8_t paw3204_control_get_accel_level(void);

// Dynamic Rotation Angle Control (-180 deg to +180 deg in 10-deg steps)
void paw3204_control_rotate_cw(void);
void paw3204_control_rotate_ccw(void);
void paw3204_control_rotate_reset(void);
int16_t paw3204_control_get_rotation_angle(void);
void paw3204_control_rotate_motion(int in_dx, int in_dy, int *out_dx, int *out_dy);

// Smoothing (EMA Filter) Control
void paw3204_control_toggle_smoothing(void);
bool paw3204_control_is_smoothing_enabled(void);
void paw3204_control_clear_accum(void);

// Direct setters (for DYA Studio Custom Settings sync)
void paw3204_control_set_speed_level(uint8_t level, bool persist);
void paw3204_control_set_scroll_level(uint8_t level, bool persist);
void paw3204_control_set_acceleration_enabled(bool enabled, bool persist);
void paw3204_control_set_accel_level(uint8_t level, bool persist);
void paw3204_control_set_smoothing_enabled(bool enabled, bool persist);
void paw3204_control_set_rotation_angle(int16_t angle_deg, bool persist);
void paw3204_control_set_automouse_enabled(bool enabled, bool persist);
void paw3204_control_set_automouse_time(uint16_t ms, bool persist);

#ifdef __cplusplus
}
#endif

#endif /* ZEPHYR_DRIVERS_SENSOR_PAW3204_CONTROL_H_ */
