# Drift School - start here

**Goal:** a free Windows companion to Quinn's real-life drift courses.

## YOU ARE HERE: Step 1 - confirm a repeatable driving baseline

| Item | Current answer |
| --- | --- |
| Latest playable version | **V25 game + V25.1 replay viewer** |
| Last meaningful handling improvement | **V24 continuous steering**, retained in V25 |
| Current task | Restore the download, then confirm the improved handling is still recognizable |
| Unresolved problem | Drifts can still feel knife-edged; remaining balance/snap cause is not established |
| Next decision | Which reference setup feels controllable enough to investigate? |
| School-ready? | **No.** Teaching suitability has not been established |

## Download and drive

**Download repair in progress:** [follow the new Windows build](https://github.com/DiscoQuinn/Drift-School/actions/runs/46200475396). The refresh rebuilt all dependencies and passed 13 helper tests, but reached its 60-minute cutoff while compiling the game. A diagnostic upload also confirmed the account's Actions artifact storage quota is exhausted.

The build pipeline is being repaired: a 120-minute limit for cold builds and uniquely tagged private [test releases](https://github.com/DiscoQuinn/Drift-School/releases) for ZIP downloads, instead of expiring Actions artifacts. No paid plan changes or artifact deletions are made. Handling/defaults remain unchanged. A direct verified download link will replace this notice after upload.

V25 adds the numeric BODY DRIFT angle and native replay. V25.1 locks the replay car nose up. These changes are review tools, not another handling revision.

To record: **Record / Logs > Start recording**. To review: **Record / Logs > Replay saved log**. The existing CSV.GZ is also the replay source.

## One next test - no new physics change

Drive freely and establish whether you still recognize V24's improvement. You do not need to hold a prescribed drift angle.

**Test settings reset on a fresh game process launch.** Startup gain is 1.0 / response 60 ms / fixed-temperature grip at 80 C. Gain 0.9 was an experiment, not a saved default.

A **proposed comparison setup**, matching prior promising runs:
- Steering **NEW CONTINUOUS**; road follow gain **0.9**.
- Response **60 ms**, then compare **20 ms** while holding the other choices fixed.
- Rear differential **LOCKED**; temperature grip **BYPASS** for that comparison.
- Record the effective car configuration; do not silently apply a new Workshop preset.

This is a provisional reference, not an accepted best setup or a new default. The shipped gain remains 1 / response 60 ms. Prior attempts differed in speed, angle and driver adaptation; 20 ms vs 60 ms is unresolved.

**Success:** repeatable initiation, catch, sustained slide and controlled unwind, with speed/radius/body angle together in the intended 0-45 degree range. Fewer spins alone is not success.

## What we know

- Quinn reported a substantial confidence improvement with V24 steering; this remains the baseline to preserve.
- Gain 0.9 produced promising examples; it has not been established as universally best.
- Temperature grip loss did not explain the selected catches reviewed with applied grip multiplier 1.
- Tire combined-slip response, steering-force balance and drivetrain effects remain investigation topics, not a completed diagnosis.
- Compilation and render tests do not establish real-world handling or school readiness.

## How we keep this obvious

1. Start each session with **CURRENT STEP / LAST RESULT / NEXT ACTION**.
2. Keep one candidate and one current question visible; park other ideas.
3. Separate **Quinn's driving feedback** from **car/game limitations**.
4. End each session by updating this page and [PROJECT_STATE.json](PROJECT_STATE.json).
5. A build is accepted for handling only after Quinn evaluates it. A tool update does not count as a handling improvement.

**Current backlog:** new tire/mass/suspension retunes, extra workshop features, lesson builder, badges, automated student scoring and 3D replay. Revisit after the driving baseline is established.

## Continue here or in another coding chat

Read this page, [AGENTS.md](AGENTS.md), [PROJECT_STATE.json](PROJECT_STATE.json), and the latest linked checkpoint before changing anything. Source, scripts and checkpoints are saved in this repository; do not rely on one long conversation.

- [Latest handling comparison](build-notes/v24-gain-response-runs4-7.md)
- [V25/V25.1 use and verification](build-notes/v25-telemetry-replay.md)
- [Reorganization checkpoint](build-notes/project-restart-2026-11-28.md)
- [Older front-page history](build-notes/project-history-readme.md)
- [Source reconstruction and licensing](SOURCE.md)

Based on Speed Dreams 2.4.2, pinned upstream plus repository overrides. Default car: Kanagawa Z35 GT-S (non-GT-R). Keep the source/license material with redistribution.
