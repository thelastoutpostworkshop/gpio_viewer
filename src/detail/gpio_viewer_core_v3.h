#pragma once

#include <stdint.h>
#include "soc/soc_caps.h"

#if SOC_ADC_SUPPORTED
#define GPIOVIEWER_SUPPORTS_ADC
#endif

namespace gpio_viewer_detail
{
    constexpr uint32_t maxLedcDuty(uint8_t resolution)
    {
        return (1UL << resolution) - 1;
    }
}
