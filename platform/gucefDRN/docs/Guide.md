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
| `maxBytesPerTick` | 0, no limit | size of one pass over the changed keys; it spreads an update over ticks and does not limit bandwidth. Reliable and unreliable keys share it: reliable ones go first, and a kind of which more waits than an eighth of the pass took starts the next one |
| `maxBytesPerSecond` | 0, no limit | average bytes per subscriber |
| `deltaAgainstAck` | true | unreliable changes are sent again until acknowledged |
| `capacity` | 64 | keys allocated up front |
| `notify` | per change | or per packet, or polling |
| `snapshotOnSubscribe` | true | a new subscriber gets the current values |
| `valueType` | any type | the type of all values, for example `DATATABLE_TYPE_FLOAT32`. The grid then keeps plain numbers, which takes less memory and time. See below for values of another type |
| `keyRanks` (`SetKeyRank`) | weight 1, group 0 | which changes go first when not all fit in `maxBytesPerTick`: a key counts by its waiting time multiplied by its weight, and keys of one group other than 0 go together |
| `plan` | automatic | how this node keeps the values; chosen when the grid is created and not sent to others. With a choice that does not go with the grid `CreateGrid()` returns NULL and logs the reason |

Values in a grid with a `valueType`:

- They read back in that type: in a grid of `DATATABLE_TYPE_FLOAT32` the integer 5 becomes 5.0.
- A floating point type takes every number within its range, whole numbers, fractions and decimals too, and rounds it to the nearest value it has. That is the same for the publisher and for members. A float32 keeps whole numbers exactly up to 16,777,216, a float64 up to 2^53. The grid logs one warning for the first value that is rounded.
- The publisher's own value of another type, for example a text, is taken: the grid goes on as one of any type, for all members and for good, and logs a warning.
- The proposal of a member with such a value is refused, with a warning at most every 10 seconds. A new host refuses such a value as well when a member tells it what the old host wrote last. The key then has the value that the new host has, or is removed, at all members.
- With leader election the members know the type, so the grid keeps it when the host changes.

Keys can be numbers, texts and other values, also mixed. Numbers are compared by their exact value: 5, 5.0 and 10/2 are one key, the decimal 0.1 and the float 0.1 are two. The booleans are keys of their own: `true` and `1` are two keys. NaN and a fraction with denominator 0 cannot be keys. `reliableKeys`, `quantisation` and `keyRanks` compare in the same way: what is set for key 5 holds for 5.0.

A value larger than a datagram is sent reliably, also when its key is not a reliable one; the grid logs one warning. `SetValue()` returns false for a text or binary value that a message of `maxMessageSize` does not hold.

`GetCommitNumber()` tells which update of the publisher a grid has, when both nodes know such numbers.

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

Messages that wait on lane 0 keep their order, whatever their class: a session message behind a large file or stream on that lane arrives after it. Send files as transfers, and large data on lane 1, when other messages have to pass them.

An unreliable message has to fit in one datagram. Reliable messages are split as needed. Over TCP and WebSocket every lane arrives reliably and in order.

## Choosing the machinery

A machinery is the family of parts a link sends and receives with. The node settings choose it for all links of a node, those it opens and those it accepts: `plan` in code, section `Plan` in a configuration (`machinery`, `preset` and values by name). Without any of them it is `balanced`.

| `machinery` | Made for | Acknowledges after |
|---|---|---|
| `balanced` | a reasonable middle for mixed or unknown use; take it unless you know better | 16 packets or 2 ms |
| `latency` | the shortest time from write to reader, at the cost of bandwidth and processor time: action games, inputs | 2 packets or 1 ms |
| `throughput` | the most data for the least processor time and overhead, at the cost of latency: distribution of files | 64 packets or 5 ms |

**All three are made of the same parts.** They measure the rate that the path carries and send no faster (controller `model`), and differ in the times of the acknowledgements and in the queue that they allow in the path: `latency` 10 ms, `throughput` 100 ms. No part reads the values for redundancy and for collecting datagrams yet. The controller `none` sends without a rate of its own and without the limit of the peer on messages in parts: it is for links on which the application itself keeps to a rate. To a node of protocol 2.6 or older all acknowledge after 32 packets at the latest, since a packet tells it of the last 33 only.

Two things to know about the rate:

* **A limit that is set (`maxBytesPerSecond` of a plan) holds for messages, not for acknowledgements.** A node of protocol 2.6 or older is told with every pass what arrived. An end with a low limit that receives much from such a node sends more than its limit, and has little of it left for its own messages: an end limited to 5,000 bytes per second that receives 90 Mbit sends about 74,000. Between nodes of 2.7 the acknowledgements keep to a small part of the line, and the limit nearly holds.
* **When only the way back is dead, state stops too.** A link that hears no acknowledgement cannot tell which direction is broken, and does not go on sending into a path that may be overloaded: it sends probes, and the least rate ends. While it lasts, for up to the time of the outage, a peer that could still hear this end gets no new state. The link goes on by itself when acknowledgements arrive, or closes after `linkTimeoutMs`.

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
| `ackDelayMs` | node | 2 |
| `pulseIntervalMs` | node | 5 |
| `ownThread` | node | false |
| `maxMembers` | session | 0, no limit |
| `joinTimeoutMs` | session | 10000 |
| `maxBytesPerTickPerLink`, `maxBytesPerSecondPerLink` | session | 0, no limit |

All settings can be read from configuration (`LoadConfig`).

A UDP endpoint, one to listen on and one to connect to, takes the size of the receive buffer of its socket as the parameter `receiveBuffer`, in bytes: `udp://0.0.0.0:7000?receiveBuffer=4194304`. The default is 1 MB, 0 leaves the size to the socket class. The system can give less: on Linux `net.core.rmem_max` is the limit. A buffer that holds less than what arrives while the process is not running loses packets on a fast line.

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
