# Ask the prof — the blackboard hour

> Instructor note for the `## 🧑‍🏫 Ask the prof` section in
> [Module 5](../modules/05-wireless-technologies-and-espnow.md). Students see two
> paragraphs; this page holds the format and the questions I actually ask.

## 1. Why the section exists

The class is an experiment and does not hide it. Three pressures meet in the room:

- **Curriculum modernization.** The module handbook is being reworked while the course runs.
- **AI in education.** The tooling changes faster than a syllabus can follow, and the reflex
  "ask the model" now arrives before the reflex "understand the system".
- **Company expectations.** Graduates are increasingly expected to *drive* AI, not to have
  learned the fundamentals first.

The class answers with the opposite order: build the mental model, then use AI as a tool whose
answers are verified. That is also why some days are rougher than a polished course.

## 2. Format

- **Blackboard, no slides.** 10–15 minutes, usually at the start of the day, sometimes when a
  question breaks out mid-round.
- **Draw.** The campus, the NAT, the overlay, the container, the packet path. The drawing is the
  answer; the slides would only hide the uncertainty.
- **Admit ignorance out loud.** "I don't know, let me look it up" is the lesson. The instructor is
  an expert in networks and IoT, not in memorization, and says so.
- **One question minimum per module.** Two or three if the room is warm. Unanswered questions go
  into the students' `## Study log`; that list is the real syllabus.
- **Say the evidence rule once, at the start.** The learning goals are the contract, a convoluted
  task may be negotiated, and unfinished exploration with logs counts. The canonical text is
  [How tasks and evidence work](../modules/00-index.md#how-tasks-and-evidence-work) — one sentence
  out loud, not a speech.
- **No slides also means no script.** The questions below are prompts, not a presentation.

## 3. The questions

### Q1 — Why does this class use an overlay at all?

Draw the campus (one public IPv4, no IPv6, client isolation), a home connection (CGNAT), and the
VPS. Then draw `10.100.0.0/16` and ask who owns it. Nothing in the physical network changed; every
node runs a client. Then argue the alternatives: a port forward per device, one public broker, a
VPN per student. Why does each fail at fifteen pods?

### Q2 — Draw your own architecture, with real addresses

Sensor `192.168.14.x` → router `192.168.14.1` → WAN address → overlay `10.100.0.x` → lighthouse
`10.100.0.1` → container `10.88.0.x` → browser. Every arrow is a **translation** and a
**decision**. Draw yours with one deliberate mistake and let the room find it; then they draw
theirs for the pod.

### Q3 — Where does one packet leave the building?

Trace a single temperature value from the chip to the browser. Name every hop, every rewrite, and
the one hop that is logically different from all the others.

### Q4 — Which failure would you never notice?

One-way firewall rule, wrong Wi-Fi channel, MTU, a retained stale value, a client that says
goodbye. Which of these has a symptom, and which has none?

## 4. The Feynman reference

The style is borrowed from **Feynman's own account of the *Lectures on Physics***, which are
openly readable at [feynmanlectures.caltech.edu](https://www.feynmanlectures.caltech.edu/). His
preface ([Vol. I, "Feynman's Preface"](https://www.feynmanlectures.caltech.edu/I_91.html)) is the
part worth reading before the first session:

- *"The whole thing was essentially an experiment."* He treated a lecture course as an experiment,
  not as a delivery format.
- *"There wasn't any feedback from the students to the lecturer to indicate how well the lectures
  were going over. This is indeed a very serious difficulty."* That is the reason this class has an
  explicit question slot instead of a silent lecture.
- *"I don't think I did very well by the students."* The most famous physics teacher of the century
  published his own verdict that the experiment partly failed. A class can admit that and keep
  going.

Take from it: **experiment openly, ask for feedback, and say when something did not work.** Do not
take from it the idea that brilliance excuses a lack of feedback — that is exactly the failure
Feynman names.

The story is also contested, which is useful to mention if a student asks: Caltech's own page
[Popular misconceptions about the *Feynman Lectures*](https://www.feynmanlectures.caltech.edu/info/popular_misconceptions_about_FLP.html)
disputes parts of the recollection about attendance. A good blackboard example of "one source is
not the whole story".

## 5. What not to do

- Do not turn it into a lecture. If it takes more than 15 minutes, it has become the thing the
  class is reacting against.
- Do not answer every question. Park the ones that need a source, and bring the answer next time —
  that models the verification habit better than a confident answer.
- Do not repeat this section verbatim in every module. For WS 2026/27 it lives in **Module 5
  only**; Module 7 is the candidate if it lands, otherwise it stays a one-off. The questions stay
  in this note, not in the workbook.
