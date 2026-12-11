# Module 3 – Overlay Networks: Nebula & Remote MQTT

[← Back to Module 2](./02-local-networking-and-gateways.md) | [Quick module index](./00-index.md) | [Next: Module 4 →](./04-mqtt-and-integration.md)

**Course placement:** Fri 2026-11-20 — the overlay challenge: Nebula on the pod router, then one MQTT message to Node-RED and one command back.

## 🎯 Learning Goals

By the end of this module, you can:

1. Explain what an overlay network is and when it beats a port forward: changing WAN addresses, campus firewalls, CGNAT/DS-Lite, hole punching. *(The NAT variants are optional depth; know the shape of the problem.)*
2. Deploy a Nebula node from a bundle on the router, and explain what the CA, the certificate, the key, and the config each do.
3. Draw a network architecture involving an overlay network and explain the network and the roles in the mesh (nodes, certificate, peer, lighthouse).
4. Make the router the pod's gateway into the overlay, reach your Node-RED instance on the Optiplex cluster through the overlay, and move one MQTT message each way.

## 📖 The Challenge — The Exhibition Across the City

**Lumenwerk Gütersloh GmbH** has installed an interactive light sculpture in a partner museum across town. Creative director **Mara Voss** wants to update the animation and read the sensor logs without driving over. The museum network is behind a campus firewall: no public IP, no inbound ports, no help from their IT.

Technician **Jonas Feld** tries a port forward, then dynamic DNS, then gives up. The broker is on the pod router, the dashboard runs on a Node-RED instance on the class cluster. Mara asks the question behind today: *"How do we reach the sculpture and the dashboard without asking anyone to open a hole in their firewall?"*

**Your challenge.** Give the sculpture a private address without opening a port, then move one MQTT message from the pod broker to Node-RED and one command back. **The sculpture is simulated:** a publisher on the laptop or the router stands in for it, the Node-RED flow is the animation, and no sensor hardware is involved.

### Your portfolio entry — sections in `Module03/README.md`

- `## Overlay plan` — the underlay/overlay sketch, the overlay addresses, the lighthouse, the Node-RED host, the MQTT path, and the note to Mara.
- `## Study log` — what you actually needed, what surprised you, the LLM answers you checked. One pod member keeps it; the others link to it and add one sentence.
- `## Bundle notes` — what the bundle contains and where it went. **No keys, no certificates, no credentials.**
- `## Discussion log` — one line per discussion: who listened, what they asked.
- `## Remote proof` — the ping/ssh output from another network, and the Node-RED URL.
- `## MQTT through the overlay` — broker address, topics, the flow, the command that changed an output.

### Two rules that keep this clean

- **The bundle is a credential.** One archive per pod, never shared, never in Git, chat, or a screenshot; delete it after installing. If one leaks, say so — one certificate is re-signed, not everybody's password.
- **Node-RED is a shared service.** The router routes and brokers; the *cluster* runs the flow — never install Node-RED on the router. Use the class login on the board (`admin` / `iotempire`); it is a lab credential, not a personal password.

## 🧭 How this works

There is no separate study phase: each task gives you the theory when the task makes you want it. End every task by showing your artefact to **one person at another pod** and asking the discussion question — a brag, not a quiz — then write one line in `## Discussion log`. Take a study break when a task raises a question you cannot answer; explaining it to someone is the test. **The order is a suggestion**: if the bundle install fights you, ask for the live demo and come back.

*Hardware per pod:* the Module 2 router with extroot, one bundle, laptops, and your assigned Node-RED on the cluster.

## The Build — **Challenging**

### ★ Task 1 — Connect your router to the overlay

**Proves:** Goal 2 · **Produces:** `nebula1` up with its mesh address, and the lighthouse reachable.

*Deutsche Fassung dieser Anleitung:* [Nebula auf OpenWrt einrichten](./03-annex-nebula-openwrt-de.md).

This is the path that works on the pod routers (OpenWrt + LuCI):

1. **Get your bundle.** Your instructor posts a `croc` code per pod. Open <https://getcroc.com/#receive> and follow the receive instructions — it works in the browser, no install needed. Prefer the command line? Download the binary from <https://getcroc.com/> and run `croc` then enter your code. Check that the archive was for **your** pod — the ID is on the label on your router. Keep code and archive to yourself; both are credentials.

2. **Install the protocol.** *System → Software*: install `luci-proto-nebula`, then **reboot the router**. Over SSH: `apk update && apk add luci-proto-nebula && reboot`.

