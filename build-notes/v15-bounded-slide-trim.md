# V15 bounded slide trim candidate

## Problem and requested behavior
Quinn's three larger-angle V14 runs show stick intervention pulling the mixed steering aim toward an absolute steering angle, away from the leading tire's local travel direction. The requested experiment limits stick intervention during a settled donut to a few degrees around road-following steering. Success is longer, repeatable slides within 0-45 body drift degrees, with stable angle, speed and path radius; not merely fewer spins.

## Implementation
Retain existing leading/load contact weighting, Ackermann inverse, 60 ms alignment response and 720 deg/s automatic ceiling. No tyre force, heat, suspension, inertia, engine, differential or handbrake change.

Body slip selects the control mode, not its road-direction target. Smoothstep engagement ramps from 0 at 8 degrees absolute body/travel angle to 1 at 20 degrees; forward body speed ramps from 3 to 6 m/s. A 120 ms first-order mode blend prevents an instantaneous switch. No loaded front contact or zero follow gain requests disengagement. Reversal fades back toward the prior manual/centering behavior; this is not physical reverse caster.

At full engagement, target = road-following baseline + rate-limited player offset, clipped to steering lock. Full analog stick means +/-5 degrees offset by default, NOT an absolute opposite-lock target. Releasing returns offset to zero. Keyboard shares the bounded offset. Player IN/OUT rates slew this offset independently of automatic catch. Normal control retains the previous absolute steering behavior outside drift engagement. Partial engagement blends the two, so the +/-5 bound applies only once engagement is complete. Entry/exit and rapid transitions need game testing.

Setting2 now means Slide trim +/- deg, adjustable 0-15 in 1 degree increments; the old driver-priority setting is replaced. Other steering defaults unchanged. Mode selection uses speed, but trim amplitude does NOT automatically scale with speed: that remains a hypothesis for later evaluation. Gain/response/player-rate labels show inactive with helper OFF.

HUD shows slide engagement percent and requested trim degrees, plus existing road/aim/command diagnostics. CSV v15 schema4 retains all160 previous columns and appends slide_control_blend and player_trim_deg. setting2 changes semantics and is documented in metadata. Offset is the requested rate-limited offset before mode weighting and rack clipping, not a claim about physical tire deflection relative to road. Helper road/aim/command are rack coordinates, while wheel arrows/angles include linkage/toe.

Fixed80 C grip is default, retaining the already-authorized a57a94a default change. Actual tyre temperatures, pressure, wear and graining still evolve. Assist mask12287 and Pro/ABS/TCS defaults preserved. Use fresh extraction because the exported diagnostic function signature changed; do not mix game DLLs.

## Validation before Windows CI
All11 standalone C++11 assertion suites pass locally, including the new drift_trim suite. Coverage: bounded full/partial stick offsets, zero/2/5/15 degree settings, release, symmetry, varying dt, gradual mode changes, steering-lock saturation, separate IN/OUT offset slew, no-contact/reverse/ordinary-steering fallback and finite/bounded state under changing inputs and contacts. Prior coupled surrogate checks still pass; they do not represent Speed Dreams driving validation.

Reproducible research/replay_trim.cpp + replay_trim.py feed V14's recorded contact motion/load/input to the new controller, using nominal2.64m wheelbase/-1.57m signed track. These are fixed-contact replays, not closed-loop vehicle predictions; they cannot measure improved slide duration. In 25-45 degree body-slip samples, speed_x>7m/s, stick magnitude.15-.4 and full new engagement, median requested target-to-road gap changes:
-1793330897-2:10.567 to1.313deg (4.50s eligible)
-1793331017-3:8.396 to1.024deg (3.66s)
-1793331102-4:10.183 to1.265deg (6.23s)

This is an intentionally bounded kinematic steering aid, NOT simulated caster/trail/aligning torque or a calculated sustainable-drift window. It does not guarantee equilibrium within0-45 degrees. No claim of realistic/tested driving feel. Pending: Windows compilation/package verification and Quinn's controller test.

## Test
Confirm HUD Grip@80 C, helper ON and Slide trim5. Start a modest donut and watch Slide percentage ramp toward100. At steady slide, light/full stick should adjust around road-following rather than drag steering toward an absolute opposite angle. Release should resume baseline follow. Record25-35 and35-45 degree attempts with RB/F12; R3/Insert marks unexpected catch/spin. Compare trim0 versus5 with all other settings fixed. Evaluate normal turn-in and mode exit too. Transitions/changing radius/elevation remain unvalidated future work.
