# gucefChatHub

LLM bots for the family chat servers: each configured model is a member of the server with an account of its own,
on IRC (`infra/k3s/irc`) or on Matrix (`infra/k3s/matrix`). Built for those k3s setups, where `setup.sh` configures,
builds and deploys it. One hub serves one chat server; run two for both.

## What a bot does

- In its room (IRC `#claude`, Matrix `#claude:<server>`) it answers every message, except one addressed to someone
  else (IRC: `athena: ...`; Matrix: a message that mentions someone else).
- In the shared rooms (for example `#family`) it answers messages addressed to it: `claude: ...`, `claude, ...`,
  `@claude ...`, or `@claude` further on in the message; on Matrix also a Matrix mention.
- In a private chat it answers everything: on IRC a private message, on Matrix a chat of two (invite the bot, it accepts).
- Each room and each private chat is a conversation with its own memory of the last messages (20 by default).
  In a room the model sees who wrote each message. The memory is lost when the hub restarts.
- A message that comes in while the model is still answering in the same conversation is answered next, together
  with any others that came in meanwhile.
- Commands, as a message of their own (in a shared room addressed to the bot): `!help`, `!reset` (forget the
  conversation), `!model`, `!usage` (tokens used today), `!status` (how busy the model servers are) and `!stop` (stop
  the answers the bot is still working on in this conversation). A bot that may switch voice also takes `!voices`, `!voice`,
  `!voice NAME` and `!voice default`. In a private chat `!wipe` (or `!forgetme`) and `!wipe voiceprint`: see Wiping
  the data of an account.
- A bot never answers another bot of the hub, nor messages from before it started or replayed from a history.
- Optional per-person daily token limit per bot (UTC day).
- **Voice messages**: a recording that comes with a message (a Matrix voice message in the room of the bot or in a private
  chat) is sent to a speech to text service, and what was said is handled as if it had been typed. The bot says what it
  heard first (`I heard: ...`), then answers. Without a speech to text service, or with `"hearVoice": false`, it says
  that it cannot listen.

- **Calls** (Matrix, a call of two): the bot answers a call that starts in a private chat with it, hears what is said, shows
  it (`I heard: ...`) and answers: aloud when the bot has a `voice` and there is a speech synthesis service, and in the
  chat. Needs the `calls` object of the configuration, the speech to text service and the Opus voice codec plugin;
  without them a call is refused with a message that says so. `!stop` in the chat stops it talking.

What people write and what the models answer is not logged; the log has one line per answer: bot, person, whether it
was in a room or a private chat, tokens.

## The two chat servers

| | IRC (`"backend": "irc"`) | Matrix (`"backend": "matrix"`) |
|---|---|---|
| login | SASL PLAIN as the account `nick`, TLS | password login of the account `nick` (device `chathub-<nick>`), plain HTTP inside the cluster |
| rooms | channels (`#claude`) | aliases: `claude` is `#claude:<serverName>`, or a full alias; the bot joins them, and accepts invitations |
| a chat of two | private message | a room with two members |
| answers | split into lines of 400 bytes, cut off after 15 lines in a channel (60 in a private chat) | one message, with a Matrix mention of the person addressed in a room |
| typing indicator | IRCv3 `+typing` | Matrix typing notification |
| voice | none | `m.audio` messages (Ogg/Opus of Element, MP3, M4A, ...) |
| encryption | TLS only | rooms must not be encrypted: the bot has no keys and says so once |

On Matrix a thread of the pool holds the sync request that brings in what happens (up to 10 s at a time) and another
sends what the bot says; the hub adds two threads per bot to `threads`. A lost session is made again, with increasing
delays up to a minute.

### Backends from a shared library

`"backend": "plugin"` takes the chat system from a shared library next to the hub: `"backendPlugin": { "library": "name or path", ... }`.
The library exports `GucefChatHubCreateBackendPlugin` (see `include/gucefChatHub_BackendPlugin.h`): the hub gives the object
`backendPlugin` to `IChatBackendPlugin::Open()`, so the plugin reads its own settings from it, and asks it for one
`IChatBackend` per bot. A backend that keeps what is said itself removes it on `!wipe` through
`IChatBackend::WipeAccountData()` and hears about volatile mode through `IChatBackend::OnAccountVolatileChanged()`.

## Several chat servers at once

One hub serves several chat servers at the same time: a `backends` list instead of the single `backend`. Each entry
has a `name`, a `type` (`irc`, `matrix` or `plugin`) and the settings of that type (for IRC `server`, `port`, ...
directly in the entry; for Matrix a `matrix` object and its own `wipe` and `audioCalls`; for a plugin a
`backendPlugin` object). A bot is on all backends, or on those its `backends` list names (`"backends": "family, work"`);
on each it logs in as an account of its own and keeps its own conversations and background tasks.

