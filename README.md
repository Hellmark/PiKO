# PiKO

A Raspberry Pi Pico based arcade joystick: a Sanwa JLF-style lever, eight Happ-style 28 mm buttons (six in two rows plus Start and Select), and a Pico 2 W as the encoder, behind a USB-C port. It works as a wired USB controller (Switch-layout HID or XInput) or as a Bluetooth LE gamepad.

| Part | Where |
| --- | --- |
| Firmware (Arduino-Pico) | [firmware/PiKO/](firmware/PiKO/) |
| Wiring, pin map, button layout | [docs/wiring.md](docs/wiring.md) |
| 3D-printed case (SolidCraft) | [hardware/case/](hardware/case/) |
| Building and development notes | [docs/development.md](docs/development.md) |
| Changes | [changelog.md](changelog.md) |

## Modes

Hold a button while plugging the stick in to pick a mode. USB modes are remembered for the next time.

| Hold while plugging in | Mode | For |
| --- | --- | --- |
| Top left | XInput (Xbox 360 controller), remembered | Windows games, Steam, Linux |
| Bottom left | USB HID gamepad, Switch layout, remembered | Nintendo Switch, PC DirectInput, Linux, macOS, Android over USB |
| Select | Bluetooth this time, even with a computer on USB | |
| Start | Firmware update: the Pico shows up as a USB drive | |
| Nothing | The last USB mode (USB HID the first time) | |

With no computer or console on the cable (a phone charger or power bank), the stick switches to Bluetooth by itself after 3 seconds. Pair it as "PiKO" from the computer's or phone's Bluetooth settings; it needs no code. It reconnects to the last paired host by itself.

The Pico's LED is on while a host is connected and blinks slowly while Bluetooth waits for one.

## Updating the firmware

Hold Start while plugging in (or hold the Pico's BOOTSEL button), and copy the `.uf2` file onto the drive that appears. Building it is described in [docs/development.md](docs/development.md).

## License

GPLv3, see [LICENSE](LICENSE).
