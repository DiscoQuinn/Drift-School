# How the school teaches and grades

[Handbook](README.md) · [Session data](TELEMETRY.md) · [Regression cases](drift-school/tests/station_coach.cpp)

The central question for a student is “What should I feel for on my next attempt?” The software observes motion and controls. It can estimate the likely technique. Only the student can say what they intended or felt.

## The learning route

```mermaid
flowchart TD
    A[Four parts of a drift] --> B[Donuts]
    B --> C[Figure 8s]
    C --> D[Full Corner]
    C --> E[Manji]
```

Students can drive immediately after first-use setup. Choose **Drive the intro** to explore the four coloured areas. Stop on a colour to discuss just that phase. The offline handbook is available for deeper reading. The learning order is a recommendation. Manji is an additional simulator exercise.

| Phase | What the instructor looks for | A useful distinction |
|---|---|---|
| Setup | Direction, position relative to the intended arc and approach momentum | Standing starts work for donuts. A rolling approach changes how the driver can initiate. |
| Initiation | How the rear broke traction and how promptly the driver caught it | A power over or clutch kick adds drive. A handbrake entry or lift sheds speed. A flick uses weight transfer. Recognizing the entry alone says little about the catch. |
| Control | How throttle and countersteer maintain the line | A tidy-looking circle may hide repeated corrections. Find when the radius or angle first changed. |
| Exit | How the driver returns to grip or connects another slide | Grip after a completed corner can be a good exit. Grip between two required slides can break the link. |

## Worked example · a first-gear donut

The driver gets one complete lap in the correct direction and gear, stays in the ring, and neither spins nor loses the exit. For this example the car unwinds smoothly. The evaluator assigns 60 for completion, 12 for gear, 18 for staying in the ring and 10 for the exit. The result is 10/10. The instructor should identify the balance that worked and finish there.

Now suppose the same lap used the wrong gear. The arithmetic would still yield 88 points before rounding. The attempt fails the clean-run condition, so its grade is capped at 7. A useful review can acknowledge a stable circle and point out the marked gear without inventing a driving fault.

### What the code actually checks

These thresholds follow the V46 [circle lessons](overrides/src/modules/userinterface/legacymenu/racescreens/school_donut_lesson.h) and [station lessons](overrides/src/modules/userinterface/legacymenu/racescreens/school_station_coach.h). Keep these details on the analysis side of the review.

- **Donuts.** Gear circles have radii 12.5, 25 and 50 m. A non-spin slide shorter than 0.45 s remains unscored. An incomplete attempt earns up to 45 base points from slide duration. The line component is the integer part of 18 times the fraction inside. Less than 20% outside, a completed lap, recognized direction, correct gear and no spin or lost exit are required to remove the cap. A stop or aligned exit can earn the exit points. A spin or lost exit forces zero.
- **Figure 8s.** The same base scoring uses a completed eight. Crossing the gate without switching early or late supplies the final ten points and is required for a clean pass. Diagnose release of the old slide, crossing and catching the new slide separately.
- **Full Corner.** A spin, excessive rotation, losing the drift before exit or more than 0.25 s off line forces zero. A pass needs completion, a clean exit, at least seven of nine arc sections, at least 65% slide coverage, no excessive wobble and at most 0.25 s in the wrong gear. All nine sections with at least 85% coverage can score 9 or 10. Precision for 10 requires an observed apex, absolute apex error ≤1.75 m and mean error ≤2.25 m.
- **Manji.** Second gear, nine cones, eight intervals. Spin, a broken link, excessive rotation, cone contact or more than 0.25 s off line forces zero. Passing also requires a slide by the first cone, completion, a clean exit, at least seven linked cones, no missed cone, at most 0.25 s wrong gear, at least seven similar amplitudes and timing penalty ≤2.25. Grade 8 gains a point for all nine similar amplitudes and another for nine linked cones with timing penalty ≤0.75.

### What counts as an on-time Manji switch?

The old slide releases before the next slide builds angle. V45 estimates the point of neutral body slip between samples, then waits for the opposite slide to develop before the next cone. Each of eight gaps can earn credit once, within five metres of halfway. This keeps a smooth catch eligible without giving credit for weaving in grip. The point of neutral slip does not measure when the driver first moved the weight.

