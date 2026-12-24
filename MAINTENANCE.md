# Finding your way around Drift School

## Rebuild on Windows

Start from the exact commit on the release. The Windows workflow checks out the Speed Dreams revision in SOURCE.md and its submodules, copies overrides into upstream with scripts/apply_overlay.py and generates the stations and graphics. The remaining prepare scripts adapt dependencies, camera reset, assets and ZEE. Edit the tracked sources, never the temporary upstream copy. The workflow runs native helper tests, packages the game, builds the Workshop, compiles all launcher C# files and generates the handbook art. Only a successful self-test may reach publishing. Version.cs supplies the launcher label, generated native header, status label and ZIP name.

## Change one behaviour

| Behaviour | Start here | Follow it to |
|---|---|---|
| Launcher shell and scaling | drift-school/launcher/School.cs | Setup.cs for detection and first-use flow, Handbook.cs for the book and introduction |
| Device feedback | Devices.cs | Preferences.cs for XML, DisplayAndAudio.cs for display and sound |
| Gamepad and keyboard input | legacymenu/racescreens/school_actions.h | school_bindings_store.h loads stored shortcuts and axes. Polling feeds rthumandriver.cpp. Logical SDL buttons are portable, raw button numbers are shared. |
| First camera and window | windows-build.yml patches packaged graph.xml | MainMenuRun in mainmenu.cpp applies the window mode. prepare_school_camera.py handles reset in both renderers. |
| Coach button | school_donut_lesson.h | school_instructor.h selects the three states and converts exercise evidence to a debrief. Keep subjective edits separate from grading. |
| Grades | school_donut_lesson.h and school_station_coach.h | src/interfaces/school_scores.h persists the result. mainmenu.cpp and Workshop skills_tree.py read it. |
| Input recording | school_coach_progress.h | RecordingHistory.cs runs at launcher startup with the game closed. No file scanning in the simulation loop. |
| Automated checks | drift-school/tests and LauncherTests.cs | Synthetic exercise tests, first use, temporary settings, recording selection and handbook checks. Test real hardware separately. |

Native paths above live under overrides/src. Menu code is under modules/userinterface/legacymenu. Avoid editing modules/simu for presentation or recording changes.

## Player files

The game and launcher share Documents/speed-dreams-2.settings. The existence of graph, controls, scores or screen XML identifies an existing player. New settings stay in memory until Continue. An existing player may change individual pages directly.

- config/school-scores.xml alone owns streaks, silver and gold. Reset moves this file to a backup while the game is closed. Restoring the backup with the game closed restores that snapshot.
- config/school-controls.xml adds school shortcuts and bindings to the native driver preferences. Preserve unfamiliar XML entries. The launcher and the game use the same SDL logical order.
- config/graph.xml contains the saved camera. config/maximize-window.txt overrides the legacy desktop-window option.
- telemetry/v35-*.txt remains the coaching comparison history for compatibility. It is independent of achievements.
- telemetry/coach-session-*.csv holds a whole attempt. Use the last verdict and final instructor record. Prior coach-*-passed.csv files are historical only. Keep those and manual recordings. A soft quota allows protected sessions to exceed budget. A direct game start defers cleanup until the launcher next opens.

## Before release

Use an isolated profile for reset testing. Earn five consecutive passes on the same variation, then a sixth. Check that only pass five earns the sticker. Verify a failure resets the streak but retains the sticker. Reset and reopen both score displays. Compare a successful donut, a spin and a linked Figure 8. Verify resource use on a long run. Record actual driving impressions separately from build success.
