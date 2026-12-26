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
- **Denial of service** by flooding the network is out of scope. The limits below bound what one peer can make a node process.
- **What a message means** is for your program to check. Keys, values, names, sizes and file offers come from the peer.
- **Traffic analysis** is not addressed: there is no padding.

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
| fragmented messages in progress | 64 |
| bytes held for fragments | 32 MiB |

Both ends of a link must have the same policy, limits included: the handshake compares a hash of it.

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
