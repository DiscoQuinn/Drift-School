Human sessions now load at Pro; the simple menu also persists the selected human profile as pro.

Live screen buttons bypass eleven mechanisms independently: physics ESP, physics TCS (engine and braking), physics ABS, human-driver ESP, speed-dependent steering, nonlinear analog steering curve, digital pedal rising ramp, assisted-shift throttle correction, steering angular-rate limit, yaw-rate cap, and near-stationary sticking.

CAR/INPUT means retain the original configured behaviour; BYPASS means suppress that mechanism. It does not imply the car has every feature enabled. Switches start in CAR/INPUT on application launch and remain session-local in memory across track changes. Existing player ABS/TCS, clutch and gear controls remain available and are not duplicated. Analog calibration/deadzone remain active. Keyboard steering remains a time-based control; bypassing speed sensitivity does not make keyboard steering instantaneous.

The last three controls expose numerical/model constraints and are experimental. Low-speed sticking bypass does not remove slip denominator regularization. Pro physics defaults remain fixed; no live difficulty switch or live temperature/aero reconfiguration is attempted.

Implementation: atomic switch state exported from common tgf library; simulation bypass gates apply only to human cars. No interface struct layout changes. No tire, suspension, torque curve, or differential parameters modified.

Validation: actual atomic implementation compiled under C++11 and passed concurrent independent-toggle and restore checks. Source anchors reviewed against pinned 2.4.2; full Windows compilation and runtime click/handling verification pending CI and play testing. No claim of visual validation.