```json
  "backends": [
    { "name": "family", "type": "matrix", "scope": "",
      "matrix": { "homeserverUrl": "http://synapse.matrix.svc.cluster.local:8008", "serverName": "chat.example.org" },
      "wipe": { "adminAccount": "hub-admin", "passwordEnv": "MATRIX_WIPE_ADMIN_PASSWORD" } },
    { "name": "irc", "type": "irc", "server": "ergo.irc.svc.cluster.local", "port": 6697, "caFile": "/irc-tls/ca.crt" }
  ],
```

The backends do not know about each other. The same account name on two chat servers is two people: inside the hub an
account is `scope/account` (and a private chat `private:scope/account`), so memory, token limits, `!wipe`, volatile
mode, background tasks and the wipe index of one backend never reach another. `scope` defaults to the name of the
backend (1 to 32 letters, digits, `-` or `_`, unique). At most one backend has the empty scope: its accounts keep their
plain names, which is how the single `backend` form works and how a hub that moves to the list keeps its saved data
(give that backend `"scope": ""`). Account lists of a bot (`tools[].users`, `taskUsers`, picture `users`) take
`scope/name`, `scope/*` and `*`; a plain name matches only on the backend with the empty scope.

The task state of a bot is `<nick>.tasks.json` on the backend with the empty scope and `<nick>.<scope>.tasks.json` on
the others; the wipe index of a Matrix backend is `wipe-events.txt` (empty scope) or `wipe-events.<name>.txt`.

## Sharing the model servers

All bots on all backends reach the model servers through one gateway (`AGENTIC::CModelGateway`). Each model server
has a number of slots, requests that find no free slot wait in a queue, and a server with several addresses gets the
request on the address with the most free slots. The queue takes turns: a call is served before a typed message, a
typed message before background work, and among equals each conversation gets a turn before one conversation gets a
second. A request that waits longer than `queueTimeoutSecs` gets "the model is busy" as its answer; `!stop` takes the
waiting and running requests of the conversation out.

```json
  "modelGateway": { "defaultSlots": 4, "queueTimeoutSecs": 120, "statusLogSecs": 60,
                    "pools": [ { "name": "qwen", "slots": 2, "urls": "http://gpu-a:8080/v1, http://gpu-b:8080/v1" } ] },
```

A server no pool lists is a pool of its own with `defaultSlots` slots. While anything runs or waits, the hub logs the
load every `statusLogSecs` (0: never) and once more when it is idle again; `!status` shows it in the chat. Only counts
are logged, not who asks.

## Vendors

| vendor              | API                                    | example `baseUrl`                                          |
|---------------------|----------------------------------------|------------------------------------------------------------|
| `llamacpp`          | llama.cpp llama-server (OpenAI style)  | `http://llama-server.llm.svc.cluster.local:8080/v1`        |
| `anthropic`         | Anthropic Messages API                 | `https://api.anthropic.com/v1`                             |
| `openai`            | OpenAI chat completions                | `https://api.openai.com/v1`                                |
| `openai-compatible` | OpenAI style APIs of other vendors     | `https://generativelanguage.googleapis.com/v1beta/openai`, `https://api.x.ai/v1` |

For Anthropic the hub sends `anthropic-version: 2026-10-21`, the `effort` of the bot in `output_config`, and
`fallbacks: "default"` (beta `server-side-fallback-2026-07-01`): a request a safety classifier declines is answered
by a fallback model the API chooses. A request that is still declined gets the answer "Sorry, I can't help with
that one."

## Speech engines

Speech goes through `gucefSPEECH`, whose engines are plugins next to the program. The `stt` object of the
configuration names the recognizer and the `ttsEngines` list the synthesizers, each with a `name`; the first is the one
a bot speaks with unless its `voice.engine` names another. A single `tts` object is taken as a list of one. Each engine
has a `backend` (`openai`, the default: `speechpluginOPENAI`; `zonos`: `speechpluginZONOS`, synthesis only), `baseUrl`
up to and including the API version, `model`, `apiKeyEnv`, `timeoutSecs` and `extra` (further request fields).

- `openai` recognition: `POST {baseUrl}/audio/transcriptions` (multipart): the Speaches service of `infra/k3s/stt`
  (faster-whisper in the cluster), whisper.cpp's server, or OpenAI.
- `openai` synthesis: `POST {baseUrl}/audio/speech` with raw PCM back.
- `zonos` synthesis: the service of `infra/k3s/tts`, with its list of voices (`/v2/speakers`).

## Switching voice

With `"switchable": true` a bot offers the voices of every engine (a name that two engines have is `engine/name` for the
second). The list is read when needed, at most every ten minutes, and again on `!voices` and `!voice NAME`.

