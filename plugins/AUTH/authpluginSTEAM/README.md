# authpluginSTEAM

gucefAUTH login provider "steam": login with the running Steam client, bound to the Steam runtime library at run time, and the Steam OpenID 2.0 profile.

## Main classes

`CSteamAuthProvider`, `CSteamRuntime`, `CSteamOpenId2Profile`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefWEB, gucefAUTH, pluginglueSTEAM.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefAUTH_PluginsTestApp.
