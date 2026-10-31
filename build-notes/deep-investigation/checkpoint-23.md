# Checkpoint23: v16 package verified and ranked experiment sequence

Fresh main 0e0231f128219923304f87f570a991af030f094e, README/checkpoint22 reviewed. Authorized v16 run41153244425 completed success. Uploaded game artifact13024371265, 125283918bytes, unexpired; source915eb4b37410f04ac00c3f4f237a3bfb1ddc188e; digest864350f7af65dc1c628833f8009b56ba5a9db64be9b1ff90be23266bf9075f24. Diagnostics13024136541. Verified API status/metadata, not downloaded Windows runtime or playtested.
https://github.com/DiscoQuinn/Drift-School/actions/runs/41153244425/artifacts/13024371265

## Ranked experiments
1. Test existing v16 BYPASS versus ORIGINAL with fixed80, same gear/surface/direction. Alternate order to limit adaptation. Equal-duration attempts in each mode and each direction; annotate lifts and catches. Outcome: sustained angle/speed/radius intervals, initiation opportunity counts and yaw reversals. Hypothesis low-throttle crossing overwrite contributes to some catches; constant-throttle counterexample prevents universal explanation.
2. Instrument exact per-substep axle moments, wheel torques and contact states (checkpoint18). Essential before force-aware steering retune. Compare ordinary road aim against controlled nonzero front slip in reproducible coupled simulation; optimize sustained equilibrium/control, not zero tracking error. No chosen offset yet: +/-5deg can produce substantial force and sign must follow turn direction/contact geometry.
3. Isolate combined-slip longitudinal/lateral allocation and force relaxation in a stand-alone tire harness with load, pressure, speed and slip histories. Resolve exact macro first. Validate transient dynamics against accessible appropriate tire tests before changing game model.
4. Suspension response measurement with verified SI coefficients, pitch/roll travel and damper operating branch. Current wheel rates6.125/5.736kgf/mm, ratio included. Previous lbf assumption invalid; no spring multiplier justified.
5. Separate thermal states only after above mechanical experiments: contact/surface/bulk distinction supported; quantitative street-tire time constants and pressure coupling not calibrated. Keep fixed80 as diagnostic baseline; never claim it models real heating.

## Confidence and incomplete coverage
High confidence source facts: gear-change throttle intervention exists; hard rear HB overwrite exists; SLOWGRIP selects multiple behaviors; parser lbs conversion; one lumped thermal state. Strong descriptive evidence: V15 high-angle maintenance remains short; constant-throttle front force collapse occurs.
Medium causal hypotheses: road aim erodes needed front moment in selected catches; wheel-speed overwrite contributes during lifts; combined-slip recovery too sharp relative to intended tire.
Unresolved: exact energy/momentum conservation, differential/reflected inertia, macro time dependence, complete profile/assist audit, matched speed strata, real245tire calibration, measured thermal response. No full-engine audit or realistic handling certification.
