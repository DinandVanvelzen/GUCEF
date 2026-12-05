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
- The image of the hub is made by `../irc/hub/build-image.sh` on the node the hub runs on and imported into its
  containerd (run `./setup.sh` on that node); a hub that the CI deployed from the registry keeps its image.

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
  server) does not send those events and cannot call a bot yet. Try it with Element Web first; whether the Android app
  of the family uses the first or the second kind decides whether calling from the phone works.
- The audio is Opus; the hub needs OpenSSL 3 (the image has it) for the DTLS-SRTP of WebRTC.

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

Set `MATRIX_IMAGE_USERS` in `config.env` to the accounts that may, and run `./setup.sh`. It installs the picture tool
(`../imagegen`: sd-server of stable-diffusion.cpp and an MCP server with the tool `image_generate`, in namespace
`imagegen`) on the media GPU, next to speech to text and the voice, in the video memory they leave free. The first run
builds sd-server (10 to 20 minutes) and fetches the model files (12 to 30 GB); importing the images into k3s asks for
sudo when they are new. Then, in a private chat with Jarvis or in a call: "make a picture of a fox reading a book under
a mushroom". The picture appears in the chat after the answer; for a call in the private chat with the bot. One takes
half a minute to a minute.

- Only the accounts of `MATRIX_IMAGE_USERS` get the tool, in shared rooms only with `MATRIX_IMAGE_ROOMS=true`.
- The bot can post pictures only in rooms without end-to-end encryption (the bots do not read encrypted rooms either).
- After a web lookup the tool is refused for the rest of that message, so a web page cannot make the bot post pictures.
- The model is set in `../imagegen/config.env`; `../imagegen/RESULTS.md` compares the ones measured.

With `MATRIX_IMAGE_USERS` empty no bot makes pictures; `../imagegen/uninstall.sh` removes the service and its model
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
- Research with web tools is not part of it yet.

With `MATRIX_TASK_USERS` empty no bot starts tasks, and `setup.sh` removes the profile.

## What the bots remember

The hub keeps the text of each conversation on the volume `chat-hub-data`, so a restart or an update does not make a bot
forget. `!reset` in a chat removes what is kept of it.

## Not included

- Group calls and screen sharing need a LiveKit server (Element Call / MatrixRTC). Calls between two people work without
  it when the devices can reach each other; across networks they need a TURN server. Calls with a bot are described above.
- Bridges (for example to the IRC server).
- Push notifications reach phones through the push gateway of the app vendor; Synapse sends them to it without
  the message text.

## Remove

`./uninstall.sh` removes the servers and keeps the data (PVC, database, Secret, server name).
`./uninstall.sh --wipe-data` also deletes accounts, rooms, messages and media after a confirmation.
