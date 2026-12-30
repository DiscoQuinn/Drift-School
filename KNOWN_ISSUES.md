# Known limitations and checks still owed

[Handbook](README.md) · [Build evidence](https://github.com/DiscoQuinn/Drift-School/actions/runs/51492577138)

## Current limitations and reported issues

| Area | What to expect | Practical response |
|---|---|---|
| First drive | V45 could leave the car and pointer unresponsive on first load. V46 changes how the launcher enters the school and gives Instructor priority on the skid pad. | Test a cold launch, mouse clicks and drive-away before using Escape. Report whether the pedal bars move and whether the gear indicator changes. |
| Controller at startup | One report of a controller starting to work after opening in-game Controls. Cause unconfirmed. | Check live axes in the launcher, then in the car. If this recurs, record connection order, focus and whether opening Controls helped. Preserve bindings. |
| Instructor footage | All five stations have recordings in V46. Local overrides still take priority. | Park at the matching station and open Instructor. Check for a local override if an older run plays. Use Load my last run for a personal preview. |
| Replays | Ride uses a pitched sample. The ghost uses simplified wheels. Close overlap, clipping, frame rate and sound still need hardware review. | Compare a recorded catch and unwind in both renderers. |
| Shared Windows settings | Two extracted versions can use the same player files. A direct launch can create settings before first-drive setup appears. | Use Options to revisit setup. Test first use with an isolated account. |
| Device mapping | Raw button numbers can overlap across devices. The launcher's axis editor covers steering, throttle and brake. | Test with one device first. Use native calibration for an analog clutch. |
| Reset | The skill tree is shared. Reset moves the score XML aside, while comparison history and recordings remain. | For recovery, close the game and launcher. Preserve the current score file separately. Copy the chosen `school-scores.xml.*.backup` back as `school-scores.xml`. |
| Storage | The quota is per skill and soft. Protected runs, earlier versions, manual traces and incomplete files can exceed it. | Archive important runs separately. Direct game startup skips launcher maintenance. |
| Old labels | Manual recording filenames still use `v25` and coaching history uses `v35`. | Read the header for the actual recorder version. Check dependencies before changing filenames. |
| Coach | A rule can recognize the wrong technique. The final question and suggestion can come from different branches. | Compare the preceding movement, input changes and exercise. A log cannot establish intent. |
| Maintenance | Some menu and lesson headers still own state, detection and presentation together. The project also depends on external source and asset hosts. | Trace the owner before refactoring. Preserve exact dependencies and their notices. |

## Validation matrix

**Passing software checks** cover the 17 native tests, packaged Workshop and launcher self-tests. Isolated local checks exercised camera preferences, simulated simultaneous gamepad input and sample-file retention. These tests cannot establish physical wheel behaviour, live frame timing or teaching quality.

| Open check | Reproduce | Expected observation |
|---|---|---|
| First view | Choose Drive the intro with a fresh start in chase and cockpit views | Setup paint and sign visible, no post in the approach. Check old custom resets separately. |
| Parked prompts | Stop on each colour, select with pad and mouse, drive away | Correct hint, visible cursor and focus, no action from holding Right on approach. Test missing, matching and unrelated recordings. |
| Public download | Signed-out browser, follow the latest Windows release link, extract fully and launch | No account needed to obtain the published ZIP. Verify the hash. |
| New driver | New Windows account, review setup, choose Continue and drive | Chase view, normal border, maximized usable area and correct screen scaling |
| Returning driver | Set a different camera, exit normally and restart | Camera retained, first-drive setup skipped |
| Hardware | Test keyboard plus two pad families, then wheel and pedals. Reconnect between runs. | Correct button positions, axis directions, simultaneous inputs and no duplicate actions |
| Progress | On disposable settings pass the same variation five times, pass again, fail, then try another variation | First gold celebrated once, gold retained, failed streak cleared, variations independent |
| Coach | Start, review, clear, free drive and repeat | Review stops recording. Clear leaves Coach off. No phantom practice session. |
| Assessment | Compare matched runs using the [instructor worksheet](COACHING.md) | Agreement on the first relevant event, useful cue, no correction at 10/10 |
| Handling | Document device, temperature mode, speed, radius and setup. Compare catch and unwind. | Instructor judges the behaviour. Cold/hot grip and abrupt rotation still need validation. |
| Presentation | Check both asphalt surfaces, resize and restore the launcher and game, record frame times on a long run | Readable surfaces and controls. Sustained 60 fps is a target, 120 aspirational. |

For an issue report include the ZIP name, device type, station, gear and direction, starting state, exact steps, expected and observed result, and whether it repeats. Remove local paths and personal data from any excerpt. Record technical failures separately from differences of teaching judgment.
