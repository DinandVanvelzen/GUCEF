# MCP speech over DRN: text to speech and speech to text

Status: design, not implemented. Audience: the implementer (a Claude session without memory of this work) and the
maintainers. Line numbers refer to the tree the design was checked against and may drift by a few lines. Client facts
in section 7 were checked against the Claude Code documentation; what could not be confirmed is listed in section 10.

Goal: MCP clients, Claude Code first, turn text into speech and speech into text with the speech engines of the k3s
lab, in English and Dutch, with built in and cloned voices; first on files, then live from the microphone and to the
speakers. All communication between machines goes over DRN, and what DRN and DRNUTILS lack for it is added to them as
general features: the same facility carries voice in a game and a built in group voice chat.

## Principles

1. **DRN is the one transport between GUCEF processes.** Files and live audio alike, from the first phase. No HTTP
   gateway, no token of its own, no endpoints file. Where DRN or DRNUTILS lacks something, it is extended there, with
   its own tests, as a feature any product can use.
2. **Voice is gucefAUDIO's, speech is gucefSPEECH's.** Capture, VAD, echo cancelling, half duplex, codecs, RTP framing,
   jitter buffer and playout exist in gucefAUDIO. Recognition, synthesis, their engines and the remote speech contract
   are the platform module gucefSPEECH, which adds no voice transport of its own; applications and services stay thin.
3. **Audio never enters the model's context.** Claude Code speaks stdio or HTTP to a local MCP server; audio goes in and
   out as files on that machine, or to its microphone and speakers. Results hold text, paths and numbers.
4. **A relay needs no audio device.** Voice is forwarded as opaque frames by DRN; only the ends that encode, decode,
   capture or play link gucefAUDIO.
5. **Recordings and voices are personal data.** Nothing is kept that a call does not need; who may use or clone a
   voice is an access rule of the device registry.

---

## 1. What exists

### 1.1 gucefDRN

| Facility | What it does | Where (checked) |
|---|---|---|
| Channels | `tcp://`, `udp://`, `ws://`, `relay://`; unknown schemes are channel types of their own (test decorators) | `gucefDRN_CDRNEndpoint.h` 54-60 |
| Lanes | 0 reliable ordered, 1 reliable unordered, 2 unreliable newest only, 3 unreliable as it comes. On UDP the link adds reliability for lanes 0 and 1 itself | `gucefDRN_DRNProtocol.h` 147-158, `gucefDRN_CDRNUdpChannel.h` 62 |
| Link protection | X25519 key agreement, AEAD per packet; PUBLIC items may go in MAC or plain packets where the policy allows | `gucefDRN_CDRNPeerLink.h` 224-232, `gucefDRN_DRNProtocol.h` 57, 142 |
| Session topologies | CLIENT_SERVER (default; the host is the sequencer) or PEER_TO_PEER | `gucefDRN_CDRNSessionSettings.h` 65-74 |
| Application messages | `CDRNSession::SendAppMessage( toPeer, lane, data )`, to one member or (0) to all others; in CLIENT_SERVER the sequencer forwards them **on the lane they came on** (flags FORWARD, TO_ALL). Delivered as `AppMessageEvent`, a copy per message | `gucefDRN_CDRNSession.h` 152, 193-200; `gucefDRN_CDRNSession.cpp` 1212-1340; `gucefDRN_DRNProtocol.h` 257-262 |
| Data streams | Entries to every subscriber in order on lane 0, credit flow control (`backlogLimit`), retained history for late subscribers, 64 bit sequences, epochs, gap events, resume from a sequence; a replica serves subscribers | `gucefDRN_CDRNDataStream.h` 68-82, `gucefDRN_CDRNDataStreamSettings.h` 63-69 |
| Data grids, published tables | Replicated state, rows a publisher owns | `gucefDRN_CDRNDataGrid.h`, `gucefDRN_CDRNTablePublisher.h` |
| Resource transfer | A resource or window of it into a sink (file, memory, IO access), chunks checked against a hash tree, resume; opened with size and hash, so complete resources only | `gucefDRN_CDRNResourceTransfer.h` 86-98 |
| Bulk transfer | One blob or file to one member: OFFER with size and SHA-256, 16 KB chunks on lane 1, resume, hash check | `gucefDRN_CDRNBulkTransfer.h` 100-110 |
| RPC transport | RPC channel between two members on lane 0 of a direct link; principal from the link's authentication | `gucefDRN_CDRNRpcTransport.h` 68-91 |
| Relay | `CDRNRelayService`: peers that cannot reach each other BIND under an id in a realm and FORWARD packets untouched (end to end link intact); a bytes per second cap per realm. `CDRNRelayChannel`: `relay://host:port/realm/peer` | `gucefDRN_CDRNRelayService.h`, `gucefDRN_CDRNRelayChannel.h` |
| Access policy hooks | `MayJoin`, `MaySubscribe(As)`, `MayWrite(As)`, resource read, browse, list | `gucefDRN_CIDRNAccessPolicy.h` 72-128 |
| Receive limits | Bytes per second received per peer; upload bytes per second per member for resource reads | `gucefDRN_CDRNSecurityPolicy.h` 73, `gucefDRN_CDRNPeerLimits.h` 62 |
| MCP over DRN | `COM::CMcpRpcTransport`, `COM::CMcpRpcRelay`: MCP JSON-RPC over an RPC endpoint, offered to a local stdio client | `gucefCOM_CMcpRpcRelay.h` 55-61 |

### 1.2 gucefDRNUTILS

