# Arduino-ESP32 v4 monitoring plan

The hosted viewer renders pin badges from `/pinfunctions`. Send new board-wide diagnostics as optional `/espinfo` fields. Render each row when its data is available.

Keep v4-specific code in `src/detail/gpio_viewer_core_v4.h`. Use v4-only compile-time branches when the shared header needs to call that code.

## ESP32-S31 ADC status

- [ ] **Explain why ADC sampling is unavailable.** Use `CONFIG_IDF_TARGET_ESP32S31` to add comparator ADC status to `/espinfo`. The new `analogReadComparator()` provides raw comparator data. For a later live sampling feature, use signed, calibrated millivolts from `analogReadMilliVolts()`. [Espressif ADC migration notes](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/3.x_to_4.0.html#adc)
  - [ ] **Web app update.** Add an ADC status row to ESP32 Information when `/espinfo` includes the new field. Verify it appears on ESP32-S31.
  - [ ] **Web app follow-up for live sampling.** Display signed values with an explicit `mV` unit in the board view and plotter when the firmware sends S31 voltage samples.

## Validation

For v4-only changes, compile the development sketch with `Core_4` and the shipped example with `example_v4`. Use `Core_3` and `example` for changes that affect the v3 build.

- [ ] Verify the ESP32-S31 ADC diagnostic on hardware after the `/espinfo` field and web app row are implemented.
- [ ] On ESP32-S3, start BLE in the sketch and verify that `/espinfo` reports BLE.
- [ ] Verify the SD/MMC clock and mode on hardware after mounting and recording a card with `SD_MMC`, then verify that unmounting and clearing the recorded status removes the fields.
- [ ] Verify `last_wake_sources` after a timer or GPIO wake on hardware.
- [ ] Exercise I²C, SPI, and UART ownership changes and verify that the skip setting and live labels follow the current owner.
- [ ] Verify the new diagnostics and Pin Assignments in the device-hosted viewer after the updated bundle is published. The device's current hosted bundle reports v2.3.5.
