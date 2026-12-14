# Drift School V37 • Coaching and skills tree

Extract separately. Start Drift-School.exe for a maximized launcher. Resize or use F11 for borderless. The game defaults to desktop windowed mode even via bin/speed-dreams-2.exe. Clear the desktop window checkbox in the launcher to use the saved game resolution.

Open Setup, Initiation, Control and Exit before advancing. Click an illustration to enlarge it. The route goes from Donuts to Figure 8s and branches to Full Corner and Manji. These are suggested steps. Free driving remains open. The handbook is preserved alongside new simulator diagrams.

On the Skid Pad, tap Coach once to observe, again to review, and again to clear. Review ends recording. The next tap starts a new attempt. A perfect score affirms the skill. Other reviews include a question to think about and a change to try. Entry type and timing are inferred from sampled input and motion.

A pass is 8/10 or better. A sticker needs five consecutive passes in the same variation. The tree shows each skill's best active streak or earned sticker with checkmarks. All scores shows the separate directions and gears. No change to driving physics or medal requirements.

# Drift School V36 • Learning to Drift

Extract in a new folder. Start Drift-School.exe for the launcher or bin/speed-dreams-2.exe for direct play. The shared player profile retains V35 scores and logs. Run the launcher with the game closed. Graphics, audio and input changes save on request and create .v36-backup files for existing settings. Intro and pedal toggles save immediately.

- Select the keyboard or an attached SDL controller/wheel. Click an action and press a key or button. For steering, throttle and brake start at rest, move fully in the requested direction and release. Calibrate both steering directions. Raw button numbers are shared. Use the existing in-game calibration for an analog clutch. Controller camera reset stays on R3.
- Open the offline 2021 SpeedHero Learning to Drift handbook from the launcher or any introduction page. Select a chapter and click to zoom. All 23 spreads are included with permission from the project owner. Artwork and handbook text remain the property of their respective rights holders.
- Tap Coach to start, review and clear. The left column describes the four phases and one change to try. Run data is on the right. Line offset is the travel direction relative to the painted tangent on the pad, or lane heading at the start of the slide. Technique and causes are estimates. Grade rules, car handling and telemetry columns are unchanged. V36 adds an instructor comment at the end of each reviewed session.
- Test a spin under power versus a late catch. Try an early crossover, a corner that straightens, and a broken Manji link. Check the explanation against your replay. Kidney Bean remains the handbook track exercise.

# Drift School V35 coaching playtest

Extract separately and start bin/speed-dreams-2.exe. Enable Coach before approaching a station. Toggle it off to review. Read the next goal below the score. V34 badges are shared. V35 history starts fresh under telemetry/v35-*.txt in the local player profile. No drives are uploaded.

- Donuts: try both directions. A brief setup slide can be superseded before an orbit is established. A shallow dip of up to 0.25 s holds progress without adding angle. Try two laps, then unwind for at least 0.35 s or stop.
- Figure 8: compare the two loop ratings, switch and speed retained. Loop diagnostics use coverage and mean radius error. Overall medals still require the linked exercise.
- Full Corner: follow the wide-inside-wide guide. Top marks also require mean line error within 2.25 m and apex error within 1.75 m. Exit speed is descriptive.
- Manji: compare links, wave width, midpoint timing, gas range and switch speed relative to the preceding cone. Aim for consistent waves before speed.

These are test thresholds. No handling changes. Driving validation pending.

## V34 reference

Extract separately. Launch bin/speed-dreams-2.exe. Toggle Coach on before starting and off to review. The score line gives the reason for a zero. Check the textured campus and painted Full Corner lanes.

Every skid pad coaching session writes a separate coach-session-*.csv in the profile telemetry folder, including approaches and failures. Keep the latest file for review. Lines starting with # are metadata or results. Input columns record mapped driver requests. Compare clutch_input with clutch_cmd for automatic operation. Press and release totals count driver updates since car creation, using a 0.5 clutch threshold. Compare adjacent rows to locate taps. Sampling follows available race frames, with extra rows for button changes. Full physics recordings append the same input columns. Existing best-run archives are retained.

## Previous V33 coaching test

Compare with V32 Beginner Circle build 131. Keep the folders separate and double-click `bin/speed-dreams-2.exe`. Settings and medals still use the shared player profile.

