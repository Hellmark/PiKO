// Host test for firmware/PiKO/pad.h: hat directions, debouncing and the three report layouts.
// Build and run: g++ -std=c++17 -Wall -Wextra -I../../firmware/PiKO test.cpp -o test && ./test
#include <cstdio>
#include "pad.h"

static int failures = 0;

#define CHECK(cond)                                                        \
  do {                                                                     \
    if (!(cond)) {                                                         \
      printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);              \
      failures++;                                                          \
    }                                                                      \
  } while (0)

static PadState bit(PadBit b) { return (PadState)(1u << b); }

static void testHat() {
  CHECK(padHat(0) == 8);
  CHECK(padHat(bit(PAD_UP)) == 0);
  CHECK(padHat(bit(PAD_UP) | bit(PAD_RIGHT)) == 1);
  CHECK(padHat(bit(PAD_RIGHT)) == 2);
  CHECK(padHat(bit(PAD_DOWN) | bit(PAD_RIGHT)) == 3);
  CHECK(padHat(bit(PAD_DOWN)) == 4);
  CHECK(padHat(bit(PAD_DOWN) | bit(PAD_LEFT)) == 5);
  CHECK(padHat(bit(PAD_LEFT)) == 6);
  CHECK(padHat(bit(PAD_UP) | bit(PAD_LEFT)) == 7);
  CHECK(padHat(bit(PAD_LEFT) | bit(PAD_RIGHT)) == 8);                 // opposites cancel
  CHECK(padHat(bit(PAD_UP) | bit(PAD_LEFT) | bit(PAD_RIGHT)) == 0);
}

static void testDebounce() {
  Debouncer d(5000);
  const PadState a = bit(PAD_BOT_L);
  CHECK(d.update(a, 1000) == a);                // a press shows at once
  CHECK(d.update(0, 1500) == a);                // bounce inside 5 ms is ignored
  CHECK(d.update(a, 2000) == a);
  CHECK(d.update(0, 5999) == a);                // still inside the hold
  CHECK(d.update(0, 6000) == 0);                // 5 ms on: the release counts
  CHECK(d.update(a, 6100) == 0);                // and bounce after the release is ignored
  CHECK(d.update(0, 11000) == 0);
  CHECK(d.update(a, 11000) == a);               // a real second press

  // each input has its own hold
  Debouncer e(5000);
  e.update(bit(PAD_UP), 0);
  CHECK(e.update(bit(PAD_UP) | bit(PAD_TOP_L), 100) == (bit(PAD_UP) | bit(PAD_TOP_L)));
  CHECK(e.update(bit(PAD_TOP_L), 200) == (bit(PAD_UP) | bit(PAD_TOP_L)));   // UP still held

  // the microsecond timer wrapping around doesn't freeze an input
  Debouncer w(5000);
  CHECK(w.update(a, 0xFFFFF000u) == a);
  CHECK(w.update(0, 0xFFFFF000u + 6000u) == 0);
}

static void testSwitch() {
  uint8_t r[SWITCH_REPORT_LEN];
  padSwitchReport(0, r);
  CHECK(r[0] == 0 && r[1] == 0 && r[2] == 8);
  CHECK(r[3] == 0x80 && r[4] == 0x80 && r[5] == 0x80 && r[6] == 0x80 && r[7] == 0);

  struct { PadBit in; int bit; } map[] = {
    {PAD_TOP_L, SW_Y}, {PAD_TOP_M, SW_X}, {PAD_TOP_R, SW_R},
    {PAD_BOT_L, SW_B}, {PAD_BOT_M, SW_A}, {PAD_BOT_R, SW_ZR},
    {PAD_START, SW_PLUS}, {PAD_SELECT, SW_MINUS}, {PAD_HOME, SW_HOME},
  };
  for (auto &m : map) {
    padSwitchReport(bit(m.in), r);
    CHECK((r[0] | (r[1] << 8)) == (1 << m.bit));
    CHECK(r[2] == 8);
  }
  padSwitchReport(bit(PAD_DOWN) | bit(PAD_LEFT), r);
  CHECK(r[0] == 0 && r[1] == 0 && r[2] == 5);
}

static void testXInput() {
  uint8_t r[XINPUT_REPORT_LEN];
  padXInputReport(0, r);
  CHECK(r[0] == 0x00 && r[1] == 20);
  for (int i = 2; i < XINPUT_REPORT_LEN; i++) CHECK(r[i] == 0);

  struct { PadBit in; int byte; uint8_t mask; } map[] = {
    {PAD_UP, 2, 0x01}, {PAD_DOWN, 2, 0x02}, {PAD_LEFT, 2, 0x04}, {PAD_RIGHT, 2, 0x08},
    {PAD_START, 2, 0x10}, {PAD_SELECT, 2, 0x20},
    {PAD_TOP_R, 3, 0x02}, {PAD_HOME, 3, 0x04},
    {PAD_BOT_L, 3, 0x10}, {PAD_BOT_M, 3, 0x20}, {PAD_TOP_L, 3, 0x40}, {PAD_TOP_M, 3, 0x80},
  };
  for (auto &m : map) {
    padXInputReport(bit(m.in), r);
    for (int i = 2; i < XINPUT_REPORT_LEN; i++) CHECK(r[i] == (i == m.byte ? m.mask : 0));
  }
  padXInputReport(bit(PAD_BOT_R), r);
  CHECK(r[2] == 0 && r[3] == 0 && r[4] == 0 && r[5] == 0xFF);   // right trigger only
}

static void testBle() {
  uint8_t r[BLE_REPORT_LEN];
  padBleReport(0, r);
  CHECK(r[0] == 0 && r[1] == 0 && r[2] == 8);
  // button numbers are 1-based in HID; the bit is number - 1
  struct { PadBit in; int number; } map[] = {
    {PAD_BOT_L, 1}, {PAD_BOT_M, 2}, {PAD_TOP_L, 4}, {PAD_TOP_M, 5}, {PAD_TOP_R, 8},
    {PAD_BOT_R, 10}, {PAD_SELECT, 11}, {PAD_START, 12}, {PAD_HOME, 13},
  };
  for (auto &m : map) {
    padBleReport(bit(m.in), r);
    CHECK((r[0] | (r[1] << 8)) == (1 << (m.number - 1)));
    CHECK(r[2] == 8);
  }
  padBleReport(bit(PAD_UP) | bit(PAD_RIGHT), r);
  CHECK(r[0] == 0 && r[1] == 0 && r[2] == 1);
}

int main() {
  testHat();
  testDebounce();
  testSwitch();
  testXInput();
  testBle();
  if (failures) {
    printf("%d check(s) failed\n", failures);
    return 1;
  }
  printf("all checks passed\n");
  return 0;
}
