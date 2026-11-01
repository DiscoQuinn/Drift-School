# V24 road gain/response exploration runs4–7
Four attachments reviewed, no user stated preference among settings yet. Preserve V24 steering as accepted baseline; no handling edits/newbuild. Fresh docshead5333570f2737716b1d0b84d3bcd3a5f31da3ba87; game sourceb47fc372d3c643e4afd4bb23998a90177152a942.
AllNEWmode1,LOCKEDdiff1,temperatureBYPASS2,mask28671. Appliedgrip1 allwheels, no drops, same effectivecarXML across4. IN180/OUT360,handbrake1. Oldtrimsetting2 changes5→4 inruns6/7 but INACTIVE inNEW, so not a meaningfulchanged steering parameter here. Yaw plotrange45m displayonly.

Files/recovery:
drift-v24-1793505896-4.csv.gz libfile_3d47b7dccf3481918da6bf338565215b
drift-v24-1793506040-5.csv.gz libfile_caeac2aaf8148191b4f0cdca6d6b5544
drift-v24-1793506126-6.csv.gz libfile_60b8b323831c819195d015396b5dc1f7
drift-v24-1793506279-7.csv.gz libfile_b356726bc6c8819189c238ffa3f1abd5
PerinputcompressedSHA256 and exactscreens savedinindividualsummaryJSON. Sourceanalyzer reusedfromresearch/v24-run1793503497/analyze.py, pandas/numpy/scipy; generate correspondingPKL forchart.py. No earlier22runreanalysis.

## Same broad screen results
Screenabsbeta8–45deg,speed>=30kmh,absyaw>=5deg/s; contiguoussegments not independentattempts.
Run4gain.9/60ms:12467samples124.67s;58.06screeneds,48segments,15>=1s,8>=2s,longest7.69s53.14–60.82. lower5/12longest7.89/6.44.
Run5gain.5/60ms:6752samples67.52s;24.76screeneds,30segments,10>=1s,2>=2s,longest3.15s197.582–200.722. lower5/12longest4.51/2.87.
Run6gain.8/30ms:5015samples50.15s;30.96screeneds,25segments,8>=1s,6>=2s,longest4.74s248.164–252.894. lower5/12longest4.83/4.64.
Run7gain.9/20ms:7252samples72.52s;33.28screeneds,32segments,11>=1s,6>=2s,longest5.09s352.412–357.492. lower5/12longest5.19/5.09.
Joint2s criterion angle10deg/speedrange10%/pathradiusrange20% (previousmethod):748,42,0,408 OVERLAPPING window endpoints respectively. Not countofslides or additive independent exposure. Run4endpoints35etc listedinJSON;longcontinuousend interval55.3–60.82. Run7endintervals354.412–356.552 and362.482–364.402. Run6zero doesn't prove incapableofanybalancedslide, only no windowpassingthischosenstrictcriterion.

Specificexamples:
Run4long53.14–60.82 angle8.02–21.65,speed101.27–114.13,pathradius59.95–78.01m. Entire7.69notfixedspeed/radius/angle. Withinlocal2swindowscriterionholdsforlongparts.
Run7selected352.412–356.552:absangle25.47–36.19,speed89.67–93.86,pathradius51.02–58.51. Whole4.14anglevariation10.72deg slightlyover10; qualifying2swindowsseparately. Full5.09growslaterto41.66,so don'tcallentire5ssteady.
Do not ranksettingsbylongestalone:run4examplemostlyshallowerthanrun7;alsoentryspeeds/driveradaptation differ.

## Strata and exposure
Broadscreen speed30–60/60–80/80–100/100–150samplecounts:
run4=583/1552/1398/2273;run5=542/1506/428/0;run6=233/1248/1615/0;run7=1582/18/1298/430.
Allnegativebeta exceptrun7positive186of3328broad-screen samples. Single-directiondominance limitsgeneralization.
Matchedscreenabsangle20–40,speed80–110,absyaw>=5:run4=1525samples,maxcontiguous4.36s;run5=75samples,max.69;run6=898samples,max2.40;run7=1201samples,max4.42. Priorbaselinegain1/60bypassrun3=735samples,max1.71. Exposureunequal, no causaleffectsize or independentattemptsuccessprobability.
Moving>=30kmh/over45exposuresecs run4=110.59/11.69,run5=61.15/9.58,run6=48.15/2.64,run7=51.76/7.48. Fewerbeyond45alone doesn'tmeanbetterbalanced;run6example hasvaryingspeed/radius.
Commandclip>.1 withinbroadscreen samplesrun4=15/5806,run5=73/2476,run6=89/3096,run7=14/3328.

## Mechanism support, qualified
NEW gain multipliesroadreferenceangle beforefilter;driveroffsetmappingunchanged. Gain.9 creates an offsettowardbodyheadingfromroadalignment thatgrowswithroadangle. It is not a friction/physicalcastergain.
Conditionedonabsbeta20–40,speed80–110,yaw>=5,nearneutralactualdriveroffset<.5deg:
priorgain1run3n19,medianfrontFy2466N,FRalpha−.639deg;
gain.9/60run4n17,frontFy4808N,FRalpha−2.408deg;
gain.5/60run5n54,frontFy8556N,FRalpha−13.650deg;
gain.8/30run6n288,frontFy6772N,FRalpha−5.317deg;
gain.9/20run7n62,frontFy4881N,FRalpha−2.713deg.
These unmatchedconditionals supportexpectedmechanism, not equal-load causalcomparison. E.g349.35srun7body−38.52deg,speed90.96,driveroffset0,roadbaseline−34.38,frontFy4755N. Less-thanparallelreference retains frontslip/force atneutral. Gain.5putsfrontnearstaticshapepeakundertheseconditions withoutmuchdriveroffset, a largebalancechange, notnecessarilyuniversalunstable.
Response20vs60 only changesroadfilter/slew behavior, not driverIN/OUT. Fastermayreduce lagbutnotguaranteedbetter.0.8/30changesbothgainandresponse andisconfounded.

## Recommendation/next handoff
Gain.9 is promising comparison/reference candidate, corroboratesQuinn'slessparallelidea. Keepboth.9/60and.9/20;neither definitivewinner. Longerhigheranglespeed/radius successmoreimportantthanmaxslidecount. SeekQuinn'ssubjectivepreferenceandrepeatfreeattempts atthese two, no fixed-angle demand. Do notjumpdefaultto.5orretunetires/mass. No newbuildneeded foravailablecontrols. BaselineV24 source preserved.
ChartLibrarylibfile_0108d4230cfc8191997991483bcfd936. settings.json documentsactualoptions, carXMLcomparison andno drops. SummaryJSONsholdthresholds/strata/hash. Chartselectedexamples notallruns.
