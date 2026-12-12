# devicecontrolpluginRUSSOUND

Device control backend (type `russound`) for Russound multi-zone controllers with an RS-232 control port, such as the
CAM6.6, over the RNET serial protocol. Every zone is a device with a `media_player` capability; the zones are
sub-devices of their controller.

## What is needed

The controller has no network port for this protocol. The RS-232 control port (19200 baud, 8 data bits, no parity, 1
stop bit, no flow control) is to be reached through a serial-to-TCP bridge that passes the bytes through unchanged: a
small computer with a serial adapter running a ser2net-like service, or a serial device server. The backend takes two
facts from that setup:

* `host`: the host name or IPv4 address of the bridge
* `port`: the TCP port the bridge listens on for the serial port of the controller

Only one program at a time is to use the serial port of the controller.

## Settings

Settings of the backend (`backendType` `russound`, `settingsVersion` 1):

| Setting | Meaning | Default |
|---|---|---|
| `host` | host name or IPv4 address of the bridge | required |
| `port` | TCP port of the bridge | required |
| `controllers` | controllers chained on the RNET bus, 1 to 6 | 1 |
| `zonesPerController` | zones of a controller, 1 to 8 | 6 |
| `zoneNames` | comma separated zone names, controller 1 first | `Zone <n>` |
| `sourceNames` | comma separated source names in the order of the source numbers of the controller, 1 to 8 | `Source 1` to `Source 6` |
| `model` | model reported for the devices | `CAM6.6` |
| `reconnectMinMs`, `reconnectMaxMs` | back-off between connection attempts | 1000, 30000 |
| `connectTimeoutMs` | longest a connection attempt may take | 5000 |
| `pollIntervalMs` | how often every zone is asked for its state; 0 asks at connect only | 10000 |
| `responseTimeoutMs` | a connection whose controller answers nothing within this time is dropped and made again | 5000 |

Example, with placeholder values:

```xml
<DeviceBackend type="russound" name="amp" settingsVersion="1">
    <Settings host="rnet-bridge.example" port="4999" controllers="1" zonesPerController="6"
              zoneNames="Kitchen, Living Room, Bedroom" sourceNames="Streamer, Tuner, TV, Aux" />
</DeviceBackend>
```

## Behaviour

* A zone device appears when the controller has answered for it, with the id `<backend>:c<controller>z<zone>`, for
  example `amp:c1z2`; a zone the controller does not have never shows.
* The media player of a zone takes `turn_on`, `turn_off`, `volume_set`, `volume_mute` and `select_source`. The volume
  of RNET is 0 to 50 on the wire, shown here as 0 to 1.
* RNET has no mute state. Mute is volume 0; unmuting restores the volume from before the mute.
* Bass, treble, balance and loudness are read only attributes in the raw state of the media player.
* A command ends confirmed when the controller reports the new state, and timed out when it does not within the
  timeout of the command. The zone is asked for its state shortly after a command, for a controller that does not
  report changes by itself.
* The devices stay registered while the connection is down and read as unavailable until it is made again.
* Every controller is a device with a diagnostic binary sensor that tells whether the controller is reached.

## Protocol

The message format, the checksum, the escape of bytes above 0x7F and the volume scale are described in the header
`include/devicecontrolpluginRUSSOUND_CRnetProtocol.h`. The test application `gucefDEVICECONTROL_TestApp` checks them
against the example messages of the Russound RNET document and runs the backend against a fake controller.
