# pluginglueSTEAM

Detection of the Steam client, its libraries, the installed apps and the Steam Deck. It needs no SDK.

## Main classes

`CSteamAppDetector`, `CSteamLibraryScanner`, `CSteamLaunchDetector`, `CSteamDeckDetector`, `CSteamKeyValues`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE.
- Used by: authpluginSTEAM, prodmanpluginSTEAM; also the test application(s) gucefAUTH_PluginsTestApp, gucefPRODMAN_TestApp.
