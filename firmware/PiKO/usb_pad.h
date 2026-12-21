// The USB side: either a Switch-layout HID gamepad or an XInput (Xbox 360) controller.
#pragma once
#include "pad.h"

enum UsbMode : uint8_t { USB_SWITCH = 0, USB_XINPUT = 1 };

// Replaces the core's default USB device (a serial port) with the controller and connects.
void usbPadBegin(UsbMode mode);

// True once a computer or console has configured the device.
bool usbPadMounted();

// Sends the state if the endpoint is free. False if it couldn't (call again next loop).
bool usbPadSend(PadState s);
