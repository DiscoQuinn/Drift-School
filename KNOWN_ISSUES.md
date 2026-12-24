# Known limitations and checks still owed

[Handbook](README.md) · [Build evidence](https://github.com/DiscoQuinn/Drift-School/actions/runs/51492577138)

## Confirmed limitations in V38

| Area | What to expect | Practical response |
|---|---|---|
| Shared Windows settings | Two extracted versions can use the same player files. A direct launch can create settings before first-drive setup appears. | Use Options to revisit setup. Test first use with an isolated account. |
| Device mapping | Raw button numbers can overlap across devices. The launcher's axis editor covers steering, throttle and brake. | Test with one device first. Use native calibration for an analog clutch. |
| Reset | The skill tree is shared. Reset moves the score XML aside, while comparison history and recordings remain. | For recovery, close the game and launcher. Preserve the current score file separately. Copy the chosen `school-scores.xml.*.backup` back as `school-scores.xml`. |
| Storage | The quota is per skill and soft. Protected runs, earlier versions, manual traces and incomplete files can exceed it. | Archive important runs separately. Direct game startup skips launcher maintenance. |
| Old labels | Manual recording filenames still use `v25` and coaching history uses `v35`. | Read the header for the actual recorder version. Check dependencies before changing filenames. |
| Coach | A rule can recognize the wrong technique. The final question and suggestion can come from different branches. | Compare the preceding movement, input changes and exercise. A log cannot establish intent. |
| Maintenance | Some menu and lesson headers still own state, detection and presentation together. The project also depends on external source and asset hosts. | Trace the owner before refactoring. Preserve exact dependencies and their notices. |

## Validation matrix

**Passing software checks** cover the 16 native helpers, packaged Workshop and launcher self-tests. Isolated local checks exercised camera preferences, simulated simultaneous gamepad input and sample-file retention. These tests cannot establish physical wheel behaviour, live frame timing or teaching quality.

| Open check | Reproduce | Expected observation |
|---|---|---|
| Public download | Signed-out browser, follow the V38 ZIP link, extract fully and launch | No account needed to obtain the published ZIP. Verify the hash. |
| New driver | New Windows account, review setup, choose Continue and drive | Chase view, normal border, maximized usable area and correct screen scaling |
| Returning driver | Set a different camera, exit normally and restart | Camera retained, first-drive setup skipped |
| Hardware | Test keyboard plus two pad families, then wheel and pedals. Reconnect between runs. | Correct button positions, axis directions, simultaneous inputs and no duplicate actions |
| Progress | On disposable settings pass the same variation five times, pass again, fail, then try another variation | First gold celebrated once, gold retained, failed streak cleared, variations independent |
| Coach | Start, review, clear, free drive and repeat | Review stops recording. Clear leaves Coach off. No phantom practice session. |
| Assessment | Compare matched runs using the [instructor worksheet](COACHING.md) | Agreement on the first relevant event, useful cue, no correction at 10/10 |
| Handling | Document device, temperature mode, speed, radius and setup. Compare catch and unwind. | Instructor judges the behaviour. Cold/hot grip and abrupt rotation still need validation. |
| Presentation | Check both asphalt surfaces, resize and restore the launcher and game, record frame times on a long run | Readable surfaces and controls. Sustained 60 fps is a target, 120 aspirational. |

For an issue report include the ZIP name, device type, station, gear and direction, starting state, exact steps, expected and observed result, and whether it repeats. Remove local paths and personal data from any excerpt. Record technical failures separately from differences of teaching judgment.
