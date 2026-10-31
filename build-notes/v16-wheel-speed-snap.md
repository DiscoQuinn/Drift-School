# v16: isolated low-throttle wheel-speed snap experiment

Default mask28671 adds bit14 to prior12287. Human wheel-speed crossing overwrite bypassed by default. Existing SLOWGRIP denominator, force-filter selection, prespin update, drivetrain relaxation and sharp handbrake remain unchanged. Test Settings Wheel-speed snap button restores ORIGINAL live. Fixed80C and all v15 steering preserved: research does not yet justify a force-aware steering implementation or broad tire retune.

Compare BYPASS/ORIGINAL on same surface/gear/temperature, gentle throttle lifts and matched donuts. Record both; use RB/F12 and R3/Insert markers. Constant-throttle V14 catch cannot be explained by this low-throttle branch: this candidate is a hypothesis-isolation build, not promised cure. No new dynamics tuning or true caster claim.

Validation: exact branch/UI/default anchors checked before mutation, diff limited to new bit and toggle. Windows CI compilation/tests/package pending. No local full-engine playtest. Numeric branch retains prespin update even bypassed; avoids accidentally enabling alternative relaxation path. Bit14 is included in existing assist-mask telemetry.
