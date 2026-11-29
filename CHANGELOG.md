# Changelog

## 1.8.0

### Compatibility

- Added Arduino-ESP32 4.x support alongside 3.x. Sketches continue to include `<gpio_viewer.h>`.
- Updated the Arduino examples to build against the local library and added a core v4 profile. The PlatformIO example now uses pioarduino with Arduino-ESP32 4.0.0. The examples use ESP Async WebServer 3.12.1 and AsyncTCP 3.6.1.

### Pin monitoring

- On core v4, GPIOViewer skips sampling pins assigned to peripherals such as I²C, SPI, and UART by default. Call `setSkipPeripheralPins(false)` to enable digital level reads on those pins.
- On core v4, the `pin-ownership` event reports live Arduino-tracked assignments as drivers claim and release pins. The `/pinfunctions` endpoint reports Touch and Wake-capable GPIOs where supported by the chip.
- PWM readings use the duty range for the active Arduino core and physical GPIO numbers on boards with remapped Arduino pin numbers.

### ESP32 diagnostics on core v4

- `/espinfo` now reports Bluetooth controller status, the flash mode recorded in the firmware image, and the last wake sources when available.
- Connected Wi-Fi stations report interface MTU, signal strength (RSSI), and primary channel.
- Boards with an SD/MMC host can report the negotiated bus clock and DDR and UHS-I mode flags. Call `gpio_viewer.updateSDMMCBusStatus(SD_MMC)` after mounting the card. See the [SD/MMC setup instructions](README.md#sdmmc-bus-status-on-arduino-esp32-core-v4).

Display of the new diagnostics and live pin assignments requires a compatible GPIOViewer web app.

### Known limitation

- Live ADC sampling is disabled on ESP32-S31, which uses a comparator ADC with a different readout format.
