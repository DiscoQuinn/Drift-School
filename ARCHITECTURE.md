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
