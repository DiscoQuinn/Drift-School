# V24 continuous steering candidate

Quinn requests a new steering build after describing a changing front/rear balance and rotation feel. Those descriptions are subjective driver observations, not claims of literal transferred grip or moving CG. Do not require holding a prescribed drift angle to test a car whose balance is not established.

Read fresh main51d9a2c6a7e6e9f3e5e3bcecd3260888bd2882fb, README and v23-progressive-understeer-audit.md. This candidate changes steering control only plus UI/telemetry/tests. Tires, suspension, mass/inertia, engine/transmission/diff algorithms, temperature defaults and unlimited school tire life are retained. V23 desktop Workshop executable packaging is retained unchanged. Active user Workshop presets can still alter the car; recorder effective XML remains authoritative.

## How to try
Default is NEW CONTINUOUS on each process launch. Drive normally; report whether initiation/catch/balance/unwind are more predictable. No prescribed angle required. New has substantially more stick authority during slides: old full mode limited full stick to5deg, new full stick requests the configured steer lock (normally45deg) as an OFFSET. Begin with small stick inputs. Actual road-wheel angle is offset plus road baseline, limited by physical lock.

Stop car, open Test Settings, click top-right **Steering** to cycle **V23 ORIGINAL / NEW CONTINUOUS / DIRECT**. Mode changes require planar speed<=.35m/s; physics is paused in the screen. Resume with Apply/Return. All modes use same tire/drivetrain/thermal settings. Old trim control is marked inactive for new/direct; it remains5deg when ORIGINAL selected. New/direct still use Player IN/OUT rates. DIRECT ignores road gain/response and uses same remapped input times lock as an absolute angle request. Native legacy-input bypass remains mode3 if bit11 externally disabled.

## New control law and scope
school_continuous.h is a new control law. Geometry types/inverse linkage from school_leading.h reused; stepLeading itself unchanged for ORIGINAL. New law never reads bodySlip or trimDegrees and has no8–20deg slide-mode blend, no yaw feedback, no torque/throttle/chassis edits. Full stick meaning does not change as angle develops.

1. Reconstruct each loaded front contact's road direction through existing Ackermann/toe geometry. Weight by measured vertical load; no strong leading-wheel preference. Smooth low-speed/forward validity fades ONLY road contribution, not driver authority. No valid forward contact -> road baseline fades to neutral. This behavior is not reverse caster.
2. Apply existing2% continuous deadzone; driver request=u*authority*steerLock at every body angle. Both digital and analog now request the same offset target; digital full press is rate-limited toward full offset, release toward0. IN/OUT180/360deg/s defaults retained.
3. Rate-limit driver offset independently of road reference. Filter road reference with response60ms and existing720deg/s safety ceiling. Road gain scales baseline, not input authority.
4. Sum filtered road reference and driver offset, clip at configured physical lock, slew total command at720deg/s. At lock a requested offset may be unavailable; log clipping explicitly. Zero stick requests zero offset; it does not guarantee maintained drift or zero tire slip due to geometry/lag. This is a controller aid, NOT physical caster/trail/aligning-torque simulation and NOT a requested front-force/yaw equilibrium controller.

Mode switch seeds current wheel command so no instantaneous teleport; selection requires stopped car. Old controller remains its own implementation and settings. New assumes existing input calibration; no curve/calibration rewrite.

## Telemetry
Recorder filenameV24/schema6; existing232 columns retained and8 appended: steering_mode,driver_request_deg,driver_offset_deg,road_baseline_deg,steer_unclipped_target_deg,steer_lock_clip_deg,driver_rate_limited,steering_road_valid. Mode0=ORIGINAL,1=NEW,2=DIRECT,3=legacy input bypass. Modes0/1 request is offset target under their respective mapping; ORIGINAL request based on5deg trim, NEW on full lock. DIRECT request/offset represent direct angle, baseline0. Old player_trim_deg now holds offset for modes1/2; slide_control_blend is0 for new/direct. Actual wheel angles/contact alphas remain in existing columns. Mode3 extra fields other than request are unavailable zeros; valid0. Existing setting2 remains ORIGINAL-only.
Latest driver-update diagnostics are not synchronous with tire-force substeps, and their atomics do not create a coherent physics snapshot. Existing publicbody/postintegration versus force-phase limitation remains. No full momentum/energy closure claim.

## Checks and evidence
continuous_steering.cpp tests: no body-angle/trim dependence; invariant settled offset; dt1/10/20ms agreement; DIRECT full positive/negative span; stationary/reverse/no contact input retained; lock clipping; independent rate bounds; invalid dt/input preservation. Passed locallyC++11. Existing leading_steering,drift_trim,multirate_steering,steering_edges,virtual_steering checks also passed; they are controller/surrogate checks, not driving validation.

Frozen-contact comparison uses exact source and recorded contact/input at43.008s ofV23run1793498570-1. Synthetic body selector only changed, deliberately not a physically consistent car. ORIGINAL settled steer−10.002deg at0/8deg body,−17.926at14,−23.019at20/26. NEW settled steer−9.343atall selector values, road baseline−25.424, playeroffset16.081deg. This proves removed state-dependent input reinterpretation, not better slides. Source and results under research/v24-steering.

Windows CI runs full helper suite and compilation/package including existing Workshop packaged self-test. CI status tracked separately. No actual game playtest was performed here. This candidate is not accepted as an improvement until Quinn's run/feedback show longer usable slides with speed/radius/angle together, controlled unwind and usable throttle/steering.

## Next review
Compare NEW/ORIGINAL/DIRECT with same car and reported configuration. Record freely attempted slides, not demanded fixed angles. Review driver request, applied offset/baseline, lock clipping, contact load and alpha before front-force collapse; separate full-power catch, lift catch, overrotation and controlled unwind. Preserve attempt/exposure/direction/speed differences and driver adaptation. A tire-only comparison follows separately if instability persists. No new automations.
