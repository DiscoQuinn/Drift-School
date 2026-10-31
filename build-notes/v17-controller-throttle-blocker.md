# Controller throttle blocker: v17 retest

Fresh main reviewed: 0a18790ef53e69cb79d83add26e90f32fdcaee12. README, workflow pins, tire-transition checkpoint07, current rthumandriver.cpp, gui.cpp and pinned upstream src/libs/tgfclient/control.cpp reviewed.

## Evidence
Quinn explicitly reports never using full throttle in drift-v17-1793470297-2.csv.gz (Library libfile_6718d23702e8819198b05585ce52b550). Prior analysis: 2692 samples, 100Hz, raw throttle -1 (1928) or +0.99997 (764), calibrated/mapped/final throttle zero or one. Thus 7.64 seconds of sampled full command cannot be interpreted as deliberate full trigger travel. Controller family confirmed Xbox/XInput; exact model, connection and remapping software not established.

## Source audit
Pinned upstream 664cbcb196cbacbdf96dbc38d9ce2029e47587aa control.cpp GfctrlJoyGetCurrentStates polls SDL_JoystickGetAxis and divides by 32768. This preserves intermediate signed 16-bit values; there is no binary threshold in this polling loop. rthumandriver captures schoolThrottleRawAxis from the selected joyInfo->ax slot before clamp, exponent or gain. Reported sensitivity/gain both one cannot explain endpoint-only raw input. Axis-to-button handling reads axes but does not overwrite them. School reserved-button handling clears button states only.

Sources:
- https://forge.a-lec.org/speed-dreams/speed-dreams-code/src/commit/664cbcb196cbacbdf96dbc38d9ce2029e47587aa/src/libs/tgfclient/control.cpp
- https://github.com/DiscoQuinn/Drift-School/blob/0a18790ef53e69cb79d83add26e90f32fdcaee12/overrides/src/libs/robottools/rthumandriver.cpp
- https://wiki.libsdl.org/SDL2/SDL_JoystickGetAxis

## Decision and next discriminator
Input is the immediate blocker to handling evaluation. Do not soften engine/tire response to mask it or automatically replace controller bindings with guessed axis numbers. Remaining candidates: wrong device/axis binding; controller/remapper trigger-to-digital mode; device/backend problem. Not proven hardware failure.

Check Windows controller test while slowly squeezing only RT. If continuous there, rebind game throttle to that trigger axis and recalibrate released/full range; confirm in-game partial values before driving. If binary there too, inspect controller profile/remapper/hair-trigger configuration before game changes. Steering neutral bias remains distinct: helper5 is calibrated left-minus-right command, not raw physical stick, so it cannot establish physical stick deflection.

Earlier driving advice based on full game throttle must be qualified: final command does not prove driver finger position. No handling change or build submitted by this checkpoint. Next source candidate, if Windows input is continuous but game remains binary, should expose selected device name/index, axis index/range and all live raw axes so binding/backend can be isolated rather than guessed.
