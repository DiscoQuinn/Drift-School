# Checkpoint20: explicit exposure and run counts for synthesis

Fresh main d2680de4805102adaa5a53700213a9a798542a7f, README/checkpoint19 and durable steady-all22.csv reviewed. New aggregation saved as steady-version-summary.json. It aggregates existing reproducible results, not a new raw-log reanalysis.

Standard criterion: longest simultaneous stable speed/radius/body-angle interval from steady.py. Counts are RUNS with >=1s qualifying interval, not independent attempts or success probabilities. Nested angle bands end at45deg, so do not add bands. Eligible seconds are exposure, not sustained stable seconds.

|Build|Runs|10-45deg >=1s runs|25-45deg >=1s runs|35-45deg >=1s runs|
|---|---:|---:|---:|---:|
|v10|6|1|0|0|
|v11|4|2|0|0|
|v12|2|1|1|0|
|v13|1|1|0|0|
|v14|7|7|4|1|
|v15|2|2|0|0|

V14 35-45 exposure33.75s vs V15 2.70s; negative-angle exposure30.15 vs2.40s. Thus both mostly one direction (~89%). V14 has far more opportunities to produce a long best segment. Its higher per-run medians remain descriptive; these are NOT matched build trials and cannot establish a causal regression or effect size. V14 combines different thermal settings; inspect individual run metadata for any thermal comparison.

New useful distinction: both V15 runs manage a >=1s interval in broader10-45 band, but neither does so in25-45. Therefore calling V15 completely undriveable would overstate the data; calling it a high-angle solution would also be unsupported. V14 itself has only1/7 runs with>=1s at35-45 under standard tolerances. The difficult high-angle window is not resolved in either version.

Final report should show per-run dots and exposure alongside aggregates, tolerance sensitivity and direction bias. Do not show pooled version totals as causal performance scores. Zero longest value means no qualifying interval >=0.30s under search, not no drifting. Need speed-stratified raw reanalysis still outstanding. Game unchanged, no build.
