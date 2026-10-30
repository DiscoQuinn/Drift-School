# Checkpoint19: tire-test measurement location and data access

Fresh main 2aa890b8154bd6db2cc4e453aa03ad1e57e00bf0, README/checkpoint18 reviewed. Game unchanged. Thermal research narrowed to primary experimental documentation.

Source A: Edward M. Kasprzak, FSAE TTC Round6 guide, 11 August2015; tests May2015, Calspan.
https://www.millikenresearch.com/Contents_Round6.pdf
Verified:100Hz acquisition; three IR tread channels, sensors 270deg from footprint. Carcass needle readings taken after runs, not continuous synchronized core traces. Low-speed transient procedure stops tire, sets -1,+1,+6deg slip then rolls forward to observe force/moment response distance. Tires are small FormulaSAE constructions, not Z35 street245 tires. Public guide is NOT raw dataset. Sensor position matters: a rotating tread region cools/travels before IR observation; a trace cannot be equated to instantaneous contact flash temperature. No sensor response-time specification or fitted thermal time constant obtained.

Source B: official consortium overview/access terms, accessed October30 2026; page publication date unspecified.
https://www.millikenresearch.com/fsaettc.html
Tests use flat belt with120grit paper; nominal25mph, with matrices varying by round. Raw data restricted to members; redistribution prohibited and commercial use excluded under stated terms. Thus NOT an open dataset for shipping in our freely shareable game. Free distribution alone does not establish permission. Academic test methods inform research; actual game calibration would require suitable data rights and street-tire/surface applicability.

Implications: separate contact/flash, transported tread surface, and carcass observations; log sampling rate is not sensor bandwidth. Relaxation length measurements concern force buildup with travel, not automatically a thermal lag. Avoid fitting one fixed millisecond filter to all speeds/states. A prospective experiment needs known sensor angular location, tire radius/RPM, IR emissivity/calibration/response, belt/road temperature, load/pressure/slip, plus distinct bulk measurement.

BeamNG search returned community thermal mods; these are not official release evidence. Prior official Calspan collaboration blog establishes testing, not a released thermal model or accessible calibration data. Official release-note verification remains incomplete; do not state thermals shipped.

Next: exact numerical macro/differential audit and final readable charts. No new measured time constants claimed.