Try second-gear Manji in both directions. Check the eight switch counts, try a broken link, and check that the coach reports zero. Try an early Full Corner initiation and unwind at the physical third-gear exit. The recording centre for donuts is now (675, 200). Handling remains unchanged. Driving validation is pending.

## Historical baseline

## V32 playtest controls

New profiles start in sequential manual. Automatic is under **Settings  Controls  Driving options** and applies on the next drive. Use the **Playtest Guide** on the main menu to reopen the controller diagram and coaching instructions.

On a mapped gamepad, LB/L1 is clutch, RB/R1 is Coach, LT/L2 is brake, RT/R2 is throttle, Y/Triangle looks back, X/Square shifts down, B/Circle shifts up, and A/Cross is handbrake. Select a controller binding in Controls to change it. For a wheel or pedals, select the corresponding axis, move it to full travel, then let it return to rest.

## V32 Donut Coach test

On Skid Pad, click Coaching Off or press Ctrl+J to enable coaching. Use the first-gear donut ring or link the two first-gear figure-eight loops through the crossover. The cue appears when the coach has an observation and the assessment keeps updating as you drive. Stop and click Coach or press Ctrl+K for feedback.

## V30.3 Summer Olsen

Summer Olsen's paved driving line uses the same surface physics as Skid Pad and is classified as asphalt for skid audio. The bundled version has a separate track ID so an installed copy of the original track cannot override it.

## V30.2 Motion Panel

Concept C places the four tire readouts beside their wheels and makes the lower-right panel opaque.

## V30.1 Motion Panel

The smaller driving panel separates tire readings from the car diagram and suppresses the legacy valid-lap warning.

## V30 Training

The Windows package includes ZEE, Skid Pad and Summer Olsen. The skid pad
has 25 m, 50 m, and 100 m diameter gear circles for donuts and figure eights.
Yellow lines mark quarter laps and the figure-eight crossover. The cones
are part of the graphics model. The driving HUD omits the lap timer.

