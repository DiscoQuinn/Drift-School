# Download restoration infrastructure repair - 2026-11-28

CURRENT STEP: Restore the V25/V25.1 baseline download, then confirm one reference driving setup.
LAST RESULT: Rerun attempt2 of workflow41274892819, job141132259633, was cancelled after approximately60minutes. Dependency cache was absent (logs22:01:21); cold dependencies finished near22:55. All13 helper tests passed. Dependency cache was saved successfully22:55:40, before game compilation was cancelled at23:00:31. No C/C++ error or link error was found in the captured build log; compilation did not finish, so no game build success is claimed.
A separate always-run diagnostics upload failed23:00:32 with: "Artifact storage quota has been hit. Unable to upload any new artifacts." No playable package or Workshop/replay self-test ran in this attempt.

## Targeted repair
- Increase existing job timeout60->120minutes for cold-cache builds. Keep dependency cache/pins and helper checks.
- Replace Actions artifact publishing with a private GitHub prerelease ZIP and SHA256 file. Tags include workflow runID and attempt, so existing playable releases are not overwritten.
- Give the workflow the repository contents write permission needed for release publication; checkout does not persist credentials. GH_TOKEN is scoped to the publishing step's environment.
- Do not change account billing, delete unrelated artifacts, change repository visibility, or modify game handling/defaults.
- Remove quota-dependent diagnostic upload steps. Build output remains in job logs. Packaging/self-test errors still fail the workflow and release publication must succeed before a download is reported.

This updates the existing Windows workflow, not an additional automation. GitHub's documented release-assets facility is intended for binary distribution and is separate from Actions artifact storage. The repository remains private: Quinn must sign into the authorized GitHub account to open release/download links.

NEXT ACTION: Build from this repair commit, inspect complete logs if it fails, verify source SHA, release asset size/digest and completed self-tests before reporting a download.

## Verified result
Repair source 35ac0b64a18a32aeaa05cd6ffd3d6a9630ab30b8; workflow46200475396/job141151292996 SUCCESS. Dependency cache restored from the prior cancelled attempt's saved key. All13 helper tests passed; all4 replay tests passed; packaged executable reported passed=true for eight Workshop render paths plus replay render/load/seek, timing/units/validation/atomic overwrite. Game compilation/staging, native executable packaging and release publishing succeeded.

Release https://github.com/DiscoQuinn/Drift-School/releases/tag/windows-test-46200475396-1
ZIP https://github.com/DiscoQuinn/Drift-School/releases/download/windows-test-46200475396-1/Drift-School-Windows.zip
AssetID 806353108; bytes 137365153; SHA256 b434c54090ccc3689018d9560d53eee7b271a868d8f808894283dc11c762f29f. Asset state uploaded; release source SHA matches repair commit; ZIP digest matches release notes. Checksum sidecar also uploaded. No paid plan setting, account artifact deletion, repository visibility change or game handling/default change was made.

CURRENT STEP: Confirm a repeatable driving baseline. LAST RESULT: Download restored. NEXT ACTION: Quinn drives the V25/V25.1 candidate and chooses one reference setup. This CI success is not a handling improvement or an assistant playtest.
