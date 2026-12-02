# The network we actually have

<!--
Render: ./render-slides.sh 02-why-nebula.md
Three slides, meant to be dropped into any deck (no title slide).
-->

- Campus: every connection leaves through **one public IPv4**; no IPv6; eduroam isolates clients.
- Home connections: **CGNAT** - no usable inbound port.
- 15 pods: each behind its own router and NAT, on whatever uplink the pod has that day.
- What the class needed: every pod reachable, **no port forwards**, no public broker, no account per student, data stays ours.
- Nebula: a **certificate per node** and one lighthouse; one binary; open source.
- Result: one address space - `10.100.0.0/16` - over networks that cannot reach each other.

<!--
Note: 60 seconds. Draw the three boxes (campus, home, VPS) on the board if there is one.
The point is that nothing in the physical network changed; every node runs a client.
This is also the exercise the students get: draw your own path with real addresses.
-->

---

# Why Nebula, and not something else

- Port forward per device - impossible behind CGNAT and campus NAT, and it is a per-site decision.
- Public broker or cloud - cost, data ownership, and nothing left to learn.
- WireGuard per student - still needs a reachable endpoint, accounts and key handling: a VPN, not a network.
- Tailscale / NetBird - a SaaS dependency and an account per head; Headscale is self-hosted but more moving parts than one semester needs.
- B.A.T.M.A.N. - layer 2, one room; the city is layer 3.

What a new professor needed: **no procurement, no ticket to central IT, one VPS I administer**, reproducible next semester, and a stack students can read, fork and own.

*The cost we paid knowingly: relay traffic, a self-signed certificate in the chat, one more thing to debug.*

<!--
Note: 2 minutes. This is the honest slide, not the sales slide.

Bureaucracy: a public IPv4 block, a firewall change, or a centrally managed VPN service is a
semester project in a German university; a VPS and a certificate authority are not. That is not a
complaint, it is the constraint the didactics had to fit.

Didactics: the overlay is not only transport, it is the textbook. NAT, routes, certificates,
firewall rules and DNS are visible in it, and every pod has to reason about them. A SaaS overlay
would hide exactly the part we teach.

Caveat to say out loud: this is an experiment (D28), not a polished product. The relay costs VPS
traffic; the chat needed self-signed TLS; there is one more component that can break. We chose
that trade because the alternative was a class that cannot leave the room.
-->

---

# Why the packet takes a detour

- Two nodes behind the **same NAT** cannot reach each other through its public address: that is **hairpinning**, and the campus edge does not do it.
- eduroam isolates clients, so the LAN shortcut is closed as well.
- Both nodes keep an **outbound** session to the lighthouse; the NAT opens a mapping for each.
- The lighthouse **relays** between the two mappings. It sees addresses, not payload: encryption is end to end.
- Independent NATs (a pod at home) still connect directly - the lighthouse only introduces them.

<!--
Note: 90 seconds. This is the answer to Sebastian's question, and it is the same picture as the
board exercise in Module 3.

Draw two boxes inside one NAT outline and the VPS outside. Draw the direct arrow between the two
boxes and cross it out: the NAT would have to hairpin. Then draw both nodes' outbound arrows to
the VPS and the two relay arrows back.

Say the cost out loud: relayed traffic is VPS traffic, and the latency is two trips to the VPS.
Say what the relay cannot do: read the payload.
-->
