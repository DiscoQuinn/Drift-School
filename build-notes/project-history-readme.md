# Drift School

A free drift-school project based on Speed Dreams 2.4.2.

Default vehicle: **Kanagawa Z35 GT-S (`sc-kanagawa-z35gts`), non-GT-R**, initially with unchanged physics and tires.

## First playable milestone

A Windows build with a simple Car / Lesson / Drive menu and a Settings button, launching solo free practice with the Z35. Show `F1 - Controls & Help` at the top left below 5 km/h.

## Status

- [x] Initial in-game menu implementation
- [x] Independent lesson-definition format (free practice initially)
- [x] Speed-dependent help prompt and boundary tests
- [x] Complete Linux compilation
- [ ] Visual/menu-to-driving test
- [x] Successful Windows compilation and packaging (v9)
- [ ] Windows playtest

## Later

- [ ] Longitudinal/lateral G-meter and input telemetry
- [ ] Simplified pause/restart flow
- [ ] Lesson layouts, cones, boundaries and starting conditions
- [ ] Assessment, grades and badges
- [ ] Shareable replay, slow motion and annotations
- [ ] Tire/suspension measurements and moving yaw reference
- [ ] Better default road car and validated tire tuning
- [ ] Torque-curve import / Desktop Dyno workflow
- [ ] Additional school lessons and controlled-input scenarios
- [ ] Community content and multiplayer/tandem

Chrono is parked; Drift Academy was rejected after driving evaluation. NIRA remains a separate investigation.

Build success is not physics validation. Quinn has driven the Windows test packages.

Current recording candidate: see [v10 recording instructions and limits](build-notes/v10-recording.md).



Current diagnostic candidate: **v17**, bounded player trim around leading-tire road direction during a slide, with fixed 80 C grip default. See [candidate notes](build-notes/v17-tire-diagnostics.md). Windows build and runtime verification are tracked separately; compilation does not validate driving feel.

Current candidate: **V22 Car Workshop**. Eight tabs edit existing native parameters, with baseline comparisons and XML presets. See [workshop instructions and limitations](build-notes/v22-car-workshop.md).

Current candidate: **V23 native Car Workshop executable**. Workshop launches the bundled desktop app; eight tabs, comparisons and direct preset saving. See [native workshop instructions](build-notes/v23-native-workshop.md). Supersedes V22 browser editor.

Current driving candidate: **V24 continuous steering comparison**. Default NEW uses one driver-offset rule across all drift angles. Stop and use Test Settings > Steering for V23 ORIGINAL / NEW CONTINUOUS / DIRECT. See [V24 instructions and limits](build-notes/v24-continuous-steering.md). Tire and drivetrain settings retained.

Current review candidate: **V25 telemetry replay + numeric body drift angle**. From Record / Logs choose Replay saved log. Native read-only 2D pose replay uses the existing CSV, with delivered/mapped throttle, wheel headings, pause, sample stepping and slow motion. Not original gameplay video or a 3D replay. V24 handling/defaults preserved. See [instructions](build-notes/v25-telemetry-replay.md).
