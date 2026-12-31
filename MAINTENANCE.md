# Finding your way around Drift School

[Developer handbook](README.md) · [Architecture](ARCHITECTURE.md) · [Build steps](BUILDING.md)

## Start with a symptom

**The instructor said the wrong thing.** Capture the exercise, final score and first point where the review disagrees with what the driver felt. Read [the rubric](COACHING.md) before changing a threshold. Search for the exact sentence in `school_instructor.h`. Check the final branch assigning that field, then look upstream for the event that triggered it. Add a synthetic example in `station_coach.cpp` before changing the rule.

**The driver lost progress.** Back up the score XML. Check which variation was attempted, whether the result was scored and whether the save succeeded. Compare the reader in the menu with the Workshop reader. Never repair a score by deleting session logs.

**A future expansion adds an exercise.** Trace the full path below before making it available. Adding a painted lane alone will not make the coach recognize it.

| Responsibility | Where to look |
|---|---|
| Physical space and starting positions | [Pad generator](scripts/create_skidpad.py), [starts](scripts/prepare_skill_starts.py), [shared geometry](overrides/src/interfaces/school_training.h) |
| Detection and grading | [Station evaluator](overrides/src/modules/userinterface/legacymenu/racescreens/school_station_coach.h) and [circle evaluator](overrides/src/modules/userinterface/legacymenu/racescreens/school_donut_lesson.h) |
| Student vocabulary and feedback | [Parked hints](overrides/src/modules/userinterface/legacymenu/racescreens/school_instructor_view.h) and [instructor](overrides/src/modules/userinterface/legacymenu/racescreens/school_instructor.h) |
| Persistent keys and both displays | [Score store](overrides/src/interfaces/school_scores.h), [game menu](overrides/src/modules/userinterface/legacymenu/mainscreens/mainmenu.cpp) and [Workshop](drift-school/workshop/skills_tree.py) |
| Recording recognition and protection | [Retention rules](drift-school/launcher/RecordingHistory.cs). A new instructor label needs an explicit classification. |
| Regression tests | [Station cases](drift-school/tests/station_coach.cpp), [score tests](drift-school/tests/skill_progress.cpp), [input tests](drift-school/tests/coach_inputs.cpp) and [launcher](drift-school/launcher/LauncherTests.cs) |

## Rebuild on Windows

Start from the exact commit on the release. The Windows workflow checks out the Speed Dreams revision in SOURCE.md and its submodules, copies overrides into upstream with scripts/apply_overlay.py and generates the stations and graphics. The remaining prepare scripts adapt dependencies, camera reset, assets and ZEE. Edit the tracked sources, never the temporary upstream copy. The workflow runs native helper tests, packages the game, builds the Workshop, compiles all launcher C# files and generates the handbook art. Only a successful self-test may reach publishing. Version.cs supplies the launcher label, generated native header, status label and ZIP name.

## Change one behaviour

| Behaviour | Start here | Follow it to |
|---|---|---|
| Launcher shell and scaling | drift-school/launcher/School.cs | Setup.cs for detection and first-use flow, Handbook.cs for the offline book, school_demo_menu.h for the in-game lesson |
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

- `config/school-scores.xml` alone owns streaks, silver and gold. Reset moves this file to a backup while the game is closed. Restoring the backup with the game closed restores that snapshot.
- config/school-controls.xml adds school shortcuts and bindings to the native driver preferences. Preserve unfamiliar XML entries. The launcher and the game use the same SDL logical order.
- config/graph.xml contains the saved camera. config/maximize-window.txt overrides the legacy desktop-window option.
- `telemetry/v35-*.txt` remains the coaching comparison history for compatibility. It is independent of achievements.
- `telemetry/coach-session-*.csv` holds one observation session that can contain multiple attempts. Use the last verdict and final instructor record. Prior `coach-*-passed.csv` files are historical only. Keep those and manual recordings. A soft quota allows protected sessions to exceed budget. A direct game start defers cleanup until the launcher next opens.

## Where changes tend to break

| Change | Companion check |
|---|---|
| Add a telemetry column | Match the header and both row writers, then verify the replay parser, tests and [column reference](TELEMETRY.md). |
| Change the order of control actions | Saved XML contains numeric identifiers. Migrate existing mappings and check the launcher, native menu, HUD and player guide. |
| Change a station key | Update both score readers and migrate prior achievements. A display name can change without renaming the key. |
| Edit feedback | Test the final question and action together with a known run. Check perfect and unscored paths independently. |
| Change release identity | Check Version.cs, both generated headers, status text, release name and what happens to older logs. Version matching excludes previous recordings from cleanup. |

## Before release

Run `python scripts/check_handbook.py` from the repository root before pushing a build. Set the launcher version, prepare the matching V-number guide and changelog row, then set PROJECT_STATE.json to the source snapshot for that version. Keep the last verified release under `previous_release` while building. Link players to the stable Latest download. After verification, add the exact release object, update the [guide index](https://github.com/DiscoQuinn/Drift-School/blob/main/GUIDES.md) and run the check again. Use documentation commits with [skip ci]. Keep the build tag on its original commit.

Use an isolated profile for reset testing. Earn five consecutive passes on the same variation, then a sixth. Check that only pass five earns the sticker. Verify a failure resets the streak but retains the sticker. Reset and reopen both score displays. Compare a successful donut, a spin and a linked Figure 8. Verify resource use on a long run. Record actual driving impressions separately from build success.

## Submenu design and regression checks

Keep the launcher home, game home, driving HUD and on-course dialogs independent of the secondary menu theme. Use a clear primary action, a quieter explanation and a separate adjustment area. Preserve the original handbook artwork. The solid fields sampled from handbook page 7 are Setup blue `#00B6FF`, Initiation cyan `#00FEFE`, Control green `#00FF41` and Exit yellow `#FFE501`. Keep Art.Phase and the native pressure-label ink in sync. The station car points along its route, with cones at the centres of tangent Figure 8 rings.

- Start on both home screens and compare the cover, photos, type and stripes with the previous version.
- Inspect setup, bindings, graphics, audio, the handbook, skills, scores and quit. Verify keyboard, pad and mouse return paths, including first-run settings.
- Pause on the school pad. Visit each of six destinations, check left and right against the driver's direction, resume, and check the Eye Lead and Instructor toggles. Confirm station art and actions disappear outside the pad.
- Test the stationary pressure controls and moving lock. Compare cold pressures before and after, then check every settings tab including advanced pages.
- Compare restored and maximized windows at 4:3, 16:10, 16:9 and ultrawide. Confirm readable focus, unobstructed help, and no clipping on long device names.

## V49 parking and focus

Run the demo navigation test for five bays. Check cold launches, intentional Alt-Tab, releasing held controls, 4:3 and widescreen displays, help toggling, replay, handbook, Eye Lead eligibility and drive-away dismissal. Check the four separate phase hints too. [Test guide](V49.md)

## V50 in-game contents

Keep the six native chapter rows aligned with the generated home stripes. Check header placement, two-sided faces, parked hit regions, and remaining screen space across aspect ratios. [Test guide](V50.md)
