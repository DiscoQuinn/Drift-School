# Checkpoint09: handbrake path and wheel inertia audit

FreshmainREADME/checkpoint08 and actualwheel.cpp/brake.cpp read. No handling edits/builds; sharp handbrake remains as requested.

Human handbrake inbrake.cpp80-82 sets rear brake torque at least20000Nm*strength; pointerchecks targetonlyRR/RL. wheel.cpp914-918 additionally overwrites rearspinVel/in.spinVel/prespinVel toZERO whenstrength>=.999. Belowthat threshold it uses drivetrain in.spinVel instead, so control atstrength1 has an additional hard-lock branch, not merely smoothly increased brake torque. This matches intention of immediate lock but is not a fully torque-integrated physical handbrake model. Wheel spin-change gyro torques are calculated BEFORE this overwrite, so imposed wheelspin discontinuity is not itself accounted in that preceding gyro calculation. Need full drivetrain/impulse accounting before claiming energy/momentum defect or correcting it.

handbrake_audit.py examinesalllogswithbraketorques(v11 onward);138 handbrake-only samples across8 recordings show frontbraketorque EXACT0, rearmax20000Nm, reartreadspeed0. This provides direct evidence AGAINST suspectedfrontbraking in these sampledHB-onlyevents. Scope excludes simultaneousfootbrake and oldv10withouttorqueinstrumentation; it doesnotprove brake lightscorrect or dynamicsrealistic. Violent yaw canresult fromrearforcechange evenwithoutfrontbrakes.

Wheel inertia initwheel.cpp186-187 explicitly comments BUG additionwheel->brake.I occurs beforeSimBrakeConfig(~304). This is existingupstreambehavior acknowledgedinsource; exactinitialvalue/zero-initialization/resetneedscheck. Don't silentlymoveit: compare actualmissingrotationalinertia to reflecteddrivetrain inertia andtest isolated. SeparatefromforcedHBspinzero.

Wheel yawtorque fromrotation: deltan=-(in.spinVel-prespinVel)*wheelI/dt;torques.z=deltan*sinax. Othergyroterms rotatefrontwheel torque andfeedchassis. Thus completeyawbalance needs wheel torque fields (notcurrentlylogged). Existing tire-only momentreconstructions remainapproximate.

Residualnative wheel-speed stabilization underFEAT_SLOWGRIP: ifbraketorque<=1 andthrottle*clutchtransfer<.05, overshootacrossroadtangentialspeed is snapped to road speed. OtherwiseFLOAT_RELAXATION2(spinVel,prespinVel,50). This is separatefromhumanTCS/ABS and11bypassbits. Need verifyeffectiveFEAT_SLOWGRIP,macrodefinition andsameeventeligibility before callingactivecause. Important nextaudit foron/offreargripfeel.

Next priority: macrodefinition + effectiveSLOWGRIP state; drivetrainfeedBackversuspostrelaxspin influences subsequentforces; exactgearfeaturebranch andclamp toggleabsence. Thermalpaperfulltext/measurements andfinalchartslibrarydeliverables stillpending. Use actualfork sourceGitHub whenavailable, not stalledclones.
