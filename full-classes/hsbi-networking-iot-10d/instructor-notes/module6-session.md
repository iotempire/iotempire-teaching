# Module 6 session note - the jigsaw opening

> Public. Students may read this: it is the instructor's view of the same
> [Module 6](../modules/06-industrial-protocols-and-bridging.md), not extra material. The decision
> behind the opening is [D34](./00-architecture-decisions.md#d34); the EtherCAT lab has its own card
> in [`module6-kickcat-lab/`](./module6-kickcat-lab/README.md).

State: 2026-12-11, first run, taught Fri 2026-12-11 (BS + BS).

## The arc

Hypothesis, then break, then bridge. Nothing is explained before it is needed.

| Task | What it does |
|---|---|
| 1 - Two factories, one decision | Commits every pair to a guess and marks the `?` cells. The friction is the point. |
| 2 - Start the meter | A short, certain win, then Appendix A turns the guesses into a self-correction. |
| 3 - Argue the seam | Registers versus semantics; OT ownership versus IT ownership. |
| 4 - Simulate the bridge | Build the seam, then break it on purpose. |
| 5 - Touch the bus (◇) | The same read on real wire, if an adapter is free - two or three in the room. |
| ◇ probe / ◇ EtherCAT | Two finish lines: one hardware and physics, one Layer 2 and a capture. |

## Running the jigsaw with 12 pods

Do not run a whole-class debate - two dozen people waiting to speak kills the momentum. Keep the
friction inside the pairs and harvest three voices at the end; the room learns more from three answers
than from twelve.

The module gives ranges, not minutes ([D34](./00-architecture-decisions.md#d34)). Each duration below
is that range with a suggestion in brackets for twelve pods; move them freely, but keep the whole
move inside 20-35 minutes.

- **Setup [1-2 min, suggested 2].** "Open Task 1. Left is Role A, Röstwerk; right is Role B,
  Brinkmann; in a group of three, double up. Read your role and pick one protocol per job. No search,
  no scrolling into the appendix. Go."
- **Decision [5-10 min, suggested 6].** Walk the room for those six minutes: the job is to keep the
  appendix closed and the pencils moving. Put a visible countdown on the projector
  ([the timer](#the-timer-on-the-projector)).
- **Attack [10-15 min, suggested 12].** Role A opens for half the time on cloud integration, licensing
  and hiring, then Role B on welding-hall EMI, Linux scheduling jitter and blade liability. Circulate.
- **Fill the map [5-10 min, suggested 7].** Only what both agree is a fact; `?` on every argued or
  unknown cell.
- **Harvest [3-5 min, suggested 3] - three voices, no more.** (1) "Hands up if both jobs got the same
  protocol" - almost no hands, and that is the takeaway. (2) "One pod: one `?` cell." (3) "Another
  pod: the strongest attack on your own setup." Close with "Keep the table open; Tasks 2-5 are for
  killing the `?` marks."

On the suggestions, the clock reads 0-2 setup, 2-8 decision, 8-20 attack, 20-27 map, 27-30 harvest -
round 30 minutes, near the middle of the range. Any split that keeps the harvest and the attack is a
better split than a perfect schedule that eats the harvest.

## The timer on the projector

`termdown` draws figlet digits that fill the terminal, turns the last seconds red, and takes a title
and a wall-clock target. On CachyOS and other Arch-based systems it is a packaged binary; anywhere
with `uv` it runs without an install.

```sh
termdown --critical 10 -T "Task 1 - decide" 6m       # CachyOS/Arch: sudo pacman -S termdown
uvx termdown --critical 10 -T "Task 1 - decide" 6m   # no install, needs uv only

termdown --critical 10 "10:45"                       # count down to a fixed time instead
```

Bump the terminal font to 40-60 pt and widen the window, or the digits wrap and the room cannot read
them. Do not use an ad-supported online timer on the projector; if the terminal is not an option, a
single local HTML timer is the fallback that needs no network.

**Constraint bombs** for a pair that argues itself out in two minutes. Role A: "the customer wants
four more roasters 80 m away, in a noisy warehouse - still Wi-Fi?" Role B: "the startup shipped its
MVP in three months while your PLC vendor quote is still open - justify the BOM."

**Say the appendix rule out loud.** "Do not open Appendix A yet - I will tell you when. It answers
exactly the cells you are about to fill, and that is why it waits." An appendix that is visible but
closed teaches them that the guess is the exercise; a hidden one teaches them to hunt for a key.
Students who are taken seriously play fair.

## Two operational notes

**No live EtherCAT demo unless asked.** The stretch is the 2D animation plus the shipped
`ethercat-kickcat.pcap.gz` capture, which students open on their own machines in Wireshark or
`tshark`. KickCAT needs a compiler, CMake and Make, so it stays on the instructor laptop as a
two-minute show-and-tell for pods that finish early and want to see `OPERATIONAL` live.

**The probe goes to one pod at a time.** Before the 5-24 V supply is connected, the pod shows its
written answers to the two video questions and the polarity it believes (A, B, GND, supply voltage).
Then it may wire. Never hand out a probe that nobody has pre-flighted - the register-map card lives
in the box with it.

**Two or three RS-485 adapters for twelve pods.** Task 5 is optional for this reason: the datasheet
read is the paper version that everyone can do, and the adapter is a queue. Say that out loud when
the bridge is running, keep the adapters at fixed tables instead of letting them travel, and do not
let anyone wait idle for one - the publish step does not need the wire.

**Keep an open floor for the last twenty minutes.** The module's final stretch points back at Module 5's
sensor tasks and at an open build of the pod's own design - a smart lock with Node-RED is the worked
example. Put the sensor box out, keep the bridge as the thing that must be finished, and let a pod
that is ahead trade protocol time for a device it actually wants.

## What to listen for

- A pair that agrees too fast has not found the tension. Both roles are right, about different jobs.
- "Wi-Fi, because it is easy" from Role B is the teachable moment: ask what the 5-second log does
  when the access point roams, or when the customer moves the roaster 80 m away.
- A `?` in *Where it lives* is better evidence than a filled cell that was copied.
- If the map comes back full and the argument was polite, the roles were not split cleanly.

## After the run (2026-12-11)

Ran as planned and finished **about an hour early** - no complaints, and the jigsaw discussion itself
was judged fine but too short. One pod took the hardware half of the probe stretch all the way to a
working MQTT bridge on the 7-in-one sensor, which is the proof that the stretch is real work and not
a garnish.

Next run: give the decision and the cross-attack more room (the ranges were 5-10 and 10-15 minutes;
try the upper end and a third move in which one pod defends against two), and use the spare hour for
the open floor instead of ending early. Record the `?` cells that survived and the three harvest
answers in the [TODO](./TODO.md).