| Facility | What it does | Where (checked) |
|---|---|---|
| `CRemoteServiceHost` | The host of a remote service: DRN node on its own thread with the service's static key, signed device tokens (Ed25519 issuer), device registry, ban list, DRN join policy, per-method RPC access rules, RPC host, client session cache with an event ring per session, pairing listener during a pairing window, session layer `gucef.drnutils.session`, device administration, drain, shares, LAN announcement | `gucefDRNUTILS_CRemoteServiceHost.h` 198-221, 248-458 |
| Host settings | session and pairing ports, advertised endpoints (`tcp://host:port`), allowed address ranges, handshake limits, token lifetime and renewal, resume grace, session limits, bulk links per session, event retention, control and bulk RPC windows and message sizes, pairing limits, LAN discovery | `gucefDRNUTILS_CRemoteServiceHostSettings.h` 84-132 |
| The session listener | TCP only: `tcp://<bind>:<sessionPort>` | `gucefDRNUTILS_CRemoteServiceHost.cpp` 710-713 |
| `CRemoteServiceConnection` | A paired client: control channel (pinned key, device token, RPC session), 0 to 2 bulk channels on links of their own attached to the client session, events delivered once and in order, reconnect cases A to F with backoff, sleep detection, services the client offers back, LAN lookup of the paired service by key fingerprint | `gucefDRNUTILS_CRemoteServiceConnection.h` class comment; settings `..._CRemoteServiceConnectionSettings.h` 71-99 |
| `CRemoteServiceChannel` | One link of a client: own DRN node and thread, joins with key and token, RPC endpoint rebinding on loss | `gucefDRNUTILS_CRemoteServiceChannel.h` |
| Pairing | `CDevicePairingHost` / `CDevicePairingClient`: a code of a pairing window, optional fingerprint confirmation for roles, then credentials (`CDeviceCredentials`) | `gucefDRNUTILS_CDevicePairing*.h`, `..._CDeviceCredentials.h` |
| Access | `CDeviceAccessRules`: method patterns to roles and device kinds, deny by default, read from the registry at every call. `CDeviceDrnAccessPolicy`: join only for ACTIVE devices with a role and the registered key; subscriptions by item name pattern and role; **members never write** | `gucefDRNUTILS_CDeviceAccessRules.h`, `gucefDRNUTILS_CDeviceDrnAccessPolicy.h` |
| Session extensions, event rings | Per client session state plugs into the host; events with sequences, bounded by count and bytes | `gucefDRNUTILS_CIRemoteSessionExtension.h`, `..._CRemoteSessionEventRing.h` |
| `CUploadStaging` | Bounded, resumable uploads bound to the device: announce files with sizes and SHA-256, blocks in any order over several sessions, ranges, commit with digest check, expiry. Storage only: the RPC methods around it are the product's (`gucefASSETSTORE_CAssetStoreServiceHost.cpp` 316, 1394) | `gucefDRNUTILS_CUploadStaging.h` |
| Shares | `RegisterShare()`: resources readable by roles through DRN resource transfer, with a decision per read; `CRemoteShareMount` mounts one in the VFS | `gucefDRNUTILS_CRemoteServiceHost.h` 339-358, `..._CRemoteShareMount.h` |
| Users | gucefASSETSTORE, gucefLabLink (fleet hub), GUPPatchingService, gucefPRODMAN | their `ModuleInfo.xml` |

Deployment of such a service on k3s: `infra/k3s/gucef_service` builds the image from the checkout, renders the
manifests and deploys; its Service is a LoadBalancer (k3s servicelb) with `externalTrafficPolicy: Local`, so DRN sees
client addresses for its limits and bans, with the session and pairing ports, **TCP only** (`k3s/service.yaml`).
`infra/k3s/assetstore` uses it.

### 1.3 gucefAUDIO

| Facility | Where (checked) |
|---|---|
| `CVoiceSender`: capture path audio into codec frames, transmit gating (continuous, voice activated with pre-roll, push to talk, mute), RTP fields, RFC 2198 redundancy, an outbound queue the network side empties with `PopFrame()`; owns no socket | `gucefAUDIO_CVoiceSender.h` 84-102 |
| `CVoiceReceiver`: frames pushed with arrival times, decoder, `CVoicePlayoutSource` (queue, jitter buffer, playout controller, drift resampler), plays through a voice of the engine; one receiver per incoming stream, the mixer adds them | `gucefAUDIO_CVoiceReceiver.h` 74-92 |
| `CVoiceJitterBuffer`: frames in any order, RFC 3550 sequence extension, late and duplicate handling, talkspurts | `gucefAUDIO_CVoiceJitterBuffer.h` 54-75 |
| `CRtpVoicePacketCodec`: frame to RTP packet and back, pure byte code | `gucefAUDIO_CRtpVoicePacketCodec.h` 54-66 |
| Opus voice codec (`audiovoicecodecOPUS`), PCM voice codec, packet loss concealment, VAD, acoustic echo canceller, half duplex controller, AGC, noise suppression, sinc resampler | `gucefAUDIO_C*.h`, `plugins/AUDIO` |
| File codecs: WAV (read, write), FLAC (encoder), Ogg Opus and Vorbis (encode, `audiocodecpluginOGG.c` 441-460), MP3 (decode) | `gucefAUDIO_CWavAudioCodec.h`, `plugins/AUDIO` |
| Drivers ALSA, WASAPI, AAudio, WebAudio, and a null driver | `plugins/AUDIO`, `gucefAUDIO_CNullAudioDriver.h` |
| Intercom tests: units with sender and receiver joined by simulated links (bandwidth, queue, random and Gilbert-Elliott loss, Pareto jitter, stalls, reordering, duplication) in one simulated clock | `tests/gucefAUDIO_TestApp/include/TestAudioSimulatedVoiceLink.h`, `TestAudioIntercomScenario.h` 56-66, `TestAudioVoiceLink.cpp` |

No code outside gucefAUDIO and its tests uses `CVoiceSender`, `CVoiceReceiver` or `CRtpVoicePacketCodec`: the voice
path has no network carrier yet. gucefAUDIO depends on gucefCORE, gucefMATH and gucefMT only; gucefDRN on gucefCORE,
gucefMT, gucefCOMCORE, gucefCOM and gucefWEB; gucefDRNUTILS adds gucefAUTH and gucefVFS.

### 1.4 The speech engines and the existing MCP server

