# PiKO case

A 3D-printed case for a Sanwa JLF lever, six 30 mm buttons, Start and Select (24 mm), and the Pico 2 W. At 285 × 170 × 65 mm it is too wide for a 256 × 256 mm bed. So it is two closed boxes, each with its own base plate, bolted together through their side walls at a seam between the lever and the buttons. The seam's top edges are chamfered into a small V-groove, so the join reads as a line on purpose.

**First draft, not printed yet.** The JLF screw spacing in particular is an assumption: see [Check before printing](#check-before-printing).

![The closed case](case.png)

| From above | Inside, base plates off |
|---|---|
| ![From above](case_top.png) | ![Inside](case_inside.png) |

![The base plates, with the Pico's standoffs](case_base.png)

The yellow patches in the renders are a fault of SolidCraft's viewer on flat faces, not the parts. The exported STLs check clean: watertight, and every triangle faces outward.

## Files

| File | What | Print |
| --- | --- | --- |
| `PiKO_case_left.stl` | Left box: lever, Pico side | Top face down, 138 × 170 × 62 mm |
| `PiKO_case_right.stl` | Right box: buttons, Start, Select | Top face down, 147 × 170 × 62 mm |
| `PiKO_case_right_home.stl` | The right box with a hole for the optional Home button | Instead of the one above |
| `PiKO_base_left.stl` | Left base plate with the Pico standoffs | Flat, 138 × 170 × 21 mm |
| `PiKO_base_right.stl` | Right base plate | Flat, 147 × 170 × 3 mm |
| `PiKO_case.sc` | The SolidCraft design, with parameters | |
| `PiKO_case.step` | All four parts, for other CAD programs | |

The STLs are already laid on the face they print on. The boxes print upside down, so the top is the smooth bed side. Every hole and opening then prints without supports: the button and screw holes are in the bed layer, and the USB window's top is a 12 mm bridge.

## Layout

Coordinates are from the lever's center, x to the right and y away from the player.

| Feature | Where | Size |
| --- | --- | --- |
| Lever shaft hole | 0, 0 | 24 mm |
| JLF plate screws (countersunk M4, from the top) | ±42, ±20 | 84 × 40 mm pattern |
| JLF dust-washer recess, under the top | 0, 0 | 40 mm, 1.5 mm deep |
| Top row buttons | 98, 18 / 132, 27 / 168, 27 | 30 mm |
| Bottom row buttons | 95, −20 / 129, −11 / 165, −11 | 30 mm |
| Select, Start | 133, 70 / 168, 70 | 24 mm |
| Home (optional) | 98, 70 | 24 mm |
| Seam between the halves | x = 63 | two 3 mm walls |
| Pico 2 W | center line x = −50, USB to the back | standoffs 18 mm tall |

The buttons are a curved two-row layout like a Vewlix: the left column sits lower, and each column is 34-36 mm from the next and 38 mm between rows. The top is 3 mm, the middle of the 2-4 mm range Sanwa snap-in buttons grip. Under the lever a 2 mm pad thickens it to 5 mm, the most the JLF allows. The dust washer slides in a recess cut 1.5 mm into that pad.

## Hardware

| Qty | Part | For |
| --- | --- | --- |
| 4 | M4 × 12 flat-head (countersunk) screw + nut | JLF mounting plate, from the top |
| 4 | M4 × 12 screw + nut + washers | Bolting the two halves together through the seam walls |
| 8 | M3 × 10 flat-head self-tapping screw | Base plates into the corner bosses (2.5 mm pilots, 12 mm deep) |
| 4 | M2 × 6 self-tapping screw | Pico onto its standoffs (1.8 mm pilots) |
| 4+ | Stick-on rubber feet | Under the base plates |

## Assembly

1. Snap the buttons into the right box and fit the lever to the left box: its mounting plate goes up against the pad under the top, held by the four countersunk screws.
2. Wire everything as in [docs/wiring.md](../../docs/wiring.md). The buttons' wires pass to the left box through the 60 × 30 mm passage in the seam walls.
3. Screw the Pico onto the left base plate's standoffs, USB end to the back, with its header pins pointing down. The 18 mm standoffs leave room for Dupont plugs under it.
4. Bolt the halves together through the four seam holes. Both boxes are still open underneath, so the nuts are easy to reach.
5. Screw on the base plates. The micro-USB socket lines up with the window in the back wall.

## Check before printing

| What | Why | Parameter |
| --- | --- | --- |
| The JLF plate's screw spacing | No source available here gave it in numbers; 84 × 40 mm is from the plate's 95 × 53 mm size and the usual pattern. Measure the plate, center to center. | `jlf_hx`, `jlf_hy` |
| The dust washer's size | The recess assumes up to 40 mm across and 1.5 mm thick | `washer_d`, `washer_t` |
| The Pico's USB socket height | The window is centered 23.4 mm above the case bottom: 18 mm standoffs, 1 mm board, socket center 1.4 mm above the board | `standoff_h` |

## Parameters

Open `PiKO_case.sc` in SolidCraft, change a parameter and export again. The ones worth changing:

| Parameter | Default | What |
| --- | --- | --- |
| `W`, `D`, `H` | 285, 170, 65 mm | Outside size; each half has to stay within the print bed |
| `stick_l`, `stick_f` | 75, 75 mm | Lever center from the left and front edges |
| `seam_x` | 63 mm | Where the halves split, right of the lever |
| `btn_x`, `btn_y` | 98, 18 mm | Top-left button; the other buttons keep their places relative to it |
| `ss_y` | 70 mm | Start / Select / Home row |
| `btn_d`, `small_d` | 30, 24 mm | Button holes |
| `wall` | 3 mm | Walls and top |
| `jlf_hx`, `jlf_hy` | 84, 40 mm | JLF plate screw spacing |
| `home_btn` | 0 | 1 cuts the Home hole; or pick the configuration row "Home button" / "No Home button" |
| `standoff_h`, `pico_x` | 18, −50 mm | Pico height and position; the USB window follows |

Checked in SolidCraft (2026-12-21):
- Hole positions and sizes match the table above.
- The four parts don't overlap.
- The model rebuilds with no failing features at `W` 295, `D` 180, `btn_x` 102, and at `wall` 3.5 with `home_btn` 1.
