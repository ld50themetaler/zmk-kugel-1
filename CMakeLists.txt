# Copyright (c) 2024 The ZMK Contributors
# SPDX-License-Identifier: MIT

zephyr_library()

zephyr_include_directories(include)
zephyr_include_directories(${ZEPHYR_BASE}/../zmk/app/include)
zephyr_include_directories(drivers/indicator)
zephyr_include_directories(drivers/sensor/paw3204)

if(CONFIG_PAW3204)
    zephyr_library_sources(drivers/sensor/paw3204/paw3204.c)
    zephyr_library_sources(drivers/sensor/paw3204/paw3204_control.c)
    zephyr_library_sources(drivers/sensor/paw3204/behavior_trackball.c)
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

if(CONFIG_ZMK_CUSTOM_SETTINGS)
    target_include_directories(app PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/sensor/paw3204
        ${CMAKE_CURRENT_SOURCE_DIR}/drivers/indicator
    )
    target_sources(app PRIVATE drivers/kugel_dya_settings.c)
endif()
