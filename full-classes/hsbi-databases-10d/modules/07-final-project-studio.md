# Module 7 — Final Project

[← Previous: Module 6b](./06b-polyglot-persistence.md) | [Quick module index](./00-index.md) | [Back to front page](../README.md)

**Course placement:** Sessions 8–11. One project, four deliverables. Session 8 is the kickoff, Sessions 9–10 are build and rehearsal, Session 11 is the pitch fair.

> [!IMPORTANT]
> **Simplified.** Four deliverables: `README.md`, the code, `docs/evidence.md`, and a 10-minute pitch plus 5 minutes of questions (the 1–3 in draft at the fair, final at portfolio delivery). You do **not** need a separate document for every question below. If you already have more, keep it — extra evidence is never penalised.

## 🎬 The Course in One Page

The project is the synthesis, not a new topic. You have learned to keep data local, model it, query it, protect it, normalize it, copy it for analytics, and decide where it lives. Use at least four of those in one small system.

| Module | What it gave you |
|---|---|
| 1 | A local SQLite file and a first ingestion pipeline |
| 2 | A schema, an ER model, and a data contract |
| 3 | Queries, `EXPLAIN QUERY PLAN`, index evidence, injection safety |
| 4 | Constraints, triggers, and idempotent `UPSERT` |
| 5 | Normalization and measured denormalization |
| 6a | An analytical copy in Parquet/DuckDB |
| 6b | A deliberate engine decision |

## 🎯 Learning Goals

By the end, you can:
1. Turn a named person's problem into a schema, a first query, and an interface.
2. Build a reproducible, idempotent ingestion pipeline.
3. Prove one performance decision with `EXPLAIN QUERY PLAN` and a timing.
4. Enforce one domain rule in the database and secure every external input.
5. Demo the system live and defend the part you own.

## 🛠️ Task — Find and build the final project

### 1. Find the story

Bring the project tickets from 6b — and the `Module01/story-seed.md` you wrote in Session 1 if it still fits. A **Project Team of 6–8** (two merged Task Pods of 3–4) picks one story and answers:
- **Who** is the person, and where do they work?
- **What decision** does the data change?
- **What is the first query** the database must answer?
- **Where does the data come from** — or how will you generate it reproducibly?
- **Why does it matter** — to that person, and to at least one of you? (More than one is better.)

If you cannot name the person and the first query, it is a topic, not a project. If nobody in the team can say why it matters, it is an exercise. Use the [project catalogue](./07-project-catalogue.md) if you are stuck, but choose a family, not a topic.

