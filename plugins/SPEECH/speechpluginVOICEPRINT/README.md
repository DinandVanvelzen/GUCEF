# speechpluginVOICEPRINT

Registers the speaker embedder backend `voiceprint` with gucefSPEECH: it sends audio to a stateless embedding service over HTTP.

## Main classes

`CVoiceprintSpeakerEmbedder`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUDIO, gucefSPEECH.
- Loaded at run time through the plugin system by the application that wants it.
