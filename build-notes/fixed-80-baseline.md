# Fixed 80 C diagnostic baseline

Quinn reviewed the three v14 recordings and selected FIXED 80 C as the default for further yaw-response and countersteer investigation. Change only schoolSettings[7] from 2 (BYPASS) to 1 (FIXED); selector [8] remains 80 C. Existing assist bypass mask, Pro, steering, tyre-force curve, drivetrain and suspension are unchanged. The controls are process-local atomics, not loaded from a saved thermal preference; restarting the new executable starts FIXED 80 C.

This fixes the temperature used for the direct thermal grip multiplier, not the simulated physical tyre temperature. Actual heat, pressure, wear and graining continue evolving. HUD tyre temperatures remain actual simulated temperatures. At this model's 80 C optimum the direct thermal multiplier is 1, as in BYPASS, so this default change alone is not expected to improve handling relative to bypass.

Future investigation: distinguish fast tread/contact-surface temperature from slower bulk/core temperature, audit heating/cooling time constants and their grip coupling against primary measurements. Quinn's surface/core explanation is a hypothesis, not established by these recordings. Do not invent time constants or alter the force curve on that assumption. Priorities remain abrupt yaw/momentum response and steering tracking; temperature modelling is deferred while this controlled baseline is used.

Validation: inspected fresh main and exact settings initializer; changed one mode value only and retained 80 C. No Windows runtime validation performed for this default-only change. Push requests the normal Windows CI build; successful compilation must be checked separately.
