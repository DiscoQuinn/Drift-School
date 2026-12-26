# ZEE handling and calibration

[Handbook](README.md) · [Recording fields](TELEMETRY.md) · [Decisions](DECISIONS.md)

ZEE is the school’s interpretation of a 2003 Canadian Nissan 350Z Performance six-speed. The internal identifier `sc-kanagawa-z35gts` comes from the donor model. Several overrides check the exact identifier. Changing a display label and renaming that directory have different consequences.

## Starting car and effective car

[prepare_school_car.py](scripts/prepare_school_car.py) edits the donor XML during packaging. The numbers below describe simulator inputs. They do not establish measured vehicle performance.

| Item | Values written by the script |
|---|---|
| Mass and fuel | 1,416 kg without fuel, 76 L initially at an assumed 0.75 kg/L, giving 1,473 kg with a full tank |
| Weight distribution and wheelbase | 0.53 front fraction, 2.649 m wheelbase |
| Engine | 3.498 L, 6,600 rpm limiter, estimated curve including 371.5 N·m at 4,800 rpm |
| Gearbox | Reverse −3.446. Forward 3.794, 2.324, 1.624, 1.271, 1.000, 0.794 |
| Final drive | 3.538. The simulator LSD approximates a viscous differential. |
| Wheels | 225/45 R18 front, 245/45 R18 rear, cold pressure setting 35 psi per axle |

The torque curve between published peaks is an estimate. Before attributing a weak third gear to the engine, check the gear actually used, engine speed, clutch transfer, applied throttle and rear wheel speed. Capture the active Workshop setup. A packaged value may have been overridden.

## Why 2750 appears in the code

Early driving feedback described rotation building too quickly. Trials explored settings including 250 and 5000 kg·m². The instructor selected **2750 kg·m²** as a working default. This is a calibration choice. The actual Z33 yaw moment has not been measured here.

[SchoolEffectiveYawInverse](overrides/src/modules/simu/simuv5/car.cpp) substitutes the reciprocal of a positive request only for a human driving the named ZEE. Zero selects the car’s original inverse inertia. A zero slider position does not set the physical moment to zero. Check `yaw_inertia_kgm2` in a manual trace for the value actually used.

## Steering

[Continuous steering](overrides/src/libs/robottools/school_continuous.h) combines a rate-limited player offset with a filtered road-direction reference and limits the result to the available lock. This controller aid can affect catch timing. It is separate from the mechanical linkage. The instructor reported improved confidence with the V24 change. No later build has established that every response setting is optimal.

[Linkage presets](overrides/src/interfaces/school_linkage.h) give the following nominal values.

| Preset | Maximum lock | Full-lock angle difference |
|---|---:|---:|
| Stock | 38.92° | 8.25° |
| Stock+ | 51.96° | 5.125° |
| Pro | 65° | 2° |

Compare `driver_request_deg`, `driver_offset_deg`, `road_baseline_deg`, `steer_unclipped_target_deg` and `steer_lock_clip_deg`. A large driver request can meet a slow rate limit or run into lock. The remedy depends on which happened first.

## Runtime settings

The zero-based array in [tgf.cpp](overrides/src/libs/tgf/tgf.cpp) is shared across modules. The following are initial values. Read [the menu](overrides/src/modules/userinterface/legacymenu/racescreens/school_settings.h) and the saved trace for the actual test conditions.

| Slots | Initial values and meanings |
|---|---|
| 0–2 | 0.8 road-follow gain, 20 ms alignment response, 5° original-mode trim limit |
| 3–6 | Player in/out rates 40 and 120°/s, handbrake strength 0.4, plot range 35 m |
| 7–8 | Fixed grip temperature mode 1, 80 °C. Mode 0 uses normal behaviour and 2 bypasses the thermal modifier. |
| 9–11 | LSD 1, tire rig trigger off, continuous steering 1 |
| 12–15 | Yaw inertia 2750 kg·m², front/rear cold pressure 35/35 psi, Stock lock 0 |
| 16–33 | Live input and action state. See [controls](CONTROLS.md). These slots change during driving. |

[Temperature adjustment](overrides/src/interfaces/school_temperature.h) can substitute a thermal grip factor while the tire temperature continues changing. A moving temperature gauge alone cannot show which factor reached the force calculation. Check `temp_grip_mode`, wheel `grip_temp_K`, `thermal_grip_factor` and `grip_factor` together.

## A useful comparison

Use one circle, one direction and gear, the same controller and the same starting conditions. Record settings and fuel. Alternate the order of two configurations over several runs to reduce practice effects. Compare initiation, catch, sustained speed, radius and body angle together, then a controlled unwind. Keep the instructor’s description alongside plots. Fewer spins can also mean slower entries.

Earlier comparisons involving gain 0.9, 20 versus 60 ms response, a locked differential and bypassed thermal grip were exploratory. Keep those combinations distinct from the shipped defaults. Cold grip, recovery after heating, force balance, suspension and track transfer remain open questions. V44 moves the introductory start without retuning the car. Compare runs on the same exercise and setup. A changed approach can change the result even with identical handling parameters.