- By command: `!voice NAME`. Names are compared without regard to case, `-`, `_` and spaces.
- In words, typed or spoken: the model is told the voices, and starts an answer with `[voice: NAME]` when asked for
  another one. The mark is taken out of the answer before it is shown or spoken.

The choice belongs to the conversation, applies at once to a call in progress and to later calls, and lasts until the
hub stops. When a chosen voice fails, the bot says so in the chat and goes back to its own.

## Calls and voice streams

A call is WebRTC. `CWebRtcEndpoint` of `gucefWEB` is the receiving and sending end, ICE lite: one UDP port for every
call, the connectivity checks answered (STUN), the DTLS handshake done as the client and the audio protected with SRTP
under the keys of the handshake. The peer is held to the fingerprint of its offer. The bot answers the offer (SDP) of a
Matrix call (`m.call.invite`, version 0 or 1) with `m.call.answer`: audio only (`sendrecv` for a bot that speaks, else
`recvonly`), one host candidate that is the address and the UDP port of `calls`; video and data sections are refused.
There is no relay: the peer has to reach that address.

`CCallMedia` runs the endpoint on a thread of its own. `CBotCall` decodes the Opus frames of a call (voice codec
registry of `gucefAUDIO`, 16 kHz mono; up to three lost packets are concealed) into a
`gucefSPEECH` `CSpokenConversation`, which cuts them into utterances, has them recognized, lets the bot answer,
synthesizes the answer sentence by sentence while the model writes it, and lets the caller interrupt. Its speech is
Opus encoded (48 kHz, 20 ms) and sent while there is something to say.

What is said in a call is part of the private chat with the caller: both are written there
(`voice.callTranscript`), and the bot remembers of a spoken answer what the caller heard of it. Each turn writes a
log line with its times (no text).

Not there: video, group calls (LiveKit), a TURN relay, RTCP.

## Speaker verification

The `speaker` section of the configuration turns on the check that a spoken request is by the enrolled person. A voiceprint
service (`infra/k3s/voiceprint`) embeds the voice; `gucefSPEECH` (`CSpeakerVerifier`, `CSpeakerSession`) decides. Every
utterance of a call is embedded next to its recognition and the turn waits for both; a voice message is scored before the
tools are chosen. Only a turn that passes itself gets a source with `needsVoice`: the decision of that turn goes to the
choice of its tools, so a turn of the same account that passes meanwhile (another call, another voice message) does not
open it. A turn that is another voice, a service that fails, an account without voiceprint or too little speech gets
nothing. The bot also records each result per account (`CLlmBot::NoteVoiceVerified()`, `NoteVoiceRejected()`). Typed
text is never scored and never passes. Without the section there is no gate and no source with `needsVoice` is offered.

- Voiceprints and enrolment windows are in the sealed credential store of `gucefAUTH` (`storeDir`, XChaCha20-Poly1305,
  `keyFile` kept apart as a mounted Secret). The plugins `codecspluginMONOCYPHER` and `speechpluginVOICEPRINT` come with
  the hub. No audio is stored anywhere.
- Enrolment is only through a window that someone with access to the hub opens (`gucefChatHub --admin voice-enrol-open
  ACCOUNT [--minutes N]`, default 10, at most 60); a person cannot open one from a chat. In a call during the window the
  bot asks for six sentences; those turns never reach the model nor the conversation. Other admin commands:
  `voice-enrol-close`, `voice-enrol-wav ACCOUNT FILE.wav...`, `voice-forget`, `voice-list`, `voice-status`, `voice-score`.
- No liveness, no anti-replay, no anti-clone: a recording or a cloned voice of the person can pass. What it claims and the
  calibration are in `infra/k3s/voiceprint/README.md`.

### The audio socket

Calls of Element X are MatrixRTC sessions on a LiveKit server (`infra/k3s/livekit`), which the hub does not join. A bridge
joins the room instead and moves the audio to the hub over a web socket, `CAudioCallServer` (`audioCalls` in the
configuration; `gucefWEB` `CWebSocketServer`). The conversation stays here: the bridge calls `CLlmBot::OpenAudioCall()`
through the socket, which makes the same `CBotCall` and `CSpokenConversation` as a call of the chat backend (without
the WebRTC media: `CBotCall::InitializeRaw()`). So the call has the tools of the account, the memory shared with the
private chat of that account, the session store, `privateResults`, `localModelOnly`, the limits per account, the call
time limit, `!stop` and the voice commands. `needsVoice` opens for a turn of a bridged call as for every call: when the
speaker check of that turn passes; typed text never opens it. The bot answers nothing at the chat server
about such a call (no `m.call.answer` or hangup): the bridge announces the call as a participant itself.

