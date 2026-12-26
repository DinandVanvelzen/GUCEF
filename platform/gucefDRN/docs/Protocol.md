# gucefDRN wire protocol

Protocol version: major 3, minor 7. This describes what the code does. The names in parentheses are the classes a part comes from. Identifiers and numbers are in `gucefDRN_DRNProtocol.h`.

## Encoding

(`CDRNWireWriter`, `CDRNWireReader`)

| Notation | Bytes |
|---|---|
| `u8`, `u16`, `u32`, `u64` | unsigned, little endian |
| `f32`, `f64` | IEEE 754, little endian |
| `varint` | unsigned, 7 bits per byte, least significant first, top bit set on every byte but the last |
| `zigzag` | signed: `(n << 1) ^ (n >> 63)` as a varint |
| `bytes` | varint length, then that many bytes |
| `string` | `bytes` holding UTF-8, no terminator |
| `rest` | all bytes up to the end of the message payload, no length |

## Channels

| Channel | Kind | Framing |
|---|---|---|
| UDP | datagram | one packet per datagram, 1200 bytes by default |
| TCP | reliable stream | bytes `0x47 0x44`, varint size, packet (`CDRNStreamFramer`) |
| WebSocket | reliable stream | one packet per binary message |
| relay | datagram | packets inside RELAY messages over another link |

IPv4 and IPv6 are separate: a UDP or TCP listener has a socket for each family, on the same port. A WebSocket listener takes IPv4 only. The packets are the same on both. A link stays with the family of the address it was made with.

## UDP cookie

(`CDRNUdpChannelListener`, `CDRNUdpChannel`) On by default (`statelessCookies`). A listener that receives a datagram of at least 22 bytes starting with `0xD1` from an unknown address keeps no state and answers:

```
HELLO_RETRY : u8 0xD2, u8 version = 1, u32 window, 16 bytes cookie
```

The sender then puts the echo in front of its packets until it hears from the listener:

```
COOKIE_ECHO : u8 0xD3, u8 version = 1, u32 window, 16 bytes cookie, packet (starting 0xD1)
```

`window` is the listener's millisecond clock divided by 10000. The cookie is the first 16 bytes of HMAC-SHA256 over `u8 family, 16 bytes address, u32 scope, u16 port, u32 window` with a secret the listener draws when it starts listening. The current and the previous window are accepted.

## Packet

(`CDRNPacketCodec`)

| Field | Type | Meaning |
|---|---|---|
| protocol byte | u8 | packet kind, below |
| sequence | varint | per link and direction, starts at 1, wraps at 2^32, 0 is skipped |
| send time | varint | microseconds since the sender's link started |
| ack sequence | varint | highest sequence received, 0 = none |
| ack bits | u32 | bit n set: sequence `ack - 1 - n` was received |
| echo time | varint | send time of the packet with the ack sequence |
| echo hold | varint | microseconds between receiving it and sending this one |

The header is at most 45 bytes. Messages follow it up to the end of the packet:

| Field | Type |
|---|---|
| class | u8 |
| opcode | varint |
| lane | u8, 0 to 3 |
| lane sequence | varint, only on lanes 0 and 1, **starts at 0** per lane and direction |
| payload | bytes |

| Protocol byte | Packet kind |
|---|---|
| `0xD1` | unprotected |
| `0xD4`, `0xD5` | encrypted and authenticated, key phase 0 or 1 |
| `0xD6`, `0xD7` | authenticated, body readable, key phase 0 or 1 |
| `0xD8` | unprotected public data |

## Lanes, acknowledgement, resending

(`CDRNBalancedLinkSender`, `CDRNLossRecovery`, `CDRNBalancedLinkReceiver`)

| Lane | Delivery |
|---|---|
| 0 | reliable, ordered |
| 1 | reliable, unordered |
| 2 | unreliable, older packets are ignored |
| 3 | unreliable |

On datagram channels:

