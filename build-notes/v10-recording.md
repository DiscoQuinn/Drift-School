# v10: communication recorder and combined overlay

Purpose: relate Quinn's account of a donut to car-body heading, actual travel,
path radius, yaw motion, controls and wheel behavior. No steering, tire, engine,
suspension, differential or assist default changes from v9.

## User operation

In the Large Flat Skidpad, click **Record / Logs**. The recording screen pauses
simulation. Select **Use skidpad circle center** (world X=800,Y=200) and cycle
target radius through 25/50/75/100/150 m. Start recording, then Return to driving.
After a short test, open Record / Logs, Stop and save, then Open logs folder.
Attach the single `drift-v10-*.csv.gz` file directly to chat with your feelings,
lap/direction and approximate sequence. No extraction or spreadsheet is needed.
A custom center can be captured by parking at it and selecting Set center at
parked car. The default center applies only to this generated skidpad, not other
tracks. Center/radius cannot change during recording. Automatic stop at five
simulation minutes; race-screen disposal also closes the stream. REC appears
while active. Write errors are shown in the recording screen. Folder opening
uses SDL's OS URL handler with percent-encoding, no shell command.

## Data contract

Gzip-compressed UTF-8 CSV, schema 1. Leading `#` comment lines contain version,
car and track identity, reference center/radius, units/conventions, and the car's
parameter XML. CSV headers give units. Every row includes current bypass mask,
all seven test settings and all six existing helper diagnostic values. The
parameter XML is configuration evidence, not proof of every effective internal
physics feature or parameter; actual Izz and runtime feature flags are NOT yet
exported. Build v10 identifies this code generation; GitHub artifact/run provides
exact commit provenance.

Body heading is world CCW; travel heading = body heading + atan2(vy,vx).
Drift angle = travel minus body. The latter is invalid near standstill (explicit
travel_valid flag). Headings and orbit bearing wrap; unwrap before plotting.
Radius is distance from selected reference. Orbit rate is cross(position,
world velocity)/radius squared, separate from body yaw rate. Zero at radius zero
is a convention; exclude center crossings from orbit analysis. Radius error is
relative to selected target circle, not an automatic grade.

Rows contain planar position/velocity/acceleration, body yaw rate/acceleration,
throttle/brake/handbrake/steer commands, actual gear and engine rad/s. Wheels FR,
FL,RR,RL each include heading, body-frame contact-point velocity, contact-valid
flag, tread speed, along-wheel road speed, simulator slip values, Fx/Fy/Fz,
temperature and aligning moment. Forces/slips retain the simulator's native
conventions; wheel slip_side/slip_accel are NOT renamed as angles/ratios without
validating their producer equations. Invalid contacts retain raw values and must
be filtered using contact. Helper targets are existing clipped diagnostics;
unclipped demand/saturation and raw controller throttle are not newly exposed.

## Sampling and limitations

Recorder runs in the UI race update using public race snapshots, independent of
telemetry panel visibility. It records at **up to 50Hz in simulation time**,
never interpolating/backfilling skipped frames. `sim_s` and `dt_s` disclose actual
spacing; slow motion changes wall-clock duration, not the requested sim spacing.
Below 50fps or during UI stalls, samples are sparser. Pausing produces no repeated
timestamp rows. Race-time reset stops recording. This is NOT a 500Hz physics
trace, replay or exact same-tick force/control capture: public dynamics and wheel
snapshots/helper atomics can have different update phases. Very fast instability
may require a later physics-step recorder. No automatic claim of 'balanced drift'
is made; path/drift-angle stability, response to inputs and force changes must be
examined together. File is flushed once per 50 samples; a crash can lose recent
buffered rows or leave a partial gzip stream.

The G-ball/yaw rings and dots now draw behind tire information rather than
replacing it. Body-forward arrow points up. Orange= felt G (outer ring 2g),
cyan circle= planar ICR (outer ring selected meter range), cyan arrows= travel.
Hollow boundary dots indicate off-scale; connector compares independent scales,
not a force or physical distance. Existing view button now toggles the backdrop.
Layout/legibility still requires Quinn's runtime review.

## Validation

Seven portable C++ suites passed locally with g++13, assertions enabled. New
recording suite checks circle/drift sign, mirrored orbit, center singularity,
50Hz gate, duplicate suppression, skipped-frame preservation, gzip round trip,
file-open failure, session reset and duration cap. Windows build/CTest status
must be checked in Actions. No game launch, mouse click, visual or driving test
was performed here. Earlier steering surrogate checks do not establish drift
realism. Windows helper checks moved after dependency installation because the
new gzip test uses the existing pinned zlib; game already links zlib.

Windows verification: run 40944479027 succeeded for commit
90420308b70985a0a2b5902f3d49fb3f7951fc0a. All seven CTest suites passed.
Game artifact 12928308582 uploaded successfully (125262483 bytes), SHA256
0df0b22f5a5cbc185849532efc4b9c5bbc4883b74e0f9dd60552561bd03ec372.
Download: https://github.com/DiscoQuinn/Drift-School/actions/runs/40944479027/artifacts/12928308582
This confirms compilation/test/package upload, not game runtime or UI validation.
