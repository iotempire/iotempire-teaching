# Instructor Notes — Architecture Decisions (Networking and IoT Solutions)

> **What this document is.** The design memory of the 10-day class. It records
> *why* the course has this shape, *what we tried and rejected*, and *what a new
> instructor or an agent needs to know to rebuild it*. It is written for the
> people who teach and maintain the class, not for students looking for the
> schedule.
>
> **What it is not.** It is not the syllabus, not the module content, not the
> operations checklist, and not a changelog. The binding assessment rules —
> points, checkpoints, grade scale — live **only** in the [syllabus](../syllabus.md);
> the operational view is in [Assessment & operations](./00-assessment-and-operations.md).
> The teaching material lives in the [modules](../modules/00-index.md). If this
> page and those disagree, those win.
>
> **Status.** First version, 2026-11-10. Reconstructed from the Git history, the
> current module files, and the instructor's decisions during the first offering.
> It will be incomplete or wrong in places: correct the record rather than replace
> it, and keep the old reasoning visible.

[← Course workbook](../README.md) · [Syllabus](../syllabus.md) · [Module index](../modules/00-index.md) · [All instructor notes](./README.md)

## How to use this log

Each record has the same shape:

**Context** (the forces) → **Decision** (what we do) → **Consequences** (what it
costs) → **Alternatives rejected** (what we did not do) → **Evidence** (where it
lives) → **Revisit if** (the trigger that would change the decision).

The status vocabulary is deliberately small:

| Status | Meaning |
|---|---|
| **accepted** | In force, encoded in the current files. Change it only with a new record. |
| **provisional** | In force for this offering, expected to move after the first run. |
| **open** | Not decided; recorded in §4 so it does not get decided by accident. |
| **rejected** | Considered and declined; kept in §3 so it does not come back disguised as a new idea. |

**What belongs here.** Forces that constrain future material; a decision and what it costs; alternatives that looked plausible; the trigger that would reverse the decision; links to the artefact. **What does not.** Task steps (they belong in a module), point values and checkpoints (syllabus), operational checklists (`00-assessment-and-operations.md`), troubleshooting recipes (resource bank), routine edits (the Git log). If a sentence would fit better in one of those, it is in the wrong document.

**For an agent.** Read §1 and the decision index, then only the records that touch
your task. Operational rules — commits, edit tools, privacy, language, vocabulary, and
validation — live in the repository [`AGENTS.md`](../../../AGENTS.md); this log records the
class-specific decisions and their rationale. Do not re-introduce a rejected alternative
because it looks simpler in isolation; the reasons are in §3. Do not move assessment text
out of the syllabus. Do not add time estimates, points, tiers or a "reflection logbook" to
a module. When you change a decision, update its record and status; do not silently rewrite
history.

**Maintenance rule.** A decision log that is only written once is a museum. Add a
record when a choice constrains future material, when you reject a plausible
alternative, or when a first-offering improvisation becomes the pattern. Keep
records short; link to the artefact instead of pasting it.

### Decision index