Protocol `gucef-callaudio.1`, the sub protocol of the web socket:

- The request that opens the socket carries `Authorization: Bearer TOKEN`; the `static-bearer` authenticator of
  `gucefWEB` checks it in constant time (401 otherwise, a token in the query is refused). The token is read from
  `tokenFile` (`tokenFileMode` `mounted-secret`, the default, or `owner-only`). Whoever has it can name any account, as
  a chat server can for the backend: it is a secret of the cluster. The socket is plain `ws://`, meant for the cluster
  network; put it behind TLS when it crosses anything else.
- Text messages are JSON objects. Client to hub: `{"type":"start","bot":"NICK","user":"@alice:server","room":"!room:server",
  "call":"ID","sampleRate":16000}` (`call` optional), `{"type":"interrupt"}` (the caller talks over the bot, or asks it to stop),
  `{"type":"end"}`. Hub to client: `{"type":"started","call":"ID","sampleRate":16000,"format":"pcm_s16le"}`,
  `{"type":"speaking","active":true|false}`, `{"type":"ended","reason":"..."}` (the hub ended the call, for example at
  its time limit), `{"type":"error","code":"...","message":"..."}`. A failed `start` closes the socket after its error
  (`unknown_bot`, `bad_start`, `bad_sample_rate`, `cannot_take_call`, `start_timeout`).
- Binary messages are audio both ways: signed 16 bit little endian PCM, mono, 16 kHz, an even number of bytes up to 64 KiB.
  The client sends the caller continuously, silence included: the hub finds utterances and barge-in itself with the
  voice settings of the bot (`bargeIn`, `endOfTurnInMs`). The hub sends speech in real time in frames of 20 ms and
  nothing while the bot is silent.
- The account is the Matrix id passed through `CMatrixBackend::AccountOf()` (`@alice:server` is `alice` for the server of
  `matrix.serverName`), the conversation key `private:ACCOUNT`, the reply target the `room` of `start`.
  `accountsVerified` (default true) states that the transport vouches for the account, as the Matrix backend does.
- Plugins: the web socket handshake needs `codecspluginSTBRUMMEHASH` next to the program.

## Tools

A bot can look things up with the tools of MCP servers (the agent loop is `platform/gucefAGENTIC`). A tool source of the
configuration names a server, the file with its token and who may use it; a bot names the sources it has:

```json
"toolSources": [ { "name": "ci", "url": "https://192.0.2.10:38793/mcp", "caFile": "/etc/hub-tools/ca.crt",
                   "tokenFile": "/etc/hub-tools/ci.token", "tokenFileMode": "mounted-secret",
                   "users": "alice,bob", "rooms": false, "tools": "", "timeoutSecs": 30 } ],
"bots": [ { "nick": "jarvis", "tools": "ci" } ]
```

- `users`: the accounts that get the tools, separated by commas; `*` for every account. Only an account the chat server
  has verified counts. Without `users` nobody gets them.
- `rooms`: also in shared rooms, where everybody reads the answer. Otherwise private chats and calls only.
- `tools`: only these tools of the server; empty for all of them.
- Only tools the server declares read only are offered, whatever the source lists.
- `allowPlainHttp`: the server may be reached without TLS on another machine; for a network that is closed otherwise.
- `specialist`: the bot does not get the tools themselves but one tool that asks a specialist agent, which has them.
  `"web"`: `web_lookup`, for a server with search and page reading (`tools/gucefMcpWeb`). `"assets"`: `asset_lookup`,
  for the asset tools of an asset store (`tools/AssetToolsMcp`; `"tools": "store_search,store_asset,store_pack,render_sheet"`).
  The specialist uses the model of the bot and sees the question only.
- `untrusted`: the results hold content written by others, which is always so for `"specialist": "web"` and
  `"specialist": "assets"` (the titles and descriptions of packs are written by their sellers). After the bot has read
  such a result it cannot use the tools of other sources for the rest of that message. Neither can have `allowChanges`.
- `timeoutSecs`: the longest one tool call may take; `maxResponseMiB`: the largest answer of the server (default 1),
  more for a server that returns pictures.
- In a call the bot says "One moment." while it looks something up.
- Pictures a tool returns (`tools/gucefMcpImage`, `image_generate`) are not shown to the model; the bot posts them after
  its answer, in the room or private chat of the message, for a call in the private chat with the caller. The Matrix
  backend uploads them to the media repository of the server and can post them only in rooms without end-to-end
  encryption; IRC cannot post pictures and says so. Pictures from a source with content written by others are dropped,
  except those of `"specialist": "assets"`: they are renders of the owner's own assets.

- `urlFile`: a file (a mounted Secret) whose first line is the address, for a server whose address stays out of the
  configuration, which is not secret. Used when `url` is empty.
