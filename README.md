# SpeedHero Drift School

A free Windows companion to the real drift school. Take a ZEE onto the Skid Pad, try a donut around a cone and ask the coach to review what happened. The offline handbook connects the exercises to the language used on a track day.

**[Latest Windows download](https://github.com/DiscoQuinn/Drift-School/releases/latest)** · [Release procedure](https://github.com/DiscoQuinn/Drift-School/blob/main/RELEASING.md)

**[Download V43 for Windows](https://github.com/DiscoQuinn/Drift-School/releases/download/windows-test-51995462365-1/Drift-School-V43-Windows.zip)** · [Release and checksum](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-51995462365-1) · [Source](https://github.com/DiscoQuinn/Drift-School/tree/054a20c023495ac8a37972308e6b8f03bcd39daa) · [Record a run and ride along](V43.md)

Record a donut with Coach, review it and clear the feedback. Open **Pause > Instructor > Load my last run**. Choose Ride along for recorded wheel motion and engine sound, or Drift with ghost for a silent target. No personal recordings are bundled.

Previous build · [V42 Windows](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-51703267669-1) · [First drive](V42.md)

Previous build · **[Download V39 for Windows](https://github.com/DiscoQuinn/Drift-School/releases/download/windows-test-51549380130-1/Drift-School-V39-Windows.zip)** · [Release and checksum](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-51549380130-1) · [Source used to build the ZIP](https://github.com/DiscoQuinn/Drift-School/tree/65924f54c2135915b2eca01fbe53b77d8acec51a) · [Coaching checks](V39.md)

The highlighted phase identifies the main problem. Read the question, then try the suggested change. The optional mission statement is in Launcher → Options → About / Our mission.

Previous build · **[Download V38 for Windows](https://github.com/DiscoQuinn/Drift-School/releases/download/windows-test-51492577138-1/Drift-School-V38-Windows.zip)** · [Release and checksum](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-51492577138-1) · [Source used to build the ZIP](https://github.com/DiscoQuinn/Drift-School/tree/f63984a55600c7f1e6b677fa4fec94342913fe68)

## Your first drive

1. Extract the entire ZIP into its own folder. Open **Drift-School.exe**. Use **Test and map controls** to check the steering direction, pedals and buttons. Choose **Continue** to save. Returning players can open **Options**.
2. Leave the intro on for a guided tour. Open all four parts of a drift to unlock Next. You can also open the handbook directly. After the tour choose the Skid Pad.
3. Drive freely. For a review, tap **Coach** before your approach, tap again to see the feedback and once more to clear it. Use RB/R1, F12 or the on-screen button. The next tap starts a separate recording.
4. Read the left side first. Pick one change to try. Use the numbers on the right to check what you felt.

New players get a chase camera and a maximized window with borders. Press V or R3 to reset the view. Direct entry through `bin/speed-dreams-2.exe` bypasses the launcher. Versions share personal settings even when extracted separately. Resetting the skills tree affects everyone using those settings.

## Developer handbook · V38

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

V43 is a playtest build. The automated checks cover software behaviour. Real handling and student learning still need independent review. The handbook and artwork are included with permission. Retain the original notices and review the terms for each component when redistributing.
