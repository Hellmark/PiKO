# Changelog

## 2026-12-21

First firmware for the Pico 2 W. It reads a lever and nine buttons (six in two rows, Start, Select and an optional Home) wired straight to GPIO pins with internal pull-ups, with an eager 5 ms debounce that adds no delay to a press. Over USB it is either a Switch-layout HID gamepad, which the Nintendo Switch and PCs both accept, or an XInput (Xbox 360) controller for Windows games. The mode is picked by holding a button while plugging in and is remembered. With no computer or console on the cable it becomes a Bluetooth LE gamepad after three seconds, or at once with Select held. Holding Start while plugging in opens the UF2 bootloader for updates. The wiring and button layout are in docs/wiring.md, and a host test checks the debouncing and the report for each mode.
