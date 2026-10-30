# Checkpoint11: combined-slip allocation sensitivity

Fresh mainREADME/checkpoint10 andactualwheel.cpp forceformula read. ExistingMFshape applied to s=hypot(sx,sy), then lateral force fraction sy/s andlongitudinal sx/s. SourcefallbackdefaultsCa30,RFactor.8; illustrative sweepusesCa15,RFactor.5,E.7 frompriorcaranalysis, NOT upstreamdefaults. Need independentlyverify currenteffectiveMFparameters before treatingexampleasexactcarreconstruction.

Reproducible normalizedsweep excludesmu/load/camber/initialforces/timehistory. Atfixedsy.2, lateralfractionforce increasesfrom.207 atabs sx.8 to.425 atsx.4, .702 atsx.2, .894 atsx.1,.998 atsx0. Thus continuous wheelspin reduction canmultiplylateralforce severalfold without a binarygrip-switch orzero wheelspin. TotalMFforcechangesmuchless(.854 atsx.8 vs.993 atsx.2). Thisdistinguishespostpeaktotalforcecurvefromcombined-slipforceallocation; changingonlypeak/falloffmaynotaddress observedrecovery sensitivity. Realtires alsotradeforces; nojudgmentofrealismfromthisalgebraalone.

Thisexplainsa plausible mechanism forV15liftcatch; V14constantthrottlecatchinsteadmainlyfrontslipcollapse asdocumented. Do notforceonecauseonbothevents. Futureisolatedtests shouldsweepwheelspin atfixedlateralvelocity/load andlateralvelocityatfixedwheelspin, thenmeasure force relaxation andresultingyaw response. Referenceexperimentalcombined-slipcurvesneededforcalibration.

Sourceforcefeedbackaligning torque usesseparateempirical formula .025*Fz*mu*surface*sin(2atan(sa/MaxTorqueSlipAngle)); activekinematichelperdoesnotintegratethistorque. Thereforedon'tdescribe currenthelperasphysicalcasterormistakeFFBsignalforitsdrivingforce.

PrimarythermalproceedingsPDFretrytimedoutagain; notfullblock. Avoidrepeatedsamefailedfetches: next sessiontryinstitutionalthesisPDF viaalternateaccessiblearchive, orothermanufacturer/experimentalpapers. Need quantitative thermaltransients andactualsourcecoverage/plots ratherthanonlycheckpointprose. Allresearchscripts/resultsdurable,nohandlingchanges/builds.
