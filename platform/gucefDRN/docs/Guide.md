# gucefDRN guide

## The parts

- A **node** (`CDRNNode`) listens, connects and owns sessions.
- A **session** (`CDRNSession`) is a group of members. One member is the sequencer: in client-server the host, in peer-to-peer also the one that called `Host`. It decides who is a member.
- **Grids**, **streams**, **bulk transfers** and **messages** move data between members.

## Topology

| Choose | When |
|---|---|
| client-server (default) | one program has the authority, members need not reach each other |
| peer-to-peer | members can reach each other and direct latency matters |

In peer-to-peer a new member links with every earlier one. Until a direct link exists, and when it is lost, traffic goes through the sequencer. The sequencer does not move to another member: when it leaves, the session closes.

## Which data type

| You have | Use |
|---|---|
| state where only the current value matters: positions, readings, settings | a **grid** |
| a sequence where every entry matters and order matters: log lines, chat, events | a **stream** |
| one large block or file for one member | a **bulk transfer** |
| named files that members fetch on demand, in pieces | **resources** |
| a one-off notification or request | a **message** |
| the same simulation on every member | **lockstep** |

## Grids

- `CreateGrid` on the publisher, `Subscribe(name)` on the others, then `FindGrid(name)` once announced.
- Authority: `HOST` (default, only the sequencer creates it), `OWNER` (the creator writes, any member may create), `PROPOSAL_VOTE` (changes are voted on).
- With `HOST` authority `SetValue` on a member sends a proposal. It is accepted unless you restrict writes, see [Security](Security.md).
- `reliable = false` (default): a change travels unreliably and is sent again until acknowledged, while `deltaAgainstAck` is on. Intermediate values may be skipped. `reliable = true`, or a key listed in `reliableKeys`: changes go ordered and reliable.
- Changes are collected and sent `sendRateHz` times a second. A value that changes five times between two updates is sent once.

| Grid setting | Default | Meaning |
|---|---|---|
| `sendRateHz` | 20 | updates per second, 0 = every tick |
| `maxBytesPerTick` | 0, no limit | size of one pass over the changed keys; it spreads an update over ticks and does not limit bandwidth |
| `maxBytesPerSecond` | 0, no limit | average bytes per subscriber |
| `deltaAgainstAck` | true | unreliable changes are sent again until acknowledged |
| `capacity` | 64 | keys allocated up front |
| `notify` | per change | or per packet, or polling |
| `snapshotOnSubscribe` | true | a new subscriber gets the current values |

Quantisation reduces the size of numbers: a number of decimals for floats, a number of bits for integers, per grid or per key. The reader sees the reduced value.

## Streams

- Only the creator appends, with `AppendEntry`. A reader takes entries with `ReadNextEntry`.
- `AppendEntry` returns false when a subscriber is `backlogLimit` entries behind (default 256). Check it and try again later.
- `retainedHistory` (default 0) keeps the last entries for later subscribers. To resume after a reconnect, subscribe with `CDRNSubscribeOptions` (sequence and epoch) and handle the gap event.

## Bulk transfers

`GetBulkTransfers()` offers a file or a buffer to one member. The receiver gets the offer and calls `Accept(path)`, `Accept()` for memory, or rejects it. The content is checked with SHA-256. Accepting into a file that exists continues at its length, so use a path of your own. The offered name and size come from the sender: check them.

## Messages

`SendAppMessage(toPeer, lane, data, size)`; peer 0 means all members.

| Lane | Delivery |
|---|---|
| 0 | reliable, in order |
| 1 | reliable, any order |
| 2 | unreliable, only newer packets |
| 3 | unreliable |

An unreliable message has to fit in one datagram. Reliable messages are split as needed. Over TCP and WebSocket every lane arrives reliably and in order.

## Choosing the machinery

A machinery is the family of parts a link sends and receives with. The node settings choose it for all links of a node, those it opens and those it accepts: `plan` in code, section `Plan` in a configuration (`machinery`, `preset` and values by name). Without any of them it is `balanced`.

| `machinery` | Made for | Acknowledges after |
|---|---|---|
| `balanced` | a reasonable middle for mixed or unknown use; take it unless you know better | 16 packets or 5 ms |
| `latency` | the shortest time from write to reader, at the cost of bandwidth and processor time: action games, inputs | 2 packets or 1 ms |
| `throughput` | the most data for the least processor time and overhead, at the cost of latency: distribution of files | 32 packets or 20 ms |

**At present all three are made of the same parts.** They differ in the times of the acknowledgements and in values that no part reads yet (queue allowed in the path, collecting of datagrams, loss probing, redundancy, congestion controller, initial packets, class weights). Choosing one does not yet give what the column "made for" says beyond that. `throughput` asks for 64 packets per acknowledgement; a node takes 32, since a packet acknowledges the last 33.

A preset (`plan.preset`: `action`, `largeworld`, `lockstep`, `turnbased`, `distribution`, `datacenter`, `mobile`) is a machinery with matching values. An application or a plugin can register a machinery of its own under its own name with `CDRNGlobal::GetMachineryFactory()`; the last registration of a name wins.

* The choice is local. Peers with different machineries work together, and nothing about it has to be agreed on.
* A value of `plan.values` goes over the node settings `ackDelayMs`, `ackEveryPackets`, `minRetransmitTimeoutMs`, `linkTimeoutMs` and `echoIntervalMs`. A node setting that differs from its default goes over the machinery and the preset; one that equals its default counts as not set.
* The links of a node have the one connection `main`: other connections, or a channel for `main`, are refused.
* Settings of which no plan can be made (an unknown machinery, preset or controller, values that exclude each other) refuse the node at `Start()`, `Listen()` and `Connect()`, with the reason in the log.
* Changing the settings affects new links only; links that exist keep their machinery. A node with listeners or links keeps its old settings when no plan can be made of the new ones, and `SetSettings()` returns false.
* When a node starts, it logs its plan: every value and where it came from.

For a peer that sends much, see the receive limits in [Security.md](Security.md).

## Settings you meet first

| Setting | Of | Default |
|---|---|---|
| `serviceName` | node | "drn"; nodes of another service are refused |
| `handshakeTimeoutMs` | node | 5000 |
| `linkTimeoutMs` | node | 10000 |
| `echoIntervalMs` | node | 250 |
| `ackDelayMs` | node | 5 |
| `pulseIntervalMs` | node | 5 |
| `ownThread` | node | false |
| `maxMembers` | session | 0, no limit |
| `joinTimeoutMs` | session | 10000 |
| `maxBytesPerTickPerLink`, `maxBytesPerSecondPerLink` | session | 0, no limit |

All settings can be read from configuration (`LoadConfig`).

## Threads and events

A node works when the application's pulse generator is pulsed, or on its own thread with `ownThread`. Events arrive on the application's pulse generator in both cases. Calls into a node and its sessions are thread safe. With `ownThread`, observe the node and the sessions, not the links.

## Common mistakes

- No pulses: without a main loop that pulses the GUCEF pulse generator nothing happens.
- The crypto plugin is missing: `Listen` and `Host` fail, because encryption is required.
- WebSocket channels also need a SHA-1 codec (`codecspluginSTBRUMMEHASH`).
- The security policies differ between the two ends, for example one limit: the link is refused.
- Connecting to an address typed by hand, without the `key` parameter: the server is not identified.
- No persistent static key: clients that pinned the key cannot reconnect after a restart.
- Expecting `HOST` authority to stop members from writing.
- Large unreliable messages: they are not sent.
- Ignoring the result of `AppendEntry`.
- Sharing a grid and reading it at once: subscribing and the first values take a round trip. Use the events.
