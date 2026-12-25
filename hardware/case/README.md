# PiKO case

A 3D-printed case for a Sanwa JLF joystick, eight Happ-style 28 mm screw-in buttons (six in two rows, Start and Select), the Pico 2 W and a USB-C breakout board. It is one open-top body with a sloped wrist rest at the front, and a separate dark top panel screwed onto it. At 248 × 210 × 61 mm the body fits a 256 × 256 mm bed in one piece. The look follows danik's "6-Button Arcade Controller" on MakerWorld; the geometry is drawn from scratch.

**Both parts are printed** (2026-12-22). The USB-C breakout's mounting sizes still come from a photo rather than the real part: see [Check before printing](#check-before-printing).

![The case](case.png)

| From above | From the back, with the USB-C opening |
|---|---|
| ![From above](case_top.png) | ![From the back](case_back.png) |

![Inside, panel off](case_inside.png)

## Files

| File | What | Print |
| --- | --- | --- |
| `PiKO_case_body.stl` | The body | Upright, open side up, 248 × 210 × 55 mm |
| `PiKO_case_panel.stl` | The top panel | Top face down, 238 × 147 × 6 mm |
| `PiKO_case.sc` | The SolidCraft design, with parameters | |
| `PiKO_case.step` | Both parts, for other CAD programs | |

The STLs are already laid on the face they print on. Neither part needs supports:

- **Under the wrist slope:** the inside face is angled at 50°.
- **The ledge the panel rests on:** its underside is angled at 45°.
- **The USB-C opening:** its top is round.
- **The panel:** prints top face down, so the top is the smooth bed side. The recess under the joystick then faces up.

## Layout

Coordinates are in mm from the body's front left corner: x to the right, y away from the player.

| Feature | Where | Size |
| --- | --- | --- |
| Joystick shaft hole | 50, 111 | 24 mm |
| JLF plate recess, under the panel | centered on the joystick | 57 × 99 mm, leaves 4 mm of panel |
| JLF plate screws (countersunk M4, from the top) | 30 / 70, 69 / 153 | 40 × 84 mm pattern |
| Top row buttons | 139, 131 / 179, 141 / 219, 141 | 28 mm |
| Bottom row buttons | 136, 88 / 176, 98 / 216, 98 | 28 mm |
| Select, Start | 80, 179 / 120, 179 | 28 mm |
| Panel screws (countersunk M3) | 12, 68 / 118, 68 / 236, 68 / 12, 131 / 12, 198 / 160, 198 / 236, 198 | into posts in the body |
| Pico 2 W | centered at 198, 175, long side left-right | standoffs 18 mm tall |
| USB-C breakout | centered at x 200, connector against the back wall | posts 6 mm tall |
| USB-C opening | x 200, 12.2 mm above the bottom | 13.5 × 8 mm, round ends |

The six action buttons follow a curved two-row layout like a Vewlix. The left column sits lower, the columns are 40 mm apart so the Happ nuts clear each other, and the rows are 43 mm apart. Start and Select sit at the back, between the joystick and the buttons, out of the way of the playing hand.

The JLF mounting plate is turned with its long side front to back, so the joystick can sit closer to the left edge. A JLF mounts through 5 mm at most, so the panel's underside is recessed to 4 mm where the plate goes.

The panel rests on a 5 mm ledge around the inside of the wall top, and on seven screw posts. A wall ties the middle front post to the slope, so it isn't left standing on its own. The middle left post (12, 131) has a flat on the joystick side, 4 mm from the screw's center, so the JLF's body clears it.

## Hardware

| Qty | Part | For |
| --- | --- | --- |
| 8 | Happ-style 28 mm screw-in button | Panel |
| 1 | Sanwa JLF with JLF-P1 mounting plate | Panel |
| 1 | USB-C breakout (6 pins: VBUS, GND, CC1, CC2, D+, D−) | Back wall |
| 4 | M4 × 10 flat-head (countersunk) screw + nut | JLF plate, from the top |
| 7 | M3 × 12 flat-head self-tapping screw | Panel onto the posts (2.5 mm pilots, 14 mm deep) |
| 4 | M2 × 6 self-tapping screw | Pico onto its standoffs (1.8 mm pilots) |
| 2 | M2 × 5 self-tapping screw | USB-C breakout onto its posts (1.6 mm pilots) |
| 4 | Stick-on rubber feet | Underneath |

