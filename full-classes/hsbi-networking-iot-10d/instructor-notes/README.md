# Instructor Notes - Networking and IoT Solutions

Operational notes for teaching the class. They are kept in the open on purpose:
students can see how the course is run, and co-teachers can reuse the setup. The
**binding** rules remain the RPO/SPO, the module handbook, and the
Prüfungsausschuss.

[← Course workbook](../README.md) · [Syllabus](../syllabus.md) · [Module index](../modules/00-index.md)

| Note | What is inside |
|---|---|
| [Architecture decisions](./00-architecture-decisions.md) | Why the class is shaped this way: provenance, decision records with alternatives and reversal triggers, rejected ideas, open questions, recreation checklist, module-handbook coverage |
| [TODO](./TODO.md) | The next-run backlog, led by the main design debt: relieve the class from AI over-specification and bloat so discovery, engagement, and own research have room |
| [From Databases](./from-databases.md) | A gift from the Databases class at the end of its first run: six things to copy first, a TODO backlog, what not to copy, and the questions the two classes should close together |
| [Assessment & operations](./00-assessment-and-operations.md) | Assessment form, milestone plan, submission hygiene, group accountability and sign-off template, re-examination, privacy, AI assistance |
| [Nebula session](./nebula-session.md) | Preparing the lighthouse, class CA, bundles, handout, in-session recovery, cleanup |
| [Nebula path notes](./nebula-path-notes.md) | Measured 2026-12-11: two clients behind the same campus NAT lose 40 % at every packet size while the relay is clean, why that is a hairpin and not MTU, and the four commands to reproduce it |
| [Chatto session](./chatto-session.md) | The class chat on `oldplex01`: single binary, port 4000 over the overlay, TLS with a self-signed certificate, the one firewall rule, rooms, accounts, and the optional MQTT bridge |
| [Module 4 CoAP lab](./module4-coap-lab/README.md) | The reference `coap_unit.py` for Task 3: one state, two interfaces (MQTT and CoAP), three tests from the pod LAN to the cluster, and the traps that cost an afternoon |
| [Module 5 session](./module5-session.md) | The theory block: the ask-the-prof collision, projector vs 15 streams, subtitles at 1.5x, the three arithmetic traps, the order of sacrifice |
| [Module 6 session](./module6-session.md) | The jigsaw run sheet: role split across 12 pods, the five-minute decision, the cross-attack, the three-voice harvest, the appendix rule said out loud, and the two operational notes (no live EtherCAT demo unless asked, one probe at a time) |
| [Module 7 session](./module7-session.md) | The framework run sheet: the day at a glance across P + BS + BS, the three roles (quickstart, and one other framework each), what to prepare the night before, the instructor's three moves (OTA, internals, history), and what to listen for |
| [Module 6 KickCAT lab](./module6-kickcat-lab/README.md) | EtherCAT without hardware: the verified build and run of KickCAT's `simulated_bus` (master reaches OPERATIONAL), the ESI and TAP traps, the 10-minute exercise, and the Raspberry Pi recipe |
| [Pi lab](./pi-lab/README.md) | The 15× Pi 4 fleet (deferred to next-run review): DietPi image, one baked golden master, per-card identity, the IoTempower/Node-RED/Mosquitto traps, and the Mon–Fri burn-in checklist |
| [Ask the prof](./ask-the-prof.md) | The blackboard hour behind the student-facing opener: format, the four questions, the Feynman reference and its warning, and what not to do |
| [Announcement - Ask the prof](./announcement-ask-the-prof.md) | The week-of email/LMS post that invites the questions and names the learning-goals-are-the-contract rule |
| [Announcement (DE)](./announcement-ask-the-prof.de.md) | German version of the same post for the German-speaking class; the international pod gets the English one |
| [Collecting portfolios](./portfolios.md) | The one-click template link, the invite rule, bulk-accepting invitations and cloning repositories |

Technical hints that are useful to students (capture points, router quirks,
troubleshooting) live in the [resource bank](../modules/Z-resources-bank.md#instructor-hints);
this folder holds the course-operation side.
