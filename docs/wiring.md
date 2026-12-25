# Wiring

Every input is a plain switch between a GPIO pin and GND. The firmware turns on the Pico's internal pull-ups, so there are no resistors or other parts: a pressed switch reads as low. Each button and each joystick direction gets its own signal wire, and all the other terminals share ground wires chained from switch to switch.

## Pico 2 W pins

All inputs are on the Pico's left header (USB end at the top, looking at the components), between GND pins, so every wire lands on one row of pins.

| Pico pin | GPIO | Input |
| --- | --- | --- |
| 3 | GND | ground chain for the joystick |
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
Joystick    Bottom row:  [ L ] [ M ] [ R ]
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

The joystick is the d-pad in every mode (a hat switch for the Switch and Bluetooth).

## Connecting

Wire in stages and test each one over the Pico's own micro-USB port, leaving the USB-C breakout for last: the bare Pico first, then the buttons, then the joystick. The numbers to expect are under [Testing](#testing).

### Pico end

- **Plugs or solder:** use a Pico 2 W with header pins and female Dupont (2.54 mm) crimp housings on the wires, so the Pico can be unplugged and swapped. Soldering straight to the pin holes also works.
- **Room underneath:** a Dupont plug on a header takes about 16.5 mm of the case's 18 mm standoffs. Use thin, flexible wire (26-28 AWG) that can bend sharply where it leaves the plug.
- **Mirrored pins:** pin 1 is at the top left with the USB end up and the components facing you. Seen from underneath, where the plugs go on, that row is on the right.
- **Wire length:** about 30 cm lets the panel lie flat beside the case while it is still connected.

### Buttons

A Happ-style button's microswitch has three terminals. They take 4.8 mm (.187") quick-disconnects.

| Terminal | Not pressed | Pressed | Goes to |
| --- | --- | --- | --- |
| COM | | | ground |
| NO (normally open) | open | connected to COM | the button's GPIO pin |
| NC (normally closed) | connected to COM | open | nothing |

If the markings are hard to read, use a multimeter on continuity: the pair that beeps only while the button is held is COM and NO. The panel is mirrored when working on it from behind, so label the Pico end of each wire.

### Joystick

The joystick has five pins: one ground shared by all four directions, and one pin per direction. The joystick this was first built with, from one end of its connector:

| Joystick pin | Input | Pico pin |
| --- | --- | --- |
| 1 | Ground | 3 |
| 2 | Left | 6 |
| 3 | Right | 7 |
| 4 | Down | 5 |
| 5 | Up | 4 |

Another joystick, or the same one turned another way in the panel, can have a different order, so check rather than trusting the table or the wire colors:

- **Ground:** normally one of the two end pins. With a multimeter on continuity, it beeps with exactly one other pin for each direction the joystick is held, a different one each time.
- **Directions:** connect the other four pins to Pico pins 4-7 in any order, push the joystick each way and look at the tester. Move the wire of any direction that shows up as another one.
- **Only one direction works:** the wrong pin is connected as ground.

### Grounds

There are nine ground wires, one from each button and one from the joystick. All the Pico's GND pins are connected inside, so any of them will do. Grouping them keeps a loose joint from taking out every input at once:

| Grounds | Pico pin |
| --- | --- |
| Joystick | 3 |
| Top row, 3 buttons | 8 |
| Bottom row, 3 buttons | 13 |
| Start and Select | 18 |
| USB-C breakout | 38 |
| Battery backpack, if fitted | 28 |

- **Chained:** one wire runs from COM to COM along the group, then from the last button to the Pico. The buttons in the middle have two wires in one quick-disconnect.
- **Separate wires:** twist the group's ends together with one short wire to the Pico, solder and cover with heat shrink, or use a 5-way splicing connector (Wago 221 style).

The current is well under 1 mA in total, so thin wire is plenty.

## Testing

Use a gamepad tester: `jstest-gtk` on Linux, `joy.cpl` on Windows, or any browser gamepad tester. Touching a jumper from a GND pin to an input's pin works as a press, so the Pico can be checked before anything is wired. In the default USB mode, jstest shows:

