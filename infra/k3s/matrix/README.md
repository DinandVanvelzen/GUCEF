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
  `setup.sh` prints the SHA-256 fingerprint.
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
assistant of the voice page (`../voice`), with the same voice, languages and prompt (`../chathub/voice-defaults.sh`). It
greets you when the call connects and speaks its answer while the model writes it. Speaking over it pauses it, and what
you say then is the next question; `!stop` in the chat also stops it. The call and the private chat are one
conversation, and the bot remembers of a spoken answer what you heard of it. Give another bot a voice with
`MATRIX_BOT_<NAME>_VOICE`; without a voice or without `../tts` a bot answers calls in text.

- `MATRIX_TTS=auto` (default) lets bots speak when `../tts` is there; `enabled` insists on it, `none` turns speaking off.
- `MATRIX_CALLS=auto` (default) turns calls on when the speech to text service is there; `enabled` insists on it, `none` turns them off.
- The media comes in on one UDP port of the node: `MATRIX_CALLS_PORT` (default 30510, a hostPort of the hub). The phone
  has to reach `MATRIX_CALLS_ADDRESS` (default the address of the node) on that port: on the home network, or over a VPN.
  Open the port in the firewall of the node (`sudo ufw allow 30510/udp` when ufw is on). There is no relay (TURN): a phone on
  mobile data without a VPN cannot reach it.
- Element only starts a call in a secure context: use `https://` with a certificate the phone trusts (`MATRIX_TLS_ISSUER`).
- Only calls of two (a private chat with one bot) are taken: the call the app sends as a Matrix call event (`m.call.invite`),
  which is what Element Web makes in a chat of two. An app that places its calls through Element Call (MatrixRTC, a LiveKit
  server) does not send those events and cannot call a bot yet. Try it with Element Web first; whether the Android app
  of the family uses the first or the second kind decides whether calling from the phone works.
- The audio is Opus; the hub needs OpenSSL 3 (the image has it) for the DTLS-SRTP of WebRTC.

## Not included

- Group calls and screen sharing need a LiveKit server (Element Call / MatrixRTC). Calls between two people work without
  it when the devices can reach each other; across networks they need a TURN server. Calls with a bot are described above.
- Bridges (for example to the IRC server).
- Push notifications reach phones through the push gateway of the app vendor; Synapse sends them to it without
  the message text.

## Remove

`./uninstall.sh` removes the servers and keeps the data (PVC, database, Secret, server name).
`./uninstall.sh --wipe-data` also deletes accounts, rooms, messages and media after a confirmation.
