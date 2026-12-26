# LiveKit: Element Call (MatrixRTC) for the Matrix server

The calls of Element X (and of Element Web where it uses Element Call) are MatrixRTC sessions on a LiveKit server (an
SFU), not the one-to-one `m.call.invite` calls the hub of `../matrix` answers itself. This folder installs that backend
next to the Matrix server, and a bridge that lets a bot of the hub answer such a call, so a call started from Element X in
the chat `Call Jarvis` is answered with the same speech to text, language model and speech synthesis as other calls.

- Namespace `livekit`: `livekit-server` (the SFU), `lk-jwt-service` (the MatrixRTC authorization service of Element,
  an application service of the Matrix server) and `lk-bridge` (the bot).
- Optional and idempotent: `./setup.sh` after `../matrix/setup.sh`. `./uninstall.sh` removes it and takes the LiveKit
  settings out of the Matrix server again. Nothing here is used when it is not run.
- Needs the Matrix server (the host, the certificate), Sealed Secrets and Traefik. The bridge also needs the chat hub of
  `../matrix` with a bot that has a voice, and `../stt` and `../tts` (which the hub uses; without the hub, the bridge); without them the rest is installed and the bridge is
  reported as not installed. Calls between people work without the bridge.

## Design

```
Element X --HTTPS /_matrix/client/v1/rtc/...--> Traefik -> Synapse --(application service proxy, MSC4512)--> lk-jwt-service
Element X --WSS  /livekit/sfu----------------> Traefik -> livekit-server (7880)
Element X --UDP 30882 / TCP 30881 (media)----> hostPorts of livekit-server on the node
lk-bridge --ws://livekit-server:7880, Matrix over http://synapse:8008 (in the cluster)
            speech to text (../stt), model (llama-server or an OpenAI style API), speech (../tts)
```

- **Host and paths**: the host of the Matrix server (`LIVEKIT_HOST` to override), HTTPS port of the cluster. `/livekit/sfu` is
  the SFU (the prefix is cut off by a Traefik middleware, the SFU answers on `/rtc`), `/livekit/jwt` is `lk-jwt-service`.
  The longer paths win over the `/` of Element Web. The certificate is the one the Matrix ingress registers for this host.
- **Media ports** (hostPorts of the node, all >= 30000, in `config.env`): `LIVEKIT_UDP_PORT` (30882, one port for all calls:
  ICE/UDP mux), `LIVEKIT_TCP_PORT` (30881, the fallback for networks that block UDP) and, with `LIVEKIT_TURN=true`,
  `LIVEKIT_TURN_UDP_PORT` (30478) with the relay ports `LIVEKIT_TURN_RELAY_PORTS` (30900-30919, each its own hostPort,
  so at most 100). A wide port range of the SFU itself is not possible with hostPorts; the single mux port replaces it.
  The address handed to the clients is `LIVEKIT_ADDRESS` (default the address of the node, an IP address).
- **Keys**: `create-sealed-secret.sh` generates the API key, the API secret and the two tokens of the application service
  once into `secrets.env` (gitignored; copy in `~/.config/gucef-k3s/livekit-secrets.env`) and seals them as the Secret
  `livekit-credentials`. A run never changes an existing value. The Matrix setup reads the tokens from that Secret.
- **Synapse**: `../matrix/setup.sh` (run by this setup) adds the settings of Element Call to `homeserver.yaml` when the Secret
  and the ConfigMap `livekit-public` exist: `matrix_rtc.transports`, the experimental flags (`msc4143`, `msc4075`,
  `msc4354`, `msc4502`, `msc4512`), `max_event_delay_duration`, `rc_delayed_event_mgmt`, `app_service_config_files` and
  `org.matrix.msc4143.rtc_foci` in `/.well-known/matrix/client`. See `../matrix/README.md`.