| Pico pin | Input | jstest |
| --- | --- | --- |
| 4 | Up | axis 5, negative |
| 5 | Down | axis 5, positive |
| 6 | Left | axis 4, negative |
| 7 | Right | axis 4, positive |
| 9 | Top left | button 0 |
| 10 | Top middle | button 3 |
| 11 | Top right | button 5 |
| 12 | Bottom left | button 1 |
| 14 | Bottom middle | button 2 |
| 15 | Bottom right | button 7 |
| 16 | Start | button 9 |
| 17 | Select | button 8 |

Buttons 4 and 6 are the Switch's L and ZL, which PiKO doesn't have. XInput numbers the buttons differently.

Over Bluetooth, jstest shows:

| Input | jstest |
| --- | --- |
| Up / Down | axis 1, negative / positive |
| Left / Right | axis 0, negative / positive |
| Top left / middle / right | buttons 3 / 4 / 7 |
| Bottom left / middle / right | buttons 0 / 1 / 9 |
| Select / Start | buttons 10 / 11 |

In the default USB mode `lsusb` lists PiKO as `0f0d:0092 Hori Co., Ltd PiKO Arcade Stick`. That is expected: it uses the USB IDs of a HORI pad that the Switch accepts, and `lsusb` looks the maker up by ID. The kernel log and other programs that read the name from PiKO itself show Hellmark.

| Problem | Likely cause |
| --- | --- |
| A button shows pressed until it is pushed | Its signal wire is on NC instead of NO |
| One button does nothing | Its signal wire is loose or on the wrong terminal |
| A button and all those after it on a chain do nothing | The ground chain is broken just before that button |
| The wrong number lights up | Two signal wires are swapped at the Pico |
| The Pico always shows up as a USB drive | Start is on NC, or its signal wire is shorted to ground |

## USB-C breakout

The case's USB port is a small USB-C breakout board on the back wall, not the Pico's own micro-USB socket. It needs four wires to the Pico:

| Breakout pin | Pico 2 W | Where it is on the Pico |
| --- | --- | --- |
| VBUS | VBUS | pin 40, the corner pin next to the micro-USB end |
| GND | GND | pin 38, or any other GND pin |
| D+ | TP3 | test pad underneath, near the micro-USB end |
| D− | TP2 | test pad underneath, next to TP3 |
| CC1, CC2 | not connected | |

- **CC pins:** the breakout's two 5.1 kΩ resistors (marked 512) already sit on CC1 and CC2. They tell a USB-C host to power PiKO, so USB-C to USB-C cables work.
- **Test pads:** the Pico has no header pins for its USB data lines, only test pads on its underside. Check TP2 and TP3 against the test-pad table in the Pico 2 W datasheet: swapped D+ and D− stop it working.
- **Soldering:** use thin wire (26-30 AWG). Tin each pad, then tack the wire on quickly so the pad doesn't lift. Keep D+ and D− short and twisted loosely together. In the case they need only a few centimeters.
- **Strain relief:** put a dab of hot glue or tape over the wires near the test pads. Those pads tear off easily if a wire gets pulled.
- **One cable at a time:** the micro-USB socket shares VBUS with the breakout. Never plug cables into both.
- **Before plugging in:** with a multimeter, check that VBUS and GND aren't shorted together, and that D+ and D− aren't either.
- **Testing:** hold BOOTSEL and plug a USB-C cable into the breakout. The Pico showing up as a USB drive means power and data are right. Try the plug both ways round.
- **If it doesn't show up:** with no sign of power, check VBUS and GND. If the LED starts blinking slowly after about 3 seconds, PiKO has power but no data, so D+ and D− are swapped or one is loose. On Linux, `sudo dmesg -w | grep -i usb` shows more while plugging in:

