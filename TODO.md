# Arduino-ESP32 v4 monitoring plan

Start with Touch and Wake-capable badges. The hosted viewer renders pin badges from `/pinfunctions`. Send board-wide status through `/espinfo`.

Keep v4-specific code in `src/detail/gpio_viewer_core_v4.h`. Use v4-only compile-time branches when the shared header needs to call that code.

## ESP32-S3 pin badges

- [x] **Restore Touch badges on core v4.** Arduino 4.0.0 still checks `SOC_TOUCH_SENSOR_NUM`, which its ESP-IDF SDK dropped. The v4 header uses `SOC_TOUCH_SENSOR_SUPPORTED`, `SOC_TOUCH_MIN_CHAN_ID`, `SOC_TOUCH_MAX_CHAN_ID`, and `touch_sensor_channel_io_map[]` to list valid pins in the Touch group. It reads the map without initializing the touch driver. [Arduino v4 GPIO source](https://raw.githubusercontent.com/espressif/arduino-esp32/4.0.0/cores/esp32/esp32-hal-gpio.c) [IDF touch map](https://github.com/espressif/esp-idf/blob/v6.1.1/components/esp_hal_touch_sens/include/hal/touch_sensor_periph.h)
- [ ] **Show Wake-capable badges.** Use `GPIO_IS_HP_PERIPH_PD_WAKEUP_VALID_IO(pin)` where available to list pins that can wake the chip when the peripheral power domain is down. Use the existing pin-function format so the hosted viewer can display the badge. On ESP32-S3, verify GPIO 0–21 are marked wake-capable. [ESP32-S3 GPIO capabilities](https://github.com/espressif/esp-idf/blob/v6.1.1/components/soc/esp32s3/include/soc/soc_caps.h#L188-L192) [Hosted viewer](https://raw.githubusercontent.com/thelastoutpostworkshop/microcontroller_devkit/main/gpio_viewer_1_5/GPIOViewerVue.js)

## ESP32-S31 ADC status

- [ ] **Explain why ADC sampling is unavailable.** Use `CONFIG_IDF_TARGET_ESP32S31` to add comparator ADC status to `/espinfo`. If live ADC sampling is added later, use signed, calibrated millivolts from `analogReadMilliVolts()`. [Espressif ADC migration notes](https://docs.espressif.com/projects/arduino-esp32/en/latest/migration_guides/3.x_to_4.0.html#adc)
  - [ ] **Web app update.** Add an ADC status row to ESP32 Information when `/espinfo` includes the new field. Verify it appears on ESP32-S31.

## Live peripheral ownership

- [ ] **Detect and report Arduino-tracked pin ownership.** Use `perimanGetPinBusType()` for the I²C, SPI, and UART checks. The current `#ifdef ESP32_BUS_TYPE_*` checks omit enum values. Honor `setSkipPeripheralPins(false)`. Add an optional owner label to `gpio-state` events and update it when a driver claims or releases a pin, even if its level stays the same. Include v4 PARLIO TX/RX when a driver registers ownership. [Arduino peripheral manager](https://github.com/espressif/arduino-esp32/blob/4.0.0/cores/esp32/esp32-hal-periman.h)
  - [ ] **Web app update.** Show the owner label in Pin Details. Update or clear it as `gpio-state` events report that a driver claimed or released the pin.

## Validation

- [ ] For v4-only changes, compile the development sketch with `Core_4` and the shipped example with `example_v4`. Use `Core_3` and `example` for changes that affect the v3 build.
- [x] Confirmed live Touch detection on ESP32-S3. Verified GPIO 1–14 in the linked v4 firmware’s touch map.
- [ ] On ESP32-S3, check `/pinfunctions` and the viewer’s Pin Details for Wake-capable badges on GPIO 0–21.
- [ ] Verify the ESP32-S31 ADC status and check that the viewer accepts responses from firmware that predates the new fields.
- [ ] Exercise I²C, SPI, and UART ownership changes and verify that the skip setting and live labels follow the current owner.
