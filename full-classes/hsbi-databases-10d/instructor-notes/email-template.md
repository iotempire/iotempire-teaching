# Email template — prep and expectations

> Send the **content mail** at least three days before each session; a one-line reminder the day
> before is enough. Keep it under ~400 words, one action per bullet, links instead of explanations.
> Do **not** put points, grades, or assessment rules in the email — link the [syllabus](../syllabus.md).

## The core (four blocks)

1. **Where we are** — one sentence: what the last session produced.
2. **Before the session** — 2–4 concrete actions (finish X, keep file Y, run `uv sync`, bring Z).
3. **What happens** — the shape of the session, not the content (recap, rounds, terminal not slides).
4. **Homework** — core and optional intense track, one line each.

## Content mail (to everyone)

```text
Subject: Session [N] — [module name]: what to bring and what to expect

Hi all,

Thank you to everyone who was in the room for [last session] — [one concrete
thing that happened]. This mail is about the next session.

[Where we are — one sentence, ending in the problem the next session solves.]

Before the session (10–20 minutes):
1. [Finish X — the previous module's homework rounds.]
2. [Keep file Y; here is how to rebuild it if it is gone.]
3. [Bring Z — the artefact used in the recap.]
4. [Run `uv sync` once / install nothing else.]

What the session looks like:
- [Recap — not a test; what it covers.]
- [Shape: N rounds; what they produce.]
- Terminal, not slides. You run everything yourself.

Homework after:
- Core (everyone, ~[time]): [one line].
- Optional intense track (~[time]): [one line — sell it, do not require it].

See you [day].

Best regards,
Ulno
```

## Session 8 example — the project kickoff (Thu 26 Nov 2026)

> The kickoff mail is the one place where the “one action per bullet” rule bends: the team has to
> make a decision in the room, so the test is stated. It still carries no points; assessment stays
> in the [syllabus](../syllabus.md).

```text
Subject: Databases — Thu 26 Nov: kickoff, checkpoint slots, and what to bring

Hi all,

Thursday 26 November, 08:30–11:45 in G005, is the project kickoff. The modules are
over; the rest of the term is your project.

Checkpoint slots — one email per pod
We split the pods in half: half on Thursday 26 November, half on Thursday 3
December. Every slot covers all modules. Send one email per pod, to
email-TA and email-instructor, with the full names of
all pod members and one starter portfolio link (they are interlinked anyway);
tell us if you can only attend one of the two days. We will reply with your day
and a rough timeslot. Use the subject line "database - slot preference".

- Thursday 26 November, second session from 10:30 — 8–10 slots.
- Thursday 3 December, second session from 10:15 — 8–10 slots.

Before you come
Each pod brings TWO candidate project families, one paragraph each: the
organisation, three actors, one workflow with its states, the first query, where
the data comes from, and roughly how many rows you expect. Each member may bring
one idea to the pod chat first; the pod picks the two it will pitch. The project
catalogue on the course page has seven families and a ten-question self-check —
run it on your candidates. If you already wrote the Module 6b project ticket, it
counts as one candidate. Do not build anything yet, and do not form teams in
advance; you merge pods in the room.

What happens
- Merge pods into a Project Team of 6–8 (usually two pods of 3–4).
- Pitch your two candidates and choose one. The story test is a named person and a
  first query; if a candidate cannot pass it, we pick a family together — that is
  the kickoff working, not a penalty.
- Write the README: story, team, plan table, cut list. Elect a Product Owner and a process keeper;
  the plan table is the board.
- Start the vertical slice before the break: schema → ingest → query → interface.
- Second block: the checkpoint lanes run while teams build. If your pod has a
  slot, you will have it by email.

**For Thursday:** the live front end and at least two slides (ER diagram; team and roles; more
if they help), and a 10-minute pitch + 5 minutes of questions. The README, the code and
`docs/evidence.md` are the portfolio — due at delivery, in draft at the fair.

Where the data lives
Default is one SQLite file. A second database, a report export, or a PostgreSQL
peer is fine if your charter says why. Do not turn SQLite into a server; if you
need a network UI, put Node-RED in front of the file. The catalogue lists the
three allowed shapes.

AI
Allowed, as always: draft with it, verify it, and keep the AI log in docs/evidence.md — what it
produced, what was wrong, what you changed. A log with no rejected suggestion is
not a log.

Checkpoint 2 continues on Thursday 3 December. The fair is Thursday 17 December: 15 minutes per
team, two rounds of six.

See you Thursday.
Ulno
```

