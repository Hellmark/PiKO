# PiKO: development notes

## Layout of this repo

| Path | What |
| --- | --- |
| `firmware/PiKO/PiKO.ino` | Setup (mode from held buttons and EEPROM), main loop |
| `firmware/PiKO/config.h` | Pin map, debounce time, USB wait, which button picks which mode |
| `firmware/PiKO/pad.h` | Pad state, eager debouncer, hat, and the report for each mode; no hardware code |
| `firmware/PiKO/usb_pad.cpp` | USB: Switch-layout HID via Adafruit TinyUSB, and an XInput class driver of its own |
| `firmware/PiKO/ble_pad.cpp` | Bluetooth LE HID over GATT, straight on BTstack |
| `tools/host_test/test.cpp` | Checks `pad.h` on a PC |
| `hardware/case/` | SolidCraft case design (`PiKO_case.sc`), STEP, STLs and renders; see its README |

## Building

Arduino-Pico core (earlephilhower) 6.4.0, board "Raspberry Pi Pico 2W", Tools > USB Stack > "Adafruit TinyUSB", Tools > IP/Bluetooth Stack > "IPv4 + Bluetooth".

```
arduino-cli compile --fqbn rp2040:rp2040:rpipico2w:usbstack=tinyusb,ipbtstack=ipv4btcble --output-dir build firmware/PiKO
```

The UF2 is `build/PiKO.ino.uf2`. The firmware has no USB serial port, so `arduino-cli upload` can't reset the Pico by itself: hold Start (or BOOTSEL) while plugging in, then upload or copy the UF2 to the drive.

Host test, from `tools/host_test`:

```
g++ -std=c++17 -Wall -Wextra -I../../firmware/PiKO test.cpp -o test && ./test
```

## Firmware

- **Inputs:** 13 GPIOs with pull-ups (`PAD_PINS` in `config.h`), read together with `gpio_get_all()` on every loop pass. The debounce is eager: a change goes out the moment it is seen, then that input ignores changes for 5 ms. Opposite joystick directions cancel out (only possible with a worn joystick).
- **Start-up:** buttons are read 10 ms after the pull-ups come on. Start reboots into the UF2 bootloader. Top left / bottom left pick XInput / Switch HID and save it (EEPROM bytes 0-1, written only when it changes). Select starts Bluetooth at once.
- **USB:** the core starts TinyUSB with a CDC serial port before `setup()`. `usbPadBegin()` detaches, calls `clearConfiguration()` (drops CDC and resets the device descriptor to class 0), sets IDs and strings, adds the one interface and reattaches.
  - Switch HID: `Adafruit_USBD_HID` with the HORI Pokken Tournament report descriptor and IDs (0F0D:0092), 1 ms poll, IN + OUT endpoints. 8-byte report: 16 buttons, hat, four centered sticks, vendor byte.
  - XInput: IDs 045E:028E, bcdDevice 0x0114, one interface (FF/5D/01) with the wired 360 pad's 0x21 class descriptor, interrupt IN (32 bytes, 1 ms) and OUT (32 bytes, 8 ms). The class driver (`usbd_app_driver_get_cb`) only opens the endpoints and keeps reading the OUT endpoint (rumble and LED commands, ignored). It stalls class and vendor control requests. 20-byte report; bottom right is the right trigger at 0 or 255.
  - Reports go out only when the state changes and the endpoint is free. A state that couldn't go is retried next pass.
- **Bluetooth:** `ble_pad.cpp` builds its own GATT database with `att_db_util`: GAP (name, gamepad appearance 0x03C4), battery (always 100), device information (manufacturer, model), and HID (protocol mode, one input report with report ID 1, report map, HID information, control point). The report characteristic needs encryption, so hosts pair first. Pairing is "just works" with bonding. BTstack's `hids_device` finds the handles. Sending: `blePadSend()` builds the latest report under `BluetoothLock` and asks for a send slot. `HIDS_SUBEVENT_CAN_SEND_NOW` sends whatever is latest then, so fast changes collapse to the newest state. It asks for a 7.5-15 ms connection interval. The core's JoystickBLE library is not used: it leaks a `malloc` per report and busy-waits.
- **Auto Bluetooth:** if USB isn't mounted 3 s after start, Bluetooth starts. USB stays enabled, and reports go to both if a host appears later.
- **LED** (on the CYW43, so written only when it changes): on = connected, 1 Hz blink = Bluetooth waiting.

## Status

- Compiles (2026-12-21, Arduino-Pico 6.4.0): 473 KB flash, 96 KB RAM. Host test passes.
- Runs on a Pico 2 W (2026-12-24): enumerates on Linux in Switch HID mode, all 12 inputs show up in jstest as listed in [wiring.md](wiring.md#testing), and the wired joystick's four directions are right.
- The USB-C breakout works (2026-12-25): the same enumeration through it as through the micro-USB port.
- Bluetooth pairs with Linux (2026-12-25, BlueZ 5.88) and shows up as a gamepad with 2 axes and 16 buttons. The desktop's pairing wizard failed twice with "Page Timeout", BlueZ's general message for a failed connection. `bluetoothctl` then paired the first time, with `scan le` followed by `pair`. The cause isn't known.
- Planned: battery level and switch position, see [wiring.md](wiring.md#battery-level-and-switch-position-planned). Without the resistors, the firmware could read VSYS on GP29, which the wireless chip also uses, so it can only be read while that chip is idle.
- Still to check: XInput mode on Windows and Linux; Switch HID mode on Windows and a Switch; Bluetooth pairing on Windows and Android, and inputs and reconnecting over Bluetooth on all three; that the HORI descriptor's OUT endpoint is happy without answering.
