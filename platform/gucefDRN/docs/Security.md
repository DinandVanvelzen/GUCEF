# gucefDRN security

Links are encrypted and authenticated by default. No outside security review has taken place. Judge the module by this document, the [protocol](Protocol.md) and the source.

## What a protected link gives

With the default settings, against someone who can read, change, drop, replay and inject traffic between two nodes:

- Packet bodies are encrypted. Each packet carries an authentication tag over its header and body. A packet that fails the check is dropped on datagram channels; on stream channels the link closes.
- Replayed datagrams are dropped by a receive window of 1024 sequence numbers.
- The keys come from two x25519 exchanges: one between the two ephemeral keys, one between the client's ephemeral key and the server's static key. Both ephemeral keys are discarded after the handshake, so a static key that leaks later does not open recorded traffic.
- The handshake messages are bound into the keys. A changed cipher offer or policy gives different keys and the handshake fails.
- **If the client pins the server's key**, only the holder of that static key can complete the handshake.

Here "client" is the side that opens the link and "server" the side that accepts it.

## What is not protected

- **The server is unknown without a pinned key.** The client accepts any static key unless the endpoint it connects to has the parameter `key` (the public key in hex). Someone in the middle can then act as the server. No built-in authentication method proves the server to the client. Get the endpoint, with its key, over a path you trust. `CDRNNode::GetPublishedEndpoints()` returns endpoints with the key.
- **Keep the static key.** Without `staticPrivateKey` or `staticKeyFile` a node makes a new key on every run, and a pinned key stops matching.
- **Visible to an observer:** addresses, ports, packet sizes and timing, the packet header (sequence numbers, send times, acknowledgements), and the HELLO and CHALLENGE messages: node ids, the service name, the policy hash, the offered ciphers, the authentication method and the public keys.
- **Forged packets during the handshake.** Until a link is operational, unprotected packets are processed. Someone on the path can make a handshake fail.
- **The session host sees everything** that passes through it. In client-server sessions that is all traffic between members. A relay node does not: the link between the two nodes is encrypted end to end.
- **The send rate.** On an encrypted link only acknowledgements in packets that passed their check count for the rate; without encryption anybody who can send to the link can change it. A peer has a say in it: one that acknowledges late or not at all slows down what is sent to it, and one that acknowledges what it did not get is found by sequences that are left out now and then, only while files are sent, and its link is closed. Someone on the path can slow a link down by dropping or delaying packets.
- **Denial of service** by flooding the network is out of scope. The limits below bound what one peer can make a node process.
- **What a message means** is for your program to check. Keys, values, names, sizes and file offers come from the peer.
- **Traffic analysis** is not addressed: there is no padding.

## Hiding the address of a member

`CDRNSessionSettings::relayOnly` is a setting of one member: the others do not learn its network address. It is no part of the policy, so the others need not have it. `CDRNSecurityPolicy::relayOnly` is for everybody in a session.

- Bind at the relays first (`CDRNNode::BindAtRelay()`). Without a relay, or with only the one the node runs itself, `Host()` and `Join()` fail with the reason in the log.
- Bind at every relay there is: others are told of each, and a relay that fails takes only its own ways with it.
- A platform with relays of its own, such as EOS, does without: `CDRNNode::SetPlatformRelay( "eos-p2p", true )` once the platform was told to relay every link of the process and took it. Only then its endpoints are used. DRN cannot check this before a link is made; a link that comes in and is not relayed is refused, which needs `CIDRNChannel::IsRelayed()` of its channel. Of an endpoint of others only the address and the key are used, as other parameters can turn the relays off. Every member of the session calls `SetPlatformRelay()`, with `false` when it does not hide its own address: otherwise it leaves such endpoints of hidden members out of what it passes on.
- The member links through these relays only. An endpoint at another relay is not used, also not one of the host: whoever runs a relay sees who connects to it, and any member can name a machine of its own. A relay is recognised by its address, or by its pinned key; the member always goes to the address it was given itself.
- It tells others of its relay endpoints only, and answers a JOIN that comes to its address directly as a node without the session does.
- While the session is open the node takes no links that are not relayed, for its other sessions neither: the answer to a HELLO shows the node id and the public key. Who sends to the address still learns that a DRN node listens there, and before `Host()` or `Join()` which one, so do not let the node listen, or give its other endpoints to a lobby. A relay run by such a node is not reachable. With `CDRNReachabilitySettings::relayOnly` no port mapper and no STUN server is asked, and the published endpoints of the node are those at relays.
- The others learn round trip times, over several relays that to each of them: a hint of the region the member is in.
- The relay sees the address, and so does everything else the program connects to. A relay in the process of another player hides nothing from that player.
- It holds until `CDRNSession::EndRelayOnly()`, which works only while the member has contact with nobody.

The host can refuse such members with `allowRelayOnlyMembers = false`.

## Members and tickets

With a leader election every link between members is proven from both ends with a ticket the host gave the two. The host knows the tickets it gave. A new host gives new ones, for the links with itself too; the ticket before counts only while the member has no link and has not shown the new one, as it can have missed that. What comes over a link before the other end proved itself is not taken as from the member. `Host()` refuses an election when the policy of the node does not require encryption, and with HMAC tokens, whose key every member would have (`allowSharedSecretTokens` allows it). Without an election a member whose node is older than protocol 2.6 is taken at its word.