3. **Unpack and copy four files to the router.** Unzip the archive (Windows: right-click → *Extract All*, macOS: double-click, Linux: `unzip`). You need exactly four files: `ca.crt`, `<host>.crt`, `<host>.key`, `config.yml`.

   Open a terminal — PowerShell on Windows (10/11 ships `scp` with the OpenSSH client), Terminal on macOS, your shell on Linux — and `cd` into the unpacked folder. Tip: type `cd `, then drag the folder from the file manager into the terminal window.

   ```bash
   ssh root@192.168.14.1 "mkdir -p /etc/nebula"
   scp -O ca.crt <host>.crt <host>.key config.yml root@192.168.14.1:/etc/nebula/
   ```

   `scp` does not create the target directory, and the Nebula packages do not create `/etc/nebula` either — the first line does. `-O` because OpenWrt has no sftp server. If `scp` is missing on Windows: *Settings → Apps → Optional features → OpenSSH client*.

4. **Check it over SSH** — the same login you used in Module 2:

   ```bash
   ssh root@192.168.14.1
   ls -l /etc/nebula/
   chmod 600 /etc/nebula/*.key
   grep -E 'ca:|cert:|key:' /etc/nebula/config.yml
   ```

   All four files must be in `/etc/nebula/`, the key at mode `600`, and the three paths in `config.yml` must point at `/etc/nebula/…`. **Not** `/etc/config/` — that is UCI's directory.

5. **Interface.** *Network → Interfaces → Add new interface*: name `nebula1`, protocol **Nebula Network**, config file `/etc/nebula/config.yml`. Put it in a new firewall zone `nebula`, save and apply. The device `nebula1` appears with its mesh address; LuCI may still show the interface as *pending* — that is expected.

   > [!TIP]
   > **Name and `tun.dev` must match.** Your bundle says `nebula1`, so the interface must be `nebula1` too. If they differ, the protocol starts and dies immediately, and the error repeats both names in a way that looks like they agree — read for a trailing space.
6. **Firewall.** *Network → Firewall → Zones*: open `nebula` (or **Add** it, if you left the zone unspecified in step 5):
   - Input **accept**, Output **accept**, *Intra zone forward* **reject**.
   - **IPv4 Masquerading** on — the mesh only accepts source addresses from the certificate.
   - *Allow forward to destination zones*: nothing. *Allow forward from source zones*: `lan`.
   - *Covered networks*: leave empty — this is **not** the device field, despite the similar name.
   - *Advanced Settings → Covered devices*: `nebula1`. Press **Enter** after typing it, otherwise LuCI does not accept the token.

   The covered device is the decisive setting: because the interface never comes "up", the zone would otherwise have no device and LAN→mesh traffic is refused.
7. **DNS.** *Network → DNS*, not the DHCP page — the two are separate menu entries:
   - **DNS Forwards**: `/ulno.mesh/10.100.0.1` — queries for `*.ulno.mesh` go to the mesh DNS.
   - **Filter → Domain whitelist** (rebind protection): `ulno.mesh` — otherwise dnsmasq discards private 10.x answers and logs *possible DNS-rebind attack detected*.

   Then **Save & Apply**; both tabs stay unsaved until you do.
8. **Test.** On the router (`ssh root@192.168.14.1`): `ping vps.ulno.mesh` (DNS works and the lighthouse answers). From a laptop on the pod LAN: `ping ulno-oldplex02.hsbi01.ulno.mesh` — every service host is `ulno-oldplexNN.hsbi01.ulno.mesh`.

Because of masquerading every LAN device appears in the mesh as the router. Whether a mesh service answers is decided by the **Nebula firewall rules on the other side**, which select the router's certificate and groups.

> **Story hook.** *Mara's keys.* She does not want an account on a museum server. She wants the sculpture to have its own address and its own key — and to be able to revoke one machine without changing everybody's password.

> **Show and ask.** Show the `nebula1` address. *"Which file in the bundle is the credential, and what happens if it leaks?"*

### ★ Task 2 — Reach Node-RED and move one message

**Proves:** Goal 4 · **Produces:** Node-RED open from a pod laptop, one MQTT round trip, a path sketch.

