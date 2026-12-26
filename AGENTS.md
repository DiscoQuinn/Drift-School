# Drift School working agreement

Read README.md and GUIDES.md first. Follow the development branch link to its AGENTS.md and PROJECT_STATE.json. Main contains the historical game and the release promotion workflow.

- Goal: a free companion to Quinn's real-life drift courses. Quinn is the driving/domain reviewer and prefers concise visual explanations.
- Preserve the V24 handling improvement retained in V25. Review-tool updates are not handling improvements.
- Resume the current step rather than restarting the whole audit or adding more features.
- Start updates with CURRENT STEP / LAST RESULT / NEXT ACTION in plain language. Keep the development handoff on the active test branch. Refresh GUIDES.md on main after each verified release.
- Separate driving feedback from car/game limitations. Driver adaptation and unequal attempts prevent causal build claims.
- No fixed-angle demand before the car is controllable. Success combines speed, radius, body angle and controlled unwind.
- Organization and download restoration do not authorize speculative handling/default changes. Honor later explicit build/change requests without repeatedly asking for authorization already provided.
- Use checked current head, preserve unrelated work. Documentation/research-only commits use [skip ci]. Do not create automations.
- Repository reconstructs pinned upstream using overrides/scripts; inspect SOURCE.md/workflow before assuming complete source is present.
- Do not label compilation, mathematical sweeps, frozen-contact tests or render checks as real-world validation or actual playtesting.

## Maintaining the handoff

- After major changes, update the relevant developer guide, decision record, tests, README and PROJECT_STATE.json. Record the reason, rejected alternatives, evidence and remaining uncertainty. Keep previous decisions with their dates and mark replacements.
- Assign each contributor a bounded task and file ownership. One integrator reconciles findings and updates shared state. Keep private instructor records, local paths, telemetry and unpublished plans out of the repository.
- Check the actual published release and matching tag. The default branch contains historical game code. Base development on the latest verified version branch, including its documentation commits.
- Publish a versioned Windows ZIP and matching .sha256 with the existing windows-test-RUN-ATTEMPT tag. Preserve historical tags. Leave initial publication as a prerelease until verification succeeds. The default branch's Latest Windows download workflow promotes checked packages. Check both /releases/latest and refs/tags/latest before reporting success.
- Never edit a versioned tag to repair a download. Rerun the promotion workflow with the successful build's Actions run ID if necessary. See [release procedure](https://github.com/DiscoQuinn/Drift-School/blob/main/RELEASING.md).
