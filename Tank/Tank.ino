#include "Keys.h"
#include "Level.h"
#include <SPI.h>

#include <lmic.h>

#include <hal/hal.h>

constexpr uint16_t zeroMv = 480, fullMv = 2400, referenceMv = 5000;
constexpr uint32_t interval = 900000UL;
const lmic_pinmap lmic_pins = {.nss = 10,
                               .rxtx = LMIC_UNUSED_PIN,
                               .rst = 9,
                               .dio = {2, 6, LMIC_UNUSED_PIN}};

void os_getArtEui(u1_t *p) { memcpy_P(p, joinEui, 8); }
void os_getDevEui(u1_t *p) { memcpy_P(p, devEui, 8); }
void os_getDevKey(u1_t *p) { memcpy_P(p, appKey, 16); }

void onEvent(ev_t event) {
  if (event == EV_JOINING)
    Serial.println(F("Joining"));
  if (event == EV_JOINED)
    Serial.println(F("Joined"));
  if (event == EV_TXCOMPLETE)
    Serial.println(F("TX complete"));
}

void setup() {
  Serial.begin(9600);
  uint8_t configured = 0;
  for (uint8_t i = 0; i < sizeof appKey; ++i)
    configured |= pgm_read_byte(appKey + i);
  if (!configured) {
    Serial.println(F("Set Keys.h"));
    for (;;) {
    }
  }
  os_init();
  LMIC_reset();
  LMIC_selectSubBand(1);
  LMIC_setClockError(MAX_CLOCK_ERROR / 100);
  LMIC_startJoining();
}

void loop() {
  os_runloop_once();
  static uint32_t last = 0;
  static bool sent = false;
  if (!LMIC.devaddr || (LMIC.opmode & (OP_JOINING | OP_TXRXPEND | OP_TXDATA)) ||
      (sent && millis() - last < interval))
    return;

  uint16_t sum = 0;
  for (uint8_t i = 0; i < 16; ++i)
    sum += analogRead(A0);
  uint16_t adc = (sum + 8) / 16;
  uint16_t mm = depthMm(adc, zeroMv, fullMv, referenceMv);
  uint8_t payload[] = {highByte(mm), lowByte(mm), highByte(adc), lowByte(adc)};
  if (LMIC_setTxData2(1, payload, sizeof payload, 0) == 0) {
    sent = true;
    last = millis();
    Serial.print(adc);
    Serial.print(F(" ADC, mm "));
    Serial.println(mm);
  }
}
