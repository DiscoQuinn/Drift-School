# From a button press to a badge

[Handbook](README.md) · [File map](MAINTENANCE.md) · [Controls](CONTROLS.md)

There are three programs. The Windows launcher configures a student’s first drive. The native Speed Dreams game runs the car and the lessons. The Workshop provides separate setup and analysis tools. The launcher starts the selected program and closes. It does not sit between the wheel and the simulator while driving.

```mermaid
flowchart TD
    A[Launcher] -->|preferences| B[Player files]
    A -->|Start school| C[Game]
    A -->|Workshop| D[Workshop]
    B --> C
    C --> E[Coach session CSV]
    C --> F[Skill scores XML]
    C --> G[Optional physics trace]
    F --> D
    G --> D
```

## Where a recorded run goes

```mermaid
flowchart TD
    Car[Live ZEE and driver inputs] -->|world coordinates| Log[Coach CSV]
    Car -->|convert to exercise coordinates| Judge[Lesson evaluator]
    Judge --> Review[Four-phase feedback]
    Judge --> Scores[Skill progress]
    Judge -->|verdict| Log
    Log -->|explicit selection| Clip[Timed replay frames]
    Clip --> Ride[Ride with inputs and engine sound]
    Clip --> Ghost[Silent projected ZEE]
```

[The campus transforms](overrides/src/interfaces/school_campus.h) let each judge keep its established coordinates. Positions and headings rotate together. Body-relative requests stay in the car frame. [Eye Lead](overrides/src/modules/userinterface/legacymenu/racescreens/school_eye_hud.h) converts the target back to world space for display. Manji contact also needs the matching offset in [simuv5](overrides/src/modules/simu/simuv5/car.cpp).

| To change | Read together |
|---|---|
| Paint, parking or spawn | [Generator](scripts/create_skidpad.py), [start placement](scripts/prepare_skill_starts.py), [bay and phase tests](overrides/src/interfaces/school_demo.h) |
| Prompts and selection | [Stopped-car detection](overrides/src/modules/userinterface/legacymenu/racescreens/school_instructor_view.h), [Instructor menu](overrides/src/modules/userinterface/legacymenu/racescreens/school_demo_menu.h), [race screen](overrides/src/modules/userinterface/legacymenu/racescreens/racerunningmenus.cpp) |
| Playback fidelity | [CSV writer](overrides/src/modules/userinterface/legacymenu/racescreens/school_coach_progress.h), [reader](overrides/src/interfaces/school_demo.h), [ghost projection](overrides/src/modules/userinterface/legacymenu/racescreens/school_ghost.h), [audio](overrides/src/modules/userinterface/legacymenu/racescreens/school_actions.h) |
| Navigation regressions | [Grid and phase tests](drift-school/tests/demo.cpp), [recording tests](drift-school/tests/coach_inputs.cpp), [playtest steps](V44.md) |

The introductory start is at (880.5, 99.25), heading −1.04 radians. Changing only the parking rectangle leaves the prompt behind. The coloured line and scoring frames did not move in V44.

Ride pauses live driving, draws a sampled pose and restores the original car. Ghost projects the installed body mesh and simplified wheels without adding a collision participant. Neither path chooses an instructor by score. Both require an actual recording.

## Follow one donut

1. **Select input.** [Devices.cs](drift-school/launcher/Devices.cs) stores the mapping. The game reads it in [school_bindings_store.h](overrides/src/modules/userinterface/legacymenu/racescreens/school_bindings_store.h). [school_actions.h](overrides/src/modules/userinterface/legacymenu/racescreens/school_actions.h) polls SDL and reserves school inputs so the native driver can avoid double handling.
2. **Move the car.** [rthumandriver.cpp](overrides/src/libs/robottools/rthumandriver.cpp) turns requests into commands. The [simulation](overrides/src/modules/simu/simuv5) updates the car. A command can differ from the original pedal or stick request.
3. **Observe.** In [school_donut_lesson.h](overrides/src/modules/userinterface/legacymenu/racescreens/school_donut_lesson.h), find `toggle`, `sample` and `Lesson::finish`. While enabled, the coach samples motion and input history. Donuts and Figure 8s share the circle evaluator. [school_station_coach.h](overrides/src/modules/userinterface/legacymenu/racescreens/school_station_coach.h) handles Full Corner and Manji.
4. **Grade.** On a scored finish, the evaluator assigns a grade and a variation key. [school_scores.h](overrides/src/interfaces/school_scores.h) updates the streak and medals. One recording can include several finishes. The review tap can also finish a pending attempt.
5. **Explain.** [school_instructor.h](overrides/src/modules/userinterface/legacymenu/racescreens/school_instructor.h) builds a debrief from the report and observed events. It does not recompute the grade. The review path appends instructor text to the session and closes it. Clearing the visible review leaves the stored result alone.
6. **Read back.** [mainmenu.cpp](overrides/src/modules/userinterface/legacymenu/mainscreens/mainmenu.cpp) and [skills_tree.py](drift-school/workshop/skills_tree.py) read the same score XML. Coaching history and replay cleanup are separate.

## What belongs where

| Fault | First place to compare | Keep fixed |
|---|---|---|
| Right trigger lights up but throttle stays low | Launcher reading, then mapped input and final command | Car and lesson |
| Correct donut, wrong grade | Ring, gear, direction, completion flags and grade cap | Instructor wording |
| Correct grade, wrong advice | Evidence used in `assess` and the last branch writing each sentence | Scoring and physics |
| A badge disappears after restart | Saved variation key, write result, then both score readers | Replay directory |
| An edited file has no effect | Check whether the build copies it from `overrides/` or generates it later | Pinned upstream revision |

## Source layout

The repository contains an overlay. [apply_overlay.py](scripts/apply_overlay.py) copies tracked changes onto a pinned source checkout and generates additional files. The build also patches the camera, prepares assets and sets the packaged defaults. A change made only under `upstream/` disappears on reconstruction.

Several native headers define state and functions together. Before including a header in another translation unit, check for file-local `static` state. A second copy can make one screen update a different session from the one being drawn. When extracting code, move pure calculations first and keep one owner for the live session.
