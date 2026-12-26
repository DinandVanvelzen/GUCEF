# Matrix server

[Synapse](https://github.com/element-hq/synapse) (the Matrix reference server) with [Element Web](https://github.com/element-hq/element-web),
for family chat with photos, videos, files, replies, reactions, threads, end-to-end encryption and voice/video
calls between two people, and voice messages to the bots. It runs next to the IRC server (`../irc`) or instead of it: they are independent.
Phone apps: Element and Element X (Android, iOS), and any other Matrix client.

- Namespace `matrix`, Deployments `synapse` (in-cluster `synapse.matrix.svc.cluster.local:8008`) and `element-web`.
- One HTTPS host, `MATRIX_HOST`, through the Traefik ingress of k3s (port 443 of the cluster): Element Web at `/`,
  the Matrix API at `/_matrix`.
- Messages, accounts and rooms: database `synapse` in PostgreSQL (`my-postgres`, C collation, as Synapse requires).
  The nightly `pg-dumpall` of `../backup` includes it.
- Media (photos, videos, files) and the signing key: PVC `synapse-data-pvc` (`MATRIX_PVC_SIZE`, default 20Gi).
  The signing key is the identity of the server: it is part of what a backup must hold.
- A closed home server: nobody can register from a client, guests are off, link previews are off, and federation
  (talking to other Matrix servers) is off unless `MATRIX_FEDERATION=true`.

## Setup

Part of the main k3s setup, off by default: set `MATRIX=enabled` in `../config.env` (`IRC=none` to have only Matrix).
Needs Sealed Secrets, cert-manager, PostgreSQL and Traefik; `./setup.sh` checks for them and names the script to
run when one is missing.

1. Optional: `cp config.env.example config.env` and set `MATRIX_HOST`, `MATRIX_ACCOUNTS` (the family's account
   names) and other settings. Without it there is one account: the administrator, named after the user running
   the script, and the host is `matrix.<node ip>.nip.io`.
2. `./setup.sh` (idempotent). It generates the passwords, creates missing accounts, creates the rooms in
   `MATRIX_ROOMS` and prints how to connect.
3. Passwords: `secrets.env` (gitignored), copied to `~/.config/gucef-k3s/matrix-secrets.env`. Account `<name>`
   logs in with `MATRIX_PASSWORD_<name>`; generated ones are three words and a number (`maple-tiger-river-42`).

To add a person: add the name to `MATRIX_ACCOUNTS` and run `./setup.sh`. An existing account keeps its password.

- `./setup.sh --new-password <name>`: generates a new password for the account and prints it.
- `./setup.sh --reset-password <name>`: sets the password to the value in `secrets.env`.
- Anyone can change their own password in Element: Settings, Account.

## The server name is permanent

`MATRIX_SERVER_NAME` (default `MATRIX_HOST`) is the part after the colon of every account and room
(`@alice:<name>`, `#family:<name>`). It cannot change once the server has run: `setup.sh` remembers it (ConfigMap
`matrix-identity`) and refuses a different value. The default host `matrix.<node ip>.nip.io` works without any DNS
setup, but ties the name to the address of the node; for something that lasts, point a DNS name of your own at the
node and set `MATRIX_HOST` **before the first run**. Starting over: `./uninstall.sh --wipe-data`.

## Certificate

- Default: self-signed by cert-manager (Issuer `matrix-selfsigned`, 10 years). Browsers ask once to accept it.
  Element on Android, Element X and iOS apps need it installed as trusted on the device, or they refuse to connect.
  `setup.sh` prints the SHA-256 fingerprint. Element fetches pictures and files with a service worker, which browsers
  do not run for such a certificate, so Synapse then serves media without a login (to whoever knows the address of a
  file). With `MATRIX_TLS_ISSUER` media needs a login.
- `MATRIX_TLS_ISSUER=<name>`: a cert-manager ClusterIssuer that can issue for `MATRIX_HOST`, for example a Let's
  Encrypt one. This is the way to phones that just work, and it needs a DNS name that the issuer can validate.

Traefik does not redirect port 80 to 443; use `https://` addresses.

## Rooms and rights

Rooms in `MATRIX_ROOMS` (default `family`, alias `#family:<server name>`) are created by the account `steward` and
listed in the room directory of this server. Because the server only has the accounts of the family, everyone can
find and join them. The administrator (`MATRIX_ADMIN_ACCOUNT`) is invited with power level 100 (moderator and
settings). The administrator is also a server admin (users, rooms and media, through the admin API).

The account `steward` is a server admin that only `setup.sh` uses, with `MATRIX_STEWARD_PASSWORD` of `secrets.env`.
Existing rooms are left as they are.

## Bots and voice

`gucefChatHub` (`tools/gucefChatHub`, Deployment `chat-hub`) puts the language models on the server as bots, each with an
account of its own. It is the program of the IRC server (`../irc`) with the Matrix backend: same bots, same settings
(`MATRIX_BOT_*` as `IRC_BOT_*`), same commands (`!help`, `!reset`, `!model`, `!usage`).

- A bot has a room of its own (`#claude:<server name>`, it answers everything there) and joins the shared rooms
  (`MATRIX_BOT_ROOMS`, default `MATRIX_ROOMS`), where it answers what mentions it: `claude: ...`, `@claude ...` or a
  Matrix mention. Invite a bot to a chat of two and it accepts: everything you say there is answered.
- A bot runs when its model can be reached: `qwen` needs `../llm`, the others the API key in `secrets.env`
  (`MATRIX_ANTHROPIC_API_KEY`, `MATRIX_OPENAI_API_KEY`, `MATRIX_GEMINI_API_KEY`, `MATRIX_XAI_API_KEY`).
- The accounts of the bots are exempt from the rate limits of the server. They are not "people": they are not in `MATRIX_ACCOUNTS`.
- **Voice messages**: record one in Element (hold the microphone button) in the room of a bot or in a chat with it.
  The hub gets the recording from the server, the speech to text service (`../stt`) turns it into text, and the bot
  answers as if it had been typed, after saying what it heard (`I heard: ...`), so a misheard word is easy to see.
  `./setup.sh` installs `../stt` with the whole setup (`STT=auto` in `../config.env`) and gives the hub its address.
  Voice messages in a shared room are not for the bots: there is no name in a recording to address.
- **Encrypted rooms cannot be read** by the bots: they have no encryption keys. Rooms made by this setup are not
  encrypted, and `MATRIX_DEFAULT_ENCRYPTION=off` (default) keeps the server from making encrypted rooms of new
  chats. A bot in an encrypted chat says so once. Encrypt what is only for people.
- The image of the hub comes from the image registry of the cluster (`../registry`). Without the registry
  `../irc/hub/build-image.sh` makes it on the node the hub runs on and imports it (run `./setup.sh` on that node); a hub that the CI deployed from the registry keeps its image.

### Calling a bot

Call a bot from Element in a private chat with it (the phone or the call button of the chat). The hub answers the call
itself (WebRTC, `CWebRtcEndpoint` of `gucefWEB`), cuts what you say out of the audio, has the speech to text service turn
it into text and posts what it heard and the answer in the chat.

A bot with a voice answers aloud when the speech synthesis service (`../tts`) is installed: **jarvis** is the voice
assistant of the voice page (`../voice`), with the same voice (`VOICE_VOICE` in `../voice/config.env`), languages and
prompt (`../chathub/voice-defaults.sh`). It
greets you when the call connects and speaks its answer while the model writes it. Speaking over it pauses it, and what
you say then is the next question; `!stop` in the chat also stops it. The call and the private chat are one
conversation, and the bot remembers of a spoken answer what you heard of it. Give another bot a voice with
`MATRIX_BOT_<NAME>_VOICE`; without a voice or without `../tts` a bot answers calls in text.

- `MATRIX_TTS=auto` (default) lets bots speak when `../tts` is there; `enabled` insists on it, `none` turns speaking off.
- `MATRIX_TTS_ENGINES=auto` (default) is the speech service of the cluster with its ZONOS and Piper voices. `openai`
  uses the voices of OpenAI, which sends what the bots say there; it needs `MATRIX_OPENAI_API_KEY` in `secrets.env`.
  `"cluster openai"` offers both.
- Jarvis changes voice when asked ("use Imogen's voice"), or with `!voices` and `!voice NAME` in the chat; `!voice default`
  goes back. The choice holds per chat until the hub restarts. `MATRIX_BOT_<NAME>_SWITCH_VOICE=true` lets another bot
  do the same.
- `./setup.sh` prints the voices of the speech service and warns when the voice of a bot is not one of them.
- Speech to text uses the model of `../stt/config.env`, else the one `../stt` picks for the device it runs on
  (large-v3-turbo on a GPU, small on a CPU); `MATRIX_STT_MODEL` overrides.
- `MATRIX_CALLS=auto` (default) turns calls on when the speech to text service is there; `enabled` insists on it, `none` turns them off.
- The media comes in on one UDP port of the node: `MATRIX_CALLS_PORT` (default 30510, a hostPort of the hub). The phone
  has to reach `MATRIX_CALLS_ADDRESS` (default the address of the node) on that port: on the home network, or over a VPN.
  Open the port in the firewall of the node (`sudo ufw allow 30510/udp` when ufw is on). There is no relay (TURN): a phone on
  mobile data without a VPN cannot reach it.
- Element only starts a call in a secure context: use `https://` with a certificate the phone trusts (`MATRIX_TLS_ISSUER`).
- `./setup.sh` gives every account a chat of two with each bot that has a voice, named `Call <Bot>`: open it and press the
  voice call button. A chat that exists is kept.
- When ufw is on and has no rule for `MATRIX_CALLS_PORT` (UDP), `./setup.sh` adds it on the node of the hub with sudo.
- Only calls of two (a private chat with one bot) are taken: the call the app sends as a Matrix call event (`m.call.invite`),
  which is what Element Web makes in a chat of two. An app that places its calls through Element Call (MatrixRTC, a LiveKit
  server) does not send those events: the hub does not take those calls. With `../livekit` installed, the call bridge
  of that folder answers them instead (next section).
- The audio is Opus; the hub needs OpenSSL 3 (the image has it) for the DTLS-SRTP of WebRTC.

### Calling a bot from Element X (Element Call, MatrixRTC)

Element X, and Element Web where it uses Element Call, place calls as MatrixRTC sessions on a LiveKit server (an SFU)
instead of the `m.call.invite` events above. `../livekit/setup.sh` installs that backend (LiveKit, `lk-jwt-service`, and
a bridge that lets a bot of the hub answer such a call); see `../livekit/README.md`. This folder takes part as follows:

- `MATRIX_LIVEKIT=auto` (default): when `../livekit/setup.sh` has been run, `./setup.sh` adds to `homeserver.yaml` the
  settings Element Call needs, and puts the application service registration of `lk-jwt-service` (`livekit-appservice.yaml`)
  into the Secret `synapse-config`. `enabled` also warns when LiveKit is not installed; `none` never adds them. Without
  LiveKit nothing of this is in the configuration, and `../livekit/uninstall.sh` takes it out again.
- What it adds: `matrix_rtc.transports` (the SFU address and the address of `lk-jwt-service`), the experimental flags
  `msc4143_enabled`, `msc4075_enabled`, `msc4354_enabled` (sticky events), `msc4502_enabled` and `msc4512_enabled` (the
  application service of `lk-jwt-service`), `max_event_delay_duration` and `rc_delayed_event_mgmt` (delayed events: a
  member that disappears leaves the call by itself), `app_service_config_files`, and `org.matrix.msc4143.rtc_foci` in
  `/.well-known/matrix/client` (served by Synapse on the existing `/.well-known/matrix` path of the ingress).
- The audio socket of the hub (`MATRIX_HUB_AUDIO=auto|enabled|none`, default `auto`: when LiveKit is installed). It renders
  `audioCalls` into `hub.json` (`MATRIX_HUB_AUDIO_PORT`, default 30511, TCP, 30000 or higher; `tokenFile`
  `/etc/gucef-chat-hub-audio/token`, `tokenFileMode` `mounted-secret`), creates the Secret `matrix-hub-audio` (mounted in the
  hub as a file), the ClusterIP Service `chat-hub-audio` and the NetworkPolicy `chat-hub`, which admits that port only from the
  `livekit` namespace (and the UDP port of calls from anywhere, as without a policy). The token `MATRIX_HUB_AUDIO_TOKEN` is
  generated once into `secrets.env` by `create-sealed-secret.sh` and kept on later runs; `../livekit/setup.sh` reads the same
  value for the bridge, which uses this socket unless `LIVEKIT_BRIDGE_HUB_URL` says otherwise. With `none`, or without
  LiveKit under `auto`, the next `./setup.sh` removes the block, the Secret, the Service and the policy; the token stays in
  `secrets.env`. The hub image carries `libcodecspluginSTBRUMMEHASH.so` (`../irc/hub/build-image.sh`).
- Needs Synapse 1.166 or newer (the pinned image is).
- The call chats `Call <Bot>` are unencrypted rooms, as the hub needs: Element Call then sends the media without the
  extra end-to-end encryption of MatrixRTC, which the bridge cannot do.

## Speaker verification

`MATRIX_SPEAKER=auto|enabled|none` (default `auto`: when the voiceprint service `../voiceprint` is installed) makes the
hub check that a spoken request is by the enrolled person; the tool sources with `needsVoice` are offered only after such a
pass (`tools/gucefChatHub/README.md`, "Speaker verification"; the claims and limits are in `../voiceprint/README.md`).
`./setup.sh`:

- copies the token of the service (Secret `voiceprint-token` of the namespace `voiceprint`) into a Secret of the same name in
  this namespace, on every run, so a rotated token follows;
- generates the key of the sealed store of voiceprints once, as `MATRIX_SPEAKER_KEY` (64 hexadecimal characters) in the
  gitignored `secrets.env`, and puts it into the Secret `voiceprint-key`. It is never generated again while the value
  exists. **Back up `secrets.env`** (a copy is also kept next to the sealed secret copy that `create-sealed-secret.sh`
  reports): a lost or replaced key makes every voiceprint unreadable and everybody enrols again. The key is kept apart from
  the data on purpose, so the volume and its backups do not hold it;
- mounts both Secrets in the hub (`/secrets/voiceprint-token/token`, `/secrets/voiceprint-key/key`) and renders the
  `speaker` section of `hub.json` (service address, `storeDir` `/var/lib/gucef-chat-hub/voiceprints` on the volume
  `chat-hub-data`). The hub image carries `libspeechpluginVOICEPRINT.so` and `libcodecspluginMONOCYPHER.so`
  (`../irc/hub/build-image.sh`);
- needs the voiceprint service to admit this namespace (its default `VOICEPRINT_ALLOW_NAMESPACES=matrix`, a NetworkPolicy on
  its side; the hub has no egress policy) and warns when it does not. With `enabled` and no service there is a warning and
  no `speaker` section.

With `none`, or without the service under `auto`, the next `./setup.sh` removes the section and the two Secrets from this
namespace. `MATRIX_SPEAKER_KEY` in `secrets.env` and the sealed voiceprints on the volume stay, so switching on again needs
no new enrolment. `./uninstall.sh` removes the Secrets and keeps the volume; `--wipe-data` deletes the volume with the
voiceprints.

Enrolment is done by whoever has `kubectl` access, not from a chat. Open a window for an account (the name without server:
`alice` for `@alice:server`); the first call of that account during the window enrols, the bot asks six sentences:

```bash
kubectl -n matrix exec deploy/chat-hub -- /opt/gucef-irc-hub/bin/gucefChatHub \
  --config /etc/gucef-chat-hub/hub.json --admin voice-enrol-open alice --minutes 10
```

Other commands: `voice-enrol-close ACCOUNT`, `voice-enrol-wav ACCOUNT FILE.wav...`, `voice-forget ACCOUNT`, `voice-list`,
`voice-status ACCOUNT`, `voice-score ACCOUNT FILE.wav...`; give each the same `--config /etc/gucef-chat-hub/hub.json`, so the
admin run uses the `speaker` section, the sealed store and the key of the running hub.

## Asking a bot about the CI

Set `MATRIX_CI_USERS` in `config.env` to the accounts that may ask, and run `./setup.sh`. The first run installs the
read-only CI server on this machine (`../ci/mcp`, service `gucef-ci-readonly`; it asks for sudo) and gives the hub its
address and token. Then, in a private chat with Jarvis or in a call: "did the last build pass?", "why did it fail?".

The bot can look at runs, reports, logs and what is deployed. It cannot start, stop or deploy anything. Other accounts get
the same bot without these tools.

## Asking a bot something from the internet

Set `MATRIX_WEB_USERS` in `config.env` to the accounts that may ask, and run `./setup.sh`. It installs the search service
(`../websearch`: SearXNG and an MCP server with the tools `web_search` and `web_read`, in namespace `websearch`) and gives
the hub its address and token. Building the image needs docker; importing it into k3s asks for sudo when the image is
new. Then, in a private chat with Jarvis or in a call: "what is the weather in Utrecht tomorrow?".

How web content is kept apart, since anyone can write a web page:

- Jarvis has one tool, `web_lookup`. It asks a second agent, the web specialist, which has only `web_search` and
  `web_read` and sees only the question, not the conversation.
- After an answer from the internet, Jarvis cannot use its other tools (the CI) for the rest of that message. Ask in a
  new message.
- Pages are only read from the public internet: loopback, private, link-local, cluster and node addresses are refused,
  also behind a name or a redirect, and a NetworkPolicy refuses them as well. Size and time of a page are bounded.
- A page can still be wrong, or written to steer what the bot says. What is looked up goes to public search engines and
  web sites.

With `MATRIX_WEB_USERS` empty no bot looks things up; `../websearch/uninstall.sh` removes the service.

## Having a bot operate the devices of the home

Set `MATRIX_DEVICE_USERS` in `config.env` to the accounts that may, and run `./setup.sh`. It installs the device tools
(`../devicecontrol`: an MCP server with the tools `devices_list`, `device_get` and `device_command`, in namespace
`devicecontrol`) for the Home Assistant of `../homeassistant`, found by itself with the token file that script wrote;
`../devicecontrol/config.env` can name another one. Building the image needs docker; importing it into k3s asks for
sudo when the image is new. Then, in a private chat with Jarvis or in a call: "turn on the kitchen light", "pause the
music in the living room", "is the front door open?".

- Only the accounts of `MATRIX_DEVICE_USERS`, verified by the chat server, get the tools; others see none of them.
  In shared rooms only with `MATRIX_DEVICE_ROOMS=true`.
- Lights, switches and media players are operated without asking first (`DEVICES_COMMAND_TYPES` of
  `../devicecontrol/config.env`); sensors and other devices can only be looked at. Jarvis says a command is done only
  when Home Assistant shows it is.
- Jarvis has these tools itself, not through a specialist: a spoken command then takes one model call less.
- Nothing read from the web can operate a device: after a web lookup the device tools are refused for the rest of that
  message, and answers that came from the web are left out of what the model sees of the conversation while it has
  the device tools. A question about such an answer makes the bot look it up again.

With `MATRIX_DEVICE_USERS` empty no bot has device tools; `../devicecontrol/uninstall.sh` removes the service.

## Having a bot make a picture

Every account may by default (`MATRIX_IMAGE_USERS=*`); set it in `config.env` to a list of accounts to narrow that, or to empty for none, and run `./setup.sh`. It installs the picture tool
(`../imagegen`: sd-server of stable-diffusion.cpp and an MCP server with the tool `image_generate`, in namespace
`imagegen`) on the media GPU, next to speech to text and the voice, in the video memory they leave free. The first run
builds sd-server (10 to 20 minutes) and fetches the model files (12 to 30 GB); importing the images into k3s asks for
sudo when they are new. Then, in a private chat with Jarvis or in a call: "make a picture of a fox reading a book under
a mushroom". The picture appears in the chat after the answer; for a call in the private chat with the bot. One takes
half a minute to a minute.

- Only the accounts of `MATRIX_IMAGE_USERS` get the tool, in shared rooms too unless `MATRIX_IMAGE_ROOMS=false`.
- The bot can post pictures only in rooms without end-to-end encryption (the bots do not read encrypted rooms either).
- After a web lookup the tool is refused for the rest of that message, so a web page cannot make the bot post pictures.
- The model is set in `../imagegen/config.env`; `../imagegen/RESULTS.md` compares the ones measured.

### The picture bot

`MATRIX_IMAGEBOT` (default `ImageGenerator`, empty for none) adds a bot without a language model: the text an account of
`MATRIX_IMAGE_USERS` sends it is the prompt of the picture tool as it is, and the picture comes back in the chat with
its seed. Its account is the name in lower case (`@imagegenerator:<server name>`); `./create-sealed-secret.sh` makes its
password and `./setup.sh` the account, its room and the hub entry (`"kind": "image"`, `"tools": "images"`). It is only
there when the picture tool is installed.

- In a private chat every message is a prompt. In a room it reacts only to a message that starts with its name or
  mentions it; everything else said in the room is ignored.
- `again` or `variation`, alone or with a new description, makes a picture with the seed of the previous one (alone:
  also the previous description). `change: TEXT` adds TEXT to the previous description, with the same seed. Anything
  else is a new picture with a new seed. `!help` shows this.
- One picture at a time per chat; up to 4 more wait their turn, beyond that it says it is busy.
- It takes no calls, and nothing it is sent goes to a language model.

With `MATRIX_IMAGE_USERS` set empty no bot makes pictures; `../imagegen/uninstall.sh` removes the service and its model
files.

## Having a bot look into the asset store

Set `MATRIX_ASSET_USERS` in `config.env` to the accounts that may, and run `./setup.sh`. It installs the asset tools
(`../assettools`: `AssetToolsMcp` as a paired device of the asset store service of `../assetstore`, in namespace
`assettools`) and pairs them by itself: it opens a pairing window on the store for one device and hands the code to the
pod. Building the image needs docker; importing it into k3s asks for sudo when the image is new. Then, in a private chat
with Jarvis or in a call: "which dragon models do I have?", "what is in the medieval pack, and may I use it in a
game?", "show me the sword".

- Only the accounts of `MATRIX_ASSET_USERS` get the tool, in shared rooms only with `MATRIX_ASSET_ROOMS=true`.
- Jarvis asks an asset specialist (`asset_lookup`), the only one with the tools `store_search`, `store_asset`,
  `store_pack` and `render_sheet`; a question about assets takes one model call more.
- Read only, on the side of the server: the exposure file of the asset tools opens no tool that adds, changes, moves or
  deletes, and the hub does not ask for any.
- Titles and descriptions of packs are written by their sellers: after an asset lookup no device is switched and no
  task started for the rest of that message, and the answer is left out of what a later request with such tools sees.
- A picture is a contact sheet the store renders; the store needs its renderer (the workbench) for that, otherwise
  Jarvis says that it could not make one. Packs whose licence withholds their content give no picture.

With `MATRIX_ASSET_USERS` empty no bot looks into the assets; `../assettools/uninstall.sh` removes the service.

## Having a bot do a longer job

Jarvis can hand a job that takes minutes to an agent: "look into why the parser fails on empty files", "write a test
for the date parser". It starts the job, says so at once, and posts the result in the private chat when it is done; in
a call it also says that it is done. "What are my tasks?" and "cancel T3" work too. The agent is TrueForge in the
sandbox of the LLM gateway (`../llm/mcp`), with the profile `chat-tasks`.

1. On the gateway machine, in `../llm/mcp/config.env`, map source names to repositories there:
   `MCP_TASK_SOURCES="gucef=/absolute/path/to/repository"`, then `sudo ../llm/mcp/install.sh`.
2. Here, in `config.env`: `MATRIX_TASK_USERS` (the accounts that may), `MATRIX_TASK_SOURCES` (names of step 1), and
   run `./setup.sh`. It declares the profile; the gateway provisions its token within a few minutes (the timer of
   `gucef-mcp-cluster`). Until it has, `setup.sh` warns and the bots start no tasks: run it again afterwards.

- Only the accounts of `MATRIX_TASK_USERS`, verified by the chat server, in private chats and calls; never in shared
  rooms. One task at a time per person; only that person sees and cancels it.
- The agent gets copies of the committed files of the repositories, no network, no shell and no credentials. It cannot
  commit, push, build or read anything else. What it changes is kept as a patch on the gateway machine
  (`/var/lib/gucef-mcp/logs/commands/agent-reviews/`) and applied nowhere; the message names the patch.
- What the agent reports is shown as its own words. The bot does not act on it: the report is not shown to the model
  while it can start tasks or operate devices, and after a web lookup no task can be started in that message.
- The agent of a task has no web tools.

With `MATRIX_TASK_USERS` empty no bot starts tasks, and `setup.sh` removes the profile.

## Further tool sources

`MATRIX_EXTRA_TOOL_SOURCES` in `config.env` adds MCP servers as tool sources of the bots without their address or token
standing in a manifest, the configuration of the hub or the repository. It is a JSON list; each entry names the source,
the Secret (`namespace/name`) that describes it, who may use it and which bots have it (default `jarvis`):

```
MATRIX_EXTRA_TOOL_SOURCES='[ { "name": "desk", "secret": "example-ns/example-mcp-hub", "users": "alice", "rooms": false, "bots": "jarvis" } ]'
```

The Secret holds `token`, `source.json` (`url`, and optionally `tools`, `timeoutSecs`, `maxResponseMiB`, `untrusted`,
`allowPlainHttp` and the flags below) and optionally `ca.crt`. `setup.sh` (`extra_tool_sources.py`) reads it and puts
the address and the token into the Secret `matrix-hub-tools`, which the hub mounts; the configuration of the hub names
the files only (`urlFile`, `tokenFile`). The users and rooms come from the entry, not from the Secret: the owner of the
hub decides who may use a source. A source that allows changes is refused. The serving namespace must admit this
namespace in its network policy. Rotation: update the Secret and run `./setup.sh` again.

Flags of a source (`tools/gucefChatHub/README.md` describes them exactly):

- `localModelOnly`: the tools, and so their results, go only to a bot whose model runs on this machine or network
  (an `anthropic` or `openai` vendor never counts as local); a bot with a cloud model is not offered them.
- `privateResults`: the answer of a request that used the source is posted to the person, but not kept in the
  conversation or the saved history (it is replaced by a fixed text), not written to the chat as call transcript
  and its pictures are not shown. Private chats and calls only: `extra_tool_sources.py` refuses an entry with
  `"rooms": true` for such a source.
- `needsVoice`: offered only for a call utterance or voice message whose own speaker check passed, never for typed text.
  Set it in the `source.json` of the Secret of the source (`"needsVoice": true`; `extra_tool_sources.py` checks that it is
  a boolean and copies it into the entry of the hub). Without speaker verification (next section) the source is never
  offered; `setup.sh` warns about that. Per bot, a source is given to the bots of the `bots` list of its entry, so a
  source for one bot is its own entry.

## What the bots remember

The hub keeps the text of each conversation on the volume `chat-hub-data`, so a restart or an update does not make a bot
forget. `!reset` in a chat removes what is kept of it.

### Wiping everything of an account

`!wipe` (or `!forgetme`), written to a bot in a private chat, removes the data of the account that writes it, at once
and without a question: in a room the bot answers that it does this only in a private chat. It removes

- what the hub keeps of the account: its conversations and their saved copies, its turns in shared rooms, waiting
  questions, the picture bot's last prompt and the account's delegated tasks;
- with `MATRIX_WIPE=true` (default) also on this server: the messages of the account in every room it is in (redacted
  as the account, with the admin API), its uploads, the answers and pictures the bots posted for it and, last, the
  private chats of the account with the bots.

The bot then says what was removed, with counts, and what could not be removed and why. The voiceprint stays:
`!wipe voiceprint` asks for `!wipe voiceprint confirm <code>` with a random code, within two minutes, and only then
removes it. One wipe per account runs at a time; repeating `!wipe` is safe.

The server part runs with the administrator `MATRIX_WIPE_ADMIN` (default `hub-admin`) that `setup.sh` creates, with
the password `MATRIX_WIPE_ADMIN_PASSWORD` from `secrets.env` (made by `create-sealed-secret.sh`). The hub logs in with
it when it starts and keeps the token in memory only. It never wipes server administrators or bot accounts. The admin
API (`/_synapse/admin`) is not routed by the ingress: the hub reaches Synapse inside the cluster.
`redaction_retention_period: 0` in the Synapse settings makes Synapse clear the content of redacted messages from the
database at its next clean-up, within minutes. What other servers received of a room shared with them stays
there.

### Volatile mode: nothing kept on disk by the hub

`!volatile on`, written to a bot in a private chat, puts the account in volatile mode (`MATRIX_VOLATILE=true`, the
default; `MATRIX_VOLATILE_IDLE_MINUTES`, default 30, `0` for never). While it is on the hub keeps nothing of the account
on its disk: conversations, background tasks and the ids of the messages to remove live in memory. `!volatile off`, the
idle time without a message of the account and the shutdown of the hub end the mode: the bots forget the account and,
with `MATRIX_WIPE=true`, the messages of the account and the answers and pictures of the bots for it are redacted on this
server (same administrator as `!wipe`), with a report of the counts. The reply to `!volatile on` warns that the
Synapse database, its write-ahead logs, backups and the media store may keep remnants of redacted content, and that
federated copies and the client history are not covered. A restart of the hub ends the mode without redacting; `!wipe`
removes what was said before.

## Not included

- Group calls and screen sharing need a LiveKit server (Element Call / MatrixRTC): `../livekit`. Calls between two people work without
  it when the devices can reach each other; across networks they need a TURN server. Calls with a bot are described above.
- Bridges (for example to the IRC server).
- Push notifications reach phones through the push gateway of the app vendor; Synapse sends them to it without
  the message text.

## Remove

`./uninstall.sh` removes the servers and keeps the data (PVC, database, Secret, server name).
`./uninstall.sh --wipe-data` also deletes accounts, rooms, messages and media after a confirmation.
