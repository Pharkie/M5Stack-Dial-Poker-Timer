// Minimal LVGL v8 configuration for ESP32-S3 (Arduino) with M5GFX
#ifndef LV_CONF_H
#define LV_CONF_H

// Use C library allocator to avoid running out of LVGL's small static heap
#define LV_MEM_CUSTOM           1
#define LV_MEM_CUSTOM_ALLOC     malloc
#define LV_MEM_CUSTOM_FREE      free

// Color
#define LV_COLOR_DEPTH          16
#define LV_COLOR_16_SWAP        1

// Use default LVGL tick; we call lv_tick_inc() manually from loop
#define LV_TICK_CUSTOM          0

// Enable software renderer
#define LV_USE_DRAW_SW          1

// Logging & asserts (lightweight)
#define LV_USE_LOG              1
#define LV_LOG_LEVEL            LV_LOG_LEVEL_INFO
#define LV_USE_ASSERT_NULL      1
#define LV_USE_ASSERT_MALLOC    1
#define LV_USE_ASSERT_MEM_INTEGRITY 1

#endif // LV_CONF_H