| ID | Decision | Status | Encoded in |
|---|---|---|---|
| [D1](#d1) | The module handbook is the constraint; the didactics are ours | accepted | syllabus, Appendix A |
| [D2](#d2) | Practice is the spine; OSI is the reference dictionary | accepted | Modules 1, 2, 4, 6 |
| [D3](#d3) | Learning goals are the contract; tasks are negotiable | accepted | every module, syllabus |
| [D4](#d4) | Assessment is a portfolio-to-report pipeline | accepted | syllabus, `00-assessment-and-operations.md` |
| [D5](#d5) | Stories carry the why; the canon keeps them consistent | accepted | modules, resource bank `#story-canon` |
| [D6](#d6) | Studio rhythm: challenge → practice → theory on demand → discussion | accepted | Modules 2–7; Module 1 remains the exception |
| [D7](#d7) | Capture at the choke point; analyze offline | accepted | Module 1 Task 8, Module 2 Round 5 |
| [D8](#d8) | One router per pod, factory to gateway; extroot is the escape hatch | accepted | Module 2, syllabus hardware |
| [D9](#d9) | Uplinks are plural; the LAN is the constant | provisional | Module 2 Round 3/7 |
| [D10](#d10) | Local broker first; overlay after the LAN works | accepted | Modules 2–3 |
| [D11](#d11) | Node-RED runs on the Optiplex cluster or a laptop, never on the router | accepted | Modules 1, 3, 4; Optiplex cluster |
| [D12](#d12) | Fieldbuses are compressed into one short module | provisional | Module 6 |
| [D13](#d13) | Each document has exactly one job | accepted | whole class folder |
| [D14](#d14) | The class is a draft in motion, with a visible boundary | provisional | every module |
| [D15](#d15) | The class must survive leaving the room | accepted | Module 2 Round 8, Module 3 |
| [D16](#d16) | English material, bilingual delivery | accepted | syllabus language section |
| [D17](#d17) | Sequence the semester: databases → sensors/actuators → networking | accepted | syllabus prerequisites, sibling classes |
| [D18](#d18) | Commits are instructor-only; agents never commit | accepted | every file; this log |
| [D19](#d19) | One vocabulary: Task, Subtask, Evidence | accepted | Module 3 pilot; later modules when touched |
| [D20](#d20) | Timetable in school hours; every slot is studio time | accepted | syllabus, roadmap, modules |
| [D21](#d21) | Overlay authorization: one group per pod, role ranges, one written-down relaxation | accepted | Module 3, [`nebula-session.md`](./nebula-session.md), CA workspace |
| [D22](#d22) | One wide overlay prefix; sub-ranges are labels | accepted | CA workspace, [`nebula-session.md`](./nebula-session.md) |
| [D23](#d23) | A pod router accepts everything from its own pod | accepted | Module 3, CA policy packs |
| [D24](#d24) | IoTknit retired; Python on the students' machines; Chatto for the chat comparison | accepted | Module 4, [`chatto-session.md`](./chatto-session.md) |
| [D25](#d25) | The chat is served over self-signed TLS inside the overlay; a public name is the upgrade path | accepted | [`chatto-session.md`](./chatto-session.md), Module 4 |
| [D26](#d26) | Tasks state the goal and the question, not the keystrokes; the day may be experimental | accepted | Module 4; the template for Modules 5–9 |
| [D27](#d27) | One verified primary source per task; the study lives in an appendix | accepted | Modules 5–9 |
| [D28](#d28) | The class says it is an experiment; the blackboard questions live in the instructor note | accepted | Module 5, [`ask-the-prof.md`](./ask-the-prof.md) |
| [D29](#d29) | IoTempower is one framework, not the curriculum; sustainability is a mention (reuse, not procurement) | accepted | Module 7, Appendix A |
| [D30](#d30) | Screen the LoRa videos in class; the link budget is the exercise | accepted | Module 5, first move |
| [D31](#d31) | Module 5 ships the code; students flash and change constants | accepted | Module 5, [`modules/module5-lab/`](../modules/module5-lab/README.md) |
| [D32](#d32) | Fleet capability is assessed tool-agnostically; IoTempower is demonstrated, not required | accepted | Module 7, syllabus, resource bank |
| [D33](#d33) | The project kickoff follows Module 7, not Module 6 | accepted | Syllabus, Modules 6–8, 00-index |
| [D34](#d34) | Module 6 opens with a role jigsaw; every video carries notes and two questions | accepted | Module 6, resource bank |
| [D35](#d35) | Overlay paths are measured, not assumed; no class demo depends on a direct link between two same-NAT clients | accepted | Module 3, [`nebula-path-notes.md`](./nebula-path-notes.md) |
| [D36](#d36) | Module 7 is a framework session: demands, quickstart in parallel, matrix, gap list; the device studio moves to a coding session | accepted | Module 7, [`module7-session.md`](./module7-session.md) |
| [D37](#d37) | The final-day pitch is a three-part story-driven linear run; the fair format (opening fair + linear or double fair) stays open until the day; a full video is allowed, with a small group artefact after a good live pitch | accepted | Module 8, syllabus, resource bank |

## 1. Provenance — how this class came to be

### 1.1 Two lineages, one class

The class is a merge of two very different teaching traditions. Neither source
fits the 10-day HSBI format unchanged, and that mismatch is the reason most
decisions below exist.

| Lineage | Where it lives | What it contributed | What it could not provide |
|---|---|---|---|
| **Tartu IoT introduction** (15–16 weeks) | [`full-classes/unitartu-IoT-intro-15d/`](../../unitartu-IoT-intro-15d/README.md) | The practical thread: modules, portfolio, storytelling, M5Stack/IoTempower, final project, "tasks are a path, not a checklist" | Networking depth; OSI/fieldbus vocabulary; the HSBI examination form |
| **HSBI legacy lecture** *Vernetzung und IoT-Lösungen* | Local `class-design/ingest-dest/Vernetzung-IoT/` workspace (not tracked here) | The module handbook: OSI layers, interfaces, fieldbuses, wireless principles, application protocols; the Hausarbeit form | Student hardware, labs, overlays, anything hands-on |
| **The 10-day HSBI format** | This folder | Compression to one module per day, a lab per day, a project arc, a cohort that splits after class | — (this is the new constraint) |

The merge happened in the open. The first 10-day draft (commit `899e761`,
2026-08-28) already had the practical modules — MQTT, wireless, routing,
industrial protocols, power/latency, final-project rehearsal — but ordered them
MQTT-first and treated routing as one topic among many. The current order puts the
edge router on Day 2, because everything else depends on a network the students
own.

### 1.2 Timeline

Dates are commit dates. The row is what changed in the course design, not every
edit.

| Date | Commit / event | What happened | Why it matters |
|---|---|---|---|
| 2025-01-27 | `433f532`, `e597e78` | Repository re-initialized without binary blobs | The base for everything below. |
| 2026-05-15 | `8470580` | Google workbook exported; split into `full-classes/hsbi/` and `full-classes/unitartu/` | The Tartu course becomes the practical ancestor; the HSBI copy starts as a duplicate. |
| 2026-05-21 | `f9a1d72` | `workbook.orig.md` kept | The original export stays available for provenance. |
| 2026-05-23 – 05-29 | `a846b44` … `12d3d43` | HSBI copy adapted: order in Module 6, instructor notes, first localization | The first attempts to make the Tartu material fit HSBI. |
| 2026-08-28 | `899e761` | First `hsbi-networking-iot-10d` workbook, seven modules, syllabus | **The merge point.** Practical thread + handbook vocabulary, still MQTT-first. |
| 2026-09-03 | `57dc4f9` | Workbooks → `README.md`; modules restructured | One entry point per class; module files become chapters. |
| 2026-09-17 | `3bfec09` | Sensors & Actuators class added; LMS PDF export | The style starts traveling across sibling classes. |
| 2026-09-23 | `b6f9d96` | DRAFT BOUNDARY introduced | "The class is in flux" becomes visible instead of implicit. |
| 2026-09-24 | `4f9579c` | Shared "How we teach" section in all syllabi | The didactic model becomes a family statement. |
| 2026-09-25 | `eb4af8d` | Router sourcing notes; packet-journey clarifications | Hardware constraints enter the material. |
| 2026-10-01 | `03cd14c` | Databases class, first draft | The third sibling; the style is refined further. |
| 2026-10-20 | `b5c510d`, `d4fcb7b` | Structural dedup, ILIAS removed, reflection handling, module folder names; assessment storytelling standardized | The "one job per document" rule becomes real. |
| 2026-11-02 | `59d367d` | Learning-goal argumentation clarified in the syllabus | Assessment moves from "tasks" to "evidence for goals". |
| 2026-11-03 | `2dee0f7`, `e7de39e`, `85ad6b5`, `4f0ebbc`, `873e4ab` | Topic organization + Module 1 slides; router-side capture; Nebula bundles; shared study log; assessment & operations notes | The operating model of the current offering. |
| 2026-11-10 | `7017adb`, `f52a5fb`, `82c4704` | Module 2 rewritten as factory-to-gateway; Nebula/Node-RED/SSH clarifications | The edge router becomes the spine of Day 2. |
| 2026-11-10 | this file (uncommitted) | Decision log reconstructed | The design memory is written down before it is lost. |

### 1.3 The style was learned on sibling classes

The class did not invent its didactics. It inherited a pattern library that was
tested on the other HSBI classes, and each class changed the library a little.

| Class | What it taught this class | What did **not** travel |
|---|---|---|
| [Databases](../../hsbi-databases-10d/README.md) | Local-first defaults; LLM output as a claim to verify; the portfolio → report pipeline; "one job per document"; decided-first task design; the folded-study studio (theory boxes, rounds, nearest-pod discussions) | SQL content, DuckDB/SQLite, the 11-session structure |
| [Sensors & Actuators](../../hsbi-sensors-actuators-10d/README.md) | Rounds with brief/bench/explain; exchange with a neighbor; hardware realism; the draft boundary; characterization and measurement as evidence | Sensor physics, calibration labs, the sensor chain |
| [Microcontroller Programming](../../hsbi-MCU-programming-10d/README.md) | Compact block formats; M5Stack/IoTempower hand-over; what a 4-day version looks like | Breadboard and firmware content |
| This class | Integration capstone: the devices from the other classes become a network | — |

Cross-course names (Wittkamp, Frachtflow, the local-first theme) are reused only
where the story is genuinely shared. Each course's story stays self-contained;
do not make students read another workbook to understand a hook.

### 1.4 What is reconstructed, and what is memory

Be honest about the source of each claim:

- **Reconstructed with confidence:** dates, file structure, commit messages, the
  two lineages, the content shifts visible in diffs.
- **Instructor decisions from the first offering (November 2026):** the eduroam
  agreement with the DVZ, one router per pod, no pre-flashing, the Node-RED
  placement, no Chatto, no bus survey in Module 2, the Optiplex cluster plan.
  These are recorded here for the first time; they are not in Git.
- **Inference:** the *reason* for some early edits. The diff shows what changed,
  not why. Where a record says "because", check whether it is a file fact or a
  reconstruction.
- **Unknown:** decisions taken orally before the repository existed (the original
  Tartu split rationale, the first story-canon choices). Add them if they matter.

## 2. Decision records

<a id="d1"></a>
### D1 — The module handbook is the constraint; the didactics are ours

**Status:** accepted.

**Context.** Module 3264 fixes 150 h, 5 ECTS, the learning outcomes (OSI layers,
interfaces, fieldbuses, wireless principles, IoT standards) and the possible
examination forms. It does not prescribe a didactic model, a tool stack, or a lab.

**Decision.** Treat the handbook as the outer constraint and the didactics as
ours. Satisfy every outcome somewhere, map it in [Appendix A](#appendix-a), and
let the practical thread determine the order. Where an outcome would otherwise
eat a lab day (fieldbuses, line codes), cover it at reference depth and say so.

**Consequences.** The class can be innovative without becoming non-compliant.
Some outcomes are covered at "can explain and place" depth, not "can build".
That is a deliberate trade and must be defensible in the report argumentation
(and the short presentation of the report section).

**Alternatives rejected.** Teaching the handbook line by line (the legacy course);
ignoring inconvenient outcomes; pretending the lab covers everything.

**Evidence.** Handbook (local `class-design/` workspace); [Appendix A](#appendix-a);
[syllabus learning objectives](../syllabus.md#learning-objectives).

**Revisit if.** The handbook is revised, the examination form changes, or the
Prüfungsausschuss asks for stronger coverage of a specific outcome.

<a id="d2"></a>
### D2 — Practice is the spine; OSI is the reference dictionary

**Status:** accepted.

**Context.** The legacy course was OSI-first and nearly hardware-free; the Tartu
course was practical but not networking-deep. Students need both the vocabulary
and the ability to build.

**Decision.** Build → capture → explain. OSI is the dictionary used to name what
happened, introduced in Module 1 (OSI vs. TCP/IP, RFC 3439), indexed in Module 2
§3 ("The Vocabulary the Module Handbook Expects"), extended in Module 4
(protocol/port table) and Module 6 (bus/OSI map). No standalone OSI lecture.

**Consequences.** Students meet the model repeatedly, attached to an artefact.
They can place a protocol when asked, but they will not recite header fields from
memory. The vocabulary table is the safety net for the handbook.

**Alternatives rejected.** "OSI first, then build"; a separate theory day; header
arithmetic on paper.

**Evidence.** Module 1 goal 5; Module 2 §3; Module 4 warm-up; Module 6 tables.

**Revisit if.** A cohort arrives with no networking vocabulary at all. Then add a
pre-study refresher, not a lecture.

<a id="d3"></a>
### D3 — Learning goals are the contract; tasks are negotiable

**Status:** accepted.

**Context.** New class, changing hardware, mixed cohort, first offering. Fixed
step-by-step tasks break on the first missing adapter.

**Decision.** The learning goals are the contract; the tasks are negotiable.
Every module opens with measurable "you can …" goals, then a visible DRAFT
BOUNDARY. Tasks carry ★ (core) or ◇ (stretcher); long/risky blocks say
**Challenging**. No time estimates.

**Consequences.** The instructor can swap a task mid-day and still assess.
Students can take a different route. The report argues goals, not task completion.

**Alternatives rejected.** Fixed lab sheet with per-step grading; points for
attendance or completion; minute-by-minute plans.

**Evidence.** Every module; [syllabus task tiers](../syllabus.md#task-tiers--core-and--stretcher).

**Revisit if.** Accreditation requires evidence of specific task completion.

<a id="d4"></a>
### D4 — Assessment is a portfolio-to-report pipeline

**Status:** accepted.

**Context.** The examination form is a Hausarbeit, and the class is CBL/PBL. We
want process evidence: what was built, what broke, how the model changed.

**Decision.** One portfolio repository per student; module entries are sections
in `ModuleNN/README.md`; evidence → reflection → learning-goal argumentation; the
report synthesizes it. One pod member keeps the shared study log; the others link
to it and add one sentence. Checkpoints are feedback, not separate examinations.
The binding rules live **only** in the syllabus.

**Grade scale.** The 20-point total maps to the fine German grades: 20 = 1.0,
19 = 1.3, 18 = 1.7, 17 = 2.0, 16 = 2.3, 15 = 3.0, 14 = 4.0, below 14 = 5.0.
A 2.7 is a documented exception for an overall 3.0 performance with an
exceptionally well-shaped portfolio. The table is an orientation for feedback,
not a mechanical sum of task points; the report is assessed as a whole against
the learning goals, and 14/20 is the level at which it convincingly demonstrates
them. The syllabus carries the student-facing wording.

The chosen Prüfungsform is the **Hausarbeit**. The portfolio is deliberately
structured so it can be turned into the report: the conversion is a synthesis and
formatting step, not a new project, and it is not taught as a separate unit. For a
future offering, recommend **Projektarbeit** as the Prüfungsform — the class is
project-based — but keep the 20-point learning-goal assessment unchanged.

**Consequences.** Documentation is part of the lab, not an afterthought. Linking
instead of copying keeps the pod honest and the evidence attributable. The
instructor reads evidence, not file trees. Module files never restate points.
Retakes are handled case by case with the Prüfungsamt and the student; no fixed
scope rule is published.

**Alternatives rejected.** Written exam; per-task points; grading the portfolio
as a file dump; a separate "reflection logbook" with its own rules.

**Evidence.** [Syllabus assessment](../syllabus.md#assessment-hausarbeit-20-points);
[Assessment & operations](./00-assessment-and-operations.md); Module 1 portfolio
sections; commit `4f0ebbc` (shared study log).

**Revisit if.** The examination form changes or the Prüfungsamt requires a
different artefact.

<a id="d5"></a>
### D5 — Stories carry the why; the canon keeps them consistent

**Status:** accepted.

**Context.** CBL/PBL needs a concrete problem. "A factory" does not motivate; a
named person with a bad Monday does.

**Decision.** Every module has one story with named people, a place, and something
at stake, plus a story hook per task. Stories stay in the canon (Stadtwerke
Gütersloh, Lumenwerk, Frachtflow, Klimapark, Brinkmann Maschinenbau); new material
must fit it. The story is unfinished on purpose: students add observations.

**Consequences.** Tasks have a reason and a failure mode. Students can pitch. The
canon prevents a thousand inconsistent examples. Cross-course names are reused
only where the story is shared; each course's story stays self-contained.

**Alternatives rejected.** Protocol-first labs; generic vendor case studies; a
story that explains the technology instead of motivating it.

**Evidence.** Resource bank
[`#story-canon-the-recurring-cast`](../modules/Z-resources-bank.md#story-canon-the-recurring-cast)
and [`#story-craft-is-it-concrete-enough`](../modules/Z-resources-bank.md#story-craft-is-it-concrete-enough);
Module 1/2 stories.

**Revisit if.** A real partner replaces a fictional one, or a story stops matching
the technology.

<a id="d6"></a>
### D6 — Studio rhythm: challenge → practice → theory on demand → discussion

**Status:** accepted for Modules 2–7; Module 1 remains the exception because its Master Class opening is the course introduction.

**Context.** The first version put a pod-study block before the lab. It ate a
large block of the session and crowded out the practice; the Databases and
Sensors & Actuators classes moved to folding the theory into the work and got
better results. The same cohort needs the theory at the point where the task
makes it relevant.

**Decision.** Open with a challenge brief, then work in rounds. Each round has a
short **Theory you need** box read only when the task needs it, and ends with a
short **discussion**: show the artefact to one person at the nearest pod, ask the
discussion question, and swap one question back if they are willing. The round
table names the learning goal and the theory box each discussion checks, so the
question tests understanding rather than completion. There is no separate
pod-study phase and no whole-pod hand-off. A theory box can become a study break:
read the source, then explain it to one person.

**Consequences.** Class time is for doing; the room teaches itself; a stuck pod
can switch rounds. The instructor demos risky steps live and floats. The exchange
is ad hoc and one-to-one, so it does not need the whole pod to stop. The risk is
that a pod skips the theory and copies steps; the discussion question — *what did you
choose, and what did it cost?* — is the check.

**Alternatives rejected.** A separate pod-study block; a scheduled whole-pod
hand-off; lecture + lab; a compulsory harvest.

**Evidence.** Modules 2–7 "How this studio works now" and their round tables;
Databases Module 5 "How this studio works now"; Sensors & Actuators Module 3
"Studio rhythm"; resource bank "Studio rhythm".

**Revisit if.** The rounds lose the theory or the weaker students; then add a compact
optional study block, not a return to the full pod study. Module 1 remains the
exception because it is the first contact with the format; migrate it only if a
future cohort needs the same studio rhythm from day one.

<a id="d7"></a>
### D7 — Capture at the choke point; analyze offline

**Status:** accepted.

**Context.** One Wi-Fi adapter per laptop, usually Windows, no monitor mode. A
laptop cannot see another station's unicast traffic; streaming into a GUI is
fragile; Wireshark may not be installed.

**Decision.** Capture at a point the traffic must cross: `tcpdump` on the router
(`br-lan`), an ESP32 tap, or an instructor-provided pcap. Copy the file and read
it offline with Wireshark, `tshark`, or `tcpdump -A`. A provided dump is full
evidence.

**Consequences.** Every capture lab needs a prepared dump and a router that can
capture. Students learn analysis, not sniffing. The router is the choke point by
design, which also motivates Module 2's topology.

**Alternatives rejected.** Requiring monitor mode or a second adapter; live GUI
streaming; phone tethering as the capture point; making Wireshark mandatory.

**Evidence.** Module 1 Task 8; Module 2 Round 5; resource bank
[`#packet-capture-without-a-second-wifi-card`](../modules/Z-resources-bank.md#packet-capture-without-a-second-wifi-card);
commit `e7de39e`.

**Revisit if.** Every student gets a supported capture adapter — unlikely on
company laptops.

<a id="d8"></a>
### D8 — One router per pod, factory to gateway; extroot is the escape hatch

**Status:** accepted.

**Context.** The Cudy TR1200 has 16 MB flash, 128 MB RAM, one USB 2.0 port, and
pure upstream OpenWrt. Students must own the edge. Flashing is easy; extroot is
where they struggle.

**Decision.** One router per Task Pod (2–3 students), factory firmware on
arrival, no pre-flash. Students flash the Cudy intermediate image, then the latest
stable upstream OpenWrt. Immediately after, extroot on a USB stick (> 4 GB) with a
mini hub. The stick travels with the router. 16 MB is a design constraint, not a
bug.

**Consequences.** Every pod has a real gateway and a WAN address. The instructor
demos flashing and extroot live. Nebula fits because the overlay is on the
stick. The pod must agree who carries the router.

**Alternatives rejected.** Instructor pre-flashes 15 routers; vendor forks such as
the GL-SFT1200 ("Opal"); one router per two students; SD-card-only extroot;
running everything from 16 MB.

**Evidence.** Module 2 Rounds 1–2; syllabus hardware; README router-sourcing note;
commit `7017adb`.

**Revisit if.** A router with more flash/RAM becomes affordable, or a cohort
cannot handle extroot — then pre-extroot the sticks, not the routers.

<a id="d9"></a>
### D9 — Uplinks are plural; the LAN is the constant

**Status:** provisional.

**Context.** Eduroam works and the DVZ approved one student routing a pod, but it
is 802.1X, may isolate clients, and needs a full `wpad` plus the right clock and
CA. Phone tethering is universal. The class B1300 Wi-Fi is deterministic and does
not isolate wireless clients by default; isolation can be enabled as an
experiment. At home, the uplink is different again.

**Decision.** Uplinks are plural: eduroam 5 GHz first, phone USB tether second,
`iotempire-b1300-5g` third, optional wired uplink. All end in a WAN default route
(`wwan` for Wi-Fi, `tether` in the German guide for USB, `wan` for Ethernet). The LAN is always
`192.168.14.0/24` with the router at `.1`; never the OpenWrt default
`192.168.1.0/24`. Credential ownership follows the router: the student who
provides the eduroam account owns and carries it. If the router moves to another
pod member, remove the credential before the handover.

**Consequences.** One topology, several WAN paths. The port-forward test uses the
B1300 as the outside network; it does not isolate clients by default, so the
outside laptop works directly. If you enable isolation as an experiment, use a
wired outside client. Students verify with
`ubus call network.interface.wwan status` (or `tether`) and `ip route`.

**Alternatives rejected.** A single mandatory uplink; campus VLANs/overlays per
pod (a DVZ burden); the default `192.168.1.0/24`; calling the B1300 a "wire" — it
is a Wi-Fi network (`iotempire-b1300-5g`, `192.168.114.0/24`).

**Evidence.** Module 2 Rounds 3/7; instructor decision (DVZ agreement); syllabus.

**Revisit if.** Eduroam blocks the router, the B1300 is retired, or the DVZ
changes the agreement.

<a id="d10"></a>
### D10 — Local broker first; overlay after the LAN works

**Status:** accepted.

**Context.** Students need a shared service that works before they leave, and
captures need interesting traffic. Nebula needs extroot, a CA, and a lighthouse;
the local broker needs one package.

**Decision.** LAN first, then local Mosquitto on the router (anonymous, no TLS
inside the pod LAN), then the overlay in Module 3. The no-TLS broker is a lab
choice with a guardrail: it is reachable only from the pod LAN, and it is not a
model for production.

**Consequences.** Every pod has a broker by the end of Day 2. Captures show ARP,
DHCP, DNS and MQTT. The overlay is motivated by a real limitation (NAT, changing
WAN, pods split), not by a slide.

**Alternatives rejected.** Cloud broker as the default; Nebula on Day 2 before the
LAN works; TLS from the start (the certificate ceremony would eat the day).

**Evidence.** Module 2 Round 4; Module 3; Module 4; instructor decision.

**Revisit if.** A security review requires TLS, or the campus blocks broker
traffic — it does not inside the pod LAN.

<a id="d11"></a>
### D11 — Node-RED is a class service today and an own install later; never on the router

**Status:** accepted (Optiplex cluster default where ready; laptop fallback).

**Context.** Node-RED on a 16 MB/128 MB router is overkill. Locked-down company
laptops cannot install it or a Nebula client. The Master Class needs zero setup on
Day 1. The class now has four Optiplex hosts that can run one container per pod and
be reached through Nebula.

**Decision.** `classroom-nodered.sh` on the class host is the Master Class path
(Day 1 only). From Module 3, the default Node-RED path is the **Optiplex cluster**:
one rootless Podman container per pod, one persistent volume, one class login, and
access restricted by the Nebula firewall to the Node-RED host and port. A laptop
install remains the fallback where the cluster is unavailable. Node-RED is never on
the router. The router runs Mosquitto and, optionally, small MicroPython services; the
MicroPython IoTknit port is no longer pursued — IoTknit is retired from the class
([D24](#d24)).

**Per-pod access.** Each router certificate carries its per-pod group; each Node-RED
host allows only that group on the pod's assigned port. The admin host is admin-only;
the service hosts carry the admin group and the per-pod rules. A shared pod policy
allows inbound broker traffic from the service range and SSH/ICMP from the laptop
range and admin group.

**Consequences.** Day 1 has no install friction. Module 3 can prove the complete
service path: pod broker → Nebula → Node-RED → Nebula → pod broker. The cluster is a
preparation dependency for that path; if it is not ready, the instructor provides a
fallback instance and the MQTT proof still works. Locked-down laptops use the router
as gateway, so they do not need a Nebula client.

**Alternatives rejected.** Node-RED on the router; recorded demo sessions as the
fallback; requiring every student to install Node-RED on Day 1; a cloud Node-RED;
per-student Node-RED installations on locked-down laptops.

**Evidence.** Module 1 Task 3; Module 3 Task 4; Module 4; workshop README; commits
`82c4704` and `f52a5fb`; instructor decision; `nebula-session.md`.

**Revisit if.** The Optiplex cluster cannot host the class for the whole week, or
every student has admin rights.

<a id="d12"></a>
### D12 — Fieldbuses are compressed into one short module

**Status:** provisional.

**Context.** The handbook requires an overview of industrial fieldbuses and their
place in OSI. We have almost no industrial hardware, a few RS-485 devices, and
EtherCAT test devices upstairs. The legacy course over-weighted this; the sibling
courses cover low-level buses.

**Decision.** Compress fieldbuses into Module 6: one video + discussion, an
RS-485/Modbus demo if the hardware is there, an EtherCAT guest slot if we can get
one. The OSI map and comparison tables are reference, not lecture. Low-level buses
(UART, I²C, SPI, OneWire) are delegated to Sensors & Actuators and MCU
Programming. No bus survey in Module 2.

**Consequences.** The module runs without hardware. Students get the map and the
vocabulary; the lab is optional. A study log with the OSI map and the comparison
table is sufficient evidence for the fieldbus outcome; the demo is a bonus, not a
requirement. The class does not pretend to be an industrial lab.

**Alternatives rejected.** A full industrial lab; a second OSI-first lecture;
teaching UART/I²C/SPI here; mirroring the Sensors & Actuators bus survey into
Module 2 (the old `TODO(instructor)`).

**Evidence.** Module 6; resource bank "Bus and fieldbus coverage" and "Module 6
keep it short"; commit `4c5fc96`.

**Revisit if.** An industry partner provides a test rig, or a guest lecturer
becomes a regular slot.

<a id="d13"></a>
### D13 — Each document has exactly one job

**Status:** accepted.

**Context.** The first drafts duplicated assessment, schedule and tasks across
README, syllabus, modules, index and resource bank. Every copy drifted.

**Decision.** Each document has one job: syllabus = assessment/schedule/policies;
README = pitch and navigation; index = roadmap; modules = teaching material;
resource bank = recipes/canon/hints; instructor-notes = operations/design memory.
Link, don't copy.

**Consequences.** A point value changes once. A module never restates points. The
`tools/check-docs.sh` checker enforces the links. The reader always knows where the binding text
is.

**Alternatives rejected.** A single monolithic workbook (the Tartu/initial
format); duplicating the schedule in every module; a second assessment page.

**Evidence.** Commit `b5c510d` (dedup, ILIAS removed, folder names); current
structure; `tools/check-docs.sh`.

**Revisit if.** The LMS needs a self-contained export. Generate it from the
sources; do not hand-maintain a second copy.

<a id="d14"></a>
### D14 — The class is a draft in motion, with a visible boundary

**Status:** provisional.

**Context.** The class is new and changes while it runs. Students need to know
what is stable.

**Decision.** Every module has a visible DRAFT BOUNDARY after the learning goals.
Above the line is the contract; below is provisional. The syllabus states the
model.

**Consequences.** The instructor can change a task without renegotiating the
contract. Students see what is stable. The boundary is a promise, not an excuse
for an unfinished page.

**Alternatives rejected.** A frozen syllabus in the first offering; silent
changes; marking everything as draft.

**Evidence.** Commit `b6f9d96`; all modules.

**Revisit if.** The class is offered a third time and the modules stabilize. Then
remove the boundary per module, not globally.

<a id="d15"></a>
### D15 — The class must survive leaving the room

**Status:** accepted.

**Context.** Pods split after class. Campus Wi-Fi is not available at home.
Students may have dorm Ethernet or home Wi-Fi; some laptops are locked down.

**Decision.** Every pod takes its router home; Module 2 Round 8 verifies a home
uplink; Module 3's overlay makes the split pod reachable; the core does not depend
on campus infrastructure. The B1300 is a classroom fallback, not a take-home
requirement.

**Consequences.** The router is the student's edge; the extroot stick travels; the
pod agrees who carries it. The credential owner is the router owner; a handover to
another pod member requires removing the credential first. Students can meet in
person at home and continue. The overlay is not optional decoration; it is the
continuity mechanism.

**Alternatives rejected.** Campus-only labs; cloud-only services; assuming every
student has admin rights; a class that stops at the classroom door.

**Evidence.** Module 2 Round 8; Module 3; instructor decision.

**Revisit if.** The university provides a persistent lab network or a VPN for
every student.

<a id="d16"></a>
### D16 — English material, bilingual delivery

**Status:** accepted.

**Context.** The module is German-language at HSBI, the material is reused
internationally, and the IoTempower community is English-speaking.

**Decision.** Written material in English; German quotations and terms allowed in
parentheses; students may speak, write and submit in German, English, or mixed;
code and identifiers in English.

**Consequences.** One reusable material base, no translation fork. Instructors
must be bilingual or pair up. German terms appear where they help
(Bitübertragung, Vermittlung).

**Alternatives rejected.** German-only material; English-only communication;
translating the workbook per cohort.

**Evidence.** [Syllabus language section](../syllabus.md#language-communication--course-material).

**Revisit if.** The module is taught in a German-only program with no reuse.

<a id="d17"></a>
### D17 — Sequence the semester: databases → sensors/actuators → networking

**Status:** accepted.

**Context.** Three sibling classes share students and style: Databases, Sensors &
Actuators, Networking & IoT. Each depends on different prior knowledge.

**Decision.** Sequence the semester Databases → Sensors & Actuators → Networking &
IoT. Databases builds data contracts and local-first habits; Sensors builds
measurement and hardware; Networking integrates devices into systems. Networking
assumes basic Git/shell/Python, not prior networking.

**Consequences.** Networking can reference data and sensor evidence; students
arrive with portfolio habits; the class is the integration capstone of the trio.
The order is a timetable decision, not a hard prerequisite.

**Alternatives rejected.** Networking first; teaching the trio as one block; a
shared mega-course.

**Evidence.** Syllabus prerequisites/relationship; sibling READMEs; instructor
decision.

**Revisit if.** The timetable reorders the modules. Then adjust the prerequisites,
not the goals.

<a id="d18"></a>
### D18 — Commits are instructor-only; agents never commit

**Status:** accepted.

**Context.** The Git history is the review surface. A commit made without the instructor reading the diff hides the change, mixes unrelated edits, and removes the single-file revert. The failure mode has occurred in this repository: a change reached the Git history without the instructor reviewing the diff, and from then on it could no longer be reviewed as a diff or reverted piecewise. The sibling logs record the same rule: [Sensors D22](../../hsbi-sensors-actuators-10d/instructor-notes/00-architecture-decisions.md#d22) and [Databases D20](../../hsbi-databases-10d/instructor-notes/00-architecture-decisions.md#d20).

**Decision.** No agent and no collaborator runs `git commit`, `git commit --amend`, `git rebase`, `git tag`, `git reset`, or `git push` unless the instructor explicitly asks for it in the current conversation. Agents leave every change in the working tree; the instructor reviews the diff and commits. When a commit is explicitly requested, scope it to the files named in that request and do not fold in other work.

**Consequences.** The working tree may carry uncommitted changes between sessions; that is intended, not a mistake to clean up. Editors and tooling must not auto-commit in this folder. A clean tree is a sign that someone committed, not that the work is finished.

**Alternatives rejected.** Commit at the end of every task (removes the review gate); commit but never push (the local commit still hides the diff); commit only documentation (same problem, smaller file set); describe the diff in chat instead (a summary is not a review).

**Evidence.** The operative rules live in the repository [`AGENTS.md`](../../../AGENTS.md); this record keeps the rationale. Module and instructor-note edits stay in the working tree until the instructor commits them.

**Revisit if.** The instructor delegates a defined batch of commits (for example a scripted migration), or an automation account is explicitly authorized to commit on its own branch.


<a id="d19"></a>
### D19 — One vocabulary: Task, Subtask, Evidence

**Status:** accepted.

**Context.** The workbook still mixes “Task”, “Round”, and “Studio”. The repository
[`AGENTS.md`](../../../AGENTS.md) now fixes the student-facing vocabulary, and the
Sensors class has already implemented the same rule in [D21](../../hsbi-sensors-actuators-10d/instructor-notes/00-architecture-decisions.md#d21). Module 3 is the
first module being rewritten for this run, so it is the natural pilot.

**Decision.** Use **Task → Subtask → Evidence** in the modules being revised:

- the main divider is `### ★ Task N — <outcome>` with `Proves:` and `Produces:`;
- subtasks are short, unnumbered moves, capped at four;
- every task ends with **Log it** or is the closing exchange task;
- `Stage`, `Round`, and `Studio` retire as activity names; **Session** remains the
time unit; **Task Pod** and **Project Team** keep their names.

Module 3 is the pilot. The other modules keep their current labels until they are
next revised; do not mass-rename mid-run. D6's challenge → practice → theory →
discussion rhythm is unchanged — only the label of the work unit changes.

**Consequences.** Module 2 still carries the old labels until it is revised; everything else
uses Task. That is visible and intentional; a glossary is better than a mass rename
that hides the work. The syllabus already says “task”, so the student-facing
vocabulary and the assessment language agree.

**Alternatives rejected.** Keeping Stage/Round/Studio with a glossary; renaming all
modules by hand mid-run; one flat task list without subtasks.

**Evidence.** [`AGENTS.md`](../../../AGENTS.md); Sensors D21; Module 3; Module 5 (one linear task, four unnumbered moves, 2026-12-02); Module 6 (four tasks, 2026-12-02).

<a id="d20"></a>
### D20 — Timetable in school hours; every slot is studio time

**Status:** accepted.

**Context.** The calendar contains 20 slots: 4 Ü, 12 BS, and 4 P. In minutes that is
2160 minutes, or **48 school hours = 36 clock hours**. The module handbook counts
contact time in 45-minute school hours. The old “10 days / 48 contact hours” wording
was easy to misread as 48 clock hours and made planning unnecessarily hard. Ü, BS,
and P are administrative labels; in this class they are all hands-on studio time
with at least one instructor present and almost no lecture.

**Decision.** Publish and plan in **school hours**, explain the 45-minute unit once in the
syllabus, and treat Ü, BS, and P as the same active format in the room. Use the
real dates: Module 3 on Nov 20, Module 4 on Nov 27, Module 5 on Dec 4, Module 6 plus
project kickoff on Dec 11, Module 7 fleet and device session plus project build on Dec 14, project
build on Dec 15/18/21, and presentation on Dec 22. Module 3 gets one 4-school-hour
date. No per-task time estimates are added to modules.

**Superseded in part by [D33](#d33) (2026-12-11):** Dec 11 is Module 6 both slots; the project
kickoff moves to Dec 14 after Module 7 and Checkpoint 2.

**Consequences.** D33 gives Module 6 both slots on Dec 11 and moves the kickoff to Dec 14.
Module 7 remains a 3-hour fleet and device session ([D32](#d32)), and the full task set remains
for a future run. The project has no long homework gap, so it must be scoped for
in-class work. The administrative labels stay compatible with the traditional
module handbook and Prüfungsordnung while the room keeps the modern studio format.

**Alternatives rejected.** Counting clock hours as “contact hours”; treating BS as
unsupervised study; adding a lecture slot; pretending the 10-day/one-module-per-day
fiction still fits the calendar.

**Evidence.** Syllabus timetable; [TODO](./TODO.md); calendar export; `README.md`;
Module 3.

<a id="d21"></a>
### D21 — Overlay authorization: one group per pod, role ranges, one written-down relaxation

**Status:** accepted. **See also:** [D23](#d23) — the router's rule list was widened on 2026-11-19; the rest of this record stands.

**Context.** A Nebula firewall rule matches on a certificate group, a source
address range, or a single host. The upstream examples label groups by role
(`services`, `students`, `laptops`). That reads like identity but behaves as an
access selector, so a rule written with them grants a whole class of machines
access to another class — and the model then looks arbitrary. The first bundle
design inherited those groups. Student certificates are also issued on demand,
so a rule that depended on a per-student label would need editing at every issue.

**Decision.** The per-pod group (`hsbi-netiotNN`) is the only identity selector;
there are no role groups. Service hosts and student machines are selected by
**address range** — the service range and the student range — not by group. Pod
routers accept the broker port from the service range and SSH/ICMP from the whole
student range plus the admin group, inbound dropped by default. The student range
is deliberately **not** split per pod, so any student certificate can reach any
pod router's SSH. Node-RED access is not affected: it stays keyed to the pod
group, so a pod still cannot open another pod's instance.

This class is not a security class. A relaxation that is known and written down
is acceptable; a rule strict enough that people work around it is not.

**Consequences.** Issuing a student certificate needs no policy change — take the
next free address and hand out the bundle. Cross-pod SSH exists for the duration
of the class and is visible in this record rather than discovered by accident.
The relaxation is a convenience for issuing certificates and repairing routers,
not a claim that the reach is harmless.

**Alternatives rejected.** Role groups — intuitive-looking, broad in effect, and
they were the original design (removed 2026-11-17). Per-pod address blocks inside
the student range — correct in principle and cheap to implement, but it adds a
numbering scheme every issue must respect, and the routers hold no data worth
protecting.

**Evidence.** Module 3 tasks; the certificate layout in
[`nebula-session.md`](./nebula-session.md); the CA workspace holds the concrete
ranges, names, and policy packs.

**Revisit if.** A pod reaches another pod's router and it disturbs the class, a
router starts holding credentials or data worth protecting, or the certificates
are re-issued for another reason anyway — then cut per-pod blocks inside the
student range and re-sign. That is an addressing change; no role groups return.

<a id="d22"></a>
### D22 — One wide overlay prefix; sub-ranges are labels

**Status:** accepted (2026-11-17).

**Context.** A Nebula certificate's `-ip`/`--networks` is not only the node's own
address: it is the address space that node may talk to. A node certified `…/24`
can reach only that `/24`; traffic to another `/24` is refused on the receiving
side, and the sender sees a timeout rather than an error. The class plan split
the overlay into three `/24`s — infrastructure and routers, service hosts,
student machines — to make addresses readable. That made every cross-range flow
impossible: service hosts were unreachable from the routers and from the
laptops, and it looked like a firewall or NAT problem. `tun.routes` cannot
repair this (it is a per-route MTU table limited to the networks in the
certificate), and `unsafe_routes` is for non-Nebula networks behind a gateway.

**Decision.** Every certificate in the class overlay carries the **same wide
prefix** (a `/16`); the sub-ranges remain only as human-readable numbering.
Addresses do not change — only the mask. The concrete prefix is part of the
overlay plan and lives with the CA workspace.

**Consequences.** Each node installs a single route for the whole overlay, so
every peer is reachable subject to the firewall. Firewall rules are unaffected:
`cidr:` matches remote source addresses, which keep their values, and group
rules never depended on the prefix. The failure mode is worth teaching: a split
mesh hangs, so it reads as NAT, as a firewall, or as a dead service. Managed
overlays use wide ranges for exactly this reason — Tailscale allocates from
`100.64.0.0/10`, NetBird defaults to a `/16`.

**Alternatives rejected.** Per-role `/24`s with `tun.routes` (does not widen
reach). Per-role `/24`s with `unsafe_routes` (wrong tool; needs subnets on a
gateway plus `local_cidr` rules on every node). A flat single `/24` (works, but
discards the range mnemonic and caps the plan). A `/8` (also fine; more space
than a class needs, and typos are harder to spot).

**Evidence.** The 2026-11-17 incident: service hosts certified in their own
`/24` were unreachable over the overlay from infrastructure hosts. Nebula docs
for `tun.routes`/`unsafe_routes`; the certificate plan in the CA workspace.

**Revisit if.** Nebula gains first-class routing between peer networks and the
class wants real segment isolation. Then the split needs router nodes with
`subnets`, not wider masks.

<a id="d23"></a>
### D23 — A pod router accepts everything from its own pod

**Status:** accepted (2026-11-19).

**Context.** D21 opened exactly three things on a pod router: the broker port from
the service range, and SSH plus ICMP from the student range and the admin group.
That list is a snapshot of one module's services. The router is also where students
debug, where the MicroPython stretcher runs, and where later sessions add services
(administration, a bridge, a small chat server). Every addition would mean editing
the policy, rebuilding that pod's bundle — and a bundle is a snapshot, so the router
has to be re-flashed or re-pushed with it. Fifteen routers, one rule change, one
hand-out cycle. The firewall would become the schedule's bottleneck.

**Decision.** A pod router accepts **any** inbound traffic from its own pod group
(`hsbi-netiotNN`) and from the admin and instructor groups. The narrow D21 rules stay
as a fallback for certificates that carry no pod group: broker port from the service
range, SSH and ICMP from the student range. Outbound stays open.

This is a deliberate move from "the router is a small server with a port list" to
"the router is the pod's trusted device". A pod certificate already reaches its own
Node-RED instance; reaching its own router is the same trust boundary, not a new one.
Note that the admin group also contains the service hosts today, so they are covered
by the same rule.

**Consequences.** One policy pack per pod, not one shared pack: a pack is copied
verbatim into the config, so "the node's own group" cannot be expressed in a shared
file, and a shared list of all pod groups would let any pod open any router. Adding a
service on the router needs no policy change and no re-bundle. The router's own
credentials become the real boundary — a pod certificate can now reach the
administration interface, so the class default must be changed during setup and the
reason said out loud. Cross-pod reach does not widen beyond D21: another pod's group
is not accepted, and the only remaining path between pods is the student-range
SSH/ICMP fallback that D21 already records.

**Alternatives rejected.** Keeping the explicit port list — safest on paper, but each
new service triggers a policy edit, fifteen re-bundles and a re-hand-out, and the
class teaches services faster than that cycle runs. One shared pack listing all pod
groups — cheaper to maintain, wrong in effect: pod 01 would reach pod 05's router.
Per-student host rules — unmaintainable at this many certificates, and it turns the
certificate name into an access list.

**Evidence.** Module 3: the students configure the router, run the broker on it, and
host the MicroPython stretcher there; the CA workspace holds the concrete packs.

**Revisit if.** A router starts holding something worth protecting, or the class
begins treating routers as shared infrastructure rather than pod property. Then the
pod-group rule narrows back to a service list — and the schedule has to absorb the
re-bundle cycle that comes with it.

<a id="d24"></a>
### D24 — IoTknit retired; Python on the students' machines; Chatto for the chat comparison

**Status:** accepted (2026-11-23).

**Context.** Three Module 4 assumptions did not survive contact with the run. IoTknit was named as the integration helper in the syllabus, the class README, pre-study, the prompt bank, Modules 4, 8 and 9 — but it never became a dependency the class actually used, it has no supported MicroPython path (D11), and a 30-line `paho-mqtt` client teaches the same thing without a helper library. Goal 4 (swap a mock for real hardware) depended on M5Sticks, which are optional and handed out at the end of Module 4 or the start of Module 5 at the earliest. And the intended "MQTT versus a chat protocol" comparison had no live counterpart, so it stayed abstract.

**Decision.**

- **IoTknit is retired from the class.** Integration services are `paho-mqtt` on the student's own machine and `umqtt.simple` on the router. No student-facing document names IoTknit. `paho-mqtt` is pinned `>=2,<3`, because the callback API changed in 2.0 and the module prints working code.
- **Every student is assumed to have Python 3 locally.** The Module 4 device task is a simulation: an AC unit with a fake temperature and an HVAC that answers commands, plus an integrator that closes the loop. The day therefore works without hardware, and the mock→swap goal survives a pod with no stick.
- **One Chatto instance on `oldplex01`, overlay-only.** Single binary, port `4000`, plain HTTP (the tunnel encrypts), no LiveKit, no SMTP, reached from the pod LAN through the router's masquerade exactly like Node-RED. One firewall rule in the `oldplex01` policy pack. Setup: [`chatto-session.md`](./chatto-session.md). It is a comparison object, never an assessment artefact.

**Consequences.** Module 4 loses its hardware dependency; an M5StickC becomes an optional extra publisher for the swap. The chat comparison has a real counterpart without adding an account to every student's day before the network works — which is the condition the rejected-ideas table named ("decide it at class level, not in Module 2"); this is that decision, and it lands in Module 4. D11's "MicroPython IoTknit port is planned" is superseded, and the matching open question closes. The class list of Python libraries shrinks to what is installed.

**Alternatives rejected.** Keeping IoTknit as an optional extra — still a name to install for no teaching gain. Simulating only in Node-RED — no code path, and Node-RED is deliberately the operator surface, not the logic. Chatto with a public hostname and certificates — a private CA on every laptop for a comparison object. Discord only — no self-hosted counterpart, and the class already uses it for informal peer sharing.

**Evidence.** Module 4 Tasks 4–6; [`chatto-session.md`](./chatto-session.md); D11; the TODO entries this closes. Deployment 2026-11-24: Chatto 0.5.0 on `oldplex01` as systemd unit `chatto` at `http://10.100.1.1:4000`, owner account created in the browser wizard, `4000/tcp` from `10.100.0.0/16` in the `oldplex01` pack, reachability verified from the host, from the instructor laptop, and from inside a Node-RED container on `oldplex02`. 2026-11-25: the stuck loading dots were the **insecure origin**, not the client version — the web client calls `crypto.randomUUID()`, which browsers expose only in a secure context. The server moved to `0.6.0-beta.8` (a prerelease, kept swappable) on a fresh data directory with the operator API on `/run/chatto/operator.sock`, and TLS now sits in front: `chatto-tls.service` (stunnel4, self-signed certificate with `IP:10.100.1.1`) on `0.0.0.0:4000` forwards to Chatto on `127.0.0.1:4001`, with `webserver.url` and `allowed_origins` on `https://`.

**Revisit if.** IoTknit gains a maintained MicroPython path *and* a teaching purpose that a plain client does not cover; or a cohort cannot run Python locally, in which case the mocks move to the router.

<a id="d25"></a>
### D25 — The chat is served over self-signed TLS inside the overlay; a public name is the recorded upgrade path

**Decision.** Chatto is reached at `https://10.100.1.1:4000` (the mesh name works for clients that run Nebula) behind a local TLS terminator with a **self-signed certificate**; students accept the browser warning once. The server stays overlay-only: no public port, no tunnel to the internet, no Cloudflare. The upgrade — a public DNS name pointing at `10.100.1.1` plus a Let's Encrypt certificate obtained with a **DNS-01** challenge — is recorded here but not taken for this run.

**Why TLS at all.** The web client calls `crypto.randomUUID()`, which browsers expose only in a **secure context**. Over `http://` the app dies on `TypeError: crypto.randomUUID is not a function` right after the realtime socket connects, while the server logs a successful login and a clean event stream — the failure is entirely browser-side. Every browser-based chat (Chatto, Mattermost, Element, Converse.js) has the same requirement; only a native client avoids it. So the closed network was never the obstacle: **the browser is**, and HTTP was the bug.

**Why not a trusted certificate now.** DNS-01 proves *control of the name*, not *reachability*, so it would keep the chat closed — but it needs a public name plus a DNS provider with an API (or a manual challenge every 90 days), two days before the session. The self-signed route works today and depends on nobody.

**Alternatives rejected.** Cloudflare Tunnel or a public hostname on the lighthouse — both publish the chat to the internet and spend VPS traffic, which is what the overlay exists to avoid. A private CA installed on 30 laptops — needs admin rights on hardware we do not own. Chatto Desktop on every laptop — 130 MB installs for a comparison object. Prosody/XMPP — more setup (accounts, rosters, a client per person) and a browser client would need the same TLS anyway; a candidate for a later run, not for this one.

**Consequences.** One *Advanced → accept* per browser, and the URL is `https://…`. `webserver.url` and `allowed_origins` must both be `https://`, or the login succeeds and the app still refuses to boot. Anything scripted that posts to the chat must skip certificate verification (`requests(..., verify=False)`, Node-RED `msg.rejectUnauthorized = false`) — acceptable only inside the overlay. A trusted certificate changes nothing else: the same terminator, two file paths.

**Evidence.** [`chatto-session.md`](./chatto-session.md) §2.3 (certificate, unit, the WebSocket check); Module 4 Task 4, the bridge task, which has to live with the self-signed certificate; 2026-11-25 deployment: `https://10.100.1.1:4000` → `200`, `/api/realtime` → `101` with the https Origin, verified from an external laptop over the overlay.

**Revisit when** a public name and a DNS API are available before a session (then take the trusted route), or a cohort needs the chat from outside the overlay.

<a id="d26"></a>
### D26 — Tasks state the goal and the question, not the keystrokes; the day may be experimental

**Decision.** A task says what artefact you are after, why it matters, and the question that closes it. It does not list every command, flag or menu. Module 4 is framed as an **experimental day** in its second paragraph — *some things will break; a broken thing you can explain is worth more than a copied flow that works* — and the module asks pods to keep a list of what broke as evidence. There is no pre-work, four required tasks, and the hardest one is last, with the day's time deliberately reserved for it. An **optional open-ended hardware stretcher** follows the last task for pods that finish early: it asks for an experiment (a button, a sensor, CoAP on the device, IoTempower, or something nobody thought of) rather than for steps, and it is the one place the class uses real silicon on this day. Every service that can fail has a named fallback (Telegram or Discord if the chat misbehaves).

**Why.** The class's main design debt, named at the head of the [TODO](./TODO.md), is over-specification: text a careful reader — or an LLM — can follow without discovering anything. It also claims knowledge the instructor does not have yet. Nobody has run a Chatto webhook from a pod's Node-RED; writing forty lines of exact steps would have produced brittle instructions that fail in the room and blame the students. A short task with a real question degrades gracefully when a library moves; a recipe does not.

**Consequences.** The instructor improvises more and must carry known-good references for the risky parts (Module 4: [`module4-coap-lab/coap_unit.py`](./module4-coap-lab/README.md), smoke-tested; Chatto: [`chatto-session.md`](./chatto-session.md)). Breakage becomes content: the module asks for the error, the change of one variable, and a neighbor's opinion before it asks for help. Evidence shifts from *the artefact exists* to *you can explain it*, which is what the exchange questions already measure and what the syllabus assesses. Fewer, larger tasks mean a pod that falls behind misses a contrast, not a checklist line.

**Alternatives rejected.** Keeping the detailed steps "for safety" — they were the problem, not the insurance. An optional-detail tier the reader may skip — in practice readers take the detail and skip the thinking. A disclaimer instead of a design — then a broken bridge reads as a failed class instead of the lesson. Dropping the assessment-relevant content to make the day lighter — the four tasks still cover the goals; only the typing went away.

**Evidence.** Module 4 as of 2026-11-25: four tasks, the experimental framing, the named fallbacks, the measured will behavior in Task 2 and the smoke-tested CoAP reference behind Task 3. The TODO entry on over-specification is the debt this pays down.

**Revisit when** a cohort arrives without the vocabulary the tasks assume (add pre-study cards, not steps), or when the same experiment fails in two runs — then write the missing step and keep the task.

<a id="d27"></a>
### D27 — Every task names one verified primary source; the study lives in an appendix

**Decision.** A task names **exactly one primary source**, marked with the date it was checked, and that source must document what the task actually uses. Sources are verified before the session with a web search (Tavily first, Brave as fallback). Background, definitions and theory live in a module **appendix** — not inline in a task and not in a second "also read this" list. A link that moved, or a source that no longer matches the code, is replaced rather than annotated.

**Why.** A student cannot tell a good source from a plausible one, so a reading list that mixes a maintained reference, an abandoned tutorial and an undated blog post teaches the wrong reflex. The task's single source is also the model for what "verified" means. The date matters because the failure mode is drift: when Module 5 was checked on 2026-11-30, PubSubClient's README opened with "this library is not maintained", and the Arduino-ESP32 ESP-NOW page had moved to a class-based API while the module's sketches use the C functions. Both sources were correct when written and both were wrong when the module was taught — see the Round 3 source line and Appendix A.

**Consequences.** The reference list at the end of a module becomes a **verification record**, not a reading list; the per-task source line is the point of use, and the dated list is the whole record — if the two ever disagree, the list wins. Volume drops together with [D26](#d26): one link instead of a paragraph about where to read. Study moves to an appendix, where a pod that does not need it can skip it; Module 5 is the first module written this way. The instructor re-checks the four or five links whenever the module is touched, and students report link rot in `## Study log` as a finding.

**Alternatives rejected.** A long "further reading" list — nobody reads it, and it hides the one source that matters. No dates — the date is the cheapest defense against drift. Annotating a stale source instead of replacing it — the annotation is read by the instructor, not by the student who needs the working page. Citing a vendor's marketing page because it is current — current is not the same as primary.

**Evidence.** Module 5 as of 2026-12-02: one linear task with four unnumbered moves (watch LoRa, answer as a list, send and bridge, measure), four dated sources, one appendix for the study, and the Arduino/PubSubClient replacements recorded in the source line and in Appendix A. Earlier: four rounds, 2026-11-30.

**Revisit when** no primary source exists for a task (then say so in the task and give the closest secondary source with its date), or when a cohort can verify the sources itself as part of the task — that is a better exercise than a pre-verified link.

<a id="d28"></a>
### D28 — The class says it is an experiment; the blackboard questions live in the instructor note

**Decision.** Every module from 5 on opens with **two student-facing paragraphs** that say why the format is what it is: the curriculum is being modernized, AI is changing education faster than a syllabus can follow, and companies increasingly expect graduates to *drive* AI rather than to have learned the fundamentals first — so this class deliberately builds the mental model first and treats AI as a tool whose answers are verified. The second paragraph invites constructive questions and names the blackboard hour in the spirit of Feynman's open lectures: drawing, admitting ignorance, looking it up in the room. A third, short paragraph states the rule that the **learning goals are the contract**: a convoluted task may be negotiated, and an unfinished exploration with logs counts as evidence. The **question list, the format and the Feynman reference live in [`ask-the-prof.md`](./ask-the-prof.md)**, not in the module. In WS 2026/27 **only Module 5** carries the opener; if it works, Module 7 is the next candidate, otherwise it stays a one-off and Modules 6–9 never mention it.

**Why.** A cohort that expects a lecture reads a workshop as a broken lecture; the rationale has to be said once, plainly, and then the format can be judged on its results. The vulnerability is deliberate: an instructor who says "I don't know, let me look it up" models the verification habit the class assesses, and an instructor who admits a rough session is modeling how engineering actually feels. Putting the questions in an instructor note keeps the module short ([D26](#d26), [D27](#d27)) and lets the hour change with the room without editing student material.

**The reference.** Feynman's preface to the open-access *Lectures on Physics* ([feynmanlectures.caltech.edu](https://www.feynmanlectures.caltech.edu/I_91.html)) is the source of the style **and** of its warning: *"The whole thing was essentially an experiment"*, and *"there wasn't any feedback from the students to the lecturer"*. The class takes the experiment and the honesty, and avoids the missing feedback loop by making questions part of the day. Caltech's own [popular-misconceptions page](https://www.feynmanlectures.caltech.edu/info/popular_misconceptions_about_FLP.html) disputes parts of the attendance story — a useful reminder that one source is never the whole story.

**Consequences.** The blackboard hour is instructor-owned and varies by cohort; it is not assessed, and no module depends on it for a task. The opener appears once, in Module 5 — repeating it in every module would be the slop D26 names. The task-negotiation rule is student-facing once, in [the module index](../modules/00-index.md#how-tasks-and-evidence-work), and points at the assessment rule that lives in the syllabus. If students ask for written answers to the blackboard questions, they go into the instructor note as a FAQ, not into five modules.

**Alternatives rejected.** Slides — the format the class is reacting against. A full essay in every module — five copies of the same text is exactly the slop D26 names. No framing at all — then a workshop looks like an unprepared lecture. Quoting Feynman as an authority — he is cited for the method and the admission of failure, not as proof that the method works.

**Evidence.** Module 5's `## 🧑‍🏫 Ask the prof` (2026-11-30); [`ask-the-prof.md`](./ask-the-prof.md) with the four questions; Module 6 and Module 7 openers pointing back.

**Revisit when** the cohort wants the questions in writing (add them to the note as a FAQ), or when the blackboard hour consistently does not happen (then make it a 10-minute slot in the timetable, not a paragraph in the module).

<a id="d29"></a>
### D29 — IoTempower is one framework, not the curriculum; sustainability is a mention

**Decision.** Two boundaries, recorded together because they answer the same worry.

- **IoTempower stays what it is in Module 7: one IoT framework that simplifies PlatformIO and the Arduino IDE.** The class teaches the discipline it encodes — a declarative node, a stable identity, one deployment path — not the tool. There is no pivot to a framework-first curriculum; the MCU-level work (radio, latency, a raw frame) stays in Module 5, and a student must be able to say why they would choose IoTempower over a raw PlatformIO project.
- **Sustainability is a mention, not a goal or a module.** The class points at reuse it already practices: IoTempower and Node-RED install on [Termux](https://github.com/iotempire/iotempower/blob/master/doc/installation.rst), so an old Android phone can be a node host; a Raspberry Pi 4 is a lab server; the Pi fleet becomes fieldbus trainers instead of e-waste ([`module6-kickcat-lab/`](./module6-kickcat-lab/README.md)). One short paragraph in [Module 7](../modules/07-fleet-management-and-iotempower.md) carries it. No new learning goal, no assessment, no CO2 arithmetic.

**Assessment note.** [D32](#d32) (2026-12-05) narrows the assessment to the capability; the Module 7 demo stays.

**Why.** The instructor wrote IoTempower, so the class must be able to say out loud that the framework is a convenience, not the subject — otherwise the course reads as training for one author's tool, and the de-bloat rule ([D26](#d26)) is broken in the most expensive way. The handbook is the constraint ([D1](#d1)); sustainability is not in its outcomes, so it can be a lens but not a goal. The name is also honest: the “S” in *Putting the S back into IoT* (DEBS 2024) is **Sensor and Actor Systems**, so sustainability is a separate axis and should not borrow that paper's authority.

**Consequences.** Students can argue framework versus raw PlatformIO with the same evidence; the Pi fleet gets a stated purpose (pod servers, measurement stations, fieldbus trainers); sustainability claims stay concrete (device lifetime, reuse) instead of decorative. If a cohort wants more, the next step is a measured case — for example, how many labs ran on hardware that would otherwise have been scrapped — not a new module.

**Alternatives rejected.** A framework-first curriculum — it would make the class depend on one project's API churn (see the PubSubClient note in [D27](#d27)) and crowd out the network. A sustainability module — a whole day for a lens, and no handbook outcome to attach it to. Green numbers without measurement — worse than no claim.

**Evidence.** Module 7's Appendix A (“One framework, not the only one”, “Reuse”); this entry; the Pi fleet plan in the [TODO](./TODO.md).

**Revisit when** a cohort asks for more, or when the Pi fleet produces a measured reuse case worth reporting.

<a id="d30"></a>
### D30 - Screen the LoRa videos in class; the link budget is the exercise

**Decision.** Module 5 opens with **a short lecture and two Andreas Spiess videos screened in the room**, at 1.5x with German auto-subtitles, not as pre-work. Two questions are answered from keywords right after the first video, two more after the second; the 155 dB question ("what does the signal spend the budget on?") is then computed on one greenhouse job: transmit power, antenna gains, cable loss, receiver sensitivity, margin, and the free-space path loss at 868 MHz. The result is compared with the 2–15 km in the answer list, and the gap is the lesson.

**Why.** The cohort asked for a lecture and does not act on pre-work announced two days ahead; a video nobody watched is a dead source. The LoRa numbers are the one place where guided watching beats discovery: the arithmetic is not something a student recreates in 90 minutes, but the *term the model leaves out* is. Screening also lets the instructor stop and name the numbers, which a link alone cannot.

**Consequences.** Roughly a third of the block is passive viewing, so the hands-on moves (frame, bridge, measurement) carry the rest and must not be cut for time. The three questions keep the screening active and give the exchange something to compare. The videos are 2017 material with 2017 boards and prices; the physics and the comparison still hold, and the buying advice in Appendix D is dated and optional.

**Alternatives rejected.** Pre-work for both videos - no uptake at two days' notice, and it rewards the students who already know the material. Full length at 1x - too long for the block, so the skip points are marked in the [TODO](./TODO.md). Giving the numbers in a paragraph - cheaper, but it removes the voice that makes the trade-off memorable, and it puts the conclusion before the observation, which [D26](#d26) forbids.

**Evidence.** Module 5, first move (lecture, two keyword rounds, the link-budget block, 2026-12-02); the two videos verified 2026-12-02; the screening item in the [TODO](./TODO.md).

**Revisit when** a cohort does the pre-work (then flip it back and spend the block on the build), or when the videos go offline.

<a id="d31"></a>
### D31 - Module 5 ships the code; students flash and change constants

**Decision.** The hands-on half of Module 5 is four prepared PlatformIO projects in [`modules/module5-lab/`](../modules/module5-lab/README.md): `screen-mqtt`, `espnow-sender`, `espnow-receiver` (with the MQTT bridge behind `#define BRIDGE`), and `ds18b20`. Students copy `secrets.h.example` to `secrets.h`, set Wi-Fi, broker and node name (plus the receiver MAC on the sender), and flash. They do not write the ESP-NOW code. The toolchain (uv + PlatformIO) is installed by **one laptop per pod during the lecture**, not as a task of its own. The board is the M5StickS3, built as `esp32-s3-devkitc-1` with `espressif32@6.12.0`, 8 MB partitions, `qio_opi` and M5Unified; the platform pin is deliberate, because the receive callback in the sketch uses the arduino-esp32 2.x signature.

**Why.** The cohort met IoTempower declaratively in Module 1 and has never written C++ or used PlatformIO. Asking for a sender, a callback and an MQTT client in one block was three new disciplines at once, 16 hours before the session. The learning goals (a raw frame, a bridge, a measured difference) survive without the blank-file start; what the students practice instead is flashing, reading an upload error, changing constants and verifying on two screens.

**The StickS3 has no user LED.** Its only LED is the battery-charge indicator behind the PMIC (M5PM1, I2C `0x6e`, `PYG0_CHG_STAT`), not a GPIO. The screen is the output. The M5StickC Plus is the backup board: `board = m5stick-c`, red LED on GPIO10, active low.

**Consequences.** The module now carries an experimental bar above the hands-on half. Writing code from scratch moves to Module 7 (device studio) and to the project. The lab is tracked student material, `secrets.h` is git-ignored, and the four sketches compile against the pinned platform (checked 2026-12-02 on a clean toolchain). Appendix A keeps the small reading copies and points at the lab, which is duplication to trim next run.

**Alternatives rejected.** Writing the sketches in class - no time and no prior C++. Only a demo by the instructor - the goals need the students' hands. A different board (ESP32 MiniKit, Wemos D1) - the StickS3 is what the class owns, and the official M5Stack path works.

**Evidence.** [`modules/module5-lab/`](../modules/module5-lab/), four projects compiled 2026-12-02; Module 5 Tasks 2-4 and 6; the flash card in the lab README.

**Revisit when** the next cohort has PlatformIO experience, or when Module 5 gets a second slot and can afford the blank-file version.

<a id="d32"></a>
### D32 - Fleet capability is assessed tool-agnostically; IoTempower is demonstrated, not required

**Status:** accepted for WS 2026/27.

**Context.** D29 already says IoTempower is one framework, not the curriculum, but the syllabus still named it in learning goal 8, must-have 6, and the rubric. The instructor wrote the framework, so a required tool reads as training for one author's project. The cohort asked for device practice and home-lab work, and Module 7 is the only slot before Checkpoint 2.

**Decision.** Module 7 is a fleet show, an ecosystem map, a device studio, and one OTA. The instructor updates the class fleet with IoTempower as a demonstration, not a clinic. Students choose a documented tool for their own node and the project: IoTempower, ESPHome, Tasmota, or a small PlatformIO/ArduinoOTA script. The must-have is the capability - declarative configuration, a stable identity, OTA, post-reboot proof, rollback - not the brand. Home Assistant, openHAB, and FHEM are hubs, not firmware; Node-RED stays the integration layer. Home Assistant is an optional project track and an optional home-lab stretch.

**Why.** Aligns the assessment with D29, removes the author's-tool critique, and spends the slot on practice that feeds the project's 4+ nodes. The fleet discipline survives because the evidence is the same: the first message after the reboot, not the command's exit code. A demo on thirty sticks teaches the pattern faster than a three-hour clinic.

**Consequences.** Syllabus goal 8, must-have 6, and the rubric lose the brand. Module 7 is reworked. The class needs one known-good baseline per board (StickS3, Nano C6) and a one-page ecosystem map. Tasmota v16.0.0 (2026-10-16) has an ESP32-C6 binary and Berry in every `tasmota32` build, but a StickS3 is not a plug-and-play Tasmota target. Teams whose tool is not working by Checkpoint 2 switch to a baseline. The project still requires an OTA path; a team that hand-flashes four nodes does not meet it.

**Alternatives rejected.** Keep IoTempower required - the conflict D29 names. Drop the fleet goal - loses the systems lesson and weakens the project. Make Home Assistant a core module - a host, a port, an account, and a duplicate of Node-RED's role.

**Evidence.** Syllabus goals, tools, must-have, and rubric; Module 7 (2026-12-05); the ecosystem map in the resource bank; licenses checked 2026-12-05 (IoTempower MIT, ESPHome GPLv3 runtime plus MIT tooling, Tasmota GPLv3, Home Assistant Apache-2.0, openHAB EPL-2.0, FHEM GPL); Tasmota v16.0.0 release notes; **the Nano C6 already ran ESP-NOW in Module 5** - two students and Fabian got it working with Claude on 2026-12-04, which makes the C6 a first-class studio board rather than a risk.

**Revisit when** a cohort wants framework depth, a follow-up class takes it, or a baseline fails on the class hardware.

**Superseded in part by [D36](#d36) (2026-12-12):** the *assessment* stays tool-agnostic and unchanged; the *session shape* is now demands, a parallel quickstart, a matrix and a gap list, and the device studio moved to a coding session.

<a id="d33"></a>
### D33 - The project kickoff follows Module 7, not Module 6

**Status:** accepted for WS 2026/27.

**Context.** Module 7 now teaches the framework and ecosystem choice (D32). The old timetable put the kickoff at the end of Module 6, so teams chose a fleet tool before the session that compares the tools. Module 6 was also squeezed into one slot, while its simulated bridge and the EtherCAT capture need room.

**Decision.** Dec 11 is Module 6 in both slots; there is no kickoff. Dec 14 is Module 7 in the P slot, Checkpoint 2 at the start of the first BS slot, and the project kickoff in the BS slots. Aim for one BS slot for the kickoff, so the other is the first build; the build continues Dec 15, Dec 18, and Dec 21. Keep the kickoff at its earlier length, two school hours.

**Why.** Teams should choose a tool after the framework session, not before it. The move restores the sequence Module 6 → Module 7 → kickoff → build, and gives Module 6 the second slot it needs. The cost is at most one BS slot of project build; capping the kickoff at two school hours keeps the loss to that.

**Consequences.** The project build is roughly 12-14 school hours, not 16. Teams should bring story ideas and a draft requirement list to Dec 14, so the kickoff is a pitch and a decision. If the room is behind, the first build starts on Dec 15 rather than in the second BS slot. The syllabus timetable, Module 6/7/8 course placements, the module index, and the assessment checklist are updated.

**Alternatives rejected.** Keep the kickoff on Dec 11 - the tool choice precedes the framework session. Use the Dec 11 second slot for project pre-work - a second kickoff-like activity before the frameworks, and it costs Module 6 the room it needs. Move Checkpoint 2 later - it would delay the checkpoint past the Module 7 evidence.

**Evidence.** Syllabus timetable (2026-12-11); Module 6, 7, 8 course placements; `00-index`; `00-assessment-and-operations.md`; D32.

**Revisit when** the project build is too short, or when the framework session moves.

<a id="d34"></a>
### D34 - Module 6 opens with a role jigsaw; every video carries notes and two questions

**Status:** accepted for WS 2026/27, first run 2026-12-11.

**Context.** Module 6 has the widest gap between what the room knows and what the module teaches: fieldbuses are vocabulary-heavy, and a briefing reads to this cohort as the lecture they asked for and did not get ([D28](#d28)). The module also carries three videos (Modbus, RS-485, EtherCAT), and [D30](#d30) already established that a video without a question is entertainment. [D26](#d26) and [D27](#d27) say the goal and the question lead, not the explanation.

**Decision.** Module 6 opens with a **20-35 minute jigsaw**, not a briefing. Task Pods split into **Role A**, an automated coffee-roasting startup (four months of runway, three engineers, BOM cost, ESP32 and Linux tooling, cloud integration) and **Role B**, Brinkmann Maschinenbau (a €1.5M line, 16 servo axes, 20-year parts, EMC in a welding hall, liability). Each role picks one protocol for each of two jobs - telemetry, and a safety/motion job - and then attacks the other role's choice across the table on cost, tooling, hiring, noise, jitter and determinism. The debrief **fills the protocol map as hypotheses**: `?` in every cell the pair cannot verify. The tasks that follow close those cells, and the filled map sits at the end of Appendix A, so the guesses remain guesses until they are tested. Every video in the module carries a note-taking instruction and **two** comprehension questions, and may be watched together or alone with headphones and auto-subtitles - except the probe video, which is an individual watch. The RS-485 video is the maker-to-industrial break (Andreas Spiess #502) and sits **inside the probe stretcher**, not in Task 4: it is optional self-study, never a class screening. The stretcher has a **hardware-free half** - watch it, answer the two questions, write down the register map and units you would need - so a student without the probe can still take it; the full half keeps the headphones-first rule before the supply goes on, and the video is about one sensor family, not a Modbus tutorial. EtherCAT uses the ETG's own 2D animation and is reframed against a shift register (SPI/I2C) on one side and RS-485 polling and TCP sockets on the other. A **hardware stretcher** hands the class's 7-in-one Modbus soil probe - the sensor family from that video - to one pod that finishes early: wire it, find the register map in the datasheet, publish seven topics, and test one number against physics.

**Why.** The protocol choice is an economic and organizational decision before it is a technical one, and a role the student did not pick makes that visible: the startup's answer and the incumbent's answer are both defensible and incompatible. Hypotheses beat a pre-filled table because the map then records what the room actually believes at the start, which is the only baseline the rest of the module can move. Reframing EtherCAT as a shift register attaches the one new idea to a bus the class has already wired, and the socket contrast attaches it to the thing they use every day. The role pair also gives the room the entrepreneurial-versus-incumbent tension in a form it can argue, rather than a paragraph it can skim.

**Consequences.** No instructor talk before the first decision; the instructor's job in the first half hour is to seed the roles and keep the attacks concrete. The map is evidence of the reasoning, not an answer key. The jigsaw timings appear as ranges in the module (5-10, 10-15, 5-10 minutes) - the one deliberate exception to the rule against time estimates in modules, because a jigsaw without a clock does not run. EtherCAT drops from a narrated multi-step explanation to one animation plus one capture; the RealPars version stays as an alternative source, not a task. The soil probe exists once, so it is a stretcher for a pod that finishes early, never a pod exercise - and it must be pre-flighted with its printed register map before it is handed out.

**Alternatives rejected.** Keep the briefing - the room reads it as the lecture it did not ask for. Pre-fill the table and let students check it - removes the discovery and the honest baseline. Screen the videos without questions - [D30](#d30) already rejected passive screening. Four roles (cloud, firmware, safety, procurement) - more setup than a 20-35 minute move can carry.

**Evidence.** Module 6 (2026-12-11); the videos table and the story canon in the [resource bank](../modules/Z-resources-bank.md); [D26](#d26), [D27](#d27), [D30](#d30). Video links and resource URLs re-verified 2026-12-11.

**Revisit when** the jigsaw overruns the first slot, or a cohort arrives already fluent in fieldbuses.

<a id="d35"></a>
### D35 - Overlay paths are measured, not assumed; no demo depends on a direct same-NAT link

**Status:** accepted for WS 2026/27, measured 2026-12-11.

**Context.** An SSH session between two class machines on the same campus felt like a modem, and the reflex explanation was CGNAT. Measurement showed something else: both hosts leave through the **same university NAT** (`.168` and `.169`), so Nebula's "direct" path is a hairpin through that NAT, losing about 40 % of the UDP at every packet size while the campus underlay itself delivers full-size 1500-byte probes with 0 % loss. TCP stalled completely (connected, `cwnd` 1.2 KB, zero bytes), and the path to the relay host was clean (0 % loss, 14.3 ms, mdev 0.37) - although no relay was configured for this host at all. A repeat hours later, same config, gave **0 % loss for sparse pings** and a 30 ms minimum RTT, yet a sustained `iperf3` flow still collapsed after two seconds with 359 retransmits and then moved nothing - so the impairment is **rate-dependent and intermittent**, and a ping is not the test. A third run with `relay: [10.100.0.1]` configured (confirmed `(relayed)` in the log) fixed the sparse loss and left the bulk stall unchanged, so the hairpin is not the whole cause; the open candidates are Wi-Fi power save on the laptop (`Power save: on`, and `rx_dropped` in six figures) and UDP policing on the campus, with a plain internet transfer from the same laptop sustaining 33 Mbit/s down and 23 Mbit/s up as the control. Eduroam also refuses inbound TCP to a client, so a direct underlay connection is not available either. The full table is in [`nebula-path-notes.md`](./nebula-path-notes.md).

**Decision.** (1) No class exercise, demo or assessment step depends on a **direct peer link between two clients behind the same NAT**; the pod router, a relay that is actually configured and advertised, or a host with a real address is the supported path, and `ssh -J` through `ulno-framework` is the documented workaround for bulk work. (2) When a link feels slow, the diagnosis order is **loss, then RTT, then MTU, then bandwidth** - measured with a sustained stream and `iperf3 -t 10`, never with a single `ping`. (3) The measurements and reproduction commands are kept in the path note so the next run does not re-litigate it, **including what is already ruled out**: MTU, bandwidth, Wi-Fi power save, and the hairpin as the sole cause.

**Why.** The overlay delivers reachability, not quality. A path that answers the handshake and moves no data costs an afternoon to diagnose if nobody knows that "connected" is not the same as "working". Naming the hairpin as the failure also explains the counter-intuitive part the class keeps asking about: the *longer* relay path is the *faster* one, because 40 % loss makes TCP a dead link while 28 ms with no loss is fine.

**Consequences.** Class demos that need reliable laptop-to-laptop transfer go through the router or the relay; pods that measure "the overlay is slow" are asked for loss before bandwidth. It is not an MTU finding: the tunnel MTU is 1300 on both ends, and the size sweep shows a flat 40 % at 56 and at 1272 bytes, so an MTU theory has to show a cliff before it is accepted. The same probe sequence still belongs in the Module 3 troubleshooting material for other paths (PPPoE 1492, home DS-Lite).

**Alternatives rejected.** Blame CGNAT and stop - it names a class of networks, not the fault. Lower the tunnel MTU to "fix" it - the sweep shows no size dependence, so that is a placebo. Force every peer through the relay by default - it adds a hop to paths that are fine (a wired pod LAN). Buy a second public address - valid in principle, out of scope for a class.

**Evidence.** [`nebula-path-notes.md`](./nebula-path-notes.md) (measured 2026-12-11, ge75 wired ↔ zbook on eduroam, vps as reference); Module 3; [D22](#d22).

**Revisit when** the class gets a second public address, when the pod routers move to a network without a shared NAT, or when zbook and ge75 are ever wired on the same LAN.

<a id="d36"></a>
### D36 - Module 7 is a framework session; the device studio moves to a coding session

**Status:** accepted for WS 2026/27, first run 2026-12-14.

**Context.** Module 6 ran an hour short and its discussion was judged too short, while the cohort's own questions kept returning to *why a framework at all*. The Tartu version of this session had the right shape: students write down what they want, then meet the frameworks, then check their own list off. The old Module 7 mixed that motivation into a fleet show, an ecosystem map, a device studio and an OTA, so the motivation was never more than a briefing paragraph, and the device studio depended on board support (StickS3, Nano C6) that did not exist yet.

**Decision.** The P slot of Dec 14 is a framework session: **Task 1** demands written alone, merged in the pod, voted into a numbered list of twelve; **Task 2** the IoTempower quickstart on one board per pod, **in parallel** with ESPHome, Tasmota and MicroPython run by the other pod members, each from its own quickstart, with the instructor circulating (OTA on the fleet, internals on request, history at the board); **Task 3** the twelve demands as rows of a matrix with evidence; **Task 4** three unmet demands plus the framework the pod would bet on. Checkpoint 2 keeps the start of BS1 and the project kickoff keeps BS2, which is why the framework work is six school hours rather than eight. **The device studio is not part of this day**: writing firmware for the StickS3 and the Nano C6 moves to a later coding session. The M5StickC Plus is the fallback board, and the S3 support being added for this run is a bonus, never a prerequisite.

**Why.** A framework is an answer to a demand, and a demand is only convincing when the student wrote it. The parallel split is the cheap part of the Tartu design that the old module threw away: one board and one hour can still teach three tools if the pod divides the work, and the report back is where the comparison happens. Separating the coding session also stops the day from depending on board support that was finished the night before.

**Consequences.** The matrix and the gap list are the evidence; the fleet study and the command appendix stay as reading. The kickoff starts from the gap list, so teams arrive with a requirement list instead of a story alone. If the quickstart overruns, the matrix shrinks to the pods' own frameworks - the gap list is never cut. Board strings are announced by the instructor, not guessed; a wrong string is a compile error, not a teaching moment.

**Alternatives rejected.** Keep the old four-task module - the motivation stays a paragraph and the studio depends on unready support. Two separate days - there is no second day in the timetable. Let every pod run the quickstart and read the other frameworks - halves the comparison for the same hour. Pre-install everything - removes the one step students must be able to repeat.

**Evidence.** [Module 7](../modules/07-fleet-management-and-iotempower.md); [`module7-session.md`](./module7-session.md); the Tartu source session (the `101 IoTempower` slides in the class-design workspace, and [`unitartu-IoT-intro-15d`](../../unitartu-IoT-intro-15d/modules/06-iot-systems.md) for the written version); [D32](#d32) for the tool-agnostic assessment.

**Revisit when** the S3 and C6 support is solid enough to fold the coding session back in, or when the cohort arrives with framework experience.

<a id="d37"></a>
### D37 - The final-day pitch is a three-part story-driven linear run

**Status:** accepted for WS 2026/27, first applied 2026-12-22.

**Context.** The final-day delivery had duplicated the pitch structure in Task 4 and the pitch section, and the old 8 + 7 minute split did not name problems or individual team tasks. Eight teams in the 180-minute P slot leave no separate fair slot: eight teams at 15 minutes plus 4-5 minutes of questions consume 152-160 minutes, while the remaining 20-28 minutes cover welcome, transitions, hand-in and wrap-up.

**Decision.** The final session is a linear run of all Project Teams, four teams per 90-minute block. Each 15-minute pitch has three short parts: play the problem (about 2 minutes), play 2-3 story-based success cases showing the built product in action including the injected fault (about 6 minutes), and architecture and internal tech diagram plus problems and what would change plus team member tasks (about 7 minutes), followed by 4-5 minutes of questions. Each presentation round stays 15 minutes plus questions, independent of the fair format. Teams set up early and stand at a short open fair while the room fills. Whether the day runs the opening fair plus linear pitches or a double fair (opening and closing) stays open and is decided on the day from timing and practice performance. The final-project rubric exposes two categories: 3 points for system functionality, resilience and documentation, and 2 points for presentation and discussion, with no half-point categories. A full presentation video is allowed; after a good live presentation, a short group artefact - for example a small clip cut from the final-day recording showing the hardware implementation - is enough.

**Why.** The story leads and the architecture supports it; combining architecture, internal tech, and problems into one section saves time while keeping the reflection, and the team-task part makes individual contribution visible. Cutting the duplicated Task 4 script saves review time and leaves one script to rehearse. An opening fair preserves the visitors' chance to inspect hardware without stealing pitch time, and the video rule keeps evidence of the hardware implementation without forcing every team to produce a polished recording.

**Consequences.** The syllabus assessment wording, timetable row, Module 8 pitch script and portfolio evidence follow this script. If eight teams run with no slack, teams must set up before the slot; the closing fair remains an option only if the linear run stays on time.

**Alternatives rejected.** A fixed double fair - too tight with eight teams; kept as an on-the-day option. Keeping the 8 + 7 split - omits problems and team member tasks. Requiring a full recording for every team - extra work when the live pitch already showed the implementation.

**Evidence.** [Module 8](../modules/08-final-project-studio.md); [syllabus](../syllabus.md); [resource bank](../modules/Z-resources-bank.md#instructor-hints).

**Revisit when** the final session gets more time, the cohort has fewer teams, or the assessment form changes to Projektarbeit.

## 3. Deliberately rejected or retired

These are not "bad ideas we never had". They are alternatives that looked
plausible and were declined for a reason. Keep the reason; it is what stops the
idea from returning as a "simple fix".

| Alternative | Why rejected | What would bring it back |
|---|---|---|
| **OSI-first lecture course** | Students learn to name layers but not to build; the legacy version had almost no hardware and no student-owned network. | A cohort with no networking vocabulary at all — then add pre-study cards, not a lecture. |
| **A bus survey in Module 2** | Low-level buses belong to Sensors & Actuators / MCU Programming; repeating them in the networking lab eats the router day. The old `TODO(instructor)` about mirroring the survey was resolved this way. | Project wiring in Modules 7–8 needs a specific bus; teach that one, on the device, not a survey. |
| **Instructor pre-flashes every router** | Flashing is easy (intermediate image, then upstream OpenWrt); pre-flashing hides the only step students must be able to repeat. Extroot is the hard part, and it still needs the student. | A cohort cannot flash at all — then pre-extroot the USB sticks, not the routers. |
| **One router per two students** | A pod is the unit of work and the unit of assessment; a shared router across pods breaks the take-home path. | Never; the hardware count is per Task Pod. |
| **Role groups in the overlay (`services`, `students`, `laptops`)** | They read like identity but act as access selectors, so a rule written with them grants a whole class of machines access to another class; that is where the “the Nebula firewall is incomprehensible” impression came from. One group per pod plus role *ranges* say the same thing with less reach (D21). | Never; a new class of machine gets a range, a new pod gets a pod group. |
| **Node-RED on the router** | 16 MB flash / 128 MB RAM; the router is a gateway and broker, not an application server. | Never. If a service must run on the router, it is Mosquitto or a small MicroPython service. |
| **Recorded Master Class demo sessions** | The old recordings are locked away and do not match the current stack; a recording cannot answer the room's question. | Never as the primary path; a short clip is acceptable only as a pre-class teaser. |
| **Chatto / a class chat tool in Module 2** | It adds an account and a service before the network works; the class already uses Discord/LMS for sharing. | A cohort that needs a persistent chat from Day 1 — then decide it at class level, not in Module 2. Revisited for Module 4 in [D24](#d24). |
| **Cloud broker as the default** | The class is local-first; a cloud broker turns a network lab into an account setup and hides NAT. | A project needs remote access before Module 3 — then use the overlay, not a public broker. |
| **Monitor mode / a second Wi-Fi adapter** | The room has one adapter per laptop, usually Windows, and no monitor-mode support; a lab that requires it fails for most students. | Every student is issued a supported adapter. |
| **Live capture streaming into a GUI** | Fragile, Windows-hostile, and it hides the analysis; the capture belongs on the router, the reading belongs offline. | Never; a live view can be a demo, not a lab step. |
| **A simulated industrial lab as the default** | No industrial hardware, and a simulation teaches the wrapper, not the bus; Module 6 is short and honest about it. | A test rig or a guest lecturer makes it real. |
| **A single monolithic workbook** | It duplicates assessment and schedule and drifts; the Tartu/initial format was replaced by README + modules. | The LMS demands one file — generate it from the sources. |
| **ILIAS as the material home** | Removed in `b5c510d`; the public repository is the material base and the LMS is the announcement channel. | The university mandates ILIAS for all course material. |
| **The container fleet as the course default** | `classroom-nodered.sh` is the Day-1 fast path, not the project environment; students need their own instance from Module 4. | The Optiplex cluster is ready and can host every pod all week. |
| **Time estimates in tasks** | They are wrong for a mixed cohort and turn a path into a timetable; the tier and **Challenging** carry the difficulty signal. | Never. |
| **Points, tiers or a "reflection logbook" in a module** | Assessment lives only in the syllabus; a second copy drifts and misleads. | Never. Link to the syllabus. |
| **Calling `iotempire-b1300-5g` a "wire"** | It is a Wi-Fi network (`192.168.114.0/24`), not an Ethernet run; the wording sent students looking for a cable. | Never; say "class Wi-Fi" or the SSID. |

## 4. Open questions

These are recorded so they are decided deliberately, not by drift. "Owner" is who
can close the question, not who is currently doing the work.

| Question | Why it matters | Current default | Owner |
|---|---|---|---|
| **Prüfungsform for the next offering**: should the class move from Hausarbeit to Projektarbeit? | The class is project-based, so Projektarbeit fits the workflow better. The current form works and the portfolio converts easily, so this is not urgent. | Hausarbeit; recommend Projektarbeit for a future offering; confirm with the Prüfungsausschuss. | Module coordinator / Prüfungsausschuss |
| **Handbook depth for line codes and spread spectrum**: is "name and place" enough? | The chosen form is a Hausarbeit, not a separate oral examination; the report argumentation can carry reference depth. If the form ever changes to a Klausur or mündliche Prüfung, this becomes a real gap. | Reference depth; no coding-theory arithmetic. | Module coordinator |
| **Optiplex cluster**: which OS, how many Node-RED instances, how is it added to Nebula, who powers it? | It is the intended home for the "own Node-RED" path and for browser-only students; without it, Module 4 falls back to laptops and the class host. | Keep as is: laptops and the class host are the fallback; the cluster is optional, not a dependency. | Instructor + IT |
| **Per-pod C++ build container on the cluster?** | It would give every student a Linux toolchain without a local compiler, but 15 more containers with shells, firewall rules, and bursty C++ builds would contend on the shared Optiplexes. | No: the rootless local capture (2026-12-10) covers the Module 6 demo; revisit only with a dedicated build host. | Instructor |
| **Chat and sharing**: is Discord the official channel, or only peer sharing? | Modules ask pods to post a shared artefact; if the channel is not official, the evidence must still be reachable in the portfolio. | LMS for official communication; Discord for peer sharing. | Instructor |
| **MicroPython IoTknit port**: does it land, and does it replace the Mosquitto-only router story? | It would make the router a first-class node and change Module 2/7; until then it is "planned, not supported". | **Closed 2026-11-23:** IoTknit is retired from the class; the router runs `umqtt.simple` ([D24](#d24)). | — |
| **EtherCAT guest slot**: who comes, when, and does the test device need a safety briefing? | The guest is the strongest part of Module 6, but it is not a dependency. | Optional slot; video + discussion if nobody comes. | Instructor |
| **Harvest assessment**: keep it ungraded and optional? | It works because it is low-stakes; grading it would turn curiosity into a task. | Ungraded, optional, never a quiz. | Instructor |

## 5. Recreation checklist

A compact path for rebuilding a similar class. Each step names the decision it
embodies, so the new instructor can see what is load-bearing.

**Before writing**

1. Get the binding module handbook and the examination regulations. Extract the
   outcomes and the examination form into a table (D1).
2. Choose the format: days, contact hours, cohort size, hardware per pod (D8).
3. Write the one question the course answers. For this class: *how do I connect
   devices that do not share a network, a provider, or a trust domain — and keep
   the system working when a link dies?*

**Assessment spine**

4. Choose the artefact (portfolio → report) and write the **syllabus first** (D4).
5. Define evidence → reflection → learning-goal argumentation. Decide the shared
   study-log rule (one keeper per pod, others link) (D4).
6. Put every point, tier and checkpoint in the syllabus only (D13).

**Module skeleton**

7. Write the learning goals per module, then add the DRAFT BOUNDARY (D3, D14).
8. Assign ★/◇; mark long/risky blocks **Challenging**; remove every time estimate
   (D3).
9. Build the story canon and one story per module; write a hook per task (D5).
10. Write the studio rhythm into the module template; make the challenge-and-task
    format the default and a separate pod study the exception (D6, D19).

**Infrastructure**

11. Choose hardware per pod, not per student. Buy one known-good spare (D8).
12. Flash and extroot one router yourself before you write the steps. Write the
    recovery notes from the failure, not from the manual (D8).
13. Decide the uplink paths and the LAN standard; make the fallback visible in the
    task (D9).
14. Place services deliberately: broker on the router, Node-RED off the router,
    overlay after the LAN (D10, D11).

**Materials**

15. Write the capture/recipe page from the real failures; keep one home for each
    recipe (D7, D13).
16. Write instructor notes for the risky sessions (extroot, Nebula, port forward),
    not just for the happy path.
17. Run `./tools/check-all.sh` before every review (D13).

**First offering**

18. Deliver Module 1, then adjust. Keep this log: add a record when a choice
    constrains future material or a rejected alternative resurfaces (D14).
19. Collect the harvest questions and turn two of them into the next revision.

<a id="appendix-a"></a>
## Appendix A — Module handbook coverage

The handbook is the binding constraint (D1). This is the working map; it is a
design aid, not a legal document. "Depth" means: **covered** = built or measured;
**reference** = explained and placed, not exercised; **partial** = named but not
practiced; **delegated** = belongs to a sibling class.

### A.1 Learning outcomes

| Handbook outcome | Where it is covered | Depth | Note |
|---|---|---|---|
| Fundamentals and application areas of IoT | Module 1; Modules 7–9 | covered | Story-driven continuum, fleet, project. |
| Name and explain the ISO/OSI layers | Module 1 §1; Module 2 §3; Module 4 warm-up; Module 6 table | covered | OSI is the dictionary, not the spine (D2). |
| Interfaces between the layers; apply them | Module 1 Task 8; Module 2 Round 5; Module 4 | covered | Measured in captures and MQTT/TCP framing. |
| Processes between layers; name the data abstraction | Module 1 Task 8; Module 2 Round 5; Module 4 | covered | Encapsulation and overhead arithmetic. |
| Overview of industrial fieldbuses, protocols, and their place in OSI | Module 6 | reference | No industrial lab (D12). |
| IoT communication standards (OPC-UA, MQTT, CoAP) | Module 4 (MQTT, CoAP); Module 6 (OPC-UA) | covered | CoAP is a comparison, not a lab. |
| Evaluate bus technologies and use cases | Module 6 comparison table + discussion; optional lab | partial | No hands-on bus comparison unless hardware is present. |
| Principles of wireless communication and standards | Module 5 | covered | Spectrum, ISM, path loss, CSMA/CA; spread spectrum is not explicit. |
| Transfer to resource-efficient IoT solutions | Module 1 Task 8; Module 5; Module 8 | covered | Overhead/power arithmetic, ESP-NOW, project. |

### A.2 Handbook content

| Handbook content | Where it is covered | Depth | Note |
|---|---|---|---|
| Introduction to IoT | Module 1 | covered | |
| Computer networking basics: terms, services, roles, media, protocols, serial/parallel, synchronous/asynchronous, direction, topologies | Module 2 §3; Module 1 | reference | The vocabulary table is the index; not every term is exercised. |
| Physical layer: media, collisions, line codes | Module 2 §3; Module 5 | partial | Line codes are named (NRZ, Manchester, OFDM), not calculated. |
| Data link: media access, addressing, error detection, rings, STP, collision domains | Module 2 §3; Module 5 | partial | STP is named and explicitly not used; rings appear as topology vocabulary. |
| Network layer: routing, broadcasting, network classes, fragmentation | Module 2 | covered | `ip route`, DHCP broadcast, MTU. |
| Transport layer: connection-oriented/connectionless, flow control | Module 4; Module 2 §3 | covered | TCP/UDP, QoS, flow control. |
| Session layer: setup/teardown, synchronization | Module 4; Module 2 §3 | covered | MQTT session; no separate session lab. |
| Presentation layer: representation and formatting | Module 4; Module 2 §3 | covered | JSON, TLS; the layer is named, not engineered. |
| Application layer: DNS, DHCP, NTP, SSH, HTTP, SMTP, POP3, FTP | Module 2 (DNS/DHCP); Module 4 protocol/port table; resource bank SSH/tunnelling | reference | SMTP/POP3/FTP are table-only by design; SSH is exercised as a tunnel stretcher. |
| IoT standards and fieldbuses | Module 6 | reference | |
| Low-level device buses (UART, I²C, SPI, OneWire) | Sensors & Actuators; MCU Programming | delegated | Not part of the networking lab (D12). |
| Wireless: spectrum, fundamentals, ISM, propagation, spread spectrum, media access | Module 5 | partial | Spread spectrum is the one named-but-not-taught item. |

**What this means.** Every handbook outcome is covered at least at reference
depth, and the class is honest about the partials. The chosen form is a
Hausarbeit, so the learning-goal argumentation carries these partials rather than
overclaiming; if the form ever changes to a Klausur or mündliche Prüfung, add
pre-study cards for line codes, spread spectrum, STP/rings and the protocol/port
table. Do **not** take lab time from the router, capture or project days.

<a id="appendix-b"></a>
## Appendix B — Where the source material lives

For a re-creator with access to the instructor's workspace:

- **In this repository:** [`full-classes/unitartu-IoT-intro-15d/`](../../unitartu-IoT-intro-15d/README.md)
  (practical ancestor), [`hsbi-databases-10d`](../../hsbi-databases-10d/README.md),
  [`hsbi-sensors-actuators-10d`](../../hsbi-sensors-actuators-10d/README.md),
  [`hsbi-MCU-programming-10d`](../../hsbi-MCU-programming-10d/README.md),
  [`workshops/mastering-iot-solutions/`](../../../workshops/mastering-iot-solutions/README.md).
- **Local only, not tracked here:** the `2026 HSBI/class-design/` workspace with
  `ingest-dest/Vernetzung-IoT/` (legacy lecture, exercises, project documents,
  module handbook), the announcement, and `workbook.orig.md`. Do not link to
  these from public material; they are context for the instructor and the agent.
- **Key commits:** `8470580` (Tartu split), `899e761` (first 10-day networking
  workbook), `b5c510d` (dedup and folder structure), `2dee0f7` (topic
  organization + Module 1 slides), `e7de39e` (router-side capture), `85ad6b5`
  (Nebula bundles), `7017adb` (Module 2 rewrite).

<a id="appendix-c"></a>
## Appendix C — Change log of this document

| Date | Change | By |
|---|---|---|
| 2026-11-10 | First version; provenance, 17 decision records, rejected alternatives, open questions, recreation checklist, handbook coverage map | Ulno + agent |
| 2026-11-10 | Closed the first-offering questions: Hausarbeit kept, Projektarbeit recommended for the next run; Module 6 evidence confirmed; B1300 isolation default and credential-ownership rule recorded; retakes handled case by case | Ulno + agent |
| 2026-11-10 | Flipped the Module 2 studio: challenge brief, theory on demand, round discussions with one person, no separate pod study; D6 revised, rollout to Modules 1 and 3–7 pending | Ulno + agent |
| 2026-11-10 | Converted Modules 3–7 to the studio rhythm; D6 accepted for Modules 2–7, Module 1 remains the exception; Module 7 fleet lab aligned with the current IoTempower `system.conf` / `node.conf` / `deploy` workflow | Ulno + agent |
| 2026-11-10 | Renamed the pedagogical gates to discussions in Modules 2–7; each round table now maps its discussion to a learning goal and theory box, following the Databases TODO | Ulno + agent |
| 2026-11-16 | D18 added: commits are instructor-only; agents leave changes uncommitted for review. Same rule as Sensors D22 and Databases D20. | Ulno + agent |
| 2026-11-17 | D19 added: Task → Subtask → Evidence, piloted in Module 3. D20 added: timetable counted in school hours; Ü/BS/P are all hands-on studio time; real dates and project kickoff on Dec 11. D11 updated for the Optiplex Node-RED cluster. | Ulno + agent |
| 2026-11-17 | D21 added: one group per pod and role ranges replace role groups; the wide student range and the cross-pod SSH it allows are an accepted, written-down relaxation with a revisit trigger. Concrete ranges and host names stay in the CA workspace. | Ulno + agent |
| 2026-11-17 | D22 added: one wide overlay prefix for every certificate. The per-role /24 plan made service hosts unreachable from routers and laptops, because a Nebula certificate's mask bounds reachability. | Ulno + agent |
| 2026-11-19 | D23 added: a pod router accepts any traffic from its own pod group and the admin/instructor groups; the D21 port list remains as a fallback. One pack per pod, because a pack is copied verbatim. | Ulno + agent |
| 2026-11-23 | D24 added: IoTknit retired from every document; Python `paho-mqtt` (pinned 2.x) on the students' machines and `umqtt.simple` on the router; Module 4's device task is a simulation (AC unit, HVAC, integrator) so the day has no hardware dependency; one overlay-only Chatto on `oldplex01` with a single firewall rule, for the MQTT-vs-chat comparison. D11's IoTknit sentence superseded, the matching open question closed, and the rejected "chat tool" row marked as revisited. Module 4 rewritten to Task vocabulary with the harvest replaced by Curiosities. | Ulno + agent |
| 2026-11-24 | Chatto deployed: v0.5.0 tarball (sha256 checked against the release digest) as a systemd unit on `oldplex01`, `http://10.100.1.1:4000`, `webserver.url` set to the overlay address, no TLS/SMTP/LiveKit, owner account via the browser wizard, defaults `Lobby`/`announcements`/`general`. `4000/tcp` from `10.100.0.0/16` added to the `oldplex01` pack and applied with `fleet ssh --policy` (host backup, `nebula -test` passed). Verified from the host, the instructor laptop, an `oldplex02` host and a Node-RED container, so the container hosts need no extra rule. Manual updated with the real asset name, non-interactive `init`, `config check` and the wizard. | Ulno + agent |
| 2026-11-25 | Chatto on `oldplex01` moved from `http://` to **TLS**, because the web client calls `crypto.randomUUID()` and browsers expose that only in a secure context: over plain HTTP the app died on an uncaught `TypeError` while the server looked healthy. `stunnel4` (`chatto-tls.service`) terminates a self-signed certificate on `0.0.0.0:4000` and forwards to Chatto on `127.0.0.1:4001`; `webserver.url` and `allowed_origins` are `https://`. Alongside: `0.6.0-beta.8` (prerelease, `0.5.0` kept for rollback), fresh data directory, operator API on `/run/chatto/operator.sock` (`RuntimeDirectory=chatto`, mode `0700`). Manual gains §2.1 (operator API), §2.2 (rollback), §2.3 (TLS and why) and the secure-context trap. | Ulno + agent |
| 2026-11-25 | D25 added: self-signed TLS inside the overlay is accepted for this run, and a public name with DNS-01 is the recorded upgrade path; Cloudflare Tunnel, a public hostname on the lighthouse, a private CA on student laptops, desktop clients and Prosody/XMPP are rejected with reasons. Module 4 gains Task 7, the MQTT-to-chat bridge in Node-RED (optional, with rate/failure reasoning and the self-signed-certificate note). | Ulno + agent |
| 2026-11-25 | Module 4 reshaped: old Task 1 (OSI map plus a second port table) removed — both tables already live in Module 1's layer goal and in the resource bank's protocol table — so there is no pre-work task any more; the surviving ideas moved into the exposure question of the bridge and into the new CoAP task. New `◇ Task 5 — Give the warehouse a CoAP door` (`aiocoap` server on the same simulated unit, one UDP port-forward on the pod router, `node-red-contrib-coap` reading it), and the bridge re-aimed at any two of MQTT, CoAP, webhook, Telegram or Discord, either direction. Core tasks renumbered 1–4; goals, challenge list, overview table, evidence and resources follow. Known debt: seven tasks is too many — combining the stretchers is on the next-run list. | Ulno + agent |
| 2026-11-25 | D26 added: student tasks state the goal and the closing question instead of the keystrokes, Module 4 is framed as an experimental day, the riskiest service has a named fallback, and the day carries four required tasks with the hardest last plus an optional open-ended hardware stretcher (ESP32/M5Stack and sensors on request, IoTempower as the fleet path). Together with the D25 row above this is the first module written in that tone; Modules 5–9 keep their current level until they are revisited. | Ulno + agent |
| 2026-11-30 | D27 added: one verified, dated primary source per task and all study in an appendix; the reference list is a verification record. Sources re-checked while writing it: the Arduino-ESP32 ESP-NOW page now documents the class API (`ESP32_NOW.h`) and PubSubClient is unmaintained, so Module 5's bridge moved to `arduino-mqtt` and its sketch now copies in the radio callback and publishes from `loop()`. D24–D26 added to the decision index; Module 5 gained the v1.0/v2.0 frame sizes. | Ulno + agent |
| 2026-11-30 | D28 added: the student-facing opener is two paragraphs (experimental character, AI pressure, Feynman-style blackboard); the question list and format live in [`ask-the-prof.md`](./ask-the-prof.md). Modules 6–9 swept against D26/D27: Module 6 rewritten to four rounds with appendices for the study and the bridge code, Module 7 to four tasks with appendices for the fleet study and the commands, Module 8 de-duplicated, Module 9's evidence list aligned. | Ulno + agent |
| 2026-11-30 | D29 added: IoTempower is one framework, not the curriculum; sustainability is a mention (Termux on a phone, Pi 4 as a lab server, Pis as fieldbus trainers), not a goal. KickCAT verified on `oldplex01`: `simulated_bus` reaches OPERATIONAL with no hardware; runbook in [`module6-kickcat-lab/`](./module6-kickcat-lab/README.md). | Ulno + agent |
| 2026-12-02 | D30 added: Module 5 opens with a short lecture and screens the two LoRa videos in class at 1.5x with German auto-subtitles, two keyword rounds and a computed link budget; pre-work rejected for this cohort. Module 5 restructured to one linear task with four moves and an answer log instead of a matrix (D19 evidence); the additional videos moved to Appendix D. | Ulno + agent |
| 2026-12-02 | D31 added after the Module 5 dry run: the hands-on half ships four prepared PlatformIO projects (`modules/module5-lab/`), students change `secrets.h` and flash; one uv + PlatformIO install per pod runs during the lecture; M5StickS3 built as `esp32-s3-devkitc-1` on the pinned `espressif32@6.12.0`; the board has no user LED (charge LED is on the PMIC), the screen is the output, M5StickC Plus is the backup. Four sketches compiled on a clean toolchain. | Ulno + agent |
| 2026-11-25 | Module 4 restructured to the instructor's final shape: **four core tasks, no stretchers, no pre-work** — (1) an HTTP endpoint in Node-RED fed by `curl` and then Python, with the "who had to know whom" question as the pivot; (2) the MQTT deep dive — tree without a `pod<NN>` prefix (each pod owns its broker, so the prefix confused more than it taught), QoS 0/1/2, retain, the will, and a closing security question; (3) a little CoAP, laptop-to-laptop first and then through one UDP forward; (4) **the bridges, at least three, one in reverse**, as the centerpiece of the day. The day is explicitly framed as experimental, with under-specified steps and a standing invitation to log what breaks. The topic-prefix discussion survives as a one-line design question in Task 2. | Ulno + agent |
| 2026-11-25 | Vocabulary fixed in Module 4: **`door` keeps its Module 2 meaning** — a deliberate opening in NAT or firewall (Round 7, "One door") — and is no longer used for protocols or for task options. MQTT, CoAP, a webhook and a bot are **interfaces**, a port forward is a **way in**, and a task option is just an option. The CoAP reference lab went from "two doors" to "two interfaces". | Ulno + agent |
| 2026-12-05 | D32 added: fleet capability is assessed tool-agnostically; Module 7 becomes a fleet demo, ecosystem map, device studio, and one OTA. Syllabus goal 8, must-have 6, and the rubric lose the brand; IoTempower stays the demo and one option. Tasmota v16.0.0 (ESP32-C6 binary, Berry), ESPHome, Home Assistant, openHAB, and FHEM mapped with licenses in the resource bank; the licenses and Tasmota development state were checked on 2026-12-05. | Ulno + agent |
| 2026-12-11 | D33 added: the project kickoff moves from the end of Module 6 to Dec 14 after Module 7 and Checkpoint 2; Dec 11 is Module 6 both slots; the build starts in the remaining BS time or on Dec 15. Syllabus timetable, Module 6/7/8 course placements, module index, and the assessment checklist updated. | Ulno + agent |
| 2026-12-11 | D34 added: Module 6 drops the briefing for a startup-versus-machine-builder jigsaw whose debrief fills the protocol map as hypotheses; every video in the module carries a note-taking instruction and two questions; EtherCAT is reframed against shift registers and sockets and uses the ETG's 2D animation. All Module 6 links re-verified, three broken ones fixed (ICSNPP `tests/traces` path, Wireshark EtherCAT page, Modbus spec index), and the story canon gained Röstwerk Gütersloh. | Ulno + agent |
| 2026-12-11 | D35 added: measured overlay path between two campus clients behind the same NAT - 40 % loss at every packet size, TCP stalls completely, relay clean; no class demo depends on a direct same-NAT link, and **loss comes before RTT, MTU and bandwidth** in the diagnosis order. Numbers and reproduction commands in [`nebula-path-notes.md`](./nebula-path-notes.md). | Ulno + agent |
| 2026-12-12 | D36 added: Module 7 becomes a framework session (demands, parallel quickstart, matrix, gap list) and the device studio moves to a later coding session; Checkpoint 2 and the kickoff keep their slots. New [`module7-session.md`](./module7-session.md); module, index, syllabus and README updated. | Ulno + agent |
| 2026-12-13 | Module 9 merged into Module 8 as the final-project studio: one module covers kickoff, build, harden, rehearse, pitch, submission and wrap-up, with a fifth learning goal for the report hand-in. Module 9 kept as a redirect stub; syllabus timetable and project spec link, module index, prompt bank, README, and Module 1 pointer updated. | Ulno + agent |
| 2026-12-20 | D37 added: the final-day pitch is a concise three-part story-driven linear run (problem, 2-3 success cases, architecture/internal tech/problems/team member tasks), with no separate team-task slot; each round stays 15 minutes plus 4-5 minutes of questions whatever the fair format (opening fair + linear or double fair), which stays open until the day; the rubric merges system, resilience and documentation into 3 points and presentation into 2; a full presentation video is allowed, and after a good live pitch a small group artefact clipped from the final-day recording is enough. Module 8, syllabus, slide, and instructor hints updated. | Ulno + agent |
