# Module 8 – Final Project Studio: Strategy, Integration & Resilience

[← Back to Module 7](./07-fleet-management-and-iotempower.md) | [Quick module index](./00-index.md) | [Next: Module 9 →](./09-project-presentation-and-portfolio.md)

**Kickoff:** Mon 2026-12-14, in the BS slots right after the Module 7 session and Checkpoint 2.
**Build:** Dec 15. **Harden:** Dec 18. **Rehearse:** Dec 21. **Present:** [Module 9](./09-project-presentation-and-portfolio.md).

**Infrastructure:** the pod's Node-RED container on the Optiplex cluster, your own laptops for Python services, the pod's OpenWrt routers, and the class ESP32 / M5Stack boards. No dedicated server is needed.

## 🎯 Learning Goals

1. **Architect** - turn a stakeholder story into a multi-node system with named roles and interfaces.
2. **Integrate** - bring networking, messaging and hardware into one running system.
3. **Break and recover** - inject faults and show what comes back.
4. **Rehearse** - present and review.

## 📖 The Story - The Operations Center at 3 A.M.

**Stadtwerke Gütersloh** is about to run its first winter with the new monitoring system. **Petra Sommer** is on call. At 3 a.m. an intermediate router loses power, a sensor node reboots, and the MQTT broker restarts after an update. The control room must still show the last known state, flag what is stale, and recover without a technician driving across the city.

Your Project Team is the engineering team behind that night: you pick the stakeholder, turn the story into a multi-node system, and break it on purpose.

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

Pair with another Project Team and run the dry run twice, once in each direction.

**Presenting:** the story (users, problem, value), the architecture walkthrough (physical nodes, links, data flow), and a live demo with a physical interaction on an ESP32 / M5Stack node.

**Reviewing:** clarity (why these protocols), robustness (what happens when the link drops, and was it shown), evidence (configs and packet flows in the repository).

## ✅ Portfolio evidence

1. **Kickoff:** story, users, roles, and the requirement-to-must-have mapping.
2. **Architecture diagram:** hardware, interfaces, IP and overlay addresses, protocol flows.
3. **Fault-injection report:** tests A-C (and D if you ran it) with log snippets or screenshots.
4. **Peer feedback log:** what the other team asked, and what you changed.

> [!IMPORTANT]
> Never commit secrets, credentials, private keys, captures with personal traffic, or `.venv/`. Where you did not work entirely alone, link your pod mates and sources.

## 📚 Resources

- The [story canon](./Z-resources-bank.md#story-canon-the-recurring-cast) - keep your new story consistent with the course universe.
- [Principles of Chaos Engineering](https://principlesofchaos.org/) - the method behind Task 3.

---

[← Previous: Module 7](./07-fleet-management-and-iotempower.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md) | [Next: Module 9 - Project Presentation & Portfolio Submission →](./09-project-presentation-and-portfolio.md)
