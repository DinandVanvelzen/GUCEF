# authpluginANDROID

gucefAUTH login providers for Android devices (Google, Amazon), bridged to Java.

## Main classes

`CGoogleAuthProvider`, `CAmazonAuthProvider`, `CAndroidAuthBridge`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefWEB, gucefAUTH.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefAUTH_PluginsTestApp.
