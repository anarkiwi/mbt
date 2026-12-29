#pragma once

#include <stdint.h>

inline uint16_t depthMm(uint16_t adc, uint16_t zeroMv, uint16_t fullMv,
                        uint16_t referenceMv) {
  if (adc > 1023 || zeroMv >= fullMv || fullMv >= referenceMv ||
      referenceMv > 5500)
    return UINT16_MAX;

  // KIT0139, 120 ohms. Clamp 3.8–4 and 20–20.5 mA, reject outside.
  const uint32_t sample = uint32_t(adc) * referenceMv;
  if (sample < 456UL * 1024 || sample > 2460UL * 1024)
    return UINT16_MAX;
  if (sample <= 1024UL * zeroMv)
    return 0;
  if (sample >= 1024UL * fullMv)
    return 5000;

  // 5000 mm / 1024 ADC steps reduces to 625 / 128.
  const uint32_t divisor = 128UL * (fullMv - zeroMv);
  return ((sample - 1024UL * zeroMv) * 625 + divisor / 2) / divisor;
}
