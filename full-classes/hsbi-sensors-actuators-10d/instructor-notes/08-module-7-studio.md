# Module 7 Studio — Motors, Motion & Connectivity

[Module 7](../modules/07-motors-and-motion-actuators.md) · [Architecture decisions](./00-architecture-decisions.md) · [All instructor notes](./README.md)

**Day 7 · four 90-minute blocks:** 08:30–10:00 and 10:15–11:45 (inside the Praktikum), 12:30–14:00 (Übung), 14:15–15:45 (supervised self-study).

| | |
|---|---|
| **Prepare** | One motor set per two pods, multimeters, the three reference sketches flashed; **12 V drawer locks, flyback diodes, and one 12 V supply** for Task 5 |
| **Practice** | Measure the stall current of one DC motor yourself before the day — know the number |
| **Students leave with** | A servo at three angles, a DC motor at two speeds each way, a stepper that steps a known count, one honest current reading, one value off the bench, and a project story with a first prototype |
| **Must run** | Servo, DC motor with the H-bridge, one current measurement, one connectivity route, the project block |
| **Cut first** | The stepper, then the `◇` stretcher — never the current measurement, never block 4 |

## Why this day is open

Modules 5 and 6 set the pattern: a small first win, then the bench, then an open end (D19, D24). Module 7 carries more handbook breadth than any other module — hydraulics, pneumatics, thermal and unconventional actuators — and none of it is on the bench. That breadth is **reading, not teaching** (D18): it lives in Appendix A, and block 3 runs a round-robin to check it.

This is also the largest single-module allocation in the course: 8 school hours, twice Module 5 or Module 6. It is not a day to fill; it is a day to let the motors run, send one number off the bench, and start the project.

## What Module 6 taught us, applied here

- **Library example first.** Module 6's fastest first light came from the library's own example, not a custom sketch. Each motor task opens with "first light, no AI" — flash the example, confirm the movement, then write code.
- **A pre-tested rig at the front.** Flash the three references the day before and keep them; when a pod is stuck, the question becomes "does ours behave like the front one?"
- **No lecture.** Ten minutes of framing at the start of a block, then circulate. The reading is in the appendix and is checked in block 3.
- **Finish with one working and one broken thing per pod.** Same close as Module 6, five minutes, and it surfaces the failures that make good reflections.

## Before the session

- **Pack per two pods:** one SG90-class servo, one small DC motor, one 28BYJ-48 with its ULN2003 board, a separate 5 V supply, and jumpers. **Students receive the DC motor driver boards** (TB6612 or L298N) — hand them out with the motors, and check each one's pinout before the room starts wiring.
- **Say the power rule out loud:** motors never run from the 3.3 V pin or the board's regulator. Separate 5 V, common ground, driver in between.
- **Test one drawer lock yourself.** Task 5 uses the 12 V solenoid locks: check that a 12 V supply exists, put a flyback diode across the coil, and know the pull and holding current and the time to "too hot to touch". A lock that is fine at 30 s and uncomfortable at two minutes is exactly the lesson. If the locks are gone, a relay plus a lamp and the DS18B20 is the fallback.
- **Flash the references.** Servo sweep, DC ramp in both directions, stepper N steps. If the agents are slow, the Module 5 backup sketches are the model for a non-AI fallback.
- **CP2 is not today.** The checkpoint covers Modules 4–7 and runs on Day 8 as a lane while the project kickoff and clinic are underway. Say it at the start, so nobody arrives expecting a checkpoint.
- **Connectivity prep.** Confirm that the room can reach a public broker on port 1883 (`broker.hivemq.com` or `test.mosquitto.org`) and that a phone hotspot works. **Do not plan on eduroam**: it is WPA2-Enterprise with a server certificate and the campus WLAN isolates clients, so a board cannot reach a laptop or another board. Have two boards flashed for ESP-NOW and one for the web-server demo as fallbacks. The OpenWrt routers stay in the cupboard until the final project.

## The four blocks

No minute plans. Each block is 90 minutes and the tasks in it *are* the block. If one overruns, the next absorbs it — except block 4, which is protected.

| Block | Clock | What belongs here |
|---|---|---|
| 1 | 08:30–10:00 | Safety and the current rule; Task 1 (servo); Task 2 (DC motor, forward/reverse/PWM) |
| 2 | 10:15–11:45 | Task 2's stall current; Task 3 (stepper); Task 4 (sensor in the loop) |
| 3 | 12:30–14:00 | Round-robin on the three reading families; the connectivity lab |
| 4 | 14:15–15:45 | 5-minute share (closes Module 7); then Module 8 starts: teams form, sketch the story, prototype one element |

**Block 1 — two wins.** Two library examples, two actuators moving, one safety rule. If it takes the whole block, that is fine: block 2 then starts with the stall current and drops the stepper.

**Block 2 — the number and the loop.** The stall current is the learning goal of the whole day; protect it. The stepper goes next because it is the cheapest to cut, and the sensor-in-the-loop task is the one that looks like the project. If the room is slow, move the sensor loop into block 3 and run only one connectivity route.

**Block 3 — reading, then the link.** The round-robin takes about 25 minutes: one family per pod, one minute each, then fill the five-family table together. The rest is the connectivity lab — one measured value off the bench, one direction each way, one failure. A pod that publishes its stall current and reads it on a phone has done the whole exercise.

**Block 4 — hand over to Module 8.** Open with the five-minute share: one working and one broken thing per pod, and module 7 is done. Then switch papers and start the project — teams form, the story gets sketched, and each team prototypes one element: a sensor reading, a motor moving, a value on a phone. **Do not start a new motor task here.** The block exists because the day is long and a day that ends in planning sends people home thinking about the project instead of about the motors.

## What to demo, what to hand over

- **Demo:** one servo that goes where it is told, one motor that runs both ways, one current number with the shaft blocked, and one value visible on a phone.
- **Hand over:** the reading table, the reference sketches, and — at the end of the day — a project story sketch per team.

## Common failures

- **Servo jitters or resets the board:** powered from the board's 5 V pin, or no common ground. Give it its own supply.
- **DC motor runs the wrong way:** swap the two motor leads or invert the direction pin — agree on one convention per pod.
- **Driver hot, nothing moves:** both inputs high (brake), or no PWM on the enable pin.
- **Stepper buzzes without turning:** coil order swapped at the ULN2003, or a step rate past what the motor can follow.
- **Current reads zero:** the meter is in parallel, not in series; or the range is wrong.
- **Task 4 twitches at the threshold:** that is the missing hysteresis, and it is the exercise.
- **The lock does not throw:** it is a 12 V part on a 5 V supply. Check the supply, not the code.
- **The lock stays on and gets hot:** that is the task, but a rule without a cooldown is a fire risk. Bound the on-time in firmware before you test anything else.
- **A switching transistor or relay dies when the lock releases:** missing flyback diode across the coil.
- **Public broker unreachable:** the room's uplink is filtered. Fall back to a phone hotspot or ESP-NOW; do not spend a block on it.

## After the run

Record in the TODO and the ADR: which driver boards survived, what the stall current was, which family each pod read, which connectivity route pods chose and what failed, and whether block 4 produced a usable story sketch. If it did not, Day 8's kickoff has to do more work than it has room for.
