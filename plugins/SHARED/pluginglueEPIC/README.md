# pluginglueEPIC

Detection of the Epic Games launcher, the apps installed through it and how it started the process. It needs no SDK.

## Main classes

`CEpicAppDetector`, `CEpicManifestScanner`, `CEpicLaunchArguments`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Used by: prodmanpluginEPIC; also the test application(s) gucefAUTH_PluginsTestApp, gucefPRODMAN_TestApp.
