# notifysinkpluginDESKTOP

Match alert sink for Linux desktop notifications through the `notify-send` program, started without a shell.

## Main classes

`CDesktopMatchAlertSink`, `CDesktopMatchAlertTexts`, `INotifyLauncher`.

## Dependencies and users

- Built as: shared library for linux.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, gucefMULTIPLAY.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefMULTIPLAY_DesktopNotifyTestApp.
