# devicecontrolpluginHOMEASSISTANT

gucefDEVICECONTROL backend "homeassistant": mirrors the areas, devices and entities of a Home Assistant instance over its WebSocket API and carries out commands as service calls.

## Main classes

`CHomeAssistantBackend`, `CHomeAssistantMirror`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDEVICECONTROL.
- Loaded at run time through the plugin system by the application that wants it.
