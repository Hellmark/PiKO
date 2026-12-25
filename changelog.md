# Changelog

## 2026-12-25

PiKO works through its USB-C port and pairs over Bluetooth with Linux. docs/wiring.md gains an optional LiPo battery on an Adafruit backpack, with the Schottky diode that keeps USB power out of the battery, an on/off switch and the checks to make before connecting it. It also has a plan for showing the battery level and the switch position, which isn't built yet. The USB-C section now explains what the Linux kernel log shows for each wiring fault, including a solder bridge at TP3 that kept the computer from seeing PiKO at all, and the testing section lists the Bluetooth button numbers.

The manufacturer name PiKO sends over USB and Bluetooth is now Hellmark. The USB IDs stay as they were, because the Switch and Windows recognize the controller by them, so tools that look the maker up by ID still show Hori or Microsoft.

## 2026-12-24

The firmware runs on a Pico 2 W for the first time: Linux sees it as a Switch-layout gamepad, and all twelve inputs, then the wired joystick, show up where they should. docs/wiring.md now covers what came up while wiring it: which microswitch terminal is which, the joystick's five pins and how to find them on a different joystick, how to group the nine ground wires, what each input shows in jstest, and what the common wiring faults look like.

The case README now says both parts are printed, and lists the Happ button's measured sizes: the nut is 35 mm across, which leaves 5 mm between nuts at the 40 mm spacing, and the 27.65 mm barrel goes in the 28 mm holes. Only the USB-C breakout's hole positions and connector height are left to measure.

The case's middle left screw post has a flat on the side facing the joystick, because the JLF's body ran into it on the first print. The screw stays where it was, with the flat 4 mm from its center (`post_flat`), and the post still prints without supports. The panel is unchanged, so panels already printed still fit.

## 2026-12-22

Two of the case's open measurements are checked against real parts, and neither changes the model. The JLF plate's screw holes are 82 × 40 mm apart, and their 8 × 5.5 mm slots take up the difference to the case's 84 × 40 mm. The buttons reach about 54 mm below the panel's top surface with switches and wires on, and the case has 58 mm. The Happ nut and the USB-C breakout's hole positions and connector height still need measuring; the breakout's listed board size of 21.6 × 12.8 mm fits.

## 2026-12-21

First firmware for the Pico 2 W. It reads a joystick and nine buttons (six in two rows, Start, Select and an optional Home) wired straight to GPIO pins with internal pull-ups, with an eager 5 ms debounce that adds no delay to a press. Over USB it is either a Switch-layout HID gamepad, which the Nintendo Switch and PCs both accept, or an XInput (Xbox 360) controller for Windows games. The mode is picked by holding a button while plugging in and is remembered. With no computer or console on the cable it becomes a Bluetooth LE gamepad after three seconds, or at once with Select held. Holding Start while plugging in opens the UF2 bootloader for updates. The wiring and button layout are in docs/wiring.md, and a host test checks the debouncing and the report for each mode.

A 3D-printed case designed in SolidCraft, in hardware/case/. It is 285 × 170 × 65 mm, split into two closed boxes bolted side by side at a seam between the joystick and the buttons, so every part fits a 256 mm print bed. The left box holds the Sanwa JLF on a 5 mm pad with a dust-washer recess, and its base plate carries the Pico on 18 mm standoffs behind a USB window in the back wall. The right box has the six buttons in a curved two-row layout plus Start and Select, and an optional Home hole is one parameter away. The STLs come laid on their print faces, and the JLF screw spacing still needs measuring against a real plate.

The case is redrawn as one open-top body with a sloped wrist rest and a separate dark top panel screwed onto it, in the style of danik's 6-Button Arcade Controller on MakerWorld. At 248 × 210 × 61 mm the body prints in one piece on a 256 mm bed, and neither part needs supports, since the inside of the slope and the ledge the panel rests on are angled at 50° and 45°. The panel takes eight Happ-style 28 mm screw-in buttons in place of Sanwa snap-ins, with Start and Select at the back between the joystick and the buttons, and the JLF plate sits in a recess under it that leaves the 4 mm the joystick needs. The USB port is now a USB-C breakout board on posts behind an opening in the back wall, wired to the Pico's VBUS, GND and D+/D− test pads, and the Pico moves next to it on its 18 mm standoffs. docs/wiring.md covers the breakout and the Happ microswitches, and the case README lists what still needs measuring against real parts: the Happ nut, the button depth, the JLF screw spacing and the breakout's holes.
