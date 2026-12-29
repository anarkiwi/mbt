#include <lmic.h>

#include <Tank/Tank.ino>
int main() {
  setup();
  onEvent(EV_JOINING);
  loop();
  assert(!attempts);
  LMIC.devaddr = 1;
  LMIC.opmode = OP_TXRXPEND;
  loop();
  assert(!attempts);
  LMIC.opmode = 0;
  onEvent(EV_JOINED);
  now = UINT32_MAX - 100;
  reading = 300;
  busy = true;
  loop();
  busy = false;
  loop();
  assert(attempts == 2);
  const uint8_t expected[] = {0x0a, 0x05, 1, 44};
  assert(!memcmp(bytes, expected, 4));
  onEvent(EV_TXCOMPLETE);
  now += 899999;
  loop();
  assert(attempts == 2);
  ++now;
  reading = 0;
  loop();
  assert(attempts == 3 && bytes[0] == 255 && bytes[1] == 255 && !bytes[2] &&
         !bytes[3]);
}
