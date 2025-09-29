// Minimal M5Unified/M5GFX demo for M5Stack Dial (StampS3)
#include <Arduino.h>
#include <M5Unified.h>
#include <M5Dial.h>

static int brightness = 180; // 0..255

static void draw_center_text(const char *txt, uint16_t color = TFT_WHITE) {
  auto &d = M5Dial.Display;
  int w = d.width();
  int h = d.height();
  d.setTextSize(1);
  d.setTextColor(color, TFT_BLACK);
  int16_t x = (w - d.textWidth(txt)) / 2;
  int16_t y = (h - 16) / 2; // approx default font height
  d.setCursor(x, y);
  d.print(txt);
}

static void draw_brightness() {
  auto &d = M5Dial.Display;
  d.fillRect(0, d.height() - 24, d.width(), 24, TFT_BLACK);
  char buf[32];
  int pct = (brightness * 100 + 127) / 255;
  snprintf(buf, sizeof(buf), "Brightness: %d%%", pct);
  d.setTextColor(TFT_GREEN, TFT_BLACK);
  int16_t x = (d.width() - d.textWidth(buf)) / 2;
  if (x < 0) x = 0;
  d.setCursor(x, d.height() - 20);
  d.print(buf);
}

static void play_startup_sound() {
  // Simple descending "be‑boop"
  M5Dial.Speaker.tone(1000, 120);
  delay(40);
  M5Dial.Speaker.tone(700, 160);
}

static void flash_screen() {
  auto &d = M5Dial.Display;
  d.fillScreen(TFT_WHITE);
  delay(80);
  d.fillScreen(TFT_BLACK);
  draw_center_text("Hello, M5Dial!");
  draw_brightness();
}

void setup() {
  Serial.begin(115200);
  delay(150);
  Serial.println("[BOOT] setup start");

  auto cfg = M5.config();
  cfg.output_speaker = true; // ensure speaker output is enabled
  M5Dial.begin(cfg, true, false); // enableEncoder=true to init pins/ISRs
  Serial.println("[BOOT] M5Dial.begin ok");

  auto &d = M5Dial.Display;
  d.setColorDepth(16);
  d.setRotation(0);
  d.setBrightness(brightness);
  d.fillScreen(TFT_BLACK);

  draw_center_text("Hello, M5Dial!");
  draw_brightness();
  play_startup_sound();
  Serial.println("[BOOT] UI ready");
}

void loop() {
  M5.update();
  M5Dial.update();

  // Encoder adjusts brightness
  int inc = M5Dial.Encoder.readAndReset();
  if (inc != 0) {
    brightness += inc * 10; // tune step
    if (brightness < 0) brightness = 0;
    if (brightness > 255) brightness = 255;
    M5Dial.Display.setBrightness(brightness);
    draw_brightness();
    Serial.printf("[ROT] inc=%d -> br=%d\n", inc, brightness);
  }

  // Touch ping
  if (M5Dial.Touch.getCount() > 0) {
    auto t = M5Dial.Touch.getDetail(0);
    // Small ripple
    M5Dial.Display.drawCircle(t.x, t.y, 6, TFT_CYAN);
    delay(30);
    M5Dial.Display.drawCircle(t.x, t.y, 6, TFT_BLACK);
  }

  // BtnA flash screen
  if (M5Dial.BtnA.wasPressed()) {
    flash_screen();
  }

  delay(5);
}