| It shows | Likely cause |
| --- | --- |
| Nothing | A cable that only carries power, or D+ not connected or shorted to ground. TP3 is close to the micro-USB connector's grounded metal, so look for a solder bridge there. |
| A new low-speed USB device, then errors | D+ and D− are swapped |
| A new full-speed USB device, then errors | D− is loose, or a joint is poor |
| `new full-speed USB device`, then `PiKO Arcade Stick` | It works |

## Battery (optional)

A single-cell LiPo battery on an [Adafruit LiIon/LiPoly Backpack for Pro Trinket](https://www.adafruit.com/product/2124) runs PiKO over Bluetooth without a cable, and charges through the USB-C port. Wire the backpack separately: its pins are laid out for a Pro Trinket, so it doesn't stack on a Pico. Finish and test the USB-C breakout first.

| Backpack pin | Pico 2 W |
| --- | --- |
| 5V | VBUS (pin 40), joined to the breakout's VBUS wire |
| G | any GND pin, such as pin 28 |
| BAT | through a 1N5817 Schottky diode to VSYS (pin 39) |

```
backpack BAT ────[     |▌]──── Pico pin 39 (VSYS)
                    silver band
```

- **The diode is required.** Without it, USB power goes straight into the battery. Its silver band faces the Pico. A 1N5818 or 1N5819 works too. Cover it and its leads with heat shrink.
- **Pin 40:** splice the backpack's 5V wire into the breakout's VBUS wire partway along, rather than reheating the joint on the Pico.
- **Neighboring pins:** keep solder off pin 36 (3V3 output), which battery or USB power can damage, and pin 37 (3V3_EN), which turns the Pico off when it touches ground.
- **On/off switch:** cut the thin trace between the backpack's two boxed holes and wire a switch that stays in position across them, not a momentary button. On a 6-pin on/on switch, use one middle pin and the outer pin next to it. It only disconnects the battery: PiKO still runs from USB, and the battery still charges, with it off.
- **Battery:** a single 3.7 V LiPo with built-in protection. Check that its plug has + and − the same way round as the backpack, because brands differ.
- **Charging:** 100 mA as it comes. Soldering the jumper on the back raises it to 500 mA, for batteries of 500 mAh or more.
- **Where it goes:** keep the battery and the backpack away from the screw tips and from the end of the Pico opposite the micro-USB connector, where the antenna is. There is only about 4 mm under the buttons.

Check with a multimeter, with USB and the battery both disconnected:

| Mode | Probes | Should |
| --- | --- | --- |
| Diode | red on BAT, black on pin 39 | read about 0.15-0.3 V |
| Diode | swapped | read much higher, or "OL" |
| Continuity | pin 39 or pin 40 to GND | not beep steadily (a short chirp is normal) |
| Continuity | pin 39 to pin 40 | not beep |
| Continuity | the backpack's two boxed holes | beep only with the switch on |

Then power it up in stages: USB alone, then the battery alone, then both. On the battery alone, the Pico's LED starts blinking slowly after about 3 seconds, while it waits for Bluetooth.

### Battery level and switch position (planned)

Not built yet. The firmware always reports the battery as 100%, and with USB plugged in nothing shows whether the switch is on. There are two ways to add it:

| | Firmware only | Firmware and two resistors |
| --- | --- | --- |
| Extra parts | none | two 100 kΩ resistors |
| Battery level over Bluetooth, on battery | yes | yes |
| Battery level with USB plugged in | no, the Pico only sees USB power | roughly, since charging makes it read high |
| Switch position with USB plugged in | no | yes |

The resistors are the better choice. They halve the battery's voltage, because the Pico's inputs can't take more than 3.3 V:

```
backpack BAT ──[100k]──┬──[100k]── pin 33 (AGND)
                       │
                  pin 31 (GP26)
```

Connect them to the backpack's side of the diode, not the side with the silver band. The level would show in the computer's or phone's Bluetooth settings. It is an estimate, since voltage only roughly follows how full a battery is.

The Pico's own LED can't be seen with the case closed, so a small LED in the back wall could show the state instead: on while running, blinking when the battery is low. It needs an LED, a resistor and a small hole in the case.
