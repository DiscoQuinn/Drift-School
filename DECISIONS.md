# Why the school works this way

[Handbook](README.md) · [Version history](CHANGELOG.md)

The school is a free practice tool that should stay usable if active development stops. The instructor supplies teaching judgment and assesses driving feel. The software can measure a run and suggest a next attempt. Transfer to real driving remains an open test.

| Decision | Reason | Preserve or revisit |
|---|---|---|
| Replay measured motion | Assistance can move the front wheels differently from the steering input. Engine speed can change with the clutch disengaged. | [V43](V43.md) uses the same capture for both views. Keep the ghost silent and student recordings private. |
| Start with donuts | Holding a circle isolates the relationship between throttle, steering and radius. A transition adds another task. | Test circle feedback before extending it to other exercises. |
| Keep practice open | A student may need to return to a weaker skill or simply explore. | Intro tabs teach the vocabulary. Earned medals do not gate other stations. |
| Use Setup, Initiation, Control and Exit | The book, instructor and software should describe the same experience. | Manji is simulator-specific. Keep additions distinguishable from the original handbook. |
| Separate analysis from conversation | More telemetry once made the debrief sound like a list of readings. | Keep measurements available for diagnosis. Ask about a decision or sensation. On a perfect score, affirm what worked. |
| Third tap clears the review | The driver needs a quiet drive back to the start without accidentally recording again. | Exercise the sequence twice and verify one recording per observed session. |
| Preserve continuous steering as a reference | The instructor reported a meaningful confidence gain in V24. | [Original implementation notes](build-notes/v24-continuous-steering.md) and [comparison runs](build-notes/v24-gain-response-runs4-7.md). Matched trials are required to establish further gains. |
| Keep experimental settings visible | Excessive rotation motivated an adjustable yaw inertia. The selected value is a working calibration. | See [physics](PHYSICS.md). Avoid turning earlier test settings into new defaults through documentation. |
| Use chase view and a bordered maximized window | Keyboard and controller users need a visible car and familiar window controls. | Preserve a returning player's camera. Check the default on a truly new account. |
| One shared progress record | A shared copy may be demonstrated to several students. Profiles add setup work. | Confirm reset, back up scores, preserve hardware and history. Personal accounts remain outside current scope. |
| Separate achievement data from logs | Many donut sessions must not erase a Figure 8 achievement or consume its recording allowance. | The developer chose 64 MiB per group and protected best ten plus latest three as starting values. These are implementation choices, separate from badge rules. |
| Keep V38 handling stable | A maintenance release lets the instructor compare teaching changes without a simultaneous retune. | Verify the changed paths and driving behaviour separately. |

## Recording the next decision

Append the version, question, alternatives considered, evidence, decision maker, tradeoff and smallest test that could change the decision. Mark proposals as proposals. When a decision changes, link the superseding entry. Keep personal session files and private discussion out of public notes.


## V42 | Teach the corner through practice

Preserve first-use controls and the offline handbook. Replace required reading with an optional live corner so students see the movement first. Use a common stationary prompt to keep free driving clear. Ghosts allow full overlap and never award points. Distinguish illustrative guides from recordings. Use existing pressure settings and compare actual handling before promising a direction of effect. See [test plan and source map](V42.md).

## V44 | Keep the student's hands on the controller

The first camera view should show where to drive. The first proposed bay sat above the approach. Driver review placed it directly beside Setup. Move the trigger and start with the paint. Use the existing phase boundaries. A parked shortcut leaves normal driving bindings in place. D-pad navigation skips hidden controls. A missing segment offers reading material instead of treating the whole run as an example of one phase.

[Check the four parts](V44.md) in both cameras and with real hardware. The local input harness covers simulated button edges. Camera framing, classroom usefulness and hardware behaviour need driver review.

The versioned source identifies the exact build. The [maintained guide index](https://github.com/DiscoQuinn/Drift-School/blob/main/GUIDES.md) points at the development branch, where checksums and results can be published after the build completes.

## V45 | Separate the transfer from the catch

Smooth changes of direction could miss the midpoint window while the new slide built angle. We kept the window and used a confirmed change in the sign of body slip. Widening the window would also forgive genuinely late changes. A path crossing alone would reward grip driving. Synthetic checks cover smooth transfers, late changes and grip slaloms in both directions. The [driver test](V45.md) checks whether the coaching matches the experience.

The instructor approved three recordings for public playback. Each contains the measured frame data without the review comments. The package script reads only these three named clips. Full Corner starts at the student starting point. Manji awaits driver review before recording. Local files still take precedence, so use a clean instructor folder when testing the bundled clips.

## V46 | Instructor playback and startup

The intro parking prompt is a driving aid. It should never require a trip to another station to regain control. Defer the launcher shortcut until the event loop is running, refresh input on race activation and keep the skid pad free of the separate Ready binding. The underlying cause of the observed lock still needs confirmation on the affected PC.

All five stations now have approved recordings. Strip review comments and preserve recorded motion. Section playback starts at half speed so the driver can compare pedal and steering changes. A dedicated playback clock preserves the selected speed through replay and never changes live simulation time. Ghosts remain at normal speed.

The yellow tread bands describe wheel heading. Three spokes describe rotation. Parking lights fade near the car so they do not obscure the target. Check overlap and sight lines in both graphics engines. See [V46 tests](V46.md).

V47 uses rigid pedal arms and applied steering for the display. Preserve raw intent separately. Test one guarded intro restart because changing stations restored input in V46. See [V47](V47.md).

## V48 - Menu boundaries and first drive

Retain the two handbook-style home screens and existing course popup layout. Give controls, explanations and travel distinct areas on secondary screens. Use page 7 colours and derive diagram headings from the path. V47 still blocked input for a returning driver. Replace its automatic restart with an approach outside the interaction area and check movement first. Keep driver input separate from assisted front-wheel position. Delay the Eye Lead quiz until after passage so students can read the last letter. [Checks](V48.md)

## V49 parking and focus

Keep parked learning choices on the live HUD. A deliberate navigation input distinguishes selection from applying the handbrake. Use one foreground handoff at launcher startup to avoid taking focus back repeatedly. [Test guide](V49.md)

## V50 in-game contents

Show the single ZEE as information and group course selection with Free drive. Numbered lesson rows use vivid handbook contents colours. Keep both corner directions equally visible. [Test guide](V50.md)
