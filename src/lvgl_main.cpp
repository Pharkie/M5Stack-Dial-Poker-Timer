// LVGL v8 minimal demo for M5Stack Dial (StampS3) with rotary brightness
#include <Arduino.h>
#include <M5Unified.h>
#include <M5Dial.h>
#include <lvgl.h>
#include "src/draw/sw/lv_draw_sw.h"
#include <esp_heap_caps.h>

// Build toggles
#ifndef LVGL_ENABLE_TOUCH
#define LVGL_ENABLE_TOUCH 0
#endif
#ifndef LVGL_STARTUP_DELAY_MS
#define LVGL_STARTUP_DELAY_MS 400
#endif

static lv_disp_draw_buf_t s_draw_buf;
static lv_color_t *s_dma_buf = nullptr; // DMA-capable internal RAM
static uint32_t s_last_ms = 0;
static uint32_t s_app_start_ms = 0;
static int s_brightness = 180; // 0..255
static volatile uint32_t s_flush_calls = 0;

static void lvgl_log_cb(const char *msg)
{
  Serial.print("[LVGL] ");
  Serial.println(msg);
}

static IRAM_ATTR void lvgl_flush_cb(lv_disp_drv_t *disp, const lv_area_t *area, lv_color_t *color_p)
{
  const int32_t x = area->x1;
  const int32_t y = area->y1;
  const int32_t w = (area->x2 - area->x1 + 1);
  const int32_t h = (area->y2 - area->y1 + 1);
  if (w <= 0 || h <= 0) {
    lv_disp_flush_ready(disp);
    return;
  }
  // Fully synchronous CPU copy to avoid DMA/cache issues
  M5Dial.Display.startWrite();
  for (int32_t row = 0; row < h; ++row) {
    const uint16_t *line = ((const uint16_t *)color_p) + row * w;
    M5Dial.Display.setAddrWindow(x, y + row, w, 1);
    // Data is already in target endianness (LV_COLOR_16_SWAP + setSwapBytes(true))
    M5Dial.Display.writePixels(line, w, false /* no extra swap */);
  }
  M5Dial.Display.endWrite();
  lv_disp_flush_ready(disp);
  s_flush_calls++;
}

static void lvgl_touch_read_cb(lv_indev_drv_t *indev, lv_indev_data_t *data)
{
  (void)indev;
  if (M5Dial.Touch.getCount() > 0) {
    const auto &t = M5Dial.Touch.getDetail(0);
    data->state = LV_INDEV_STATE_PRESSED;
    data->point.x = t.x;
    data->point.y = t.y;
  } else {
    data->state = LV_INDEV_STATE_RELEASED;
  }
}

static void make_ui()
{
  // Minimal: avoid complex layout at first
  lv_obj_t *label = lv_label_create(lv_scr_act());
  lv_label_set_text(label, "Hello, LVGL!");
  lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);
}

void setup()
{
  Serial.begin(115200);
  delay(150);
  Serial.println("[BOOT] setup start (LVGL)");

  auto cfg = M5.config();
  M5Dial.begin(cfg, false, false); // encoder disabled for isolation
  Serial.println("[BOOT] M5Dial.begin ok");

  // Display setup
  auto &d = M5Dial.Display;
  d.setColorDepth(16);
  d.setRotation(0);
  d.setSwapBytes(true);
  d.setBrightness(s_brightness);
  d.fillScreen(TFT_BLACK);

  lv_init();

  // Allocate ~20 lines DMA-capable buffer in internal RAM; fallback if needed
  const int lines = 20;
  size_t elems = 240 * lines;
  s_dma_buf = (lv_color_t *)heap_caps_malloc(elems * sizeof(lv_color_t), MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
  if (s_dma_buf) {
    lv_disp_draw_buf_init(&s_draw_buf, s_dma_buf, nullptr, elems);
  } else {
    static lv_color_t s_fallback[240 * 10];
    lv_disp_draw_buf_init(&s_draw_buf, s_fallback, nullptr, 240 * 10);
  }

  // Display driver
  lv_disp_drv_t disp_drv;
  lv_disp_drv_init(&disp_drv);
  disp_drv.hor_res = d.width();
  disp_drv.ver_res = d.height();
  disp_drv.flush_cb = lvgl_flush_cb;
  disp_drv.draw_buf = &s_draw_buf;
  // Explicitly set software draw context to avoid uninitialized function pointers
  disp_drv.draw_ctx_init = lv_draw_sw_init_ctx;
  disp_drv.draw_ctx_deinit = lv_draw_sw_deinit_ctx;
  disp_drv.draw_ctx_size = sizeof(lv_draw_sw_ctx_t);
  lv_disp_t *disp = lv_disp_drv_register(&disp_drv);
  lv_disp_set_default(disp);

#if LVGL_ENABLE_TOUCH
  // Touch device
  lv_indev_drv_t indev_drv;
  lv_indev_drv_init(&indev_drv);
  indev_drv.type = LV_INDEV_TYPE_POINTER;
  indev_drv.read_cb = lvgl_touch_read_cb;
  lv_indev_drv_register(&indev_drv);
#endif

  make_ui();
  Serial.println("[BOOT] UI ready");
  s_app_start_ms = millis();
}

void loop()
{
  M5Dial.update();

  // Encoder disabled in this build to isolate LVGL stability

  uint32_t now = millis();
  uint32_t dt = (s_last_ms == 0) ? 0u : (now - s_last_ms);
  s_last_ms = now;
  lv_tick_inc(dt);
  if (now - s_app_start_ms >= LVGL_STARTUP_DELAY_MS) {
    lv_timer_handler();
  }
  static uint32_t last_flush_seen = 0;
  if (s_flush_calls != last_flush_seen) {
    last_flush_seen = s_flush_calls;
    Serial.printf("[LVGL] flush count=%u\n", (unsigned)last_flush_seen);
  }
  yield();
  delay(5);
}
