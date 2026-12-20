# gucefSPEECH

Speech recognition, speech synthesis and speaker verification behind backend interfaces; the engines are plugins. Includes spoken conversations, splitting streamed text into speakable sentences and voiceprints.

## Main classes

`CISpeechRecognizerBackend`, `CISpeechSynthesizerBackend`, `CISpeakerEmbedderBackend`, `CSpeechGlobal`; `CSpokenConversation`; `CSpeakerVerifier`, `CSpeakerSession`; `CSentenceSplitter`, `CSpeakableText`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefAUDIO.
- Used by: gucefAGENTIC, gucefChatHub, pluginglueOPENAI, speechpluginOPENAI, speechpluginVOICEPRINT, speechpluginZONOS; also the test application(s) gucefChatHub_TestApp, gucefSPEECH_TestApp.
