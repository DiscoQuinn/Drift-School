# V15 Windows verification

Code commit: a682e60458104de12ea9a5682191b88c5731f043
Run: https://github.com/DiscoQuinn/Drift-School/actions/runs/40999934033
Result: success. Windows logs confirm 11/11 tests passed (including drift_trim), game compilation/staging completed, package/bin/speed-dreams-2.exe installed, and the game artifact finalized successfully.

Game download: https://github.com/DiscoQuinn/Drift-School/actions/runs/40999934033/artifacts/12952968589
Artifact: Drift-School-Windows-early-test; 125283921 bytes; expired=false at verification.
SHA256 (GitHub uploaded ZIP): bba53039bdcbc0ec681ad8791fe33e8e71e53591a37cee69c08212ea2df385e6
Expiry: 2026-11-13T04:03:38Z.
Diagnostics artifact: 12952968590.

Validated: local controller/math tests, fixed-recorded-contact replay, Windows test suites, full compilation and successful package upload associated with the exact candidate commit. No Windows game launch, visual inspection or controller driving was performed by the agent. This verifies delivery, not driving feel or real-tire behavior. Candidate details/test procedure: v15-bounded-slide-trim.md. Extract fresh; do not mix DLLs with previous packages. Default fixed80 C and slide trim5 degrees. Recommended comparison:5 versus0 degrees while keeping all other settings unchanged and watching slide engagement.