The person is a **persona**, not a demographic: name, role, goal, and the constraint that makes it hard. That is why every person in the story has a name — see [personas](./Z-resources-bank.md#personas).

### 2. Put the plan in the README

One page in `README.md`, not a separate document. It replaces the charter, the requirements and the backlog:

- **The story** — the five answers above.
- **Team and roles** — names; Product Owner; process keeper; pod leads.
- **The plan** — one line per must-have, with an owner and your date; a **cut list** of what you will not build; where the data lives.
- **Rebuild** — the three commands that recreate the database.

The plan table is the board: update it as you go. If you prefer GitHub Issues, use them; the README still carries the one-page plan. The seven must-haves are in the [syllabus project requirements](../syllabus.md#final-project-requirements-5-points); the skeleton is in the [catalogue §5](./07-project-catalogue.md#5-the-readme).

### 3. Build the slice

One path end-to-end, not five half-features:
- `schema.sql` with one foreign key and one `CHECK`;
- `ingest.py` that runs twice without duplicating rows;
- the headline query in `queries.sql`;
- the smallest interface that shows the answer — `datasette yourdb.db -o` counts; `app.py` only if you build one.

**Where the data lives:** default to one SQLite file. A second database, a report export, or a PostgreSQL peer is fine when the README says why. Do not turn SQLite into a server — put Node-RED in front of it if you need a network UI. The options are in the [catalogue §3](./07-project-catalogue.md#3-where-your-data-lives).

**Who does what:** elect a **Product Owner** (what and why, the plan, the cut list) and a **process keeper** (the stand-up, the board, the commit watch). Keep the Task Pods as working units: each pod owns one or two deliveries — the slice, the proof, or the surface — and names a **pod lead**. This is a light three-week process, not full Scrum.

### 4. Prove it in one file

`docs/evidence.md`, five short sections:

| Section | What goes in it |
|---|---|
| **Index** | the query, `EXPLAIN QUERY PLAN` before and after, the timing, the row count |
| **Injection** | the naive query, the bound query, what happened |
| **Integrity** | the constraint or trigger, and the bad row it rejected |
| **AI log** | three rows: what an AI produced, what was wrong, what you changed, how you verified it |
| **Size** | rows and bytes after ingestion |

This replaces a benchmark folder, a separate injection note and a separate AI log.

<a id="the-fair-demo--project-discussion"></a>
### 5. Pitch it

Session 11 is the **fair**: twelve teams in **two rounds of six**. Each team gets a **15-minute slot** with a hard clock:

| Minutes | Segment | Who |
|---:|---|---|
| 1 | **Play the problem.** A mini-story that shows the pain — the person, the moment, what it costs. No product yet. | one member |
| 5–6 | **Walk the product.** Two or three stories through the live front end: the question, the screen, the answer. If something breaks, say so and move on. | two or three members |
| 3–4 | **Tech overview.** One slide with the ER diagram, one with the team and roles; the decisions and the evidence. | one or two members |
| 5 | **Feedback and questions** from peers and instructors. | all |

**For Thursday you need the live front end and at least two slides: the ER diagram and the team with roles.** Add more if they help — the live front end stays the spine. The pitch is **10 minutes**, then **5 minutes of questions**. The README, the code and `docs/evidence.md` should be in draft at the fair; they are due at portfolio delivery.

The middle two segments add to **9 minutes** — use 6 + 3 or 5 + 4. The first three segments are your **10-minute pitch**; the last 5 minutes are questions. The clock is visible and the next team starts on time. Rehearse the whole 15 minutes at least twice, once with a deliberate failure. Record the last run on a phone and watch it once; it is not a deliverable.

In the feedback round, each member answers for the part they own. At the end of the slot, each names that part and a teammate confirms it.

## ✅ The four deliverables

| Deliverable | What is in it | Where | When |
|---|---|---|---|
| **README** | story, team, plan, cut list, data location, rebuild | `README.md` | draft at the fair; final at portfolio delivery |
| **The slice** | schema, ingestion, the headline query, the interface | `schema.sql`, `ingest.py`, `queries.sql`, the interface | draft at the fair; final at portfolio delivery |
| **Evidence** | index, injection, integrity, AI log, size | `docs/evidence.md` | draft at the fair; final at portfolio delivery |
| **Pitch** | 10-minute pitch + 5 minutes of questions; live front end + at least two slides | in the room | 17 December |

`Reflections/ref07.md` is your portfolio entry, not a project document.

**Assessment:** the [syllabus](../syllabus.md#assessment-project-work-20-points) is the only source for points and grading. This page is the brief; it is not the rubric.

## 📅 Dates and roles

- **Checkpoint 2:** 26 November (first half) or 3 December (second half) — by pod email.
- **Build:** 26 November, 3 December, 10 December.
- **Pitch:** 17 December, 10-minute pitch + 5 minutes of questions per team, two rounds of six.
- **Roles:** Product Owner (what and why), process keeper (stand-up, board, commit watch), pod leads.

## 📚 Appendix — optional

### A. Story coaching

A story is concrete enough when it is **pitchable** in a minute and/or **playable** as a short scene. One named person, one place, one moment of pain, and something at stake are enough. The test that matters: *can you name the first query?* If not, it is still a topic.

The method is *Story Driven Modeling* (Norbisrath, Zündorf & Jubeh, 2013) — start from concrete scenarios, not class diagrams. The [resource bank](./Z-resources-bank.md#story-craft-is-it-concrete-enough) has more.

### B. Case studies: systems that broke the classic stack

<a id="read-before-the-kickoff-systems-that-broke-the-classic-stack"></a>
Two real systems are the existence proof for the local-first bet:

- **[GoToSocial](https://gotosocial.org)** — an ActivityPub/Fediverse server in Go, API-compatible with Mastodon. Where Mastodon runs PostgreSQL + Redis + Sidekiq + a frontend, GoToSocial ships as a **single binary** and uses **SQLite by default** (Postgres optional).
- **[Chatto](https://www.hmans.dev/blog/chatto)** — a team-chat platform that is a **single executable serving its own web frontend**: no reverse proxy, no external database. Its embedded store is NATS JetStream — the same bet with a different engine.

For each: what did it remove, what did it trade away, and what did it gain? One sentence per team in the README is enough.

### C. Pointers

- [Project catalogue](./07-project-catalogue.md) — families, where the data lives, and the self-check.
- [Kickoff deck](../slides/07-project-kickoff.md) — three slides for the first ten minutes of Session 8.
- [Story canon](./Z-resources-bank.md#story-canon-the-recurring-cast) — the recurring cast, if you want to borrow it.
- [Resource bank](./Z-resources-bank.md) — datasets, visualization, tooling.
- [Syllabus assessment](../syllabus.md#assessment-project-work-20-points) — points, grade scale, Excellence Stretcher.

---

[← Previous: Module 6b](./06b-polyglot-persistence.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md)
