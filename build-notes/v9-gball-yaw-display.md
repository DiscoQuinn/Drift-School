# Version9 — paired G-ball and yaw point with connector
User requested VBOX-style G-ball plus calculated yaw point, joined by a line. No steering/tires/differential/inertia/engine changes.

## Display and meanings
Default compact telemetry page is now G-ball / Yaw, same .8scale anchored bottomright(638,8). Test Settings View button swaps between G/Yaw and existing Tire/Travel; Motion panel ON/OFF still controls both. New bit13 selects page (defaultON); mask12287 retains bits0..11ON,bit12OFF. All existing defaults/assist bypasses unchanged.
Orange dot = planar CG felt-load-direction acceleration: forward=-a_x/9.80665,left=-a_y/9.80665. Braking moves dotforward, acceleratingrearward,leftturnoutwardright. This is a kinematic VBOX-style display, NOT a simulated rolling ball/bowl or complete physical accelerometer on banked/tilted ground. Model DynGC linear components are yaw-aligned horizontal values; no pitch/roll gravity projection or passenger/mountingpoint offset. No smoothing, so rapid changes remainvisible.
Cyan dot = planar instantaneous center of rotation relativeCG: forward=-v_y/r,left=v_x/r,from rigidvelocity equationv(point)=vCG+omega×offset. Its forward coordinate also locates the station withzero lateralvelocity. It can legitimately be faroutsidecar. It does NOT measure centerofmass or centerofverticaltireloads. No perwheelFz needed tocompute it.
Yaw marker invalid/hidden whenabs(r)<.02rad/s (~1.15deg/s), or inputnonfinite; text givesreason and connectorhidden. No inventedcenterpoint or heldlastvalue.
Independent scales: orangeouterring2g, cyanouterring25m default. New setting6 Yawplotrangem5..100 step5. Radiusclipping retainsdirection; hollow boundarymarker andasterisk meanoffscale. Numeric coordinatesretainunclippedvalues. Connectorcompares normalizedscreenpositions; it is NOT a physical distance, forcevector, torque arm, weighttransfer or inferredcausalrelation. Scale changes necessarily change connectorappearance.
Axes frontup,leftscreenleft. NumericF/L valuesusevehiclecoordinates; yawrateandangularaccelerationdisplayed below. Plot sharescarpublicsnapshot,not independent wallclock derivatives. Pause/slowmo shouldholdmeasurementsviaexistingsimulationtiming,notgameplayvalidated.

## References
https://racelogic.support/motorsport/software/vbox-video-hd2-setup/vbox-video-hd2-setup-windows/elements/g-ball-element/
VBOX exampleprovidedvisualconcept andaccelerationaxes. No images/code/assetscopied.
https://dynref.engr.illinois.edu/rkg.html
Rigidbodykinematic instantaneouscenterrelation; implementationderivedalgebraically.
Source SimuV5 car.cpp SimCarUpdateForces publishes accelerations fromforces, SimCarUpdateSpeed/SimCarUpdateWheelPos useCGvelocity/bodyyawrate; pub data copiedasonepublicstructure.
No claimthisdisplayestablishesmassplacementfromyawpointalone.

## Validation
New balance CTest imports productionmathheader. Tests braking/leftturnsigns,mirroring,constant-radiusrotationcenter,bothcomponentvelocitieszeroatderivedICR,zero-lateral-velocitystation,reverse,stationaryspin,lowyawcutoff,nonfiniteinputs,plotrange andradialclipping. g++-O2-C++11 passed. MSVC/gamecompile anduploadedpackagependingatcommit.
No realgamevisual/interaction/driving validation; backend/GUItestscope mustbereportedhonestly.
