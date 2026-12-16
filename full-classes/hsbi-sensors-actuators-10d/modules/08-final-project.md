# Module 8 – Final Project: From Story to Submitted Video

[← Back to Module 7](./07-motors-and-motion-actuators.md) | [Quick module index](./00-index.md) | [Syllabus - the 5 project points](../syllabus.md#final-project-requirements-5-points)

> One system, built by four to six people, measured, broken on purpose, and explained in five minutes of video.

**Course placement:** Days 7–9. The last block of Day 7 starts it - team, story, one prototype. Day 8 builds. Day 9 polishes and runs the pitch fair. Submit the artifacts by the last day of the examination period.

## 🎯 Learning Goals

By the end of these three days, you can:

1. Turn a stakeholder story into requirements with measurable acceptance criteria.
2. Define the **system boundary**: what runs on the node, what the local UI shows, and what a network interface would expose.

No new sensor content: this is Modules 1-7 used on one system. What the submission has to contain is decided by the [syllabus's must-haves](../syllabus.md#final-project-requirements-5-points), or by the brief you agree with the instructor.

## 📖 Story - The Project Fair

The last two days are a small project fair. Three stakeholders bring three real problems into the room:

- **Aylin Demir**, curator at the Stadtmuseum, wants an interactive exhibit that reacts to visitors without a visible computer.
- **Dr. Elif Kaya**, agronomist at Klimapark, wants a frost alarm and a vent/heater loop that keeps working when the network does not.
- **Hendrik Brinkmann**, workshop lead at Brinkmann Maschinenbau, wants a part counter and a safe gate actuator for a test rig.

**More seeds from the class.** A **people counter** for a doorway or corridor is a favourite: distance sensors from two angles, sensor fusion when they disagree, and the hard part is the two people who cross at exactly the wrong moment. An **advanced game or light-art installation** is the other one - you already have the panel and the microphone from Module 6, and the project lets you take them further than one session allowed. These are starting points, not assignments.

Your **Project Team** - two Task Pods merged into 4–6 people - picks one story (or brings a stakeholder of your own), turns it into requirements, and builds a characterized sensor/actuator system.

## 🔀 Two project tracks

Two ways to build the same system:

- **Track A - self-contained (default).** The node senses, filters, controls an actuator locally, and shows or logs the data. A second node, if you need one, links over **ESP-NOW** (preferred) or a UART. You write a **System Boundary Document** (1–2 pages): the interface it would expose - topics/payloads or serial/BLE/Wi-Fi, broker, security, failure behavior.
- **Track B - networked (optional).** Add MQTT publish/subscribe and a dashboard or CLI, and test a broker restart. This is where Module 7's connectivity block pays off.

> [!NOTE]
> **Need a real local network?** Ask early - the instructor can lend one of a few **OpenWrt travel routers (Cudy TR1200, OpenWrt + Mosquitto pre-installed)**, for the project only. The campus network is not usable; the reason is in [Module 7](./07-motors-and-motion-actuators.md).

## 🛠️ Task - Build the final project

One project, five moves, two days and the week between them. The moves are a schedule, not a ladder: you go back and forth, and a move is done when its evidence exists.

### 1. Two pods, one team

**Day 7's last block.** Your Task Pod merges with a neighbouring pod into a **Project Team of 4–6**. That team is the unit for the rest of the course: one system, one repository, one video.

- Merge the pods and write `docs/team.md`: who is in the team, and who owns what - the repository, the hardware, the measurements, the video.
- Agree how you work across the week: when you meet, how you share the bench, and who keeps the README honest.
- **One system, one video - individual evidence.** The project is shared; the portfolio is not. Every member writes their own reflection and names the part they built, measured, or recorded.
- Continuing an earlier project by agreement with the instructor is possible; otherwise start fresh.

### 2. The story and the requirements

**Day 7's last block, confirmed on Day 8.** The story is the spine; the must-haves are the contract.

- Pick a real stakeholder - a person with a name and a problem - or bring one of your own. A topic is not a story; *“the museum needs to count visitors without a visible computer”* is.
- Pitch it to a neighbouring team and note their questions.
- Map your requirements onto the [must-haves](../syllabus.md#final-project-requirements-5-points): which sensors and buses, which actuator, which characterization, which fault tests.
- Choose **Track A** (self-contained) or **Track B** (networked) and write it down. You can change it before Day 8, not after.
- **Log it** in `## Study log` in `Module08/README.md`: the stakeholder, the requirements, the team, and the track.

### 3. The boundary and the first path

**Day 8.** Checkpoint 2 runs as a lane while you work; the room keeps moving.

**Draw the boundary.** One sensor, one actuator, a local rule, a local UI or log. Mark what must keep working when the network is gone, and write it into the System Boundary Document ([Appendix A](#appendix-a)) - one page is enough.

**Close the loop.** Read the sensor, apply one filter (average, median, or cutoff), apply a rule with hysteresis, drive the actuator, and decide the **safe state** - what the system does when it boots and when the sensor dies (valve closed, fan off, panel dark). Then unplug the sensor and block the actuator once, now: does the node stay alive, report the fault, and enter the safe state? One line per test.

**Build the first end-to-end path.** The must-haves, in the smallest version that works:

- two sensors, at least one on I²C, both named with their addresses in your documentation - a scan or the library's device number is enough;
- one actuator that physically acts - motor, servo, stepper, or an addressable installation - with its own driver and supply;
- one filter in firmware and one rule that closes the loop;
- a local display or serial UI (Track A) or a dashboard/CLI (Track B) that shows the data and controls the actuator;
- a defined safe state and at least one limit - maximum duty, timeout, or a limit switch.

**The freeze rule.** By the end of Day 8 the system works end to end and at least one sensor is measured. Commit and tag that version - it is the demo that cannot fail. On Day 9 morning you may try **one** more feature on top of it; a failed attempt is still worth presenting, so say what you tried and why it did not work. Keep the tagged build for the pitch.

**Log it.** The boundary, the filter and rule, the safe state, and the track choice.

### 4. Prove it

**The week between Day 8 and Day 9.** This is where the build actually happens, and where the project stops being a lab circuit. Come back with measurements, not a plan.

*Characterize.* A transfer function or a calibration table for at least one sensor, from your own reference measurements; report resolution and a simple uncertainty. Measure the actuator too - speed, torque or force proxy, current, and what happens at stall. Then pick one system metric: sampling rate, end-to-end latency, current consumption, or robustness to noise. Present it as a small table or plot with the conditions stated.

*Break it on purpose and show the recovery.* The literature calls this **fault injection**. Four tests, one line each:

- **Sensor disconnect:** does the node stay alive, report a fault, and enter the safe state?
- **Noise:** run a motor, lengthen a wire, add a light source. Does the filter or hysteresis cope?
- **Actuator limit:** block the motor or servo. Does current or timing reveal it, and does the interlock react?
- **Track B only:** restart Mosquitto. Do node and dashboard reconnect and resubscribe?

“It did not recover” is a finding, not a failure - write it down.

### 5. Rehearse and present

**Day 9.** Finish and beautify first - cable routing, a mount, a README another team can rebuild from - then rehearse and present. In the morning you may try one more feature as long as the working version from Day 8 stays intact; a feature that fails is a result worth showing.

*Peer dry run.* Rehearse the 15-minute pitch with another Project Team. Presenting: story, architecture, one live measurement, one actuator response, the video plan. Reviewing: is the characterization credible with units and uncertainty; what survives the fault tests; does the boundary document match what the system actually does? Then write down the three changes you will make before recording, and make them.

*The pitch (15 minutes, hard clock).* Five slides - story and user; architecture; one measurement with uncertainty; one failure; one improvement. Then demonstrate live, and repeat the demo if the first try fails. Several attempts are expected. Present at your own table, around the running system - that is the informal default; the front of the room with the projector is fine too if your team prefers it, because the session runs linearly and the class can move with you. The pitch can be in English, German, or a mix, like the written artifacts in the class ([syllabus](../syllabus.md#language-communication--course-material)).

*The questions (5 minutes).* One thing that impressed, then the question that matters. The other teams ask first; the instructor closes. This is a rehearsal, not an examination - nothing here is graded; if the pitch runs very well, the instructor may waive the video instead.

**Watch every pitch.** For each of the other teams, write down one thing you liked, one thing they could improve, and your questions. Those notes are the raw material for your Day 9 reflection - no separate document.

*The video (5–10 minutes), recorded after class.* [Appendix E](#appendix-e) offers a set of beats; the order follows your story, and the story from move 2 should still be running when the video ends. A phone camera and a screen recording are enough. Submit it with the slide deck and the documentation by the last day of the examination period. Film your rehearsal or the pitch anyway - ask another team to hold the phone; a recording is the cheapest fallback. If the pitch ran very well and the deck, artifacts, and documentation are complete, ask the instructor after the questions - the video may be waived.

## ✅ Suggested evidence for the submission

Guidance, not a checklist. Collect what makes the project legible to someone who was not in the room; the submission itself is the code, the documentation, the video, and the slides.

1. Kickoff story, requirements, and the requirement-to-must-have mapping.
2. System architecture diagram: sensors with buses and addresses, conditioning, actuator with driver and supply, node, data path.
3. System Boundary Document (Track A) or topic map and dashboard capture (Track B).
4. Local-loop code and wiring: sensor, filter, rule, safe state.
5. Characterization report: transfer function or calibration, resolution, uncertainty.
6. Evaluation report: actuator performance and at least one system metric.
7. Fault-injection log - break it on purpose, show the recovery: three tests on Track A, four on Track B.
8. Peer feedback log: for every other team, one thing you liked, one improvement, and your questions - and the changes you made because of it.
9. The submitted 5–10 minute video (waived after a very good live pitch), the slide deck, and the final documentation.
10. Deeper question: if the network is optional, what still makes this a *system* rather than a lab circuit?

> [!IMPORTANT]
> Never commit secrets, credentials, or personal data. Where you did not work entirely alone, link your pod mates and sources.

<a id="appendix-a"></a>
**⬇︎ ===== DRAFT BOUNDARY - content below is a provisional draft ===== ⬇︎**

## 📎 Appendix A - System Boundary Document template

```text
System Boundary - <project name>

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

## 📎 Appendix B - The local loop and the safe state

The loop is always the same five boxes, whatever the sensors and actuators are:

```text
read -> filter -> rule -> act -> show/log
                    |
              safe state (startup, sensor failure, actuator stall)
```

- **Filter:** average, median, or a cutoff. A median kills spikes; an average hides noise; a cutoff is the cheapest hysteresis-adjacent trick. One is enough.
- **Rule:** a threshold with hysteresis. Without the dead band the actuator chatters at the boundary - you saw that in Module 7's sensor-in-the-loop task.
- **Safe state:** decide it before the first test. "Valve closed, fan off, panel dark" is a decision; "whatever the GPIOs did at boot" is an accident.
- **Show or log:** if you cannot see the number, you cannot debug it. Serial output is enough; a display is nicer.

## 📎 Appendix C - MQTT and a local broker (Track B only)

- **Publish/subscribe:** the node publishes telemetry and subscribes to a command topic; the broker decouples the node, the dashboard, and other clients.
- **Topics:** a stable hierarchy, for example `<site>/<node>/<device>` for telemetry and `<site>/<node>/<device>/set` for commands. Document it.
- **Four details:** QoS (0/1/2), retain (last value for new subscribers), last will and testament (a dead node becomes visible), and unique client IDs (duplicates disconnect each other).
- **Reconnect:** Wi-Fi and brokers restart. Reconnect in `loop()`, resubscribe, and keep the local loop alive while the broker is unreachable.
- **Clients:** `PubSubClient` on Arduino/ESP, `paho-mqtt` in Python, `mosquitto_pub`/`mosquitto_sub` for testing.
- **Infrastructure:** a public test broker is fine for a demo and wrong for a project - topics are world-readable and anyone can publish. For the project, ask for one of the OpenWrt routers with Mosquitto, or run the broker on a laptop on your own hotspot.
- **Security:** no credentials or personal data in the repository; document the exposure.

## 📎 Appendix D - Reading homework: three principles not on the bench

Module 4 gave you distance and level by ToF, ultrasound, a scale, and switches. Three handbook principles were not on that bench. Read them; the final project may need one.

- **Hydrostatic pressure.** A column of liquid produces `p = ρ · g · h` at the bottom. Measure the pressure at the lowest point and you get level without line of sight - it works in opaque, dirty, and foamy liquids, which is why it is the default in real tanks. The catch is density: diesel (≈830 kg/m³) and water (1000 kg/m³) give different pressures at the same height, so a water-calibrated level reads about 17 % low in diesel. A sealed tank needs a vent or a differential sensor. Industrial transmitters send 4–20 mA - live zero, so 4 mA is empty and 3 mA means a broken wire.
- **Triangulation.** An IR emitter and a position-sensitive detector measure the angle of the reflected spot; the fixed baseline gives the distance. Cheap and fast, but the target decides: black, mirror-like, or transparent surfaces return too little or the wrong light, and resolution falls with distance.
- **Gyroscope.** A gyro measures angular rate (deg/s), not angle. Integrate the rate and the angle drifts because a small bias accumulates; the accelerometer gives an absolute but noisy reference. Real systems fuse the two. Your BMI270 used the accelerometer half in Module 4; the gyro is the other half.

<a id="appendix-e"></a>
## 📎 Appendix E - Video script

**This is a template, not a running order,** and it is the weakest thing in this module if you follow it literally. The best videos are a continuation of the story from move 2: the same person, the same problem, and now the thing that answers it. Build the narrative first, then fit the shots to it.

A set of beats that usually works:

| Beat | Roughly |
|---|---|
| The story and the user - one person, one problem | half a minute |
| The system working, with the measurement visible on screen | the longest block |
| Architecture and characterization, with the numbers visible | a couple of minutes |
| The failure test and the recovery, plus one improvement | a minute or two |

But the order is yours. If your story is stronger opening on the failure, open on the failure. If the user's problem is best shown by the actuator moving, show that first. If the video is funnier or clearer as a day in the life of the person you built it for, do that.

**What cannot move, whatever the order:**

- **Every claim is traceable** to your documentation, your code, or a measurement on screen.
- **The numbers are on screen and said out loud.** A video that shows a dashboard but never states a value proves nothing.
- **The failure is shown,** not described.
- **The user is a person a viewer can name,** not “the user”.

**Write before you record.** One paragraph - the person, the problem, the moment it works, the moment it breaks, what you learned - is worth more than a shot list. Read it to your team; if it is boring, the video will be.

## 📎 Appendix F - Pointers and prompts

**Pointers**

*Verified 2026-12-01.*

- Story-driven modeling - [Wikipedia: Story-driven modeling](https://en.wikipedia.org/wiki/Story-driven_modeling)
- Requirements and acceptance criteria - [Wikipedia: Requirement](https://en.wikipedia.org/wiki/Requirement), [Acceptance testing](https://en.wikipedia.org/wiki/Acceptance_testing)
- System architecture - [Wikipedia: Systems architecture](https://en.wikipedia.org/wiki/Systems_architecture)
- Fault injection - [Wikipedia: Fault injection](https://en.wikipedia.org/wiki/Fault_injection)
- Control - [Wikipedia: Control theory](https://en.wikipedia.org/wiki/Control_theory)
- MQTT - [mqtt.org](https://mqtt.org/), [HiveMQ: MQTT essentials](https://www.hivemq.com/mqtt-essentials/); broker - [Mosquitto](https://mosquitto.org/documentation/)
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

- [Wikipedia: Story-driven modeling](https://en.wikipedia.org/wiki/Story-driven_modeling) - the method behind the stories.
- [Wikipedia: Systems architecture](https://en.wikipedia.org/wiki/Systems_architecture) - layers, interfaces, and trade-offs.
- [Wikipedia: Fault injection](https://en.wikipedia.org/wiki/Fault_injection) - how to prove resilience.
- [Wikipedia: Control theory](https://en.wikipedia.org/wiki/Control_theory) - the local loop in the wider picture.
- [Module 7](./07-motors-and-motion-actuators.md) - the motors, and the connectivity block this project builds on.

---

[← Previous: Module 7](./07-motors-and-motion-actuators.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md)