Timing belongs to **Control**. Compare the early, late and mixed cues with what the car did. **Exit** covers returning to grip after the last cone and crossing the finish. The display separates the linked cone count from switches that earned timing credit.

Read [circle scoring](overrides/src/modules/userinterface/legacymenu/racescreens/school_donut_lesson.h) and [corner and Manji scoring](overrides/src/modules/userinterface/legacymenu/racescreens/school_station_coach.h) for the exact detection windows. In particular, an off-line event has different consequences across exercises.

## How feedback reaches the student

```mermaid
stateDiagram-v2
    [*] --> Off
    Off --> Observing: First tap
    Observing --> Review: Second tap ends recording
    Review --> Off: Third tap clears the screen
```

The left column is the instructor conversation. The right column carries supporting data. In [assess](overrides/src/modules/userinterface/legacymenu/racescreens/school_instructor.h), the perfect branch returns before corrective questions. Other branches can replace earlier observations. Trace the last writer of the setup, question and next action together. For example, the painted-gear cue can replace a question about the line. A question about a different skill is a regression even if the grade is correct.

**Teaching standard for future edits**

- **10/10** — affirm the specific thing that worked. End without a correction.
- **Below 10** — identify a real strength, describe one important problem in the order it happened, ask about a sensation or choice, then give one experiment.
- **Zero** — give the reason first. Distinguish a scored failure from free practice or a slide too brief to assess.
- **Ambiguous evidence** — ask before assigning intent. Four handbrake touches could be attempts to restore a slide already fading. Compare the timing with angle and grip before calling them the cause.

**Illustrative question for review, outside the shipped script.** “Your throttle sounded steady. When the circle started getting smaller, did you feel the front pull in or the rear start to grip?” Only use a cue like this when both possibilities fit.

## Choosing a question

[Focus selection](overrides/src/modules/userinterface/legacymenu/racescreens/school_focus.h) identifies a phase and the main problem. Compare the final text with the score decision. [Slide response](overrides/src/modules/userinterface/legacymenu/racescreens/school_slide_motion.h) discounts the initial catch and direction changes before tracking how the car rocks or changes line. A steering-specific prompt looks for both driver movement and front-wheel response alongside repeated disturbances. The question should leave room for the student's explanation.

For a student who held a good line until the car began to straighten, try asking “As you started to lose angle, what could you feel through the steering?” Then suggest one experiment that matches the recorded inputs. If you cannot tell what caused the loss, describe the movement you saw. Never claim to know where the driver looked.

Eye Lead is optional. Its three levels use a separate [progress entry](overrides/src/interfaces/school_eye_progress.h). It does not deduct points from a driving grade.

## Streaks and stickers

[Score storage](overrides/src/interfaces/school_scores.h) records 16 independent keys. Donuts use three gears in two directions, Figure 8s three gears, Full Corner three gears on two sides, and Manji one shared key. The tree summarizes them under four skills. An 8 or better earns silver. Five consecutive passing scores on the same key earn gold. A lower grade resets that key’s streak while preserving earned medals. A later pass can show “Badge held”. Unscored practice does not supply a passing score. V46 recognizes attempts on the Four Parts paint. It reports whether a slide was sustained on the layout and which approach and exit areas were visited. It does not award a medal there.

## Compare the two instructors

Start with donuts. Choose a stable circle, spin, tightening radius, grip recovery, repeated correction and clean exit. Keep device, gear, direction and car setup comparable. Give the human instructor a replay or a trace with grades and instructor text hidden. Save their assessment before revealing the software review.

| Record independently | Human instructor | Game |
|---|---|---|
| First moment that mattered and drift phase | | |
| What worked | | |
| Likely explanation and uncertainty | | |
| Question for the driver | | |
| One change to try next | | |

Check whether both picked the same event before comparing wording. If they disagree, separate missing evidence, a detection error and a teaching disagreement. Ask the learner to explain the advice and try again. Keep this exercise separate from physics tuning.
