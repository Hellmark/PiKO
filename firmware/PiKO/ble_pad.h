// Bluetooth LE gamepad (HID over GATT).
#pragma once
#include "pad.h"

// Starts the Bluetooth stack and advertises as a gamepad. Call once.
void blePadBegin();

// True after blePadBegin().
bool blePadStarted();

// True while a host is connected and listening for input.
bool blePadConnected();

// Queues the state; it goes out at the next connection event.
void blePadSend(PadState s);
