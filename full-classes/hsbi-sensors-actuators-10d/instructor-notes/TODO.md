# Future work — TODOs for the next run

> Working list, written during the first run (WS 2026/27). Nothing here is a promise; it is the memory of what we noticed and did not have time to fix. Tick items as they land, and add the observation that motivated them — a TODO without a reason gets dropped.
>
> **Decisions are not made here.** The reasoning, rejected alternatives, and reversal triggers live in the [architecture log](./00-architecture-decisions.md). Each item below names the decision that owns it (`D…`) or the open question in §4. If a TODO turns out to be a design choice, write the record there and leave only the action here.

[All instructor notes](./README.md) · [Architecture decisions](./00-architecture-decisions.md) · [Syllabus](../syllabus.md) · [Module index](../modules/00-index.md) · [Networking TODO](../../hsbi-networking-iot-10d/instructor-notes/TODO.md) · [Databases TODO](../../hsbi-databases-10d/instructor-notes/TODO.md)

## Discrepancy watch

Read this before the next redesign. These are places where this file, the architecture log, the module files, or the sibling classes disagree. Do not fix one side locally; close the question in the architecture log first.

| # | Discrepancy | Owner | Meanwhile |
|---|---|---|---|
| 1 | **Reports per pod vs. per student, and the Leistungsnachweis.** Working interpretation: the individual portfolio with its checkpoint evidence is the Leistungsnachweis; the pod report and the project presentation are the Modulprüfung. Not confirmed. | [D4](./00-architecture-decisions.md#d4), [D9](./00-architecture-decisions.md#d9), [D13](./00-architecture-decisions.md#d13), [Q2](./00-architecture-decisions.md#4-open-questions) | Keep the pod report and the contribution note; do not state a Leistungsnachweis rule beyond the syllabus. |
| 2 | **Three pod pairs, 4–5 rows.** Two pods aim for 4–5 decision-sheet rows, but there are three pairs and four or five tanks. | [D9](./00-architecture-decisions.md#d9), [D12](./00-architecture-decisions.md#d12), [Q3](./00-architecture-decisions.md#4-open-questions) | One pair takes two tanks; the class table keeps the rows comparable. Write the assignment on the class table. |
| 3 | **One shared binary capacitive sensor.** The module, syllabus, and instructor note say shared; students may queue for it. | [D10](./00-architecture-decisions.md#d10), [D12](./00-architecture-decisions.md#d12), [Q4](./00-architecture-decisions.md#4-open-questions) | Mark it shared and plan a pass-around; do not imply one per pod. |
| 4 | **Analog soil/humidity probe role.** It is a concept test, not food-safe, and unstable in splashes/moving water. | [D10](./00-architecture-decisions.md#d10), [Q5](./00-architecture-decisions.md#4-open-questions) | Use it for waste/bilge/dirty water or a side test; keep it out of drinking water and fuel. |
| 5 | **No DIY foil/capacitive liquid sensor.** Foil survives only as an optional touch side idea. | [D10](./00-architecture-decisions.md#d10) | Keep the liquid path free of foil; the optional MPR121/touch note is the only place it belongs. |
| 6 | **Node-RED is optional.** The module does not require it; the global README/syllabus list it for Module 8 and the final project. | [D10](./00-architecture-decisions.md#d10), [D14](./00-architecture-decisions.md#d14), [Q8](./00-architecture-decisions.md#4-open-questions) | Say “choose your visualization” in the room; Node-RED is a Module 8/final-project option. |
| 7 | **Scale calibration.** The scale check is two readings plus an optional third; the tank table still has empty/half/full. | [D11](./00-architecture-decisions.md#d11), [Q6](./00-architecture-decisions.md#4-open-questions) | Keep the two-reading check; the tank table is a different curve. |
| 8 | **Checkpoint timing.** The email and instructor note say about 15 minutes per pod; the module carries no time estimate. | [D13](./00-architecture-decisions.md#d13), [Q7](./00-architecture-decisions.md#4-open-questions) | Keep the timing operational; do not add it to the module. |
| 9 | **Old Module 4 archive.** It is instructor-only, but its links and story canon still need care. | [D15](./00-architecture-decisions.md#d15), [Q9](./00-architecture-decisions.md#4-open-questions) | Keep it out of the student index; check links when the module changes. |
| 10 | **Vocabulary rollout.** D21 settles Task → Subtask → Evidence, but Modules 1–4 still say Studio/Round and use letter tasks; only Module 5 is converted. | [D21](./00-architecture-decisions.md#d21) | This run: keep the old wording and add bracketed task numbers to the main dividers. Next run: full refactor (see the structural TODO). |
| 11 | **M5StickC-S3/BMI270.** The IMU/display path depends on the StickS3 count and the BMI270 library. | [D10](./00-architecture-decisions.md#d10), [Q11](./00-architecture-decisions.md#4-open-questions) | Verify the count and a known-good M5Unified/BMI270 build before the session. |
| 12 | **Environment coverage.** Module 4 no longer has BME280/DHT22 as a core lab; Module 3 covers T/RH. | [D8](./00-architecture-decisions.md#d8), [Appendix A](./00-architecture-decisions.md), [Q12](./00-architecture-decisions.md#4-open-questions) | Keep Module 3 T/RH and the final-project option; confirm the handbook does not require a dedicated environment lab. |
| 13 | **NTC story vs. hardware.** Module 3 uses the NTC only as the failed prototype; the kit has no NTC. | [D7](./00-architecture-decisions.md#d7) | Keep the story; make sure students do not search for an NTC they will not find. |
| 14 | **Semester.** The handbook and the LMS calendar say *5. Semester*; the syllabus said *6th* and now names none. | [Q13](./00-architecture-decisions.md#4-open-questions) | Confirm 5 vs 6 with the Prüfungsamt; then add it back in the syllabus in one place. |
| 15 | **Language.** The handbook says *Sprache: deutsch*; the workbook is English with bilingual delivery. | [D16](./00-architecture-decisions.md#d16), [Q14](./00-architecture-decisions.md#4-open-questions) | Keep the bilingual delivery; record the deviation, do not translate. |

**Resolved 2026-11-15:** Module 4 handbook coverage (Q1/D8) — the handbook lists sensor principles as examples, not a fixed catalogue, and permits the Kombinationsprüfung. The liquid challenge stands; triangulation, gyroscope, and hydrostatic pressure are reading homework in Module 8 (D18).

## Before the next semester (reset)

- [ ] **Close Q2 and the Leistungsnachweis definition with the Prüfungsausschuss.** Q1 is settled (the handbook lists examples, not a catalogue). Confirm what counts as the Leistungsnachweis and whether the Module 4 pod report satisfies the individual portfolio (D4, D9, D13).
- [ ] **Re-run `./tools/check-all.sh`** from the repository root before the first session.
- [ ] **Check every run sheet against the 180-minute day.** A normal day is two 90-minute blocks; an older run sheet that assumes one 90-minute block leaves half the day unplanned (D20).
- [ ] **Check the DRAFT BOUNDARY positions** against what was actually taught. Move each boundary to the first genuinely provisional section, not to the end by habit (D17).
- [ ] **Re-check the session mapping and hardware counts** against the real semester calendar: six pods, twelve students, three multimeters, three scales, one shared binary capacitive sensor (D12).
- [ ] **Refresh the story numbers and canon** — Klimapark 0.8 °C vs. 2.2 °C; Nordwind/Cuxhaven; Hither & Yon; no invented names in the canon (D5).
- [ ] **Render the Session 1 slide deck** and check the page count against the number of slides.
- [ ] **Prepare the Module 4 class table, test cards, and email.** The email should say what to bring, the sensor menu, the visualization freedom, and the first-checkpoint/portfolio expectation (D13).
- [ ] **Check the old Module 4 archive links** and its banner; it stays instructor-only (D15).

## Structural ideas to weigh

Proposals, not decisions. Prototype them as outlines before touching the module files.

- [ ] **Compress Days 5–7 into two modules.** Merge Module 7 (motors plus the reading on fluid, thermal, and unconventional actuators) into Module 6, and move the animation and sound parts of Module 6 into Module 5. The liquid challenge showed that one story plus a decision sheet beats a catalogue; three actuator days may be more than the outcomes need. Cost: Module 6 becomes a long day (animation + motors), and Module 5 gains animation — but Module 5 is now the evaluated guided session, so weigh whether it can absorb animation at all. Keep Module 7 as the fallback until the compressed version has been taught once (D6, D17, D19).
- [ ] **Check handbook coverage after the compression.** Outcome 4 (mechanical, thermal, optical, unconventional) must still be evidenced; the five-family table in Module 7 is the current evidence (D18, Appendix A).
- [x] **Decide the Module 5 format after the evaluation.** Done 2026-11-18: evaluation positive, every pod controlled the strip, two pods built Tetris-like games with phone hotspots and a piezo. Keep the guided walkthrough for an observed session; Module 6+ uses the open studio (D19).
- [ ] **Rework every class around one open challenge plus a hints appendix.** Keep the learning goals and the story; replace the task ladder with a short, deliberately vague challenge that admits several solutions; move the old tasks, theory, recipes, and pointers into an appendix of hints and resources. Module 4 is the model; Module 5 is the first test. The risk is vagueness without a comparable artefact — fix one required artefact per challenge (decision sheet, demo plus power table) before rewriting. Do this after the current run, not during it (D17, D19).
- [ ] **Roll out Task → Subtask → Evidence to Modules 1–4.** Module 5 is the reference (D21), and Module 7 is the second model: Tasks 1–4 with `Proves:`/`Produces:`, a standing `Log it`, a “Why this works” close, and the theory moved to Appendix A. Next run for 1–4: rewrite each main divider as `Task N — <outcome>`, add `Proves:`/`Produces:`, make the log a standing `Log it` line, fold the letter tasks (A/B) into a closing exchange task, and drop Studio/Round as activity names. Do the same in the Databases and Networking workbooks, whose TODOs point back here.
- [ ] **Sweep Modules 1–4 for jargon before action.** Module 7 is the worked example of the opposite: every step starts with something to do and the name arrives after the observation — the servo sweep teaches pulse width, the chatter teaches hysteresis, `write(0/90/180)` teaches the three positions, and “read it back on a phone” comes before “publish/subscribe”. Do the same pass over Modules 1–4: where a step names something the student has not touched, move the name to the sentence after the observation, and let the library example teach the behaviour where it can. Fold it into the Task → Subtask rollout above — it is the same edit pass.
- [ ] **Make AI-first explicit in every challenge.** The evaluation expects AI-first teaching; Module 5 uses the loop prompt → draft → verify → commit, with the repo as the deliverable. Decide the pattern for the other modules: what the AI drafts, what must be verified on hardware, and what is committed (D14, D17, D19).
- [ ] **Consider moving the connectivity block earlier.** D26 puts it in Module 7 (Day 7): MQTT to a public broker, ESP-NOW, or a web server on the ESP. Two candidates for earlier: Module 2, as the first link that “just works” beside I²C/SPI, and just before the Module 4 liquid challenge, where one node at the tank and one at the bench makes the setup considerably easier. Prototype one use before moving it; the block stays optional play either way.
- [ ] **Re-scope the pod studies.** Modules 5–7 now work because class time goes to hardware: Module 7's theory moved to Appendix A and is checked in a round-robin. Modules 1–4 still front-load a pod-study block. Review each against (a) what the Prüfungsordnung requires to be covered, (b) what was actually practised in class, and (c) what can move to **mandatory reading** with a short check — Module 7 is the model. Anything not touched on the bench becomes an appendix, with one sentence in the module saying so.

## Timetable change (D23)

- [ ] **Keep contact hours in school-hour units.** 48 school hours = 36 clock hours (16 Übung + 16 Praktikum + 16 betreutes Selbststudium). Publish the annual 90/180-minute slot pattern from the LMS; do not derive a fixed block count from the day table. The 22-block/44-hour/33-clock-hour model was a miscount (a 90-minute slot is two 45-minute school hours). WS 2026/27 in 90-minute units, counting the supervised-self-study slots: day 1 = 2, day 2 = 3, days 3–6 = 2, days 7–9 = 4/3/4.
- [ ] **Confirm the last day of the examination period (*Prüfungszeitraum*) and publish it.** The portfolio and the video are due on that day. It is fixed by the Prüfungsamt/HSBI examination schedule, was communicated by email, and is announced in the LMS; it cannot be derived from the module handbook. Check it at the start of term and repeat it in the Day 9 run sheet and the Part 1 submission note.
- [ ] **Announce the two project tracks and the video artifact in the first session.** Track A (self-contained + System Boundary Document) is the default; Track B (MQTT + dashboard) is optional. The 5–10 minute video is the default artifact; the instructor may waive it after a strong live pitch.
- [ ] **Run the Day 7 and Day 8 run sheets once for real** and check the block timings against the room. The sheets exist ([Module 7](./08-module-7-studio.md), [final project](./09-final-project-support.md)), but the CP2 lane count, the three motor builds, the connectivity lab, and the kickoff-plus-clinic block are untested.
- [ ] **Check the merged Module 8 after the first run (D26).** Is one module the right size for Days 8–9? Does the clinic still happen when it is Task 2 of seven instead of a module of its own? If it does, delete the three stubs next run.
- [ ] **Pre-flight the connectivity lab.** Confirm from the teaching room that a public broker answers on port 1883, that a phone hotspot works, and that two boards are flashed for ESP-NOW and one for the web-server demo. Reserve the OpenWrt routers — they are for the final project only, and a team that wants Track B must ask on Day 8.
- [ ] **Keep one checkpoint: CP2 on Day 8 over Modules 4–7.** Run it as a lane during the Module 8 clinic, not as a block that stops the room. There is no CP3; Module 8's boundary document is checked at the Day 9 rehearsal. Do not reintroduce a Day 7 checkpoint — Day 7 is the only three-session content day in the course (D23).
- [ ] **Hold Day 8's freeze rule.** The system works end to end and is measured by the end of Day 8; Day 9 is polish, rehearsal, feedback, and at most one extra feature tried on top of the tagged Day 8 build - a failed try is a fine pitch item. If teams treat Day 9 as a rebuild day, the walkthroughs collapse.
- [ ] **Review the 2.7 note after the first run.** It is an instructor judgment for an overall 3.0 with an exceptionally shaped portfolio; if it is used, record the case and decide whether it belongs in the table. The fine 20-point table with 1.3, 1.7, and 2.3 is the reference the Databases and Networking TODOs point to; keep it here when they align.

## Module 6 — LED panels, sound, play

- [ ] **Pre-flight the reference project.** Flash [`module6-panel-lab/`](./module6-panel-lab/README.md) on the actual panel + 5 V 4 A supply + MH-ET LIVE ESP32 MiniKit + M5StickC-S3; photograph the wiring; keep a known-good `task1-panel/` for the session (D24).
- [ ] **Decide the link default on evidence.** The 2026-11-25 run had both links working — one pod on UART, one on ESP-NOW — and ESP-NOW felt easier because there is no wiring to get wrong. D25 now makes ESP-NOW the class's preferred link, but Module 6 keeps UART as its default for this run because the module, the reference lab and the run sheet are built around it. Next run: move Module 6 to ESP-NOW and keep UART as the documented fallback (D24, D25).
- [ ] **Keep the library's own example as the first-light route.** Bootstrapping from the online matrix example worked better than a custom sketch, and it gives Task 1 a no-AI path that cannot be blamed on the agent.
- [ ] **Measure the current at the cap.** During the 2.5 s white hold at `MAX_BRIGHTNESS` 96 on the 4 A supply, record the panel current, then set the cap from that number (D24).
- [ ] **Confirm the corner frame** on the class panel: four 6×6 corner blocks, the red ramp pointing right, the green ramp pointing down.
- [ ] **Decide the wire-pulling rig.** Run Task 1's signal-removal experiment on the instructor rig or a spare panel, not the only working class panel.
- [ ] **Optionally pin the HUB75 library** in `panel/platformio.ini` to a known commit for reproducible builds.
- [ ] **Pack the game options.** Motors, DC motor shields, servos, joystick dev boards, piezos, and the Adafruit I2S amp + speaker modules if they arrive. The Module 5 run showed the creative payoff; Module 6 makes the play task mandatory (D24).
- [ ] **Move the Module 6 `DRAFT BOUNDARY`** after the first run, once the two-controller default and the play task have produced evidence.
- [ ] **Check the StickS3 PlatformIO recipe.** `board = esp32-s3-devkitc-1`, USB CDC flags, M5Unified; the board is not officially supported (M5 docs).

## Module 7 - motors and connectivity

- [ ] **Buy a bag of flyback diodes (1N4007) as good practice - and say why they are optional on this rig.** Every run so far, including 2026-12-02, powered the locks through the relay module alone and nothing failed: the contact arcs briefly and clamps the coil's switch-off spike, so a 12 V solenoid on a relay survives bare (Task 3 now says this). The diode only becomes mandatory when the switch is a MOSFET. Keep diodes in the cupboard so the recommendation has a physical example behind it, and so the MOSFET route can be demonstrated rather than asserted.
- [ ] **Try the white-cane distance tactor as the Task 2 challenge.** Seen in class 2026-12-02: pods sweeping an ultrasonic ranger on a servo and having a good time with it. A student in a makerspace (GMU, Techshop) built exactly this loop as a cane add-on with one SG90, one ultrasonic ranger, and an Arduino - the servo moves a small lever under the user's finger, so the hand feels how far the next obstacle is. It is the module's whole sensor -> actuator loop in a form students recognise, it needs only kit the room already has, and it keeps the same evidence (control rule, hysteresis, safety interlock). Build it as the front rig's story before the next run; if it lands, it can replace the gate example in Task 2 or become the open end of the day.
- [ ] **Decide the cane tactor's control shape before the rig is built - and ask it again at the rerun.** Does the lever track the absolute distance, or only cross into three zones (far / mid / near)? Absolute tracking is the better demo, but it needs the servo to settle faster than the ranger sweeps, and it deletes the hysteresis Task 2 is meant to teach. Three zones keep the hysteresis and run on a slow servo. If the pods are to answer it themselves, write the zone question into Task 2 and keep both answers as valid designs.

## Module 3 carry-over

- [ ] **Keep the NTC in the story, not the kit.** The failed prototype explains the problem; the LDR, DS18B20 sealed probe, and potentiometer are the bench (D7).
- [ ] **Keep the DS18B20 connector dry.** The probe is sealed; the cable connector is not. Warm water, not boiling; no bags needed (D7).
- [ ] **Keep the DHT11 optional and dry.** It is a ±2 °C comparison, not a frost sensor; it does not go into water or the field transect (D7).
- [ ] **Prepare the water and the field transect.** Cold water from freezer bottles; hot water from the kitchen mixed warm; a dry tray; a fall outside spot with the long probe cable (Module 3 studio).
- [ ] **Pair pods for the three multimeters.** One meter per pair; swap at the round boundary.
- [ ] **Watch the resolution-vs-accuracy confusion.** `setResolution()` may look like it does nothing at constant temperature; check `getResolution(address)`, take a new conversion, and test a second probe (clone).
- [ ] **Keep the dead-band and filter sub-tasks optional.** They are good stretchers, not additional core tasks.
- [ ] **Keep Module 3 at two 90-minute slots.** In WS 2026/27 the day held two slots (04.11) and the three rounds still fitted; keep the briefs tight and move the log work into self-study. Do not re-expand to three blocks (D6).

## Module 4 carry-over

- [ ] **Two pods aim for 4–5 rows.** Not one row per pod. One pair may take two tanks; the class table keeps the rows comparable (D9).
- [ ] **Keep the decision sheet as the spine.** Binary/threshold/continuous/hybrid; the mode is the design choice (D9).
- [ ] **Use hybrid deliberately.** Continuous + binary failsafe, or staggered binary with float/reed switches at different heights. Do not imply several DIY capacitive levels (D9, D10).
- [ ] **Use the real sensor set.** ToF, ultrasonic, HX711 scale, Hall + float, analog soil/humidity probe (open/sealed/needle), binary capacitive water sensor (shared), light barrier, reed/float, M5StickC-S3 IMU. No foil/DIY capacitive liquid sensor (D10).
- [ ] **Try more than one analog soil/humidity probe form.** Open, sealed, and needle probes respond differently; the analog probe is a concept test, not a food-safe drinking-water sensor, and splashes/movement make it unstable (D10).
- [ ] **Use the binary capacitive sensor as a presence/threshold device.** One shared unit; check nearby objects, splashes, and threshold adjustment (D10, D12).
- [ ] **Keep the clear-water/ToF and slender-bottle/ultrasonic failures.** Clear drinking water often defeats ToF; ultrasonic usually works, but a slender bottle can give echoes. Foam is worth trying, not the main failure case.
- [ ] **Keep the scale check simple.** 0 g tare + one known mass; a third known mass (even a phone's published weight) is an optional check; the tank table stays at empty/half/full (D11).
- [ ] **Keep visualization free.** Screen, OLED, LEDs, serial plotter, collage of plots; Node-RED is not required (D10).
- [ ] **Keep reports per pod + contribution note.** The class table is shared; the report is the pod's argument; each student links it and states their contribution (D9, D13).
- [ ] **Run the checkpoint at the bench.** About 15 minutes per pod while students work; do not stop the room for a presentation (D13).
- [ ] **Send the student email today.** Ask the co-instructor to scrounge the shared materials; use the “We need — look at home” framing (D12).
- [ ] **Keep the gallery walk.** Each two-pod group shows its 4–5 rows, the demo, and the transfer story; another pod asks one question.

## Documentation and consistency

- [x] **Link the ADR and TODO from the instructor-notes index** — done 2026-11-15; keep the class README and index pointers current as files move.
- [ ] **Keep one fact, one home.** Principles, formulas, datasheets, and troubleshooting live in the [resource bank](../modules/Z-resources-bank.md); teaching hints and answer keys live in the instructor notes; assessment lives in the [syllabus](../syllabus.md) (D14).
- [ ] **Keep the liquid-level principles table current.** The analog soil/humidity probe and binary capacitive water sensor replaced the foil/DIY capacitive row; the hybrid note uses float/reed switches; the hydrostatic-pressure row is the industrial default (D10, D18).
- [ ] **Keep the reading homework current.** The Module 7 five-family table and the Module 8 pressure/triangulation/gyroscope block carry the handbook examples that are not on the bench (D18).
- [ ] **Keep the story canon current.** Module 4 adds Nordwind, Hauke Petersen, Imke Thomsen; Hither & Yon stays in the origin note, not the fictional canon (D5).
- [ ] **Keep the old Module 4 archive valid.** Links, banner, and instructor-only status (D15).
- [ ] **Keep the module text free of assessment rules** — no points, grades, checkpoint rules, or time estimates (D4).
- [ ] **Update the index, syllabus, and README** whenever Module 3/4 changes; do not leave the old Module 4 filename in the student path (D8, D14).
- [ ] **Keep the repository [`AGENTS.md`](../../../AGENTS.md) current.** It holds the cross-class agent rules (git, edit tools, privacy, language, vocabulary, validation); the three HSBI ADRs point to it instead of repeating them. When an ADR adds a cross-class rule, add one line there and link the record. Do not copy ADR prose into it (D21, D22).
- [ ] **Remove the obsolete running-node-test link.** The mega `setup.cpp` catalog moved to `examples/obsolete/running-node-test/` in IoTempower; the command reference (`doc/node_help/commands.rst`) now documents every device it listed. Replace any link to `https://github.com/iotempire/iotempower/blob/master/examples/running-node-test/setup.cpp` (the live copies are in the `class-design` workbook) with the command reference.

## Infrastructure and hardware

- [ ] **Check the scale kit.** Three HX711 scales with one known calibration mass each (e.g., 50 g; a second weight is optional); known-good HX711 wiring; dry trays.
- [ ] **Check the multimeters.** Three shared meters, one per pair; known-good leads.
- [ ] **Check the M5StickC-S3/BMI270 units.** Count them, verify a known-good M5Unified/BMI270 build, and decide how to share if short (D10).
- [ ] **Check the sensor kit.** ToF, ultrasonic, Hall/magnet/cork, analog soil/humidity probes (open/sealed/needle), one binary capacitive water sensor, light barriers, reed/float switches.
- [ ] **Check the consumables.** Trays, towels, ruler, funnel, labels, cardboard, scissors, glue, tape, salt, dish soap, coffee grounds/soil/paper, bottles/cups, oil waste bottle, no glass.
- [ ] **Check the room.** Bench space for six pods, a dry side for electronics, a water/oil cleanup plan, and a place for the shared class table.
- [ ] **Check the slide deck and PDF.** Render Session 1 and Module 5; confirm the page count matches the slide count.
- [ ] **Keep the Module 5 tooling reference current.** The `uv`/`pio` commands, the Zed/VS Code snippets, the board ID (`mhetesp32minikit`), and the AI model/credit guidance age quickly; check them before the next run (D14, D19).

## Communication

- [ ] **Check before every module whether a prep email is needed.** Some modules need nothing; Module 4 (materials) and Module 5 (toolchain, GitHub Education, AI access) do. If yes, add the draft to this folder and send it at least two days before.
- [ ] **Send the Module 5 prep email before Day 5.** `pio` via `uv` in the editor terminal, an AI assistant signed in (Copilot via GitHub Education, Claude, DeepSeek, or `opencode`; GitHub Education optional) ([draft](./06-module-5-student-email.md)).
- [ ] **Send the student email** with the bring list, the sensor menu, the visualization freedom, and the portfolio/checkpoint expectation (D13).
- [ ] **Ask the co-instructor to scrounge** the shared materials: trays, towels, ruler, funnel, labels, cardboard, scissors, glue, tape, salt, dish soap, coffee grounds/soil/paper, extra bottles/cups (D12).
- [ ] **Remind students to polish their portfolios** before the first checkpoint; the checkpoint verifies Modules 1–3 at the bench.
- [ ] **Do not state a Leistungsnachweis rule** beyond the syllabus until Q2 is confirmed; the working interpretation lives in the ADR (D4).
- [ ] **Say explicitly that Node-RED is not required in Module 4.** Visualization is the pod's choice; Node-RED belongs to Module 8/final project (D10).
- [ ] **Announce the class table and the two-pod unit.** Students should know they are filling 4–5 rows together, not one row each (D9).

## Observations, not decisions

These came out of the first run and were not resolved. Anything that becomes a decision moves to the architecture log §4 and gets a record; do not leave it here as a permanent question.

- Did the one-goal/decision-sheet structure reduce the “what are we actually doing?” confusion?
- Did two pods actually fill 4–5 rows, and how did they split the tanks?
- Did the hybrid/failsafe and staggered-binary idea land, or did students default to one sensor per tank?
- Did the analog soil/humidity probe help as a concept, or did splashes/movement make it too unstable to use?
- Did students try more than one probe form (open/sealed/needle), and did the forms differ enough to discuss?
- Did the shared binary capacitive sensor work reliably, and did it false-trigger on nearby objects or splashes?
- Did the clear-water/ToF and slender-bottle/ultrasonic failures produce the intended “the principle decides” insight?
- Did foam add value, or did it distract from the clearer failure cases?
- Did the two-reading scale check suffice, or did the tank table need more points?
- Did the no-Node-RED visualization freedom produce good local displays/collages, or did students wait for a tool?
- Did the report-per-pod + contribution note work, or did one student carry the report?
- Did the bench checkpoint fit into the two sessions without stopping the room?
- Did the class table make the results comparable across pods?
- Did the “We need — look at home” framing work better than a you-bring/we-provide split?
- Did anyone use the old Module 4 archive as an instructor alternative?

## Deliberately not in this TODO

- Reintroducing foil/copper-tape DIY capacitive sensing into the liquid path. It was a touch idea, not a liquid method (D10).
- Making Node-RED a Module 4 requirement. It belongs to Module 8 and the final project (D10).
- Adding time estimates to modules. Operational timing stays in the instructor notes and the email (D13).
- Changing assessment, points, checkpoints, or the grade scale. That is syllabus/examination-law territory (D4).
- Rewriting Module 4 during the run. Teach it, observe it, then change it (D17).
- Deleting the old Module 4 archive. It stays available for instructors (D15).
- Copying Databases or Networking subject content. Only the structure and didactics travel (D1, D16).
- Buying NTCs or more hardware before testing the room. Use the kit and record what is missing (D7, D12).
- One sensor kit per pod, or one binary capacitive sensor per pod. Sharing is the design (D12).
- Per-student reports unless the handbook requires them. The current unit is the pod report plus a contribution note (D9).
