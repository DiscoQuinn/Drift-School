# SpeedHero Drift School

A free Windows companion to the real drift school. Take a ZEE onto the Skid Pad, try a donut around a cone and ask the coach to review what happened. The offline handbook connects the exercises to the language used on a track day.

**[Latest Windows download](https://github.com/DiscoQuinn/Drift-School/releases/latest)** · [Release procedure](https://github.com/DiscoQuinn/Drift-School/blob/main/RELEASING.md)

**[Download V47 for Windows](https://github.com/DiscoQuinn/Drift-School/releases/download/windows-test-52669772626-1/Drift-School-V47-Windows.zip)** | [Release and checksum](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-52669772626-1) | [Exact build source](https://github.com/DiscoQuinn/Drift-School/tree/7c2ced445fc490e1da0af3ba9ff07388d3f52d01) | [V47 test guide](V47.md)

## Submenu integration study

This branch tests the [secondary menus and pause layout](MAINTENANCE.md#submenu-design-and-regression-checks) against the V47 baseline. It does not replace the Windows download. The two home screens and driving overlays retain their existing design.

[Windows preview check](https://github.com/DiscoQuinn/Drift-School/actions/runs/52714317516) passed 17 native tests and the Workshop and launcher self-tests. The launcher cover and grid matched the baseline byte for byte. Visual review, live navigation and integration testing remain open.

## V47 Windows test

[First drive and input display checks](V47.md). Try Graphics > Input HUD before launch.

## Your first drive

1. Extract the entire ZIP into its own folder. Open **Drift-School.exe**. Use **Test and map controls** to check the steering direction, pedals and buttons. Choose **Continue** to save. Returning players can open **Options**.
2. Choose **Drive the intro** to park beside Setup. Stop on each colour and use D-pad Right, Enter or the Instructor button. The D-pad moves, A selects and B returns. The handbook stays available offline.
3. Drive freely. For a review, tap **Coach** before your approach, tap again to see the feedback and once more to clear it. Use RB/R1, F12 or the on-screen button. The next tap starts a separate recording.
4. Read the left side first. Pick one change to try. Use the numbers on the right to check what you felt.

New players get a chase camera and a maximized window with borders. Press V or R3 to reset the view. Direct entry through `bin/speed-dreams-2.exe` bypasses the launcher. Versions share personal settings even when extracted separately. Resetting the skills tree affects everyone using those settings.

## Watch your own run

After clearing Coach, open **Pause → Instructor → Load my last run** in the same session. Ride along shows recorded inputs and engine response. Drift with ghost gives you a silent target. **Watch this part** needs footage that crosses the selected colour. V47 includes all five instructor recordings. Park at a station and open Instructor. Stop on a Four Parts colour for half-speed replay. See [Recording a run](V43.md).

## Developer handbook

| If you want to… | Start here |
|---|---|
| Follow one button press to a saved result | [Architecture and data flow](ARCHITECTURE.md) |
| Find the file responsible for a change | [Maintenance map](MAINTENANCE.md) |
| Reconstruct the Windows build or run the checks | [Build and test guide](BUILDING.md) · [Upstream sources](SOURCE.md) |
| Configure a device or trace an input | [Controls and settings](CONTROLS.md) |
| Understand how the instructor judges a run | [Coaching and scoring](COACHING.md) |
| Interpret a recording | [Telemetry dictionary](TELEMETRY.md) |
| Investigate how the ZEE handles | [Physics and calibration](PHYSICS.md) |
| Understand why a choice survived | [Decision record](DECISIONS.md) |
| Check what is unfinished | [Known issues and validation](KNOWN_ISSUES.md) |
| Find an earlier version | [Selected release history](CHANGELOG.md) · [Project state](PROJECT_STATE.json) |

V47 is a playtest build. The automated checks cover software behaviour. Real handling and student learning still need independent review. The handbook and artwork are included with permission. Retain the original notices and review the terms for each component when redistributing.
