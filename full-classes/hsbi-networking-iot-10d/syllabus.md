# Syllabus: Networking and IoT Solutions (Vernetzung und IoT-Lösungen)

> Important: This syllabus is a living document and will evolve throughout the semester. Minor updates may apply based on class progress, hardware availability, and student feedback.
>
> **Canonical source:** [IoTempire Teaching repository — HSBI/GT Networking and IoT Solutions](https://github.com/iotempire/iotempire-teaching/tree/main/full-classes/hsbi-networking-iot-10d)

> [!NOTE]
> **Every module begins with its learning goals.** Those goals are the agreement between you and the instructor: you earn a module's points by *demonstrating the goals* — in a short checkpoint conversation and through your portfolio — not by ticking off every task. The goals are fixed; the way you reach them is yours.

> [!NOTE]
> **This class is a draft in motion.** It is a first-time offering in WS 2026/27. In every module a ***DRAFT BOUNDARY*** marks the part that is not settled yet; it moves down as we approve content together. Expect this syllabus to keep changing, and bring your own deep dives and stretchers — your input can shape the class.

## Class Times and Locations

- Schedule, location, and room: Published in the official HSBI timetable and course LMS before teaching begins.
- Official announcements and course contact: Course LMS.
- Languages of Instruction: English and German.
- Course Materials: English.

## Instructors & Teaching Team (HSBI Gütersloh)

| Role | Name | Contact / Status |
|---|---|---|
| Main Instructor | Prof. Dr. Ulrich Norbisrath (Ulno) | [ulno.net](https://ulno.net) |
| Teaching Support | Fabian Tilman Schmid-Michels *(if available)* | To be confirmed |

> [!NOTE]
> **Course information:** Ulno is the primary instructor for this HSBI offering. The course LMS is the authoritative source for local dates, rooms, contact details, and announcements. An optional Discord space or chat may be offered as an additional community channel; students and interested people are always welcome to join the main IoTempire community Discord (link maintained in the [repository README](../../README.md#references--resources)).

<a id="language-communication--course-material"></a>
## Language, Communication & Course Material

This class is taught in **English and German**. The shared workbook, code, documentation, and technical exercises are in **English**, so the material stays reusable and consistent.

Ulno is fully bilingual. You are welcome to speak with the teaching team and collaborate with your peers in German, English, or a mixture of both. Notes, portfolio documentation, reports, and presentations may likewise be submitted in German, English, or mixed language. Ask whenever technical vocabulary or a task formulation needs clarification in either language. Write plainly and precisely rather than perfectly: clear technical communication matters far more than flawless grammar.

**Für deutschsprachige Studierende:** Diese Lehrveranstaltung findet auf Englisch und Deutsch statt. Das gemeinsame Workbook, der Code, die Dokumentation und die Übungen bleiben auf Englisch, damit sie einheitlich genutzt werden können. Ulno ist zweisprachig; Sie können mit dem Lehrteam und untereinander auf Deutsch, Englisch oder in einer Mischung aus beiden Sprachen sprechen und arbeiten. Notizen, Portfolio-Dokumentation und Präsentationen dürfen ebenfalls auf Deutsch, Englisch oder gemischt verfasst werden. Fragen Sie jederzeit nach, wenn Fachbegriffe oder Aufgabenstellungen geklärt werden sollen.

## Course Description & Philosophy

### Networking and IoT Solutions — Moving Beyond the Rigid 7-Layer OSI Model

> **One question runs through the whole course:** *How do I connect devices that do not share a network, a provider, or a trust domain — and keep the system working when a link dies?*

In classical computer science education, networking is often introduced through the 7-layer ISO/OSI reference model and abstract calculations of packet headers and Hamming codes. While the OSI model remains a useful historical dictionary and conceptual reference, modern Internet of Things (IoT) systems demand an engineering-first, practical approach centered on TCP/IP, overlay networks, and distributed integration.

Modern IoT is not merely "an Arduino connected to Wi-Fi." It is a heterogeneous computing continuum spanning:

- **Low-power edge nodes:** M5Stack microcontrollers (ESP32-based) communicating locally via Wi-Fi or connectionless ESP-NOW.
- **Edge gateways and local routers:** OpenWrt travel routers (one router per Task Pod, 2–3 students) hosting local services, managing subnets, performing NAT, and routing traffic.
- **Overlay networks:** Nebula providing secure, zero-friction remote access across campus firewalls and home networks without complex port forwarding, plus a Node-RED/MQTT service path through the overlay. Yggdrasil moves to a later class; B.A.T.M.A.N. (batman-adv) is an optional showcase.
- **Application messaging & integration:** MQTT as the central decoupling broker, complemented by visual integration via Node-RED and programmatic event flows in Python (`paho-mqtt`) on your own machine or MicroPython on the router.
- **Industrial interoperability (overview):** How legacy field buses (Modbus, RS-485) and industrial standards (OPC-UA, real-time Ethernet) would bridge into an open IoT fabric — taught mostly conceptually, since industrial hardware is usually unavailable in the lab.
- **Fleet orchestration:** Declarative configuration, inventory, and Over-The-Air (OTA) deployment across dozens of devices, with a documented tool of your choice - IoTempower is the class demo, and ESPHome, Tasmota, or a small OTA script are equally valid.

In this course, you will do less raw microcontroller breadboard wiring (which is emphasized in *Microcontroller Programming* and *Sensorik & Aktorik*) and significantly more networking, system integration, edge routing, and fleet deployment.

### How We Teach — Challenge- and Project-Based, In Person, and Always in Flux

This course is deliberately taught as Challenge-Based and Project-Based Learning (CBL/PBL): you learn by investigating an authentic challenge and building a real solution, not by reproducing a lecture. We begin from stories — a real problem that matters to you and the people it touches — because you learn best what connects to something meaningful for your own life, studies, or community. Your instructors genuinely care that you find that connection.

It also matters that we do this in person, together. A university class is at its best where we actually meet, and you will learn a great deal from direct interaction with your peers: explaining, questioning, debugging, and demoing to one another, while the instructor learns alongside you.

**Optional studio ritual — the harvest.** If you and your pod want to try it, take five minutes at the break and again at the end to collect the curious bits you noticed while working — a route that looked wrong, an ARP entry that surprised you, an unexpected retransmission, a topic hierarchy that felt off, a firmware or OTA bug, a dashboard annoyance — and swap lists. Nobody explains anything; *"I collected these — which did you find?"* is the whole conversation, and "I don't know what this does" is a perfectly good entry. It is ungraded and entirely optional: if it does not fit the room or the day, skip it. Groups that try it usually find that the odd bits get a second look while they are still cheap to ask about, and that the next session can open with two of the questions they actually have. The full ritual lives in [Module 1](./modules/01-foundations-and-masterclass.md#harvest).

And this class is always in flux — that is a feature, not a bug. No course is ever finished: every offering is adjusted while it runs, and each class teaches us as much as it teaches you. Expect the plan, the tasks, and even this syllabus to move as we discover together what works best; your questions, ideas, and feedback are part of the design.

> Want to read more? Challenge-Based Learning — [en.wikipedia.org/wiki/Challenge-based_learning](https://en.wikipedia.org/wiki/Challenge-based_learning) · Project-Based Learning — [pblworks.org/what-is-pbl](https://www.pblworks.org/what-is-pbl) · Why active, interactive learning beats passive lectures — [Harvard Gazette, 2019](https://news.harvard.edu/gazette/story/2019/09/study-shows-that-students-learn-more-when-taking-part-in-classrooms-that-employ-active-learning-strategies)

## Learning Objectives

By the end of this course, you will be able to:

1. **Apply TCP/IP and network fundamentals:** Configure and debug IPv4 addressing, CIDR subnetting, DHCP, DNS, NAT, and basic IPv6 in real IoT edge topologies.
2. **Critically assess network models:** Use the ISO/OSI model as an architectural reference while recognizing its real-world limitations in IoT (referencing RFC 3439 *"Layering Considered Harmful"* and RFC 1958).
3. **Deploy edge gateways & routers:** Configure OpenWrt routers via CLI and LuCI; capture traffic at the choke point with `tcpdump` and read the dump with Wireshark, `tshark`, or as text.
4. **Build overlay networks:** Deploy Nebula peer-to-peer tunnels from a per-device **bundle** (on an OpenWrt router by default, or a laptop where you have admin rights), reach a Node-RED service and move MQTT through the overlay, and explain the certificate, key, CA, lighthouse, and firewall policy. Yggdrasil moves to a later class; B.A.T.M.A.N. is an optional showcase.
5. **Architect publish/subscribe systems:** Design robust topic structures and message flows with MQTT (QoS levels, Retain, Last Will and Testament, TLS), and compare MQTT with CoAP and HTTP for constrained links.
6. **Understand multi-protocol integration:** Explain how sensor nodes, actuators, and industrial protocols (OPC-UA, Modbus, RS-485) fit together, map fieldbuses onto the ISO/OSI layers, compare bus technologies for a given use case, and — if hardware or a simulator is available — *(optionally)* bridge them using Node-RED and Python.
7. **Leverage local wireless standards:** Evaluate trade-offs between Wi-Fi, BLE, LoRaWAN, and connectionless ESP-NOW for latency, range, power, and payload constraints.
8. **Manage IoT fleets declaratively:** Manage, configure, and update multiple nodes over-the-air with at least one documented tool (for example IoTempower, ESPHome, Tasmota, or a small OTA script), and explain identity, desired versus observed state, rollback, and drift.
9. **Engineer a resilient IoT network:** Design, build, troubleshoot, and document a complete multi-node IoT solution with automated failover and verifiable engineering metrics.

## Course Load & Credits

- Format: **11 dates / 48 school hours** (45-minute units, **≈ 36 clock hours**), one module per teaching date. Most dates are two 90-minute slots = 4 school hours; Mon 2026-12-14 is P + BS + BS = 8 school hours, and the single P dates (Dec 15, 21, 22) are one 180-minute slot = 4 school hours.
- Target Audience: Bachelor students in *Digitale Technologien* and *Software Engineering* (3rd semester, Campus Gütersloh).
- Module Number: 3264 (*Vernetzung und IoT-Lösungen*), 5 ECTS.
- Total Workload: 150 hours.
  - In-person lab and seminar contact: 48 school hours.
  - Independent preparation and pre-study (Module 0): the compulsory core is a few hours; the syllabus allocates room for deeper preparation.
  - Guided self-study, portfolio documentation, and final project: the remaining balance.

> [!NOTE]
> **Why “school hours” — and why it looks confusing.** A *school hour* is 45 minutes. The module handbook counts contact time in these units: **48 school hours = 36 clock hours**. That is why a “90-minute” session is **two** school hours, a 180-minute slot is **four**, and Dec 14 with its three slots is **eight**. The distinction is mainly a planning and AI trap; in the room, students simply see normal 90-minute sessions.
>
> **Ü, BS, and P are administrative labels, not different teaching modes.** Übung, betreutes Selbststudium, and Praktikum are all run as hands-on studio time with at least one instructor present and almost no lecture. That is deliberate: it lets us teach in a modern, challenge-based way while staying compatible with the traditional module handbook and Prüfungsordnung. The labels satisfy the old arithmetic; the room uses the same active format in every slot.
>
> **Where the 150 hours come from.** The module handbook specifies 150 h (5 ECTS): 48 school hours of contact plus portfolio work, network experiments, and the final project. The total contact time is what the handbook fixes; the timetable below is the concrete delivery.

### Prerequisites & Relationship to Other Modules

- **Formal:** none beyond course registration.
- **Content:** basic computer literacy and comfort with a terminal help; ability to work with Git, a shell, and a markup language is expected, as in the other IoT courses. Basic Python is useful for the integration labs and is scaffolded in Module 4.
- **Relationship to other modules:** *Vernetzung und IoT-Lösungen* is a 3rd-semester module. It pairs naturally with *Microcontroller Programming* and *Sensorik & Aktorik*: those courses produce the edge devices and measurements; this course connects them into a system. There is no required prior course.

<a id="assessment-hausarbeit-20-points"></a>
## Assessment: Hausarbeit — Technical Engineering Report (20 Points)

Assessment is a **Hausarbeit** (*Term Paper / Technical Engineering Report*). You build and maintain one personal **GitHub portfolio**, documenting your laboratory work, measurements, and reflections there. For submission, you package that portfolio as a formal **technical engineering report**: a synthesized overview in continuous text, architecture decisions, and a **learning-goal argumentation** that connects each goal to its evidence, with challenge logs, code, schematics, captures, and measurements included as detailed appendices. In the final session you give a short presentation of the last section of that report. The formal form is fixed by the module handbook; where the handbook version constrains the mix, the instructor announces the binding variant in the LMS.

The small tasks in each module are how you **produce evidence for that module's learning goals**. The **reflections** document the learning journey — what worked, what did not, and how your thinking changed. The **learning-goal argumentation** is the analytical bridge: for each goal, it states the claim and shows which evidence supports it. Short **checkpoints** give you feedback on whether that argument is complete and convincing before submission. Checkpoints are **not separate examinations** — the graded artefact is the technical report. Submit the complete report through the LMS by the announced deadline; the final session is the project presentation.

> [!NOTE]
> **Three different things, kept separate.** The **evidence** is what you built, configured, captured, or measured. The **reflection** is the journey: what worked, what broke, and how your mental model changed. The **learning-goal argumentation** is the reasoned claim that the evidence demonstrates the goal. The report needs all three — but they are not the same text.

> [!IMPORTANT]
> **Module 0 and Modules 1–7 are worth 11 of the 20 points.** You earn them through the portfolio evidence that proves the modules' learning goals — not by completing every task. Module 0 is normally completed before Day 1; in a cohort that needs more setup time, it can be run as the first in-class module instead (same 1 point, same evidence).

### Points Breakdown

| Component | Points | Details |
|---|---|---|
| Module 0 + Modules 1–7 — core technologies and lab challenges | 11 points | Portfolio repository setup, the technical labs, configuration, captures, code, measurements, and functional artifacts that prove each module's learning goals. Module 0 is normally completed before Day 1; in a cohort that needs more setup time it can run as the first in-class module (same 1 point, same evidence). |
| Individual reflection and engineering decision log | 4 points | One logbook entry for each teaching block (Days 1–3, 4–6, 7–8, 9–10): what you tried, what broke, how your mental model shifted, how you verified AI suggestions, and a short self-assessment of your learning progress. Included in the report. |
| Final project | 5 points | 25% of the report. A multi-node, multi-protocol IoT network in the final report section, with a failover test and a short project presentation of that section. Built in a **Project Team** of 4–6. |
| **Total** | **20 points** | Pass at **14 / 20** (~70%); the [grade scale](#grade-scale) explains what that means. |

> [!IMPORTANT]
> **There are no additional point categories outside the fixed 20-point scale.**

### Excellence Stretcher

All deliverables are evaluated on the fixed 20-point scale. If you are tracking below mastery in a core competence area, contact the instructor **before the final deadline** to agree an **Excellence Stretcher**: an advanced challenge or deep-dive task that lets you demonstrate full mastery of the targeted learning objective, or a documented didactic contribution such as outstanding peer teaching, teaching material, or a tool that improves the class. An approved Stretcher is assessed against the same learning goals and counts within the 20-point scale; it never raises the maximum above 20.

<a id="how-module-points-are-earned-portfolio-evidence-and-checkpoints"></a>
### How module points are earned: portfolio evidence and feedback checkpoints

You do not submit and grade every task. You earn a module's points through the **portfolio evidence** that proves its learning goals. A short **feedback checkpoint** — **10–12 minutes, including questions** — tells you whether that evidence is convincing before the report is submitted. Checkpoints are done **with your Task Pod, in person**, and cover a few modules at a time:

- **Checkpoint 1 — start of the Nov 27 date (Modules 1–3).** For a larger cohort this runs as a **30-minute 2-pod practice round**: two pods pair up; each pod walks the other through its portfolio evidence, and the other pod gives free-style feedback and questions checking how well the goals were proven. The instructor joins the feedback and notes where the report still needs work. In a small cohort, use the same slot for individual pod checkpoints.
- **Checkpoint 2 - Dec 14, after the Module 7 fleet and device session, at the start of the first BS slot (Modules 4–7). The project kickoff follows the checkpoint; the build starts as soon as the kickoff finishes, or on Dec 15.**

Dates and slots are confirmed through the LMS. The goals of the project studio are demonstrated in the final project section and its presentation.

**Task Pods, and how checkpoints scale.** We work in **Task Pods** — small crews of **two or three** (three by default for a large cohort, roughly >40 students; a few **two-person pods** are welcome precisely because they reduce the instructor's checkpoint load; a fourth podmate is only by arrangement). The point is *small*, not rigid.

> **Why “Task Pod”?** In container orchestration (Kubernetes), a **pod** is the *smallest deployable unit* — one or a few tightly-coupled containers that are scheduled, run, and retired together. A **Task Pod** is the same idea for people: your tight little crew of two or three that owns one task end-to-end. Your **Project Team** is the larger unit — the alliance of two pods that ships the whole system.

**These Task Pods are for the labs and checkpoints; the final project merges two pods into a Project Team of 4–6** (see [Final Project Requirements](#final-project-requirements-5-points)).

In a checkpoint, you:

1. **Show your evidence** — portfolio entries, network diagrams, configuration files, packet captures, code, measurements, and reflections for the modules being checked.
2. **Prove the learning goals** — the goals listed at the top of each module. Walk the instructor through how your work shows you reached them, and answer questions about them (expect to read a routing table, explain a capture, or debug a topic live).

**Because assessment targets the learning goals — not task completion — the tasks are negotiable.** You are free to skip tasks, fail at tasks, or add your own, and for tasks below a module's draft boundary to **modify or replace them entirely, as long as you reach the same learning goals**. An honest, documented failure counts as exploration, not as a loss, and a convincing demonstration of deep understanding or analysis is rewarded generously.

Practical notes:

- Bring your portfolio (and your laptop with the router, broker, or capture open) to the checkpoint.
- Expect to explain a routing choice, justify a topic hierarchy, or interpret a packet capture live.
- For a 2-pod practice round, bring your portfolio ready to present, and expect to give — and take — free-style feedback.
- If you **cannot attend in person**, talk to the instructor early and submit a **7–10 minute video** plus a **3–5 page explained excerpt** from your portfolio for review. You get less feedback than in an in-person checkpoint; a missed in-person checkpoint without such a submission is handled like a missed deadline.

### Task tiers: ★ Core and ◇ Stretcher

Tasks are marked **★ Core** or **◇ Stretcher**. A **★ Core** task is one we consider *core* to the module — the straightforward way to reach its learning goals. It is not a hard requirement, but note the asymmetry: for an ordinary task you can argue “this was not needed to reach the goals” and we will usually accept it; for a **★ Core** task that argument is harder, so skipping one means convincing us you reached the same goals another way. A **◇ Stretcher** is optional — an extension, a deeper dive, or additional practice, and the natural trim point when time is short. **Have a better task idea?** Propose it; if it reaches the same learning goal, we can swap it into the module — student-designed tasks are explicitly welcome.

### Reflection format

For each teaching block, write one logbook entry in `Reflections/refNN.md`, using the [reflection template](https://github.com/iotempire/iot-portfolio-template/blob/main/Reflections/TEMPLATE.md). The template includes the **AI-verification** question. The log is an **engineering decision log**: what you tried, what broke, how your mental model shifted, how you verified AI suggestions, and a short self-assessment of your learning progress.

**When to write it:** reserve about **10 minutes after the meeting** — right after class, in the evening, or first thing next morning. It does **not** need to happen inside the class session. Writing a little later, in a different associative state, often helps the learning settle.

### Grade Scale

| Points (0–20) | German Grade | Status |
|---|---|---|
| 0–13 | Nicht bestanden (5.0) | Fail |
| 14 | Ausreichend (4.0) | Passed |
| 15 | Befriedigend (3.0) | Satisfactory |
| 16 | Gut (2.3) | Good |
| 17 | Gut (2.0) | Good |
| 18 | Gut (1.7) | Good |
| 19 | Sehr gut (1.3) | Very Good |
| 20 | Sehr gut (1.0) | Very Good |

> [!NOTE]
> **How to read the grade scale.** The table is an orientation for feedback and self-assessment, not a mechanical conversion of task results. The **Hausarbeit is assessed as a whole** against the learning goals: individual tasks produce evidence, not separate grades, and a report that demonstrates the goals convincingly can earn a good grade regardless of how many prescribed steps it completed.
>
> **Why 14/20?** It looks like a high pass mark — around 70% — and students often ask about it. It is the level at which the report convincingly demonstrates the learning goals rather than merely completing steps. Experience in this class is that steady collaboration, serious experimentation, and critical reflection usually translate into very good results; the threshold is not there to make passing hard.
>
> **The 2.7 case.** A 2.7 is not a table row. The instructor may award it for an overall 3.0 performance with an exceptionally well-shaped portfolio — strong evidence, honest reflection, and a coherent argument, even if one area is thinner.

## Tools & Environment

| Layer | Tool | Notes |
|---|---|---|
| Editor | **VS Code** or **Zed** | Use the **integrated terminal** and the Git UI; keep the workbook open beside your terminal. |
| Terminal | **bash** (Git Bash on Windows) | The labs use heredocs, pipes, and `<` redirects; Git Bash ships with Git for Windows. WSL is also fine. |
| Version control | **Git + GitHub** | Your portfolio is the evidence artifact. Create it from the template with the **[1-click link](https://github.com/new?template_name=iot-portfolio-template&template_owner=iotempire)** (not a fork), name it exactly `net-iot-hsbi-2026-portfolio`, and invite **`ulno`** as a collaborator. |
| Routing & capture | **OpenWrt + LuCI**, `tcpdump`, **Wireshark** or `tshark` on your laptop (optional), `iperf3` | One router per Task Pod (2–3 students). **Capture on the router**, then read the dump — the lab laptops have one Wi-Fi adapter and no monitor mode. |
| Overlay | **Nebula** (class bundles, [nebula-manager](https://github.com/iotempire/nebula-manager)) | The instructor prepares the class CA, one lighthouse, and one bundle per pod. Router path: static binary + four files. Router-as-gateway is the default; direct laptop joins are optional. Yggdrasil moves to a later class; B.A.T.M.A.N. is an optional showcase. |
| Messaging & integration | **Mosquitto**, **MQTT Explorer**, **Node-RED** on the Optiplex cluster (one container per pod) or your laptop, **never the router**; **Python 3** (`paho-mqtt`; optional `pymodbus`, `asyncua`), **MicroPython** on the router; **Chatto** on the cluster for the MQTT-versus-chat comparison | The router brokers; the Optiplex runs the flow. Node-RED and Chatto use the class login and are reachable only through the Nebula firewall policy. Python runs on your own machine — no install rights needed. |
| Python environment | **`uv`** | Pin Python and libraries with `uv`; commit `pyproject.toml` and `uv.lock`, never `.venv/`. Avoid bare `pip install` in the normal path. |
| Fleet | **IoTempower** (demo), **ESPHome**, **Tasmota**, or a small OTA script | Declarative node definition, inventory, and OTA deployment. The class demonstrates IoTempower; the project may use any documented tool. |
| AI co-pilots | **ChatGPT / Claude / DeepSeek / local models** | Used to *draft* and explain, never to decide. Verification is the graded skill. |

> [!NOTE]
> **Hands-on first, AI second.** You learn this subject by building networks, breaking links, and reading captures. Use AI to draft explanations, configuration, or hypotheses — but only after you have observed the system. Verify every generated command against a capture, a routing table, or a live test.

> [!NOTE]
> **Packet capture without monitor mode.** The lab laptops have a single Wi-Fi adapter (usually on Windows) and no monitor-mode support, so nobody is expected to sniff the air from their laptop. Captures are taken where the traffic must cross — `tcpdump` on the OpenWrt router, an ESP32 used as a transparent tap, or a dump provided by the instructor — and then read offline. Neither Wireshark nor a second adapter is required to succeed: `tcpdump -A`, `tshark`, and a provided `.pcap` are all acceptable evidence. (`tshark` is not an OpenWrt package; it runs on your laptop.) The recipes, including the USB-stick **extroot** that gives the routers room for Nebula and MicroPython, live in the resource bank: [capture recipes](./modules/Z-resources-bank.md#packet-capture-without-a-second-wifi-card) and [extroot](./modules/Z-resources-bank.md#extroot-on-the-pod-router).

> [!WARNING]
> **No secrets, captures with personal data, or binaries in Git.** Never commit credentials, private keys, `.venv/`, or packet captures containing personal traffic. Commit the configuration and the script that reproduces an experiment. The [resource bank](./modules/Z-resources-bank.md#git--github-primer-template-editor-markdown-conflicts) has the template workflow and the `.gitignore` guidance.

## Hardware Kit & Laboratory Equipment

Unlike pure microcontroller classes, our hardware focuses on modular, ready-to-network hardware and real routing infrastructure:

- **Edge routers (1 router per Task Pod, 2–3 students):**
  - Primarily the Cudy TR1200 flashed to pure upstream OpenWrt.
  - Partner and fallback models: GL.iNet GL-MT300N-V2 ("Mango") (used by colleagues in Tartu and Regensburg) and GL-AR300M ("Shadow") (to fill gaps).
  - All routers run upstream OpenWrt with LuCI, Mosquitto MQTT broker, `tcpdump`, and `iperf3`; optional `kmod-batman-adv` and mesh tools are available only for the instructor-led B.A.T.M.A.N. showcase.
  - **USB sticks and mini USB hubs (1 set per router, handed out at the first OpenWrt session).** The Cudy has 16 MB of flash and one USB 2.0 port; the stick becomes **extended root** for Nebula and optional MicroPython, and the hub lets the stick and a USB-tethered phone share the port. Setup: [extroot recipe](./modules/Z-resources-bank.md#extroot-on-the-pod-router).
- **Modular edge nodes (M5Stack ecosystem):**
  - M5StickC Plus / Plus2 and/or M5Atom Matrix / Lite / S3: ESP32-based devices with built-in displays, buttons, IMU, and Grove I²C/GPIO ports.
  - Eliminates fragile breadboard wiring so lab time is spent on protocols, integration, and packet flow.
- **Plug-and-play Grove sensors & actuators:**
  - Environmental sensors (temperature/humidity/pressure e.g., ENV IV / SHT30 / BMP280).
  - Actuators: RGB LEDs, buzzer, relays, servo/motor modules.
- **Cables & networking gear:**
  - USB-C data cables, Ethernet patch cables, USB power hubs.
  - Dedicated lab switches and access points for isolated subnet and optional showcase testing.
- **Overlay infrastructure (instructor side):**
  - One **Nebula lighthouse** with a stable address (small VPS or lab VM), run for the whole class.
  - One **class CA** on the instructor's machine and **one bundle per pod** (router certificate, plus laptop certificates for students with admin rights), handed out as croc codes or a download link. Bundles are credentials: they are not shared in the repository and are deleted after the session.
- **Service cluster (instructor side):**
  - Four instructor-provided **Optiplex** service hosts on the class Nebula, each running up to four rootless **Node-RED Podman containers**. One container per pod, one persistent volume per pod, one class login, reachable only through the Nebula firewall policy. The router remains the broker; Node-RED never runs on the router.
  - Yggdrasil is deferred to a later class; B.A.T.M.A.N. is an optional instructor showcase, not a dependency.

> [!WARNING]
> **Network hygiene.** You will configure DHCP servers, routing, and ad-hoc Wi-Fi networks. Never plug a rogue DHCP server into the campus network; always work inside the isolated lab router network. Disconnect power before rewiring, and never connect a 5 V or 12 V supply to a 3.3 V logic pin.

## Timetable — 48 School Hours

The table uses the real dates. A normal date is two 90-minute slots = **4 school hours**; Dec 14 is three slots = **8 school hours**. All slots are hands-on studio time; the [school-hour explanation](#course-load--credits) covers why Ü, BS, and P are administrative labels, not different teaching modes.

| Date | Slots | School hours | Work |
|---|:---:|---:|---|
| before 2026-11-06 | — | — | [Pre-Study](./pre-study.md): portfolio setup, network mental model, IP and MQTT exploration. |
| Fri 2026-11-06 | Ü + BS | 4 | [Module 1 — Foundations & Master Class](./modules/01-foundations-and-masterclass.md): class opening, IoT continuum, OSI vs. TCP/IP, Master Class integration, story pitch. |
| Fri 2026-11-13 | Ü + BS | 4 | [Module 2 — Local Networking & OpenWrt Gateways](./modules/02-local-networking-and-gateways.md): subnetting, DHCP/DNS/NAT, OpenWrt flash/extroot, pod LAN, Mosquitto, `tcpdump`. |
| Fri 2026-11-20 | Ü + BS | 4 | [Module 3 — Overlay Networks: Nebula & Remote MQTT](./modules/03-overlay-and-mesh-networks.md): bundle, cross-NAT proof, router gateway, Node-RED and MQTT through the overlay. |
| Fri 2026-11-27 | Ü + BS | 4 | **Checkpoint 1 at the start**, then [Module 4 — MQTT Deep Dive & Integration](./modules/04-mqtt-and-integration.md): topics, QoS, Retain, LWT, Node-RED, Python/MicroPython. |
| Fri 2026-12-04 | BS + BS | 4 | [Module 5 — Wireless Technologies & ESP-NOW](./modules/05-wireless-technologies-and-espnow.md): radio trade-offs, ESP-NOW, bridge to MQTT. |
| Fri 2026-12-11 | BS + BS | 4 | [Module 6 — Industrial Protocols & Edge Bridging](./modules/06-industrial-protocols-and-bridging.md) in both slots: simulated meter, bus map, Modbus video, bridge, and the optional EtherCAT capture. No kickoff today. |
| Mon 2026-12-14 | P + BS + BS | 8 | [Module 7 – IoT Frameworks: Demands, Devices, and the Quickstart](./modules/07-fleet-management-and-iotempower.md) in the 08:30–11:30 P slot: the class writes its own demands, then runs the IoTempower quickstart on one board per pod while the pod's other members try ESPHome, Tasmota or MicroPython; **Checkpoint 2 at the start of the first BS slot**, the comparison matrix after it, then the **[project kickoff](./modules/08-final-project-studio.md)** in the BS slots (aim for one BS slot, so the other is the first build). |
| Tue 2026-12-15 | P | 4 | [Module 8 — Final Project Studio](./modules/08-final-project-studio.md): build and integrate. |
| Fri 2026-12-18 | BS + BS | 4 | Project: harden, document, peer review. |
| Mon 2026-12-21 | P | 4 | Project: fault injection, rehearsal. |
| Tue 2026-12-22 | P | 4 | [Module 8 — Final Project Studio: Present and Submit](./modules/08-final-project-studio.md): linear project pitches (four teams per 90-minute block, 15 minutes plus 4-5 minutes of questions); teams set up early for an open fair while the room fills (opening fair + linear or double fair decided on the day); report hand-in, wrap-up. |
| **Total** | **20 slots** | **48** | **≈ 36 clock hours** |

> [!TIP]
> **Buffer and pacing:** the project block is Dec 14 (kickoff and first build after Module 7 and Checkpoint 2), Dec 15, Dec 18, and Dec 21. There is no long homework gap between these dates; plan the build for the room. Part of the block can absorb spill-over from earlier labs or become peer mentoring, but announce that use in the LMS.

> Indicative plan. The exact mapping may shift during the semester as we refine the class together; the learning objectives and the final project matter more than the exact date a topic lands on.

<a id="final-project-requirements-5-points"></a>
## Final Project Requirements (5 Points)

The final project is an end-to-end networked system built by **Project Teams of 4–6 students** — the project merges two Task Pods from Modules 1–7, so you keep your pod and gain one or two more. Project Teams form and pitch a stakeholder story during the **project kickoff at the end of Module 7 (Dec 14)**, then map their requirements onto the criteria below. The project is documented as the **final section of your technical engineering report**, and the last session presents that section.

### Must-Have System Criteria:

1. **Multi-node networked architecture:** At least 4 independent physical nodes (e.g., 2 M5Stack nodes, 1 OpenWrt router, 1 edge gateway/laptop server).
2. **Diverse network technologies:** Combine at least two distinct networking or communication layers (e.g., ESP-NOW local micro-network bridged to Wi-Fi/Ethernet; a Nebula overlay for remote access; or an optional B.A.T.M.A.N. showcase).
3. **Robust application messaging:** Well-structured MQTT topic hierarchy with explicit QoS, state retention, and Last Will and Testament for offline detection.
4. **System integration layer:** Automated event routing, data processing, and user interface implemented via Node-RED and/or custom Python (`paho-mqtt`) on your own machine.
5. **External or industrial interoperability (choose one):** A functional bridge to an external service/API (for example an HTTP/JSON API or public data source); or, if hardware or a simulator is available, to an industrial protocol such as Modbus or OPC-UA.
6. **Declarative fleet / OTA deployment:** At least part of the node fleet configured declaratively and updated over the air with a documented tool (for example IoTempower, ESPHome, Tasmota, or a small OTA script), with the configuration, the update, and the post-reboot proof.
7. **Resilience & fault tolerance:** The system must demonstrate graceful recovery when a network link drops or a node restarts (tested during the presentation).

### Assessment Criteria:

- **System functionality, resilience & documentation (3 points):** Meets the must-haves, handles disconnections cleanly, shows valid packet flows, and documents the result with a clear network topology diagram, routing explanation, packet-capture/throughput/latency measurements, a concise project section in the technical engineering report, and clean Git history.
- **Project presentation & discussion (2 points):** A **15-minute** Project Team pitch per round plus **4-5 minutes of questions**, in three short parts: play the problem with one named user and a moment where something does not work (you will solve now) (about 2 minutes), play 2-3 story-based success cases showing the built product in action including the injected fault (about 6 minutes), and architecture and internal tech in one diagram plus problems and what you would change plus team member tasks (about 7 minutes). Linear run of all teams; four teams per 90-minute block.

> **A recorded video is optional.** A full presentation video is allowed. If the live presentation went well, a short group artefact is enough - for example a small clip cut from the final-day recording showing the hardware implementation in action. Submit the full recording if a live demo failed or you want to improve the presentation. When part of the system lives outside the room, show photos or mock the missing sensor. The main artefact is the technical engineering report (Hausarbeit); the portfolio can be submitted alongside it.

#### Detailed rubric

| Criterion | Points | Excellent (full) | Sufficient (partial) | Weak / missing |
|---|---:|---|---|---|
| **System functionality, resilience & documentation** | 3.0 | Fulfills all must-haves: 4+ nodes, 2+ network layers, MQTT pub/sub, integration engine (Node-RED/Python), and a documented OTA path; graceful recovery under fault injection; clear network diagram, IP/topic documentation, packet captures, latency/overhead/recovery measurements, concise report, and clean Git history. | Meets most must-haves or documentation present and mostly complete; one or two gaps (e.g. weak resilience evidence, thin measurements). | Server/hand-built topology without a reproducible setup, no measured resilience, missing integration or documentation, missing diagram, report over/under length, or no measurements. |
| **Project presentation & discussion** | 2.0 | End-to-end live demo runs; each member explains their architecture and protocol trade-offs fluently; handles an injected fault. | Demo runs but is partly slide-based, or the discussion is uneven across members. | Demo fails without explanation, or members cannot explain their parts. |

See the full [project presentation and portfolio specification](./modules/08-final-project-studio.md#pitch) for the presentation script and portfolio evidence checklist.

## Portfolio & Documentation Standards

All assessments are based on your personal GitHub Portfolio, created in **one click** from the [iot-portfolio-template](https://github.com/new?template_name=iot-portfolio-template&template_owner=iotempire) (not a fork) and shared with the instructor (`ulno`, role *Write*); the [Git & GitHub primer](./modules/Z-resources-bank.md#git--github-primer-template-editor-markdown-conflicts) covers the template workflow, your editor, Markdown, and resolving conflicts.

For submission, package the portfolio as the **technical engineering report** described in the assessment section: a continuous-text overview and architecture decisions, with challenge logs, code, schematics, captures, and measurements as detailed appendices.

Each module lists **suggested portfolio evidence** — suggestions, not a checklist. You may prove the same learning goals another way; if you do, say so in the module entry.

- Maintain a clean Git log with descriptive commit messages.
- For each module, include:
  - Configuration files (OpenWrt network configs, Node-RED flows `.json`, Python scripts, IoTempower `setup.cpp` or node definitions).
  - Network diagrams showing physical links, subnets, overlay addresses, and data flows.
  - Screenshots of dashboards, packet captures (Wireshark, `tshark`, or `tcpdump -A`), and terminal routing outputs (`ip route`, `traceroute`, `batctl`).
  - Measurement evidence: ping/RTT, throughput, latency, packet loss, or recovery time.
  - Reflection logbook entries in `Reflections/`, using the template.
- Where you did not work entirely alone, **link your pod mates and your sources**.
- In hardware and networking, documented failure is rewarded: showing how you identified a broken route or a misconfigured subnet using `tcpdump` is worth more than a superficial "it worked" report.

## Classroom Policies & Success Strategies

1. **Active participation:** Labs require hands-on physical collaboration with routers and hardware. Bring your laptop (Linux, macOS, or Windows with WSL2/Git Bash).
2. **Network hygiene:** You will be configuring DHCP servers, routing protocols, and ad-hoc Wi-Fi networks. Never plug rogue DHCP servers into the campus network infrastructure; always work within our isolated lab router networks.
3. **Collaborate within your pod:** Debugging packet flow is twice as fast when one student monitors the sender and the other runs `tcpdump` on the receiver. Split tasks, audit each other, and change roles often.
4. **Measurement mindset:** A resilience claim without a recovery time, a packet capture, or a throughput number is an opinion. Write down *what* you measured, *with what*, and *under what conditions*.
5. **AI with responsibility:** Use AI co-pilots enthusiastically — and verify relentlessly. You are accountable for every configuration and every line you ship, whether you or a model wrote it.
6. **Open-source mindset:** Share discoveries and help other pods (and, later, other Project Teams). Accepted pull requests to IoTempower, this course repository, or open-source tools can be proposed as an **Excellence Stretcher**.

## Contacts & Support

- Primary Communication Channel: Course LMS. Check regularly for updates and announcements.
- Main Instructor: Prof. Dr. Ulrich Norbisrath (Ulno) — [ulno.net](https://ulno.net/)
- IoTempire Community: [iotempire.net](https://iotempire.net/)
- IoTempower Framework: [https://iotempower.us](https://iotempower.us) / [GitHub](https://github.com/iotempire/iotempower)
