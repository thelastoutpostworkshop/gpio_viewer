# GPIOViewer repository guide

GPIOViewer monitors GPIO, PWM, ADC, heap, and PSRAM on ESP32 boards. The Arduino library serves an HTML entry point and sends telemetry to a separate Vue web app through ESP Async WebServer. Supported Arduino-ESP32 cores are 3.x and 4.x.

## Firmware layout and compatibility

- `src/gpio_viewer.h` is the public entry point. It defines the shared server, monitoring loop, and `pinMode` and `ledcAttach*` wrappers. Include `<gpio_viewer.h>` first in user sketches so the wrappers can track the sketch's calls.
- `src/detail/gpio_viewer_core_v3.h` and `src/detail/gpio_viewer_core_v4.h` contain core-specific code. Keep v4 additions in the v4 header and guard calls in the shared header with `ESP_ARDUINO_VERSION_MAJOR >= 4`.
- `gpio_viewer.ino` is the development sketch. `examples/gpioviewer` is the shipped Arduino example. `examples/platformio` contains the PlatformIO example. Keep example usage aligned with `README.md`.
- Use Wi-Fi station mode (`WIFI_STA`). The default HTTP port is `8080` and the default sampling interval is `100ms`. Use `setPort()` and `setSamplingInterval()` to override them.
- Defining `NO_PIN_FUNCTIONS` before the include omits `/pinfunctions` and v4 Touch and Wake-capable discovery. ADC sampling follows the core and target guards.

## Build, upload, and validation

| Arduino-ESP32 core | Development profile at repository root | Shipped profile in `examples/gpioviewer` |
| --- | --- | --- |
| 3.x | `Core_3` | `example` |
| 4.x | `Core_4` | `example_v4` |

- Use the core and dependency versions pinned in each sketch's `sketch.yaml`. Validate v4-only changes with `Core_4` and `example_v4`. Use `Core_3` and `example` when the change affects the v3 build.
- For firmware updates on the connected board, compile and upload the requested profile through Arduino Maker Workshop MCP. Call `list_connected_sketches` first and use `list_ports` to discover the current port before uploading the compiled build. Both development profiles currently set `EraseFlash=all`.
- After uploading, verify the running build over Wi-Fi with `/espinfo`, `/release`, or the endpoint that exercises the change. Use `TODO.md` for open implementation and hardware validation checks.
- For CLI validation, run `arduino-cli compile --profile Core_4` from the repository root or `arduino-cli compile --profile example_v4` from `examples/gpioviewer`. Arduino IDE's bundled CLI is available as a fallback. Run `pio run` from `examples/platformio` to validate that example.
- The shipped Arduino example profiles pin a Library Manager release. To test the example against a source checkout, copy `examples/gpioviewer` to a temporary folder named `gpioviewer`. In the copy's `sketch.yaml`, replace `- GPIOViewer (version)` with `- dir: 'absolute path to the checkout'` and compile the selected profile there. The Arduino Library Manager indexer requires string entries in the shipped profiles.

## Web app and telemetry

- The Vue source lives in the sibling repository `../GPIOViewerVueApplication`. The board's HTML loads the published bundle at `baseURL` in `src/gpio_viewer.h`. Coordinate changes to `baseURL` and the asset URL in the Vue repository's `vite.config.ts` when the hosting path changes.
- `/events` sends `gpio-state`, `free_heap`, and `free_psram`. Core v4 also sends `pin-ownership` snapshots. Each snapshot replaces the previous GPIO-to-assignment map.
- Preserve the existing REST contracts at `/release`, `/sampling`, `/free_psram`, `/espinfo`, `/partition`, `/pinmodes`, and `/pinfunctions`. Use optional `/espinfo` fields for new board-level diagnostics and `/pinfunctions` for capabilities. The web app should handle firmware that omits optional fields.
- Validate Vue changes with `npm run build`, `npm test`, and `npm run test:e2e`. Use the Vite dev server to check local source and direct Playwright output to a temporary folder. The production build resolves assets at the hosted URL.
- Record user-facing web changes under the relevant version in the Vue repository's `CHANGELOG.md` and label features that require Arduino-ESP32 core v4.

## Releases and local files

- Keep `release` in `src/gpio_viewer.h` and `version` in `library.properties` in sync when cutting a library release. `/release` reports the firmware's `release` value.
- Keep Wi-Fi credentials in ignored `secrets.h`. The PlatformIO example uses `_secrets.h` as a template. Keep generated `build/` and `.vscode/` files local.
- Provide a short suggested commit message for each repository changed.
