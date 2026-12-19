# inputdriverEVDEV

GUCEF input driver for gamepads and joysticks through the event devices (evdev) of Linux. Linux only.

The driver opens the event nodes of `/dev/input` that are joysticks. A gamepad takes its mapping from the gamepad
mapping database of the input controller (`CInputController::GetGamepadMappingDatabase()`), else from the kernel
gamepad layout (`BTN_SOUTH`, `ABS_X`, ...); other joysticks are raw devices with numbered buttons and axes. The
directory is watched: gamepads that are plugged in or whose access rights change are opened, nodes that go are closed.

## Parameters

| Parameter | Default | Meaning |
|---|---|---|
| `DevicePath` | `/dev/input` | the directory of the event nodes |
| `MappingFile` | none | a file of gamepad mapping lines added to the mapping database |
| `UseDeviceIgnoreLists` | `true` | `false` ignores `SDL_GAMECONTROLLER_IGNORE_DEVICES` and `SDL_GAMECONTROLLER_IGNORE_DEVICES_EXCEPT` |
| `HotPlug` | `true` | `false` does not watch the directory |

The ignore lists are comma separated `0xVVVV/0xPPPP` vendor and product ids. Steam sets them for the gamepads it
hands to a game as virtual gamepads, so a gamepad is not seen twice.

## Operating system packages

Package names are those of Debian and Ubuntu (apt).

| Needed for | Packages |
|---|---|
| Building | `linux-libc-dev` (the kernel headers `linux/input.h`; present with the compiler) |
| Running | none |

## Access to the event nodes

The event nodes belong to `root` and the group `input`. The device rules of systemd give the user of the local session
access to gamepads and joysticks (`uaccess`); `steam-devices` adds rules for many gamepads. Without access the driver
logs how many nodes it cannot open and sees no gamepads among them. Adding the user to the group `input` gives access
to every input device, keyboards included.

Rumble needs write access to the node; with read access only the gamepad works without rumble.

## Behaviour when something is missing

* No access to a node: the node is skipped and opened when its access rights change.
* No watch of the directory: gamepads that are present at the start work, later ones are not seen.
* No monotonic clock on the node: the input controller stamps the events with its own clock.
