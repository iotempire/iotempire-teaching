# Module 8 – Final Project: From Story to Submitted Video

[← Back to Module 7](./07-motors-and-motion-actuators.md) | [Quick module index](./00-index.md) | [Syllabus — the 5 project points](../syllabus.md#final-project-requirements-5-points)

> One system, built by four to six people, measured, broken on purpose, and explained in five minutes of video.

**Course placement:** Days 7–9. Day 7's last block is the start: teams form, sketch the story, and prototype one element. Day 8 (6 school hours): the kickoff is confirmed, then the boundary clinic and the first build. Day 9 (8 school hours): finish, rehearse, and three walkthroughs. The assessed artifacts are submitted after class, by the last day of the examination period.

This module is what used to be three modules — the boundary clinic, the project studio, and the walkthrough. They were one act split across three files: the clinic teaches what the project requires, the project builds it, and the walkthrough explains it. The learning goals and the evidence list are one list now, and the module handbook's *Aufbau technischer Sensor-/Aktorsysteme* (embedded systems, connectivity, network integration) is covered here.

## 🎯 Learning Goals

By the end of this module, you can:

1. Turn a stakeholder story into requirements with measurable acceptance criteria.
2. Define the **system boundary**: what runs on the node, what the local UI shows, and what a network interface would expose.
3. Build a **local control loop** with one filter, a rule with hysteresis, and a defined **safe state** — and show that it keeps working when the network does not.
4. Characterize at least one sensor from your own reference measurements, and state resolution and uncertainty.
5. Measure the actuator and at least one system metric: latency, sampling rate, current, or robustness.
6. Run **fault injection** — sensor disconnect, actuator stall, noise, and (Track B) a broker restart — and document graceful degradation.
7. Conduct a structured peer review and a timed dry run, and act on the feedback.
8. Record a **5–10 minute video** that stands on its own, together with the slide deck and the documentation.

**⬇︎ ===== DRAFT BOUNDARY — content below is a provisional draft ===== ⬇︎**

## 📖 Story — The Project Fair

The last two days are a small project fair. Three stakeholders bring three real problems into the room:

- **Aylin Demir**, curator at the Stadtmuseum, wants an interactive exhibit that reacts to visitors without a visible computer.
- **Dr. Elif Kaya**, agronomist at Klimapark, wants a frost alarm and a vent/heater loop that keeps working when the network does not.
- **Hendrik Brinkmann**, workshop lead at Brinkmann Maschinenbau, wants a part counter and a safe gate actuator for a test rig.

**More seeds from the class.** A **people counter** for a doorway or corridor is a favourite: distance sensors from two angles, sensor fusion when they disagree, and the hard part is the two people who cross at exactly the wrong moment. An **advanced game or light-art installation** is the other one — you already have the panel and the microphone from Module 6, and the project lets you take them further than one session allowed. These are starting points, not assignments.

Your **Project Team** — two Task Pods merged into 4–6 people — picks one story (or brings a stakeholder of your own), turns it into requirements, and builds a characterized sensor/actuator system. The story is the spine; the must-haves and the learning goals are the contract.

## 🔀 Two project tracks

Choose one track and write the choice into your kickoff:

- **Track A — self-contained (default).** The node senses, filters, controls an actuator locally, and shows or logs the data. A second node, if you need one, links over **ESP-NOW** (preferred) or a UART. You write a **System Boundary Document** (1–2 pages): the interface it would expose — topics/payloads or serial/BLE/Wi-Fi, broker, security, failure behavior.
- **Track B — networked (optional).** Add MQTT publish/subscribe and a dashboard or CLI, and test a broker restart. This is where Module 7's connectivity block pays off.

> [!NOTE]
> **Local infrastructure on demand — for this module only.** If your project needs a real local network — DHCP, a Mosquitto broker, no internet dependency — ask early: the instructor can lend one of a few **OpenWrt travel routers (Cudy TR1200, OpenWrt + Mosquitto pre-installed)**. The campus network is not usable for this: eduroam uses WPA2-Enterprise with a server certificate, and the campus WLAN isolates clients, so a board cannot reach your laptop or another board. Do not plan the project around eduroam.

Both tracks carry the same 5 points and the same sensing, characterization, actuation, and reliability must-haves.

## 🛠️ Day 8 — kickoff, clinic, first build

*Checkpoint 2 (Modules 4–7) runs as a lane during this block; the room keeps working while pods take their turn.*

### ★ Task 1 — Kickoff: story, team, requirements

*This task starts in Day 7's last block — teams, story, first prototype — and is confirmed on Day 8.*

**Proves:** Goal 1 · **Produces:** a named stakeholder, a requirements list, and the must-have mapping.

1. Craft a story around a real stakeholder — a person with a name and a problem. It must be playable and pitchable, not a topic.
2. Pitch to a neighbouring Project Team and note their questions.
3. Merge two Task Pods into a Project Team of 4–6 and document individual roles. Continuing an earlier project of your own is possible by agreement with the instructor; the default is a fresh, self-contained build.
4. Map your requirements onto the [must-haves](../syllabus.md#final-project-requirements-5-points): which sensors and buses, which actuator, which characterization, which fault tests, Track A or B.
5. **Log it.** In `## Study log` in `Module08/README.md`: the stakeholder, the requirements, the team, and the track.

### ★ Task 2 — The clinic: draw the boundary, close the loop

**Proves:** Goals 2 and 3 · **Produces:** a working local loop, the first System Boundary Document, and a short fault log.

This is the part that used to be its own module. Work it on a toy system first — one sensor, one actuator, one rule — then apply the same shape to your project.

1. **Draw the boundary.** One sensor, one actuator, a local rule, a local UI or log. Mark what must keep working when the network is gone.
2. **Close the loop.** Read the sensor, apply one filter (average, median, or cutoff), apply a rule with hysteresis, drive the actuator, and define the safe state on startup and on sensor failure.
3. **Break it on purpose.** Unplug the sensor; block the actuator. Does the node stay alive, report a fault, and enter the safe state? One line per test: what you broke, what happened, what you changed.
4. **Write the System Boundary Document** (template in [Appendix A](#appendix-a)), or the topic map for Track B.
5. **Log it.** The boundary, the filter and rule, the safe state, and the track choice.

**Done when:** the loop keeps working with the network off, and the boundary document says what the network would change.

### ★ Task 3 — Build the first end-to-end path

**Proves:** Goals 2–5 · **Produces:** one working path through the whole system.

1. Two sensors, at least one on I²C, both identified by address in your documentation.
2. One actuator that physically acts — motor, servo, stepper, or an addressable LED installation — under program control, with its own driver and supply.
3. One filter in firmware, and one rule that closes the loop.
4. A local display or serial UI (Track A) or a dashboard/CLI (Track B) that shows the data and can control the actuator.
5. Safety: a defined safe state and at least one limit — maximum duty, timeout, or a limit switch.

**The freeze rule:** by the end of Day 8 the system works end to end and at least one sensor is measured. Everything after that is polish. New features after the freeze are how demos die.

## 🛠️ Day 9 — harden, rehearse, present

*The week between Day 8 and Day 9 is where the build actually happens. Come back with a system, not a plan.*

### ★ Task 4 — Characterize and evaluate

**Proves:** Goals 4 and 5 · **Produces:** a measurement table or plot with stated conditions.

1. Sensor characterization: the transfer function or a calibration table for at least one sensor, from your own reference measurements; report resolution and a simple uncertainty.
2. Actuator performance: speed, torque or force proxy, current, and stall behavior.
3. One system metric: sampling rate, end-to-end latency, current consumption, or robustness to noise.
4. Present it as a small table or plot, with the conditions stated.

### ★ Task 5 — Fault injection on your own system

**Proves:** Goal 6 · **Produces:** a fault log with observed behavior.

1. **Sensor disconnect:** does the node stay alive, report a fault, and enter the safe state?
2. **Noise:** run a motor, lengthen a wire, add a light source. Does the filter or hysteresis cope?
3. **Actuator limit:** block the motor or servo. Does current or timing reveal it, and does the interlock react?
4. **Track B only — broker restart:** restart Mosquitto. Do node and dashboard reconnect and resubscribe?
5. **Log it.** One line per test, including "it did not recover" — that is a finding, not a failure.

### ★ Task 6 — Peer review and dry run

**Proves:** Goal 7 · **Produces:** a feedback log and a concrete change list.

Pair with another Project Team for a reciprocal dry run.

- **Presenting:** story, architecture, one live measurement, one actuator response, the video plan.
- **Reviewing:** is the characterization credible with units and uncertainty; what survives the fault tests; are wiring, addresses, and metrics documented; does the boundary document match what the system actually does?
- **Then:** write down the three changes you will make before recording, and make them.

### ★ Task 7 — Walkthrough and video

**Proves:** Goal 8 · **Produces:** the submitted video, slide deck, and documentation.

1. **The walkthrough (15–20 minutes, Day 9 third slot):** five slides — story and user; architecture; one measurement with uncertainty; one failure; one improvement. Then demonstrate live, and repeat the demo if the first try fails. Several attempts are expected.
2. **The feedback (10–15 minutes):** one thing that impressed, then the question that matters. This is a rehearsal, not the assessed artifact — nothing here is graded.
3. **The video (5–10 minutes), recorded after class:** 30 seconds story; 2–3 minutes the system working with the measurement visible; 2–3 minutes architecture and characterization with the numbers on screen; 1–2 minutes the failure test and one improvement. A phone camera and a screen recording are enough.
4. **Submit** the video with the slide deck and the documentation by the last day of the examination period.

## ✅ Suggested portfolio evidence (proofs of the learning goals)

1. Kickoff story, requirements, and the requirement-to-must-have mapping.
2. System architecture diagram: sensors with buses and addresses, conditioning, actuator with driver and supply, node, data path.
3. System Boundary Document (Track A) or topic map and dashboard capture (Track B).
4. Local-loop code and wiring: sensor, filter, rule, safe state.
5. Characterization report: transfer function or calibration, resolution, uncertainty.
6. Evaluation report: actuator performance and at least one system metric.
7. Fault-injection log: three tests on Track A, four on Track B.
8. Peer feedback log and the changes you made because of it.
9. The submitted 5–10 minute video, the slide deck, and the final documentation.
10. Deeper question: if the network is optional, what still makes this a *system* rather than a lab circuit?

> [!IMPORTANT]
> Never commit secrets, credentials, or personal data. Where you did not work entirely alone, link your pod mates and sources.

<a id="appendix-a"></a>
## 📎 Appendix A — System Boundary Document template

```text
System Boundary — <project name>

Node:                 <board, sensors, actuator, power>
Local loop:           sensor -> filter -> rule -> actuator
Safe state:           <startup, sensor failure, actuator stall>
Local UI / logging:   <display, serial, SD, plot>

Network interface (planned or implemented):
  Protocol:           <ESP-NOW / MQTT / serial / BLE / Wi-Fi / none>
  Endpoint:           <peer, broker, or none>
  Topics / payloads:  <telemetry, commands, units, rate>
  Security:           <credentials, network, exposure>
  Failure behavior:   <what stays local, what reconnects>

What must stay local if the network drops: <...>
What the network is allowed to change:     <...>
```

## 📎 Appendix B — The local loop and the safe state

The loop is always the same five boxes, whatever the sensors and actuators are:

```text
read -> filter -> rule -> act -> show/log
                    |
              safe state (startup, sensor failure, actuator stall)
```

- **Filter:** average, median, or a cutoff. A median kills spikes; an average hides noise; a cutoff is the cheapest hysteresis-adjacent trick. One is enough.
- **Rule:** a threshold with hysteresis. Without the dead band the actuator chatters at the boundary — you saw that in Module 7's sensor-in-the-loop task.
- **Safe state:** decide it before the first test. "Valve closed, fan off, panel dark" is a decision; "whatever the GPIOs did at boot" is an accident.
- **Show or log:** if you cannot see the number, you cannot debug it. Serial output is enough; a display is nicer.

## 📎 Appendix C — MQTT and a local broker (Track B only)

- **Publish/subscribe:** the node publishes telemetry and subscribes to a command topic; the broker decouples the node, the dashboard, and other clients.
- **Topics:** a stable hierarchy, for example `<site>/<node>/<device>` for telemetry and `<site>/<node>/<device>/set` for commands. Document it.
- **Four details:** QoS (0/1/2), retain (last value for new subscribers), last will and testament (a dead node becomes visible), and unique client IDs (duplicates disconnect each other).
- **Reconnect:** Wi-Fi and brokers restart. Reconnect in `loop()`, resubscribe, and keep the local loop alive while the broker is unreachable.
- **Clients:** `PubSubClient` on Arduino/ESP, `paho-mqtt` in Python, `mosquitto_pub`/`mosquitto_sub` for testing.
- **Infrastructure:** a public test broker is fine for a demo and wrong for a project — topics are world-readable and anyone can publish. For the project, ask for one of the OpenWrt routers with Mosquitto, or run the broker on a laptop on your own hotspot.
- **Security:** no credentials or personal data in the repository; document the exposure.

## 📎 Appendix D — Reading homework: three principles not on the bench

Module 4 gave you distance and level by ToF, ultrasound, a scale, and switches. Three handbook principles were not on that bench. Read them; the final project may need one.

- **Hydrostatic pressure.** A column of liquid produces `p = ρ · g · h` at the bottom. Measure the pressure at the lowest point and you get level without line of sight — it works in opaque, dirty, and foamy liquids, which is why it is the default in real tanks. The catch is density: diesel (≈830 kg/m³) and water (1000 kg/m³) give different pressures at the same height, so a water-calibrated level reads about 17 % low in diesel. A sealed tank needs a vent or a differential sensor. Industrial transmitters send 4–20 mA — live zero, so 4 mA is empty and 3 mA means a broken wire.
- **Triangulation.** An IR emitter and a position-sensitive detector measure the angle of the reflected spot; the fixed baseline gives the distance. Cheap and fast, but the target decides: black, mirror-like, or transparent surfaces return too little or the wrong light, and resolution falls with distance.
- **Gyroscope.** A gyro measures angular rate (deg/s), not angle. Integrate the rate and the angle drifts because a small bias accumulates; the accelerometer gives an absolute but noisy reference. Real systems fuse the two. Your BMI270 used the accelerometer half in Module 4; the gyro is the other half.

## 📎 Appendix E — Video script

```text
0:00-0:30   The story and the user. One person, one problem.
0:30-3:00   The system working, with the measurement visible on screen.
3:00-5:00   Architecture and characterization, with the numbers visible.
5:00-7:00   The failure test and the recovery, plus one improvement.
```

Say the numbers out loud as they appear. A video that shows a dashboard but never states a value proves nothing.

## 📎 Appendix F — Pointers and prompts

**Pointers**

- Story-driven modeling — [Wikipedia: Story-driven modeling](https://en.wikipedia.org/wiki/Story-driven_modeling)
- Requirements and acceptance criteria — [Wikipedia: Requirement](https://en.wikipedia.org/wiki/Requirement), [Acceptance testing](https://en.wikipedia.org/wiki/Acceptance_testing)
- System architecture — [Wikipedia: Systems architecture](https://en.wikipedia.org/wiki/Systems_architecture)
- Fault injection — [Wikipedia: Fault injection](https://en.wikipedia.org/wiki/Fault_injection)
- Control — [Wikipedia: Control theory](https://en.wikipedia.org/wiki/Control_theory)
- MQTT — [mqtt.org](https://mqtt.org/), [HiveMQ: MQTT essentials](https://www.hivemq.com/mqtt-essentials/); broker — [Mosquitto](https://mosquitto.org/documentation/)
- The [story canon](./Z-resources-bank.md#story-canon-the-recurring-cast) and the [must-haves](../syllabus.md#final-project-requirements-5-points)

**Questions to ask an LLM (then verify against your system)**

- "Here is our stakeholder story: `<paste it>`. Turn it into a requirements list with measurable acceptance criteria, and flag anything we cannot build with an ESP32 and the sensors in our kit."
- "What is the smallest architecture that satisfies these requirements? Draw the data flow from sensor to actuator and name every failure point."
- "Which characterization experiment would prove that our headline sensor is good enough for this story?"
- "Review this System Boundary Document: which fields are missing, and which failure behavior is untestable?"
- "List five fault-injection tests for this architecture and the graceful behavior we should expect from each."
- "Write a minimal `PubSubClient` sketch with publish, subscribe, reconnect, and last-will handling for this system."

> Treat every generated requirement as a hypothesis. Verify it against the kit, the must-haves, and a live test.

## 📚 If you want to go deeper

- [Wikipedia: Story-driven modeling](https://en.wikipedia.org/wiki/Story-driven_modeling) — the method behind the stories.
- [Wikipedia: Systems architecture](https://en.wikipedia.org/wiki/Systems_architecture) — layers, interfaces, and trade-offs.
- [Wikipedia: Fault injection](https://en.wikipedia.org/wiki/Fault_injection) — how to prove resilience.
- [Wikipedia: Control theory](https://en.wikipedia.org/wiki/Control_theory) — the local loop in the wider picture.
- [Module 7](./07-motors-and-motion-actuators.md) — the motors, and the connectivity block this project builds on.

---

[← Previous: Module 7](./07-motors-and-motion-actuators.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md)
