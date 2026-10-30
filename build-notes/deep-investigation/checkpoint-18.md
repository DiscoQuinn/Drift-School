# Checkpoint18: isolated numerical-branch experiment specification

Fresh main d18798a0b19428e89347eb8020d2227e3b0005c1, README/checkpoint17 and current simuv5/wheel.cpp reviewed. No handling/source edits or builds. Relaxation macro definition remains unresolved; no time constant is inferred from literal 50.

## Proposed instrumentation-only candidate (requires later build request)
At physics substep resolution record step ID/dt and four wheel records BEFORE force calculation, AFTER wheel rotation, AFTER chassis integration. Avoid mixed-phase reconstruction. Include static wheel lever arms, body/world rotation and velocity, omega, effective mass including fuel, inertia, fuel and collision impulse flags.
For each wheel: contact/material, Fz, vt, sx/sy/s, tire-frame raw Ft/Fn, post-relaxation Ft/Fn, body-frame force, preFn/preFt, spinVel/prespinVel/drivetrain in.spinVel, radius/inertia, brake/drive torque, gyro/rolling torque and branch counters. Snapshot effective FEAT_SLOWGRIP and all assist bits.
Counters must distinguish eligible, crossed and actually overwritten wheel speed. At overwrite record angular-speed delta and implied wheel angular-momentum delta; this alone is not a full chassis impulse balance.

## Three orthogonal experiments, proposed only
A: current exact baseline. B: disable ONLY low-throttle wheel-speed crossing overwrite, retain SLOWGRIP denominator and force-relaxation semantics. C: retain overwrite but separately test a verified time-dependent force relaxation law in a harness before any game change. Do NOT toggle the whole SLOWGRIP feature as an isolated test: current source skips BOTH lateral and longitudinal FLOAT_RELAXATION2 calls when this feature is enabled, and it also changes slip normalization.

Reproducible conditions: identical initial state, steering/throttle history, surface and fixed80 grip; both turn directions, dt half/base/double. Constant-throttle catch and low-throttle lift must be separate cases. Measure sustained speed/radius/body-angle duration plus yaw acceleration and per-axle moments, not merely smoother force traces. Include high-angle 35-45 exposure counts.

Acceptance of instrumentation: logged raw->relaxed forces rotate into body forces, sum moments using actual static lever arms + wheel torques/rolling terms, match integrator increments before collisions within explicit floating-point/phase tolerance. First require timestamps/phase identity, then evaluate residuals; do not choose tolerance after seeing outcomes.

Evidence: current wheel.cpp places force relaxation between Ft/Fn combined-slip allocation and body-frame rotation, conditional on NOT FEAT_SLOWGRIP. Recorded V15 enables feature, so this relaxation path is inactive for those runs. This is a verified absence of that specific transient filter, NOT proof real tire relaxation is absent everywhere, nor proof adding smoothing improves drift. Must inspect tire deformation/other state paths and resolve macro before claiming complete relaxation audit.

Next priority: preserve exact upstream numerical headers/differential; create final readable chart/report from existing22-run results. Unit correction17 must supersede conditional16 numbers throughout synthesis.