## Session 11 reminder — the fair (Thu 17 Dec)

> Send this in the week of the fair. It separates the **pitch** (Thursday) from the **portfolio
delivery** (1–3). No points in the mail.

```text
Subject: Databases — Thu 17 Dec: the fair (what you need)

Hi all,

Thursday 17 December is the fair. In summary: a 10-minute pitch plus 5 minutes of
questions, with the live front end and at least two slides; the README, the code and
docs/evidence.md are in draft on the day, final at portfolio delivery.

What you need on Thursday
- The live front end, running from your own laptop.
- At least two slides: the ER diagram and the team with roles. More if they help —
  the live front end stays the spine.
- The README, the code and docs/evidence.md in draft.
- A practiced 15-minute slot: 10 minutes of pitch, 5 minutes of questions.

The slot (hard clock)
- 1 minute: play the problem — a mini-story, no product yet.
- 5–6 minutes: two or three stories through the live front end.
- 3–4 minutes: tech overview — ER diagram, team and roles, the evidence.
- 5 minutes: questions from peers and instructors.

The middle two segments add to 9 minutes: use 6 + 3 or 5 + 4. Rehearse the whole
15 minutes twice, once with a deliberate failure. Record the last run on a phone
and watch it once; it is not a deliverable.

The four deliverables (and when)
We simplified Module 7 from about a dozen documents to four:
1. README.md — story, team and roles, plan table, cut list, data location, rebuild.
2. The code — schema.sql, ingest.py, queries.sql, and the interface.
3. docs/evidence.md — index proof, injection test, integrity demo, AI log, size.
4. The pitch — Thursday, 10 minutes + 5 minutes of questions.

1–3 are due at portfolio delivery at the end of the course. Bring them in draft to
the fair. If you already have more documents, keep them — extra evidence is never
penalised.

Twelve teams, two rounds of six. The next team starts on time.

See you Thursday.
Ulno
```

## Current expectations (WS 2026/27)

- **Module 5 is one session.** Its homework (Rounds 5–7: storage numbers, rows touched, memo) is
  picked up by a **15-minute recap** at the start of Module 6a — no test, and no penalty for "not yet".
- **Module 6 is two studios:** 6a DuckDB (session 6), 6b polyglot + decision record (session 7).
- **Checkpoint 2 is spread over sessions 8 and 9**, 8–10 pods each, while the project runs.
- **Project:** three studios (8–10) + the fair (11) — no extra project week. Session 8 is the kickoff: teams arrive with two candidate families, merge in the room, and leave with a README, a plan table, and a running slice.
- **Homework has two levels:** a small core for everyone, an optional intense track (Module 6a:
  `refresh.py`; sell it, do not require it).
- **Pods:** 3–4 people; a TA helps.

## Per-session prep (current run)

| Session | Prep to ask for |
|---|---|
| 6 (6a) | Finish M5 Rounds 5–7; keep `Module05/normalize.db`; bring the memo; `uv sync` once |
| 7 (6b) | Bring `refresh.py` + one `--check` output **if** the intense track was taken; the updated memo |
| 8 | Read the [project catalogue](../modules/07-project-catalogue.md); bring **two candidate families** (one paragraph each); one pod email with the full names and a starter portfolio link for the checkpoint slot; do not form teams |
| 9–11 | Bring the repository and the current slice; nothing new to install |

> The module files carry `PREP EMAIL` markers. Grep them before writing the mail:
> `grep -rn 'PREP EMAIL' modules/`.
