# audiovoicecodecOPUS

gucefAUDIO voice codec plugin "opus" (libopus) for low delay speech, with forward error correction and loss concealment.

## Main classes

`COpusVoiceCodecFactory`, `COpusVoiceEncoder`, `COpusVoiceDecoder`.

## Dependencies and users

- Built as: shared library for linux, mswin, android.
- Depends on: gucefMT, gucefCORE, gucefAUDIO, opus.
- Loaded at run time through the plugin system by the application that wants it.