- **lk-jwt-service** is pinned to 0.10.1, the last release that can also run without an application service; it runs as
  one, so Synapse forwards `/_matrix/client/v1/rtc/livekit/get_token` and the clients never talk to it directly. Its legacy
  endpoint `/sfu/get` stays reachable at `/livekit/jwt` for clients that still use the `rtc_foci` of the well-known.
  Version 0.11 has no standalone mode and no remote publishing by default; moving to it only needs the image tag.
  `auto_create: false` on the SFU: only `lk-jwt-service` creates rooms. Nobody of another server may publish.
- **A self-signed certificate** (no `MATRIX_TLS_ISSUER`) is handed to `lk-jwt-service` and the call bridge as `SSL_CERT_FILE`, so it trusts the
  Matrix server it calls by its public name; its pod resolves that name to `LIVEKIT_HOST_ADDRESS` (the node, where Traefik
  listens) with a `hostAlias`. Phones still have to trust that certificate, as for the rest of the Matrix server.
- **Network policies** (`manifests/networkpolicy.yaml.tmpl`): nothing enters the namespace unless allowed. The SFU takes
  7880 from Traefik and the bridge, and its media ports from every address; `lk-jwt-service` takes 8080 from Traefik,
  namespace `matrix` and the SFU (webhooks); the bridge takes nothing. Outgoing traffic is not limited: the SFU sends media
  to any address, and the public host name the services use is translated to the Traefik pod before a policy sees it.
  `lk-jwt-service` and the bridge run without a service account token.

## The bridge: how a bot joins an Element Call call

Joining from C++ (the hub) was considered and not done. `livekit/client-sdk-cpp` exists (Apache-2.0, release 1.13.2) but is a
wrapper on the Rust SDK (`livekit-ffi`) and a prebuilt libwebrtc: building it needs a Rust toolchain and CMake 3.25, it
has no ProjectGen provider, and it would be a second WebRTC stack next to `gucefWEB`'s own. Beyond LiveKit the hub would
also need the MatrixRTC protocol (token request, membership events, sticky events, delayed leave). That is more than a
dependency; a sidecar in Python with the official `livekit` package (prebuilt wheels) is the cleaner bridge.

`bot-bridge/` (`python -m lk_bridge --config bridge.json`, image `gucef-lk-bridge`):

1. Logs in as the bot (`jarvis` by default, device `livekit bridge`; the hub is logged in as the same account on its own device)
   and syncs. A call member event of a person in a room of exactly two (the person and the bot) starts a call; only the
   accounts of `LIVEKIT_BRIDGE_USERS` (default all of the server). Group calls are ignored.
2. Asks the Matrix server for a LiveKit token (`/_matrix/client/v1/rtc/livekit/get_token`, else the unstable
   `io.element.msc4195` path) for the slot of the caller, connects to the SFU (inside the cluster) and publishes an audio track.
3. Sends its own `org.matrix.msc4143.rtc.member` event (sticky, renewed every 4 minutes, so a dead bridge drops out within 10
   minutes) so the caller's app shows the bot as a participant and plays its audio. When the caller used the older
   state event `org.matrix.msc3401.call.member`, it answers in that shape with a token from `/sfu/get`.
4. Hears the caller (16 kHz mono), cuts utterances by loudness (`LIVEKIT_BRIDGE_VAD_LEVEL`, `LIVEKIT_BRIDGE_VAD_SILENCE_MS`),
   `POST {stt}/audio/transcriptions`, `POST {llm}/chat/completions` with the call prompt of the bot, `POST {tts}/audio/speech`
   (PCM, streamed) and plays it. Speaking over the bot stops it. The turn is also posted in the chat (`I heard: ...`, the answer).
5. Leaves when the caller leaves (a leave member event) or the LiveKit connection ends. A leave event that arrives while
   the bridge is still joining stops the join; a join that fails half way withdraws its member event and leaves the room.

Settings come from `../matrix` (`lk_write_bridge_config` in `lib.sh` reads them with the Matrix `lib.sh`): the model, the call
prompt, the voice (its id is looked up in `/v2/speakers` of `../tts`) and the speech services, so the call and the chat are
one bot. Only models behind an OpenAI style API are reachable (`llamacpp`, `openai`, `openai-compatible`); a bot whose vendor
is `anthropic` is refused with a message. The image comes from the image registry of the cluster (`../registry`). Without the registry
`bot-bridge/build-image.sh` makes it on `LIVEKIT_BRIDGE_NODE` (default the machine `setup.sh` runs on) and imports it (sudo, only
when the image is new), like the hub.

