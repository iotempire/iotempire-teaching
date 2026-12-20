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


The tasks below are not binding. They are the checklist that worked for previous teams - use what your story needs, skip or reorder the rest, and keep the kickoff hour on the first day.

### ★ Task 1: Kickoff - team, story, requirements *(one hour)*

1. **Form the team.** Merge two Task Pods into a Project Team of 4-6 and write the roles into each portfolio.
2. **Put your Module 7 gap list on the table.** Each pod brings its three unmet demands and its framework bet from [Module 7, Task 4](./07-fleet-management-and-iotempower.md); together they are the first draft of your requirements and your tool choice.
3. **Choose the story.** A stakeholder with a name and a problem: Stadtwerke, Lumenwerk, Klimapark, Frachtflow, a home lab, or your own. It must be demoable live in a few minutes.
4. **Pitch to a neighbouring team.** Five minutes each, then take notes on their questions.
5. **Write the demo list.** Which nodes, which network layers, which messages, which integration, which one resilience test. Each line becomes a requirement; check them against the [must-haves](../syllabus.md) and mark what is missing or untestable.

### ★ Task 2: Integrate

1. **Multi-node:** at least four physical nodes, for example two ESP32 / M5Stack boards, the OpenWrt router, and one laptop or edge server.
2. **Multi-network:** at least two layers working together - ESP-NOW to a Wi-Fi gateway, the Nebula overlay, or a B.A.T.M.A.N. mesh.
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

Pair with another Project Team and run the dry run twice, one team presenting and the other keeping time and asking questions, then swap. Use the three-part script in [The Pitch](#pitch) and give feedback on clarity (why these protocols), robustness (what happens when the link drops, and was it shown), and evidence (configs and packet flows in the repository).

<a id="pitch"></a>
## 🛠️ The Pitch - 15 minutes plus questions

*Timing and rubric live in the [syllabus](../syllabus.md#final-project-requirements-5-points); this page is the working script.*

The final session is a linear run of all Project Teams, **four teams per 90-minute block**. Each team gets **15 minutes of pitch** and **4-5 minutes of questions**. The pitch has three short parts:

1. **Play the problem (about 2 minutes).** One named user and a moment where something does not work (you will solve now). Use the story.
2. **Play the solution through 2-3 success cases (about 6 minutes).** Show the built product in action, including the fault you inject. Play it; do not describe it.
3. **Architecture, internal tech, problems, and team member tasks (about 7 minutes).** One diagram: nodes, layers, addresses, topic flows, and the protocols you chose and why; what broke, what you tried, and what you would change or fix next; who owned which component and which part of the build.

**Setup and fair.** Set up your demo before the session starts. While the room fills, teams stand at their setups for a short open fair so visitors can look at the hardware and try the product; the linear pitches start at the scheduled time. Whether the day runs an opening fair plus the linear pitches or a double fair (opening and closing) is decided on the day from timing and practice performance. Each presentation round stays **15 minutes plus questions**, independent of the fair format.

If part of the system lives outside the room (a home, a greenhouse), show photos from the build, or bring what you can and mock the sensor that is missing - a pH probe can be a labelled glass of water.

**Video and group artefact.** A full presentation video is allowed. If the live presentation went well, a short group artefact is enough - for example a small clip cut from the final-day recording showing the hardware implementation in action. Submit the full recording if a demo failed on the day or you want to improve the presentation. The main artefact is the technical engineering report (Hausarbeit); the portfolio can be submitted alongside it.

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
