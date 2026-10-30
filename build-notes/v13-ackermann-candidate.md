# v13: reduced Z35 Ackermann comparison

User approved3..6deg difference; selected4.5deg nominal at full45deg primary lock. Leading wheel retains45deg, trailing40.5deg. Existing toe(+0.1deg left/-0.1deg right) remains: actual full-lock headings approximately45.1/40.4deg, gap4.7deg. Difference is NOT fixed4.5deg across all steering positions; it smoothly grows from0 at centre.

## Why this comparison

Quinn reports v12 catches earlier/more predictably but front tires remain mismatched during higher-speed slides. In v12 run2 `drift-v12-1793315694-2.csv.gz`, at37.08s leading tire differs from its local travel by~0.7deg while trailing differs~11.3deg. Thus response delay alone cannot explain both front tires. At26.20s/released input, leading mismatch7.6deg and trailing15.5deg. At48.87s/~99km/h, leading5.1deg/trailing12deg. These observations motivate a geometry experiment; they do not prove Ackermann is the sole spin cause. Body drift angle is not each tire's local travel direction.

## Shared implementation

New `src/interfaces/school_linkage.h`: original Speed Dreams other-wheel formula, with the difference from primary angle scaled by a fraction calibrated to4.5deg gap at the current steering lock. At logged2.64m wheelbase/-1.57m signed track, nominal results:

| Primary | Other | Difference |
|---:|---:|---:|
|10deg|9.675deg|0.325deg|
|20deg|18.835deg|1.165deg|
|30deg|27.650deg|2.350deg|
|45deg|40.500deg|4.500deg|

Apply only to human-driven exact `sc-kanagawa-z35gts`, including manual/helper OFF. Other cars and AI retain the original expression. The steering helper uses the same linkage for inverse target mapping AND previous-command toe extraction, avoiding the mismatch that changing only SimSteerUpdate would introduce. Both wheel angles and steering-induced torque calculations use the new steering angle. Public actual-wheel telemetry and graphics consume the simulated orientation as before. CSV schema2 unchanged; filename/metadata v13, metadata explicitly declares the runtime linkage override (not a car XML property).

This is a kinematic linkage approximation, not a reconstructed knuckle/tie-rod suspension. Reducing Ackermann can change ordinary low-speed cornering scrub as well as drift behavior. Its effect on car balance needs runtime testing.

## Scope held fixed

V12's entire alignment control law,60ms response, gain1, priority1, IN180/OUT360deg/s,720deg/s alignment ceiling, low-speed centering and reverse fallback unchanged. Keep Pro, bits0..10 bypassed and bit11 alignment enabled. No tire-temperature/force/grip/wear, engine, brake/handbrake, differential, spring/damper, wheel-size/inertia, mass or yaw-inertia tuning. Geometry and matching helper map are the intended comparison.

## Local validation before push

Direct g++ C++11/O2/assertions enabled: all9 suites passed. CMake unavailable locally; Windows CTest pending at candidate submission. Added `linkage` suite: exact full-lock gap and toe result; left/right symmetry; monotonic continuous wheel headings over2001 steering positions; both-wheel inverse roundtrip; original stock formula unchanged for negative-gap mode; parallel mode; car selection. Existing active leading_steering planar surrogate now exercises both stock and reduced geometry over four dt values and both signs. Other v12 regressions still pass. Older virtual torque-helper tests do not establish production helper driving feel.

No local Windows launch/driving playtest, no guarantee the high-speed drift window is solved. Do not substitute an older artifact for v13. Windows verification will be recorded separately after CI.

## Quinn runtime comparison

Extract fresh v13 folder, start fresh lesson and verify comparable tire temperatures. Keep settings at defaults. First verify both full-lock directions in telemetry (approximately45.1/40.4deg). Then record short similar left/right slides, RB/F12 start-stop and R3/Insert markers. Compare leading/trailing local travel errors, front force opposing local velocity, speed loss, yaw rate and catch/transition. Full lock reached later in a spin is not evidence of timely alignment during the catch. Temperature and driver input remain confounds; don't attribute every difference to geometry alone.
