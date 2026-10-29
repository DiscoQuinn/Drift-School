# v12: steering-only candidate following four v11 runtime logs

User feedback: v11 slightly easier to initiate/balance briefly, still wrong steering; estimated steering 70% / tire heat 30%. Treat percentages as a working impression, not measured attribution. Do not alter tires to conceal steering faults.

## Evidence from user recordings

All times relative to recording start. v11 logs 1..4: 100Hz, no dropped samples. Mask12287/settings[1,180,1,180,360,1,25].

- Run2 `drift-v11-1793311534-2`: released input, start command42.47deg; actual FR30.69/FL42.57deg. At1s command42.36. The old helper holds angle when speed engagement is zero, then follows the circular velocity produced by those wheels on launch. By10s ~29m path and261deg heading span. End stops retaining7.96deg.
- Run3 `drift-v11-1793313091-3`: start actual20/25deg despite release. At10.41s drift25.68deg, yaw-45.70deg/s;10.81s drift12.66deg,yaw+116.25. Similar catch/reversal44..45s. Neither run3 nor4 uses handbrake.
- Run4 `drift-v11-1793313196-4`: markers10.464/23.998/40.096s successfully recorded. At23.6s helperroad+42.91deg, at23.7s-45deg with released input, already in spin. This is the modulo-pi direction fold switching branch, not a measured physical steering torque. Third marker is full footbraking after spin; one rear wheel locked, other rotating.
- Heat is a confound, not dismissed: run4 rear grip_factor0.75 throughout, front~0.90..0.93; rear initial146.2/140.5C. Uniform surface_mu1.0. Existing temperature curve unchanged.

## Implementation

`school_leading.h` remains explicitly a kinematic aid, NOT physical caster/pneumatic trail dynamics. Production still uses actual contact velocity and load-weighted leading-tire preference plus exact existing Ackermann inverse. No changes to front/rear linkage, wheel geometry, engine, diff, suspension, tire force/heat/wear, handbrake or bypass defaults.

1. Loaded-contact low-speed release now tends to neutral. Speed blend remains0.5..3m/s. At standstill driver analog endpoints remain proportional. Airborne neutral still holds rather than inventing contact forces. This is a gameplay centering convention, not caster torque at zero speed.
2. Remove reverse rolling-line fold. Forward-facing atan2 target is clipped to reachable rack lock, staying on the same side at perpendicular travel. Automatic alignment fades smoothly from full at sideways (vx/speed=0) to neutral at vx/speed=-0.35 (~110.5deg local travel). Pure reverse uses neutral/manual steering. Reverse physical caster is not modeled. This avoids claiming an unreachable wheel orientation can be followed through an entire spin. Individual unloaded contacts remain excluded.
3. One bounded steering angle, no extra alignment momentum state. Within <=1ms substeps, driver contribution is limited by Player IN/OUT rates, while automatic contribution has its own exponential response and720deg/s ceiling. Contributions blended continuously by input magnitude/priority; full input at priority1 controls steering without alignment opposition. Driver rate uses OUT if requested motion heads toward/across centre; keyboard hand target retains separate IN/OUT accumulation. These rates are contributions, not a cap on the total automatic movement.
4. Alignment default180->60ms, adjustable20..500ms in Test Settings. Effective response still varies with contact load/gain;60ms is NOT guaranteed actual wheel-settling time. This is a candidate response, not real steering calibration. Road gain still controls road following; neutral safety centering remains active in low-speed/reverse fallback while helper ON. At gain0, road following blends out to neutral/proportional manual centering rather than retaining the previous angle. Disable helper to use the original raw input path.
5. UI labels distinguish Align response from Player IN/OUT; telemetry shows aim even with released input. Aim is the blended requested endpoint; because driver rate saturation and alignment have different dynamics it is not a promised equilibrium or instantaneous wheel angle. Rate remains actual applied helper rate. Recorder filename/version v12, schema2 unchanged.

## Validation performed before push

Local g++ C++11/O2/assertions enabled: all8 suites passed (virtual_steering,motion,multirate_steering,steering_edges,leading_steering,balance,recording,trace_queue). CMake unavailable locally, used direct g++ compile; Windows CI will run CTest. Older torque-helper suites are regressions only, not validation of production steering.

Expanded active leading_steering checks: retained angle release at0speed across dt1/7/20/40ms, loaded analog endpoint, response setting effect, player speed independence from alignment, continuous sideways sweep both signs, reverse neutral/manual fallback, symmetry, invalid/unloaded contact, bounded rates, full driver dominance and existing simplified coupled planar surrogate. Surrogate is not Speed Dreams or a calibrated drift car, and settling it is not evidence of a balanced drift window.

Reproducible fixed-contact replay added: `python drift-school/research/replay_steering.py LOG.csv.gz > replay.csv`. Requires g++/CXX and standard Python. Uses Z35 logged geometry2.64m/-1.57m track, +/-0.1deg toe,50Hz driver updates. Initialises from recorded command; feeds recorded contact velocities/loads and raw input, default candidate settings. It does not recompute car motion after changing steering, and therefore CANNOT predict a new car path or driving feel.

Run2 replay at1s old42.36deg/new0.23; end56.5s old7.96/new~0. Run4 at22.9s old2.34/new8.96 (road target~12.54), at23.6/23.7 oldcommand41.8->19.92, new44.54->35.51 fading toward neutral rather than selecting opposite lock. These are controller outputs on a fixed old path, not evidence the spin would be prevented.

## Runtime acceptance still required

No local Windows game launch/controller/steering wheel/driving playtest available. No guaranteed realistic feel. Download only artifact from this candidate's successful CI run; never relabel v11.

Suggested Quinn test: restart lesson to obtain comparable tire temps (verify readings rather than assume), start log, release stick from stationary after both left/right turns, accelerate gently; then gentle slide/catch each direction, then larger angle catch. Use R3 markers and RB recording; compare default60ms with120ms using same starting tire temps. Keep tire model/other settings fixed. Check full stick and keyboard intervention still dominate; check manual reverse. If oscillation remains, record it: faster target pursuit alone cannot establish correct front force/slip equilibrium or solve all tire/yaw dynamics.
