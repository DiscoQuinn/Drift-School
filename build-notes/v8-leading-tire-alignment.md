# Version 8 — leading-front-tire road-direction aid
Quinn explicitly requested rebuilding self-alignment around leading steer tire's local road direction, with load influence. This replaces active torque-driven steering, not merely retunes it.

## Meaning and source reasoning
Leading is defined geometrically across the front axle: left-front when front axle's body-frame lateral travel is left-positive; right-front when right-negative. At little lateral motion both contribute. This is not selected by steering input or yaw sign. Measured Fz weights the blend; we do NOT assume the geometrically leading tire always carries more load. Real load distribution depends on acceleration, banking and setup.
Primary reference https://www.mathworks.com/help/vdynblks/ref/steeringsystem.html distinguishes steering inertia/damping, lateral force, tire aligning moment, vertical-force/jacking and caster trail. Stanford author thesis https://ddl.stanford.edu/sites/g/files/sbiybj25996/files/media/file/thesis_russell_0.pdf appendixA.1 describes lateral tire force and mechanical+pneumatic trail. These support the distinction: FOLLOWING ROAD DIRECTION IS A KINEMATIC ASSIST, NOT A FULL CASTER TORQUE SIMULATION. No third-party code copied. Upstream SimuV5 car.cpp SimCarUpdateWheelPos and steer.cpp SimSteerUpdate at pinned664cbcb196cbacbdf96dbc38d9ce2029e47587aa define velocity and signed Ackermann conventions.

## Algorithm
New production helper school_leading.h, called from human driver when bit11 enabled:
- Actual per-front-wheel published bodyVel contact velocity, contact-valid and Fz.
- Lateral leading preference = .5+.5*tanh(front lateral velocity/.5m/s). Multiply left/right preference by measured load and normalize. Above1.5m/s lateral motion leading preference>99%; nearstraight smoothly blends. Unloaded/invalid tire excluded; sole loaded tire becomes fallback; nofrontload means noroadfollowing.
- Each tire's direction is atan2(vy,vx), folded to the same rolling line for reverse. Subtract estimated static toe and invert actual signed Ackermann mapping with bounded binary search, so desired leading-tire heading is converted to the correct rack command.
- Road direction remains the target at large tire slip; no aligning-torque rolloff, no ten-degree switch. Axle lateral direction isn't a strict oversteer classifier: alignment runs whenever hands release and loaded contacts move, not exclusively in mathematically detected oversteer.
- Load-dependent response multiplier load/(load+1000N), low-speed fade.5..3m/s and road gain. 1000N is an approximation/calibration constant, not measured caster physics; no road-friction weighting (e.g. on ice this aid still follows direction when loaded).
- First-order exponential motion towards mixed target, bounded by existing separate inward/outward deg/s limits and steering lock. Center-crossing substeps preserve these limits. Constant targets cannot overshoot. No inertial steering oscillation or force addition.
- Default driver priority1 gives held input full authority, neutral releases. Keyboard targets move using in/out rates; controller uses absolute target. Priority0..1 permits blending if deliberately reduced. Physical steering wheel handling is not separately redesigned.
- Gain0 suppresses roadfollowing; no input/contact leaves angleheld ratherthan hidden centering.
- Reverse uses stable rolling-line approximation, NOT physical reverse-caster instability.

UI: Road follow gain, Response time ms (20..500; default180), Driver priority0..1(default1), separate rates, handbrake unchanged. Larger response time is slower. FL share0%=right-tire influence,100%=left. No frontload explicitly shown. Diagnostic API slot semantics now0road targetdegrees,1leftshare(-1inactive),2mixedtargetdegrees,3commanddegrees,4ratedeg/s,5input. Old torque labels removed. White actualwheel and cyantravel arrows retained; all previous tire/skidpad/UI changes preserved. Still using existing contact snapshots whose arrow anomaly was not reproduced or proved fixed. Do not claim that this solves the underlying tire/chassis behavior.

## Validation
New leading_steering CTest imports active helper: mirrored slides at1/7/20/40ms, no constant-target overshoot, >10deg follow, inputdominance/release, actual signed Ackermanninverse forbothwheels/signs, loadblend, low-speedhold, unloadedfallback, invalidcontact rejection, boundedrapid transitions, reverse rolling line. Independent coupled four-contact planar vehicle checks at2/10/20/40ms settled in bothdirections with normalgrip. This is NOT SpeedDreams driving and isn't a calibrated Z35.
The four older tests still compile against historical torque helper for regression/research; their135case results do NOT validate the new production helper. Newproduction suite must pass MSVC in CI. No guarantee of realistic catchfeel or cureforhigh-speedundersteer.
Newdefaults retain Pro, mask4095, ABS/TCSoff, square245tires, LSD unchanged,80%panel, texturedpad and sharpbrake.
