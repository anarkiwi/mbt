#pragma once
#include <cassert>
#include <cstdint>
#include <cstring>
#define PROGMEM
#define F(x) x
#define memcpy_P memcpy
#define pgm_read_byte(p) (*(p))
#define highByte(x) uint8_t((x) >> 8)
#define lowByte(x) uint8_t(x)
using u1_t = uint8_t;
enum ev_t { EV_JOINING, EV_JOINED, EV_TXCOMPLETE };
enum {
  LMIC_UNUSED_PIN = 255,
  MAX_CLOCK_ERROR = 65535,
  OP_JOINING = 1,
  OP_TXRXPEND = 2,
  OP_TXDATA = 4,
  A0 = 14
};
struct lmic_pinmap {
  uint8_t nss, rxtx, rst, dio[3];
};
struct {
  unsigned devaddr, opmode;
} LMIC;
struct {
  void begin(int) {}
  template <class T> void print(T) {}
  template <class T> void println(T) {}
} Serial;
void os_init() {}
void LMIC_reset() { LMIC = {}; }
void LMIC_selectSubBand(int band) { assert(band == 1); }
void LMIC_setClockError(int) {}
void LMIC_startJoining() { LMIC.opmode = OP_JOINING; }
void os_runloop_once() {}
uint32_t now;
uint32_t millis() { return now; }
int reading;
int analogRead(int pin) {
  assert(pin == A0);
  return reading;
}
uint8_t bytes[4];
unsigned attempts;
bool busy;
int LMIC_setTxData2(int port, uint8_t *data, int size, int confirmed) {
  assert(port == 1 && size == 4 && !confirmed);
  memcpy(bytes, data, 4);
  ++attempts;
  return busy;
}