**With the audio socket of the hub** (the default when `../matrix` runs the chat hub; `hub` in `bridge.json`) the bridge only moves audio: it
connects to the `CAudioCallServer` of the chat hub (`tools/gucefChatHub`, protocol `gucef-callaudio.1`: a web socket with
`Authorization: Bearer`, JSON control messages, 16 kHz mono 16 bit PCM both ways), starts the call there naming the bot, the
Matrix id of the caller and the room, and forwards the audio of the caller continuously. The hub does speech to text, the
model, tools, memory, speech, interruption, `!stop` and the chat transcript; the call is a call of the bot like the ones of
the hub's own WebRTC path (`privateResults`, `localModelOnly`, limits per account, session store; `needsVoice` opens for a turn
only when the speaker check of that turn passes). With `LIVEKIT_BRIDGE_HUB_URL=none`, or without the hub, the bridge runs its standalone
pipeline (steps 4 above): no tools, its own short memory, no `!stop`. When the hub is configured and refuses or cannot be
reached, or does not take the call within `hub.startTimeoutSecs` of `bridge.json` (default 10), the bridge does not join the
call and does not fall back to the standalone pipeline. In hub mode the bot may use
any vendor (the bridge needs no model) and `../stt` and `../tts` are not needed by the bridge. `bot-bridge/lk_bridge/hubclient.py`
is the client of the socket, `hubcall.py` the call.

The hub side is set up by `../matrix/setup.sh` (`MATRIX_HUB_AUDIO`, default `auto`: when LiveKit is installed; this setup
runs it before it installs the bridge): `audioCalls` in the hub configuration, the Service `chat-hub-audio`, a NetworkPolicy
that admits only this namespace, and the token `MATRIX_HUB_AUDIO_TOKEN` in `../matrix/secrets.env`, from where this setup
puts it into the Secret of the bridge.
The hub image needs `libcodecspluginSTBRUMMEHASH.so` (staged by `../irc/hub/build-image.sh`).

Without the socket, the logic that the bridge repeats is the call loop itself (listening, speech to text, the model, speech,
interruption) in about 250 lines.

## Setup

1. `cp config.env.example config.env` and change what you need (optional).
2. `./setup.sh --dry-run`: renders and checks everything, changes nothing, writes no secrets.
3. `./setup.sh`: creates the namespace, generates and seals the keys, opens the media ports in ufw when it is on (sudo, only
   when a rule is missing; on another node the ports are named), applies the SFU, `lk-jwt-service` and the ingress, runs
   `../matrix/setup.sh`, which restarts Synapse with the new configuration and opens the audio socket of the chat hub, then
   installs the bridge. `--no-matrix` skips the Matrix setup.
   When a part the bridge needs is missing (the chat hub, a setting or secret of `../matrix`), the bridge is skipped with
   the reason in the summary and the rest is installed.
4. Open Element X, the chat `Call Jarvis`, start a call.

`./uninstall.sh [--wipe-data] [--no-matrix]`. Tests: `bot-bridge/run-tests.sh` (docker, 32 unit tests) and
`bot-bridge/run-e2e.sh` (a real `livekit-server` in docker, a person and the bridge: the standalone pipeline against fake speech
services, and the hub mode against a fake audio socket).

## What needs sudo

- `sudo ufw allow ...` of the media ports: done by `setup.sh` itself when ufw is on and a rule is missing (the rules are read
  without root when readable); otherwise it prints the commands. On a node that is not this machine, open them there.
- Importing the bridge image into k3s (`sudo k3s ctr images import`), only when the image is new.
- Nothing else; `kubectl` works for the members of the k3s group.

## Verified, and what is not

Verified here, without touching the cluster:

