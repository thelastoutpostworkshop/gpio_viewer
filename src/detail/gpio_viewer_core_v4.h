#pragma once

#include <stdint.h>
#include "sdkconfig.h"
#include "soc/soc_caps.h"

// ESP32-S31 uses a comparator ADC instead of the 12-bit analogRead() API.
#if SOC_ADC_SUPPORTED && !defined(CONFIG_IDF_TARGET_ESP32S31)
#define GPIOVIEWER_SUPPORTS_ADC
#endif

namespace gpio_viewer_detail
{
    constexpr uint32_t maxLedcDuty(uint8_t resolution)
    {
        return 1UL << resolution;
    }
}