| Part | State | Where |
|---|---|---|
| Speech to text | Speaches, faster-whisper, OpenAI transcription API (`POST /v1/audio/transcriptions`, multipart `file`, `model`, `language`); `large-v3-turbo` on the media GPU, `faster-whisper-small` on the CPU. ClusterIP `speaches.stt:8000` only | `infra/k3s/stt/README.md` |
| Text to speech | ZONOS3-Mini behind a gateway container: `POST /v1/audio/speech` (`voice`, `language` `en_us`, `en_gb`, `nl`; `pcm` = streamed float mono 44.1 kHz, `wav` = 16 bit file), `GET /v2/speakers`, `GET /health`; Piper voices (22.05 kHz) on the CPU. ClusterIP `tts.tts:8000` only | `infra/k3s/tts/README.md`, `tts/container/gateway.py` 117-134, 221 |
| Cloning | `tts/voices.sh add` on a machine with cluster access. The user's directory `~/.local/share/gucef/voices` is the master copy: a sync **replaces** the recordings on the service volume with it and restarts the service | `tts/voices.sh` 97-112 |
| Shared GPU | STT and TTS on the media GPU of one node, about 3.7 GB together; the voice assistant page and the chat hub use the same engines directly | `infra/k3s/nvidia`, `voice/README.md` |
| ChatHub | Its own STT client (`gucefChatHub_SpeechToText.h`), `CUtteranceCollector` (stream to utterances with the VAD of gucefAUDIO); no synthesis | `tools/gucefChatHub` |
| gucefMcpLocalLlm | HTTP endpoint pool and endpoints file, FIFO queue of agent runs, jobs for the MCP tasks extension (`CToolJobs`), loopback HTTP and HTTPS listeners with a token (`MakeHttpTransport`, also copied in gucefMcpCi) | `gucefMcpLocalLlm_LlmClient.h` 138-315, `..._ToolJobs.h`, `..._main.cpp` 524-568 |
| MCP audio content | `CMcpContent::Audio()` exists; no server returns audio | `gucefCOM_CMcpContent.h` 106 |

---

## 2. What is missing, and where it goes

| Missing | Needed for | Goes into | As |
|---|---|---|---|
| An unreliable stream item: published by a member, frames with sequence and sender time on lane 3 (or 2), no history, no credit, forwarded by the sequencer **only to the members subscribed to it** | live voice, game voice, group chat, any lossy real time data (positions, telemetry) | gucefDRN | `CDRNDatagramStream` (4.1) |
| A publish hook in the access policy: whether a member may publish an item of a name | members that speak into a group | gucefDRN `CIDRNAccessPolicy::MayPublishAs()`, gucefDRNUTILS `CDeviceDrnAccessPolicy` publish rules | 4.1, 4.2 |
| Selective forwarding at the sequencer, with a per publisher rate cap and drop on a full send queue of a subscriber | fan out without sending every frame to every member | gucefDRN, in `CDRNDatagramStream` | 4.1 |
| Activity of a stream (started, stopped after silence) as events, and counters per subscription (received, lost, late, jitter) | "who is talking", quality display | gucefDRN | 4.1 |
| Sender side congestion control on UDP links (no pacing or bitrate feedback found in DRN; only receive limits) | voice on poor links | gucefDRN: a send rate estimate per link exposed to the application; the voice binding lowers the Opus bitrate | 4.1, open point |
| The session listener on UDP besides TCP, and clients that attach a **media channel** (a UDP link of its own, as bulk channels are TCP links of their own) to their client session | low latency audio for remote services | gucefDRNUTILS host settings `sessionListenEndpoints`, `CRemoteServiceConnectionSettings::mediaChannel` | 4.2 |
| A generic upload contract over `CUploadStaging` (Begin, WriteBlocks as a client stream on a bulk channel, Ranges, Commit, Abort) and its client helper | any remote service that takes files (asset store, CI, speech) | gucefDRNUTILS `gucef.drnutils.uploads.Uploads` session extension, `CUploadClient` | 4.2 |
| Groups: membership, who is in which group, per listener mute | group voice chat, game channels | gucefDRNUTILS (rules, registry roles) on top of 4.1: a group is an item name prefix | 4.2 |
| The binding of `CVoiceSender` / `CVoiceReceiver` to `CDRNDatagramStream` | every voice user | a binding module (4.3, decision 1) | `CDRNVoiceLink`, `CDRNVoiceGroup` |
| A receiver whose output is PCM handed to code, without an engine voice; a sender fed with PCM that is not captured | the headless speech service (decodes a talker for STT, sends synthesised speech) | gucefAUDIO | 4.3 |
| `CUtteranceCollector` in gucefAUDIO | ChatHub and the speech service | gucefAUDIO (it depends on nothing else) | move |
| UDP in the service template of `gucef_service` | any GUCEF service with a media channel | `infra/k3s/gucef_service/k3s/service.yaml` (an optional UDP port) | 5.5 |

Not missing, and not built again: discovery (LAN announcement and lookup by key fingerprint), authentication (pairing,
pinned keys, signed device tokens), access rules, reconnects and resume, events, uploads storage, file transfer,
relaying for peers that cannot reach each other.

---

## 3. Architecture

```
 Claude Code --stdio or loopback HTTP--> gupMcpSpeech (user's machine)
                                          | files, microphone, speakers of that machine
                                          | CRemoteServiceConnection (paired device)
                                          |   control channel  TCP  RPC gucef.speech.Speech, events
                                          |   bulk channel     TCP  uploads, synthesised audio as a server stream
                                          |   media channel    UDP  voice frames (phase 3)
                                          v
                        gupSpeechService (pod in the cluster, CRemoteServiceHost)
                          | engine backends of gucefSPEECH, HTTP inside the cluster
                          +--> Speaches  speaches.stt:8000
                          +--> TTS       tts.tts:8000
```

