# Home Assistant

[Home Assistant](https://www.home-assistant.io) for home automation, installed in the cluster. Optional.

- Namespace `homeassistant`, Deployment `homeassistant`, one instance.
- Web page and API on `http://<node>:38123` (`HA_PORT`). Plain http, for the local network: do not forward the port
  on the router.
- Configuration, accounts, devices and history: PVC `homeassistant-config-pvc` (`HA_PVC_SIZE`, default 10Gi).
- It runs on the network of its node (`hostNetwork`), so it finds devices on the local network (mDNS, SSDP, DHCP).

## Setup

    ./setup.sh

All settings have a default; to change one, `cp config.env.example config.env` first. As part of the main k3s setup:
`HOMEASSISTANT=enabled` in `../config.env`.

The script installs Home Assistant and does its first start:

- the onboarding, with the time zone and country of the machine;
- the owner account, named after the user running the script (`HA_OWNER`), with a generated password in
  `secrets.env` (gitignored, copied to `~/.config/gucef-k3s/homeassistant-secrets.env`);
- a long-lived access token named `gucef-backend`, valid for ten years, in
  `~/.config/gucef-k3s/homeassistant.token` (`HA_TOKEN_FILE`), readable by its owner only.

Running it again changes nothing that is already right. A changed setting is applied, which restarts Home Assistant.
A token file that is missing or not accepted gets a new token. After changing the password in Home Assistant,
put the new one in `secrets.env` as `HA_OWNER_PASSWORD`; the existing token keeps working either way.

`sudo` is asked for only when the firewall of the node lacks the rules for Home Assistant.

## API clients

| Setting    | Value                                                                              |
|------------|------------------------------------------------------------------------------------|
| Address    | `ws://<node>:38123/api/websocket`                                                  |
| in cluster | `ws://homeassistant.homeassistant.svc.cluster.local:38123/api/websocket`           |
| Token file | `~/.config/gucef-k3s/homeassistant.token`: one line, the token                     |

The token has the rights of the owner account. To revoke it: your profile in Home Assistant, Security, Long-lived
access tokens. The next `./setup.sh` makes a new one.

## Network

| Port             | What for                                      |
|------------------|-----------------------------------------------|
| 38123/tcp        | web page and API                              |
| 5353/udp         | mDNS discovery (the number is fixed by mDNS)  |
| 1900/udp         | SSDP/UPnP discovery (fixed by SSDP)           |

The firewall (ufw or firewalld) is opened for these to the local networks, with
`../host-node/open_firewall_ports.sh homeassistant`. Integrations that are added later may listen on ports of their
own (HomeKit Bridge for example); open those when they need to be reached.

Discovery works on the network the node is on. In a cluster with more than one node, Home Assistant stays on the
node it was installed on; `HA_NODE` picks another one, which also changes its address.

## Configuration files

`/config/configuration.yaml` is made on the first start and is yours after that. It includes `packages/`, where
`setup.sh` writes the files `gucef_*.yaml` from `config.env`. The port is `HA_PORT`: a port changed in Home
Assistant (Settings, System, Network) is set back when it restarts.

`configuration.yaml` lists the integrations of `default_config:` except go2rtc, which listens on port 18555 on the
whole network. Add `go2rtc:` for WebRTC camera streams.

Edit a file with:

    kubectl -n homeassistant exec -it deploy/homeassistant -c homeassistant -- vi /config/configuration.yaml
    kubectl -n homeassistant rollout restart deployment/homeassistant

## Russound amplifier

Home Assistant controls Russound multi-zone amplifiers (CAS44, CAA66, CAM6.6, CAV6.6) with the
[russound_rnet](https://www.home-assistant.io/integrations/russound_rnet/) integration: power, volume, mute and
source of every zone. The amplifier has RS-232 only and the integration speaks TCP only, so a machine next to the
amplifier passes the serial port on to the network. A Raspberry Pi with a USB serial adapter will do.

### 1. The Raspberry Pi

Connect the USB serial adapter to the Pi and to the RS-232 port of the amplifier. Copy `russound-pi.sh` to the Pi
and run it there; this does both from this directory:

    scp russound-pi.sh pi@<pi>: && ssh -t pi@<pi> bash russound-pi.sh

It installs [ser2net](https://github.com/cminyard/ser2net), serves the serial adapter on TCP port 30600 at 19200
baud 8N1, starts it at boot, asks the amplifier for the state of zone 1 and says whether it answered. Without an
answer, try the other kind of cable (straight through or null modem; the integration's documentation names a null
modem cable for the CAA66). With more than one serial adapter on the Pi: `--device /dev/serial/by-id/...`.

The port has no password: whoever can reach it controls the amplifier. Give the Pi a fixed address on the router.

### 2. Home Assistant

In `config.env`, with the address the script printed:

    HA_RUSSOUND_HOST="192.168.1.10"
    HA_RUSSOUND_PORT="30600"
    HA_RUSSOUND_ZONES="Kitchen,Living Room,Dining Room,,Bedroom,Garden"
    HA_RUSSOUND_SOURCES="Tuner,Streamer,TV"

Then `./setup.sh`. Each named zone becomes a media player (`media_player.kitchen`, ...).

- Zones are named in the order of their numbers on the amplifier; an empty entry leaves that zone out. Zones 7 to 12
  are those of a second controller connected through the RNET link ports.
- Sources are named in the order of the source inputs.
- Without `HA_RUSSOUND_HOST` nothing of this is configured, and removing it takes the amplifier out again.

## Upgrading

`setup.sh` runs the image version it names (`HA_IMAGE_DEFAULT` in `lib.sh`, or `HA_IMAGE` in `config.env`): change it
and run `./setup.sh`. Make a backup first (Settings, System, Backups): Home Assistant migrates its database and does
not support going back.

## Removing

    ./uninstall.sh                 # removes it, keeps the data
    ./uninstall.sh --wipe-data     # removes the data too
