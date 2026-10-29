# Overnight checkpoint 6 — Windows verification and release/authority diagnostics
2026-10-29 05:15 Pacific review.

## Verified candidate
Fresh main was 8b83447601cbc0f0c56fb78621e306e8f2e3fbbe. Windows run 40862889674 succeeded in approximately 9m16s. The new helper stage passed all three tests on MSVC Release with assertions enabled (virtual_steering, motion, multirate_steering). Package artifact 12892189417, 125035854 bytes, unexpired:
https://github.com/DiscoQuinn/Drift-School/actions/runs/40862889674/artifacts/12892189417
This verifies compilation, tests and uploaded package metadata. It does not verify launching or handling on Quinn's PC.

## This iteration
Added production-helper edge tests at 1/7/20/40ms: both signs under a specified opposing 150Nm road load, neutral release with no remaining hand torque, separate inward/outward total rate bounds, zero/nonzero damping dissipating free column motion, and invalid callback durations leaving state unchanged. g++ -O2 -std=c++11 passed. Add these to the existing Windows CTest stage.
No steering gains, tire, engine, suspension or mass changes.

Telemetry now labels its steering state CMD rather than implying measured physical wheel angle; white wheel arrows remain actual wheel headings. With neutral input it says HAND RELEASED instead of displaying a hand target that merely tracks current state. Displays commanded rate (deg/s) and normalized signed player input. Road/hand torques remain visible, allowing a tester to see whether the player is intervening.

## Authority and approximation limits
The input-authority test is deliberately load-specific, not proof that the player always dominates. Hand actuator saturates at 600Nm times authority, road feedback is bounded at 1000Nm before road gain, and rate/lock limits also constrain intervention. At sufficiently large opposing road torque, the road can beat the hand; do not describe this as guaranteed catch capability. Observe road/hand diagnostics before changing authority. Releasing input removes hand torque rather than applying a hidden center spring. Damping can be set to zero; the numerical integration remains bounded by rate/stops, but actual tire/column feedback can oscillate without damping. No silent reinstatement of bypassed chassis limits.

Positive mechanical trail and pneumatic moment constitute a reduced steering-column approximation. Mechanical trail .04m, equivalent inertia12, damping180 and hand servo gains are prototypes, not measured Z35 caster/rack geometry or force calibration. This is not a complete caster/jacking/kingpin model. Reverse travel has no artificial sign flip in the production road moment: physically positive trail may become unstable in reverse; bounded helper tests do not prove reverse vehicle behavior. At standstill the road feedback fades out, so no parking/jacking torque is modeled.

Remaining critical validation: actual game launch; released-wheel response during initial slide and transitions; keyboard vs controller catches; banked/uneven terrain/contact loss; reverse; very low grip; handbrake transitions; existing-profile effective controls/defaults on the tester's machine. Coupled surrogate checks are not an actual Speed Dreams playtest. Preserve this distinction at the 09:00 handoff. Secondary branding remains deferred until steering review is complete.
