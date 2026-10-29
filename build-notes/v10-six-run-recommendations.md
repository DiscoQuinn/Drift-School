# Six-run review and suggested next changes (Oct 29 2026)

Suggestions only. Game/physics remains v10; do not start another build from this
review. Runtime/logging baseline evidence is preserved in earlier notes.

## Additional evidence

Run4: 57.53s,1729 rows,max61.3km/h, predominantly clockwise rotation. Large
slides begin around9.2,17.5,30.0,38.7,45.9s. First recorded handbrake around46.94s
occurs AFTER that last slide has already begun. Earlier spins do not require it.
Run5: 44.54s,1338 rows,max75.0km/h, no handbrake; large slides around12.5,25.7,
37.1s. Run6:159.57s,4806rows,max148.3km/h, sustained high-speed small-angle
cornering plus recurrent spins. Its first large slide at14.2s begins with rear
temperatures about36.6/35.6C; hot tires are not a necessary condition.
Run6 handbrake105.58-105.65s starts at124.9km/h; yaw grows rapidly after the tap,
with foot brake0. Front command remains positive initially while slide grows.

All six logs keep mask12287 and original seven test settings unchanged. The
~30Hz sampling and native public snapshot limitations remain. In new runs4/5/6,
respectively9/3/12 adjacent-sample events meet this descriptive filter:
speed>20km/h, both adjacent stick magnitudes<.12, crossing .02 active boundary,
mixed-target jump>15deg and road-target change<3deg. This is NOT an automatic
count of spins or proof of causality; it reproduces the command discontinuity.

Runs1-5 temperature histories connect; do not treat them as independent fresh
thermal starts. Run6 resets all four to30C. All six embedded car configurations
show front245/rear285, not intended square245. Map XY extents of all six remain
inside the generated first straight's400m-wide asphalt rectangle; the logs do
not directly export surface friction/name and cannot certify surface state.

## Suggested sequence

1. Trace asset install/user override path and deliver verified square245 setup.
   Export actual tire width/radius/stiffness/inertia and source config pathname.
   Do not merely change label or assume packaged XML wins at runtime.
2. Replace binary stick takeover with continuous road-relative steering influence.
   Preserve driver ability to reach either lock, neutral release, one bounded
   state, separate driver IN/OUT rate settings, and wheel controller direct mode.
   No sudden loss of road target at2% input. Reproduce observed crossings as
   regression inputs. This is a kinematic aid, not a validated caster model.
3. Evaluate response lag independently after handover fix; expose effective
   alignment rate/contact weighting, unclipped target, actual wheel angles,
   limit/override reason. Do not simply crank gain to fix a target discontinuity.
4. Move recording sampling to a synchronized simulation producer (e.g100Hz
   regular trace, with bounded higher-rate event capture if needed), buffered
   I/O. Export actual per-wheel brake/drive/contact torques, effective spin
   inertia, clutch transfer, temperature multiplier, wear/graining/ambient,
   and consistent axle forces/yaw moments. Current CSV remains readable.
5. Audit sharp rear handbrake coupling/clamp consistency and fix lights separately.
   Preserve immediate rear locking/strength adjustment. Do not infer front brake
   force from the inherited brake-light OR handbrake graphics condition.
6. Correct confirmed brake-inertia initialization in an isolated comparison.
   Do not inflate wheel/yaw inertia or flatten tire curves to mask steering bugs.
7. Add an explicit thermal-grip isolation test option: retain temperature
   measurement/heating while holding the grip modifier constant, with actual
   state logged. Preserve real temperature behavior for final calibrated mode.
8. Later compare Ackermann (parallel vs small difference) while retaining45deg
   leading lock; update helper inverse geometry consistently with physics.
   Keep tire model, engine curve, suspension and differential out of initial
   control correction to avoid confounding results.

## Agreed usability additions for next build

- Horn: default left-stick click (L3), honk while held, remappable keyboard and
  controller entry. Match logical control through SDL/controller mapping or
  allow capture; do not assume every joystick has the same numeric button.
  No existing horn command/audio path found in inspected source; requires a new
  command and sound integration. Use own/licensed sound, not unrelated assets.
- Record toggle: press once to Start, again to Stop+save without a pause/menu.
  Bindable keyboard/controller, edge-triggered/debounced, visibleREC indicator
  and brief saved/error message. Keep Record/Logs screen and Open logs folder.
  Check for existing key/control collisions before choosing defaults.
- Optional log event marker: separate binding for 'that felt strange', simulation
  timestamp included in the same file. Useful but not explicitly requested yet.
- Remove visible Speed Dreams splash/logos/branding/menu backgrounds; plain
  neutral surfaces with Drift School title. Preserve license and attribution.

Next implementation should deliver a candidate with explicit A/B tests and
runtime-visible configuration. Compile/surrogate checks cannot prove driving
feel; Quinn's next logs and feedback determine whether balance improves.
