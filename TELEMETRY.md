# Reading a recording

[Handbook](README.md) · [Coaching](COACHING.md) · [Physics](PHYSICS.md)

Open `Documents/speed-dreams-2.settings/telemetry/`. Identify the file by its header. The two recorders answer different questions.

| | Coach session | Manual physics recording |
|---|---|---|
| Example filename | `coach-session-<milliseconds>-<serial>.csv` | `drift-v25-<seconds>-<serial>.csv.gz` |
| Purpose | What happened during Coach observation and what did the instructor say? | How did a driver request travel through steering, drivetrain and tires? |
| Data columns | 71 | 251 in schema 7 |
| Clock | Seconds since first sample in this session | Simulation time in seconds. First interval may be zero. |
| Sampling | Normally limited to roughly 100 Hz. Button edge counters can trigger a closer sample. | Target 100 Hz in simulation time. No interpolation. Use measured intervals. |
| Source | [Session](overrides/src/modules/userinterface/legacymenu/racescreens/school_coach_progress.h) | [Column order](overrides/src/interfaces/school_log_format.h) and [physics writer](overrides/src/modules/simu/simuv5/school_capture.h) |

A `drift-v25` filename can contain a current recording. Check the first comment. A compressed trace can include local paths and car configuration. Remove personal details from a copy before sharing.

## Read the evidence in order

1. Decompress `.gz` if necessary. Keep lines beginning with `#` separately. Use the first ordinary line as the CSV header. Parse by column name. A raw count of lines includes comments.
2. For Coach, `# at_s=` records a verdict and its time. There can be several in one file. Read the last one for the final scored result and retain the earlier ones when explaining a streak. `# instructor` stores exercise, setup, initiation, control, exit, question and next cue separated by vertical bars. A review can be unscored.
3. For manual recordings, read the reference point, target radius, settings and configuration before plotting. Check `# event marker` and `# dropped_physics_samples`. The [queue](overrides/src/libs/tgf/school_trace.h) holds up to 2,048 entries and drops the oldest on overflow. A missing tail is not proof of zero drops.
4. Align by a shared event before comparing two recordings. A Coach time of 3 s does not necessarily match a manual simulation time of 3 s.

## Coach columns 1–24 · original inputs and motion

| Field | Meaning |
|---|---|
| `sim_s` | Elapsed simulation seconds for Coach |
| `x_m`, `y_m` | World position in metres |
| `body_heading_rad` | Vehicle yaw heading in radians, counterclockwise positive |
| `vx_body_m_s`, `vy_body_m_s` | Body-frame velocity in m/s, forward and left |
| `throttle`, `brake`, `handbrake`, `steer_cmd` | Applied driver commands, including any intervening processing. Steering is signed. |
| `gear`, `yaw_rate_rad_s`, `engine_rad_s` | Selected gear, body rotation rate and engine angular speed. Multiply engine rad/s by 60/(2π) for rpm. |
| `throttle_input`, `brake_input`, `steer_input`, `clutch_input` | School driver requests. Throttle is already mapped. These columns need not equal raw hardware travel. |
| `clutch_cmd` | Clutch command after driver logic, which can include automatic action |
| `clutch_down`, `handbrake_down` | State flags. Clutch uses a strict input threshold above 0.5. |
| `clutch_presses`, `clutch_releases`, `handbrake_presses`, `handbrake_releases` | Cumulative edge counters since car creation. Subtract values at the start of the interval. |

The [shared column writer](overrides/src/interfaces/school_driver_inputs.h) writes these eleven input and button fields in both formats. For example, if clutch presses go from 7 to 9, two presses occurred between those samples. A held button on the first row may have been pressed earlier. A decreasing counter marks a discontinuity to investigate. Never infer the driver's purpose from a press count.

## Coach columns 25–71 · measured playback

The [reader](overrides/src/interfaces/school_demo.h) expects the **fork-1** layout marker and 71 values in a fixed order. Keep the original header and timestamps. An old 24-column session remains useful for analysis but cannot provide the missing wheel poses. The manual physics trace is a separate format.

| One-based columns | Names in order | Meaning |
|---|---|---|
| 25–27 | `z_m`, `roll_rad`, `pitch_rad` | Chassis height and attitude |
| 28–39 | `pose_00` through `pose_32`, three entries per row | Orientation basis followed by the model translation. The render origin can differ from the centre of gravity. |
| 40–47 | `fr_` | Front right |
| 48–55 | `fl_` | Front left |
| 56–63 | `rr_` | Rear right |
| 64–71 | `rl_` | Rear left |

Each wheel block has the same eight suffixes, in order.

1. `x_m`, `y_m`, `z_m` give its position relative to the car.
2. `camber_rad`, `rotation_rad`, `steer_rad` give the three wheel angles. Wheel rotation wraps. Use spin and the measured interval to interpret a crossing.
3. `spin_rad_s` gives angular velocity and `load_N` gives vertical load.