A member that is missing is looked for at the endpoints other members name too. With the known key of the member nobody else at such an endpoint gets a link; without a known key somebody can take the attempt, and then fails the proof.

Members pass packets on for each other when two of them have no contact. They pass on what they cannot read, for proven members of the same session only, and need neither `relayEnabled` nor a token.

`relayToken` goes to the relays the application named: with `BindAtRelay()`, as `CDRNReachabilitySettings::relays`, or as an endpoint given to `Connect()` or `Join()`. A relay that is known only from another node is used without it, as any member can name a relay of its own to collect tokens. So a relay that asks for a token has to be named by the application of every member that is to use it. A relay counts as named by its address, or by its pinned key.

## Authentication

A node has one authentication method. The default is `anonymous`: everyone is accepted.

| Method | What it checks | Note |
|---|---|---|
| `anonymous` | nothing | use only where anyone may connect |
| shared secret | an HMAC of the handshake made with the secret | proves the client to the server only. The secret is used as given, without key stretching: use a long random one |
| token | an HMAC or ed25519 signature over session, user, role, expiry and optionally the policy hash | a bearer token: whoever has it can use it. It is not bound to the link. Connect with a pinned key and keep the lifetime short |

A token signed with ed25519 also names a public key of the user. The client does not prove that it holds that key. It is used for bans.

A node id is whatever the peer says it is. Use the authentication result for decisions, not the node id.

## Who may do what

The default access policy (`CDRNDefaultAccessPolicy`) lets every authenticated member join and subscribe to every item.

**Writes are open by default.** In a grid with `HOST` authority (the default) the host applies changes, but every member may propose one and it is accepted. Restrict this with write roles (`SetWriteRoles`), your own `CIDRNAccessPolicy`, or a write validator on the grid (`CDRNDataGrid::SetWriteValidator`). With `OWNER` authority only the publisher writes.

Resources of a resource provider are not readable unless your program shares them. Every member may offer a file to any other member; nothing is written until the receiver accepts.

## Defaults of the security policy

`CDRNSecurityPolicy`, set in the node settings:

| Setting | Default |
|---|---|
| `requireEncryption` | true |
| ciphers, in order of preference | xchacha20-poly1305, chacha20-poly1305, aes-256-gcm |
| `requireSignedTokens`, `requireTokenPolicyHash` | false |
| `statelessCookies` | true |
| `allowPublicItems` | false |
| `publicItemProtection` | MAC |
| allowed channel types, allowed authenticators | any |
| `relayOnly` | false |

| Limit (0 = no limit) | Default |
|---|---|
| message size | 16 MiB |
| packet size before authentication | 16 KiB |
| messages per second, per link | 20000 |
| bytes per second, per link | 64 MiB |
| seconds above a limit before the link closes | 5 |
| pending handshakes | 256 |
| handshakes per address per minute | 120 |
| fragmented messages in progress | 512, 64 towards and at peers with a minor version below 7 |
| bytes held for fragments | 32 MiB |
| keys per data grid of another member | 65536 |
| realms of a relay service | 1024 |
| bytes that wait to be sent or acknowledged, per link (`maxSendBacklogBytes`) | 64 MiB |

Both ends of a link must have the same policy, limits included: the handshake compares a hash of it. `maxSendBacklogBytes` is not in the hash, each node can have its own.

The default limit of 20000 messages per second is about 24 MB/s in messages the size of a datagram. Where a peer is to send more, `CDRNSecurityPolicy::SetLimitsForReceiveRate( bytesPerSecond )` sets the limit on bytes to the rate and a quarter more (a sender stays a tenth below the limits of its peer), the limit on messages to a thousandth of that, and the flood threshold to twice the messages, none below its default. Call it with the same rate everywhere the policy of the application is made: a node with other limits is refused. No machinery changes the limits by itself, so nodes with different machineries can join each other.

The policy in the session settings only restricts which links may be used in that session (channel types, relay only, authenticators). Encryption, ciphers and limits come from the node's policy.

`statelessCookies` makes a UDP listener answer an unknown address with a cookie before it keeps any state for it. TCP and WebSocket rely on their own connection setup.

## Settings that weaken protection

- `requireEncryption = false`: a link with a peer that offers no cipher is neither encrypted nor authenticated. A pinned key still makes the client refuse it.
- No `key` parameter on the endpoint: the server is not identified.
- `anonymous` authentication.
- `allowPublicItems` with public grids or streams: their data is sent readable. With `publicItemProtection` MAC it is still authenticated. With `NONE`, the unreliable public messages are neither encrypted nor authenticated: anyone on the path can forge them.
- `statelessCookies = false`, or limits set to 0.
- A relay with an empty `relayToken`: any node that completes a handshake with it may bind. `relayEnabled` is off by default, and the bytes per realm are not limited unless you set `relayMaxBytesPerSecondPerRealm`.
- Resource transfer setting `allowUnprotectedLinks = true`.

## Cryptography

The primitives come from codec plugins (`codecspluginMONOCYPHER` for x25519, ed25519 and the ChaCha ciphers). SHA-256, HMAC and HKDF come from gucefCORE. If no usable cipher is loaded and encryption is required, a node does not listen.
