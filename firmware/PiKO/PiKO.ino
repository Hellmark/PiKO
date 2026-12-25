// PiKO: arcade stick controller firmware for the Raspberry Pi Pico 2 W.
//
// Reads the joystick and buttons (each a switch to GND) and sends them as a USB gamepad, either
// Switch-layout HID or XInput, or as a Bluetooth LE gamepad when no computer or console answers
// on USB. See README.md for the modes and docs/wiring.md for the pins.
#include <Arduino.h>
#include <EEPROM.h>
#include "config.h"
#include "pad.h"
#include "usb_pad.h"
#include "ble_pad.h"

static const uint8_t SAVE_MAGIC = 0xA5;        // EEPROM byte 0: marks a saved mode in byte 1

static Debouncer debouncer(DEBOUNCE_US);
static PadState usbSent = 0xFFFF;              // last state the USB host got (none yet)
static PadState bleSent = 0xFFFF;
static uint32_t bootMs = 0;
static bool ledOn = false;

static PadState readRaw() {
  uint32_t all = gpio_get_all();
  PadState s = 0;
  for (uint8_t i = 0; i < PAD_COUNT; i++) {
    if (!(all & (1u << PAD_PINS[i]))) s |= (PadState)(1u << i);   // pressed = pulled to GND
  }
  return s;
}

static UsbMode loadMode() {
  if (EEPROM.read(0) == SAVE_MAGIC && EEPROM.read(1) <= USB_XINPUT) return (UsbMode)EEPROM.read(1);
  return USB_SWITCH;
}

static void saveMode(UsbMode m) {
  if (EEPROM.read(0) == SAVE_MAGIC && EEPROM.read(1) == m) return;   // spare the flash
  EEPROM.write(0, SAVE_MAGIC);
  EEPROM.write(1, m);
  EEPROM.commit();
}

static void setLed(bool on) {
  if (on != ledOn) {                           // on the W the LED sits on the radio chip: only on change
    ledOn = on;
    digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
  }
}

void setup() {
  for (uint8_t i = 0; i < PAD_COUNT; i++) pinMode(PAD_PINS[i], INPUT_PULLUP);
  pinMode(LED_BUILTIN, OUTPUT);
  delay(10);                                   // let the pull-ups charge the wiring

  PadState held = readRaw();
  if (padHas(held, HOLD_BOOTLOADER)) rp2040.rebootToBootloader();

  EEPROM.begin(256);
  UsbMode mode = loadMode();
  if (padHas(held, HOLD_XINPUT)) mode = USB_XINPUT;
  else if (padHas(held, HOLD_SWITCH)) mode = USB_SWITCH;
  saveMode(mode);

  usbPadBegin(mode);
  bootMs = millis();
  if (padHas(held, HOLD_BLUETOOTH)) blePadBegin();
}

void loop() {
  PadState s = debouncer.update(readRaw(), time_us_32());

  bool usb = usbPadMounted();
  if (!usb && !blePadStarted() && millis() - bootMs > USB_WAIT_MS) blePadBegin();   // power only

  if (usb && s != usbSent && usbPadSend(s)) usbSent = s;
  if (!usb) usbSent = 0xFFFF;                  // resend everything after a reconnect

  if (blePadStarted()) {
    if (blePadConnected()) {
      if (s != bleSent) {
        blePadSend(s);
        bleSent = s;
      }
    } else {
      bleSent = 0xFFFF;
    }
  }

  // LED: on while a host is connected, slow blink while waiting for Bluetooth pairing
  bool connected = usb || blePadConnected();
  setLed(connected || (blePadStarted() && (millis() / 500) % 2));
}
