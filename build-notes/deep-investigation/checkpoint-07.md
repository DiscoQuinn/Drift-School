# Checkpoint07: exact source recovered; throttle intervention located

Fresh main README/checkpoint06 read. Git clone --filter=blob:none --no-checkout https://forge.a-lec.org/speed-dreams/speed-dreams-code.git finally succeeded. Exact git show664cbcb196cbacbdf96dbc38d9ce2029e47587aa:src/modules/simu/simuv5/car.cpp andtransmission.cpp recovered (not HTML). Local /tmp/source7/upstream is disposable; repeat clone/show if absent. GitHub mirrorbrhndursun/speed-dreams-simuv5 does NOT resolve our pinned commit, so do not substitute it.

Exact upstream source SHA256 car.cpp273836514b1026e3287b3bad00d1c742a26f3a05683e22ddaee906c6c1f67508; transmission.cpp26c1eb837fde413317120be2fd5866628361933b346f9c7d077840ec9f1a9868. Need inspect fork overrides before asserting every upstream branch remains unchanged in game.

car.cpp196: fuelMass defaults1.0(config mayoverride). Lines638-641 translation uses totalmass=car->mass+fuel*fuelMass. Therefore1277kg base is insufficient for exact force/momentum balance. Logs do not contain dynamicfuel, so fullmass history requires instrumentation/reconstruction; no exact momentum-conservation claim yet.

transmission.cpp old gear-change branch~246-267: CLUTCH_RELEASING withtimeToRelease>0 andtransferValue>.99 automatically sets transfer0, updatesfreeinertia, andclampsaccelCmd>.1 to.1. This is a real separate source of throttle intervention, not controller sensitivity. Need inspect FEAT_REALGEARCHANGE selection and effective configuration plus override absence before declaring exact runtime branch established.

Reproducible throttle_audit.py processedall9 logs with throttlepath instrumentation(v14/v15). Every mapped-calibrateddifference0; sensitivity1 throughout. Each observedmapped>finaldifference is finalcommand.1. Clamps mostlycoincide clutch0. No clamps in10-45deg moving>7m/s samples except.18s inlastlarger-angleV14. V15zero-trim hasNO throttle intervention anywhere. Thus this clamp deserves audit/futuretoggle but doesnotexplain its17.6-18.0catch or mostrecordeddriftbalancefailures. ResultsJSON includesperrun exposure. Do not overgeneralize absence to otherprofiles/inputdevices.

No gamechanges/builds. Next: use newlyrecoveredexactsource for forceintegration phase/mass/yawinertia/brake/handbrake andsourceflags. Copy durable research extraction script or compressed source recovery checkpoint only ifnecessary; pin+hashes suffice tofaithfullyrecover. Prioritize latestsource overunverifiedmirrors. Thermalresearch/full22metrics alreadycheckpointed; finalreportcharts stillpending.
