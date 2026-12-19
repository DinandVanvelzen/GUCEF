# inputdriverDIRECTINPUT8

GUCEF input driver for Windows: gamepads through XInput, other game controllers (joysticks, wheels, pads without
XInput) through DirectInput 8, and the keyboard and mouse of a window through DirectInput 8. Windows only.

XInput pads are read in their four slots with the standard gamepad layout and can rumble. Pads XInput reads are left
out of DirectInput, so a pad is not seen twice. A DirectInput game controller takes its mapping from the gamepad
mapping database of the input controller (`CInputController::GetGamepadMappingDatabase()`) by vendor and product id or
by name and is then a gamepad; other controllers are raw devices with numbered buttons, axes and hats. Game controllers
are read without a window and also while the window of the application has no focus.

Pads that are plugged in or removed are found:

* XInput: an empty slot is checked every rescan interval, one slot per update.
* DirectInput: when the application passes the device changes of the system (`WM_DEVICECHANGE`) with
  `CInputController::NotifyDeviceChange()`, and when the number of raw input devices of the system changes, checked
  every rescan interval. The game controllers are listed again only after such a change.

## Parameters of the driver

| Parameter | Default | Meaning |
|---|---|---|
| `MappingFile` | none | a file of gamepad mapping lines added to the mapping database |
| `XInput` | `true` | `false` reads XInput pads as DirectInput game controllers (no rumble, no triggers apart) |
| `Joysticks` | `true` | `false` leaves the DirectInput game controllers out |
| `RescanIntervalMs` | `2000` | how often new and removed devices are looked for; `0`: only when told (XInput slots keep 2000) |
| `Devices` | `all` | `gamepads` reads no keyboard and mouse in any context |
| `HINSTANCE` | the process | the instance handle DirectInput is created for |

## Parameters of a context

| Parameter | Meaning |
|---|---|
| `WINDOW` or `HWND` | the window whose keyboard and mouse the context reads; without one the context reads gamepads only |
| `Devices` | `all` or `gamepads` for this context |

The gamepads and game controllers report to the first context; when it is destroyed they move to the next.

## Packages

| Needed for | What |
|---|---|
| Building | the Windows SDK (`dinput.h`, `dinput8.lib`, `dxguid.lib`); XInput needs no headers or libraries |
| Running | `dinput8.dll` (part of Windows); XInput: `xinput1_4.dll` (Windows 8 and later), else `xinput1_3.dll` (DirectX runtime), else `xinput9_1_0.dll` |

## Behaviour when something is missing

* No XInput library: XInput pads are read as DirectInput game controllers.
* No DirectInput 8: the driver does not load.
* A game controller another application holds exclusively: its state stays as it was until it can be read again.
* DirectInput force feedback is not used: only XInput pads rumble.
