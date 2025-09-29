# M5Stack Dial — LVGL and Non‑LVGL Demos

This repo contains two small demos for the M5Stack Dial (ESP32‑S3 StampS3):

- LVGL v8 demo: centered label, touch input, and encoder‑driven brightness.
- Non‑LVGL demo: direct M5Unified/M5GFX with brightness via encoder and a touch ping.

## What it does

- Initializes M5Unified + M5Dial
- Draws "Hello, M5Dial!" in the center
- Encoder adjusts screen brightness with on‑screen percentage
- Touch draws a small cyan ripple at the touch point

See `src/main.cpp`.

## Build and upload

- Non‑LVGL (stable):
  - Build: `pio run -e m5gfx`
  - Upload: `pio run -e m5gfx -t upload`

- LVGL v8:
  - Build: `pio run -e lvgl`
  - Upload: `pio run -e lvgl -t upload`

- Serial monitor (both): `pio device monitor -b 115200`

PlatformIO is configured via `.vscode/settings.json` to use the user core dir at `~/.platformio`.

## Post‑build merged binary

The post‑build script (`scripts/merge_bin.py`) generates `merged-firmware.bin` in the build directory. Flash it with esptool if desired:

```
esptool.py --chip esp32s3 --baud 921600 write_flash -z 0x0 merged-firmware.bin
```

## Dependencies (from `platformio.ini`)

```
platform = espressif32@6.9.0
board = m5stack-stamps3
framework = arduino

; Non‑LVGL env `dev`
lib_deps =
  m5stack/M5Dial
  m5stack/M5Unified
  m5stack/M5GFX

; LVGL env `lvgl` adds
lib_deps =
  lvgl/lvgl@^8.3.11
```

## Notes

- USB‑CDC is enabled for the ESP32‑S3 (`ARDUINO_USB_CDC_ON_BOOT=1`); the serial port appears over USB.
- Encoder step is 10 brightness units per detent (tweakable in `src/main.cpp`).
