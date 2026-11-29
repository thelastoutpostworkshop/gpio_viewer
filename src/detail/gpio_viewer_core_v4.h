#pragma once

#include <stdint.h>
#include "sdkconfig.h"
#include "soc/soc_caps.h"

// ESP32-S31 uses a comparator ADC instead of the 12-bit analogRead() API.
#if SOC_ADC_SUPPORTED && !defined(CONFIG_IDF_TARGET_ESP32S31)
#define GPIOVIEWER_SUPPORTS_ADC
#endif

#if !defined(NO_PIN_FUNCTIONS) && SOC_TOUCH_SENSOR_SUPPORTED
#include <driver/gpio.h>
#include "hal/touch_sensor_periph.h"
#define GPIOVIEWER_V4_SUPPORTS_TOUCH
#endif

namespace gpio_viewer_detail
{
    constexpr uint32_t maxLedcDuty(uint8_t resolution)
    {
        return 1UL << resolution;
    }

#ifdef GPIOVIEWER_V4_SUPPORTS_TOUCH
    inline uint8_t readTouchPins(uint8_t *pins, uint8_t capacity)
    {
        // The SDK map lists physical GPIOs. The channel bounds exclude internal channels.
        uint8_t count = 0;
        for (unsigned int channel = SOC_TOUCH_MIN_CHAN_ID; channel <= SOC_TOUCH_MAX_CHAN_ID && count < capacity; ++channel)
        {
            const int pin = touch_sensor_channel_io_map[channel];
            if (GPIO_IS_VALID_GPIO(pin))
            {
                pins[count++] = pin;
            }
        }
        return count;
    }
#endif
}
