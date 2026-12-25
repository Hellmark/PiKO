// Controller state, debouncing and the report each output mode sends.
//
// Nothing here touches the hardware, so tools/host_test compiles it on a PC and checks it.
#pragma once
#include <stdint.h>
#include <string.h>

// One bit per input, in this order.
enum PadBit : uint8_t {
  PAD_UP, PAD_DOWN, PAD_LEFT, PAD_RIGHT,
  PAD_TOP_L, PAD_TOP_M, PAD_TOP_R,      // top row of the panel, left to right
  PAD_BOT_L, PAD_BOT_M, PAD_BOT_R,      // bottom row
  PAD_START, PAD_SELECT, PAD_HOME,
  PAD_COUNT
};

typedef uint16_t PadState;              // bit n set = input n pressed

static inline bool padHas(PadState s, PadBit b) { return (s >> b) & 1u; }

// Hat switch value for the joystick: 0 = up, then clockwise in 45 degree steps, 8 = centered.
// A joystick can't press opposite switches together, but if a worn one does they cancel out.
static inline uint8_t padHat(PadState s) {
  int x = (int)padHas(s, PAD_RIGHT) - (int)padHas(s, PAD_LEFT);
  int y = (int)padHas(s, PAD_DOWN) - (int)padHas(s, PAD_UP);
  static const uint8_t table[3][3] = {
    // x = -1  0  +1
    {     7,  0,  1 },   // y = -1 (up)
    {     6,  8,  2 },   // y =  0
    {     5,  4,  3 },   // y = +1 (down)
  };
  return table[y + 1][x + 1];
}

// Eager debounce: a change is reported the moment it is seen, then that input ignores
// further changes for holdUs, which is when contact bounce happens. No added delay on a press.
class Debouncer {
public:
  explicit Debouncer(uint32_t holdUs) : hold(holdUs) {}

  PadState update(PadState raw, uint32_t nowUs) {
    PadState changed = raw ^ stable;
    for (uint8_t i = 0; i < PAD_COUNT; i++) {
      if (!((changed >> i) & 1u)) continue;
      if (locked & (1u << i)) {
        if ((uint32_t)(nowUs - since[i]) < hold) continue;
      }
      stable ^= (PadState)(1u << i);
      locked |= (PadState)(1u << i);
      since[i] = nowUs;
    }
    // a lock ends on its own once the hold time is over
    for (uint8_t i = 0; i < PAD_COUNT; i++) {
      if ((locked & (1u << i)) && (uint32_t)(nowUs - since[i]) >= hold) locked &= (PadState)~(1u << i);
    }
    return stable;
  }

  PadState state() const { return stable; }

private:
  uint32_t hold;
  PadState stable = 0;
  PadState locked = 0;
  uint32_t since[PAD_COUNT] = {};
};

// ------------------------------------------------------------------ USB HID (Switch layout)
// 8-byte input report of the HORI Pokken Tournament pad, which the Nintendo Switch accepts as a
// wired controller and PCs see as an ordinary DirectInput gamepad.
enum { SWITCH_REPORT_LEN = 8 };
enum SwitchBit : uint8_t {
  SW_Y, SW_B, SW_A, SW_X, SW_L, SW_R, SW_ZL, SW_ZR,
  SW_MINUS, SW_PLUS, SW_LSTICK, SW_RSTICK, SW_HOME, SW_CAPTURE
};

static inline void padSwitchReport(PadState s, uint8_t out[SWITCH_REPORT_LEN]) {
  uint16_t b = 0;
  if (padHas(s, PAD_TOP_L))  b |= 1u << SW_Y;
  if (padHas(s, PAD_TOP_M))  b |= 1u << SW_X;
  if (padHas(s, PAD_TOP_R))  b |= 1u << SW_R;
  if (padHas(s, PAD_BOT_L))  b |= 1u << SW_B;
  if (padHas(s, PAD_BOT_M))  b |= 1u << SW_A;
  if (padHas(s, PAD_BOT_R))  b |= 1u << SW_ZR;
  if (padHas(s, PAD_START))  b |= 1u << SW_PLUS;
  if (padHas(s, PAD_SELECT)) b |= 1u << SW_MINUS;
  if (padHas(s, PAD_HOME))   b |= 1u << SW_HOME;
  out[0] = (uint8_t)b;
  out[1] = (uint8_t)(b >> 8);
  out[2] = padHat(s);
  out[3] = out[4] = out[5] = out[6] = 0x80;   // both analog sticks centered
  out[7] = 0;
}

// ------------------------------------------------------------------ XInput (Xbox 360 layout)
enum { XINPUT_REPORT_LEN = 20 };

static inline void padXInputReport(PadState s, uint8_t out[XINPUT_REPORT_LEN]) {
  memset(out, 0, XINPUT_REPORT_LEN);
  out[0] = 0x00;                                // message type: input
  out[1] = XINPUT_REPORT_LEN;
  uint8_t lo = 0, hi = 0;
  if (padHas(s, PAD_UP))     lo |= 0x01;
  if (padHas(s, PAD_DOWN))   lo |= 0x02;
  if (padHas(s, PAD_LEFT))   lo |= 0x04;
  if (padHas(s, PAD_RIGHT))  lo |= 0x08;
  if (padHas(s, PAD_START))  lo |= 0x10;
  if (padHas(s, PAD_SELECT)) lo |= 0x20;        // Back
  if (padHas(s, PAD_TOP_R))  hi |= 0x02;        // RB
  if (padHas(s, PAD_HOME))   hi |= 0x04;        // Guide
  if (padHas(s, PAD_BOT_L))  hi |= 0x10;        // A
  if (padHas(s, PAD_BOT_M))  hi |= 0x20;        // B
  if (padHas(s, PAD_TOP_L))  hi |= 0x40;        // X
  if (padHas(s, PAD_TOP_M))  hi |= 0x80;        // Y
  out[2] = lo;
  out[3] = hi;
  out[5] = padHas(s, PAD_BOT_R) ? 0xFF : 0x00;  // right trigger, fully in or out
}

// ------------------------------------------------------------------ Bluetooth LE HID
// 16 buttons + hat. Buttons are numbered in the Linux/Android gamepad order
// (1 A, 2 B, 4 X, 5 Y, 8 R1, 10 R2, 11 Select, 12 Start, 13 Home), so those systems name them
// the same as XInput does; Windows shows them as buttons 1-16.
enum { BLE_REPORT_LEN = 3 };

static inline void padBleReport(PadState s, uint8_t out[BLE_REPORT_LEN]) {
  uint16_t b = 0;
  if (padHas(s, PAD_BOT_L))  b |= 1u << 0;
  if (padHas(s, PAD_BOT_M))  b |= 1u << 1;
  if (padHas(s, PAD_TOP_L))  b |= 1u << 3;
  if (padHas(s, PAD_TOP_M))  b |= 1u << 4;
  if (padHas(s, PAD_TOP_R))  b |= 1u << 7;
  if (padHas(s, PAD_BOT_R))  b |= 1u << 9;
  if (padHas(s, PAD_SELECT)) b |= 1u << 10;
  if (padHas(s, PAD_START))  b |= 1u << 11;
  if (padHas(s, PAD_HOME))   b |= 1u << 12;
  out[0] = (uint8_t)b;
  out[1] = (uint8_t)(b >> 8);
  out[2] = padHat(s);
}
