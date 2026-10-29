# Version 6 diagnostic pad and settings usability
Quinn reports version5 still darty, speed-associated understeer, and helper adjustments not usable. Treat this as a failed driving result; surrogate tests did not establish good driving feel.

Changes:
- Test Settings opens a separate neutral menu with mouse enabled and simulation stopped, rather than putting interactive controls on the graphics race screen. All existing +/- callbacks and shared setting APIs retained; each change logs its index and new value. Apply/Return resumes through normal race-screen activation, respecting existing pause. This removes the live-overlay interaction path as a variable; the exact original click failure was not reproduced locally.
- Original generated flat asphalt test track,400m road width and600m straight test section, broad return bends. Painted circles of25/50/75/100/150m radius on first straight. Uniform surface coefficient1, zero roughness/bump, flat elevation/camber. This is a diagnostic surface specification, not a real measured asphalt calibration. Circles have identical physical grip to rest of surface.
- Always list this pad first if installed, including existing lesson profiles.
- No changes to steering torque model/default gains or Z35 handling. Do not call this a fix for darting or understeer.

Speed audit: production helper feedback fade runs0.5..3m/s (1.8..10.8km/h), then stays1. No100km/h switch in this helper. Legacy speed-sensitive steering is bypassed by default and its result is overwritten when virtual steering is active. Player TCS has speed/yaw logic but is resetoff atprofileload; physics aids remain separate. Tire model combines longitudinal/lateral slip and load-sensitive friction; greater speed atfixedradius increases required lateralforce and highergears reduce availabledrivetorque. These are hypotheses to distinguish with tests, not established cause. No tire/aero/engine tuning changes made to conceal problem.

Test protocol: choose Large Flat Skidpad. Open Test Settings and verify displayed value changes aftereach +/- press, then return. Compare self-alignment ON/OFF on same circle, similar speed/throttle/gear, bothdirections. With helperOFF the legacy input path applies; keep speed steering/analogcurve bypass. Record individual front/rear slip readings, whiteactualwheel headings, cyancontactmotion and actualspeed atonset. First compare fixedradius andslowacceleration; then compare same speed in differentgears. Do not diagnose a speedthreshold solelyfromgearchange.

Validation: Python generator syntax and generatedXML/geometry checked; Windows CI required. Actual mouse clicks, spawn, visuals anddriving remainunverified until runtime testing. This iteration prioritizes usable diagnostic tools rather than another unsupported gainretune.
