# v11 candidate: continuous steering, verified tires, recording controls

Authorized next build after six v10 driving logs. Temperature-dependent grip is
explicitly unchanged. Default Pro/bypass mask12287 retained; sharp handbrake,
engine/suspension/diff/Ackermann remain unchanged. Brake-disc inertia initialization
issue remains deferred, not silently bundled into this correction.

## Steering

Replaced binary full driver takeover at2% with a continuous dead-zone remap and
road-relative influence toward either lock. Neutral follows the road target;
full stick retains lock authority. Keyboard influence integrates at separate
IN/OUT rates and releases progressively. All changes pass through the existing
single bounded angle state, with rate and lock bounds. Invalid/unloaded contacts
are still excluded. Analog input at standstill has an absolute endpoint rather
than integrating to full lock. This is a kinematic aid, not physical caster.
Response time180ms/gain1 remain unchanged, so this isolates the handover law
rather than claiming all observed lag is solved. Leading-tire preference and
existing45/32deg geometry remain unchanged.

## Square245 runtime enforcement

The v10 package preparation already transformed the model XML, yet every runtime
log serialized245front/285rear after setup loading. Source loads category and
user driver/default/track setups before passing _carHandle into the physics.
The user's precise stale override/install source is not proven by available
files. For the human school Z35 only, SimCarConfig now enforces the explicitly
requested baseline AFTER all merges and BEFORE wheel construction: all245mm,
aspect.46,17in rims, wheel I1.22, stiffness15. No files in the user's profile are
deleted. Other cars are untouched. Log metadata serializes this final handle;
physics rows separately report configured width and actual radius/inertia. The
Record/Logs screen displays runtime F/R widths. Thus staged XML alone is no
longer treated as proof that the runtime setup is correct.

## Recording and diagnostics

v11 schema2 gzip CSV retains all original columns, appends air temperature,
clutch transfer, actual yaw inertia, effective thermal-feature state, rear diff
input torque, engine torque, and per-wheel dimensions/I/effective spin I,
brake torque, solver axis NET torque, tire spin torque, grip factor, wear,
graining and surface friction. Axis net torque is deliberately NOT labeled as
pure drive torque. For driven wheels effective I is read from wheel.in.I;
nondriven wheels use wheel plus half axle inertia, matching free-wheel code.
Graining/wear/grip are the internal values, not an assumed temperature curve.

Producer samples after SimuV5 public-state publication every.01 simulation second,
independent of rendering. Physics fields are from the current step; human input
and helper values update on the driver schedule (held between driver updates).
Forces are the evaluated step forces, not interpolated endpoint measurements.
A mutex-protected2048-frame bounded queue separates simulation from gzip/file
I/O. Session tickets discard stale producers. Overflow is counted in the file
footer; no invented replacement rows. Pause yields no duplicate time samples;
5 minute recording limit and file-write errors remain. Public wheel force and
local velocity phases are no longer mixed across separate UI redraw intervals.

Record menu retains center/radius/folder controls. RB/F12 starts or stops+saves
without opening a screen. R3/Insert adds numbered '# event' comment lines with
simulation timestamps. REC and brief saved/marker/error notices remain visible.
Stopping disables producer, drains queued data, writes dropped count and closes.

## Horn and binding UI

L3/H honks while held: original generated350/440Hz tone with harmonic and attack/
release envelope, SDL audio device, no borrowed assets. Race deactivation stops
horn; shutdown closes device. Audio-open failure is logged; actual device/audio
mix behavior still requires Windows runtime test.

Record/Logs > Button bindings offers separate keyboard and controller capture
for horn/record/marker, persisted in config/school-controls.xml. Named SDL gamepad
buttons resolve to physical joystick bindings; no fixed numericXbox assumption.
Unmapped joysticks require manual button capture. Controller hotplug is rescanned.
School buttons reserve their raw joystick/key inputs from human-driver commands
so RB cannot also shift or alter throttle. Duplicate school assignments and
selected reserved game keys are rejected. Existing arbitrary GUI shortcut
conflicts must still be considered when choosing custom keys. No broad controls
profile reset; standard keyboard defaults H/F12/Insert avoid inspected race and
camera defaults. Press edges prevent repeated start/stop while a button is held.

## Presentation

Opening splash skipped while preserving loading callbacks; stock menu background
images suppressed; SD-logo static images suppressed. Main window title Drift
School. Original neutral resource ICO and SDL BMP icon generated in CI; no
licensed upstream images altered. Credits/licenses remain. Existing underlying
install/local-directory names retained so profiles survive. This is menu/app
presentation cleanup, not an audit of every sponsor/livery texture on all tracks.

## Validation and limitations

Eight local C++ suites passed with g++13/assertions enabled, including logged
threshold regressions, analog standstill endpoint, multi-dt symmetry/release/
loaded-contact tests and an uncalibrated coupled surrogate. Trace queue tests
cover100Hz gating, session tickets, stop/drain, markers, overflow and threaded
producer access. Gzip round-trip/file-error/time-reset checks pass. Icon script
passed Python syntax and generatedICO/BMP checks. Windows CTest/build/package
must be verified before delivering. No actual Windows game launch, controller
capture, horn playback, menu visual or driving test was performed here.

Quinn's first test: verify F245/R245 in recording screen; test L3 horn, RB
start/stop, R3 marker; record a short donut with small corrections and released
steering. Compare command-target continuity, yaw reversal and wheel forces with
v10, accounting for corrected tire configuration. This candidate is not a claim
that the underlying tire model or drift balance is calibrated.

Windows first candidate d4d6eaa / run40956011646 failed in school_actions.h: the binding-screen idle callback used void(void*) but GfEventLoop requires void(unsigned,void*). All eight Windows CTest suites passed. Correct callback signature; no physics or binding semantics changed. Full job logs inspected; this was the sole compiler error.

Source integration check also found legacy control.cpp disables joystick events. Binding capture now explicitly calls SDL_JoystickUpdate while simulation is paused, matching the existing joystick configuration polling approach.

Shutdown review: normal race finish closes school controls via RmScreenShutdown, but closing the application calls LegacyMenu::shutdown directly before unloading its DLL. Explicitly call RmScreenShutdown in that path as well, after graphics shutdown, to drain/close recording and close the SDL horn device before its callback code is unloaded. Cleanup is idempotent.

## Windows delivery verification

Code commit afe7dc286cfd6f72a6e2dd9c907e32286b02ac63 passed Windows run40958561379.
All eight CTest suites passed, full game compiled/installed, original icon generated.
Game artifact12935093049 uploaded successfully:125280183 bytes, SHA256
b2b50443cbb0a5d376d97780edca658b677a3c94b21bc1d5833045b819de5f22.
Download: https://github.com/DiscoQuinn/Drift-School/actions/runs/40958561379/artifacts/12935093049
No Windows launch/controller/audio/menu/driving test was performed by the agent.
User should extract into a new folder, verify runtime F245/R245, test L3/RB/R3
and provide a short marked recording. Temperature-grip behavior remains unchanged.
