# Arduino-ESP32 v4 monitoring plan

Start with Touch and Wake-capable badges. The hosted viewer renders pin badges from `/pinfunctions`. Send board-wide status through `/espinfo`.

Keep v4-specific code in `src/detail/gpio_viewer_core_v4.h`. Use v4-only compile-time branches when the shared header needs to call that code.


## ESP32-S31 ADC status

- [ ] **Explain why ADC sampling is unavailable.** Use `CONFIG_IDF_TARGET_ESP32S31` to add comparator ADC status to `/espinfo`. The new `analogReadComparator()` provides raw comparator data. For a later live sampling feature, use signed, calibrated millivolts from `analogReadMilliVolts()`. [Espressif ADC migration notes](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/3.x_to_4.0.html#adc)
  - [ ] **Web app update.** Add an ADC status row to ESP32 Information when `/espinfo` includes the new field. Verify it appears on ESP32-S31.
  - [ ] **Web app follow-up for live sampling.** Display signed values with an explicit `mV` unit in the board view and plotter when the firmware sends S31 voltage samples.

## ESP32 Information diagnostics

Send these diagnostics as optional `/espinfo` fields. Render each row when its data is available.

- [x] **Bluetooth controller status.** On supported v4 targets, `/espinfo` includes `bluetooth_controller` using `btStarted()` and `btGetMode()`. The status is Idle, BLE, Classic, Dual mode, or Mode unavailable. An active controller on a BLE-only chip reports BLE even when the HAL has no recorded mode. [Arduino Bluetooth source](https://github.com/espressif/arduino-esp32/blob/4.0.0/cores/esp32/esp32-hal-bt.c#L500-L510)
  - [x] **Web app update.** Show Bluetooth Controller alongside Chip Features in Device Profile when the firmware reports a status.
- [x] **Image flash mode.** On v4, `/espinfo` includes `image_flash_mode` when `esp_app_get_description()->spi_flash_mode` contains a recognized mode. ESP-IDF uses this field in OTA compatibility checks. [Image descriptor](https://github.com/espressif/esp-idf/blob/v6.1.1/components/esp_app_format/esp_app_desc.c#L54-L58) [OTA compatibility check](https://github.com/espressif/esp-idf/blob/v6.1.1/components/app_update/esp_ota_ops.c#L1067-L1081)
  - [x] **Web app update.** Show Image Flash Mode in Flash & Sketch when the firmware reports it, with a hint about OTA compatibility.
- [x] **Network interface MTU.** On v4, `/espinfo` uses `esp_netif_get_mtu()` on the Wi-Fi station interface and `esp_wifi_sta_get_ap_info()` for RSSI and primary channel. The available readings are reported as `network_mtu`, `wifi_rssi`, and `wifi_channel`. [ESP-NETIF API](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/network/esp_netif_programming.html)
  - [x] **Web app update.** Show an optional Network section with interface MTU in bytes, Wi-Fi signal strength in dBm, and channel.
- [x] **SD/MMC bus status.** On supported v4 boards, sketches can call `updateSDMMCBusStatus(SD_MMC)` after mounting a card to capture the negotiated clock and mode via `cardClockKHz()`, `cardIsDDR()`, and `cardIsUHS1()`. Call it again after unmounting to clear the recorded values. `/espinfo` reports the latest recorded mounted-card status. [Arduino SD_MMC source](https://github.com/espressif/arduino-esp32/blob/4.0.0/libraries/SD_MMC/src/SD_MMC.cpp)
  - [x] **Web app update.** Show optional Storage rows for SD/MMC bus clock and mode when the firmware reports those values.
- [x] **Last wake sources.** On v4, `/espinfo` includes `last_wake_sources` when `esp_sleep_get_wakeup_causes()` reports sources such as timer, GPIO, or touch. Each reported source has a readable label. The API is available in both pinned SDKs. [ESP-IDF 5.5.6 sleep API](https://github.com/espressif/esp-idf/blob/v5.5.6/components/esp_hw_support/include/esp_sleep.h) [ESP-IDF 6.1.1 sleep API](https://docs.espressif.com/projects/esp-idf/en/v6.1.1/esp32s3/api-reference/system/sleep_modes.html)
  - [x] **Web app update.** Show Last Wake Sources in Runtime & Timers when the firmware reports one or more sources.


## Validation

- [ ] For v4-only changes, compile the development sketch with `Core_4` and the shipped example with `example_v4`. Use `Core_3` and `example` for changes that affect the v3 build.
- [x] Confirmed live Touch detection on ESP32-S3. Verified GPIO 1–14 in the linked v4 firmware’s touch map.
- [ ] On ESP32-S3, check `/pinfunctions` and the viewer’s Pin Details for Wake-capable badges on GPIO 0–21.
- [ ] Verify the ESP32-S31 ADC status and check that the viewer accepts responses from firmware that predates the new fields.
- [ ] Verify the optional ESP32 Information rows on ESP32-S3 and check the layout with older firmware that omits those fields. Exercise wake reporting after a timer or GPIO wake and storage reporting with a mounted SD/MMC card.
- [ ] On ESP32-S3, check Bluetooth Controller before starting BLE and after the sketch enables it.
- [x] On ESP32-S3, verified that `/espinfo` reports `QIO` and matches the uploaded v4 image descriptor.
- [x] On ESP32-S3, verified live station readings in `/espinfo`. The MTU was 1500 bytes, RSSI was -59 dBm, and the primary channel was 8.
- [x] On ESP32-S3, verified that the uploaded standard sketch omits SD/MMC fields from `/espinfo` when it has no recorded card status.
- [x] On ESP32-S3, verified that `/espinfo` omits `last_wake_sources` after an ordinary power-on reset.
- [x] On ESP32-S3, verified live `/events` ownership snapshots for GPIO, LEDC, one-shot ADC, and UART, alongside `gpio-state` updates.
- [ ] Exercise I²C, SPI, and UART ownership changes and verify that the skip setting and live labels follow the current owner.
