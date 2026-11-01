# V23 progressive-understeer source audit
Fresh main 954321d01ad52d7d06f6ddde831b3ff529aff7c2. Read README/latest V23 review; inspected current wheel.cpp,car.cpp,rthumandriver.cpp,school_leading.h,school_steering.h,brake.cpp,engine.cpp and skidpad generator. Research only; no handling/default changes or Windows build.

## Pinpointed mechanism
Current human virtual steering (mask bit11 ON) replaces the legacy steering command: rthumandriver.cpp1274–1324. Actual path calls stepLeading, NOT the torque-driven step() from school_steering.h.
school_leading.h66–70 ramps mode by abs(bodySlip)8–20deg and forward speed3–6m/s, conditional gain/contact.107 applies120ms blend.104 desired trim = remapped stick * trimDegrees (5 in run).108–112 trim target = kinematic road aim + trim, then blends this with ordinary driver/road movement. It intentionally changes driver authority semantics as a slide grows; it is not a physical caster/trail model and does not target required front lateral force or yaw equilibrium.

Exact native tire calculation: wheel.cpp653–670 local rolling heading and alpha;697–711 sx and sy=sin(alpha),combined s.744–748 static shape and load sensitivity.773 scaling.793–820 wheel-local force allocation Fn=−F*sy/s then body transform. Approaching zero front alpha reduces generated front lateral force without lowering grip capacity. Native force relaxation is skipped when SLOWGRIP enabled (810–814; run features474 includesbit2decimal0x02). No elapsed-corner-time/front-only grip fade found in this inspected path. This is bounded scope, not a full engine audit.

## Log demonstration
Rawinput drift-v23-1793498570-1.csv.gz Librarylibfile_c4b1bc12bbc0819194c7a3bab7e708aa; compressed SHA256c6c7f5a34d4574647a3487116649e16e45f2266afe637185e899bb23e37ddc41.
43.008→43.408s fullthrottle, no brake torque on anywheel, no clutch cut. Front FRalpha−2.707→−.435deg; FL−4.909→−1.047deg. Front bodyFy5173→1454N (−71.9%); frontFz5916→6063N (+2.48%). RearbodyFy6938→6579N (−5.18%); rearload8574→8630N. Meanreardriveslip.481→.360, no rear zero-slip crossing required. Frontnative longitudinal slip FR.00011–.00047,FL.00254–.00377, so front longitudinal grip consumption not the driver in this window.
Roadaim−24.787→−20.878deg; commandedsteer−22.068→−20.352deg; trim1.787→2.269deg; blend~.994–.995. Driver trim increases but transient front alpha still collapses as localroad direction changes. Response delay/load-leadingselection/Ackermann all remain coupled. These observations plus source identify a credible feedback mechanism; they do not establish assistant as sole cause.

Counterexample to universal time fade:108.408→110.408 frontbodyFy8466→8438N, front FRalpha−11.78→−12.68deg, FL−12.26→−13.08deg. Force remains high for2s. Long screening segment accelerates106.94→125.74kmh; if radius held, v²/R demand rises~38.3%. Current run cannot establish ordinary stock cornering behavior or causes of earlier unlogged stock understeer.

## Controller-only isolation test
controller_mode.cpp uses the exact source header, frozen wheel contact velocities/loads/geometry and rawstick.3702 from43.008s; only synthetic body-slip mode-selector varied.3s of1ms controller steps per case. No car or tire physics replay.
Mode-selector0deg or8deg:blend0,road−24.805,steer−10.002deg.
14deg:blend.5,steer−17.926deg.
20deg or26deg:blend1,steer−23.019deg.
Trim1.787deg in everycase. This proves the state-dependent controller policy can move wheel heading~13deg toward road alignment with unchanged contacts/input. Synthetic mismatch body-slip/contact directions is deliberate branch isolation, not a physically consistent vehicle or proof of real equilibrium.

## Other mechanics checked
car.cpp680–682 yaw moment=sum(xFy−yFx)+wheelMz, with static wheel levers about configuredCG. No grip quantity transferred front→rear; relative rear dominance can increase while rear force itself falls. ICR location is a kinematic result, not a moving physical hinge; no declining momentum lever based on ICR enters this equation.
Load sensitivity and suspension can change available axle grip, but stable/risingfrontFz during selected collapse contradicts unloading as its primarycause.
Native ESP/TCL/ABS features flags are present (474), but application gates disabled in humanmask28671:brake.cpp nativeESPbit0,TCLbit1,ABSbit2;driverESPbit3 bypass. Selectedwindowsbraketorque0. Thus no observed automatic brake intervention there.
Legacy speed-sensitive input shaping exists but bypassbit4 set; virtual branch also reconstructs rawinput and replaces oldcommand. Cannot assign this selectedcase to stock speed steering reduction.
There is native rolling-resistance yaw damping in car.cpp698–727, not a front-specific grip fade. Pad kRollRes=.001 (create_skidpad.py23). At43.008 estimated19.13Nm/~.964deg/s² fromloggedFz/wheelbase/inertia, too small alone for selected violent reversal. No full moment closure claimed; wheel moments/force/body phases need synchronous logging.
Thermal grip=1,wear0,surface1; pressure-dependent stiffness expression atwheel.cpp339 is commented out and actualmfB=Ca/mfC. No progressive pressure-based stiffness effect verified here.

## Next isolated experiment
Keep tire/mass/suspension/thermal/diff fixed. Add selectable comparison that holds steering control semantics consistent across8–20deg, with explicitly matched road influence/player authority; do not simply toggle all assists or whole SLOWGRIP feature. Log requested front slip target versus achieved per-wheel alpha, rawdriver input, blend, steeringheading/rate and load. Separately test tire combined-slip recovery with currentcontroller held unchanged. No new build requested by this audit; no claim of playtest or fully diagnosed root cause.
