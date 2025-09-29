#pragma once
// Provide a wrapper for LV_TICK_CUSTOM to use Arduino millis()
#include <Arduino.h>
extern "C" inline unsigned int lvgl_millis_wrapper(void) { return millis(); }