## Assembly

1. **Buttons and joystick:** screw the buttons into the panel. Fit the joystick from below, with its mounting plate in the recess, held by the four countersunk screws.
2. **Pico wires:** solder the USB wires to the Pico first, as in [docs/wiring.md](../../docs/wiring.md#usb-c-breakout). D+ and D− go to test pads on its underside, which can't be reached once it is screwed down.
3. **USB-C breakout:** screw it onto its two posts, connector into the opening in the back wall.
4. **Pico:** screw it onto its four standoffs, header pins pointing down. The 18 mm standoffs leave room for Dupont plugs under it.
5. **Wiring:** wire the buttons and joystick as in [docs/wiring.md](../../docs/wiring.md).
6. **Panel:** lay the panel on the ledge and fit the seven countersunk M3 screws.

## Check before printing

| What | Why | Parameter |
| --- | --- | --- |
| The USB-C breakout | Measured from a photo: holes 17 mm apart and 3.3 mm from the connector edge, connector center 3.2 mm above the board's underside. The board's listed size, 21.6 × 12.8 mm, fits. | `usb_hole_sp`, `usb_hole_in`, `usb_c` |

Already checked against real parts (2026-12-22):

| What | Measured | In the case | Parameter |
| --- | --- | --- | --- |
| The JLF plate's screw holes | 82 × 40 mm center to center, slots 8 × 5.5 mm with the long way along the 82 mm side | 84 × 40 mm, within the slots' travel | `jlf_hx`, `jlf_hy` |
| The JLF's body | Reaches 6 mm past its plate's left edge, to about x 17.5 | Flat on the middle left post at x 16 | `post_flat` |
| The Happ nut | 35 mm across | 40 mm button spacing, 5 mm between nuts | `pitch` |
| The Happ button's threaded barrel | 27.65 mm | 28 mm holes | `btn_d` |
| Button depth, microswitch and wires included | About 54 mm from the panel's top surface | 58 mm down to the floor, 4 mm to spare | `H` |

## Parameters

Open `PiKO_case.sc` in SolidCraft, change a parameter and export again. The ones worth changing:

| Parameter | Default | What |
| --- | --- | --- |
| `W`, `D`, `H` | 248, 210, 55 mm | Body size; the panel sits on top |
| `slope_run`, `front_h` | 58, 22 mm | Depth of the wrist slope, height of the front face under it |
| `panel_t` | 6 mm | Panel thickness (long-stem Happ buttons take up to 19 mm) |
| `stick_x`, `stick_y` | 50, 111 mm | Joystick center |
| `btn_dx`, `btn_dy` | 89, 20 mm | First top-row button from the joystick; the others keep their places relative to it |
| `pitch` | 40 mm | Button spacing |
| `fn_dx`, `fn_dy` | 30, 68 mm | Select from the joystick; Start is `pitch` to its right |
| `btn_d` | 28 mm | Button holes |
| `edge_r`, `panel_r` | 4, 2 mm | Round-over on the body's top edges and the panel's top edge |
| `rib_t` | 6 mm | The wall tying the middle front post to the slope |
| `post_flat` | 4 mm | From the middle left screw's center to the flat that clears the joystick body |
| `usb_x`, `pico_x`, `pico_y` | 200, 198, 175 mm | Where the USB-C breakout and the Pico sit |

Checked in SolidCraft (2026-12-21):
- Every hole is where the table above puts it.
- The body and panel don't overlap.
- The model rebuilds with no failing features at `H` 60, `panel_t` 8, `pitch` 39, `edge_r` 3, `slope_run` 62 and `usb_x` 190.
- Both STLs are closed meshes that lie flat on the bed.

Checked again after adding the flat (2026-12-24): the screw holes haven't moved, the body and panel don't overlap, the model rebuilds at `H` 60, `scr_ly` 125 and `post_flat` 5, and the new body STL is closed. A body printed before then needs the middle left post trimmed by about 5.5 mm on the joystick side.
