#include "../Tank/Level.h"
#include <cassert>
#include <cmath>

int main() {
  for (int adc = 0; adc < 1024; ++adc) {
    const double current = adc * 5000.0 / 1024 / 120;
    const auto depth = depthMm(adc, 480, 2400, 5000);
    if (current < 3.8 || current > 20.5)
      assert(depth == UINT16_MAX);
    else if (current <= 4)
      assert(depth == 0);
    else if (current >= 20)
      assert(depth == 5000);
    else
      assert(depth == std::round((current - 4) * 5000 / 16));
  }
  assert(depthMm(114, 480, 2400, 4096) == 0);
  assert(depthMm(615, 480, 2400, 4096) == 5000);
  assert(depthMm(365, 500, 2420, 4096) == 2500);
  assert(depthMm(1024, 480, 2400, 5000) == UINT16_MAX);
  assert(depthMm(300, 480, 480, 5000) == UINT16_MAX);
  assert(depthMm(300, 480, 2400, 2400) == UINT16_MAX);
  assert(depthMm(300, 480, 2400, 5501) == UINT16_MAX);
}