- `localModelOnly`: the tools are offered only when the model of the bot is local: its vendor is not `anthropic` or
  `openai`, and the host of its `baseUrl` is `localhost`; an IPv4 address in dotted decimal that is loopback, private
  (10/8, 172.16/12, 192.168/16) or link-local (169.254/16); an IPv6 address that is `::1`, link-local, unique local
  (fc00::/7) or such an IPv4 address mapped; a name without a dot that is not a number; or a name ending in `.local`,
  `.svc` or `.lan`. An unreadable or empty `baseUrl` is not local, nor is a name that only starts like an address
  (`10.example.com`, `127.0.0.1.nip.io`) or an address written as one number (`2130706433`). The model client does not
  follow redirects, so a local address cannot send the conversation on to another host. A bot with another model gets
  no tool of the source and its model never sees their names or results.
- `needsVoice`: the tools are offered only for a spoken turn (a call utterance or a voice message) whose own speaker
  check passed: a voice message is scored before its tools are chosen, a call utterance by the session of the call.
  Typed text never qualifies, also not right after a verified call. Without a usable `speaker` section there is no
  check: then only a `CLlmBot::NoteVoiceVerified()` for the account within `speakerWindowSecs` (default 120) opens it,
  which nothing in the hub calls, so such a source is not offered; the hub logs why at every request and at start-up.
  See "Speaker verification".
- `privateResults`: "private results" means exactly this. The answer of a request in which a tool of the source was
  called is posted (or spoken) to the person, as it is the reply. It is not kept: in the memory of the conversation, and
  so in the session store, its turn is the text `[answer from a private source, not kept]`; in a call that speaks it is
  not written to the chat as call transcript, also with `callTranscript` set; the pictures the tools make are not shown;
  the source never runs in the background. What the person typed or said stays in the conversation. A turn in a call in
  which such a source was offered counts as private for the transcript, because the transcript is written before it is
  known whether a tool was called. Once a tool of the source was called, the tools of all other sources (web lookup,
  background calls, tasks, every other server) are refused for the rest of that request, so its arguments cannot carry
  what was read elsewhere; a background call started in a request that was offered the source is remembered without
  its arguments. The source is offered in private chats and calls only: a source with `privateResults` and `rooms` is
  left out with a warning. The results of tools are never part of the saved conversation, with or without the flag,
  and the log holds no results.

A bot never has more rights than the person who asks: the tools are chosen per message by its sender.

## Background tasks

A bot with `"tasks": true` can hand a longer job to an agent of another server: `run_agent_task` of
`tools/gucefMcpLocalLlm`, one kind of task per profile of that server, reached with the caller token of the profile.

```json
"tasks": { "url": "https://192.0.2.10:8791/mcp", "caFile": "/etc/hub-tools/task-ca.crt", "tokenFileMode": "mounted-secret",
           "users": "alice", "maxPerPerson": 1, "timeoutSecs": 30, "stateDir": "/var/lib/hub/tasks",
           "kinds": [ { "name": "code", "use": "look into code or change it", "profile": "chat-tasks",
                        "tokenFile": "/etc/hub-tools/task.token" } ] },
"bots": [ { "nick": "jarvis", "tasks": true } ]
```

- The accounts of `users` (no `*`), verified by the chat server, get the tools `task_start`, `task_status` and
  `task_cancel` in private chats and calls; never in shared rooms. `maxPerPerson` tasks run at a time per account.
- `task_start` answers at once; the bot follows the task (`tasks/get` of the MCP tasks extension) and posts the result
  in the private chat it came from, as the agent's own words, with the changes it made in its own copy. In an active
  call with that chat it also says that the task is done.
- The model never gets the report through the tools. In the history it is marked as content from outside, so a request
  with tools that change things does not see it; after a web lookup the task tools are refused for that message.
- `stateDir`: each bot keeps its tasks in `<stateDir>/<nick>.tasks.json` (owner only), so running tasks are followed
  and reported after a restart.
- A kind may set its own `url`, `caFile` and `tokenFileMode`; `use` tells the model what the kind is for.

## Picture bots

A bot with `"kind": "image"` (the default is `"llm"`) has no language model: the text a person sends it is, as it is,
the prompt of the tool `image_generate` (`tools/gucefMcpImage`) of its tool source, and the picture is posted back with
a line that gives its seed. What people write to it never reaches a language model.

```json
"bots": [ { "nick": "imagegenerator", "passwordEnv": "MATRIX_BOT_PASSWORD_imagegenerator", "displayName": "ImageGenerator",
            "kind": "image", "room": "imagegenerator", "channels": "family", "tools": "images",
            "maxWaiting": 4, "maxPromptLength": 2000 } ]
```