- **gupSpeechService** (`tools/gupSpeechService`): a `CRemoteServiceHost` with the contract `gucef.speech.Speech`
  1.0, deployed with `infra/k3s/gucef_service` next to the engines. A thin application: it hosts the speech service of
  gucefSPEECH, loads the engine plugins its settings name and holds the deployment settings. Headless: it never opens an
  audio device.
- **gupMcpSpeech** (`tools/gupMcpSpeech`): the MCP server on the user's machine, a paired device of the service. It
  reads and writes the local files, holds the microphone and speakers in phase 3, and turns MCP calls into RPC calls.
  Runs as a user service with a loopback HTTP listener (`127.0.0.1:38793`, token file of the user), shared by all
  Claude sessions of the user and inside the user's audio session; or as stdio for one session.
- **Group voice and game voice** use the same DRN facility with no speech service at all: members publish datagram
  streams under a group prefix, the host (any `CRemoteServiceHost`, or a game server's DRN session) forwards them to
  the subscribed members. The speech service can be a member of a group too (an assistant that listens and speaks).

- **gucefSPEECH** (`platform/gucefSPEECH`, depends on gucefCORE, gucefMT, gucefCOMCORE, gucefAUDIO and
  gucefDRNUTILS):
  - engines: the backend interfaces and their factories; every engine API is a plugin (5.3);
  - processing: sentence splitting, splitting and joining of long recordings, format conversion, the queue per engine;
  - remote: the contract `gucef.speech.Speech`, the service implementation that registers on any `CRemoteServiceHost`
    (with the live sessions of phase 3), and the client.
  An application uses the engines in its own process, hosts the service, or calls it: gupSpeechService,
  gupMcpSpeech, the chat hub, a game. Every user of the module links the DRNUTILS stack (decision 9).

Why the MCP server is not the service itself: Claude Code connects by stdio, HTTP, SSE or WebSocket, never DRN; the
files and the audio devices are on the client's machine.

### 3.1 What is kept from gucefMcpLocalLlm

| Concept | Here |
|---|---|
| Endpoint pool, endpoints file, discovery of servers | **Replaced** by DRNUTILS: credentials hold the endpoints, LAN lookup by key fingerprint, reconnect with backoff. Nothing is extracted |
| FIFO queue with position as progress | **In the service**, where it sees every client in front of the one GPU. Position and state go to the client as session events. The ticket queue of `CLlmEndpointPool` (`JoinAgentQueue` ... `ReleaseForAgent`) moves to gucefCORE as `CORE::CTicketQueue` (two users) |
| Jobs for the MCP tasks extension (`CToolJobs`, `CIRunHost`) | **Needed** in gupMcpSpeech: moves to gucefCOM as `COM::CMcpToolJobs` (two users) |
| Loopback HTTP / HTTPS listener with token (`MakeHttpTransport`) | **Needed**: moves to gucefWEB as `WEB::CMcpHttpServing` (three users with gucefMcpCi) |
| Status tool | `speech_status`: the connection state and the service's `Status` |
| Model listing and switching | STT model per call from the models the service allows; no switch tool. Voices instead of models (`list_voices`, cloning in phase 2) |
| HTTPS listener for other machines, lab token | **Not used**: other machines are paired devices of the service over DRN |
| One auto-detecting `install.sh`, tests with stubs and the real service | **Kept** (section 8) |

---

## 4. DRN and DRNUTILS extensions

### 4.1 gucefDRN: `CDRNDatagramStream`

An item like `CDRNDataStream`, for data where the newest matters more than every entry.

- **Publisher**: `Append( data, size, senderTimeUs )` sends one entry on lane 3 (setting `lane`: 3, or 2 for state where
  only the newest counts), with a 32 bit sequence and the sender time. No history, no credit, no retransmission.
  `maxEntryBytes` (default 1200, so one UDP datagram) and `maxBytesPerSecond` (default 64000) are settings of the item;
  entries over the rate are dropped at the publisher and counted.
- **Subscriber**: `EntryEvent` (or poll) with data, sequence, sender time and arrival time; counters received, lost
  (from sequence gaps), late, reordered, and the interarrival jitter of RFC 3550. Subscribe and unsubscribe at any
  time; unsubscribe is the per listener mute that saves bandwidth, a local volume of 0 is the one that does not.
- **Forwarding**: in CLIENT_SERVER the sequencer holds a replica of each member-published datagram stream and sends
  each entry once to every member subscribed to it, on the same lane, dropping it for a subscriber whose link send queue
  is above `maxQueuedEntries` (default 4: about 80 ms of 20 ms frames). The application of the sequencer may also
  subscribe (the speech service listens this way). PEER_TO_PEER sends directly to subscribers.
- **Activity**: `ActiveEvent` at the first entry after silence, `IdleEvent` after `idleMs` (default 300) without one.
  Who is talking is the set of active streams; no extra protocol.
- **Access**: `CIDRNAccessPolicy::MayPublishAs( peerId, auth, itemName )` (default: allowed, as today's behaviour for
  items); subscriptions through the existing `MaySubscribeAs`.
- **Send rate**: each UDP link exposes its loss (`CDRNLinkReliability` counts `packetsLost`, line 104) and its round
  trip (the link measures latency, `CDRNLatencyMeter`) as a send rate hint; the voice binding chooses the Opus bitrate from it. Full congestion control for lanes 0 and 1 is a
  separate DRN topic, not part of this work.
- Tests in `gucefDRN_TestApp`: fan out to 2 of 3 members, unsubscribe stops traffic to that member, rate cap, drop on a
  full queue, loss and reordering through a lossy test channel decorator, `MayPublishAs` refusal, activity events,
  counters against a known loss pattern.

### 4.2 gucefDRNUTILS

1. **UDP session listener and media channels.** Host setting `sessionListenEndpoints` (default `tcp://<bind>:<port>`;
   `udp://<bind>:<port>` added for media) replacing the fixed TCP listener (`CRemoteServiceHost.cpp` 710). Connection
   setting `mediaChannel` (bool): one more `CRemoteServiceChannel` over the first `udp://` endpoint of the credentials,
   attached to the client session as bulk channels are (`Session/Attach`), with no RPC contracts, carrying datagram
   streams. Reconnects as the bulk channels do. Host setting `maxMediaLinksPerSession` (default 1).
2. **Publish rules.** `CDeviceDrnAccessPolicy` gets publish patterns with roles (`"voice/<group>/*": "voice"`), with the
   member's own id substituted (`voice/*/{device}`), so a device can only speak under its own name. Members still never
   write grids.
3. **Groups.** No class of its own: a group is the item name prefix `voice/<group>/`. Membership is the set of members
   publishing or subscribed under it; the host publishes it in a published table `drnutils/groups` (group, device name,
   active) for every member with the role, so clients show who is there and who talks. Access per group by publish and
   subscribe rules; an administrator method `Groups/Kick` closes a member's streams in a group.
4. **Uploads contract.** `gucef.drnutils.uploads.Uploads` 1.0 as a session extension over `CUploadStaging`: `Begin`
   (files, sizes, SHA-256) → upload id, `Write` (client stream of blocks, bulk channel), `Ranges`, `Commit`, `Abort`.
   The service resolves an id to the staged folder of the calling device. `CUploadClient` on the connection side
   sends a set of local files, resumes after a reconnect from `Ranges`. The asset store can move to it later.

Tests in `gucefDRNUTILS_TestApp`: a client with a media channel over UDP on loopback, its datagram stream reaching a
second client through the host; publish under another device's name refused; the groups table; an upload interrupted
by a dropped link resumes and commits; another device cannot see the upload.

### 4.3 Voice binding and gucefAUDIO

The binding of `CVoiceSender` → `CRtpVoicePacketCodec` → `CDRNDatagramStream::Append()`, and of entries →
`CRtpVoicePacketCodec::Read()` → `CVoiceReceiver::PushFrame()` (arrival time in the receiver's `CVoiceClock`), needs
both gucefAUDIO and gucefDRN. gucefAUDIO must not depend on networking and gucefDRN must not depend on audio. The
binding goes in a small platform module `gucefDRNAUDIO` (decision 1), depending on gucefDRN and gucefAUDIO only:

- `CDRNVoiceLink`: one sender to one datagram stream, one receiver per subscribed stream; Opus bitrate from the link's
  rate hint; redundancy on when loss is above a threshold.
- `CDRNVoiceGroup`: join and leave a group (publish `voice/<group>/<me>`, subscribe `voice/<group>/*`), a receiver per
  talker on a bus of the engine, mute per talker (unsubscribe), talking state from the activity events and the groups
  table.

A relay (any DRN host) forwards the frames without decoding and links neither gucefAUDIO nor gucefDRNAUDIO.

gucefAUDIO additions for headless ends:
- a receive path that hands decoded PCM to code (pull from `CVoicePlayoutSource` on the caller's clock, or a receiver
  mode without an engine voice), for the service that transcribes a talker;
- feeding a `CVoiceSender` with PCM blocks that do not come from a capture device, for the service that speaks;
- `CUtteranceCollector` moved in from ChatHub.

Tests: `gucefDRNAUDIO_TestApp` runs the intercom scenario of `TestAudioIntercomScenario` with the simulated links
replaced by DRN sessions over a lossy test channel, and a three member group with mute and talking state; gucefAUDIO
tests for the headless receive and send.

---

## 5. The speech service (gucefSPEECH, hosted by gupSpeechService)

### 5.1 Contract `gucef.speech.Speech` 1.0

| Method | Kind | Request | Answer |
|---|---|---|---|
| `Status` | unary | - | engines reachable, STT models allowed, voice count, queue (running, waiting), limits |
| `ListVoices` | unary | `language?` | name, kind (built in, cloned, trained), engine, languages, default; cloned voices only for devices with role `voice-cloned` |
| `Transcribe` | unary, durable request id | `uploadId`, per file: `language?`, `model?`, `prompt?`, `timestamps` | per file: text, detected language, duration, segments when asked |
| `Synthesize` | server stream | `text`, `voice?`, `language?`, `sampleRate?` | a header (rate, channels, voice used), then PCM 16 bit blocks of at most 64 KB as they are made, then a summary |
| `OpenLiveSession` | unary (phase 3) | `mode` (dictation, conversation), `language?`, `voice?` | the names of the datagram streams to publish and subscribe |

Progress and queue position of a running call go to the calling session as events (`speech.progress`). Access rules:
`gucef.speech.Speech/*` for role `speech`; cloned voices for `voice-cloned`; `admin` as usual.

### 5.2 Engines, queue, GPU

- One `CORE::CTicketQueue` per engine, capacity 1 each (setting): both engines share one GPU with the voice page and
  the chat hub, which the queue does not see; the engines queue those themselves.
- STT: files are passed to Speaches as staged; a recording over 25 MB that gucefAUDIO can decode (WAV, FLAC, OGG, MP3)
  is mixed to mono, resampled to 16 kHz and sent in parts of about 10 minutes cut at quiet points, as FLAC; transcripts
  joined, segment times shifted. Other containers over the limit are refused with the reason.
- TTS: the text is cut into sentences (as `voice/web/text.js` does; over 400 characters cut again at a comma or space),
  each requested as streamed `pcm`, converted to 16 bit and streamed on; a cancel stops between sentences.
- The service talks to the engines only through engine backends (5.3).

### 5.3 Engine backends

The two calls that do the work follow the OpenAI audio API, which is a de facto standard and not a formal one:
`POST /v1/audio/transcriptions` (Speaches) and `POST /v1/audio/speech` (the TTS gateway, which answers for ZONOS and
for trained Piper voices alike). Around those calls the engines differ:

| Matter | OpenAI | This TTS gateway |
|---|---|---|
| Voice list | none | `GET /v2/speakers` |
| `pcm` of a speech request | 16 bit, 24 kHz | 32 bit float, 44.1 kHz from ZONOS; Piper voices have their own rate |
| `language` of a speech request | none | `en_us`, `en_gb`, `nl`, ... |
| Cloned and trained voices | no part of these calls | managed by `tts/voices.sh` |

The service therefore reaches every engine through a backend, chosen by name in its settings:

- `CISpeechRecognizerBackend`: probe, the models it offers, what it accepts (formats, size limit), transcribe a file.
- `CISpeechSynthesizerBackend`: probe, the voices it offers with their languages, the format of the stream it returns,
  synthesize a piece of text as a stream of PCM, cancel. Optional abilities (cloned voices, streaming) are reported, not
  assumed.
- Both are created by factories under a name, as MCP transports are in gucefCOM. The interfaces and the factory
  registry are part of gucefSPEECH, so that a plugin module can register a backend without a change to any application
  that uses it.
- gucefSPEECH holds no engine API and no HTTP client.
- `plugins/SHARED/pluginglueOPENAI`: the backend classes for the OpenAI audio API, exported (depends on gucefSPEECH and
  gucefWEB). The format and rate of a `pcm` answer, extra fields of a request and the voice list are virtual, with the
  OpenAI behaviour as default.
- `plugins/SPEECH/speechpluginOPENAI`: registers those classes as the `openai` backends for both kinds. It serves any
  compatible server, Speaches among them.
- `plugins/SPEECH/speechpluginZONOS`: the synthesizer backend `zonos` for the TTS gateway, a class derived from the
  OpenAI synthesizer of `pluginglueOPENAI` that overrides the float PCM format, the language field and the voice list.
  It needs no other plugin loaded. A Piper voice behind the gateway needs no backend of its own.
- An engine with another API (gRPC, a command line tool, an in-process library) is a new plugin; the contract of 5.1,
  the queue and the clients stay as they are.

### 5.4 Live (phase 3)

- Dictation: the client publishes `speech/<device>/mic` (Opus, voice activated) on its media channel; the service
  subscribes, decodes headless, cuts utterances (`CUtteranceCollector`), transcribes each, and publishes the text as a
  session event as each utterance ends.
- Speaking: the service feeds synthesised PCM into a sender publishing `speech/<device>/voice`; the client plays it
  through a `CVoiceReceiver`. Barge in: the client's VAD while speech plays sends `Interrupt`.
- In a group: the service joins `voice/<group>/` with a device of its own when a client asks it to, and is a talker
  like any other.

### 5.5 Deployment and exposure

- `infra/k3s/speech/`: `service.env`, bootstrap file, site settings for `infra/k3s/gucef_service`; namespace `speech`;
  the engine URLs in the site settings; state (registry, keys through the credentials-key component, staging) on the
  claim. `../setup.sh` deploys it when STT or TTS is set up.
- Exposure: the LoadBalancer Service of the template with `externalTrafficPolicy: Local`, ports **30795/tcp** (session),
  **30795/udp** (media; the template gets an optional UDP port), **30796/tcp** (pairing, listening only during a
  window). Health and admin stay inside the pod. `allowedAddressRanges` set to the LAN ranges in the site settings.
- LAN discovery needs host network (`DISCOVERY_MODE=lan`); with the LoadBalancer (`DISCOVERY_MODE=off`) clients get the
  endpoints in their credentials at pairing. Decision 4.
- Pairing: an administrator opens a window on the service (admin endpoint in the pod, or through gucefLabLink, decision
  5); `gupMcpSpeech pair --hub <node>:30796 --code <code>` stores the credentials of the user's machine
  (`~/.local/state/gup-mcp-speech/`, owner only). Revoking the device in the service's registry ends its access.
- Without UDP reachability (another network) the media channel can go through a DRN relay (`relay://`): the existing
  relay service, run on a reachable host.

---

## 6. The MCP server gupMcpSpeech

All paths are absolute paths of the machine the server runs on. No result holds audio.

**`speech_to_text( paths[1..16], language?, model?, prompt?, out_dir?, format? )`**: uploads the files with
`CUploadClient` (resumable), calls `Transcribe`, returns per file `path: language, duration` and the text, at most
20000 characters inline over all files; the rest only in `out_dir` (`format` `text`, `srt`, `vtt`, `json`). Last line:
`(speech service <host>, large-v3-turbo, 2 files, 42 s of audio, 2.1 s)`. A detected language outside `en`, `nl` or
the asked one gets a warning line (Whisper can take short Dutch clips for English).

**`text_to_speech( text | text_path, out_path, voice?, language?, format?, sample_rate?, overwrite? )`**: calls
`Synthesize`, writes the stream to `<out_path>.part` and renames it at the end; `format` `wav` (default, 16 bit),
`flac`, `ogg` (Opus, 48 kHz), `pcm` (s16le); text at most 20000 characters; an existing file only with `overwrite`.
Result: path, format, rate, duration, size, voice used, sentences.

**`list_voices( language? )`**, **`speech_status()`**: from `ListVoices` and `Status`, plus the connection state
(connected, reconnecting, not paired) and, in phase 3, the audio devices.

**Phase 2**: `clone_voice( name, recording_path, consent, language?, default? )` and `remove_voice( name )`. They run
`tts/voices.sh` on the user's machine, because that machine's voices directory is the master copy (a sync replaces the
service's recordings with it): offered only with `--voices-command` and cluster access, refused without
`consent: true`, recordings checked for 10 to 60 s and one voice; an audit record per call.

**Phase 3**: `listen( max_seconds?, silence_ms?, language?, save_path? )` (local microphone, `OpenLiveSession`
dictation, returns the text), `speak( text, voice?, language?, wait? )` (plays as it is made), `stop_speaking()`.
Offered only when the machine has an audio device.

Long calls (more than 120 s of audio, more than 2000 characters of text) run as jobs: a client with the tasks
extension gets a task (`COM::CMcpToolJobs`), others wait with progress from the session events. Server instructions
under 800 characters, the first line: "Audio goes by file path; results never hold audio."

---

## 7. MCP client facts

| Fact | Source | Consequence |
|---|---|---|
| Claude Code connects by stdio, HTTP, SSE and WebSocket | Claude Code MCP documentation | a local MCP server; DRN behind it |
| Images in tool results are shown inline and saved to a file | same, "Images in tool results" | - |
| Text over 50,000 characters (or over `MAX_MCP_OUTPUT_TOKENS`, default 25,000 tokens) is saved to a file and replaced by its path | same, "MCP output limits and warnings" | transcripts inline up to 20000 characters |
| A response of an HTTP server over 16 MiB fails | same | never audio in a result |
| Over HTTP a call ends after 60 s unless the server's `timeout` is higher; long calls move to the background | same, and `local-llm-offload.md` section 5 | progress, tasks, the documented `timeout` |
| Audio content blocks: not mentioned in the documentation, no changelog entry found | same; changelog search | unverified what Claude Code does with one; nothing here depends on it |

---

## 8. Formats, languages, privacy, limits, conventions

**Formats.** STT input as the user has it (wav, flac, mp3, m4a, ogg/opus, webm), converted only above 25 MB. TTS
output as in section 6; the service streams 16 bit PCM at the voice's rate (44.1 kHz ZONOS; the Piper rate is to be
checked, WP0). Live: Opus 20 ms frames, 16 to 32 kbit/s for speech, 48 kHz in the codec; 16 kHz mono for VAD and STT.

**Languages.** Whisper `large-v3-turbo` handles English and Dutch; the CPU model is weaker in Dutch and `Status` says
which runs. `language` makes recognition better and faster; the tool description says so. TTS `language` (`en`,
`en-GB`, `nl` mapped to `en_us`, `en_gb`, `nl`) decides how numbers and dates are read; a Piper voice speaks only its
own language and the TTS gateway falls back to a ZONOS voice for others.

**Privacy.**
- The service deletes a staged upload when its transcription ends (and by staging expiry otherwise, 1 hour); durable
  results with transcripts are kept 1 hour; synthesised audio is streamed, never stored. Logs hold sizes, durations,
  languages, timings and the device id, never text or audio.
- gupMcpSpeech keeps no audio: output only at `out_path`, `listen` keeps a recording only with `save_path`; task
  outcomes 1 hour, owner only.
- Every link is encrypted end to end per hop (AEAD). The service, as sequencer, sees group voice in the clear: a group
  whose members should not trust the host is out of scope.
- Cloned voices are usable only by devices with the role `voice-cloned` (granted by the administrator); files spoken with
  one carry a comment "synthetic speech, cloned voice <name>" (WAV `INFO/ICMT`, FLAC and Ogg comments). Cloning stays
  with the owner of the voices directory (section 6). Only clone the voice of somebody who agreed.

**Limits.** 16 recordings per call; 25 MB sent as is, 1800 s per recording; 20000 characters of text or inline
transcript; 200 MB output; uploads per device 1 GB staged (staging settings); queue capacity 1 per engine, 32 calls
waiting; datagram streams 1200 bytes per entry, 64 kbit/s per publisher; `listen` 120 s, 1.8 s of silence ends it.

**Conventions.** C++98 like the rest of GUCEF (no `auto`, lambdas, `nullptr`, range for, `std::thread`); `GUCEF_NULL`,
`GUCEF_VIRTUAL_OVERRIDE`, move guards; `{GUCEF_TRACE;`, the logging macros, include guard and include patterns, file
names `<module>_<Class>`. Threads through pulse generators and the job scheduler as DRNUTILS does. Platform code only
through gucefAUDIO drivers and DRN channels. New modules and files get their build files from `ModuleInfo.xml` and a
ProjectGenerator run (`CLAUDE.md`), never by hand.

---

## 9. Work packages and phases

Phase 1 (files over DRN): WP0, WP1, WP2, WP3, WP4, WP5. Phase 2 (voices): WP6. Phase 3 (live and groups): WP7, WP8,
WP9. WP7 and WP8 are DRN and voice features that stand without speech and can start in parallel with phase 1.

For the implementer: the tree holds uncommitted work; nothing is committed without the maintainer. Take
`S=$(git stash create)` before a delegation and review with `git diff $S -- <files>`. New files and modules need a
ProjectGenerator run in a scratch worktree (`CLAUDE.md`). Build and test with `run_and_digest`. Claude writes the
interfaces (headers) of every package first; the local model implements against them.

**WP0, facts.** Answered:
- The TTS gateway answers `pcm` with 32 bit float mono for ZONOS and Piper alike and states the rate in
  `X-Audio-Sample-Rate` (44100 ZONOS, 22050 the trained Piper voice). ZONOS also sends `X-Audio-Format: float32` and
  `X-Audio-Channels`; the Piper path sends neither. The `zonos` backend takes the rate from the header and the float
  format as given.
- The gateway does not say that it replaced a Piper voice for another language. The backend derives it from the
  voice's `languages` in `/v2/speakers`.
- A Piper voice is listed with `scope` `piper`, an id `piper:<name>` and `languages`.
- Speaches answers `verbose_json` with `language`, `duration` and segments with `start`, `end` and `text`, and accepts
  `prompt`; whether the prompt changes a result, and what a request leaves behind, are not measured.
- The service's STT models are listed by `GET /v1/models` with their languages.

DRN over UDP between local sockets is covered by `gucefDRN_TestApp` (links on every lane, large messages, loss,
reordering and duplicates over `lossy-udp`, handshake, encryption, protection, relay and the RPC conformance suite).
The path through the cluster's load balancer is part of the acceptance of WP4.

Open: (1) what Claude Code does with an audio content block; the longest input ZONOS takes; (5) whether `CVoiceSender`
takes PCM blocks without a capture device and `CVoicePlayoutSource` can be pulled without an engine.

**WP1, shared MCP parts.** `COM::CMcpToolJobs` (from `CToolJobs`), `WEB::CMcpHttpServing` (from `MakeHttpTransport`),
`CORE::CTicketQueue` (from the agent queue of `CLlmEndpointPool`). gucefMcpLocalLlm and gucefMcpCi use them. Acceptance:
their test apps pass unchanged; unit tests for the ticket queue (order, capacity, cancel while waiting, position).

**WP2, uploads contract.** Section 4.2 item 4 with `CUploadClient`. Acceptance as listed there.

**WP3, gucefSPEECH and the speech service, files.** `platform/gucefSPEECH`: backend interfaces, factories, queue,
conversions, the contract with `Status`, `ListVoices`, `Transcribe`, `Synthesize`, its service
implementation and client; `pluginglueOPENAI`, `speechpluginOPENAI` and `speechpluginZONOS` (5.3); the host application `tools/gupSpeechService`.
`tests/gucefSPEECH_TestApp` with fake engines (in-process
`WEB::CHTTPServer`, as `CFakeLlamaServer` in `TestMcpLocalLlm.cpp` 489-548) and a host and paired client in one
process over loopback TCP. Acceptance: a stub backend registered by a test is used by the service; the multipart fields sent match the request; a 30 MB WAV is split and the joined
segment times are continuous; a synthesised sine arrives as 16 bit PCM of the right length; two calls queue with
position events; a device without the role is refused; the log holds no transcript text.

**WP4, deployment.** `infra/k3s/speech/` with the `gucef_service` toolkit; UDP port option in the template (used from
phase 3, declared now); ports 30795/tcp, 30795/udp, 30796/tcp; `../setup.sh` runs it. Acceptance: the toolkit's
`tests/run_tests.sh` with the UDP option; on the cluster the service is ready, pairing from a LAN machine works, a
device not paired is refused at the handshake; from a LAN machine a DRN link over `udp://` through the load balancer
comes up, shows the source address and survives 10 minutes idle.

**WP5, gupMcpSpeech, files.** Section 6 phase 1 tools, `pair` command, user service, registration. One
`infra/k3s/speech/install.sh` that detects: on a server node with cluster access, deploys or updates the service
(WP4); on any machine, builds and installs gupMcpSpeech, pairs when given a code (or through gucefLabLink, decision
5), installs the user service and registers `speech` with Claude Code. Acceptance, with 2025-11-25 and 2026-07-28
clients: the tool results of section 6; a cancel leaves no `out_path` and no `.part`; a dropped link during an upload
resumes; no result has audio content. With the real service (`SPEECH_TEST_CREDENTIALS` set): an English and a Dutch
sentence with numbers, synthesised then transcribed, come back with a word error rate under 15% and the right language
detected.

**WP6, voices (phase 2).** `clone_voice`, `remove_voice`, the `voice-cloned` role, the synthetic speech comment.
Acceptance with a fake `voices.sh`: refusals without the setting, without consent, for recordings outside 10 to 60 s;
an audit record per call; a device without the role does not see or use cloned voices.

**WP7, DRN datagram streams.** Section 4.1 with its tests.

**WP8, DRNUTILS media channels, publish rules, groups; gucefDRNAUDIO; gucefAUDIO headless paths.** Sections 4.2 items 1
to 3 and 4.3, with their tests, including a three member group voice chat in the test app and the intercom scenario
over DRN.

**WP9, live speech (phase 3).** `OpenLiveSession`, dictation, speaking, barge in in the service; `listen`, `speak`,
`stop_speaking` in gupMcpSpeech. Acceptance: with the null audio driver and a test signal source, `listen` returns the
fake's text after the silence; `speak` with `wait: false` returns at once and `stop_speaking` ends playback within
100 ms; measured with the real service on a desktop: end of speech to transcript, call to first sound.

---

## 10. Decisions for the maintainers and open points

1. **Where the voice binding lives**: a new module `gucefDRNAUDIO` (gucefDRN + gucefAUDIO; recommended: a game or a
   chat client takes voice without the pairing and authentication stack of DRNUTILS, and a relay links neither), or
   in gucefDRNUTILS with gucefAUDIO as a dependency (no new module; every DRNUTILS user then links gucefAUDIO, which
   needs no devices).
2. **Datagram stream defaults**: lane 3, 1200 bytes, 64 kbit/s, drop beyond 4 queued entries (recommended), or other
   values per product.
3. **Group naming and rules**: groups as item prefixes with publish and subscribe rules (recommended), or a groups
   registry with explicit membership in the device registry.
4. **Exposure**: LoadBalancer with ports 30795/tcp, 30795/udp, 30796/tcp and endpoints from pairing (recommended), or
   host network on one node with LAN discovery.
5. **Pairing of the user's machines**: by code from a pairing window (recommended first), later brokered by
   gucefLabLink for machines it already trusts.
6. **The chat hub and the voice page as clients of the service**, so the one queue sees all GPU work: recommended for
   the chat hub after phase 1 (it is a GUCEF program); the browser page stays on HTTP.
7. **Retention**: staged uploads and transcripts 1 hour (recommended), or none beyond the call.
8. **Cloned voices**: usable only with the `voice-cloned` role, cloning only on the owner's machine (recommended).
9. **One speech module or two**: engines and the remote contract with its client together in gucefSPEECH (recommended:
   one place for speech), or the remote part in a module of its own, so that an application using only the engines in
   process does not link DRNUTILS.

**Unverified** (WP0 and WP4 check the first five): what Claude Code does with audio content blocks; the Piper stream rate and
the fallback voice report of the TTS gateway; Speaches' `prompt`, `verbose_json` and what it stores; DRN over UDP
through the k3s servicelb; whether `CVoiceSender` and `CVoicePlayoutSource` work without devices as section 4.3
assumes; whether the sequencer can hold replicas of member-published items today (`CDRNDataStream` speaks of replicas
serving subscribers; member publishing through the host was not traced); how DRN UDP links behave under congestion (no
sender side control was found). The DRN, RPC and remote networking design documents the headers cite are outside this
repository and were not read.
