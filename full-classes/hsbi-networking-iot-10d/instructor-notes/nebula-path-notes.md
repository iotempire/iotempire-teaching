# Nebula path notes - measured, 2026-12-11

> Public. Students may read this: it is a measurement card, not extra material. It exists because
> "the overlay is slow" is not a diagnosis, and because the class runs demos across exactly this kind
> of path.

Measured 2026-12-11 between `ulno-ge75` (wired, behind a campus router) and `ulno-zbook` (eduroam
Wi-Fi). Both leave campus through the **same NAT** (`212.201.138.168` / `.169`), overlay addresses
`10.100.0.3` and `10.100.0.7`, measured against `vps.ulno.mesh` (`10.100.0.1`).

**Status: open.** Four measurements on one day. The hairpin explains why sparse-traffic loss varied
between runs, and it is not the whole story: the **bulk stall survives a change to a relayed path**,
and it also survives power save being turned off and a 40 MB TCP transfer to the internet that runs
at 33 Mbit/s. Do not quote the first run as the explanation - see
[What the nebula log says during a stall](#what-the-nebula-log-says-during-a-stall).

## The numbers

| Path | Result |
|---|---|
| Overlay `10.100.0.7`, 20 pings at 5/s | 20-50 % loss, 7-128 ms, spikes to zbook on both paths |
| Overlay, DF, payload 56 / 600 / 1200 / 1272 B | **40 % loss at every size** |
| Campus underlay `10.132.119.166`, 20 pings | **0 % loss**, 5-126 ms |
| Campus underlay, DF, 1372 and 1472 B (1400 / 1500 total) | **0 % loss** |
| Overlay TCP (`iperf3`) | handshake completes, **0 bytes/s**, cwnd 1.2 KB, 16 retransmits |
| `10.100.0.1` (the VPS) | **0 % loss**, 14.3 ms, mdev 0.37 - the path *to* the relay host, not proof that relaying happened |
| ge75 → `10.132.119.166:5202` TCP | **SYN dropped** - eduroam accepts no inbound |

Zbook's overlay RTT of 5-12 ms is the proof that the traffic was direct: a relayed round trip cannot
be shorter than the sum of both legs to the relay (about 14 + 26 ms). The relay was also *not
configured* on this host - see [What the generated config is missing](#what-the-generated-config-is-missing).

### Second measurement, same day, unchanged config

Hours later the same commands gave **0 % loss** at 5 pings/s (56 B and 1272 B) and a minimum RTT of
30 ms instead of 7 - and the bulk test told the real story:

| Test | Result |
|---|---|
| `ping` 15x at 5/s, 56 B and 1272 B | 0 % loss, min 30 ms, avg 53-57 ms |
| `iperf3` forward, 6 s | 31.8 Mbit/s in the first 2 s with **359 retransmits**, `cwnd` down to 1.22 KB, then **0 bytes for 4 s** |
| `iperf3` reverse, 15 s | **0 bytes** the whole time |

The fault is **rate-dependent and intermittent**, not a fixed property of the path: sparse traffic
passes, a sustained flow is dropped after a short burst. That explains the two observations that
looked contradictory - an SSH session that types with no lag, and an `iperf3` run that freezes. It
also means a `ping` at a few packets per second is **not** a test of this path, and "it feels fine now"
means "my traffic was sparse".

The path itself had also changed: minimum RTT 30 ms rather than 7, so the mapping was not the same one.
Both runs were direct - no relay is configured - and the campus NAT simply behaved differently.

### Third measurement: relay configured, and the stall stays

`relay: [10.100.0.1]` was added on zbook and the service restarted. The log proves the path changed:
`Attempt to relay through hosts`, `send CreateRelayRequest relay=10.100.0.1`, and
`Handshake message received ... from="217.160.138.8:4545 (relayed)"`. The path is now relayed.

| Test | Direct (run 1) | Direct (run 2) | **Relayed (run 3)** |
|---|---|---|---|
| ping 5/s, 56 B | 40 % loss | 0 % loss, min 30 ms | **0 % loss, min 32 ms** |
| ping 5/s, 1272 B | 40 % loss | 0 % loss | **0 % loss, min 33 ms** |
| `iperf3` forward 10 s | 0 B/s | 33 Mbit/s for 2 s, then 0 for 4 s | **33 Mbit/s for 2 s, 311 retransmits, then 0 for 8 s** |
| `iperf3` reverse | 0 B/s | 0 B/s | **0 B/s for 10 s** |

So the relay fixed the sparse-path loss but **not the bulk stall**. That falsifies the hairpin as the
whole story: the hairpin explains why sparse loss varied between runs, but something that survives
the change of path takes the tunnel down whenever a flow gets going.

### Fourth measurement: power save off, same stall

`sudo iw dev wlan0 set power_save off` on zbook; the setting reads `Power save: off`. The direct path
came back (ping min 6 ms instead of 32), but:

| Test | Result |
|---|---|
| ping 5/s, 56 B | 20 % loss, min 6.1 ms |
| ping 5/s, 1272 B | 20 % loss, min 10.6 ms |
| `iperf3` forward 10 s | **0 bytes**, 35 retransmits, `cwnd` 1.2-2.4 KB |
| `iperf3` reverse 10 s | **0 bytes**, 28 retransmits |
| `scp -l 1000` (1 Mbit/s), 2 MB | did not finish inside 90 s |
| zbook `rx_dropped` during the test | unchanged (142402): **the laptop is not dropping them** |

So power save is ruled out, and so is a simple rate cap: even 1 Mbit/s does not get through.

The control, same laptop, Nebula out of the picture: `curl` against a Cloudflare speed endpoint moved
**40 MB down at 33 Mbit/s and 20 MB up at 23 Mbit/s**. Wi-Fi and campus NAT sustain bulk TCP at
roughly the rate the tunnel reaches in its first two seconds.

### What the nebula log says during a stall

```text
zbook: Tunnel status vpnAddrs=[10.100.0.3] tunnelCheck="map[method:active state:dead]"
ge75:  Tunnel status vpnAddrs=[10.100.0.7] tunnelCheck="map[method:active state:dead]"
ge75:  Handshake message sent ... udpAddrs="[212.201.138.169:29168 10.132.119.166:46487]"
ge75:  Attempt to relay through hosts ... relays=[10.100.0.1]
```

Both ends declare the tunnel **dead**, then re-handshake, roughly every 15 seconds, and ge75 offers
both a public (hairpin) and an internal address for zbook. The stall lines up with this churn: the
tunnel is not a stable flow, it is a session that keeps being declared broken and rebuilt.

That leaves two candidates, neither on the endpoints:

1. **A stateful middlebox on zbook's path** (the campus NAT, or the AP's client handling) dropping or
   re-mapping the tunnel's UDP in bursts, which is what makes Nebula call the tunnel dead.
2. **Endpoint churn**: zbook's `listen.port: 0` plus a NAT that re-assigns mappings gives the
   lighthouse a port that later means nothing, so one direction keeps sending into a black hole.

The client-side check that separates these from "the overlay is bad" is a **different network**: put
zbook on a phone hotspot (new public address, no campus middlebox) and repeat the four commands. If
it is clean there, the campus path is the cause and no client setting will fix it.

## The mechanism

Both endpoints sit behind the same campus NAT, so Nebula's "direct" path is a **hairpin**: ge75
learns zbook's *public* endpoint from the lighthouse and sends to the NAT address that maps zbook's
UDP port, and the NAT has to turn that around and send it back inside. On that occasion the hairpin
dropped roughly 40 % of the UDP regardless of packet size, and with TCP's retransmit backoff it
appeared to lose the mapping entirely - which is why an SSH session felt like a modem and an `iperf3`
run moved zero bytes while still connecting.

The relay would be the *longer* path - both legs to the VPS add up to about 40 ms - but the clean
one, because each host has its own ordinary outbound UDP flow to `vps.ulno.mesh` and nothing has to be
hairpinned. **It was not available on this pair:** zbook's generated config has no `relay:` block, so
the lighthouse advertises no relay for it and the traffic could only ever be direct (which the 7 ms
confirms). For TCP, 40 % loss is not a slow path, it is a dead path. That is why `ssh -J
ulno-framework` feels fixed: it replaces one lossy end-to-end TCP with two clean ones - and each hop
is itself a direct tunnel, because the framework's path to zbook does not hairpin.

Separately, zbook's eduroam Wi-Fi adds 100+ ms stalls on **both** paths. That is airtime or power
save, and it stays after the loss is fixed.

## Which path am I on, and which knobs exist

RTT alone identifies the path here: a relayed round trip is the sum of both legs to the relay (about
14 ms to the VPS from ge75 plus 26 ms from the VPS to zbook, so ~40 ms), while the measured direct
path was 5-12 ms. Two exact checks:

- **Log.** `journalctl -u nebula | grep "Handshake message received"` - a plain underlay address in
  `from` / `udpAddrs` is a direct tunnel; a `(relayed)` marker names the relay.
- **Relay host.** `tcpdump -ni any udp port 4545` on `vps.ulno.mesh` while the two peers talk (4545
  is this class's lighthouse port, not the default 4242): relayed traffic appears there, direct
  traffic does not.

The config, in the order worth checking:

| Key | Where it lives | What it does |
|---|---|---|
| `relay.am_relay: true` | the relay host (`vps.ulno.mesh`) | makes it willing to forward |
| `relay.relays: [10.100.0.1]` | the **destination** host | lists the relays peers may use to reach it; the lighthouse advertises this list |
| `relay.use_relays: true` | both clients | allows using a relay at all |
| `punchy.punch: true` | both peers | on an incoming handshake, punch back to open the local NAT |

Nebula tries a relay **only when direct connectivity fails**. A direct path that works badly is never
abandoned for a relay, which is exactly why a 40 % loss hairpin persists. `punchy.punch: false` can
make direct establishment fail, and so push the traffic onto the relay, but it is global per host: it
removes direct reachability from everywhere, including paths that are fine. Treat it as an experiment
measured with the four commands above, not as the fix.

### What the generated config is missing

`nebula-manager` writes the client config without a `relay:` block, so no relay is advertised for that
host and a failed direct handshake has nowhere to go. zbook's config as of 2026-12-11:

```yaml
static_host_map:
  "10.100.0.1": ["vps.ulno.net:4545"]     # the class lighthouse, on port 4545
lighthouse:
  am_lighthouse: false
  hosts: ["10.100.0.1"]
listen:
  host: 0.0.0.0
  port: 0                                  # random port; the lighthouse learns the mapping
punchy:
  punch: true
  respond: true
  delay: 1s
# no relay: block - so this host cannot be reached through a relay at all
```

To make the VPS usable as a fallback, two edits:

```yaml
# on the relay host, vps.ulno.mesh / 10.100.0.1
relay:
  am_relay: true

# on every client that should be reachable through it, zbook included
relay:
  am_relay: false
  use_relays: true
  relays:
    - "10.100.0.1"
```

Then restart nebula and confirm with the log line or the `tcpdump` above. This gives a **fallback**, not
a preference: the hairpin still wins whenever its handshake succeeds, which it does.

The firewall in the same file is `inbound_action: accept` with one rule (`port: any, proto: any,
group: ulno`), so inbound overlay traffic from the class group is allowed - the loss is not the
firewall. `listen.port: 0` means a random port per start, which is why the lighthouse, not a fixed
port, is what makes the punch possible.

## Is it MTU? No - and here is how to tell

The size sweep is the test. An MTU fault has a cliff: small packets arrive, and everything at or
above one size disappears, so a DF probe fails at 1472 and succeeds at 1450, `tracepath` reports a
lower pmtu, and the first big TCP burst freezes the connection.

Here nothing has a cliff:

- `tun mtu` is 1300 on both hosts, so MSS inside the tunnel is clamped to 1260, and the outer Nebula
  packet (~1300 plus header) stays under 1500.
- Overlay DF pings lose 40 % at 56 bytes and 40 % at 1272 bytes - the same rate, so loss is not
  size-related.
- The campus underlay carries full-size 1500-byte DF probes to a Wi-Fi client with 0 % loss, so
  neither the wire nor the campus path fragments.
- The failing TCP connection had `cwnd` down to 1.2 KB and still moved nothing, while a 1200-byte
  ICMP echo got through six times out of ten. If packets of that size were impossible, both would
  fail.

An MTU fault is still possible on other paths - a pod router on PPPoE (1492) or a home DS-Lite link
is where to look - but it is not the fault here, and the 1300 tunnel MTU is exactly the headroom
that keeps it from becoming one.

## What this means for the class

- **Do not build a demo on a "direct" link between two clients behind the same NAT.** It looks
  connected and behaves like a dead link.
- **eduroam is client-only.** Inbound TCP to a student laptop is dropped, so "just connect to the
  laptop's campus address" is not an option; the overlay has to be helped from the inside (pod router,
  relay, or a host with a real address).
- **Measure with a flow, not with pings.** 5 pings per second passed at 0 % loss while a `iperf3`
  stream sent 31.8 Mbit/s for two seconds and then froze. A path is good only if a sustained transfer
  stays up; a single `ping` proves nothing about it.
- **For bulk work in the room**, do not assume any single path is good: measure with `iperf3 -t 10`
  first. A relay is not automatically the answer - here it fixed the sparse loss and left the bulk
  stall in place - and a framework hop (`ssh -J`) is two separate TCP connections, so it changes the
  traffic shape, not just the route. For reachability, the overlay is fine.

## Reproduce it

Run on both hosts, then compare:

```sh
ping -q -M do -s 56   -c 10 -i 0.2 <peer-overlay-ip>     # small, tunnel
ping -q -M do -s 1272 -c 10 -i 0.2 <peer-overlay-ip>     # full tunnel MTU
ping -q -M do -s 1472 -c 6 <peer-underlay-ip>            # 1500-byte underlay probe
iperf3 -c <peer-overlay-ip> -t 10                          # connect? and does it stay up for 10 s?
```

Read the `iperf3` output as a timeline, not a total: a fast first second followed by `0 bytes/s` and
`Retr` climbing is this fault, and the total bitrate hides it. Ten seconds, not six, because the
stall showed up at second three.

Caveats: one host pair, one day, one location. Repeat before generalizing, and treat the numbers as
an example of the *method*, not as properties of "the overlay".
