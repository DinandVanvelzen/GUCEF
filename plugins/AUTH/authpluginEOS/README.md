# authpluginEOS

gucefAUTH login provider "epic" through Epic Online Services. The SDK is optional at build time; without it the provider reports itself as not available.

## Main classes

`CEosAuthProvider`, `CEosSdk`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefWEB, gucefAUTH, pluginglueEOS.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefAUTH_PluginsTestApp, gucefMULTIPLAY_EosTestApp.