Summer Olsen by Ruediger Weghaupt is distributed under the Free Art License.
The package uses the original archive from the [Speed Dreams asset catalogue](https://www.speed-dreams.net/assets.json).

## V29.1 Settings

Tools now opens without reading live race data. Recording and reference controls remain available during a drive.

## V29 Settings

Settings is shared by the main menu and the paused drive. Controls groups keyboard bindings, controller labels, action shortcuts and access to device calibration. Graphics groups display and overlays. Tuning puts ZEE controls and tire pressures on one page. Audio and Tools have their own tabs. Focus or hover on a control for an explanation.

Additional keyboard defaults: Left Shift clutch, Z downshift, X upshift, H horn and V reset camera. R3 still resets the camera. The old standard E/Q defaults migrate to X/Z. Custom controls are available through the keyboard cells or the existing controller calibration screen from the Controls tab. Vehicle and tire physics are unchanged.

## V28 ZEE controls and setup

Test Settings > ZEE setup changes cold tire pressure independently (front/rear, 20-50 psi), steering lock (Stock / Stock+ / Pro), and yaw inertia while stopped. Alignment response is 0-60 ms in 5 ms steps. Default settings are 2750 kg?m?, gain 0.8, 20 ms, 40/120 deg/s, handbrake 0.4, 35 m yaw plot and fixed 80?C grip.

Keyboard and controller stay active. The existing controls screen sets primary bindings. Record / Logs > Driving keys sets alternate keyboard bindings (arrows, Space, E/Q by default). A standard mapped controller supplies fallback stick, triggers, A handbrake and D-pad right/left for shifts when no controller binding is assigned. R3 resets behind the player's car. The default controller event marker is now D-pad up. Tire-temperature behavior remains a separate investigation.

## V27 ZEE stock reference

ZEE represents the 2003 Canadian Nissan 350Z Performance 6MT. The package calibrates dimensions, mass, weight split, tank, engine output and speed limit, gearbox, final drive, tire sizes, cold pressure, rotor diameters, steering lock and drag coefficient. The engine map is estimated between the published peaks. The game LSD is an approximation for the stock viscous differential. The V26 inertia presets remain available for A/B testing. Tire force curves, suspension, steering linkage and measured yaw inertia remain validation items.

## Z35 yaw inertia test

The experimental **Test Settings > Yaw inertia** control opens while stopped. The scale spans 0-5000 kg?m?. Zero selects the configured original (1,137 kg?m? on the reference setup). **Test target (1700)** selects the first comparison value. The CSV `yaw_inertia_kgm2` field reports the inertia used for wheel-force yaw response. Compare the same skidpad entry and handbrake tap at both settings.

## Download and drive

**[Download the Windows test package (137 MB)](https://github.com/DiscoQuinn/Drift-School/releases/download/windows-test-46200475396-1/Drift-School-Windows.zip)**

[Release details and checksum](https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-46200475396-1). This repository is private: sign into GitHub as **DiscoQuinn** or an account with repository access.

Reissued 28 November 2026: V25 game + V25.1 replay viewer, retaining V24 handling. The cold-build time limit and download publishing were repaired; game handling/defaults are unchanged. The ZIP is now a Release asset, rather than a temporary Actions artifact.

Verified: successful Windows compilation, 13 helper tests, 4 replay tests, packaged Workshop/replay self-test and release upload. Actual driving/teaching suitability still needs Quinn's review.

V25 adds the numeric BODY DRIFT angle and native replay. V25.1 locks the replay car nose up. These changes are review tools, not another handling revision.

To record: **Record / Logs > Start recording**. To review: **Record / Logs > Replay saved log**. The existing CSV.GZ is also the replay source.

## One next test - no new physics change

Drive freely and establish whether you still recognize V24's improvement. You do not need to hold a prescribed drift angle.

**Test settings reset on a fresh game process launch.** Startup gain is 1.0 / response 60 ms / fixed-temperature grip at 80 C. Gain 0.9 was an experiment, not a saved default.

A **proposed comparison setup**, matching prior promising runs:
- Steering **NEW CONTINUOUS**; road follow gain **0.9**.
- Response **60 ms**, then compare **20 ms** while holding the other choices fixed.
- Rear differential **LOCKED**; temperature grip **BYPASS** for that comparison.
- Record the effective car configuration; do not silently apply a new Workshop preset.

This is a provisional reference, not an accepted best setup or a new default. The shipped gain remains 1 / response 60 ms. Prior attempts differed in speed, angle and driver adaptation; 20 ms vs 60 ms is unresolved.

**Success:** repeatable initiation, catch, sustained slide and controlled unwind, with speed/radius/body angle together in the intended 0-45 degree range. Fewer spins alone is not success.

## What we know

- Quinn reported a substantial confidence improvement with V24 steering; this remains the baseline to preserve.
- Gain 0.9 produced promising examples; it has not been established as universally best.
- Temperature grip loss did not explain the selected catches reviewed with applied grip multiplier 1.
- Tire combined-slip response, steering-force balance and drivetrain effects remain investigation topics, not a completed diagnosis.
- Compilation and render tests do not establish real-world handling or school readiness.

## How we keep this obvious

1. Start each session with **CURRENT STEP / LAST RESULT / NEXT ACTION**.
2. Keep one candidate and one current question visible; park other ideas.
3. Separate **Quinn's driving feedback** from **car/game limitations**.
4. End each session by updating this page and [PROJECT_STATE.json](PROJECT_STATE.json).
5. A build is accepted for handling only after Quinn evaluates it. A tool update does not count as a handling improvement.

**Current backlog:** new tire/mass/suspension retunes, extra workshop features, lesson builder, badges, automated student scoring and 3D replay. Revisit after the driving baseline is established.

## Continue here or in another coding chat

Read this page, [AGENTS.md](AGENTS.md), [PROJECT_STATE.json](PROJECT_STATE.json), and the latest linked checkpoint before changing anything. Source, scripts and checkpoints are saved in this repository; do not rely on one long conversation.

- [Latest handling comparison](build-notes/v24-gain-response-runs4-7.md)
- [V25/V25.1 use and verification](build-notes/v25-telemetry-replay.md)
- [Reorganization checkpoint](build-notes/project-restart-2026-11-28.md)
- [Older front-page history](build-notes/project-history-readme.md)
- [Source reconstruction and licensing](SOURCE.md)

Based on Speed Dreams 2.4.2, pinned upstream plus repository overrides. Default car: Kanagawa Z35 GT-S (non-GT-R). Keep the source/license material with redistribution.

## Beginner Circle test
This isolated test groups the four Skid Pad exercises inside a 380 m marked
circle. The station shapes, gear lines and Manji spacing are preserved.
The flat track surface remains underneath the surrounding scenery for recovery.
The menu backgrounds use the handbook's grid, checker marks and accent colors.
Windows compilation and in-game verification are pending.