**When a correction looks abrupt**, compare `steer_input` with `steer_cmd` and both front steer angles. Then inspect yaw rate and the radius of the driven line. A quick catch during a transition can be appropriate. A series of corrections while the body rocks warrants a closer look. None of these channels measures gaze.

[Ride](overrides/src/modules/userinterface/legacymenu/racescreens/school_demo_menu.h) uses engine speed and mapped throttle to drive the installed engine sample. This preserves RPM changes while the clutch is disengaged. Ghost playback is silent. See [recording checks](V43.md) and the [round-trip test](drift-school/tests/coach_inputs.cpp). Keep personal recordings out of source control.

## Manual recording dictionary · schema 7

The following groups cover the full header. Expand the list below to check a parser against the exact column order. Numbers are one-based.

<details>
<summary>All 251 manual recording columns in file order</summary>

```text
  1  sim_s
  2  dt_s
  3  x_m
  4  y_m
  5  body_heading_rad
  6  travel_heading_rad
  7  travel_valid
  8  drift_rad
  9  radius_m
 10  radius_error_m
 11  orbit_bearing_rad
 12  orbit_rate_rad_s
 13  vx_body_m_s
 14  vy_body_m_s
 15  yaw_rate_rad_s
 16  yaw_accel_rad_s2
 17  ax_body_m_s2
 18  ay_body_m_s2
 19  throttle
 20  brake
 21  handbrake
 22  steer_cmd
 23  gear
 24  engine_rad_s
 25  mask
 26  setting0
 27  setting1
 28  setting2
 29  setting3
 30  setting4
 31  setting5
 32  setting6
 33  helper0
 34  helper1
 35  helper2
 36  helper3
 37  helper4
 38  helper5
 39  FR_angle_rad
 40  FR_vx_m_s
 41  FR_vy_m_s
 42  FR_contact
 43  FR_tread_m_s
 44  FR_road_along_m_s
 45  FR_slip_norm
 46  FR_slip_side
 47  FR_slip_accel
 48  FR_Fx_N
 49  FR_Fy_N
 50  FR_Fz_N
 51  FR_temp_K
 52  FR_aligning_Nm
 53  FL_angle_rad
 54  FL_vx_m_s
 55  FL_vy_m_s
 56  FL_contact
 57  FL_tread_m_s
 58  FL_road_along_m_s
 59  FL_slip_norm
 60  FL_slip_side
 61  FL_slip_accel
 62  FL_Fx_N
 63  FL_Fy_N
 64  FL_Fz_N
 65  FL_temp_K
 66  FL_aligning_Nm
 67  RR_angle_rad
 68  RR_vx_m_s
 69  RR_vy_m_s
 70  RR_contact
 71  RR_tread_m_s
 72  RR_road_along_m_s
 73  RR_slip_norm
 74  RR_slip_side
 75  RR_slip_accel
 76  RR_Fx_N
 77  RR_Fy_N
 78  RR_Fz_N
 79  RR_temp_K
 80  RR_aligning_Nm
 81  RL_angle_rad
 82  RL_vx_m_s
 83  RL_vy_m_s
 84  RL_contact
 85  RL_tread_m_s
 86  RL_road_along_m_s
 87  RL_slip_norm
 88  RL_slip_side
 89  RL_slip_accel
 90  RL_Fx_N
 91  RL_Fy_N
 92  RL_Fz_N
 93  RL_temp_K
 94  RL_aligning_Nm
 95  air_C
 96  clutch_transfer
 97  yaw_inertia_kgm2
 98  physics_temp_enabled
 99  rear_diff_input_Nm
100  engine_torque_Nm
101  FR_width_m
102  FR_radius_m
103  FR_wheel_I_kgm2
104  FR_effective_spin_I_kgm2
105  FR_brake_torque_Nm
106  FR_axis_net_torque_Nm
107  FR_tire_spin_torque_Nm
108  FR_grip_factor
109  FR_wear
110  FR_graining
111  FR_surface_mu
112  FL_width_m
113  FL_radius_m
114  FL_wheel_I_kgm2
115  FL_effective_spin_I_kgm2
116  FL_brake_torque_Nm
117  FL_axis_net_torque_Nm
118  FL_tire_spin_torque_Nm
119  FL_grip_factor
120  FL_wear
121  FL_graining
122  FL_surface_mu
123  RR_width_m
124  RR_radius_m
125  RR_wheel_I_kgm2
126  RR_effective_spin_I_kgm2
127  RR_brake_torque_Nm
128  RR_axis_net_torque_Nm
129  RR_tire_spin_torque_Nm
130  RR_grip_factor
131  RR_wear
132  RR_graining
133  RR_surface_mu
134  RL_width_m
135  RL_radius_m
136  RL_wheel_I_kgm2
137  RL_effective_spin_I_kgm2
138  RL_brake_torque_Nm
139  RL_axis_net_torque_Nm
140  RL_tire_spin_torque_Nm
141  RL_grip_factor
142  RL_wear
143  RL_graining
144  RL_surface_mu
145  temp_grip_mode
146  fixed_grip_temp_C
147  throttle_raw_axis
148  throttle_calibrated
149  throttle_mapped
150  throttle_sensitivity
151  throttle_gain
152  throttle_axis_valid
153  FR_grip_temp_K
154  FR_thermal_grip_factor
155  FL_grip_temp_K
156  FL_thermal_grip_factor
157  RR_grip_temp_K
158  RR_thermal_grip_factor
159  RL_grip_temp_K
160  RL_thermal_grip_factor
161  slide_control_blend
162  player_trim_deg
163  rear_diff_type
164  rear_diff_lock_input_Nm
165  rear_diff_max_bias
166  trans_reflected_I_kgm2
167  fuel_kg
168  physics_features
169  FR_probe_valid
170  FR_force_dt_s
171  FR_force_alpha_rad
172  FR_force_sx_braking_positive
173  FR_force_sy
174  FR_force_Fz_N
175  FR_raw_Ft_N
176  FR_raw_Fn_N
177  FR_used_Ft_N
178  FR_used_Fn_N
179  FR_force_spin_rad_s
180  FR_post_spin_rad_s
181  FR_force_vx_body_m_s
182  FR_force_vy_body_m_s
183  FR_static_x_m
184  FR_static_y_m
185  FL_probe_valid
186  FL_force_dt_s
187  FL_force_alpha_rad
188  FL_force_sx_braking_positive
189  FL_force_sy
190  FL_force_Fz_N
191  FL_raw_Ft_N
192  FL_raw_Fn_N
193  FL_used_Ft_N
194  FL_used_Fn_N
195  FL_force_spin_rad_s
196  FL_post_spin_rad_s
197  FL_force_vx_body_m_s
198  FL_force_vy_body_m_s
199  FL_static_x_m
200  FL_static_y_m
201  RR_probe_valid
202  RR_force_dt_s
203  RR_force_alpha_rad
204  RR_force_sx_braking_positive
205  RR_force_sy
206  RR_force_Fz_N
207  RR_raw_Ft_N
208  RR_raw_Fn_N
209  RR_used_Ft_N
210  RR_used_Fn_N
211  RR_force_spin_rad_s
212  RR_post_spin_rad_s
213  RR_force_vx_body_m_s
214  RR_force_vy_body_m_s
215  RR_static_x_m
216  RR_static_y_m
217  RL_probe_valid
218  RL_force_dt_s
219  RL_force_alpha_rad
220  RL_force_sx_braking_positive
221  RL_force_sy
222  RL_force_Fz_N
223  RL_raw_Ft_N
224  RL_raw_Fn_N
225  RL_used_Ft_N
226  RL_used_Fn_N
227  RL_force_spin_rad_s
228  RL_post_spin_rad_s
229  RL_force_vx_body_m_s
230  RL_force_vy_body_m_s
231  RL_static_x_m
232  RL_static_y_m
233  steering_mode
234  driver_request_deg
235  driver_offset_deg
236  road_baseline_deg
237  steer_unclipped_target_deg
238  steer_lock_clip_deg
239  driver_rate_limited
240  steering_road_valid
241  throttle_input
242  brake_input
243  steer_input
244  clutch_input
245  clutch_cmd
246  clutch_down
247  handbrake_down
248  clutch_presses
249  clutch_releases
250  handbrake_presses
251  handbrake_releases
```

