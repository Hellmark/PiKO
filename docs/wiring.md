# Wiring

Every input is a plain switch between a GPIO pin and GND. The firmware turns on the Pico's internal pull-ups, so there are no resistors or other parts: a pressed switch reads as low. Each button and each lever direction gets its own signal wire, and all the other terminals share ground wires chained from switch to switch.

## Pico 2 W pins

All inputs are on the Pico's left header (USB end at the top, looking at the components), between GND pins, so every wire lands on one row of pins.

| Pico pin | GPIO | Input |
| --- | --- | --- |
| 3 | GND | ground chain for the lever |
| 4 | GP2 | Up |
| 5 | GP3 | Down |
| 6 | GP4 | Left |
| 7 | GP5 | Right |
| 8 | GND | ground chain for the top row |
| 9 | GP6 | Top row, left |
| 10 | GP7 | Top row, middle |
| 11 | GP8 | Top row, right |
| 12 | GP9 | Bottom row, left |
| 13 | GND | ground chain for the bottom row |
| 14 | GP10 | Bottom row, middle |
| 15 | GP11 | Bottom row, right |
| 16 | GP12 | Start |
| 17 | GP13 | Select |
| 18 | GND | ground chain for Start, Select and Home |
| 19 | GP14 | Home (optional button) |

One ground wire to the whole panel works just as well; the four GND pins only keep the chains short. The case has no Home button, so GP14 stays unconnected.

## Buttons

As seen from the player:

```
            Top row:     [ L ] [ M ] [ R ]
Lever       Bottom row:  [ L ] [ M ] [ R ]
```

| Panel button | XInput | Switch | Bluetooth (Android/Linux name) |
| --- | --- | --- | --- |
| Top left | X | Y | X (button 4) |
| Top middle | Y | X | Y (button 5) |
| Top right | RB | R | R1 (button 8) |
| Bottom left | A | B | A (button 1) |
| Bottom middle | B | A | B (button 2) |
| Bottom right | RT | ZR | R2 (button 10) |
| Start | Start | + | Start (button 12) |
| Select | Back | − | Select (button 11) |
| Home | Guide | Home | Home (button 13) |

The lever is the d-pad in every mode (a hat switch for the Switch and Bluetooth).

## Connecting

- **Buttons:** a Happ-style button's microswitch has its terminals marked COM, NO and NC. The signal wire goes on NO and the ground chain on COM; NC stays empty. The terminals take 4.8 mm (.187") quick-disconnects.
- **Lever (Sanwa JLF):** the 5-pin harness carries ground plus one wire per direction; the JLF's small board is marked with which pin is which. Each switch closes when the lever is pushed *away* from it, which is why the tester check below matters more than any label.
- **Pico end:** use a Pico 2 W with header pins and female Dupont (2.54 mm) crimp housings on the wires, so the Pico can be unplugged and swapped. Soldering straight to the pin holes also works.
- **Check directions:** after wiring, open a gamepad tester (on Windows `joy.cpl`, on Linux `jstest-gtk`, or any browser gamepad tester) and push the lever each way. If two directions are swapped, swap their wires at the Pico. If the lever is mounted turned 90°, all four directions rotate: move the wires round to match.

## USB-C breakout

The case's USB port is a small USB-C breakout board on the back wall, not the Pico's own micro-USB socket. It needs four wires to the Pico:

| Breakout pin | Pico 2 W | Where it is on the Pico |
| --- | --- | --- |
| VBUS | VBUS | pin 40, the corner pin next to the micro-USB end |
| GND | GND | pin 38, or any other GND pin |
| D+ | TP3 | test pad underneath, near the micro-USB end |
| D− | TP2 | test pad underneath, next to TP3 |
| CC1, CC2 | not connected | |

- **CC pins:** the breakout's two 5.1 kΩ resistors (marked 512) already sit on CC1 and CC2. They tell a USB-C host to power the stick, so USB-C to USB-C cables work.
- **Test pads:** the Pico has no header pins for its USB data lines, only test pads on its underside. Check TP2 and TP3 against the test-pad table in the Pico 2 W datasheet: swapped D+ and D− stop it working.
- **Soldering:** use thin wire (26-30 AWG). Tin each pad, then tack the wire on quickly so the pad doesn't lift. Keep D+ and D− short and twisted loosely together. In the case they need only a few centimeters.
- **Strain relief:** put a dab of hot glue or tape over the wires near the test pads. Those pads tear off easily if a wire gets pulled.
- **One cable at a time:** the micro-USB socket shares VBUS with the breakout. Never plug cables into both.
- **Testing:** hold BOOTSEL and plug a USB-C cable into the breakout. The Pico showing up as a USB drive means power and data are right. Try the plug both ways round.
