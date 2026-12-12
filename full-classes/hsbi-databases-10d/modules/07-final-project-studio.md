# Module 7 — Final Project

[← Previous: Module 6b](./06b-polyglot-persistence.md) | [Quick module index](./00-index.md) | [Back to front page](../README.md)

**Course placement:** Sessions 8–11. One project, one Task. Session 8 is the kickoff, Sessions 9–10 are build and rehearsal, Session 11 is the fair. Read this page once; the appendix is optional.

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

Write `docs/charter.md` before you build: the organisation, 3–4 actors, 2–3 workflows with the states they move through, 5–8 use cases as named queries, the one slice you will build, where each database lives and why, and a **cut list** of what you will not build. Choose a **Product Owner** (what and why) and a **process keeper** (the stand-up, the board, the commit watch). Keep the Task Pods as working units: each pod owns one or two deliveries — the slice, the proof, or the surface — and names a **pod lead**. This is a light three-week process, not full Scrum. Record the roles in `docs/team.md`.

### 2. Map the evidence

Write a one-page plan in `docs/requirements.md`: one line per must-have, who owns it, and your own dates. The seven must-haves are in the [syllabus: Final Project Requirements (5 points)](../syllabus.md#final-project-requirements-5-points); they are the contract, not a menu of extra features.

Turn the plan into `docs/backlog.md`: work packages of at most half a day, each naming the delivery it serves, with one owner and one acceptance line. Commits reference the item (`T-12`).

### 3. Build the vertical slice

One path end-to-end, not five half-features:
- `schema.sql` with one foreign key and one `CHECK`;
- `ingest.py` that runs twice without duplicating rows;
- the headline query in `queries.sql`;
- the smallest interface that shows the answer — `datasette yourdb.db -o` counts.

**Where the data lives:** default to one SQLite file. A second database, a report export, or a PostgreSQL peer is fine when the charter says why. Do not turn SQLite into a server — put Node-RED in front of it if you need a network UI. The options are in the [catalogue §3](./07-project-catalogue.md#3-where-your-data-lives).

### 4. Prove and harden

- Add one index and save `EXPLAIN QUERY PLAN` before/after plus a timing.
- Replace every string-built query with bound parameters and run an injection self-test.
- Add one constraint and one trigger or generated column; show it rejecting bad data.
- Keep `docs/ai-log.md`: what an AI produced, what was wrong, what you changed, and the evidence it works. A log with no rejected suggestion is not a log.

<a id="the-fair-demo--project-discussion"></a>
### 5. Rehearse and present

Session 11 is the **fair**: twelve teams present in **two rounds of six**. Each team gets a **15-minute slot** with a hard clock:

| Minutes | Segment | Who |
|---:|---|---|
| 1 | **Play the problem.** A mini-story that shows the pain — the person, the moment, what it costs. No product yet. | one member |
| 5–6 | **Walk the product.** Two or three stories through the live front end: the question, the screen, the answer. If something breaks, say so and move on; the story carries it. | two or three members |
| 3–4 | **Tech overview.** One slide with the ER diagram, one with the team and roles; the decisions and the evidence (plan, timing). | one or two members |
| 5 | **Feedback and questions** from peers and instructors. | all |

The middle two segments add to **9 minutes** — use 6 + 3 or 5 + 4. The clock is visible and the next team starts on time. Rehearse the whole 15 minutes at least twice, once with a deliberate failure. The segment order is in [Appendix E](#e-demo-preparation).

In the feedback round, each member answers for the part they own. At the end of the slot, each names that part and a teammate confirms it. Small parts count fully — the demo script, acting in the live path, the README, an AI suggestion you rejected with evidence.

## ✅ Evidence checklist

- [ ] `docs/team.md`: roles, pod leads, and who owns what.
- [ ] `docs/charter.md`: organisation, actors, workflows with states, use cases, the slice, where the data lives, the cut list.
- [ ] `docs/backlog.md`: work packages with a delivery, an owner, and an acceptance line.
- [ ] `docs/requirements.md`: one-page plan with your dates.
- [ ] `schema.sql`: one FK, one `CHECK`, one trigger or generated column.
- [ ] `ingest.py`: repeatable from raw data or a download script; no duplicates.
- [ ] `queries.sql` + `app.py`: the first query and an interface.
- [ ] `docs/benchmarks/`: plan output and timings.
- [ ] Injection self-test note: malicious input rejected.
- [ ] `docs/ai-log.md`: what an AI produced, what was wrong, what changed, and the evidence.
- [ ] `README.md`: rebuild in three commands; no `.db`, credentials, or personal data in Git.
- [ ] `docs/report.md`: the Projektbericht with the five headings in Appendix C.
- [ ] `docs/demo-plan.md`: the three pitch segments, who speaks, the clock.
- [ ] `Reflections/ref07.md` (and further project entries as needed).

**Assessment:** the [syllabus](../syllabus.md#assessment-project-work-20-points) is the only source for points and grading. This page is the brief; it is not the rubric.

## 📚 Appendix — optional reading

### A. Story coaching

A story is concrete enough when it is **pitchable** in a minute and/or **playable** as a short scene. One named person, one place, one moment of pain, and something at stake are enough. The test that matters: *can you name the first query?* If not, it is still a topic.

The method is *Story Driven Modeling* (Norbisrath, Zündorf & Jubeh, 2013) — start from concrete scenarios, not class diagrams. The [resource bank](./Z-resources-bank.md#story-craft-is-it-concrete-enough) has more.

The person is a **persona**, not a demographic: name, role, goal, and the constraint that makes it hard. That is why every person in the story has a name — see [personas](./Z-resources-bank.md#personas).

### B. Case studies: systems that broke the classic stack

<a id="read-before-the-kickoff-systems-that-broke-the-classic-stack"></a>
Two real systems are the existence proof for the local-first bet:

- **[GoToSocial](https://gotosocial.org)** — an ActivityPub/Fediverse server in Go, API-compatible with Mastodon. Where Mastodon runs PostgreSQL + Redis + Sidekiq + a frontend, GoToSocial ships as a **single binary** and uses **SQLite by default** (Postgres optional).
- **[Chatto](https://www.hmans.dev/blog/chatto)** — a team-chat platform that is a **single executable serving its own web frontend**: no reverse proxy, no external database. Its embedded store is NATS JetStream — the same bet with a different engine.

For each: what did it remove, what did it trade away, and what did it gain? One sentence per team in `docs/requirements.md` is enough.

### C. Repository and report template

A reproducible skeleton:

```text
myproject/
├── data/            # raw input or a download script (gitignored if large)
├── schema.sql       # CREATE TABLE ... with constraints
├── ingest.py        # idempotent UPSERT loader
├── queries.sql      # the named queries your app needs
├── app.py           # parameterized access + interface
├── docs/
│   ├── team.md
│   ├── requirements.md
│   ├── schema.md
│   └── benchmarks/
└── README.md        # rebuild in three commands
```

The portfolio's *Projektbericht* uses `docs/report.md` with five headings: story and contributions; schema; ingestion; queries/index evidence; security/integrity and evaluation. The repository and README are the primary evidence; the report is a summary, not a separate deliverable.

### D. Pointers

- [Project catalogue](./07-project-catalogue.md) — families, where the data lives, and the self-check.
- [Kickoff deck](../slides/07-project-kickoff.md) — three slides for the first ten minutes of Session 8.
- [Story canon](./Z-resources-bank.md#story-canon-the-recurring-cast) — the recurring cast, if you want to borrow it.
- [Resource bank](./Z-resources-bank.md) — datasets, visualization, tooling.
- [Syllabus assessment](../syllabus.md#assessment-project-work-20-points) — points, grade scale, Excellence Stretcher.

### E. Demo preparation

Rehearse the 15-minute slot, not a slide deck. The shape:

| Minutes | Segment | What the audience sees | Who |
|---:|---|---|---|
| 1 | **Play the problem** | A mini-story: the person, the moment of pain, what it costs. No product yet | one member |
| 5–6 | **Walk the product** | Two or three stories through the live front end: the question, the screen, the answer. If something breaks, say so and move on | two or three members |
| 3–4 | **Tech overview** | One ER-diagram slide, one team-and-roles slide, the decisions and the evidence (plan, timing) | one or two members |
| 5 | **Feedback and questions** | Peers and instructors ask; each member answers for their part | all |

Use 6 + 3 or 5 + 4 for the middle segments; the slot is 15 minutes including feedback. Rehearse twice with a visible clock, once with a deliberate failure (the database missing, the loader failing) so the team knows how to say “here is what broke, here is what we do instead” and continue.

Record the **last rehearsal on a phone** and watch it once. It is not a deliverable — it is the cheapest way to see the timing, the filler words, and the hand-off between speakers that you cannot notice while presenting.

---

[← Previous: Module 6b](./06b-polyglot-persistence.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md)
