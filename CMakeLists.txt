# Copyright (c) 2024 The ZMK Contributors
# SPDX-License-Identifier: MIT

zephyr_library()

zephyr_include_directories(include)
zephyr_include_directories(${ZEPHYR_BASE}/../zmk/app/include)
zephyr_include_directories(drivers/indicator)
zephyr_include_directories(drivers/trackball)

if(CONFIG_TRACKBALL_CONTROL)
    zephyr_library_sources(drivers/trackball/trackball_control.c)
    zephyr_library_sources(drivers/trackball/behavior_trackball.c)
endif()

if(CONFIG_PAW3204)
    zephyr_library_sources(drivers/sensor/paw3204/paw3204.c)
endif()

if(CONFIG_KSCAN_KUGEL)
    zephyr_library_sources(drivers/kscan/kscan_kugel.c)
endif()

if(CONFIG_KUGEL_INDICATOR)
    zephyr_library_sources(drivers/indicator/kugel_indicator.c)
    zephyr_library_sources(drivers/indicator/behavior_indicator.c)
endif()

if(CONFIG_ZMK_NON_LIPO_BATTERY_MANAGEMENT)
    zephyr_library_sources(drivers/sensor/non_lipo_battery/non_lipo_battery.c)
endif()


