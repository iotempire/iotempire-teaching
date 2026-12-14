# Module 8 – Final Project Studio: Build, Present, Submit

[← Back to Module 7](./07-fleet-management-and-iotempower.md) | [Quick module index](./00-index.md)

**Kickoff:** Mon 2026-12-14, in the BS slots right after the Module 7 session and Checkpoint 2.
**Build:** Dec 15. **Harden:** Dec 18. **Rehearse:** Dec 21. **Present and submit:** Tue 2026-12-22.

**Infrastructure:** the pod's Node-RED container on the Optiplex cluster, your own laptops for Python services, the pod's OpenWrt routers, and the class ESP32 / M5Stack boards. No dedicated server is needed.

## 🎯 Learning Goals

This module gives you the opportunity to take a stakeholder story through a multi-node build and to present the result. The goals are not assessed on their own; the rubric lives in the [syllabus](../syllabus.md).

1. **Architect** - turn a stakeholder story into a multi-node system with named roles and interfaces.
2. **Integrate** - bring networking, messaging and hardware into one running system.
3. **Break and recover** - inject faults and show what comes back.
4. **Rehearse** - present, review, and improve.
5. **Deliver** - submit the project section of the technical engineering report with its evidence.

## 📖 The Story - The Operations Center at 3 A.M.

**Stadtwerke Gütersloh** is about to run its first winter with the new monitoring system. **Petra Sommer** is on call. At 3 a.m. an intermediate router loses power, a sensor node reboots, and the MQTT broker restarts after an update. The control room must still show the last known state, flag what is stale, and recover without a technician driving across the city.

Your Project Team is the engineering team behind that night: you pick the stakeholder, turn the story into a multi-node system, and break it on purpose. The final presentation is that night in miniature - show the system measuring, messaging and acting, including one fault you inject, then explain the architecture and the trade-offs you own.

## 🏗️ Reference Stack

Use only the layers your story needs, and justify each one.

```text
[Edge Layer]         ESP32 / M5Stack nodes (ESP-NOW micro-mesh / Wi-Fi)
                           |
[Router Mesh Layer]  OpenWrt routers (optional: B.A.T.M.A.N. adv Layer-2 mesh)
                           |
[Overlay Layer]      Nebula (encrypted remote access; router as gateway)
                           |
[Broker Layer]       Mosquitto MQTT broker (retained state, LWT, QoS 1)
                           |
[Integration Layer]  Node-RED dashboards + Python (`paho-mqtt`) event bridge
                           |
[Industrial / Cloud] External services (optional OPC-UA / Modbus bridge)
```

If you saw the B.A.T.M.A.N. showcase, a mesh here has to carry real traffic across a link you can break.

## The Build

The tasks below are not binding. They are the checklist that worked for previous teams - use what your story needs, skip or reorder the rest, and keep the kickoff hour on the first day.

### ★ Task 1: Kickoff - team, story, requirements *(one hour)*

1. **Form the team.** Merge two Task Pods into a Project Team of 4-6 and write the roles into each portfolio.
2. **Put your Module 7 gap list on the table.** Each pod brings its three unmet demands and its framework bet from [Module 7, Task 4](./07-fleet-management-and-iotempower.md); together they are the first draft of your requirements and your tool choice.
3. **Choose the story.** A stakeholder with a name and a problem: Stadtwerke, Lumenwerk, Klimapark, Frachtflow, a home lab, or your own. It must be demoable live in a few minutes.
4. **Pitch to a neighbouring team.** Five minutes each, then take notes on their questions.
5. **Write the demo list.** Which nodes, which network layers, which messages, which integration, which one resilience test. Each line becomes a requirement; check them against the [must-haves](../syllabus.md) and mark what is missing or untestable.

### ★ Task 2: Integrate

1. **Multi-node:** at least four physical nodes, for example two ESP32 / M5Stack boards, the OpenWrt router, and one laptop or edge server.
2. **Multi-network:** at least two layers working together - ESP-NOW to a Wi-Fi gateway, the Nebula overlay, or the optional B.A.T.M.A.N. mesh.
3. **MQTT:** a documented topic hierarchy with QoS, retained state topics and LWT for node health.
4. **Integration:** a Node-RED flow and/or a Python service doing real logic.
5. **Declarative management:** one node configured and updated over the air with a documented tool, plus the post-reboot proof.

### ★ Task 3: Break it

Record the time and what the dashboard shows for each test.

- **Test A - link drop.** Power down an intermediate router or overlay peer. Does traffic reroute, and after how many seconds?
- **Test B - node loss.** Unplug an ESP32 / M5Stack node. Does its LWT publish `offline`, and does the alert update?
- **Test C - broker restart.** Restart Mosquitto. Do the nodes and the bridges reconnect and resubscribe?
- **Test D - bad payload (optional).** Publish a malformed message to the bridge's input topic. Does it get dropped, logged, or does something crash?

