# Tire-transition checkpoint04: static allocation isolated
Readfreshmain 841f1cb8db32fa6b17a7cf687165bd61fe82afa5,README/checkpoint03. Addedstatic_sweep.py/results normalizedexistingforceequation withCa15,R.5,E.7;omitsloadmu/camber/thermal/transientstates. Explicitdrive-positivekappa=-gamesx;sy=sin(alpha). Testsleft/rightoddforce symmetry and braking/drivingevenlateral symmetry pass. Notwholeengineorreal-tirevalidation.

Atfixedalpha-5deg normalizedlateralforce is.071(kappa1),.160(.5),.630(.1),.852(0). At-20deg:.262,.512,.936,.979. At-35deg:.395,.654,.899,.915. Thisseparateswheelspineffectfromchangingalpha/load. Largeforce recoveryispossibleundercombinedslip, strongestrelativechangeatsmallalpha. Butfunctioniscontinuousandeveninkappa; dFy/dkappa=0atrollingkappa0forthesenonzeroalphas. Thus no literalstaticbinaryswitch existsatdrive/brakingsignchangeintheseequations. Rapidrecoverymayreflectmovingquicklythroughasteepregion, transientabsence,drivetrainorotherbranch, notanexplicitgripstateflip. Nearalpha0 stiffnessandjointlimit requireseparateanalysis.

DoNOT inferrealtiremodeladequacyfromsmoothmath: calibrationandtimeevolutionunvalidated. Genericforcefiltercouldaddstaleoppositesignforces andenergy; needscontactreset/sign/dtandcoupledvalidation. Instrumentationcandidate maybesaferthanunmeasuredhandlingchange ifremainingresearchdoesnotjustifyparameters.

Nextpriority exactrelaxationmacro/differential, recordingforce-normalizedeventchartsandtargetedplan. No game/source/default change/build;implementationafter08:12only.
