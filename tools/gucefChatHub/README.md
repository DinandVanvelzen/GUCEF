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
  conversation), `!model`, `!usage` (tokens used today).
- A bot never answers another bot of the hub, nor messages from before it started or replayed from a history.
- Optional per-person daily token limit per bot (UTC day).
- **Voice messages**: a recording that comes with a message (a Matrix voice message in the room of the bot or in a private
  chat) is sent to a speech to text service, and what was said is handled as if it had been typed. The bot says what it
  heard first (`I heard: ...`), then answers. Without a speech to text service, or with `"hearVoice": false`, it says
  that it cannot listen.

- **Calls** (Matrix, a call of two): the bot answers a call that starts in a private chat with it, hears what is said, shows
  it (`I heard: ...`) and answers in the chat in text. Needs the `calls` object of the configuration, the speech to text
  service and the Opus voice codec plugin; without them a call is refused with a message that says so.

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

## Speech to text

The `stt` object of the configuration names a service with the OpenAI transcription API (`POST {baseUrl}/audio/transcriptions`,
multipart form with the fields `file`, `model` and, when set, `language`; the answer is `{"text": "..."}`): the
Speaches service of `infra/k3s/stt` (faster-whisper in the cluster), whisper.cpp's server, or OpenAI.

## Calls and voice streams

A call is WebRTC. `CWebRtcEndpoint` of `gucefWEB` is the receiving end, ICE lite: one UDP port for every call, the
connectivity checks answered (STUN), the DTLS handshake done as the client and the SRTP of the audio decrypted, with the
keys of the handshake. The peer is held to the fingerprint of its offer. The bot answers the offer (SDP) of a Matrix call
(`m.call.invite`, version 0 or 1) with `m.call.answer`: audio only, `recvonly`, one host candidate that is the address
and the UDP port of `calls`; video and data sections are refused. There is no relay: the peer has to reach that address.

`CBotCall` takes the Opus frames of a call, decodes them (voice codec registry of `gucefAUDIO`, 16 kHz mono; up to three
lost packets are concealed) and gives them to `CUtteranceCollector`, which is the foundation for any live stream of audio
(a call, an intercom, a microphone): it takes mono PCM blocks of any size at the rate of the stream and cuts them into
utterances with the voice activity detector of `gucefAUDIO` (with a little audio from before the voice, the pause that
ends it, a maximum length and a minimum amount of voice, so a click is not an utterance). Each utterance is a 16 bit mono
WAV file, which the speech to text client takes as it is (`Transcribe()`) and which goes through the same path as a voice
message. Noise on a call that has no words in it gets no reply.

Not there: audio from the bot to the person (no text to speech), video, group calls (LiveKit), a TURN relay, RTCP.

## Configuration

`gucefChatHub --config /etc/gucef-chat-hub/hub.json` (or the environment variable `CHAT_HUB_CONFIG`). Secrets are not
in the file: the attributes ending in `Env` name the environment variables that hold them.

```json
{
  "backend": "matrix",
  "matrix": { "homeserverUrl": "http://synapse.matrix.svc.cluster.local:8008", "serverName": "chat.example.org", "syncTimeoutSecs": 10 },
  "stt": { "baseUrl": "http://speaches.stt.svc.cluster.local:8000/v1", "model": "Systran/faster-whisper-small",
           "apiKeyEnv": "", "language": "", "timeoutSecs": 120, "echoTranscript": true },
  "calls": { "enabled": true, "udpPort": 30510, "announcedAddress": "192.168.1.20" },
  "threads": 8,
  "bots": [
    { "nick": "qwen", "passwordEnv": "MATRIX_BOT_PASSWORD_qwen", "displayName": "Qwen, running on our own server",
      "room": "qwen", "channels": "family", "vendor": "llamacpp",
      "baseUrl": "http://llama-server.llm.svc.cluster.local:8080/v1", "model": "",
      "maxTokens": 2048, "dailyTokens": 0, "hearVoice": true, "systemPrompt": "" }
  ]
}
```

`calls` (Matrix only): `udpPort` is the UDP port of the media of all calls and `announcedAddress` the IPv4 address the
peers reach it at (the node, the router or a VPN address), both required; calls are off when the object is absent, when
the Opus voice codec plugin `audiovoicecodecOPUS` (next to the program) cannot be loaded, or when OpenSSL 3 is not there.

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
- The requests to the models and to the speech to text service run on a thread pool of `threads` threads; each holds a
  thread for as long as the service takes.
- A lost connection is made again after 5 s, then up to a minute between attempts (IRC).
- Logging: lines on stderr (`GUCEF_CONSOLE_LOGGER=stderr` unless set otherwise).

## Layout

| file | what |
|---|---|
| `gucefChatHub_IChatBackend.h` | the interface of a chat system: connect, messages for the bot, replies, typing, recordings |
| `gucefChatHub_CIrcBackend.*`, `gucefChatHub_CMatrixBackend.*` | the two backends |
| `gucefChatHub_LlmBot.*` | the bot: conversations, memory, commands, usage limits, voice, jobs on the thread pool |
| `gucefChatHub_LlmVendorClient.*` | the model APIs |
| `gucefChatHub_SpeechToText.*` | the transcription client |
| `gucefChatHub_CBotCall.*` | one call: the Opus audio of a WebRTC call decoded and cut into what was said |
| `gucefChatHub_CUtteranceCollector.*` | a stream of speech into utterances |
| `gucefChatHub_HttpJson.*` | the HTTP and JSON exchanges the clients share |

The tests are in `tests/gucefChatHub_TestApp`: the addressing rules, the Matrix backend against a fake Matrix server (login,
joins, invitations, sync, mentions, answers, typing, recordings, call events), speech to text against a fake service, the
utterance collector on a synthetic stream, and the bot with voice messages and with a call (a simulated caller over UDP:
checks, DTLS-SRTP handshake, Opus speech) against fake model and transcription services. The WebRTC building blocks have
their tests in `tests/gucefWEB_TestApp` (`TestWebRtc.cpp`).