- `./setup.sh --dry-run` against the real cluster (read only): detection of host, node, certificate type, the bridge settings
  generated from the live Matrix configuration, every manifest accepted by `kubectl apply --dry-run=client`. Invalid ports are
  refused. `shellcheck` is clean for the scripts of this folder.
- The rendered `homeserver.yaml` (with and without LiveKit) loads in the pinned Synapse 1.166.0, and the registration file
  loads through its application service loader (including the proxy prefix).
- `livekit-server` 1.14.0 accepts the rendered configuration, including TURN, runs as non-root with a read-only root file
  system and answers its health check; `lk-jwt-service` 0.10.1 starts as an application service with the environment of
  the manifest and answers `/healthz`.
- The bridge: 22 unit tests (voice activity, events of both shapes, token request with its fallback path, speech services against
  a fake server, the call flow, the audio socket client against a fake hub: token, sub protocol, start, audio both ways,
  refusals, the choice between hub and standalone session) and an end to end run against a real `livekit-server`: a person
  publishes speech, the bridge hears it, calls the fake services and the person receives the answer audio; and in hub mode the
  speech reaches a fake audio socket, the speech of the socket reaches the person and no speech service is called.
- The hub side of the socket (`tests/gucefChatHub_TestApp`, `ChatHubAudioCall`, 5 cases): authentication (no token, wrong token,
  token in the query, no sub protocol), start errors, the greeting, an utterance with a tool call, the answer in the chat and
  spoken back, one memory with the typed chat, `!stop` and `interrupt`, `needsVoice` and `privateResults` in a bridged call.

Not verified (nothing was applied to the cluster, and no Element X was available):

- Everything in the cluster: that the pods start, Traefik serves the paths with the certificate of the Matrix ingress (it has no
  `tls` block of its own), the middleware prefix cut, WebSocket through Traefik, that the hostPorts are free.
- That Element X finds the SFU (`/_matrix/client/v1/rtc/transports`, the `rtc_foci` of the well-known) and that the token
  request is proxied by Synapse to `lk-jwt-service`.
- The MatrixRTC details of the bridge, written from the MSC texts (MSC4143, MSC4195, MSC4354) and the lk-jwt-service
  documentation, not from a capture of Element X: which event type the app sends (the bridge reads
  `org.matrix.msc4143.rtc.member`, `m.rtc.member` and the older `org.matrix.msc3401.call.member`), whether `m.rtc.slot` is needed,
  the `slot_id` default `m.call#room`, whether the app shows and plays the bot with the member event as sent, whether a call
  rings the bot. Expect to adjust `lk_bridge/rtc_events.py` after a first real call: `kubectl -n livekit logs deploy/lk-bridge`.
- Whether Element X sends the room events the bridge waits for into an unencrypted room as sticky events that Synapse 1.166
  delivers in `/sync` (`msc4354_enabled`) in the timeline or in the sticky section; both are read.
- TURN: the relay ports and `turn.domain` are configured, but no call was relayed. TURN over TLS is not set up; a phone on
  mobile data without a VPN depends on UDP/TCP forwarding of the router to the node.
- Element Web: it may start using Element Call for chats of two once the transports are advertised, so the hub's own call
  path (`m.call.invite`) might then go unused there.
- The Python client against the C++ server of the hub (the tests use a fake hub on one side and a C++ client on the other),
  and the hub deployed with `audioCalls` in the cluster.
- Speech turn taking quality (the loudness threshold, the answer latency) on real calls.

## Hub edits

The audio socket (`CAudioCallServer`, `CLlmBot::OpenAudioCall()`) is described above. Still wanted: the hub should not complain about
Element Call events (it ignores unknown event types today; confirm that it does not log them as errors).

## Files

`setup.sh`, `uninstall.sh`, `lib.sh`, `create-sealed-secret.sh`, `config.env.example`; `manifests/` (SFU configuration and
Deployment, `lk-jwt-service`, ingress, network policies, bridge); `bot-bridge/` (Python package `lk_bridge`, Dockerfile, `build-image.sh`,
tests, `run-tests.sh`, `run-e2e.sh`). Gitignored: `config.env`, `secrets.env`, `sealed-secret.yaml`.
