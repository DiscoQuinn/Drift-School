# v10 investigation: temperature grip and rear-wheel recovery

Investigation only, Oct 29 2026. No game/config/physics changes or CI build.
Source: game commit 90420308b70985a0a2b5902f3d49fb3f7951fc0a;
wheel.cpp blob 40e0bf9cf35a59e84a761ecd3fcd619a5c14d595, verified against local copy.
Unmodified upstream v2.4.2 commit 664cbcb196cbacbdf96dbc38d9ce2029e47587aa
provides transmission.cpp, differential.cpp and initialization order.
Third log SHA256 e548c82244262ea29bb63ef2e40975ddfe2290d9f7a36ce6c8f785f89f44de16.

## Temperature: heating versus grip are separate questions

Heating includes Fz * absolute tread speed * hysteresis * dt, empirical lateral
and longitudinal force-times-load terms, cooling and a lumped heat capacity.
Slip magnitude is capped at 1 in the heat model. This is not simply frictional
power Fx*longitudinal sliding speed + Fy*lateral sliding speed. Rear heating
under drifting is expected; observing heat alone does not establish a defect.
The empirical heat terms and material/air assumptions need validation against
an identified real tire rather than declaring all thermal behavior correct.

Temperature-only grip multiplier is 1 - 0.25*min(di^2,1), then multiplied by
separate graining/wear factors. Above optimum, di=(T-Topt)/(Topt-Tair). With
Topt=80C and ASSUMED ambient=20C: 80C=1, 92C=.99, 116C=.91, 120C=.8889,
146C=.75. This .75 floor is NOT a floor after wear/graining/puncture factors.
Ambient and effective currentGripFactor/wear/graining are not logged, so these
are equation reconstructions, not measured runtime multipliers or real-tire data.
At 200C the model has a separate puncture/grip-loss branch; this log stays below it.

Across third-run 10.8-11.7 s RR temperature rises only .6344C, RL .2964C.
No sudden cooling is visible at the catch. The hot-branch temperature law is
continuous here. Thermal state can change the baseline balance across runs,
but the trace provides no evidence of an instantaneous thermal grip step at
this catch. Changes in load, wear, combined slip and steering remain distinct.

## The 10-14 s catch: spin convergence and lateral-force reversal

At 10.80s yaw=+72.30deg/s, rear tread-minus-local-road speeds are +2.86/+5.04m/s.
At 11.30s yaw=-7.24deg/s, those excess speeds remain +1.78/+2.21m/s.
Thus yaw has already reversed while BOTH rear tires still have longitudinal
wheelspin. Exact rolling-speed matching is not a necessary trigger in this trace.
At 11.48s excesses fall to +.51/+.30m/s; local rear slip headings are approximately
-1 degree. At 11.59s local slip headings become +7.28/+6.13deg and both rear
lateral force signs have reversed. Front forces and steering are changing too;
the front command is still approximately -19deg as body slip approaches zero.

The tire force law uses combined longitudinal slip and lateral sin(slip angle),
with no ordinary finite-slip static/kinetic coefficient switch at exact rolling
speed. Reducing drive slip can redistribute available force laterally even
before wheelspin reaches zero. Do not identify 'rear grip returned suddenly'
with a logged scalar friction-coefficient jump. Force reversal and yaw reversal
are measured; causal attribution among axle-force balance, spin inertia and
steering requires an instrumented/controlled comparison. Public snapshots are
~30Hz here, with possible force/dynamics phase offsets; no 2ms event-order proof.

## Rotational inertia audit

Embedded car configuration in ALL THREE logs has front width245mm/aspect.46/I1.22,
rear width285mm/aspect.38/I1.0 kg m^2 and rear stiffness16 versus front15. This
contradicts the intended square245 asset preparation. SimConfig passes _carHandle
(the same handle serialized by the logger) into SimCarConfig. Treat the running
square setup as UNVERIFIED; inspect package install and user overrides before
further tire comparisons. Do not silently tune around or pretend it was square.
Root cause of this discrepancy is not established in this investigation.

Wheel inertia is not the only spin inertia. The differential integrates each
wheel using wheel/axle plus reflected drivetrain inertia. For the logged engine
I=.15, second gear2.32 with gearI=.0037, final3.538, fully coupled clutch:
reflected total=(.15+.0037)*(2.32*3.538)^2=10.35537 kg m^2, half per rear wheel.
Adding logged wheel1.0 and half axle.008 gives ~6.18168 per rear wheel before
any other state/implementation effects. Clutch transfer and engine reaction vary;
this number is a conditional calculation, NOT exported instantaneous runtime I.
The log lacks clutch transfer, axle torque, tire spin torque and effective I,
so it cannot establish that low inertia caused the catch.

Confirmed initialization-order issue: SimConfig zeroes tCar; SimWheelConfig adds
wheel->brake.I to wheel->I BEFORE SimBrakeConfig initializes brake.I. Source even
marks this as BUG. The logged rear brake inertia .0714 kg m^2 is consequently
omitted on this initial path. It is small relative to the fully coupled example
and is not proved to explain the snap. Do not change it during baseline logging.

Wheel-speed and force FLOAT_RELAXATION2 at rate50 average current and previous
raw states, rather than implementing a calibrated tire relaxation length.
Differential torque integration also includes engine-RPM reaction. These deserve
isolated numerical tests, not arbitrary inertia inflation to make the car feel calm.

## Primary comparisons, not replacement calibration

https://www.mathworks.com/help/vdynblks/ref/combinedslipwheel2dof.html
Rotational dynamics include inertia, drive/brake/contact torques; pure lateral
and combined-slip force laws and relaxation effects are separate components.
https://simulation.michelin.com/tametire
Michelin describes coupled transient thermal/mechanical tire forces, slip,
load/pressure/temperature dependence and need for representative measurement.
https://www.mdpi.com/1424-8220/22/17/6380/html
Original experimental study of operating parameters and lateral tire dynamics;
identified real test tire/conditions are needed before transferring coefficients.
None establishes the correct curve or inertia for this particular Z35/245 tire.

## Reproduction and next evidence

Run drift-school/research/thermal_spin_audit.py with any uploaded v10 gzip logs.
Standard-library checks passed on the three provided logs, including metadata
parsing and thermal-factor assertions. No gameplay, coupled physics experiment
or measured real tire calibration performed. Preserve original build while
Quinn records bulk tests. Next build should expose effective grip/wear/graining,
air temperature, effective wheel/drivetrain inertia, spin torques and clutch
transfer; verify square tires at runtime. Steering handover remains a separately
confirmed defect. Branding removal remains queued for the next actual build.