Read [Principles of Chaos Engineering](https://principlesofchaos.org/) for the method: define steady state, state a hypothesis, inject, compare.

**Optional prompts** if you want a second opinion while the tests are running - verify each answer against the kit, the must-haves and a live run:

- "Here is our architecture and stakeholder story: `<paste>`. List five fault-injection tests and the graceful behaviour we should expect from each."
- "What is the smallest multi-node architecture that meets these requirements? Name every failure point."
- "Here is our stakeholder story: `<paste>`. Turn it into requirements with measurable acceptance criteria; flag what we cannot build with our routers and nodes."

### ★ Task 4: Rehearse

The final session has the same shape as this dry run.

- **About 8 minutes - the problem and the stories.** Who the user is and what breaks without your system, then two or three story-based walkthroughs of the built product. Play it; do not describe it.
- **About 7 minutes - the technical core.** The architecture graph, the protocol choices you own, and the role of each team member.
- **5-6 minutes of questions** from the reviewing team and the instructor.

Pair with another Project Team and run the dry run twice, one team presenting and the other keeping time and asking questions, then swap. Give feedback on clarity (why these protocols), robustness (what happens when the link drops, and was it shown), and evidence (configs and packet flows in the repository).

<a id="pitch"></a>
## 🛠️ The Pitch - 15 minutes plus questions

*Timing and rubric live in the [syllabus](../syllabus.md#final-project-requirements-5-points); this page is the working script.*

The final session runs as a fair with **four teams per 90-minute session**. Each team has **15 minutes of pitch** and then **5-6 minutes of questions** - the structure Task 4 rehearses:

- **About 8 minutes - the problem and the stories.** Who the user is and what breaks without the system. Then two or three story-based walkthroughs of the built product: play it, do not describe it. Include the fault you inject.
- **About 7 minutes - the technical core.** Architecture graph, the protocol choices you own, the role of each team member.
- **5-6 minutes of questions** from the reviewing team and the instructor.

If part of the system lives outside the room (a home, a greenhouse), show photos from the build, or bring what you can and mock the sensor that is missing - a pH probe can be a labelled glass of water.

**The video is optional.** If the presentation went well, nothing else is needed. If you want to improve it, or a demo failed on the day, a short recording can be submitted. The main artefact is the technical engineering report (Hausarbeit); the portfolio can be submitted alongside it.

## ✅ Portfolio evidence

1. **Kickoff:** story, users, roles, and the requirement-to-must-have mapping.
2. **Architecture diagram:** hardware, interfaces, IP and overlay addresses, protocol flows.
3. **Fault-injection report:** tests A-C (and D if you ran it) with log snippets or screenshots.
4. **Peer feedback log:** what the other team asked, and what you changed.

### Portfolio checklist

- [ ] Module 0: pre-study notes and initial network exploration.
- [ ] Module 1: Node-RED hello-world screenshot, a packet capture, OSI critique note.
- [ ] Module 2: OpenWrt setup, topology diagram, DHCP/ARP captures, NAT test.
- [ ] Module 3: Nebula setup, cross-NAT ping/SSH proof, MQTT through the overlay.
- [ ] Module 4: MQTT QoS/Retain/LWT analysis, Node-RED flow JSON, mock devices and integrator.
- [ ] Module 5: radio matrix, MACs and serial output, ESP-NOW to MQTT bridge, measured latency.
- [ ] Module 6: protocol map, one register read, register-to-topic translation, optional bridge.
- [ ] Module 7: the demands list and the matrix, the quickstart log, the gap list.
- [ ] Module 8: the report's project section, architecture diagrams, fault-injection log, presentation script.
- [ ] Reflection logbook entries, using the [reflection template](https://github.com/iotempire/iot-portfolio-template/blob/main/Reflections/TEMPLATE.md) in `Reflections/`.
- [ ] Where you did not work alone: links to pod mates, sources, borrowed configuration.

> [!IMPORTANT]
> Never commit secrets, credentials, private keys, captures with personal traffic, or `.venv/`. Where you did not work entirely alone, link your pod mates and sources.

## 🎓 Wrap-up

Five things the course should have left you with: networking that works before it is pretty (IPv4, NAT, firewalls, OpenWrt); an overlay that reaches a device without a port forward; MQTT and Node-RED holding a system together; industrial protocols at the edge; and a fleet you can configure and update from one place. Continue with the [iotempire ecosystem](https://iotempire.net/), or take the elective *Sensorik und Aktorik* for the sensor physics side.

## 📚 Resources

- The [story canon](./Z-resources-bank.md#story-canon-the-recurring-cast) - keep your new story consistent with the course universe.
- [Principles of Chaos Engineering](https://principlesofchaos.org/) - the method behind Task 3.
- The [resource bank's instructor hints](./Z-resources-bank.md#instructor-hints) - how the presentation and discussion are run.

---

[← Previous: Module 7](./07-fleet-management-and-iotempower.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md)
