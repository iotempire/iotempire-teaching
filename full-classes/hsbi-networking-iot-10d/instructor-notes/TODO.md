# Future work - TODOs for the next run

> Working list, written during the first run (WS 2026/27). Nothing here is a promise; it is the
> memory of what we noticed and did not have time to fix. Tick items as they land, and add the
> observation that motivated them - a TODO without a reason gets dropped.
>
> **Decisions are not made here.** The reasoning belongs in the
> [architecture log](./00-architecture-decisions.md). If an item turns out to be a design choice,
> write the record there and leave only the action here.

## The main design debt: over-specification and bloat

- [ ] **Relieve the whole class from AI over-specification and bloat.** Module 2 was far too
      detailed. It read like a generated checklist: every step was pre-decided, the text explained
      conclusions before students could reach them, and the volume crowded out engagement, own
      research, and the discovery of *why* something works. The result was a module students could
      execute without learning to think like the person who has to debug it.

      **Do not fix Module 2 during this run.** Use the observation as the design constraint for
      everything that follows, starting with Module 3 (Nebula). After the run, audit Module 2 and
      the other modules against it. **First module written in that tone: Module 4** - see
      [D26](./00-architecture-decisions.md#d26--tasks-state-the-goal-and-the-question-not-the-keystrokes-the-day-may-be-experimental);
      it is the template to audit the others against.

      **Keep explicit:** safety-critical commands, credential handling, recovery paths, and the
      minimum hardware facts that prevent damage. **Cut or convert:** step-by-step recipes that
      pre-empt a decision, explanations that arrive before the task creates the need, repeated
      warnings, reference tables that belong in the resource bank, and “do this” instructions where
      a question plus two sources would teach more.

- [x] **Before Module 3 (Nebula): apply the constraint, do not repeat the pattern.** Module 3 was
      rewritten for WS 2026/27 as five Task/Subtask/Evidence tasks: Nebula only, router gateway by
      default, direct laptop as a stretcher, Node-RED on the Optiplex cluster, and MQTT through the
      overlay. Yggdrasil is deferred; B.A.T.M.A.N. is an optional showcase. Keep the de-bloat
      constraint for Modules 4–7.

- [ ] **Audit Module 2 after the run.** Count the prescribed steps against the actual student
      decisions. For each step ask: *does this prevent damage, or does it prevent thought?* Keep
      the former; rewrite the latter as a decision, a source, or a failure to investigate. Keep the
      story, the discussion map, and the portfolio structure - the problem is the bloat, not the
      studio pattern.

- [ ] **One verified source per task, study in the appendix.** [D27](./00-architecture-decisions.md#d27)
      records the rule and Module 5 is the worked example: one linear task, four dated primary
      sources, theory in Appendix B. Module 4 exposed the failure mode in the room - students could not tell
      a maintained reference from an abandoned tutorial, and PubSubClient was already unmaintained
      when it was recommended. Sweep Modules 6–9 before they are taught again.

- [ ] **Mark the Module 5 screening points.** [D30](./00-architecture-decisions.md#d30): the two Andreas Spiess
      videos (#112, 2017, link budget; #172, 2017, the ESP-NOW comparison) are screened in class at
      1.5x with German auto-subtitles, and both are longer than the block needs. Watch each once and
      write the minutes to skip and the two or three to replay here - the link-budget arithmetic in
      #112, the ESP-NOW measurements in #172. Verified 2026-12-02; the physics has not moved.

- [ ] **Count the LoRa evaluation boards before the session.** The range walk in Task 5 is written
      for 2-4 boards; the whole stretcher depends on them being in the room.

- [ ] **Test the Module 5 lab on real boards before the session.** The four sketches compile on a
      clean toolchain (2026-12-02), but the upload, the download-mode dance, the ESP-NOW pair on one
      AP and the green/blue measurement have not run on hardware. Bring two already-flashed spares.

- [ ] **Trim Appendix A in Module 5.** It still carries reading copies of the sketches while the
      lab is the runnable source. Next run: keep the two callback traps and link the files instead.

## How to recognize the same problem in another module

- [ ] **A step tells the student what to conclude.** Replace the conclusion with the evidence and
      the question.
- [ ] **A theory box answers a question the task has not raised yet.** Move it after the attempt,
      or turn it into a study break.
- [ ] **There are more commands than decisions.** The module is a runbook, not a studio.
- [ ] **The instructor could read the module aloud and students would never need to look anything
      up.** That is the clearest sign that discovery has been designed out.
- [ ] **Safety and exploration are mixed in the same list.** Separate the non-negotiable guardrails
      from the part students are allowed to own.
- [ ] **A step names a thing the student has not touched yet.** Let them do it, see it, and then
      hear what it is called. Sensors Module 7 is the worked example of the opposite: the servo
      sweep teaches pulse width, the chatter at the threshold teaches hysteresis, `write(0/90/180)`
      teaches the three positions, and “read it back on a phone” comes before “publish/subscribe”.
      *A theory box that answers a question the task has not raised yet* is the same fault one
      paragraph later. Sweep Modules 1–2 and 6–9 with that test before they are taught again.

## Format and pedagogy

- [ ] **The resource list is a teaching artefact, not a bibliography.** Keep the *Watch / Read /
      Compare* structure from Module 3: one or two videos, each with two questions to answer in the
      log, lecture-style reading in order, and a date on the section. Students said the overlay
      material was unfindable and that AI summaries did not help - a curated path with a question
      per video is the answer. Videos rot faster than docs: re-check the YouTube links before each
      run (all overlay, MQTT and ESP-NOW links returned 200 on 2026-12-01).

- [ ] **Next run, the 2026-12-01 resource additions become the normal path.** Modules 1–4 carry them
      as *optional for this run* because those sessions had already happened. Next run: the Watch
      list (with its two questions) is expected preparation, the module text points at it from the
      task that needs it, and the section stops being labeled optional. Keep the two-question rule -
      a video without a question is entertainment.

- [ ] **Name after the observation.** New or rewritten material lets students do it and see it before
      it gives them the word; explanation follows the step. Sensors Module 7 is the worked example -
      wire and run the servo sweep before “pulse width”, watch the chatter before “hysteresis”.
      Audited Modules 5–9 on 2026-12-01 and fixed three places: Module 6 now reads a register in a
      first task before any protocol talk (and “holding register” lands after the read), Module 7 marks
      observed vs desired only after watching a service die with its host, and Module 8 writes the
      demo list before calling each line a “requirement”. The old *What could break?* section in
      Module 8 was deleted on 2026-12-12 - it duplicated the 3 A.M. story and Task 3, so “resilience”
      now arrives in Task 3 directly. Remaining risk at the next rewrite:
      task titles and the occasional narrative paragraph that explains before the step.
      Rule: [AGENTS.md](../../../AGENTS.md#writing-the-action-before-the-name).

## Module 2 - after the first run

- [ ] **Unify the pod SSID naming next run.** Module 2 allows both `pod<NN>` (this workbook) and
      `iotempire<NN>` (the German OpenWrt guide distributed in class, e.g. `iotempire07`). The split
      caused confusion in the room; the damage is done for WS 2026/27, so keep the dual naming for
      now. Next run, pick one scheme before the routers are handed out - likely `iotempire<NN>` to
      match the German guide - and update the module, the resource bank, and the slides together.
      Do not confuse either with the class uplink `iotempire-b1300-5g`.
- [ ] **Revisit the extroot/uplink order.** This run extroots before the uplink (Round 2 before
      Round 3), which works because the class image already contains the extroot packages. The
      German guide joins eduroam first because its script may download packages. With the script now
      in `resources/`, decide next run whether to keep extroot-first (fewer moving parts before
      Round 3) or switch to uplink-first (works on a plain upstream image and matches the German
      guide). If you switch, update Round 2 and the resource-bank recipe.

## Module 3 - before the session

- [ ] **Re-sign the class certificates onto one wide prefix.** The `/24` split made the service
      hosts unreachable from routers and laptops: in Nebula the certificate mask *is* the
      reachability boundary ([D22](./00-architecture-decisions.md#d22)). Re-sign every class
      certificate with the class prefix (same addresses), rebuild the bundles, and check `ip route`
      on one router and one service host. Re-signing writes a **new private key**, so every
      installed node needs a fresh bundle - including the instructor's own host, which drops its
      overlay connection for the moment it takes the new cert. The test certificate in the CA
      workspace (same host, address inside the infrastructure range) proves the cause first.
- [x] **Confirm the pod group naming.** Pod groups are `hsbi-netiotNN`; routers are
      `routerNN.hsbi-netiot.ulno.mesh` with `hsbi-netiotNN`. The service policies and the 15
      router certs use this scheme.
- [x] **Remove redundant role groups.** `services`, `students`, and `laptops` were removed; the
      router policy selects by the service range and the student range instead, with `ulno` as the
      admin group. No role groups remain to rename. Rationale and the accepted relaxation:
      [D21](./00-architecture-decisions.md#d21).
- [ ] **Test one router end to end** before the class: bundle with the shared pod policy, install,
      and verify SSH/ICMP and the broker path.
- [ ] **Install and verify the service-host bundles.** The four Node-RED hosts were re-bundled with
      the `hsbi-netiotNN` rules; the admin-only host is unchanged. After installing,
      `firewall explain` on each host must show `inbound_action: drop`, the admin rule, and only
      that host's pod groups on the assigned ports. The admin host must allow only the admin group.

## Module 3 - overlay policy watch items

- [ ] **Decide whether Task 5 may use `iperf3` to the service hosts.** The service policies open only the
      Node-RED ports (`18080`–`18083`) per pod group; `5201` is closed. Either add a `5201` rule per pod
      group for the measurement task, or keep the throughput measurement on the pod LAN (laptop ↔
      router) and say so on the board. Observation: the module's first draft asked for `iperf3` to the
      host without a rule that allows it.
- [ ] **Watch for cross-pod router access.** By design ([D21](./00-architecture-decisions.md#d21)) any
      student certificate may SSH to any pod router: the student range is wide and the rule selects
      by range, not by pod. That is an accepted convenience, not an oversight. If a pod reaches
      another pod's router and it disturbs the class, or if the routers start holding credentials or
      data, cut per-pod blocks inside the student range and re-sign the student certificates. It is an
      addressing change, not a group change - no role groups come back.
- [ ] **Check whether the wide student range was actually used for repairs.** Cross-pod SSH exists so
      that a pod whose own laptop is not set up can still help another pod, and so the instructor has
      one rule instead of fifteen. If nobody ever used it, the justification is weaker than the record
      claims - say so in the record rather than keeping a rule for a scenario that did not happen.
- [ ] **Give the generated client configs a `relay:` block.** `nebula-manager` writes clients without
      one, so no relay is advertised for that host and a failed direct handshake has nowhere to go
      (zbook, checked 2026-12-11). Add `relay: {am_relay: false, use_relays: true, relays: [10.100.0.1]}`
      to the class client configs and `am_relay: true` on `vps.ulno.mesh`, then prove it with
      `tcpdump -ni any udp port 4545` on the VPS while a blocked-direct pair talks. The generator change
      belongs in the `iotempire-nebula-manager` project, not in the class repo.
- [x] **Test Wi-Fi power save.** Done 2026-12-11: `power_save off` on zbook, same stall (0 bytes in
      both directions, 20 % sparse loss, even `scp -l 1000` did not finish), `rx_dropped` unchanged -
      so the laptop is not dropping and power save is ruled out.
- [ ] **Record and rerun the overlay path test set.** The procedure, the four runs and what is ruled
      out (MTU, bandwidth, power save, hairpin alone) live in
      [`nebula-path-notes.md`](./nebula-path-notes.md). Rerun it after any change to the campus network,
      to zbook's Wi-Fi, or to the relay config, and compare against the stored tables before drawing a
      conclusion - the same commands gave 40 % loss, then 0 %, then a bulk stall on the same day.
- [ ] **Task 5 hardware budget: two or three RS-485 adapters for twelve pods.** 2026-12-11 the bus task
      became ◇ and moved behind the bridge; the datasheet read is the paper path everyone can do, the
      adapter is a queue. If more adapters appear, decide whether the live read can be per-pod again, or
      buy a handful of USB-RS485 sticks so the queue fits inside the slot.
- [ ] **Next discriminator: put zbook on a phone hotspot.** New public address, no campus middlebox;
      repeat the four commands in [`nebula-path-notes.md`](./nebula-path-notes.md). If the tunnel is
      clean there, the cause is the campus path between laptop and NAT, and no client setting will fix
      it; the class then treats eduroam laptops as interactive-only for overlay bulk work.
- [ ] **Re-measure the same-NAT hairpin before the next run.** Measured 2026-12-11: ge75 (wired,
      campus) to zbook (eduroam) lost 40 % of its UDP at every packet size while the campus underlay
      was clean and the relay had 0 % loss - see [D35](./00-architecture-decisions.md#d35) and
      [`nebula-path-notes.md`](./nebula-path-notes.md). Re-run the four commands if either host moves
      (wired campus, home with a pod router), if the campus NAT changes, or if `punchy`/relay settings
      are tried. If the hairpin persists, the durable fix is a second public address or a policy that
      relays clients behind the campus NAT by default - decide it with numbers, not with the theory.

## Module 4 - before the session

- [x] **Deploy Chatto before Friday.** Installed and running on `oldplex01`: `https://10.100.1.1:4000` (TLS is mandatory - the web client needs a secure context for `crypto.randomUUID`), systemd units `chatto` (loopback `4001`) and `chatto-tls` (stunnel on `4000`), firewall `4000/tcp` from the class prefix, owner account `ulno` claimed 2026-11-25. Self-signed certificate, reasoned in [D25](./00-architecture-decisions.md#d25--the-chat-is-served-over-self-signed-tls-inside-the-overlay-a-public-name-is-the-recorded-upgrade-path). Manual: [`chatto-session.md`](./chatto-session.md).
- [x] **Create the accounts.** `ulno` (owner) plus `pod01`…`pod15` (password `iotempire`) created
      2026-11-25 through the operator socket. One student on the spot is a single
      `chatto operator user create --login … --password iotempire` as root on `oldplex01`
      ([`chatto-session.md`](./chatto-session.md) §4).
- [x] **Create the rooms.** `announcements` and `general` were seeded; `pod01`…`pod14` and
      `curiosities` created 2026-11-25 via `operator room create`. `pod15` has an account but no room
      (14 room names were requested) - add it if the fifteenth pod is real. Then the URL **and** the
      credentials on the board, plus one sentence about accepting the certificate warning.
- [ ] **Decide the bridge credentials for Task 4.** One incoming webhook per pod room (create in the
      UI; not available from the operator CLI) is enough for MQTT → chat; a single `bridge` bot
      covers the reverse direction. Test one self-registration too, since
      `[auth] direct_registration = true` and there is no SMTP behind it.
- [ ] **Take the trusted-certificate route next time.** A public name resolving to `10.100.1.1` plus
      a Let's Encrypt DNS-01 challenge removes the click-through; the stunnel unit stays, only
      `cert`/`key`, `webserver.url` and `allowed_origins` change
      ([D25](./00-architecture-decisions.md#d25--the-chat-is-served-over-self-signed-tls-inside-the-overlay-a-public-name-is-the-recorded-upgrade-path)).
- [ ] **Decide the M5StickC hand-out.** Flash IoTempower onto each stick and set its pod's Wi-Fi
      credentials *before* the session - at the end of Module 4 or the start of Module 5, not during
      it. Module 4 no longer depends on the sticks, because the AC unit is a simulation; the stick
      is an optional second publisher for the mock-to-real swap, so a pod without one is not
      blocked.
- [x] **IoTknit** - retired from every document
      ([D24](./00-architecture-decisions.md#d24)). No MicroPython port to chase: the laptop runs
      `paho-mqtt` (pinned `>=2,<3`) and the router runs `umqtt.simple`.
- [x] **MicroPython + MQTT stretcher** - landed as Module 3's `◇ Task 6 - The router as a node`.
      Module 4's Task 6 now builds the threshold service on top of it instead of repeating the
      client.
- [ ] **Module 4: move the four short "Theory you need" boxes into an appendix.** They are the
      good version of the pattern - short, and raised by the task rather than before it - but
      [D27](./00-architecture-decisions.md#d27) puts study in an appendix. Deferred on 2026-11-30
      because the day works as it is; do it in the next revision, together with combining the
      stretchers that still make the day too long.

## Module 5 - after the session

- [x] **Decide demo-only vs one hands-on OTA in Module 7 - after Module 5 (and Module 6).**
      Decided 2026-12-05: [D32](./00-architecture-decisions.md#d32). Module 7 is a fleet show, an
      ecosystem map, a device studio, and one OTA; the fleet capability is assessed tool-agnostically
      (IoTempower, ESPHome, Tasmota, or a small OTA script). Syllabus goal 8, must-have 6, and the
      rubric are updated; IoTempower stays the demo and one option. **Restructured 2026-12-12 by
      [D36](./00-architecture-decisions.md#d36):** the fleet show, ecosystem map and device studio
      became demands + parallel quickstart + matrix, and the studio moved to a coding session.

- [ ] **Decide whether the blackboard opener repeats in Module 7.** [D28](./00-architecture-decisions.md#d28) keeps it in Module 5 only for WS 2026/27, because repeating it in every module is the duplication [D26](./00-architecture-decisions.md#d26) forbids. Module 7 is now a framework session with the same experimental character and is the candidate; if it does not land there, the opener stays a one-off. Either way, Modules 6 and 9 do not get it.
- [ ] **Fix the remaining Module 5 color bug; the ESP-NOW button bug is fixed.**
      - `screen-mqtt`: only green worked; the other color names did not fill the screen. Still open
        after PR #5, which changed the ESP-NOW pair, not the color mapping. Check the raw payload in
        the `[mqtt]` line (quotes, JSON, trailing whitespace), the exact topic, and whether the
        status-bar repaint hides the color. Start with `mosquitto_sub -v -t '#'` and publish `red`,
        `blue`, `white` by hand.
      - `espnow-sender` / `espnow-receiver`: the press stayed 0 and frames were lost. Fixed by
        PR #5 (`9c25a49`, `fix/module5-espnow-button`) with a send callback and a deferred MQTT
        publish; keep the no-router desk check.
      - These are the prepared sketches, not the hardware: two students and Fabian got ESP-NOW
        running on the Nano C6 with Claude during Module 5. Keep the C6 in the studio.

## Module 7 - next run

- [ ] **Record what the framework session produced.** First run 2026-12-14 ([D36](./00-architecture-decisions.md#d36),
      run sheet [`module7-session.md`](./module7-session.md)): write down which board strings worked
      (S3, C6, Plus fallback), the real install and first-compile time per pod, the twelve demands the
      class curated, and which framework each pod found easiest and hardest. Compare the gap lists
      against what the project teams then built.

- [x] **Baselines for the device studio.** Moved out of Module 7 by [D36](./00-architecture-decisions.md#d36);
      the baselines are still needed for the **coding session** that writes firmware for the S3 and the
      C6: one known-good PlatformIO project per board - M5StickS3 (reuse `module5-lab/screen-mqtt`) and
      M5Stack Nano C6 (ESP32-C6, new) - each publishing one sensor to `<node>/<device>` with the
      `[boot]`/`[wifi]`/`[mqtt]`/`[alive]` trace. The C6 is already proven with ESP-NOW (two students
      and Fabian, Module 5), so start from their setup.
- [ ] **Ecosystem map, re-checked.** Tasmota v16.0.0 (2026-10-16) has an ESP32-C6 binary and Berry in
      every `tasmota32` build; ESPHome supports the S3/C6 through ESP-IDF; check the StickS3 display and
      PMIC notes. Licenses verified 2026-12-05: IoTempower MIT, ESPHome GPLv3 runtime + MIT tooling,
      Tasmota GPLv3, Home Assistant Apache-2.0, openHAB EPL-2.0, FHEM GPL.
- [ ] **Tasmota live demo.** Only if a supported plug (Sonoff or similar) is in the kit; a StickS3 is
      not a plug-and-play Tasmota target. Otherwise a five-minute web UI and MQTT walk-through.
- [ ] **Home Assistant + Node-RED + Nebula home-lab track.** One page for students who run HA at home:
      MQTT discovery, Node-RED as the automation extension, a Nebula client on the home host, one
      integrated service, one failure test. This is a project/stretch track, not a new module.

## Module 6 - next run

- [x] **Replace the ETG animation.** Done 2026-12-05: RealPars EtherCAT video plus the Wireshark
      `ethercat.cap.gz` capture (EtherType 0x88A4, LRW, working counter); KickCAT stays the optional
      live demo. **Revised 2026-12-11 ([D34](./00-architecture-decisions.md#d34)):** the ETG's **2D**
      animation (`z2OagcHG-UU`) is the primary video again, now with two questions and the
      shift-register analogy; RealPars stays as the narrated alternative, not the task.
- [ ] **Migrate Appendix B to pymodbus 4.x before the next run.** This run pins `pymodbus<3.10`
      because 3.10 renamed `ModbusSlaveContext` to `ModbusDeviceContext` and `slave=`/`slaves=` to
      `device_id=`/`device_ids=`; the pinned snippets are untested against 4.x. Rewrite both scripts
      against the current release, run them once, and drop the pin. Check the server context keyword
      (`device_ids=` versus `devices=`) in the installed version - the rename list and the examples
      disagreed when this was written (2026-12-11).
- [ ] **Run the Task 1 jigsaw once and time it.** New on 2026-12-11 ([D34](./00-architecture-decisions.md#d34));
      run sheet in [`module6-session.md`](./module6-session.md). **First run 2026-12-11: the whole
      module finished about an hour early, the discussion was fine but too short, and one pod took the
      7-in-one probe to a working MQTT bridge.** Next run: push the decision and the cross-attack to the
      top of their ranges, add a defence move (one pod against two), and fill the spare hour with the
      open floor rather than ending early.
- [x] **Check the Spiess #502 runtime against the slot.** Settled 2026-12-11: about 19
      minutes at 1x, 15 at 1.25x, so it sits inside the probe stretch as a headphone watch before the
      supply goes on - no cut, and no minutes taken from the main tasks.
- [ ] **Pre-flight the 7-in-one soil probe.** One probe is in the box for a single pod. Before the
      slot: confirm the supply voltage printed on the label, write the datasheet's register map
      (slave address, function code, start register, count, baud and frame) onto a card, and check
      that a dry-run read returns seven plausible numbers. Do not hand over a probe nobody has read.
      The video half needs no probe, so a student can take half the stretch while the probe is with
      another pod.
- [x] **Decide the KickCAT demo host for 2026-12-11.** Decided 2026-12-10: the instructor laptop
      runs it locally. `capture.sh` creates a veth pair, the simulator and the master inside
      `unshare -Urn`, captures with `tcpdump`, and needs no sudo on Linux/WSL2. The shared-memory
      `tap:` mode is invisible to tcpdump; the veth mode is the capture path. No container, no Pi.
- [x] **Package the EtherCAT demo for Linux/WSL2.** The `uv` + Conan build (Arch, 2026-12-10) and the
      rootless `capture.sh` are verified; the class capture is `ethercat-kickcat.pcap.gz`.
- [ ] **Prebuilt EtherCAT demo for Apple/Windows (next run).** A `simulated_bus` binary or the
      container, with checksums; or a devcontainer for students who have Docker. Do not assume a
      compiler on native macOS or Windows.

- [ ] **Decide the last fieldbus bridge: simulate EtherCAT or CANopen.** Module 6 ends with Modbus
      and a contrast to EtherCAT. Simulation is possible without industrial hardware: **KickCAT**
      ships a software ESC and a network emulator, **ec-sim** presents a virtual slave to an
      unmodified SOEM/IgH master, and **CANopen** runs over `python-can`'s virtual bus with no
      hardware at all (and on Windows). Evaluate one against the four-hour budget; the
      CANopen → CoE object dictionary is the cheapest conceptual bridge, EtherCAT the more honest
      picture of the wire.

## Raspberry Pi lab (15× Pi 4) - next run

> **Review before next run (2026-12-10):** the 15-Pi plan is not active; Pis are no longer an option for this class. Keep these notes for the next design review; do not re-architect this run.

- [ ] **Image the 15 Pis with DietPi.** Plan and decisions: [`pi-lab/README.md`](./pi-lab/README.md).
      From the 2026-11-30 discussion: **identical image, no per-card config** - static
      `192.168.14.50/24`, hostname `podpi`, installed one at a time behind the test router. DietPi
      wins for 15 cards because `dietpi.txt` + `Automation_Custom_Script.sh` do the unattended
      install and `dietpi-software` has Node-RED and Mosquitto in its catalog. IoTempower's docs
      name DietPi and Raspberry Pi OS Lite as the supported base and deprecate the Pi image.
      **Bake:** IoTempower as user `iot` (PlatformIO + espressif platforms + Node-RED at `/nodered`),
      `uv` + `/opt/iot/venv` (`paho-mqtt`, `pymodbus`, `aiocoap`, `canopen`), `avahi-daemon`,
      `mosquitto-clients`, `iperf3`, `tcpdump`, `tmux`. **Never start** Mosquitto or the access
      point (the router is both); add a systemd unit for Node-RED so it survives a reboot instead
      of living in the tmux service session.
      **Not a dependency of Modules 5–7:** every simulator there is Python and runs from `uv` on a
      laptop, and Module 7's quickstart needs no Pi. **The Pis are not handed out this run:** the
      project uses the pod's Node-RED container and the team's own laptops, and the Pi plan waits for
      the review listed under "Raspberry Pi lab" above. D11 stands - the cluster stays the course
      default for Node-RED.
- [ ] **One Pi per pod as the pod server (next run).** Wired to the router's LAN, not eduroam
      (client isolation makes a wireless Pi useless): Node-RED, the Python bridges, the CoAP mock and
      the IoTempower host on the pod's own machine. This would remove the shared Optiplex cluster
      from daily work and cut relay traffic, but it overrides D11 - write the ADR before changing
      anything. **Do not re-architect during this run.**
- [ ] **Two Pis as KickCAT fieldbus stations.** The verified recipe is in
      [`module6-kickcat-lab/`](./module6-kickcat-lab/README.md); the demo is a 770 KB binary, no root,
      no NIC.
- [ ] **Measurement experiment: wired versus Wi-Fi.** One Pi on the router's Ethernet, one on its
      2.4 GHz AP, the same `iperf3`/`ping` run under class load. This is the Module 5 “shared medium”
      claim made measurable with hardware the class owns, and it feeds Module 2's choke point.
- [ ] **Termux demo on an old phone.** IoTempower and Node-RED on Android is officially supported
      (installation docs list Termux); run it once as the reuse story in [D29](./00-architecture-decisions.md#d29).
- [ ] **Hardware logistics.** 15× 5 V/3 A supplies (do not power a Pi from the router's USB), A2
      endurance SD cards plus one master image, and a small 5-port switch where a pod needs laptop,
      Pi and a second device wired at once.

## Before the next semester (reset)

- [ ] **Check the syllabus wording after the Module 7 restructure.** Goal 8 says "manage,
      configure, and update **multiple** M5Stack nodes over-the-air". Module 7 now has every pod member
      flash a board and take one OTA, and the fleet deployment lives in the project must-have. Check
      whether goal 8 should say "ESP32 / M5Stack" and whether "multiple" is now met by the pod rather
      than by one student. If the wording is too thin, the fix is in the syllabus (assessment home),
      not in the module.

- [x] **Sweep Modules 6–9 against D26 and D27.** Done 2026-11-30: Module 6 (310 → 190 lines)
      now has four rounds with one dated source each, the two protocol tables merged into one, and
      the study plus the bridge scripts in appendices. Module 7 (397 → 196) was restructured again
      on 2026-12-01: Python service + one real OTA + a fleet drill, with the Pi hand-out moved to
      Module 8. Module 8 (161 → 139) lost the duplicated
      pointers/LLM block and the session-arc diagram; Module 9 needed only its evidence list
      aligned. Remaining debt: Module 4's four "Theory you need" boxes (below).

- [ ] **Pack the hardware box for the stretcher.** ESP32/M5Stack boards and the sensors students will
      ask for (temperature, light, distance). Task 5 is optional and on demand - bring a few of each,
      and keep a note of what went out and came back.
- [ ] **Watch the timing of the four new tasks.** Module 4 is now HTTP baseline → MQTT deep dive → a
      little CoAP → bridges (at least three, one reverse). If the day runs short, Task 3 (CoAP) is the
      one to drop or hand out as homework; the bridges must not be the thing that gets cut. The router
      MicroPython service from the old module survives only as one possible bridge target.

- [ ] **Rename the closing section in Modules 1 and 2 to `## 📚 Resources`.** Modules 3–9 were
      renamed in WS 2026/27, because the section now also carries comparison material (Tailscale,
      NetBird, Headscale) and not only "go deeper" links. Modules 1 and 2 still say
      `## 📚 If you want to go deeper`; they were left alone so the rename stayed out of the two
      modules that had already been taught this run. No anchor links point at the old heading, so
      the change is safe whenever it happens.
- [ ] **Re-run `./tools/check-all.sh`** from the repository root before the first session.
- [ ] **Check the DRAFT BOUNDARY positions** against what was actually taught. Move each boundary
      to the first genuinely provisional section, not to the end by habit.
- [ ] **Re-check the session mapping and hardware assumptions** against the real semester calendar
      and the router/node count that was actually available.
- [ ] **Build the slot-by-slot time breakdown from the real calendar.** For every date record the
      time, the type (Übung / Praktikum / betreutes Selbststudium), the minutes, and the school
      hours (45-minute units); sum by type and by day, and check the total against the module
      handbook. Then check that the number of days still fits the module and project distribution.
      The Sensors class needed this in 2026-11: a 90-minute slot is **two** school hours and a
      180-minute slot is four, so a block-count model silently undercounted the term by four hours.
      Keep the breakdown in the instructor notes, not in the student-facing syllabus.
- [ ] **Switch to one reflection per teaching day.** The instructor's rule across all classes is one
      logbook entry after each teaching day or session, whether the class is taught as a block or
      spread over weeks. This class currently specifies one entry per teaching block. Align the
      points table, the reflection-format section, and the `Reflections/refNN.md` evidence in every
      module (ten entries for ten days). The Sensors class made the change in 2026-11: nine entries
      for nine days, still 4 points.
- [x] **Adopt the intermediate German grades (1.3, 1.7, 2.3).** The grade-scale table bands points
      (14–15 = 4.0, 16–17 = 3.0, 18–19 = 2.0, 20 = 1.0) and never awards 1.3, 1.7, or 2.3. The
      Sensors class uses the fine 20-point table (20 = 1.0, 19 = 1.3, 18 = 1.7, 17 = 2.0,
      16 = 2.3, 15 = 3.0, 14 = 4.0, below 14 = 5.0) plus a documented 2.7 case for an overall 3.0
      with an exceptionally shaped portfolio. Change the syllabus only - assessment is
      examination-law territory (D4).
      **Done 2026-11-17:** the fine table, the 2.7 case, and the “orientation, assessed as a whole”
      note are in the syllabus. Keep the tone descriptive; do not turn the table into a task-point
      calculator.
- [ ] **Genericize the certificate naming scheme in the tracked notes.** Concrete ranges (the
      service and student ranges), the admin host name, and the overlay address prefix were removed
      from tracked files on 2026-11-17. What remains is the scheme itself: `hsbi-netiotNN` in
      [D21](./00-architecture-decisions.md#d21), [TODO](./TODO.md), and
      [`nebula-session.md`](./nebula-session.md), plus `routerNN.hsbi-netiot.ulno.mesh` in the TODO.
      It was kept because students meet the group name in class and the scheme explains the model.
      Decide next run whether the workbook and notes use placeholders (`<pod-group>`, `<pod-name>`)
      and leave the real scheme in the CA workspace with the rest of the overlay detail.
- [ ] **Review the discussion map after the de-bloat.** Every round should still name the learning
      goal and theory box its discussion checks; fewer steps must not mean fewer checks on
      understanding.
- [ ] **Keep the safety net visible.** The de-bloated version may leave more room for failure, but
      flashing, extroot, credential handling, and recovery must remain explicit and demonstrable.

## Shared vocabulary with Sensors

- [ ] **Adopt Task → Subtask → Evidence when the modules are next revised.** The Sensors workbook
      settled the student-facing naming in
      [ADR D21](../../hsbi-sensors-actuators-10d/instructor-notes/00-architecture-decisions.md#d21):
      every main divider is `Task N - <outcome>` with `Proves:`/`Produces:`, subtasks are short
      unnumbered moves (max four), every task ends with a standing `Log it`, and the module
      closes with an exchange/evidence task. “Stage”, “Round”, and “Studio” retire as activity
      names. Do not rename by hand mid-run; fold it into the next module revision so students meet
      one vocabulary across the three workbooks.
      **Status 2026-12-02:** Modules 1, 3–9 use Task (5 and 6 renamed this run); Module 2 is the
      last one to migrate.

## Deliberately not in this TODO

- A Module 2 rewrite during the run. Module 3 is next; the redesign waits.
- Removing the story, the discussion log, or the portfolio sections. Those are working parts of the
  format.
- Replacing safety-critical instructions with “let students discover it”. A bricked router is not a
  learning outcome.
- Copying the Databases assessment or module numbers. This class has its own syllabus.
