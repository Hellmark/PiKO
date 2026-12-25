// Pins and timing. Every input is a switch between its GPIO and GND (internal pull-up).
#pragma once
#include "pad.h"

// GPIO for each input, in PadBit order. All on the Pico's left header (physical pins 4-19),
// which has GND on pins 3, 8, 13 and 18 between them. See docs/wiring.md.
static const uint8_t PAD_PINS[PAD_COUNT] = {
  2,  // PAD_UP      pin 4
  3,  // PAD_DOWN    pin 5
  4,  // PAD_LEFT    pin 6
  5,  // PAD_RIGHT   pin 7
  6,  // PAD_TOP_L   pin 9
  7,  // PAD_TOP_M   pin 10
  8,  // PAD_TOP_R   pin 11
  9,  // PAD_BOT_L   pin 12
  10, // PAD_BOT_M   pin 14
  11, // PAD_BOT_R   pin 15
  12, // PAD_START   pin 16
  13, // PAD_SELECT  pin 17
  14, // PAD_HOME    pin 19 (optional button)
};

static const uint32_t DEBOUNCE_US = 5000;      // ignore bounce for 5 ms after each change
static const uint32_t USB_WAIT_MS = 3000;      // no computer or console by then: Bluetooth

// Buttons held while plugging in
static const PadBit HOLD_XINPUT    = PAD_TOP_L;   // XInput, remembered
static const PadBit HOLD_SWITCH    = PAD_BOT_L;   // USB HID (Switch / DirectInput), remembered
static const PadBit HOLD_BLUETOOTH = PAD_SELECT;  // Bluetooth this time, even with a computer attached
static const PadBit HOLD_BOOTLOADER = PAD_START;  // USB drive for a firmware update (UF2)

#define PIKO_NAME "PiKO"
#define PIKO_MAKER "Hellmark"                  // manufacturer name over USB and Bluetooth