- Who may use it: the `users` and `rooms` of its tool sources, for accounts the chat server vouches for, as for the
  tools of other bots. Messages of anyone else are ignored. A source with `privateResults`, `needsVoice` or a
  `specialist`, or whose pictures may not be shown (content from outside), is left out for it with a warning; a picture
  bot without a usable source is left out. It needs no `vendor`, `baseUrl`, `model` or key.
- In a private chat every message is a prompt. In a room, its own room too, only a message that starts with its name or
  mentions it is one (the text after the address); everything else in the room is ignored.
- Follow-ups, per chat, as the first word (case ignored): `again` or `variation`, alone or with a new description,
  reuses the seed of the previous picture (alone: also its description); `change: TEXT` adds `, TEXT` to the previous
  description and reuses the seed. Anything else is a new picture with a new seed. `!help` shows this.
- One picture at a time per chat, with the typing indicator while it is made; up to `maxWaiting` (4) wait their turn,
  more are refused with "busy". A prompt longer than `maxPromptLength` (2000, that of the picture tool) is refused.
- A failure is reported in one line; the reason of the tool only when it is short and holds no address.
- It takes no calls: a call is refused, and the audio socket does not know picture bots.

## Memory

With `"sessionsDir": "<directory>"` in the configuration the text of each conversation is kept there, one file per bot and
conversation, readable by the user of the hub only, and read again after a restart. `!reset` removes it. Without it a bot
remembers until the hub stops.

## Wiping the data of an account

`!wipe` (alias `!forgetme`) removes everything the hub and, on Matrix, the chat server keep of the account that sends
it. Every bot takes it, in a private chat only (in a room the bot says so and does nothing), for the sender's own
account as the chat server vouches for it, never for a bot or the administration account. It runs at once; one wipe
per account runs at a time and a second `!wipe` while it runs is ignored. Repeating it later is safe.

In the hub: the private conversations of the account with every bot, its turns in shared rooms (with the answers to
them), waiting questions, the answers of jobs still running (they are dropped), the token usage of the day, the last
prompt and seed of a picture bot, the saved conversations in `sessionsDir` (the files of its private chats; its turns
in the files of rooms) and its delegated tasks (running ones are cancelled).

On Matrix, with a `wipe` section that has an administrator, in a background task:

1. the answers and pictures the bots posted for the account are redacted by the bot that posted them, their pictures
   deleted with the admin API. The hub knows them from an index of event ids (no text) it writes when it sends:
   `indexFile`, readable by the user of the hub only, at most 2000 entries per account;
2. the uploads of the account are deleted (`DELETE /_synapse/admin/v1/users/{id}/media`);
3. the messages of the account in every room it is in are redacted (`POST /_synapse/admin/v1/user/{id}/redact`,
   followed with `redact_status`);
4. its private chats with the bots (the account and one bot as the only members, not a configured room) are purged
   (`DELETE /_synapse/admin/v2/rooms/{id}` with `purge`), the chat the command came from last.

