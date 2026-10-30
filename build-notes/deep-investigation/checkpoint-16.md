# Checkpoint16: damper coordinate convention and conditional sanity calculation

Freshmain README/checkpoint15 actualwheel.cpp/tgf.h andpinned susp.cpp reviewed. Nohandlingedits/builds.

wheel.cpp528-552 savesprex inSCALEDsuspensioncoordinate, setsunscalednew_susp_x, SimSuspCheckInscalesbybellcrank, THENv=(prex-newscaledx)/dt. Thusdampervelocityisalsobellcrank-scaled. Combinedwithouterforcebellcrank inSimSuspUpdate, localdamperderivative scalesratio squared, like spring. Thisresolvescheckpoint15'sunknown. Wheelverticalforces directlyincludesusp.force (~593/621); additionaltire/axle/contactstatecouplingremains.

Pinned susp.cpp296/304 set C1directlyfromdesiredsetup slowbump/rebound;312/320 setC2fastvalues. Noextra divisionbyratiointheseassignments. Piecewisebreakvelocity,offsets,10m/svelocityclamp,negativeforcefloorandtravel/contactbranches meanoneglobaldampingcoefficient cannotdescribewholemodel.

Conditionalengineering sanitycalculation: IF unitparser interprets recordedlbs/in/s as lbf*s/in (force/velocity),1unit=175.1268N*s/m. Front310*1.55^2 ->130430N*s/m; rear320*1.5^2 ->126091N*s/m. Springderivatives589039/551650N/m. Using1277kg*staticaxleshare/2 givesuncoupled cornerundampednatural frequencies6.64/6.82Hz andslowbumpequivalent dampingratios4.62/4.90. THESEARENOTactualmeasuredbodymodes: omitfuel,unsprung/tirecompliance,roll/pitchcoupling,branchchanges,setupunitparserverification andactualstepresponse. Above-criticaldamping meansdoNOTpredict6.6Hzoscillationorclaimveryfastsettlingfromfrequencyalone. Unitspelling 'lbs/in/s' isdimensionallyambiguousoutsidegame; verifyactualGfunitconversiontablebeforerecommendingnumbers.

Thisisnowahigh-priorityparameter/unitsauditcandidate, NOTaproventirecurvefaultorreasonforimmediatesuspensionretune. DirectlylogGfParmGetNumSI/setupvaluesandmotionratios, thencontrolledvertical/roll/pitchstep/ringdowntest. Needforce/dampercurves atoperatingvelocities andrealreferencecar. Preservesettingswhileinvestigating.

FLOAT_RELAXATION2 notintgf.h; followingincludechainstillpending. Needdifferential/fullsourceauditandthermalexperimentaltraces;finalchart/reportlibrarydeliverablemustbepreparedbeforedeadline. Pinnedreferencecopiesnowdurable, avoidingrepeatcloneforthesetwofiles.
