Agent guidance for this repo

Scope: Entire repository

- PlatformIO core dir
  - Use the user cache at `~/.platformio` (fast, persistent).
  - Do not create a project‑local core dir (e.g. `.pio-home`) — it bloats the repo directory and is slow on cloud‑synced paths.
  - VS Code is already configured in `.vscode/settings.json` with `"platformio-ide.coreDir": "/Users/adamknowles/.platformio"`.

- Builds
- Build: `pio run -e m5gfx`
- Upload: `pio run -e m5gfx -t upload`
  - Monitor: `pio device monitor -b 115200`

- Don’ts
  - Don’t rely on `PLATFORMIO_HOME_DIR` env vars for this project; use the VS Code setting above.
  - Don’t store large toolchains or caches inside the project tree.

- Cleanup note
  - If a `.pio-home/` folder appears in this repo, it’s a leftover local core dir and can be safely deleted.

---

Gotchas / Lessons learned

- M5Dial encoder init
  - Don’t call `M5Dial.Encoder.read()`/`readAndReset()` unless the encoder is enabled at startup.
  - Do use `M5Dial.begin(cfg, true, false)` (enableEncoder=true) when you intend to read the encoder. Skipping this leads to a null internal state and a LoadProhibited panic inside `ENCODER::update`.

- LVGL with M5GFX (S3)
  - Avoid logging or any non‑IRAM code in the LVGL `flush_cb`. Serial prints there can trigger `InstructionFetchError` when flash cache is disabled during SPI transactions.
  - If re‑introducing LVGL later, prefer:
    - `IRAM_ATTR` on `flush_cb`, no Serial/heap calls inside it.
    - `M5Dial.Display.setSwapBytes(true)` and match color depth.
    - DMA‑capable internal RAM buffers (e.g., `heap_caps_malloc(..., MALLOC_CAP_DMA|MALLOC_CAP_INTERNAL)`), with a safe fallback.
    - Defer the first `lv_timer_handler()` briefly after setup and bring up touch last.
  - Current project direction: no LVGL (M5Unified/M5GFX only) because the device is stable without LVGL.

- Monitoring crashes
  - Use `monitor_filters = default, esp32_exception_decoder` to auto‑decode ESP32 backtraces.
  - Prefer incremental bring‑up: display → input (touch/encoder) → extras.
