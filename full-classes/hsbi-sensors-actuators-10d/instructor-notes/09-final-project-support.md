# Final Project – Module 8 (Days 8–9)

[Module 8](../modules/08-final-project.md) · [Module 7 studio](./08-module-7-studio.md) · [Architecture decisions](./00-architecture-decisions.md) · [All instructor notes](./README.md)

**Two days, one module, one artifact.** Day 8 teaches the clinic and starts the build; Day 9 rehearses and presents. The assessed work is submitted after class, so the room is for feedback, hardware, and cardboard.

| | |
|---|---|
| **Prepare** | Spare servos, motors, drivers, jumpers, USB cables, 5 V supplies, a knife and cardboard; the OpenWrt routers for teams that asked; checkpoint lanes; the syllabus rubric at hand |
| **Practice** | One timed 15-minute pitch from the projector before the first team presents |
| **Students leave with** | Day 8: a boundary document, a working local loop, and one end-to-end path. Day 9: a stable demo, two rehearsals, and feedback |
| **Must run** | Day 8: checkpoint lane, kickoff, clinic, one end-to-end path. Day 9: two rehearsals, four pitches |
| **Cut first** | Beautifying, slides, stretch goals - never the measurement, never the rehearsal |

## Day 8 - 2026-12-09 · 6 school hours (2 sessions)

| Session | What happens |
|---|---|
| 08:30–11:30 (Praktikum) | **Checkpoint 2 (Modules 4–7) as a lane** while the room works. Around it: **moves 1–2** - the pods merge, the story is pitched, the requirements are mapped onto the must-haves - then **move 3**: draw the boundary, close the loop with a filter and a safe state, run the sensor-disconnect and stall tests. Track B teams add MQTT in parallel; never as a prerequisite. |
| 12:30–14:00 (supervised self-study) | **Build.** One end-to-end path: sensor → filter → rule → actuator → visible output. Log it, commit it. |

**Running the checkpoint lane.** 08:30–08:40 is the kickoff framing for everyone. Teams arrive with a story sketch from Day 7, so this is about requirements and scope, not brainstorming. Then two lanes of three pods, 10–12 minutes each - one before the break, one after - while the rest map requirements and start on the boundary. Six pods is 60–72 minutes in total. The instructor records; nobody sits waiting.

**The freeze rule, said at the start of the day:** by the end of Day 8 the system works end to end and at least one sensor is measured. Commit and tag it - that is the demo that cannot fail. On Day 9 morning one more feature is allowed on top of it; a failed try is a good pitch item, as long as the working tag survives.

**What to do while they build.** You are the runner: a spare jumper, a spare driver, another USB cable, a knife, and a router for a team that asked in time. Sit with the team that is behind, not the one that is ahead. Ask two questions of every team before they leave: *what is measured,* and *what breaks.*

**Routers and the network.** A team that wants Track B should ask for an OpenWrt router on Day 8, not on Day 9 - there is no time to configure a broker in the last morning. Nobody should plan around eduroam: it is WPA2-Enterprise and the campus WLAN isolates clients.

## Day 9 - 2026-12-16 · 8 school hours (3 sessions)

| Session | What happens |
|---|---|
| 08:30–11:30 (Praktikum) | Finish and beautify: cable routing, a cardboard or diffuser mount, a power connection that survives a bump, and a README another team can rebuild from. **One more feature is allowed** if the Day 8 tag stays intact - a failed attempt is fine to present. Characterization and fault injection should already be done - if they are not, this is the morning for them, and the polish does not happen. One timed rehearsal done by 11:15. |
| 11:30–12:30 | Break. Teams may keep practising; nothing new is introduced and no new hardware is handed out. |
| 12:30–14:00 (supervised self-study) | Demo preparation and a second full rehearsal: the 15-minute pitch, the 2-minute fallback clip, and who answers which question. Film the rehearsal - another team holds the phone - so a good run is kept. |
| 14:15–15:45 (supervised self-study) | The pitch fair: four teams, 20 minutes each - a 15-minute pitch and 5 minutes of questions and feedback from the instructor and the other teams. Five minutes of framing open the block and five close it. |

## The 20-minute slot

Four teams, one continuous run, hard clock: 5 minutes of framing, 4 × 20 minutes, 5 minutes of retrospective close the 90. A visible clock at the front, and the next team starts on time.

- **15 minutes (pitch):** story, architecture, one live measurement, one actuator response, one fault test, and the plan for the video.
- **5 minutes (questions and feedback):** one thing that impressed, then the question that matters. The other teams ask first; the instructor closes.
- **Where:** at the team's own table, around the running system - the informal default - or at the projector at the front if the team prefers it. The session is linear, so the class moves with them.
- **Language:** English, German, or a mix, the same as the written artifacts.
- **Audience:** watch every pitch and write for each of the other three teams one thing you liked, one thing they could improve, and your questions. The notes go into the Day 9 reflection.
- **At the end of each pitch:** decide and record the waiver out loud, with the same criterion for all four teams, so the team stops planning for a video. Teams film each other's pitches anyway - a phone on a table is the fallback.
- **Not assessed live.** Say it out loud at the start of the block: the graded artifacts are the documentation, the deck, and the video - and a team whose pitch runs very well may have the video waived, so the pitch itself can carry that evidence. This is a feedback rehearsal, so a crashed demo costs nothing.

Two rounds are not scheduled. Teams that want a second attempt record it after class as the submitted video - that is the second round, and it is better than a live retry.

## After class

- Teams record and edit the 5–10 minute video and submit it with the deck and documentation by the **last day of the examination period**, announced in the LMS - unless the instructor waives it after a strong pitch; record the waiver in the LMS.
- The Part 1 portfolio is due the same day. The Day 9 reflection may be written that evening or the next morning; it only has to be in the portfolio by the deadline.
- Nothing is collected on paper. If a team's only copy is on one laptop, make them push before they leave.

## What goes wrong

- **A new feature breaks the only working version.** One more feature is allowed in the morning; it is not allowed to replace the Day 8 tag. Keep the working build for the pitch, and present the failed attempt as a result.
- **The demo depends on the room Wi-Fi.** Track B needs a local fallback or a recorded clip, and a router borrowed on Day 8. A hotspot is a fallback, not an architecture.
- **A team skipped characterization.** It is the one thing that cannot be improvised on Day 9; if it is missing on Day 8, say so then.
- **Twenty minutes of slides, no live path.** Rehearse the live path; cut slides.
- **One member cannot explain their part.** Name the parts at the Day 9 rehearsal, not at the walkthrough.
- **The team is still assembling at 14:15.** Accept the smaller demo; a working half-system with evidence beats a broken whole one.
- **You start teaching again.** Do not. After the clinic there is no new content, and every minute you talk is a minute a team is not building.
