# Instructor Notes — Sensors and Actuators

Operational notes for teaching the class. They are kept in the open on purpose:
students can see how the course is run, and co-teachers can reuse the setup. The
**binding** rules remain the RPO/SPO, the module handbook, and the
Prüfungsausschuss.

[← Course workbook](../README.md) · [Syllabus](../syllabus.md) · [Module index](../modules/00-index.md)

| Note | What is inside |
|---|---|
| [Architecture decisions](./00-architecture-decisions.md) | Why the class is shaped this way: provenance, decision records with alternatives and reversal triggers, rejected ideas, open questions, recreation checklist, module-handbook coverage |
| [Future work](./TODO.md) | Actionable leftovers for the next run, a discrepancy watch against the architecture log, the module files, and the sibling classes, and the observations we still owe |
| [Assessment & operations](./00-assessment-and-operations.md) | Kombinationsprüfung mapping, milestone plan, submission hygiene, group accountability and sign-off template, re-examination, privacy, AI assistance |
| [General teaching hints](./01-general-teaching-hints.md) | First-studio kit check, Task Pods and feedback rounds, studio rhythm, stories, demo day, slides |
| [Module 3 studio](./02-module-3-studio.md) | LDR/potentiometer/DS18B20 setup, multimeter pairing, water prep, fall field transect, DHT11 comparison, running the three rounds |
| [Module 4 studio](./03-module-4-studio.md) | HX711 scale sharing and calibration, liquid/materials prep, IMU shock/motion, divide-and-conquer pairing, running the two sessions |
| [Module 5 studio](./05-module-5-studio.md) | 180-minute run sheet (two 90-minute blocks), `uv`/`pio` + Zed/VS Code setup, AI models/credits, AI-first shareable repo, Task 1–3 prep, the 220 Ω default, the 8-LED USB budget, WS2812 strip/supply prep, the bulk-capacitor theory-vs-classroom rule, level shifter |
| [Module 6 studio](./06-module-6-studio.md) | Two-controller panel run sheet, pre-flight, packing list (motors, joysticks, piezos, optional I2S amp), UART/ESP-NOW notes, common failures |
| [Module 6 reference lab](./module6-panel-lab/README.md) | Tracked PlatformIO reference: MH-ET LIVE ESP32 MiniKit + 32×32 HUB75 panel and M5StickC-S3 microphone/IMU over UART; wiring, protocol, builds |
| [Module 7 studio](./08-module-7-studio.md) | 360-minute run sheet (three sessions): servo/DC motor/stepper, stall-current measurement, handbook families as a pod round-robin, then the connectivity lab (MQTT, ESP-NOW, or a web server on the ESP) in the self-study slot, motor-kit packing and failures. No checkpoint today — CP2 is on Day 8 |
| [Final project](./09-final-project-support.md) | Module 8 run sheet (Days 8–9): Day 8 Checkpoint 2 lane, kickoff, boundary clinic and first build (freeze rule); Day 9 polish and two rehearsals, the four 20-minute pitches; routers, hardware and cardboard support, what goes wrong |
| [Module 4 student email](./04-module-4-student-email.md) | Ready-to-send email draft: what to bring, sensor menu, 80% guidance, portfolio polish, and first-checkpoint timing |
| [Module 5 student email](./06-module-5-student-email.md) | Ready-to-send prep draft: `pio` via `uv`, an AI assistant in the editor (GitHub Education optional; Claude/DeepSeek welcome), `opencode` option, and a stuck-student table |
| [Day 9 student email](./10-module-8-day-9-student-email.md) | Ready-to-send draft two days before Day 9: the three blocks, the four-team pitch fair (15-minute pitch plus questions), the video waiver, and the submission deadline |
| [Module 5 backup sketches](./07-module-5-backup-sketches.md) | The RGB and WS2812B reference sketches plus the manual build route — instructor answer key, only needed if AI or the editor tooling is unavailable |
| [Alternative Module 4](./alternatives/04-distance-motion-and-environment-sensors.md) | The earlier distance/motion/environment version, kept for instructors who prefer that route |

Technical reference material for students lives in the [resource bank](../modules/Z-resources-bank.md); this folder holds teaching and course-operation notes.

Add a row to **[Future work](./TODO.md)** when you notice something you cannot fix this term. A choice that constrains future material belongs in the [architecture log](./00-architecture-decisions.md), not in the TODO.
