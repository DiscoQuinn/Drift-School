# V25 telemetry replay and numeric drift angle

User requests a build with replay and a numeric body/travel angle after being unable to compare prior gain/response settings from memory. Base checked main bfe146f9b6b4df81ea20fe90782fa57f6ca7b00c, README and v24-gain-response-runs4-7.md. V24 handling is preferred and preserved: no controller, tire, suspension, mass, temperature, differential, engine or input-default changes.

## Use
Record normally. Open Record / Logs, then **Replay saved log**. An active recording is stopped and flushed first; the simulation remains paused. The bundled native Drift-School-Workshop.exe opens in replay mode. Click Open driving log and select the CSV.GZ. The existing Workshop button still opens the editor. Keep the executable beside the game. Return to the game and Return to driving when done.

Replay shows a schematic car and actual recorded front/rear wheel headings following the recorded world path (body locked nose-up, recent 8 seconds). Gold arrow is body travel. Controls: Play/Pause or Space; Left/Right or sample buttons step exactly one sample; +/-5 seconds; time slider; playback 0.1/0.25/0.5/1/2x; view width 30–200m. Right panel: body drift in degrees and side, speed, gear, delivered final throttle, pre-intervention mapped throttle when available, brake/handbrake, steering command, driver offset and road baseline, actual front wheel headings, gain/response/mode/differential enum. Steering modes 0 ORIGINAL / 1 NEW / 2 DIRECT / 3 legacy; diff 0 NONE / 1 LOCKED / 2 OPEN / 3 LSD (native enum).

This is a **read-only 2D telemetry replay**, not original gameplay video, a textured 3D replay, physics resimulation or a replay that can resume driving from a saved state. Car outline is schematic, not measured suspension geometry. No track scenery or original camera is recorded. UI values and force probes retain their documented different sampling phases; a replay does not make them synchronous. No causal or momentum closure claims from visual alignment.

## Storage and synchronization
No extra replay recording is needed and CSV columns/sample rate remain schema6/100Hz. Filenames and metadata now V25. All playback channels share the same recorded row and simulation timestamp. Player selects the self-contained log; no fragile cross-file ID required. Existing V24 files supported, missing optional channels displayed unavailable. No reading of presets or applying parameters during replay. Recording size remains effectively the same apart from version text. Video would be a separate future recording, not silently captured here.

Samples are held without interpolation: the car may move in small steps at slow motion. Simulation time, elapsed time and sample number displayed. Gaps >25ms counted, and held-gap warning shown when playback falls inside a gap. Time must strictly increase; malformed/nonfinite required pose/input data rejected, never silently repaired. 128MiB expanded text and 300,000-sample limits bound loads. The loader is synchronous; opening a large recording may briefly pause the viewer, not game physics (which is already paused).

## Live angle
Bottom-right numeric **BODY DRIFT** is abs(atan2(body lateral velocity, body forward velocity)) degrees, plus LEFT/RIGHT sign. Beyond45 orange. Under0.5m/s or invalid data unavailable. This measures travel relative to body at the CoM, not an individual rear tire's slip relative to its wheel rim. Reverse can read near180; it is not silently folded into a forward drift angle. Tire slip labels retained separately.

## Checks and limits
Headless parser tests: compressed comments, optional missing channels, timestamp boundaries/sample hold, signed45deg and reverse180, standstill invalidity, nonfinite/duplicate-time/missing-schema rejection. Real V24 run7 loads7252samples341.892–414.402s. Packaged --self-test now also renders replay with synthetic data and exercises sample stepping. Existing eight Workshop render paths retained. Windows compile/package and executable self-test are required before reporting a download. Neither compilation nor render checks mean actual driving or interactive Windows playtesting.

Next: Quinn can identify moments using replay simulation time and throttle, without being asked to remember unseen settings. Optional future 3D pose replay or video capture needs separate rendering/camera work. Preserve V24 comparison settings while evaluating UI.

## Verified Windows package
Source6c96c0680b5e51f2297efc40aa29a68c0ad34345; successful workflow41273593975, artifact13071045072,137238132bytes, expires2026-11-15T04:43:13Z. Download https://github.com/DiscoQuinn/Drift-School/actions/runs/41273593975/artifacts/13071045072 . Windows steering/motion helper tests, game compile/stage, headless replay parser checks, packaged eight-tab Workshop plus replay render/load/seek self-test, upload all passed. Local Tk test also opened all seven V24 logs (5015–16393samples), run7 playback clock advanced, pause/sample-step and900x700 redraw passed. Local screenshot inspected; Windows interactive launch/game driving still needs Quinn.

First submission14039334fa5be1ab0e01f101cdb48b3c5a269ada/run41273334919 was superseded/cancelled to move numeric readout into dedicated y309–340 strip, avoiding existing rear tire rows y43–69. Only use final artifact above. No handling source/default changes. Reproducible checks in drift-school/workshop/test_replay.py and workshop_app.py --self-test.

## V25.1 viewer orientation correction
Quinn finds the rotating north-up car disorienting. The replay now locks the car nose up, with body-left on screen-left, matching the live telemetry view. Recorded world path rotates into the current body frame; wheel headings and gold travel arrow remain relative to the fixed body. The fixed grid is a body-view distance guide, not a north-up road grid. Updated labels remove north-up claim. Camera rotation only: telemetry, timing, CSV schema, game handling/defaults unchanged. Existing V24/V25 logs supported. Viewer title V25.1; recorder stays V25 because game/log format unchanged.
Checked parent7b6012186993fe1c1c609ea2a84feef99ec6aabc. Cardinal/oblique/reverse headings and +/-pi wrap tested for forward-up and left-left transforms. Packaged viewer render/seek test remains in existing Windows workflow. Build result pending.
