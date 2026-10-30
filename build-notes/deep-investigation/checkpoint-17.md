# Checkpoint 17: suspension unit assumption corrected

Reviewed fresh main b4255860157cc70d80553cb6eaff860eebed9fb4, README and checkpoint16. Recovered exact pinned src/libs/tgf/params.cpp from upstream commit 664cbcb196cbacbdf96dbc38d9ce2029e47587aa. Preserved research-only conversion excerpt beside susp.cpp. No game changes or builds.

IMPORTANT CORRECTION: the conditional lbf conversion in checkpoint16 does NOT match the actual parser. evalUnit maps lbs/lb to 0.45359237 kg, NOT 4.44822 N. GfParmUnit2SI tokenizes slash expressions with all following tokens inverted. Thus both lbs/in and lbs/in/s receive numeric multiplier 0.45359237/0.0254 = 17.8579673 (seconds factor 1). There is no gravity multiplier. Although dimensional labels are unconventional for suspension stiffness/damping, these are the numeric values passed into the force model. SimSuspConfig reads NULL units, and SimSuspReConfig assigns them directly; no later gravity conversion in these assignments.

Recorded 1400 spring -> 25001.1543 numeric spring coefficient; effective local corner derivatives after ratio squared: front 60065.2731, rear 56252.5971 N/m in the force model. Slow bump 310/320 -> effective front 13300.1676, rear 12857.7365 N*s/m. These replace checkpoint16 conditional 589039/551650 and 130430/126091 estimates, which were too large by 9.80665.

Using the SAME simplified base-mass corner assumptions as before (1277*.53/2 front, *.47/2 rear), uncoupled undamped frequencies are 2.1204/2.1790 Hz and slow-bump damping ratios 1.4750/1.5647. Not measured modes; fuel, unsprung/tire compliance, pitch/roll coupling, fast damping branch and travel/contact limits still excluded. Therefore prior 'very high stiffness' suspicion is substantially weakened. Do not retune from either set of simplified numbers.

This is a source-unit interpretation issue, not proof the game contains a unit bug: legacy car authors may have authored values against this convention. A real-car comparison must use actual numeric SI setup outputs rather than interpreting labels literally. Proposed next instrumentation: dump effective spring/damper coefficients and bellcranks after reconfiguration; controlled pitch/roll response, without steering/tire changes, only upon later build authorization.

Next: resolve relaxation macro, differential/reflected inertia; finish readable comparative charts and thermal evidence synthesis. Keep conditional assumptions visibly separated from verified source.
