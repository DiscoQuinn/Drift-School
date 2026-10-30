# v14 temperature-grip comparison and throttle-path measurement

Quinn reports v13 Ackermann improves steering but rear breakaway/catch remains narrow. Wants adjustable temperature comparison and mapping of input-to-delivery; suspects tire model. This candidate adds diagnostics/controlled thermal modes, not new tire force curves or throttle filtering.

## User controls/defaults

Test Settings gains Temperature grip mode (0 NORMAL,1 FIXED TEMP,2 BYPASS) and Fixed grip temp C (0..160,10C increments). Default BYPASS, fixed selector80C (inactive until mode1). Existing seven settings and mask12287/Pro unchanged. Nine rows fit at25px spacing rather than35. Mode text is descriptive, fixed selector marked inactive outside fixed mode. Motion panel speed line displays selected thermal mode; tire temperatures/colors remain ACTUAL simulated temperatures.

- NORMAL: original cached currentGripFactor is used unchanged.
- FIXED: evaluate the same existing thermal curve at the selected temperature for all human-car tires. Actual heat/pressure/wear/graining continue to simulate. Each tire's own optimum temperature still applies.
- BYPASS: thermal multiplier1.0. Wear/graining factors retained. All other load/camber/surface/combined-slip dependencies retained.

Only human cars receive overrides; AI remains normal. Options/feature disabling tire degradation still wins; physics_temp_enabled column exposes it. UI displays selection, not proof the feature is enabled. Per-wheel grip_temp_K=0 when no temperature is evaluated (bypass/inactive).

## Force calculation / limits

New school_temperature.h reproduces the existing thermal expression. At force evaluation, separate cached total grip into its original thermal part and the remaining wear/graining part; substitute selected thermal multiplier. Normal mode does not perform this division/recomposition. Punctured/worn-out tires (wear>=1) retain cached puncture grip; no repair. For human FIXED/BYPASS modes, ACTUAL heat alone no longer triggers the200C puncture branch. Wear punctures remain. A puncture already converted to wear1 cannot be undone by changing mode; restart lesson.

Actual thermal simulation and pressure remain active. Wear/graining can still vary with actual heat/slip, so these modes isolate DIRECT thermal grip, not every indirect temperature effect or all grip variation. Use short fresh runs. Tire-force curve, combined-slip allocation, relaxation, tire/wheel inertias, engine curve, drivetrain, brakes/handbrake and v13 steering are not retuned. Fixed temperatures are experiments, not validated real tire data.

## Throttle measurement, no mapping change

Instrument the existing joystick-axis throttle branch without replacing its command expression. Capture raw SDL axis before clamp; calibrated magnitude after existing bounds/zero normalization but before sensitivity exponent/gain; mapped command after existing curve before driver ramps/ASR/shift/reverse intervention. Capture sensitivity/gain and validity. Existing throttle field remains final command. Supported joystick/controller axes valid1; other inputs valid0, mapped command still captured. Axis values are device units, not physical pedal travel; calibrated is dimensionless. Curve can be nonlinear depending on sensitivity. Driver update cadence~50Hz, copied into100Hz physics samples; repeated values are not interpolation or higher input sampling.

Keep engine_torque_Nm/rear_diff_input_Nm and wheel net-axis/tire reaction torque columns. Net-axis torque is NOT pure applied drive torque. These measurements allow separating input shaping, engine/drivetrain delivery and tire response; they do not assert an electronic throttle delay exists.

## Recording changes

Filename drift-v14, schema3,160 columns (previous144 by-name columns retained plus16 appended). temp_grip_mode,fixed_grip_temp_C,throttle_raw_axis,throttle_calibrated,throttle_mapped,throttle_sensitivity,throttle_gain,throttle_axis_valid; plus each tire grip_temp_K/thermal_grip_factor. Existing grip_factor now reports the multiplier actually used during the current force step, rather than the subsequently updated cached condition. Actual temp_K remains end-of-step thermal state, so it may differ slightly from NORMAL grip evaluation temperature at force phase. Header metadata documents semantics. car.h extended; full game/plugins rebuild together, do not mix old DLLs.

## Evidence motivating the comparison

v13 first log129.19s,no dropped samples. Rear right49.2->160.8C (grip ends0.75), rear left49.9->119.6C (ends~0.842). At54.00s mapped/final throttle~35%, engine132Nm, yaw+64deg/s;54.70s throttle~55%,engine208Nm,yaw-43deg/s, rear thermal/wear grip modifiers~0.97..1.00, gear2/clutch1/no handbrake. This means heat asymmetry matters later but is not sole explanation of catches. Existing tire equation is continuous; continuous is not evidence of correct calibration.

## Validation / test plan

Local direct g++ C++11/O2/assertions enabled:10 suites passed, including new temperature checks. Reference thermal expression matched over0..200C at three ambient and three optimum temperatures; fixed-temperature output independent of actual temperature when wear/graining held constant; bypass preserves nonthermal factor; worn-out state retained. Existing9 suites unchanged. CMake unavailable locally; Windows compile/CTest and package verification pending submission. No Windows launch, UI visual test, new CSV runtime roundtrip or driving playtest performed by agent.

Quinn: extract new folder. Fresh lesson, default BYPASS, short left/right slides and R3 markers, RB record. Then fresh lesson FIXED80C, then FIXED120C if useful, otherwise NORMAL reference. Log slow trigger sweep in a straight line at moderate RPM to expose calibration/curve and command-to-torque path without limiter/shift confounds. Preserve same steering settings; compare force/slip/catch with modes. If knife edge persists under bypass with smooth input/delivery, investigate combined-slip and wheel/drivetrain recovery before speculative curve tuning.
