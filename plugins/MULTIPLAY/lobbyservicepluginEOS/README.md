# lobbyservicepluginEOS

gucefMULTIPLAY lobby service "eos": lobbies of Epic Online Services. The SDK is optional at build time.

## Main classes

`CEosLobbyService`, `CEosLobby`, `CEosLobbyCodec`, `CEosLobbySdk`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, gucefMULTIPLAY, pluginglueEOS.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefMULTIPLAY_EosTestApp.
