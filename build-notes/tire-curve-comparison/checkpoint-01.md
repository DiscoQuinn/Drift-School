# Curve-comparison checkpoint 01 — 2026-10-31
Fresh head 27aae92502ab71e690a9a34ea80fdca93cdb5ef1; README, tire-transition checkpoint07, static_sweep.py and current wheel.cpp read. Research only; no handling/build changes.

## Verified scope correction for plots
Current wheel.cpp static magnitude includes (1+s*simSkidFactor[skill]); load sensitivity uses mu=wheel.mu*(lfMin+(lfMax-lfMin)*exp(lfK*Fz/opLoad)); final allocation also multiplies separate LongMuFactor/LatMuFactor. Existing static_sweep.py omits these factors intentionally: label it common-scale shape, not exact effective absolute force. Next pass must recover effective skill coefficients, per-axis factors and load parameters before publishing absolute curves. SLOWGRIP force filter bypass verified again. Near-zero velocity has distinct branches and plotted forward rolling curves must not be extrapolated to standstill/reverse.

## New primary measured-data leads
1. Bühler, Philipp; Zhang, Meng; Gießler, Martin; Vollat, Matthias (ed.); Ruf, Miriam (ed.), KIT, 2025. Tire’s force transmission characteristic on dry asphalt measured at the inner drum test bench of KIT.
Landing https://publikationen.bibliothek.kit.edu/1000181287
DOI https://doi.org/10.35097/p0rr2jc5wmf0drf8
Dataset https://radar.kit.edu/radar/en/dataset/p0rr2jc5wmf0drf8
Landing explicitly describes measured lateral/longitudinal dry-asphalt time series transformed TYDEX C to H/W and characteristic curves. Separate slalom files are SIMULATED vehicle inputs, not measured tire curves: exclude from measured comparison. Landing license CC BY-NC-SA4.0; do not copy into game assets or imply unrestricted license. Raw download not obtained yet; DOI fetch timed out. Tire/test conditions still unknown; not usable numerical comparison yet.

2. Garcia-Pozuelo Ramos, Mendoza Petit, Diaz, Gutierrez Moizant, Olatunbosun, 2025. Data of publication Automatic Full Slip Detection System implemented on the Strain-based Intelligent Tire at severe maneuvers.
DOI https://doi.org/10.21950/CYZEAH
Metadata https://portalinvestigacion.uniovi.es/documentos/67a9c7d519544708f8c73efd
Landing CC BY4.0; describes raw 0deg.xlsx and raw/preprocessed 6deg.xlsx,14deg.xlsx at multiple loads. This may supply direct combined-slip comparisons without inventing generic curves. Actual host https://edatos.consorciomadrono.es/citation?persistentId=doi:10.21950/CYZEAH denied automated access (Anubis). Do not circumvent protection or claim raw recovered; seek legitimate public API/export/mirror/author paper. Tire/pressure/speed still unverified.

## Secondary thermal leads, NOT yet full-text evidence
https://www.mdpi.com/2075-4442/4/3/29 aircraft tread rubber external heat source/IR study; distinguish imposed heat experiment from frictional skid.
https://research.uni-hannover.de/en/publications/experimental-friction-and-temperature-investigation-on-aircraft-t/ Linke et al2014, rig/IR tread cooling. Aircraft compound, not road-tire calibration.
https://www.iaeng.org/publication/WCE2016/WCE2016_pp1199-1204.pdf surface/bulk heating study; need inspect conditions and figures before extracting time constants.
No numerical thermal time constants claimed.

## Next priorities
Retrieve legitimate KIT raw files/metadata, then extract measured points with provenance and consistent sign/frame definitions; fallback accessible primary plotted curves only with explicitly digitized uncertainty. Recover exact game scale parameters and produce reproducible curve CSV/chart script. Present normalized shape separate from absolute force. Then thermal full-text measurements. Final chart/report due15:40Pacific; preserve user-facing artifacts through Library. Corrected-controller log is valid analog input; do not conflate past binary logs with finger position.