1. From a laptop on the pod LAN, open the URL on the board (`http://<optiplex-host>:1808x`) and log in.
2. In Node-RED: an `mqtt in` node on `pod<NN>/#`, an `mqtt out` node to `pod<NN>/<device>/set`, and one inject. Broker address: the **router's overlay address**, port `1883`. Pick a device name that fits the story, for example `led` or `ledwall` — you are simulating Mara's sculpture, not wiring one.
3. Send one command to a topic you chose and watch it from another client change.
4. Draw the path: simulated sensor → pod broker → overlay → Node-RED → overlay → pod broker → simulated actuator. Mark the two rules that allowed it: the group rule on the service host, and the router's forward + masquerade.

> **Story hook.** *The dashboard is in the class, the broker is in the basement.* The sculpture publishes locally; the dashboard runs across town; nobody opened a port.

> **Show and ask.** Show the flow and the output that changed. *"Which two rules made the message move?"*

**⬇︎ ===== DRAFT BOUNDARY — content below is a provisional draft ===== ⬇︎**

### ◇ Task 3 (optional) — A certificate for your laptop

If you have admin rights on your laptop, join a second node with its own bundle and show two overlay addresses for one pod. Explain why that is normal and not a mistake. The laptop bundle is a credential too: do not share it and get it from the instructor (for example via croc). On Windows, `nebula.exe` has to be on the machine first — see the [bundle section](./Z-resources-bank.md#nebula-bundles--the-class-ca) of the resource bank. Without admin rights, skip this — the router path is the default and full evidence.

> **Show and ask.** *"What does the second node prove that the router path did not?"*

### ★ Task 4 — Draw the networks and name the layers

**Proves:** Goals 1 and 3 · **Produces:** the `## Overlay plan` section, including a short note to Mara.

1. **Underlay.** Museum firewall, campus, home, mobile: where does each connection actually leave the building?
2. **Overlay.** Virtual addresses, the lighthouse, the peers. Mark the tunnel, and mark everything the lighthouse is **not** on.
3. **Layers.** In the final overview picture, write the OSI layers each connection touches — at least where the tunnel starts and where it ends. This picture is the map you will reuse for the rest of the class, so label it for someone who was not in the room.
4. **Explain it in three sentences.** What an overlay is; what the lighthouse does (and that it only relays when two peers cannot punch, e.g. behind one NAT or CGNAT); what the instructor had to prepare, and how you would repeat it for another site.
5. **Answer Mara.** Under the sketch, write 5–8 sentences to Mara Voss — a creative director, not an engineer. She asked how you reach the sculpture and the dashboard without anyone opening a hole in a firewall: answer that, say what she can do now that she could not before, what did **not** change in the museum network, and one limit she will notice (both ends must run the client; a path through the relay is slower than one on the same LAN).
6. **Widen the view.** Read the [nebula-manager](https://github.com/iotempire/nebula-manager) README and one page each on [Tailscale](https://tailscale.com/) and [NetBird](https://netbird.io/) — optionally [Headscale](https://github.com/juanfont/headscale), the self-hosted control server for Tailscale clients. Three sentences in `## Study log`: what they give you that Nebula does not, and why this class runs its own CA instead.

*Pointers:* [Nebula docs](https://nebula.defined.net/docs/), [NAT traversal](https://en.wikipedia.org/wiki/NAT_traversal), [UDP hole punching](https://en.wikipedia.org/wiki/UDP_hole_punching).

> **Story hook.** *Nothing was opened.* Mara's laptop is on a hotel Wi-Fi, the sculpture sits behind the museum firewall, and they still talk. The proof is a `ping` and an `ssh` prompt, not a diagram.

> **Show and ask.** Hand your sketch to someone and ask them to explain one hop without your notes.

### ★ Task 5 — Measure it

**Proves:** Goal 1 · **Produces:** two numbers and one sentence.

1. `ping` between your laptop, the router, and the measurement host `10.100.1.1`.
2. **Throughput against the class target** — the instructor runs an `iperf3` server on `10.100.1.1:5201` for everyone:

   ```bash
   iperf3 -c 10.100.1.1 -t 10          # uplink
   iperf3 -c 10.100.1.1 -t 10 -R       # downlink
   iperf3 -c 10.100.1.1 -t 10 -P 4     # parallel streams

   # LAN baseline, for comparison: run iperf3 -s on the router, then
   iperf3 -c 192.168.14.1 -t 10
   ```

   **Keep every test to 5–10 seconds.** A pod on eduroam is relayed through the class VPS: a minute at line rate spends the VPS traffic budget and measures the relay, not your network. One short run, one number, move on.
3. Where is it fast (same LAN), where is it slow (a hop through the internet, a relayed path)? Measure **loss** as well as latency: a 7 ms path that drops 40 % of its packets is slower than a 28 ms clean one. The [Nebula path notes](../instructor-notes/nebula-path-notes.md) carry a measured example and the four commands.
4. **Optional depth:** what are CGNAT and DS-Lite, and why does a peer behind them need a relay while a peer behind a home router usually does not?

> **Optional graphical aids.** The numbers are the evidence; these only make them easier to see.
>
> - **Latency over time:** [`gping`](https://github.com/orf/gping) draws a live graph for several hosts in one terminal — Windows, macOS, Linux (`winget install orf.gping`, `brew install gping`, `apt install gping`). For *where* the delay starts, `mtr` (Linux/macOS) shows latency and loss **per hop**; on Windows use **WinMTR**, which is maintained again.
> - **iperf3 without a shell:** **iperf3 Speed Test** (Android) and **HE.NET Network Tools** (Android/iOS) run a real iperf3 client against any `iperf3 -s`. Old Java wrappers for iperf2 are not worth installing on a laptop.
> - **Any device with a browser:** run **LibreSpeed** (`ghcr.io/librespeed/speedtest`) or **OpenSpeedTest** as one more container on the service host; a phone or a locked-down laptop then measures the overlay with nothing installed.

> **Show and ask.** *"Where did the path stop being a LAN, and how do you know?"*

### ◇ Task 6 (Stretcher) — The router as a node

**Proves:** Goal 4 · **Produces:** a MicroPython script that publishes and subscribes on the pod broker.

So far the router has been the broker and the gateway. Make it a **node** too:

1. Install MicroPython on the router (`apk add micropython`) and the `umqtt.simple` library — from the feed if present, otherwise copy it next to your script.
2. Write a script that connects to `192.168.14.1:1883`, publishes one reading per second to `pod<NN>/router/uptime`, and subscribes to `pod<NN>/router/set`.
3. Run it, publish a command from your laptop, and watch the router react — the script prints the payload it receives. The router carries no sensor and its status LEDs are not part of the lesson: the script is the device.

`paho-mqtt` does **not** belong here: it is CPython and stays the laptop client. On MicroPython the client is `umqtt.simple` from `micropython-lib`.

> **Show and ask.** *"What does this prove that the laptop client did not?"*

## 🔁 Curiosities — the harvest ritual is gone

We dropped the formal harvest. Keep collecting anyway: note the odd bits in `## Study log` and share them — in a reflection, on Discord, or by telling someone at another pod when you take a break. A bundle that installed but got no address, a peer that answers while another does not, MQTT that subscribes but cannot publish: these are the questions worth carrying forward, and two pods hitting the same one is worth a line in the class channel.

## ✅ Suggested evidence (proofs of the learning goals)

A suggestion, not a checklist — a better artefact of your own is worth more than a ticked list.

1. The overlay plan: the underlay/overlay sketch with the OSI labels on each connection, addresses, one sentence on why the lighthouse is not in the data path, and the note that answers Mara.
2. The deployment: `ip -brief addr show nebula1`, the overlay address, and bundle notes. **No key material.**
3. The remote proof: ping/ssh output from a different network, plus the Node-RED URL.
4. The MQTT round trip: flow, topics, the command that changed an output, and the two rules that allowed it.
5. The running log: `## Study log` and `## Discussion log`.
6. **Optional:** the MicroPython client on the router, the direct laptop join, or the B.A.T.M.A.N. showcase notes.

## Ask an LLM — then verify

Treat every answer as a claim to test against your own mesh.

- "Why does a port forward fail behind CGNAT and behind a campus firewall? What does an overlay do differently?"
- "What do certificate, private key, CA, and config each do in a Nebula bundle? What does revocation mean?"
- "A Node-RED instance can subscribe to the pod broker but cannot publish. Which layers would you check, in order?"

## 📚 Resources

Verified 2026-12-01. **Optional for this run** - the list was rebuilt after the session; the tasks and their per-round sources are the required path. Two habits: watch with the questions in hand, and if a link rots, say so in `## Study log`. If an AI summary left you with nothing, that is the signal: watch one video, answer its two questions, and write down what you still cannot explain.

**Watch one, then answer its questions in your log.** Pick by how you think — not all three.

- [How Tailscale Actually Works](https://www.youtube.com/watch?v=b2Im4vGpXn8) (video, ~15 min) — the four ideas in order: an encrypted tunnel, a key map, the reply rule, a relay. *While watching:* (1) Which part is the control plane, which is the data plane? (2) When hole punching fails, where does the packet go — and who could read it there?
- [What is an Overlay Network? — the basics](https://www.youtube.com/watch?v=PNMnqoiF0ck) (video, ~5 min) — underlay versus overlay with a road-network analogy. *While watching:* (1) What does the overlay add that the physical network does not have? (2) Why does an overlay need a coordination service at all?
- [NetBird Explained — architecture](https://www.youtube.com/watch?v=CFa7SY4Up9k) (video, ~10 min) — management, signal, relay, client. *While watching:* (1) Which of the four would you have to run yourself if you self-hosted? (2) What is the difference between the signal service and the relay?

**Read — lecture style, in this order.**

- [Tailscale: How it works](https://tailscale.com/blog/how-tailscale-works) — the canonical long read: hub-and-spoke, key distribution, NAT traversal, DERP relays. If you read only one text, this is it.
- [NetBird docs — Networks](https://docs.netbird.io/manage/networks) — the mental model of peers, routing peers and policies; the closest published description of what this class builds.
- [WireGuard: the paper](https://www.wireguard.com/papers/wireguard.pdf) — sections 1–2 only; why the tunnel is ~4,000 lines and what that buys.
- [MIT 6.857 — Security analysis of WireGuard](https://courses.csail.mit.edu/6.857/2018/project/He-Xu-Xu-WireGuard.pdf) — a university course write-up; skim the threat model.
- [Nebula documentation](https://nebula.defined.net/docs/) — the overlay we run: lighthouses, certificates, firewall, relay.

**Compare and go deeper.**

- [Tailscale and ZeroTier explained](https://www.youtube.com/watch?v=wKaMnfPYDos) (video) — *while watching:* (1) Which control plane would you trust, and why? (2) What changes when the relay belongs to someone else?
- [Packet Pushers: WireGuard and overlay VPNs](https://packetpushers.net/podcasts/packet-protector/pp054-understanding-wireguard-and-overlay-vpns-with-tom-lawrence) (podcast, ~45 min) — engineers arguing about when an overlay is the wrong tool.
- [Headscale](https://github.com/juanfont/headscale) — a self-hosted control server for Tailscale clients; the closest thing to running your own lighthouse.
- [Tailscale](https://tailscale.com/), [NetBird](https://netbird.io/) — the managed overlays; same problem, someone else's control plane.
- [nebula-manager](https://github.com/iotempire/nebula-manager) — the class CA and bundle tool: [bundles](https://github.com/iotempire/nebula-manager/blob/main/docs/bundles.md), [certificates](https://github.com/iotempire/nebula-manager/blob/main/docs/certificates.md), [firewall](https://github.com/iotempire/nebula-manager/blob/main/docs/firewall.md).
- [OpenWrt firewall](https://openwrt.org/docs/guide-user/firewall/firewall_configuration) — zones, forwarding, masquerading; the other half of every overlay rule.
- [NAT traversal](https://en.wikipedia.org/wiki/NAT_traversal), [UDP hole punching](https://en.wikipedia.org/wiki/UDP_hole_punching), [Node-RED documentation](https://nodered.org/docs/).
- [MicroPython](https://micropython.org/) and [`umqtt.simple`](https://github.com/micropython/micropython-lib/tree/master/micropython/umqtt.simple) — the stretcher's MQTT client on the router.
- [B.A.T.M.A.N. advanced](https://docs.kernel.org/networking/batman-adv.html) and its [OpenWrt guide](https://openwrt.org/docs/guide-user/network/wifi/mesh/batman) — a **Layer-2** mesh where every node forwards for the others, with no lighthouse and no per-peer tunnel. That is truer to the word *mesh* than the overlay here — which is exactly why the two get confused.
- The [resource bank's Nebula bundle sheet](./Z-resources-bank.md#nebula-bundles--the-class-ca) and [networking snippets](./Z-resources-bank.md#networking-snippets-copypaste).
- **If mesh clients cannot reach the router's broker,** check that Mosquitto listens on `nebula1` (or `0.0.0.0`) with `netstat -ltn` on the router — the broker's bind address is the usual culprit.

---

[← Previous: Module 2](./02-local-networking-and-gateways.md) | [Back to front page](../README.md) | [Quick module index](./00-index.md) | [Next: Module 4 — MQTT Deep Dive & Integration →](./04-mqtt-and-integration.md)
