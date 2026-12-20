# drnchannelpluginEOSP2P

gucefDRN channel "eos-p2p": DRN packets carried over the P2P interface of Epic Online Services.

## Main classes

`CEosP2PChannel`, `CEosP2PChannelListener`, `CEosP2PEndpointInfo`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, pluginglueEOS.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) gucefMULTIPLAY_EosTestApp.
