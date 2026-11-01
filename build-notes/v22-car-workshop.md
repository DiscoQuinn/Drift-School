# V22 native Car Workshop candidate

First working editor implementation, requested by Quinn. Uses existing systems; no handling changes without an applied preset. V21 unlimited human tire life, thermal policy and steering/differential algorithms remain in place.

## Use
1. Start game. Main menu **Workshop** opens an editor in the default browser. **Profile folder** opens the game's writable user folder.
2. Choose any of eight tabs. Gray is installed original; teal is edited. Changes listed beneath the visual. Save/load JSON projects; Revert all restores the installed original in the editor.
3. Either use **Choose profile folder** and select the exact folder opened by the game, then **Save active XML to folder** (supported Chromium browsers), or **Export active XML** and copy the downloaded `workshop-active.xml` into that folder.
4. Restart game and start a new lesson. This avoids stale race/config caches. Record a run; effective configuration is included in CSV comments.
5. To return to stock V21 settings, remove `workshop-active.xml`, restart game and start a new lesson. Editor Revert all alone does not remove an already active file.

Opening editor, changing fields, or exporting a JSON project does not alter the running car. This first version is a browser window launched by the game, not a native in-game editing screen. No local server or automation. Presets apply at configuration time, not live mid-slide.

## Available and deferred
- Tires: individual wheel stiffness, dynamic-friction shape parameter and mu. Longitudinal and lateral pure-slip previews share native shape. Independent curves require a model change and are deliberately absent. Wheel selector selects preview.
- Mass: dry car mass, CG height, front/rear and left/right weight repartitions, mass-repartition coefficient (inertia input). Fuel remains separate. CG schematic is not a yaw-centre predictor.
- Front/rear suspension: native springs, slow/fast dampers, bellcrank, travel, anti-roll scalar, roll-centre height; wheel camber, ride height, lateral position, pressure, width, rim diameter and aspect ratio. Displayed wheel-rate unit helper preserves the corrected mass-based legacy conversion.
- Steering: native wheel toe; existing school lock/Ackermann fixed policy remains unchanged and identified. No unsupported pivot/KPI/roll-centre geometry solver or editable wheel offset is fabricated.
- Engine: existing torque points 0–8000 RPM at 500 RPM steps and rev limiter. Native higher points retained untouched; editor limiter capped at8000. Preview is source torque curve, not delivered wheel torque.
- Transmission: six forward gear ratios; differential tab has final drive.
- Differential: native max-slip bias and locking-input-torque scale, with positive-drive LSD rate preview. OPEN/LSD/LOCKED selection stays in existing game Test Settings and takes precedence. No preload/ramp model added.

109 allowed numeric fields. Bounds are editor guardrails, not realism guarantees. Suspension/steering visuals are explicitly schematic, not computed linkage geometry. No physical simulation is run by the page. Tire-curve comparison to measured data is still the prior research work, not newly validated by this editor.

## Validation and handoff
Generator reproducible in `drift-school/workshop/build.py`; UI/schema and stub checks alongside. Checked current main243045b0 before development. Native header C++11 compile and rejection tests pass; all eight JS render branches, edit comparison and XML generation pass with DOM stubs. XML parsed independently and contains only intended changed field. Chromium installation returned truncated downloads, so no browser screenshot or Windows runtime claim. CI compile/package tracked separately.

Next runtime checks: open both menu links; read installed units; change only mass, confirm recorder effective mass; remove preset and restart to confirm restoration; apply one spring change, verify wheel-rate helper and runtime setting; test JSON save/load and file-picker support on Quinn's browser. Keep changes isolated for physics diagnosis. Do not change multiple car systems to seek an unmeasured cure for snap.

## Windows compiler repair
Run41254625745 on35bc6bc failed in legacymenu with MSVC C2026 (school_workshop_ui.h line23): the embedded page exceeded the compiler's individual string-literal limit. All preceding dependency/helper/configure steps passed; simuv5 compiled. Generator now emits separate 4000-character raw literals appended at runtime, with UTF-8 byte-limit checks. The seven chunks reconstruct the exact same page, verified byte-for-byte; no UI/physics behavior changes. Native C++11 stub checks and all eight JS rendering paths still pass. Corrected Windows build must verify actual MSVC compile and package upload.
