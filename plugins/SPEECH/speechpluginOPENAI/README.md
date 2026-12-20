# speechpluginOPENAI

Registers the speech backends of pluginglueOPENAI with gucefSPEECH under the name `openai`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUDIO, gucefSPEECH, pluginglueOPENAI.
- Loaded at run time through the plugin system by the application that wants it.
