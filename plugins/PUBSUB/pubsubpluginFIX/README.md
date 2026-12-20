# pubsubpluginFIX

gucefPUBSUB backends `FIXClient` and `FIXServer` for the Financial Information eXchange protocol.

## Main classes

`CFIXClientPubSubClient`, `CFIXServerPubSubClient`, `CFIXClientMessage`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefPUBSUB.
- Loaded at run time through the plugin system by the application that wants it.
