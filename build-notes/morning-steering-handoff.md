# Morning steering candidate handoff — October 29, 2026
Final pre-cutoff verification: main candidate 102be36a9409331585eae748549dc3a67924eb2a; Windows run40870673931 succeeded. All four MSVC Release helper/surrogate suites passed. Artifact exists, unexpired,125036269 bytes:
https://github.com/DiscoQuinn/Drift-School/actions/runs/40870673931/artifacts/12896092176
SHA256:17c255779dbaa00ae25575a8d6678a17d3edfa65992e8d1551c651169b56f4fb
This documentation-only handoff does not change that package. Do not rebuild merely to include these notes.

## What to tell Quinn
Replacement uses actual loaded-front-tire force and pneumatic aligning moments plus an approximate mechanical trail, driving one bounded steering angle/rate state. Neutral input releases the virtual hand. Controller input is an absolute target rather than indefinite integration; keyboard moves a hand target with separate inward/outward speed limits. Diagnostics distinguish steering command, hand target/released state, input, rate and road/hand torque. Wheel headings and contact-travel arrows remain visible.

All eleven bypasses and self-alignment start enabled, Pro remains, player ABS/TCS reset off on profile load. Sharp adjustable handbrake retained. Tire/engine/suspension/mass tuning unchanged.
This is a test candidate: Windows build and independent coupled-model checks passed, but no actual game driving or launch was verified. Mechanical trail/inertia/servo are approximations, not a measured Z35 steering rack. Not a guarantee of catching every slide. Low-grip surrogate cases can still spin. Full reverse/banked-road behavior remains unverified. Branding removal was deferred.

## First driving session
Extract to a fresh folder and run the included game executable as with the previous package.
Keep initial settings unchanged. Test keyboard and controller separately on flat asphalt.
1. At low speed, verify left/right input and white wheel arrows agree. Neutral should say HAND RELEASED and input near0.
2. Induce a modest slide both left and right. Release steering; observe the front tire headings and cyan local travel. Alignment should respond to tire forces rather than jump directly to CoM heading.
3. Catch each slide with brief input, then release and balance throttle. Check that hand torque appears only with intervention. Large opposing road torque can overpower the bounded virtual hand.
4. Try a transition and handbrake release. Report speed, device, settings, direction and displayed torques if it darts or oscillates.
5. Only after baseline checks, vary one setting at a time. In/out values are deg/s bounds on total steering motion, not guaranteed instantaneous measured wheel speed.

Do not describe the independent135-case multirate suite or isolated helper checks as real Speed Dreams playtesting. Use checkpoints1-6 for exact sources, coordinate reasoning, defaults audit and limitations. No design/tuning changes after08:00 Pacific; remaining work is candidate verification/build repair and09:00 handoff.
