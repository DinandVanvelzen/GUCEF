# speechpluginZONOS

Registers the speech synthesizer backend `zonos` with gucefSPEECH, for a ZONOS service that speaks the OpenAI speech API with its own details.

## Main classes

`CZonosSpeechSynthesizer`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUDIO, gucefSPEECH, pluginglueOPENAI.
- Loaded at run time through the plugin system by the application that wants it.