Before that last purge the bot says what was removed, with counts ("Wiped: 12 chat entries, your messages in 3 rooms,
2 images, 1 room."), what failed and why, and that the chat is removed now. The voiceprint stays: the answer says so,
and `!wipe voiceprint` asks for `!wipe voiceprint confirm <code>` with a random code within `confirmSeconds`; any
other message cancels. On IRC, or without the administrator, only the memory of the hub is wiped and the answer says
what stays on the server.

The administrator logs in when the hub starts (`/_matrix/client/v3/login`, again after a refused token); its token is
kept in memory and never written or logged. Ids in addresses are percent-encoded, the account must be a local account
the server knows and is not a server administrator. The admin API must be reachable for the hub only, not through an
ingress.

## Volatile mode

`!volatile on` (private chat only, own account as the chat server vouches for it, never a bot or the administration
account) puts the account in volatile mode ahead of time; `!volatile off` ends it and `!volatile` tells how it is.
While it is on the hub keeps no content of that account on disk:

- the private conversations live in memory (`CVolatileSessionStore` in front of the session store; what the store
  kept before the mode is read, not changed). In shared rooms the turns of the account stay in the memory of the bot
  and are left out of what is saved for the room;
- the background tasks of the account stay out of the state file of the tasks (`IDelegatedTaskPersistence`);
- the ids of the messages the bots post for the account, and of the messages the account itself sends, are kept by
  the event index in memory only (`CMatrixEventIndex::SetVolatileAccounts()`); the index file does not get them;
- waiting picture jobs and prompts are in memory as always; no voiceprint is enrolled for the account;
- the hub logs counts, never message content. The log does hold metadata, such as the account id and when it was
  active.

The mode ends with `!volatile off`, after `volatile.idleMinutes` without a message from the account (default 30,
0: never) and at the shutdown of the hub (best effort, `CWipeService::EndVolatileOnShutdown()`). Ending it makes the
bots forget the account (the conversations, the turns in rooms, the tasks) and, on Matrix with the `wipe` server
part, redacts what the bots posted for it and what it said while the mode was on, and deletes the pictures. The
Matrix backend notes the id of every event of the account in the rooms the bots are in (messages, edits,
reactions); the end redacts those events one by one as the account, with a token from
`POST /_synapse/admin/v1/users/{id}/login` that expires within an hour and is logged out when done. When the server
gives no token the bulk call `POST /_synapse/admin/v1/user/{id}/redact` with `rooms` and `limit` redacts the latest
messages of the account in each room instead. Rooms without a bot of the hub are not seen. Answers and pictures that
are still being made when the mode ends are not posted. The report counts messages redacted, pictures deleted, chat entries forgotten and tasks removed, and
says what failed. A normal `!wipe` works for a volatile account too and leaves the mode on.

The reply to `!volatile on` says what the mode does and what it does not. On Matrix it warns that the hub
redacts the chat afterwards but cannot properly wipe data on disk: the Synapse database, its write-ahead logs,
backups and the media store may keep remnants, and federated copies and the client history of the person are not
covered. Other backends say that the chat server and its logs are outside the hub. The state of the mode is in
memory only: a restart of the hub ends it, and what was said before is then not redacted by itself (`!wipe` does it).
Files uploaded by the account itself are not deleted at the end of the mode (there is no way to tell which ones were
sent meanwhile): `!wipe` removes them. Memory is not encrypted or locked: the claim is that nothing is written to disk
by the hub, not that the memory of the process is protected.

## Configuration

`gucefChatHub --config /etc/gucef-chat-hub/hub.json` (or the environment variable `CHAT_HUB_CONFIG`). Secrets are not
in the file: the attributes ending in `Env` name the environment variables that hold them.

```json
{
  "backend": "matrix",
  "matrix": { "homeserverUrl": "http://synapse.matrix.svc.cluster.local:8008", "serverName": "chat.example.org", "syncTimeoutSecs": 10 },
  "stt": { "backend": "openai", "baseUrl": "http://speaches.stt.svc.cluster.local:8000/v1",
           "model": "Systran/faster-whisper-small", "apiKeyEnv": "", "language": "", "timeoutSecs": 120,
           "echoTranscript": true },
  "ttsEngines": [ { "name": "cluster", "backend": "zonos", "baseUrl": "http://tts.tts.svc.cluster.local:8000/v1", "timeoutSecs": 60 } ],
  "calls": { "enabled": true, "udpPort": 30510, "announcedAddress": "192.168.1.20" },
  "audioCalls": { "enabled": true, "port": 30511, "tokenFile": "/etc/gucef-chat-hub-audio/token", "tokenFileMode": "mounted-secret" },
  "threads": 8,
  "wipe": { "enabled": true, "adminAccount": "hub-admin", "passwordEnv": "MATRIX_WIPE_ADMIN_PASSWORD",
            "confirmSeconds": 120, "indexFile": "" },
  "volatile": { "enabled": true, "idleMinutes": 30 },
  "bots": [
    { "nick": "qwen", "passwordEnv": "MATRIX_BOT_PASSWORD_qwen", "displayName": "Qwen, running on our own server",
      "room": "qwen", "channels": "family", "vendor": "llamacpp",
      "baseUrl": "http://llama-server.llm.svc.cluster.local:8080/v1", "model": "",
      "maxTokens": 2048, "dailyTokens": 0, "hearVoice": true, "systemPrompt": "",
      "voice": { "speak": true, "voice": "Rupert", "engine": "", "switchable": true, "language": "", "english": "en-GB", "languages": "en,nl",
                 "greeting": "Hello, this is {name}.", "bargeIn": "pause", "bargeInMs": 300, "endOfTurnMs": 700,
                 "callTranscript": true, "maxCallMinutes": 30, "callSystemPrompt": "" } }
  ]
}
```

`wipe`: `enabled` (default true) switches `!wipe` on; `adminAccount` and `passwordEnv` give the server administrator
for the Matrix part (without a password only the memory of the hub is wiped); `indexFile` defaults to
`wipe-events.txt` in `sessionsDir`.

`volatile`: `enabled` (default false) switches `!volatile` on; `idleMinutes` (default 30, 0: never) ends the mode of an
account without a message. See Volatile mode.

`calls` (Matrix only): `udpPort` is the UDP port of the media of all calls and `announcedAddress` the IPv4 address the
peers reach it at (the node, the router or a VPN address), both required; calls are off when the object is absent, when
the Opus voice codec plugin `audiovoicecodecOPUS` (next to the program) cannot be loaded, or when OpenSSL 3 is not there.

`voice` (per bot, Matrix calls): without it, or with `"speak": false`, or without a synthesizer, the bot answers calls
in text. `engine` is the speech engine of `voice` (empty: the first), `switchable` lets people choose another voice.
`language` is spoken when that of the caller is unknown (empty: `english`), `english` is how English is
pronounced, `bargeIn` what speaking over the bot does (`pause`: real words stop it, noise or its own echo lets it go
on; `stop`; `off`), `endOfTurnMs` the pause that ends what a person says, `maxCallMinutes` (0: no limit) when the bot
says goodbye and hangs up. `{name}` in the greeting and the prompt is the name of the bot, `{date}` in the prompt the
day (UTC); an empty `callSystemPrompt` is the system prompt of the bot with the rules for speech. A bot takes two calls
at a time.

`backends` and `modelGateway`: see Several chat servers at once and Sharing the model servers. Per bot `backends`
names the backends the bot is on (default: all); a bot on none of the known backends is left out.

For IRC (`"backend": "irc"`, the default) the server instead:

```json
  "server": "ergo.irc.svc.cluster.local", "port": 6697,
  "caFile": "/irc-tls/ca.crt", "tlsServerName": "a name in the certificate of the server",
  "operName": "bot", "operPasswordEnv": "IRC_BOT_OPER_PASSWORD",
```

and rooms are channels (`"room": "#qwen", "channels": "#family"`).

Per bot also: `apiKeyEnv`, `effort` (anthropic), `thinking` (llamacpp), `timeoutSecs` (300), `maxHistoryTurns` (20),
`maxChannelReplyLines` (15) and `maxPrivateReplyLines` (60, IRC only). An empty `systemPrompt` gives the default: plain
text without Markdown, short answers, suitable for all ages. A bot without a password, or without an API key for a cloud
vendor, is left out.

- IRC: each bot logs in with SASL PLAIN, sets user mode `+B` (bot) and, with `operName`, becomes an operator of a class
  without flood limits (Ergo capability `nofakelag`), so a long answer arrives at once. The certificate of the server is
  verified against `caFile`, by the name `tlsServerName`.
- Typed and voice messages run on a thread pool of `threads` threads; each request holds a thread for as long as the
  service takes. Calls have threads of their own.
- A lost connection is made again after 5 s, then up to a minute between attempts (IRC).
- Logging: lines on stderr (`GUCEF_CONSOLE_LOGGER=stderr` unless set otherwise).

## Layout

| file | what |
|---|---|
| `gucefChatHub_IChatBackend.h` | the interface of a chat system: connect, messages for the bot, replies, typing, recordings |
| `gucefChatHub_CIrcBackend.*`, `gucefChatHub_CMatrixBackend.*` | the two backends |
| `gucefChatHub_CBackendRegistry.*` | the `backend` and `backends` configuration and the kinds of backend by type |
| `gucefChatHub_CScopedChatBackend.*` | the account scope of a backend: `scope/account` inside the hub, the plain name towards the chat server |
| `gucefChatHub_CVoiceCatalogue.*` | the speech engines and their voices, and the mark with which a model switches voice |
| `gucefChatHub_LlmBot.*` | the bot: conversations, memory, commands, usage limits, voice, jobs on the thread pool |
| `gucefChatHub_CImageBot.*` | the picture bot: a prompt per message for `image_generate`, its queue and follow-ups |
| `platform/gucefAGENTIC` | the model APIs, and the gateway (`CModelGateway`) the bots share the model servers through |
| `gucefChatHub_CCallMedia.*` | the thread of the WebRTC endpoint that calls come in on |
| `gucefChatHub_CBotCall.*` | one call: its audio into a spoken conversation and the speech back |
| `gucefChatHub_CAudioCallServer.*` | the web socket a bridge moves the audio of calls over, with bearer authentication |
| `gucefChatHub_HttpJson.*` | the HTTP and JSON exchanges the clients share |

The tests are in `tests/gucefChatHub_TestApp`: the addressing rules, the Matrix backend against a fake Matrix server (login,
joins, invitations, sync, mentions, answers, typing, recordings, call events), the model APIs, and the bot with voice
messages and with calls (a simulated caller over UDP: checks, DTLS-SRTP handshake, Opus speech both ways) against fake
model, recognition and synthesis services, and several backends at once: the same account name on two backends, a bot
on two backends, wipe and volatile mode per backend, and the slots, turns, priorities, timeout and cancel of the gateway. The WebRTC building blocks are tested in `tests/gucefWEB_TestApp`, speech in
`tests/gucefSPEECH_TestApp`.
