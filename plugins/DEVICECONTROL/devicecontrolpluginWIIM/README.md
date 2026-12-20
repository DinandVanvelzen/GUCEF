# devicecontrolpluginWIIM

gucefDEVICECONTROL backend for WiiM (LinkPlay) streamers over their local HTTP API.

## Main classes

`CWiimBackend`, `CLinkPlayProtocol`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDEVICECONTROL.
- Loaded at run time through the plugin system by the application that wants it.