</details>

 Wheel fields use `FR_`, `FL_`, `RR_`, `RL_` for front right, front left, rear right and rear left. Each wheel block repeats in that order. Read the suffix after the prefix in the wheel table.

| Field or group | Meaning |
|---|---|
| `sim_s`, `dt_s` | Simulation time and elapsed time between recorded physics snapshots |
| `x_m`, `y_m`, `body_heading_rad`, `vx_body_m_s`, `vy_body_m_s`, `yaw_rate_rad_s` | Same frame and units as Coach |
| `travel_heading_rad`, `travel_valid`, `drift_rad` | Direction of motion, validity above 0.1 m/s and signed travel minus body heading. Unwrap heading before differentiating. |
| `radius_m`, `radius_error_m`, `orbit_bearing_rad`, `orbit_rate_rad_s` | Distance from the selected reference, actual minus target radius, polar angle and rate around that point. Orbit rate differs from yaw rate. |
| `yaw_accel_rad_s2`, `ax_body_m_s2`, `ay_body_m_s2` | Yaw angular acceleration and longitudinal/lateral accelerations |
| `throttle`, `brake`, `handbrake`, `steer_cmd`, `gear`, `engine_rad_s` | As in Coach |
| `mask`, `setting0` through `setting6` | Assist bit mask and first seven [runtime settings](PHYSICS.md) |
| `helper0` through `helper5` | In order, road angle in degrees, front-left share, mixed target in degrees, commanded angle in degrees, rate in degrees/s and player input |
| `air_C`, `clutch_transfer`, `yaw_inertia_kgm2`, `physics_temp_enabled` | Air temperature, drivetrain clutch transfer, effective yaw moment and native tire-temperature feature state |
| `rear_diff_input_Nm`, `engine_torque_Nm` | Differential input and engine torque |
| `temp_grip_mode`, `fixed_grip_temp_C` | Thermal mode and fixed setpoint. A setpoint can be present while inactive. |
| `throttle_raw_axis`, `throttle_calibrated`, `throttle_mapped`, `throttle_sensitivity`, `throttle_gain`, `throttle_axis_valid` | Device reading, normalized magnitude, mapped request, curve and gain parameters and axis validity. Discard unsupported raw readings. |
| `slide_control_blend`, `player_trim_deg` | Original trim blend and limited trim or newer steering offset in degrees |
| `rear_diff_type`, `rear_diff_lock_input_Nm`, `rear_diff_max_bias` | Native differential type code, lock input torque and maximum bias |
| `trans_reflected_I_kgm2`, `fuel_kg`, `physics_features` | Reflected transmission inertia, fuel mass and native feature mask |
| `steering_mode`, `driver_request_deg`, `driver_offset_deg`, `road_baseline_deg` | Mode, requested and applied offset, filtered road reference. Modes 0–3 mean original, continuous, direct and legacy bypass. |
| `steer_unclipped_target_deg`, `steer_lock_clip_deg`, `driver_rate_limited`, `steering_road_valid` | Pre-limit target, lock clipping, rate-limit flag and reference validity. These are the latest driver update. |
| Final eleven fields | Same driver requests, clutch command, flags and edge counts as Coach |

