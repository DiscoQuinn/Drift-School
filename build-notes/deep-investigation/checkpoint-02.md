# Checkpoint02: zero-trim catch moment balance

Fresh main/README/checkpoint01/workflow pins read. Exact upstream pinned car.cpp request to forge returned HTML 'Too fast', not C++; source integration audit remains pending. Do not interpret that response as source. Retry later/another authorized source mirror with commit equivalence verification.

Reproducible moments.py reconstructs approximate planar tire moment x*Fy-y*Fx using median lever arms inferred from contact velocities at abs(yaw rate)>.5rad/s. This avoids assuming static wheelbase positions but is NOT exact suspension geometry: roll/pitch/contact-velocity phase offsets and moving wheel position remain limitations. Full chassis moments include omitted gyroscopic/aero/other terms. Output JSON preserves calculations.

V15 zero-trim event17.4-18.2s: at17.4 front+7863/rear-7835Nm nearly balance. At17.8 front+5142/rear-11191 yields-6049Nm, versus logged I*alpha -6248Nm. At18.0 front-1275/rear-9530 yields-10805Nm versus logged-10895Nm. Thus in this event logged tire forces quantitatively account for the strong catch/reversal to within a few hundredNm at those snapshots. This is evidence against needing an unexplained yaw impulse to explain this particular event, NOT proof of realistic force curves/inertia/integration or all events.

Rear tread-minus-road speeds remain positive at17.8(1.99/5.03m/s) and18.0(5.16/4.20m/s): recovery of lateral turning moment does not require wheelspin to vanish. Throttle falls1.0->.384->.153 then returns1.0, so causal attribution between tire combined-slip recovery and driver lift cannot be isolated. Front moment changes sign as road-following catches up, adding to rear recovery rather than maintaining equilibrium. Aiming at local travel alone is therefore not a guarantee of stable drifting.

No linear-momentum residual/mass conclusion made: actual effective mass including fuel and source force/integration timing still need verification. No handling edits/builds.

Next: obtain exact pinned upstream car/transmission source; audit force integration phase and mass/fuel before comparing linear momentum. Extend moment reconstruction to constant-throttle V14 catch53.3-54.1s and other events, with sensitivity to arm estimates, before generalizing. Recover source suspension/thermal parameters and pursue thermal primary-source leads fromcheckpoint01. Add full Library ID manifest recovery mapping.