- A receive window of 1024 sequences drops duplicates and packets that are too old.
- Every packet acknowledges the newest sequence and the 32 before it.
- An acknowledgement is owed after a packet with a message on a reliable lane. It goes with the next packet, or alone after `ackDelayMs` (2), after `ackEveryPackets` (16) packets, or at once when a packet is missing.
- Between peers of minor 7 that both announce the feature ACK_RANGES, see [Acknowledgement by ranges](#acknowledgement-by-ranges).
- A packet counts as lost when a newer one is acknowledged and either at least 3 sequences newer were, or it left 9/8 of a round trip ago. When a packet arrives after it was declared lost, the tolerance that was too small grows, to at most 16 sequences and 2 round trips. Its reliable messages go again in a new packet, with their lane sequences.
- Without any acknowledgement nothing is declared lost. After the smoothed round trip, four times its variation and the wait of the peer, at least `minRetransmitTimeoutMs` (50), 200 ms before there is a sample, a probe goes with the messages that wait longest. The time between probes doubles while nothing is acknowledged, up to 500 ms.
- A sender leaves out a sequence now and then while it sends files. A peer that acknowledges, in a packet that passed its check, one that was never sent has its link closed. A receiver takes a sequence that is left out for a lost packet.
- Packets leave at the rate that the sender measured, see [Guide](Guide.md#choosing-the-machinery). Nothing about the rate is on the wire: each side decides for itself, from the acknowledgements.
- A sender has at most 1024 reliable messages per lane beyond the oldest unacknowledged one.
- An idle link sends ECHO every 250 ms. A link without traffic from the peer for 10 s closes.

Stream channels deliver every message directly.

### Acknowledgement by ranges

(`CDRNBalancedLinkReceiver`, `CDRNAckRanges`) On datagram channels, when both sides have the feature ACK_RANGES:

- Every message except ECHO and ACK_RANGES asks for an acknowledgement, also on the unreliable lanes. It goes with a packet that leaves anyway, or alone when it is due.
- When the 33 sequences of the header do not reach back to what the peer is known to have been told, the packet starts with ACK_RANGES. It is written at most once per 16 packets received or when an acknowledgement is due, and until the peer acknowledged a packet that told everything. A packet that arrives late is told again. The ranges reach back 1024 sequences and are at most 32; of more, the oldest are left out and their messages may come again.
- ACK_RANGES is taken on lane 3 of an encrypted packet, once per packet. A malformed one, or a second one, drops the packet. Ranges that name a packet newer than the newest one sent close the link. Older ones that were never sent count for nothing.
- ACK_WAIT tells the longest time the sender of it waits before it acknowledges, with the time between two of its passes: at the start of the operational link, when it became longer (at most every 100 ms), and when it halved (at most every second). At most 250 ms are believed; without it 5 ms are assumed. A message is not sent again before the smoothed round trip and that time have passed.
- An acknowledgement leaves at the end of a pass, one for all the pass took; within a pass only for the number of packets or a missing one. It goes with the pass that is nearest to its time: at once when the next pass would come more than half the delay late. A packet that cannot carry it, PLAIN or MAC, does not hold it up.
- When a connection that goes first shares the path, acknowledgements go after 2 packets or 1 ms.
- While a reliable message is missing they go after 8 packets or 1 ms, and at once when it came: the window of the lane moves on only then. Seldom acknowledgements are for paths on which everything arrives in order.
- When the way back is slow, packets that only acknowledge are held back, by two rules, and at least one goes per 100 ms. Where this side fills the way back with its own messages and so knows its rate, they take at most a twentieth of it. In any case this side watches the queue there: `send time - echo hold - echo time` of a packet that arrives is the time that a packet of this side was on its way, up to the unknown difference of the two clocks. When even the shortest of 8 such times is more than 5 ms, and more than its variation explains, above the shortest one of the last 5 to 10 s, the time between two of these packets doubles, from 4 ms on. Without such a queue it becomes a thirty-second part shorter for every 8.

## Fragments

A reliable message that does not fit a datagram is sent as messages of class LINK, opcode FRAGMENT (8), on the same lane, each with its own lane sequence:

```
varint group, varint index, varint count, varint totalSize, varint offset, u8 class, varint opcode, rest data
```

The receiver joins them when all `count` parts are there. `totalSize` is limited to 16 MiB and to the policy's message size. Unreliable messages are not fragmented.

## Versions

HELLO carries major and minor. Another major is refused. Each side remembers the other's minor and does not use what the other lacks:

| Minor | Adds |
|---|---|
| 1 | RPC class |
| 2 | resource transfers |
| 3 | namespace operations |
| 4 | opening an archive as a folder |
| 5 | lockstep |
| 6 | sessions with a leader election, relay-only members, probes and relay routes |
| 7 | features of a link |

Minor 7 adds feature bits. A side of minor 6 or lower sends 0 in HELLO and ignores what it gets.

| Feature bit | Name | Means |
|---|---|---|
| 0 | ACK_RANGES | takes the LINK messages ACK_RANGES and ACK_WAIT |
| 1 | GRID_RUNS | takes grid deltas with runs of keys and bare values |
| 2 | COMMIT_NUMBERS | takes grid deltas with the number of the publisher's update |

A node of minor 7 with one of minor 6 or lower, whichever opens the link:

- As the initiator it announces minor 7 and its features; the other ignores them and answers with a CHALLENGE that has no features, which is taken as it is. As the acceptor it leaves the features out of CHALLENGE, so the transcript is that of minor 6.
- It sends no ACK_RANGES and no ACK_WAIT, and takes neither. It acknowledges with the 33 sequences of the header only: with every pass that took something to acknowledge, without waiting for `ackDelayMs`, and within a pass after 32 packets at the latest, whatever `ackEveryPackets` says. It assumes that the other waits at most 5 ms before it acknowledges.
- It has at most 64 messages in parts under way to the other, the limit that a node of minor 6 has by default, instead of 512.
- The policy hash is the same. Sessions, relays, direct links and a change of leader work as between two nodes of minor 6: they depend on that minor, and every link of a session goes by the minors of its own two ends.

A feature is used when both sides announce it, from the moment the peer has authenticated. The announcements are part of the handshake transcript: with encryption or a shared secret a link whose HELLO or CHALLENGE was changed on the way does not become operational. A link with neither has no such protection.

An unknown message class is counted and ignored.

## Handshake

(`CDRNPeerLink`) The side that opens the link is the initiator, the other the acceptor. All handshake messages have class LINK (1) on lane 0.

```
initiator                          acceptor
HELLO (1)      ------------------>
               <------------------ CHALLENGE (2)
AUTH (3)       ------------------>              protected
               <------------------ WELCOME (4)  protected
```

| Message | Payload |
|---|---|
| HELLO | u8 major, u8 minor, varint features, string nodeId, string service, varint linkEpoch, bytes policyHash (32), bytes ephemeralKey (32 or 0), varint count (at most 32), count x string cipher |
| CHALLENGE | bytes nonce (32), string nodeId, u8 minor, string authMethod, bytes policyHash, bytes ephemeralKey, bytes staticKey (32 or 0), string cipher (empty = none), varint features (only when both sides have minor 7) |
| AUTH | string method, bytes proof |
| WELCOME | varint linkId, varint linkEpoch |
| REFUSE (5), CLOSE (6) | varint reason, string text |
| ECHO (7) | empty |
| PROBE (9) | 8 random bytes, to be returned at once |
| PROBE_REPLY (10) | the 8 bytes |
| RELAY_PATHS (11) | for the channel: varint count (at most 64), then per relay a `CDRNRelayPathInfo` |
| RELAY_ROUTE (12) | for the channel: varint number, string relayKey, string address (only for a relay without a key), string realm |
| ACK_RANGES (13) | varint newest, varint ackDelayUs, varint plainReceived, varint count (1 to 32), then per range varint gap, varint length; see [Acknowledgement by ranges](#acknowledgement-by-ranges) |
| ACK_WAIT (20) | varint microseconds, on lane 0 |

9 to 12 are for links on which both sides have minor 6 or higher, 13 and 20 for those with the feature ACK_RANGES. No node sends 9 and 10 yet, they are ignored. 11 and 12 go to the channel; the relay channel sends and takes them.

1. The initiator sends HELLO with a fresh x25519 key and the ciphers it can use.
2. The acceptor checks major version, service name and policy hash. It takes the first cipher of **its own** list that was offered. With `requireEncryption` it refuses when there is none. It answers with a random nonce, a fresh key and its static key.
3. The initiator checks the policy hash, that the cipher was offered, and the pinned key if it has one. It derives the keys and sends AUTH protected.
4. The acceptor checks method, proof and ban list and sends WELCOME. The link is operational.

Once keys exist, an unprotected AUTH or WELCOME is ignored. Before a link is operational, only LINK messages (no fragments) on lanes 0 and 3 are taken. Each step has 5 s by default.

Whatever comes before the first packet that opens with the keys could have been sent by anybody. With that packet each side forgets what was received until then: sequences, held back and partial messages, acknowledgements that are owed, packets held back for the receive limits, the measurements of the way and the counts of the limits. Of lane 0 the first message (HELLO or CHALLENGE, which is part of the transcript) stays taken. From then on nothing without the keys is taken except PLAIN items, when the policy allows them.

An initiator that sent its protected AUTH still handles packets without the keys (the acceptor may refuse), but does not acknowledge them. The acknowledgements in the first protected packets of a peer are checked: until a packet of it has a message that only an operational link sends, or acknowledges a protected packet, the acknowledgement counts only when `echoTime` is the send time of the packet that `ackSequence` names.

### Keys

(`CDRNPeerLink`, `CDRNCrypto`)

```
transcript = SHA-256( "DRN handshake 2" || u32 size(HELLO) || HELLO || u32 size(CHALLENGE) || CHALLENGE )
ikm        = X25519(initiator ephemeral, acceptor ephemeral) || X25519(initiator ephemeral, acceptor static)
keys       = HKDF-SHA256( salt = transcript, ikm, info = "DRN 2 keys " + cipher, 64 bytes )
initiator to acceptor = keys[0..31],  acceptor to initiator = keys[32..63]
```

HELLO and CHALLENGE are the message payloads. Strings have no terminator. `cipher` is the lower case name, one of `xchacha20-poly1305`, `chacha20-poly1305`, `aes-256-gcm`. An all-zero X25519 result is rejected.

### Policy hash

(`CDRNSecurityPolicy`) SHA-256 over:

```
string "DRNSecurityPolicy"
u8 version                 2, or 3 with allowPublicItems
u8 requireEncryption, u8 requireSignedTokens, u8 requireTokenPolicyHash, u8 relayOnly, u8 statelessCookies
varint n, n x string       ciphers in order, lower case
varint n, n x string       allowed channel types, sorted
varint n, n x string       allowed authenticators, sorted
varint x 9                 maxMessageSize, maxPreAuthPacketSize, maxMessagesPerSecond, maxBytesPerSecond,
                           sustainedLimitSeconds, maxPendingHandshakes, maxHandshakesPerAddressPerMinute,
                           maxFragmentGroups (64 when it is its default, 512), maxFragmentBytes
varint x 7                 clockDriftPercent, clockWindowMs, clockSustainMs, silenceMs, burstPackets,
                           burstWindowMs, floodPacketsPerSecond
with allowPublicItems:     u8 1, u8 publicItemProtection
with denied ciphers:       u8 2, varint n, n x string (sorted)
with other limits:         u8 3, varint maxGridKeys, varint maxRelayRealms (when one is not its default, 65536 and 1024)
with maxFragmentGroups 64:  u8 4, varint 64
```

### Authentication proofs

The method name is `anonymous` (empty proof) by default.

- Shared secret (`CDRNSharedSecretAuthenticator`): HMAC-SHA256 keyed with the secret over `nonce || transcript || L(service) || L(initiator nodeId) || L(acceptor nodeId)`, where `L(s)` is `u32 length` then the UTF-8 bytes.
- Token (`CDRNTokenAuthenticator`): the proof is the decoded token.
  - HMAC: `u8 3, string session, string userId, string role, varint expiry (Unix seconds), bytes policyHash, 32 bytes HMAC`. Version `u8 1` has no policyHash.
  - Signed: `u8 2, string session, string userId, string role, varint expiry, bytes userPublicKey, bytes policyHash, 64 bytes ed25519 signature`.

## Packet protection

(`CDRNPacketProtection`) AEAD with a 32 byte key and a 16 byte tag.

| Kind | On the wire | Additional data | Encrypted |
|---|---|---|---|
| AEAD | header with byte `0xD4/0xD5`, ciphertext, tag | the header as sent | the messages |
| MAC | the whole packet with byte `0xD6/0xD7`, tag | header and messages as sent | nothing (empty plaintext) |

Opening a packet restores the first byte to `0xD1`.

**Nonce**, 12 bytes (24 for xchacha20-poly1305): byte 0 is the direction (0 initiator to acceptor, 1 the reverse), the last 8 bytes are the full sequence little endian, all other bytes are 0. The full sequence is `(wraps << 32) | header sequence`. The receiver takes the value closest to the highest it has seen.

**Key change**: after 2^31 packets or 64 GiB sent, a sender takes `HKDF-SHA256(salt = empty, ikm = current key, info = "DRN 2 rekey", 32)` and flips the key phase in the protocol byte. The receiver tries the current, the previous and the next key.

Once a link is operational and has keys, unprotected `0xD1` packets are dropped (a stream channel closes).

**Public data** (only with `allowPublicItems`, only on an operational protected link): MAC packets may carry classes REPL, STREAM and RPC. `0xD8` packets (only with `publicItemProtection` NONE) may carry REPL and STREAM on lane 3. They have their own sequence space from 1 and acknowledge nothing.

## Message classes

| Class | Number |
|---|---|
| LINK | 1 |
| SESSION | 2 |
| REPL | 3 |
| STREAM | 4 |
| BULK | 5 |
| RELAY | 6 |
| APP | 7 |
| RPC | 8 |
| RESOURCE | 9 |
| LOCKSTEP | 10 |

### SESSION (`CDRNSession`), lane 0

| Opcode | Payload |
|---|---|
| 1 JOIN | string session, varint peerId (0 = new; else the member it was, with the proof), varint flags, string nodeId, string endpoints, [bytes proof] |
| 2 JOINED | varint result, string reason, varint peerId, varint flags, u8 topology, varint sequencerPeerId, varint sessionEpoch, [bytes ticket or proof]. A node without the session sends only result and reason |
| 3 LEAVE | varint peerId, varint reason |
| 4 MEMBER_ADDED | varint peerId, string nodeId, string endpoints, [bytes ticket] |
| 5 MEMBER_REMOVED | varint peerId, varint reason |
| 6 MEMBER_LIST | varint count, count x (varint peerId, string nodeId, string endpoints) |
| 7 CONNECT_TO | varint peerId, string endpoints, [bytes ticket, [varint flags]] |
| 8 to 20, 22 to 25 | sessions with a leader election, see below |
| 21 FORWARDED | varint originPeerId, varint targetPeerId, u32 run, varint number, varint opcode, bytes payload, bytes proof |

- Results: 0 OK, 1 no such session, 2 full, 3 denied, 4 not hosting, 5 relay-only member refused. Topology: 0 client-server, 1 peer-to-peer. Reasons: 0 left, 1 link lost, 2 session closed, 3 by a vote.
- Flags: `0x01` mesh, `0x02` lockstep (in JOINED), `0x04` leader election (JOIN: the node can take part; JOINED: the session has one), `0x08` mesh proof; in JOIN also `0x10` relay only, `0x20` not eligible as leader, `0x40` no vote in member votes. `0x04` and `0x10` to `0x40` only on links on which both sides have minor 6 or higher. CONNECT_TO: `0x01` the link stands by and carries no data. The host is peer 1. Peer ids are at most 65535. A MEMBER_LIST that breaks off counts as none: the joining fails.
- Member lists and CONNECT_TO count only from the sequencer. The mesh proof is `HKDF-SHA256(salt = transcript of that link, ikm = ticket, info = "DRN mesh join", 32)`.
- On a link on which both sides have minor 6 or higher the JOINED of an accepted mesh JOIN ends with the proof of the member that accepts: the same with info `"DRN mesh joined"`. Who made the link closes it when the proof is missing or wrong.
- A node id is at most 256 bytes and the endpoints of a member at most 4096; what is longer is left out.

#### With a leader election

The host has `leaderElection.enabled`. It refuses a JOIN without flag `0x04` with result 3. JOINED ends with the ticket of the pair host and member. In client-server the members are told to link with each other too (CONNECT_TO with flag `0x01`).

A mesh JOIN and its answer without a valid proof are refused, whatever the version. Either member of a pair may make the link, the host too. When both do at once the link made by the higher peer id stays: that member refuses the JOIN of the other while its own waits for the answer, and for a second after. The host can send both members of a pair a MEMBER_ADDED and a CONNECT_TO with a new ticket at any time, for a member that was away or after a change of leader; the ticket before it still counts, as one of the two can miss the message. A member whose own endpoints change sends CONTACT about itself to all.

Opcodes 8 to 25 are taken only in such a session, from a member over its link. The payload of each is the class named in `gucefDRN_DRNProtocol.h`. FORWARDED carries 10 to 18 and 22 to 25 to a member the origin has no link with: the origin sends it to every member it is linked with, and each passes it on once, when it came from the origin itself. The target drops a number it had from the same run, and one more than 63 below the highest. The proof is for the target, which drops the message when no part of it fits: 16 bytes for each of the last tickets of the pair origin and target, newest first, back to the one both are known to have and at most 8, each `HKDF-SHA256(salt = SHA-256 of the fields before the proof, ikm = ticket, info = "DRN forwarded", 16)`. A target that hears the origin itself takes nothing in its name from others.

The roster has the `suspectAfterMs` and `takeOverTimeoutMs` all members count on: those of who hosted the session first, for as long as the session is there. A member that joins uses them instead of its own.

A new member is named with the next version of the roster. While a member that vanished within `askAfterMs` after it joined is missing, those that join after it are named when they were there for `askAfterMs`. A member that no roster names goes when it is lost for `askAfterMs`, or at once when the session is full and another one joins; one that is named goes in good order or by a vote.

Of the members of the roster more than half are a quorum; with an even number of members a witness, when the session has one, counts as one more. Every leadership has a term.

- SUSPECT: a member misses the leader (0), hears it (1), or hears it again (2). State 1 names the leader and the term the sender follows; a leader that meets a member of an older term answers with it and with RESUME. A member answers state 1 of its leader with state 1; a leader says it every 2 s to who did not, as RESUME can be lost with a link. A leader that stopped (it lacks members, or handed over) sends the RESUME of its term as well, without the word, and after a hand-over HAND_OVER again: those members are part of the quorum it or the next leader needs. In SUSPECT and in the messages of a round (11 to 16) the bit `0x80000000` in the version of the roster says that the leader stopped by itself: such a round counts over the roster without it, and without the witness unless the leader left the session. Only members that have it from the leader itself take part in one.
- A round begins when a quorum misses the leader, in a term above all that are known. Who missed the beginning joins it, and keeps up to 64 messages per member of rounds it did not begin yet. A term more than 1000 ahead is not accepted.
- TAKEOVER goes to all again every 500 ms until the answer comes. A member accepts one with the digest of the result it has itself, and follows nobody of a lower term after that. A refusal names the highest term the member knows. An answer says whether the member accepted another one since the term of its roster.
- TAKEOVER with a digest of zeros is that of the present leader, which goes on in a new term: after it heard fewer members than it needs, its node stood still, or nobody took a leadership it handed over. It needs the consent of half of the members; of a quorum after handing over, or when one that consents accepted another leader since the term of its roster. A member that consented consents to a later term of the same leader at any time: that one gave up the term before. Who consents tells all others the term, so that a leader elected in between learns that it lost the member, and counts a leader that handed over again. A leader that handed over and does not get the consent says HAND_OVER again.
- A new leader goes on `suspectAfterMs` + 500 ms (or + 2 echo intervals when that is more), and at least 2 echo intervals + 750 ms, after it had enough answers, when the users of the leadership are ready by then: a leader that is cut off finds out within that time and stops. It does not wait when the leader before stopped by itself or takes part in the round, unless one that consents accepted another leader since the term of its roster: that one can lead as well, and nobody here knows. The same wait holds for a leader that goes on in that case.
- Who took part in a later term neither takes nor acknowledges a ROSTER of the leader before.
- RESUME counts for a member that accepted the TAKEOVER or has the result. One that promised a later term takes it when the time of that promise is over, and still says of its promises (`hasPromisedOther`) that it gave that one. Another one needs the word (SUSPECT, state 1) of enough members of its roster for a quorum.
- HAND_OVER of the leader ends its leadership; the last known state is in its blocks. Of another member it only offers a later version of the roster, without blocks. One that removes a member or makes the quorum smaller needs the word of two members.
- The vote of a witness counts for `suspectAfterMs` from the question. A leader that needs it asks again for the same term and digest every quarter of that time. A witness gives a later term its vote when it was not asked for the one it gave for that long, and does not answer until then.
- The new leader leaves out peer ids after the highest it knows: `maxMembers` + 1 of them, at most 64.

### REPL (`CDRNReplicator`, `CDRNDataGrid`, `CDRNDataStream`)

Every REPL and STREAM payload starts with `varint ownerPeerId, varint itemId`. The fields below follow. Lane 0 unless stated.

| Opcode | Payload |
|---|---|
| 1 ANNOUNCE | string name, u8 kind, settings |
| 2 REMOVED | none |
| 3 SUBSCRIBE | varint flags, parameters |
| 4 UNSUBSCRIBE | none |
| 5 SNAPSHOT_BEGIN | grid: varint seq, [u8 value type]. Stream: varint start, varint epoch |
| 6 SNAPSHOT_END | grid: varint seq. Stream: varint nextSeq |
| 7 KEY_DEFINE | u16 count, count x (varint index, u8 flags (`0x01` reliable), zigzag floatPrecision (-1 = full), varint intBits, value key) |
| 8 GRID_DELTA | varint seq, u8 flags, [varint baseSeq], varint sessionTime (µs), [varint commit, varint commitAge (µs)], u16 count, entries; or runs |
| 9 GRID_ACK (lane 3) | varint highestSeq, u32 ackBits |
| 10 PROPOSE | varint proposalId, value key, value or removed marker |
| 11 PROPOSE_RESULT | varint proposalId, u8 accepted, varint voteOutcome, string reason |
| 12 VOTE_START | varint voteId, varint proposer, value key, value or removed marker, varint timeoutMs |
| 13 VOTE_CAST | varint voteId, u8 yes |
| 14 VOTE_END | varint voteId, varint outcome |

- Grid announce settings: u8 authority (0 host, 1 owner, 2 vote), u8 flags (`0x01` reliable, `0x02` delta against ack, `0x04` snapshot, `0x08` public), varint sendRateHz, varint maxBytesPerTick, varint capacity, f32 priority. Subscribe parameters: u32 startSeq.
- Stream announce settings: varint backlogLimit, varint retainedHistory, f32 priority, u8 flags (`0x01` public), varint epoch. Subscribe parameters: varint fromSeq, varint window.
- GRID_DELTA flags: `0x01` reliable (lane 0, else lane 3), `0x02` snapshot, `0x04` revisions, `0x08` no ack, `0x10` commit, `0x20` runs. `baseSeq` is present when reliable and not snapshot. An entry is varint index, [varint revision, varint writerPeer when revisions], value. A replica that misses the base subscribes again.
- A replica sends GRID_ACK for unreliable deltas, at the latest after 16 of them. Unacknowledged keys are sent again.
- Announce settings of a grid with key ranks, on a link of minor 6, end with varint count, count x (value key, f32 weight, varint group), [u8 value type]. The type is a tag of the table below, 0 or left out for any type. A grid with a type and without ranks has count 0. A reader that does not know these fields ignores them.
- A replica takes one SNAPSHOT_BEGIN per subscription, further ones are ignored.
- Sequences are compared modulo 2^32. A replica ignores an unreliable delta once it is 3 * 2^29 sequences behind the newest one, or earlier.
- A value in a snapshot does not replace one that an unreliable delta after the start of the snapshot brought.

- An unreliable delta of one key that is larger than a datagram goes on lane 0, in a packet of the kind AEAD, with the flags of an unreliable delta. It is not part of the row of reliable deltas, and its key is not sent again.
- With SNAPSHOT_BEGIN a replica forgets which key belongs to which index: KEY_DEFINE says it again. A delta that names an index before that is not acknowledged.
- After the last delta of a snapshot a replica takes the keys that the snapshot did not name as removed, unless the announce settings say that there are no snapshots.

Two parts are for links whose nodes both announced the feature. A publisher decides per subscriber: in one grid it can send runs to one and values to another. Without the feature a delta with the flag is ignored.

- `DRN_FEATURE_GRID_RUNS`: SNAPSHOT_BEGIN has the type of the values, a tag of the table below or 0 for any type, and bit `0x20` of the flags says that the body is runs up to the end of the message (`CDRNGridRunCodec`). A run is varint gap, varint (length * 4 + kind), content. The gap counts the keys left out since the run before. Kind 0: per key [varint revision, varint writerPeer when revisions], value; 1: the keys were removed, per key [varint revision, varint writerPeer when revisions]; 2: the keys are not visible to the subscriber. A message has at most 256 keys in runs without content (kind 2, and kind 1 without revisions); one with more is broken.
- The values of a run have no tag: bool and 8 bits are 1 byte, 16, 32 and 64 bits 2, 4 and 8 bytes, little endian, floats f32 and f64. A quantised float is a zigzag of value * 10^precision; the lowest int64, followed by the f32 or f64, stands for what does not fit. Values of a grid of any type are written with their tag.
- `DRN_FEATURE_COMMIT_NUMBERS`: bit `0x10` of the flags says that the number of the publisher's update follows, and how long before sessionTime it was made. The number goes up by one with every update that has changes.

#### Values

(`CDRNVariantCodec`) A u8 type tag (the GUCEF data type id), then the value. The ids are those of little-endian builds.

| Tag | Type | Bytes |
|---|---|---|
| 1, 3, 7, 11 | uint8, uint16, uint32, uint64 | varint |
| 2, 5, 9, 13 | int8, int16, int32, int64 | zigzag |
| 15, 17 | float32, float64 | f32, f64 |
| 30 | boolean | u8 |
| 21, 22 | ASCII, UTF-8 string | bytes |
| 40 | binary | bytes |
| 0, 244, 245, 247 | unknown, nil, null, void | none |
| 228, 229 | quantised float32, float64 | u8 precision, zigzag (value x 10^precision) |
| 230 | other type | u8 type id, string |
| 231 | removed key | none |

### STREAM (`CDRNDataStream`), lane 0

| Opcode | Payload after the item reference |
|---|---|
| 1 ENTRIES | varint seq of the first, u16 count, count x bytes |
| 2 CREDIT | varint creditSeq |

### BULK (`CDRNBulkTransfer`)

Every payload starts `varint fromPeer, varint toPeer, varint senderPeer, varint transferId`. The sequencer passes messages on between members.

| Opcode | Lane | Body |
|---|---|---|
| 1 OFFER | 0 | string name, varint size, 32 bytes SHA-256 |
| 2 ACCEPT | 0 | varint resumeOffset |
| 3 CHUNK | 1 | varint offset, rest data (16 KiB per chunk) |
| 4 DONE | 0 | u8 hashOk |
| 5 CANCEL | 0 | string reason |

A receiver that takes a transfer into a file writes `<target>.drnbulkpart` and keeps in `<target>.drnbulkrecord` which content that is and how much of it is there from the start. The resumeOffset of ACCEPT comes from that record. The target is replaced in one step once the hash is right. A target that already has the offered size and SHA-256 is answered, once it was hashed, with an ACCEPT whose resumeOffset is the size, followed by DONE.

### RELAY (`CDRNRelayService`, `CDRNRelayClient`)

| Opcode | Lane | Payload |
|---|---|---|
| 1 BIND request | 0 | string realm, varint requestedPeerId (0 = any, else at most 0x7FFF), string token |
| 1 BIND reply | 0 | varint result (0 ok, 1 id taken, 2 refused, 3 no service, 4 full), varint peerId, string realm |
| 2 FORWARD | 3 | varint peerId (the destination to the relay, the source from it), rest packet |
| 3 UNBIND | | empty |

The forwarded packet belongs to a link between the two nodes, with its own handshake and protection. The relay always forwards on lane 3. Over a session link a peer id with `0x10000` set is meant for the relay service of the member. A realm name has at most 256 bytes. One that starts with `drn.session:` is for the members of a session at each other.

#### Finding a missing member

The SESSION message CONTACT is about one member and has three meanings:

- about its sender: the endpoints the sender has;
- about another member, without endpoints and without `passesOn`: the sender looks for that member and asks who hears it;
- about another member, with either: the sender has contact with it, it was reached at these endpoints, and with `passesOn` the sender passes packets on between it and the receiver.

A member that is missing is asked for again and again, at intervals that grow (`directLinkRetryMs`, `directLinkRetryMaxMs`). Who hears it answers the one that asks, and with `passesOn` tells the missing one too. A member that hears one the roster says is missing sends that to all. Endpoints of the form `relay://drn-member-N:1/...?via=link` name a link of the node that uses them: they are never sent, and dropped when they come in.

With `passesOn` both ends bind at the sender (RELAY BIND over the session link, realm `drn.session:` and the SHA-256 of the session name in lowercase hex, no token) and link with each other there. The link is end to end: the sender cannot read it, and both ends prove themselves with the ticket of the pair. A node takes a BIND in that realm from the proven members of the session only, also when it runs no relay for others. A packet is passed on by one member at most.

Two members of which each went on alone (`twoMembers` = continue) look for each other. The one that gets through sends a mesh JOIN with the proof of the ticket they had and, after it, its progress as a varint. The other one answers with JOINED, result 3, its own peer id, its proof and its progress in the same places. The side with the higher progress stays, at the same progress that of the lower peer id. No link of the session comes of it. The other side makes a new link, tells its application (`OtherSideStaysEvent`), leaves its session and sends a JOIN without the mesh flag, with the peer id it had and the proof of the old ticket. It gets that peer id again; without a valid proof it is a new member.

### APP (`CDRNSession`), any lane

`1 MESSAGE`: varint fromPeer, varint toPeer (0 = all), u8 flags (`0x01` forward, `0x02` to all), rest data. The sequencer forwards, and accepts `fromPeer` only if it is the sender's own id.

### RPC (`CDRNRpcSessionComponent`), lane 0, direct links only

Opcode 0 OPEN: varint channel. Otherwise opcode = `(channel << 1) | 1 if from the side that accepted the channel`, payload one RPC frame. An empty payload closes the channel.

### RESOURCE (`CDRNResourceSessionComponent`), direct links only

R requests, S serves. Lane 0 except DATA.

| Opcode | Payload |
|---|---|
| 1 OPEN | varint handle, string provider, string name, varint flags (`0x01` tree), string expectedRevision |
| 2 READ | varint handle, varint readId, varint firstChunk, varint chunkCount, varint credit |
| 3 CREDIT | varint handle, varint readId, varint chunks |
| 4 CANCEL | varint handle, varint readId |
| 5 CLOSE | varint handle |
| 6 INFO | varint handle, varint status, string message; when status is OK: varint size, varint modifiedUtcMs, string revision, varint chunkSize (65536), u8 digests (`0x01` SHA-256, `0x02` tree), [32 bytes sha256], [32 bytes treeRoot] |
| 7 DATA (lane 1) | varint handle, varint readId, varint chunk, u8 pathLength (at most 64), pathLength x 32 bytes, rest data |
| 8 READ_END | varint handle, varint readId, varint status, string message |

Namespace requests start with `varint requestId`:

| Opcode | Rest of the request | Body of an OK answer |
|---|---|---|
| 16 HELLO | varint maxVersion, varint clientCaps | varint version, capabilities, maxStatPaths, maxPageEntries, maxAnswerBytes, listingLifetimeMs, [bytes limits: varint field count, then varints maxOpenHandles, maxActiveReads, maxNamespaceRequests, maxNamespaceListings, maxUploadBytesPerSecond] |
| 17 SHARES | | varint count, count x (string name, varint capabilities, varint flags, varint maxStatPaths, varint maxPageEntries) |
| 18 STAT | string share, varint count, count x (string path, string ifRevisionNot) | varint count, count x (varint status, [entry when OK]) |
| 19 LIST | string share, string dir, bytes cursor, varint maxEntries, string ifRevisionNot | string dirRevision, string nextCursor, varint count, count x (string name, entry) |
| 48 OPEN_ARCHIVE | string share, string path, string expectedRevision | entry |
| 49 CLOSE_ARCHIVE | string share, string path | entry |

The answer is opcode 24: varint requestId, varint kind (the request opcode), varint status, string message, body. An entry is u8 kind (1 file, 2 directory), varint size, varint modifiedUtcMs, varint flags, string revision, [32 bytes sha256 when flag `0x01`]. Opcodes 32 to 47 are for changes and are answered READ_ONLY. Status codes are `TDRNResourceStatus`.

### LOCKSTEP (`CDRNLockstep`), lane 0

| Opcode | Payload |
|---|---|
| 1 HELLO | varint version (1; 2 in a session that elects its leader), varint turnItemId, string contentId, string name, bytes rejoinToken |
| 2 WELCOME | varint turnItemId, varint memberId, bytes rejoinToken (16), settings |
| 3 REFUSED | varint turnItemId, u8 code, string text |
| 4 WANT_TURNS | varint firstTurn |
| 5 TURNS | varint count, count x bytes turn |

The run travels in data streams. Each entry starts with a u8 type.

| Host stream | Fields |
|---|---|
| 1 START | settings, varint count, count x member, bytes runData, [version 2: varint term, u8 everyMember, count x identity] |
| 2 TURN | varint turn, varint newInputDelay, varint n, n x roster change, varint m, m x (varint member, bytes command) |
| 3 STALL | varint turn, varint n, n x varint member |
| 4 DESYNC | varint turn, varint n, n x (varint member, u64 hash) |
| 5 END | u8 reason |

| Member stream | Fields |
|---|---|
| 1 COMMANDS | varint epoch, varint turn, varint n, n x bytes command |
| 2 HASH, 3 LOADED | varint epoch, varint turn, u64 hash |
| 4 PROGRESS | varint epoch, varint turn |
| 5 VOTE | varint aboutMember, u8 goOn |
| 6 LEAVE | none |
| 7 RESUMED | varint epoch, varint round of the first hash that follows |

- settings: string contentId; varints maxMembers, ticksPerTurn, tickIntervalUs, inputDelayTurns, minInputDelayTurns, maxInputDelayTurns; u8 flags (1 adapt delay, 2 end on desync); varints adaptWindowMs, hashIntervalTurns, stallEventMs, dropAfterMs, rejoinIntervalMs, maxCommandsPerTurn, maxCommandBytes, maxInputBytes, maxRunDataBytes.
- member: varint memberId, string name, varint peerId, u8 active, varint epoch, varint activeFromTurn.
- roster change: u8 kind, varint memberId, u8 reason, varint peerId, varint epoch, varint activeFromTurn. Within a turn the returns (CONNECTED, ADDED) come before the drops, each by member id.
- identity: 32 bytes SHA-256 of the rejoin token of the member, string userId.

The state for a member that joins again goes as a bulk transfer: u8 version, varint nextInputTurn, varint turn, u64 hash, varint inputDelay, varint n, n x bytes turn, bytes state. In a session that elects its leader the version is 2, and between the version and nextInputTurn come: settings, varint count, count x member, bytes runData, varint term, u8 everyMember, count x identity, varint hostMemberId, 32 bytes digest, varint epoch, u8 active. The digest is the one before `turn`.

A run in a session that elects its leader goes on with a new host. `drn.lockstep` is a user of the leadership of the session:

- **Digest:** 32 bytes, SHA-256 of the START entry. With every sealed turn it becomes SHA-256 of the digest before it and the bytes of the turn. Two members with the same digest have the same turns.
- **Block of a member (LEADER_TAKE_OVER_ACK):** u8 version (1), u8 inRun, [varint term, varint nextTurn, 32 bytes digest, varint n, n x bytes turn]. The turns are the newest ones that fit.
- **Choice of the new host:** the highest (term, nextTurn) counts. It adds the turns it lacks; those that did not fit it asks for with WANT_TURNS over the link with that member, who answers with TURNS. When they do not lead to the digest the member gave, the next best counts.
- **Block of the new host (LEADER_RESUME):** u8 version (1), u8 hasRun, [varint term, varint hostMemberId, varint nextTurn, 32 bytes digest, varint count, count x member].
- **Streams:** the host of a later term publishes `drn.lockstep.turns.<term>`, the members `drn.lockstep.input.<term>`. The turns that members lack come first, then the new ones. The first entry of a member is RESUMED; its hashes that are not compared yet and its input from nextTurn on follow, as sent before.
- **A member with turns the new host lacks:** it joins again with its token and gets the state.

## Limits

| Limit | Value |
|---|---|
| stream packet | 16 MiB |
| message (policy default) | 16 MiB |
| packet before authentication | 16 KiB |
| receive window | 1024 packets |
| reliable window per lane | 1024 messages |
| peer id | 65535 |

The policy limits are listed in [Security](Security.md).

## Test vectors

Fixed inputs, run through the classes of the module. Cipher `xchacha20-poly1305`. HELLO: nodeId `sensor-1`, service `drn`, linkEpoch 1000000. CHALLENGE: nonce bytes `61` to `80`, nodeId `collector`, method `anonymous`. The packet: sequence 2, send time 5000, ack 1, ack bits 0, echo time 4000, echo hold 250, one AUTH message on lane 0 with lane sequence 1, method `anonymous`, empty proof. Direction initiator to acceptor, first key.

```
initiator ephemeral private key
  0102030405060708090a0b0c0d0e0f101112131415161718191a1b1c1d1e1f20
initiator ephemeral public key
  07a37cbc142093c8b755dc1b10e86cb426374ad16aa853ed0bdfc0b2b86d1c7c
acceptor ephemeral private key
  2122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f40
acceptor ephemeral public key
  5869aff450549732cbaaed5e5df9b30a6da31cb0e5742bad5ad4a1a768f1a67b
acceptor static private key
  4142434445464748494a4b4c4d4e4f505152535455565758595a5b5c5d5e5f60
acceptor static public key
  64b101b1d0be5a8704bd078f9895001fc03e8e9f9522f188dd128d9846d48466
policy hash (default policy)
  c28b6ad2847cd5499be366e05652dc0170386bc495be5295b82a290fb5abd8d4
HELLO payload
  0205000873656e736f722d310364726ec0843d20c28b6ad2847cd5499be366e0
  5652dc0170386bc495be5295b82a290fb5abd8d42007a37cbc142093c8b755dc
  1b10e86cb426374ad16aa853ed0bdfc0b2b86d1c7c0112786368616368613230
  2d706f6c7931333035
CHALLENGE payload
  206162636465666768696a6b6c6d6e6f707172737475767778797a7b7c7d7e7f
  8009636f6c6c6563746f720509616e6f6e796d6f757320c28b6ad2847cd5499b
  e366e05652dc0170386bc495be5295b82a290fb5abd8d4205869aff450549732
  cbaaed5e5df9b30a6da31cb0e5742bad5ad4a1a768f1a67b2064b101b1d0be5a
  8704bd078f9895001fc03e8e9f9522f188dd128d9846d4846612786368616368
  6132302d706f6c7931333035
transcript hash
  aaa40a8708e3ecfd5363c052ace30048285edc02529f6d68b775d20b3cd61faf
input key material
  a84dc7c3c8f058b1b2dc4cd1e9b5dc0a7987f88b6a9564cde3391fc421159e77
  26c2c17fdb82161cb21ad16e721315355b64d1763119b10bfc962530dc7cc163
key, initiator to acceptor
  f0babd638569ba690819f5f81b3f4646e1010268a30a5440649092072b916f99
key, acceptor to initiator
  a3af892a18823fcff55d184b4c0f660e0e0ef9c5cc4844eefa7ab9d42892673f
next key, initiator to acceptor (key phase 1)
  db2d7661da11764a0d06dd6da02df7df6d70e2d79499e1d0adc3789b89ec7f85
plain packet: AUTH, sequence 2
  d10288270100000000a01ffa01010300010b09616e6f6e796d6f757300
protected (AEAD) packet
  d40288270100000000a01ffa01efe1c500f27d918ddafc3daad49d9a69f86202
  c3263980e4ad671cb21773aca4
the same as a MAC packet
  d60288270100000000a01ffa01010300010b09616e6f6e796d6f7573000346e6
  e6f751384b52e3714a96618562
```
