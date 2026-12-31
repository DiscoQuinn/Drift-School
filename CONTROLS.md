# Controls and personal settings

[Handbook](README.md) · [Trace an input](TELEMETRY.md)

## Default bindings

| Action | Keyboard | Mapped gamepad |
|---|---|---|
| Steer | Left / right arrows | Left stick |
| Throttle / brake | Up / down arrows | RT / R2 and LT / L2 |
| Clutch | Left Shift | LB / L1 |
| Handbrake | Space | A / Cross |
| Shift down / up | Z / X | X / Square and B / Circle |
| Look back | No school shortcut by default | Y / Triangle |
| Reset camera | V | R3, fixed |
| Coach | F12 | RB / R1 |
| Horn | H | L3 |
| Pause | Escape | Start |
| Reset car / save start | Backspace / Home | D-pad down / Back |
| Mark a recording event | Insert | D-pad up |

A new driver uses sequential shifting. Switch to automatic in the game's driving options. Existing assignments may differ. The two sets of defaults live in [Devices.cs](drift-school/launcher/Devices.cs) and [school_actions.h](overrides/src/modules/userinterface/legacymenu/racescreens/school_actions.h). Change and test both together.

## Parked instructor controls

Stop on a colour or inside a mint-bordered bay for about two thirds of a second. Finish any recording, clear Coach and leave Eye Lead or Ghost first.

| Screen | Gamepad | Keyboard or mouse |
|---|---|---|
| Parked prompt | D-pad Right | Enter or click Instructor |
| Instructor | D-pad to move, A to choose, B to drive | Click a visible action or Escape to drive |
| Ride | A to replay, B to return | Enter to replay, Escape to return |
| Pause or resume playback | X | Space |
| Slower or faster | D-pad Left or Right | Left or Right arrow |

The gold marker tracks the gamepad selection. With a matching segment, **Watch this part** starts selected. Otherwise the handbook is selected for that phase. The pointer appears while the parked prompt is available. O toggles the driving cursor preference. Test custom D-pad assignments for conflicts.

## Check a controller before driving

1. Open **Test and map controls** during setup, or **Controls** from the launcher. If you connected a device after opening the page, scan again before editing.
2. Select the device. Hold steering, throttle and clutch together. Each corresponding row should respond. A pedal should be at rest with your foot off it and approach full travel at the end.
3. To change a button, select the action and press one button alone. To map an axis, begin at rest, move fully and return. Teach each steering direction separately. A partly depressed pedal at the start gives a false rest point.
4. Choose **Save and return**. On first use also choose **Continue**. For an analog clutch use the in-game calibration. The launcher handles four axis assignments, covering left, right, throttle and brake.
5. Verify the in-car indicators. If input looks right there but the car responds differently, compare request and command in [telemetry](TELEMETRY.md) before changing the handling.

## Why two controllers may behave differently

SDL maps known controllers by function. A logical south button can follow the same hand position across different labels. An unmapped joystick may use a raw button number shared across devices. Two peripherals can both expose button 1. Axis calibration records a device GUID, axis, rest and end. Two identical devices may share a GUID.

In the game, the first attached mapped pad supplies the default steering and triggers. Configured axes can override these. Button polling checks multiple devices. When diagnosing a conflict, test one device, then add the others. The launcher can light several inputs together but expects a single button for assignment.

## File ownership

All paths below are relative to `Documents/speed-dreams-2.settings/`. Close the game before editing settings.

| File | Owner and use |
|---|---|
| `config/school-setup.txt` | First-drive completion marker. Any existing graph, screen, controls or scores XML can also bypass first drive. |
| `config/school-controls.xml` | School keys, actions, logical or raw buttons and calibrated axes. Old E/Q shift defaults migrate unless explicitly customized. |
| `drivers/human/preferences.xml` | Native driver settings and legacy joystick assignments. A raw number here alone cannot establish the active school binding. |
| `config/graph.xml` | Saved camera and graphics. The packaged Player defaults use camera head list 1 and camera 0. |
| `config/screen.xml`, `config/sound.xml` | Display and audio preferences. |
| `config/maximize-window.txt` | Maximized game window. Falls back to the older `desktop-window.txt` setting. F11 controls launcher presentation separately. |
| `config/school-intro.txt`, `config/student-inputs.txt` | Intro starting area and input overlay preferences. |

[Setup.cs](drift-school/launcher/Setup.cs) detects an existing player. [Preferences.cs](drift-school/launcher/Preferences.cs) stages new-player XML changes until Continue. Files are saved individually. For a clean test, use a disposable Windows account. Extracting another ZIP leaves the original profile in use.

Launcher Graphics > Input HUD stores 80, 100 or 120 in config/input-hud-scale.txt. Missing or invalid settings default to Medium. See [V47](V47.md).

[V48](V48.md) shows assisted front wheel heading on the wheel and steering intent with the cyan marker. Start by driving forward into the bay. After an Eye Lead answer, use A or Enter to continue and B or Escape for Pause.

## V49 parking and focus

While parked, navigate with the D-pad then A, Tab then Enter or click. Drive away to dismiss the card. D-pad reset and marker actions yield to navigation inside the parked card. [Test guide](V49.md)