### Wheel fields

| Suffixes | Interpretation |
|---|---|
| `angle_rad`, `vx_m_s`, `vy_m_s`, `contact` | Wheel orientation, contact velocities and validity. Ignore retained contact data when invalid. |
| `tread_m_s`, `road_along_m_s`, `slip_norm`, `slip_side`, `slip_accel` | Spin times radius, projected road velocity, native normalized, lateral and acceleration slip channels |
| `Fx_N`, `Fy_N`, `Fz_N`, `temp_K`, `aligning_Nm` | Public force components, middle tread temperature and aligning moment |
| `width_m`, `radius_m`, `wheel_I_kgm2`, `effective_spin_I_kgm2` | Tire width, radius, wheel inertia and effective rotational inertia including coupled components |
| `brake_torque_Nm`, `axis_net_torque_Nm`, `tire_spin_torque_Nm` | Brake, axle input and tire spin torque |
| `grip_factor`, `wear`, `graining`, `surface_mu` | Applied grip multiplier, native tire condition channels and surface friction coefficient |
| `grip_temp_K`, `thermal_grip_factor` | Temperature used for grip, zero when inactive, and thermal multiplier |
| `probe_valid`, `force_dt_s`, `force_alpha_rad`, `force_sx_braking_positive`, `force_sy`, `force_Fz_N` | Last force calculation validity, physics step, slip angle, longitudinal slip positive under braking, sine of slip angle and normal load |
| `raw_Ft_N`, `raw_Fn_N`, `used_Ft_N`, `used_Fn_N` | Wheel-frame tangential and normal force components before and after processing |
| `force_spin_rad_s`, `post_spin_rad_s` | Spin during the force calculation and after rotation update |
| `force_vx_body_m_s`, `force_vy_body_m_s`, `static_x_m`, `static_y_m` | Body-frame velocities at the force step and static wheel offsets |

A force step can be shorter than the recording interval. Check `probe_valid` before using probe values. For example, to investigate a late catch, compare steering request, limited offset, actual steering and yaw response in order. Treat the settling of the rear as a separate observation.

## Retention and reset

[RecordingHistory.cs](drift-school/launcher/RecordingHistory.cs) runs at normal launcher startup with the game closed. It recognizes completed sessions matching the current build header and known instructor label. Each of Donut, Figure 8, Full Corner, Manji and Practice has an independent 64 MiB target. Score ties favour newer files. The top ten and newest three per group survive even above budget. Other eligible files are removed oldest first. This grouping spans all gears and directions within a skill. Older versions, unfinished sessions and manual traces can continue to consume space.

The launcher’s **Reset skills tree** option backs up the score XML after confirmation. It leaves recordings and the separate `v35-*.txt` comparison history intact. Back up important recordings elsewhere before relying on automatic retention.
