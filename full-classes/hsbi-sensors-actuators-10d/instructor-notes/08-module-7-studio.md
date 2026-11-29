# Module 7 Studio — Motors, Motion & Connectivity

[Module 7](../modules/07-motors-and-motion-actuators.md) · [Architecture decisions](./00-architecture-decisions.md) · [All instructor notes](./README.md)

**Day 7 · three sessions · 8 school hours (360 minutes):** Praktikum 08:30–11:30, Übung 12:30–14:00, supervised self-study 14:15–15:45.

| | |
|---|---|
| **Prepare** | One motor set per two pods, multimeters, the three reference sketches flashed |
| **Practice** | Measure the stall current of one DC motor yourself before the day — know the number |
| **Students leave with** | A servo at three angles, a DC motor at two speeds each way, a stepper that steps a known count, one honest current reading, and one value that made it off the bench |
| **Must run** | Servo, DC motor with the H-bridge, one current measurement, one connectivity route |
| **Cut first** | The stepper (Task 3), then the `◇` stretcher — never the current measurement |

## Why this day is open

Modules 5 and 6 set the pattern: a small first win, then the bench, then an open end (D19, D24). Module 7 carries more handbook breadth than any other module — hydraulics, pneumatics, thermal and unconventional actuators — and none of it is on the bench. That breadth is **reading, not teaching** (D18): each pod reads one family and reports back in a minute. The bench time goes to the three actuators the students can actually hold.

This is also the largest single-module allocation in the course: 8 school hours, twice Module 5 or Module 6. It is not a day to fill; it is a day to let the motors run — and then to send one number off the bench, which is the module handbook's *Konnektivität und Netzwerkanbindung* (D26).

## What Module 6 taught us, applied here

- **Library example first.** Module 6's fastest first light came from the library's own example, not a custom sketch. Each motor task now opens with "first light, no AI" — flash the example, confirm the movement, then write code.
- **A pre-tested rig at the front.** Flash the three references the day before and keep them; when a pod is stuck, the question becomes "does ours behave like the front one?"
- **No lecture.** Ten minutes of framing at the start of a session, then circulate. The reading happens in the third session.
- **Finish with one working and one broken thing per pod.** It is the same close as Module 6, it takes five minutes, and it surfaces the failures that make good reflections.

## Before the session

- **Pack per two pods:** one SG90-class servo, one small DC motor, one 28BYJ-48 with its ULN2003 board, a separate 5 V supply, and jumpers. **Students receive the DC motor driver boards** (TB6612 or L298N) — hand them out with the motors, and check each one's pinout before the room starts wiring.
- **Say the power rule out loud:** motors never run from the 3.3 V pin or the board's regulator. Separate 5 V, common ground, driver in between.
- **Flash the references.** Servo sweep, DC ramp in both directions, stepper N steps. If the agents are slow, the Module 5 backup sketches are the model for a non-AI fallback.
- **CP2 is not today.** The checkpoint covers Modules 4–7 and runs on Day 8 as a lane while the project kickoff and clinic are underway. That is deliberate: Day 7 is the longest content day in the course and this is the only module with three sessions, so the motors and the link get the time and the feedback moves to the day before the build. Say it at the start, so nobody arrives expecting a checkpoint.
- **Connectivity prep.** Confirm that the room can reach a public broker on port 1883 (`broker.hivemq.com` or `test.mosquitto.org`) and that a phone hotspot works. **Do not plan on eduroam**: it is WPA2-Enterprise with a server certificate and the campus WLAN isolates clients, so a board cannot reach a laptop or another board. Have two boards flashed for ESP-NOW and one for the web-server demo as fallbacks. The OpenWrt routers stay in the cupboard until the final project.

## Session 1 — 08:30–11:30 (180 minutes): servo, DC motor, stall current

| Time | Segment | What happens |
|---:|---|---|
| 0–10 | Safety and the current rule | Separate 5 V, common ground, driver between logic and motor, multimeter in series |
| 10–70 | Task 1 — servo by position | Flash the library sweep first, then wire, sweep three angles, and drive the angle from a serial command |
| 70–80 | Break | — |
| 80–140 | Task 2 — DC motor with the H-bridge | Hand out the driver boards; `HIGH`/`LOW` first, then two speeds each direction and a PWM ramp |
| 140–180 | Stall and current | Block the shaft briefly, read the current, write the number down; compare it with the running current |

If the room is slow, cut the stepper in Session 2 — but not the stall measurement. The current number is the learning goal.

## Session 2 — 12:30–14:00 (90 minutes): stepper and the sensor in the loop

| Time | Segment | What happens |
|---:|---|---|
| 0–35 | Task 3 — stepper | Run the stepper example first, then N steps, direction, and a step rate the motor accepts; find the rate where it buzzes instead of turning |
| 35–70 | Task 4 — sensor in the loop | Module 4's ToF or ultrasonic drives servo position or motor speed; add hysteresis so it stops twitching |
| 70–90 | `◇` Task 5 or harden Task 4 | Thermal actuator as reading plus a mock, or make Task 4 robust |

Task 4 is the bridge to the project: the smallest honest example of "sensor → filter → rule → actuator", which Module 8 then formalises.

## Session 3 — 14:15–15:45 (90 minutes, supervised self-study): reading and connectivity

| Time | Segment | What happens |
|---:|---|---|
| 0–25 | Handbook families | One family per pod — hydraulic/pneumatic, thermal, unconventional, motor sizing — one minute each at the front. This is where the mandatory reading is checked (D18) |
| 25–35 | The comparison table | Fill the five-family table from the module together; the examinable breadth is now in the room |
| 35–45 | Pick a route | MQTT to a public broker (recommended), ESP-NOW between two boards, or a web server on the ESP; get one board onto that path |
| 45–80 | Connectivity lab | One measured value off the bench, both directions if the route allows: publish/command, send/receive, or request/toggle. Log the topic or peer and one failure |
| 80–90 | Share | One working and one broken thing per pod, plus the value that made it off the bench |

Keep the lab small: one value, one direction each way, one failure. A pod that publishes its stall current and reads it on a phone has done the whole exercise.

## What to demo, what to hand over

- **Demo:** one servo that goes where it is told, one motor that runs both ways, one current number with the shaft blocked, and one value visible on a phone.
- **Hand over:** the reading table and the reference sketches.
- The joystick dev boards belong to the play task and the project; keep them on the table, not in the cupboard.

## Common failures

- **Servo jitters or resets the board:** powered from the board's 5 V pin, or no common ground. Give it its own supply.
- **DC motor runs the wrong way:** swap the two motor leads or invert the direction pin — agree on one convention per pod.
- **Driver hot, nothing moves:** both inputs high (brake), or no PWM on the enable pin.
- **Stepper buzzes without turning:** coil order swapped at the ULN2003, or a step rate past what the motor can follow.
- **Current reads zero:** the meter is in parallel, not in series; or the range is wrong.
- **Task 4 twitches at the threshold:** that is the missing hysteresis, and it is the exercise.

## After the run

Record in the TODO and the ADR: which driver boards survived, what the stall current was, which family each pod read, which connectivity route pods chose, and what failed. If the public broker was unreachable, say so and note the fallback that worked.
