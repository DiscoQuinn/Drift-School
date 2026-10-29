# Overnight steering checkpoint 2 — torque prototype and coupled tests
Live game steering is not replaced yet. Research prototype and independent coupled test plant are in drift-school/research/{steering_v2.h,coupled_steering.cpp}. Compile: g++ -std=c++11 drift-school/research/coupled_steering.cpp -o test && ./test.

## Verified Speed Dreams 2.4.2 conventions
Reviewed pinned upstream wheel.cpp, car.cpp, steer.cpp and simu.cpp.
- Wheel local motion: vx - yawRate*y, vy + yawRate*x.
- sa = atan2(bodyVel.y,bodyVel.x) - (steer + static toe).
- Positive sa produces sy>0 and local lateral Fn<0. Existing torqueAlign has same sign as sa.
- Therefore a positive mechanical trail behind the steering axis contributes -trail*Fn, not +trail*Fn. Earlier velocity-target sign was not simply inverted.
- Public wheel Fx/Fy are already rotated into vehicle body coordinates. Recover tire-frame lateral force as -Fx*sin(wheelHeading)+Fy*cos(wheelHeading) before applying mechanical-trail torque.
- Public _steerTqAlign is sum of front torqueAlign, set in simu.cpp; it is not divided by steering ratio or calibrated as a steering-column moment.
- _steerLock represents the commanded steering parameter, while SimSteerUpdate produces unequal roadwheel angles. Mapping of desired physical steering coordinate to existing Ackermann command still needs scrutiny.
- Existing torqueAlign is an empirical approximation (0.025*Fz*mu*surfaceFriction*sin(2*atan(sa/optimalTorqueSlipAngle))), not a complete caster model. Do not claim validated mechanical geometry.

## Prototype design
Single angle/rate state integrates tire+driver torques with implicit damping at <=1ms internal steps. One total speed bound, not independent unchecked player addition. Digital input moves a bounded hand target with separate build/unwind rates; analog input has a bounded position target and cannot integrate indefinitely to full lock. Release means zero driver torque. A compliant, capped driver torque lets the player oppose/catch road-driven steering. Preserves separation between hand target and actual steering. No rear-slip/yaw-cancellation feedback added.
Proposed starting parameters (not Z35 calibrated): roadwheel-equivalent inertia12, damping180, driver spring1800, hand damping90, hand torque cap600, combined trail .065 in test plant.
Current prototype limits dt to .25; normal game callback should be much shorter. Before integration: validate positive parameters, define abnormal-dt behaviour, check catch stability with held/rapid pulses, and reject claims of timestep-independent game handling.

## Independent coupled harness results (NOT the game)
1500kg planar bicycle, Izz2500, axle distances1.3/1.35m, forward20m/s, nonlinear tanh tires, initial lateral4m/s and yaw .25rad/s, released steering.
After5s:
dt.001: lateral .005617, yaw -.001464, steer .000130rad
dt.005: lateral .007666, yaw -.001707, steer .000209rad
dt.010: lateral .011169, yaw -.002072, steer .000349rad
dt.020: lateral .023213, yaw -.003217, steer .000842rad
Mirrored cases matched to1e-8. Sign, total rate, lock, analog small-deflection non-integration, digital reversal/catch and stationary-zero-input assertions passed. Low-front-grip scenario remained finite. Airborne front plant generated no steering. These validate this surrogate plant only, not Speed Dreams/Z35/caster geometry.

## Next actions
Integrate only after reproducing signs with actual public wheel forces. Use per-wheel normal-load validity; suppress bad/airborne force input. Choose mechanical trail explicitly and report approximation. Add diagnostics for road torque, hand torque/target and actual angle/rate, and accurately label overridden bypass controls. Then implement requested defaults bits0..11 (0..10 bypass;11 selfsteer on), player TCS/ABS startup OFF, Pro unchanged. Existing profiles must be handled. Build candidate by early morning, inspect full CI logs. Keep telemetry and handbrake. Branding last. Need real coupled game validation where feasible; compile success is not driving validation.

Primary research sources and scope remain in checkpoint1. No wholesale third-party code copied into this prototype.
