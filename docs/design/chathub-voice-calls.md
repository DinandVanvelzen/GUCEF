# Chat hub voice calls: talking to a bot over a Matrix call

Status: design, not implemented. Audience: the implementer (a Claude session without memory of this work, and the local
coding model it hands packages to) and the maintainers. Builds on `mcp-speech.md` (accepted, with the recommended
decisions of its section 10); where this document and that one meet, the module boundaries of `mcp-speech.md` hold.
Line numbers refer to the tree the design was checked against and may drift by a few lines. What was not verified is
marked **(unverified)**.

Goal: a person calls a bot of the chat hub from Element in a private chat ("a phone call"), speaks, and the bot answers
**in speech** on the same call, sentence by sentence while the model is still writing, can be interrupted by speaking,
and posts what it heard and said in the chat. The first such bot is **jarvis**, the voice assistant of the home with
the settings of the voice page (`infra/k3s/voice`). The speech logic that has, or will have, a second user moves out of
the hub into the platform modules of `mcp-speech.md`.

## Principles

1. **Speech is gucefSPEECH's, voice is gucefAUDIO's, the wire is gucefWEB's.** The hub keeps what is about chat systems
   and language models: Matrix, IRC, conversations, commands, usage, vendors.
2. **One turn loop.** Listening, transcribing, answering, speaking and barge in are one class in gucefSPEECH that knows
   no Matrix, no WebRTC and no language model API: the chat hub, the speech service's conversation mode
   (`mcp-speech.md` 5.1 `OpenLiveSession` mode `conversation`), a game character and a satellite device without a
   browser use the same one.
3. **Engines through backends only.** The hub uses the engines in its own process first, through the backend
   interfaces of gucefSPEECH; when `gupSpeechService` exists, the remote client of gucefSPEECH offers the same
   interfaces as backends named `remote`, so the hub changes settings, not code (`mcp-speech.md` decision 6).
4. **Nothing is kept.** No audio is stored; the log holds timings, sizes, languages and the account, never text or
   audio (as the hub does today, `tools/gucefChatHub/README.md` 31-32).
5. **The bot sends media only on a path the caller proved.** Packets go only to the address of an integrity checked
   STUN request, only after DTLS, only SRTP, only at a bounded rate.

---

## 1. What exists

| Part | What it does | Where (checked) |
|---|---|---|
| `CWebRtcEndpoint` | ICE lite, one UDP port for all calls; answers checks, DTLS client, SRTP decrypt, hands RTP payloads to `IWebRtcAudioSink`; everything on the pulse generator it is made with; tick 50 ms | `gucefWEB_CWebRtcEndpoint.h` 70-90, 99-133; `.cpp` 61-62 (tick, max datagram 1500), 266-321 (`AcceptOffer`), 349-394 (STUN, remote address taken from an integrity checked request 372-378), 398-423 (DTLS, SRTP keys of both directions 415), 427-468 (SRTP in, RTCP dropped 435-438) |
| Sending SRTP context | Keyed at connect, never used: `SSession::sending` | `gucefWEB_CWebRtcEndpoint.h` 151; `.cpp` 415 |
| `CSrtpContext` | AES-128-CM + HMAC-SHA1-80, `Protect()` / `Unprotect()`, rollover counter per SSRC, up to 8 SSRCs; RTP only (no SRTCP) | `gucefWEB_CSrtpContext.h` 76-82, 96 |
| SDP answer | Accepts the first audio section with Opus, rejects the rest, writes `a=recvonly`, `a=rtcp-mux`, one host candidate, `a=msid-semantic: WMS` but **no `a=msid` and no `a=ssrc`** | `gucefWEB_CWebRtcSdp.cpp` 251-281 |
| `CBotCall` | Opus decoded at 16 kHz (voice codec registry), up to 3 lost packets concealed, duplicates and late packets dropped, PCM to `CUtteranceCollector`, each utterance as a WAV to the listener | `gucefChatHub_CBotCall.cpp` 88-108, 147-178, 182-188 |
| `CUtteranceCollector` | Mono PCM of any block size → utterances (VAD of gucefAUDIO, pre-roll, min and max length), as 16 bit WAV; its own `MakeWavFile` | `gucefChatHub_CUtteranceCollector.h` 88-123 |
| Speech to text | `Transcribe()` over the OpenAI transcription API with its own multipart builder; `response_format=json` | `gucefChatHub_SpeechToText.h` 92-111, `.cpp` 149-222 |
| Model clients | `Chat()` blocks until the whole answer is there; no streaming | `gucefChatHub_LlmVendorClient.h` 101-112, `.cpp` 270 |
| HTTP helpers | `HttpExchange`, `JsonExchange` over `WEB::CHTTPClient::Execute` | `gucefChatHub_HttpJson.h` 72-106, `.cpp` 153-168 |
| `CLlmBot` and calls | Takes a call only with endpoint, speech to text and `hearVoice` (395); at most 2 calls per bot (404); posts "I'm listening..." (481); an utterance becomes a voice message to `Ask()` (500-518); a recording while the conversation is busy is **refused** (610-613); noise on a call gets no reply (798) | `gucefChatHub_LlmBot.cpp` |
| Matrix call signalling | `m.call.invite` read (versions 0 and 1, lifetime), `m.call.answer` with the SDP and `party_id`, hangup and reject; no `sdp_stream_metadata` | `gucefChatHub_CMatrixBackend.cpp` 1015-1068, 1072-1107 |
| Endpoint thread | The global pulse generator of the application | `gucefChatHub_main.cpp` 500 |
| Plugins | `LoadPluginFromModuleDir()`; JSON and Opus plugins | `gucefChatHub_main.cpp` 134-160 |
| HTTP body streaming | `responseBodySink` gets each block as it arrives; a short write ends the request | `gucefWEB_CHttpClientRequestOptions.h` 75; `gucefWEB_CHttpClientBackendRequestBase.cpp` 523-553 |
| SSE | A writer (`CSseEventWriter`), no reader | `gucefWEB_CSseEventWriter.h` 66-93 |
| gucefAUDIO voice | `CVoiceSender` (frames, RTP fields, gating, outbound queue, configurable SSRC), `CRtpVoicePacketCodec`, `CRtpHeader`, `CVoiceEncoder` (Opus timestamps at 48 kHz), `CSincResampler` (stateful, block by block), `CAudioConverter`, `CAudioFrameRing` (lock-free one writer one reader, drops what does not fit), `CWavAudioCodec` | `gucefAUDIO_CVoiceSender.h` 120-196, `gucefAUDIO_CVoiceSenderConfig.h` 113-114, `gucefAUDIO_CVoiceEncoder.h` 64-103, `gucefAUDIO_IAudioResampler.h` 56-92, `gucefAUDIO_CAudioConverter.h` 67-95, `gucefAUDIO_CAudioFrameRing.h` 52-109 |
| Factories | `CORE::CTAbstractFactory` held by a module global, products registered with `CORE::CTFactory` | `gucefCOM_CIMcpTransport.h` 118, `gucefCOM_CComGlobal.h` 78, `gucefCOM_CComGlobal.cpp` 202-209 |
| `CORE::CTicketQueue` | Exists (WP1 of `mcp-speech.md`) | `gucefCORE_CTicketQueue.h` 86-140 |
| The voice page | The reference turn loop: sentence splitter and markdown cleanup (`text.js` 4-74), turn with streamed answer, sentence-wise speech and interruption that keeps what was heard (`conversation.js` 74-91, 119-174), Whisper noise filter and language retry (`services.js` 46-73), streamed float PCM with `X-Audio-Sample-Rate` (`services.js` 126-146) | `infra/k3s/voice/web/` |
| Jarvis | The voice page's assistant: name `Jarvis`, voice `Rupert`, English `en_gb`, languages `en,nl`, system prompt for speech, 600 tokens | `infra/k3s/voice/lib.sh` 11-21 |
| Deployment | Hub image from `irc/hub/build-image.sh` (stages `gucefChatHub`, JSON and Opus plugins, 63-65); call port as a hostPort (`matrix/setup.sh` 381-383); STT address found by `matrix_stt_settings` (`matrix/lib.sh` 135-151); Element Web `v1.12.36` without Element Call settings (`matrix/element/config.json.tmpl`, `config.env.example`) | `infra/k3s/` |

Not there: audio from the bot, text to speech in the hub, streamed model answers, RTCP of any kind, a TURN relay.

### 1.1 Client facts

| Fact | Source | Consequence |
|---|---|---|
| matrix-js-sdk (Element Web's call code) drops a remote track that has no stream (`ev.streams.length === 0` → "streamless track", return) | `matrix-js-sdk` `src/webrtc/call.ts`, `onTrack` (read on the develop branch) | The answer **must** carry `a=msid:<stream> <track>` for the audio section, or Element never plays the bot |
| Without `sdp_stream_metadata` in the answer, matrix-js-sdk takes the stream as user media (`pushRemoteFeedWithoutMetadata`); with metadata, a stream id missing from it is ignored, or reads `undefined.purpose` | same, `pushRemoteFeed` | The answer leaves the metadata out (as today); never send metadata that does not name the `msid` stream |
| `m.call.select_answer` is sent by the caller after the answer; nothing more is required of the callee | same, `onAnswerReceived` | No new signalling events for the first version |
| The Element Classic app (the mobile app that makes legacy `m.call.invite` calls) "will be sunset on 31.12.2026" and removed from the stores; installed copies keep working | Element documentation, "Classic to Pro mobile apps FAQ" | A phone needs Element Classic as installed, or Element Web in the phone's browser; Element X uses Element Call (MatrixRTC, LiveKit), which cannot reach the bot (section 9, question 2) |
| Element Web makes a legacy call in a chat of two when no Element Call is configured | `infra/k3s/matrix/README.md` 101-104 | **(unverified)** against `v1.12.36`: first check of the live acceptance |
| A browser plays received RTP without RTCP from the sender; consent freshness runs on STUN, which the endpoint answers | general WebRTC behaviour | **(unverified)**: checked in the live acceptance with `chrome://webrtc-internals`; RTCP is a later package only if it fails |

---

## 2. What moves, what stays

The test for a move: a second user exists or is planned (`gupSpeechService`, `gupMcpSpeech`, a game's voice, the chat
hub). The test for the module: the dependency rules of `mcp-speech.md` (gucefSPEECH: CORE, MT, COMCORE, AUDIO, DRNUTILS,
no engine API, no HTTP; engine APIs in plugins; gucefAUDIO: no networking).

| Piece today | Goes to | Second user | Notes |
|---|---|---|---|
| `Transcribe()` and `SSttSettings` (`SpeechToText.*`) | `pluginglueOPENAI` `COpenAiSpeechRecognizer`, registered as `openai` by `speechpluginOPENAI` | gupSpeechService (`mcp-speech.md` 5.3) | Gains `verbose_json`, segments, the Whisper noise filter of `services.js` 46-48 and a confidence. The hub file is deleted |
| `BuildMultipartBody()` | gucefWEB `CHttpMultipartFormData` | the recognizer glue, any upload to an HTTP API (the hub's media uploads, MCP tools) | Generic HTTP; `gucefCOM_CMimeComposer` is mail MIME (multipart/alternative, mixed), not form data |
| `CUtteranceCollector` | gucefAUDIO, as `mcp-speech.md` decided | gupSpeechService dictation, the turn loop | No reason found to differ. `MakeWavFile()` is replaced by `CWavAudioCodec::Encode()` (no second WAV writer). Gains `GetVoicedFrames()` and a start position per utterance (for the echo guard) |
| Sentence splitting and markdown cleanup (`text.js` 4-74, not in the hub yet) | gucefSPEECH `CSentenceSplitter`, `CSpeakableText` | gupSpeechService `Synthesize` (`mcp-speech.md` 5.2 cuts text into sentences), gupMcpSpeech `speak`, the turn loop | Language neutral rules plus the abbreviation list of `text.js` 6 (English and Dutch) |
| Language names and codes (`text.js` 76-92, `services.js` 61-73) | gucefSPEECH `CSpeechLanguage` (ISO 639-1 normalising, "detect among expected languages" retry) | gupMcpSpeech warning on unexpected language, the service | The engine specific codes (`en_us`, `en_gb`, `nl`) are the ZONOS plugin's |
| PCM conversion and resampling of a stream (float 44.1 kHz or 22.05 kHz → 48 kHz for Opus; 48 kHz → 16 kHz) | gucefAUDIO `CPcmStreamConverter` over `CAudioConverter` and `CSincResampler` | gupSpeechService (16 bit output), gupMcpSpeech (files, speakers), games | Audio, not speech. Block by block with state; `CAudioConverter::Convert()` is whole buffer only |
| Opus decode and loss handling of `CBotCall` (147-178) | stays in the hub | - | The general answer is `CVoiceReceiver` with the headless pull of `mcp-speech.md` 4.3; when that exists, `CBotCall` uses it and its own decode goes |
| The send side: framing, encoding, RTP fields, pacing | gucefAUDIO `CVoiceSender`, fed headless (`mcp-speech.md` 4.3 "feeding a CVoiceSender with PCM blocks that do not come from a capture device") | gupSpeechService live speaking, games | No new class if the headless feed works (WP-V2 checks it); otherwise a small `CVoicePcmSender` in gucefAUDIO |
| SRTP send, RTP to the caller, sendrecv SDP | gucefWEB `CWebRtcEndpoint`, `CWebRtcSdp` | any WebRTC user of gucefWEB | Section 4 |
| The conversation turn loop (listen, transcribe, answer, speak, barge in, echo guard, what was heard) | gucefSPEECH `CSpokenConversation` | gupSpeechService conversation mode, a satellite without a browser (`voice/README.md` "Why this design"), games | The answering is an interface the application implements (the hub: its LLM bot) |
| Engine settings and creation by name | gucefSPEECH `CSpeechGlobal` with the two factories | every user | `mcp-speech.md` 5.3 |
| `LlmVendorClient` (`Chat`), streaming answers | stays in the hub, gains `ChatStream()` | - | Language models are not speech; gucefMcpLocalLlm has its own client for a different API use |
| SSE parsing for `ChatStream()` | gucefWEB `CSseEventReader`, the counterpart of `CSseEventWriter` | MCP streamable HTTP client side, any SSE API | No reader exists in gucefWEB or gucefCOM |
| `HttpJson` | stays in the hub | - | Thin wrappers over `CHTTPClient` for the hub's JSON APIs; the glue uses `CHTTPClient` directly because it streams |
| `TextUtils` (addressing, IRC splitting), backends, `CLlmBot` conversations, commands, usage, Matrix signalling | stay | - | Chat system matters |
| `CBotCall` | stays, as the adapter between the endpoint, the decoder, the sender and a `CSpokenConversation` | - | Section 5 |

---

## 3. gucefSPEECH and the engine plugins

Namespace `GUCEF::SPEECH`, files `gucefSPEECH_<Class>.h`. C++98: no `auto`, lambdas, `nullptr`, `std::thread`;
`GUCEF_NULL`, `GUCEF_VIRTUAL_OVERRIDE`, `{GUCEF_TRACE;`. The sketches show the public parts; Claude writes the exact
headers before an implementation package starts (section 8).

### 3.1 Types

```cpp
namespace GUCEF { namespace SPEECH {

/** Shared by the caller and the backend: set once, read anywhere */
class GUCEF_SPEECH_PUBLIC_CPP CSpeechCancelToken
{
    public:
    CSpeechCancelToken( void );
    void Cancel( void );                        /**< any thread */
    bool IsCancelled( void ) const;             /**< any thread */
    private:
    MT::CTAtomic< bool > m_cancelled;
};
typedef CORE::CTSharedPtr< CSpeechCancelToken, MT::CMutex > TSpeechCancelTokenPtr;

enum ESpeechError { SPEECHERROR_NONE = 0, SPEECHERROR_CANCELLED, SPEECHERROR_UNREACHABLE, SPEECHERROR_REFUSED,
                    SPEECHERROR_TOO_LARGE, SPEECHERROR_UNSUPPORTED, SPEECHERROR_ENGINE, SPEECHERROR_TIMEOUT };

/** How to reach one engine: the settings object of a backend, read from a CDataNode ("stt", "tts" of an application) */
class GUCEF_SPEECH_PUBLIC_CPP CSpeechEngineSettings : public CORE::CIConfigurable
{
    public:
    CString backend;            /**< factory name: "openai", "zonos", later "remote" */
    CString baseUrl;            /**< up to and including the API version, no last slash */
    CString apiKey;             /**< from the environment variable the application names; never logged */
    CString model;              /**< recognizer model, or the synthesizer model field; empty: not sent */
    UInt32 connectTimeoutInMs;
    UInt32 timeoutInMs;         /**< a whole request */
    UInt32 maxAudioBytes;       /**< recognizer: larger input is refused before sending */
    CORE::CValueList extra;     /**< fields a backend adds to its requests (the voice page's ttsExtra, a seed) */
    /* LoadConfig / SaveConfig of CIConfigurable */
};

struct GUCEF_SPEECH_PUBLIC_CPP CSpeechSegment { UInt32 startInMs; UInt32 endInMs; CString text; Float32 confidence; };
typedef std::vector< CSpeechSegment > TSpeechSegmentVector;

class GUCEF_SPEECH_PUBLIC_CPP CSpeechRecognitionRequest
{
    public:
    CORE::CDynamicBuffer audio;         /**< an encoded file in memory (WAV, FLAC, OGG, MP3, ...) */
    CString fileName;                   /**< with the extension that tells the format */
    CString mimeType;
    CString language;                   /**< ISO 639-1; empty: detect */
    CORE::CString::StringVector expectedLanguages;  /**< detect among these; see CSpeechLanguage::TranscribeExpecting() */
    CString model;                      /**< empty: the engine settings' model */
    CString prompt;
    bool wantSegments;
};

class GUCEF_SPEECH_PUBLIC_CPP CSpeechRecognitionResult
{
    public:
    CString text;                       /**< trimmed; empty for silence or noise only */
    CString language;                   /**< ISO 639-1 as the engine detected it, normalised */
    UInt32 durationInMs;
    Float32 confidence;                 /**< mean log probability weighted by length; -inf when unknown */
    TSpeechSegmentVector segments;      /**< when asked */
    ESpeechError errorKind;
    CString error;                      /**< for logs and people: never holds the transcript */
};

/** PCM as a synthesizer delivers it */
struct GUCEF_SPEECH_PUBLIC_CPP CSpeechPcmFormat { UInt32 sampleRate; UInt32 channels; AUDIO::TSampleType sampleType; };

class GUCEF_SPEECH_PUBLIC_CPP CSpeechSynthesisRequest
{
    public:
    CString text;                       /**< one piece: a sentence or a few; the backend does not split */
    CString voice;                      /**< a name of ListVoices(); empty: the backend's default */
    CString language;                   /**< ISO 639-1 with an optional region ("en-GB"); the backend maps it */
};

class GUCEF_SPEECH_PUBLIC_CPP CSpeechSynthesisResult
{
    public:
    CSpeechPcmFormat format;
    UInt64 frames;                      /**< delivered */
    CString voiceUsed;                  /**< may differ from the asked one (a fallback voice) */
    UInt32 firstBlockInMs;              /**< request start to first PCM block: latency metric */
    ESpeechError errorKind;
    CString error;
};

struct GUCEF_SPEECH_PUBLIC_CPP CSpeechVoiceInfo { CString name; CString id; CString kind; /* builtin, cloned, trained */
                                                  CORE::CString::StringVector languages; bool isDefault; };
typedef std::vector< CSpeechVoiceInfo > TSpeechVoiceInfoVector;

/** Where synthesised speech goes, block by block, on the thread that called Synthesize() */
class GUCEF_SPEECH_PUBLIC_CPP ISpeechPcmSink
{
    public:
    virtual ~ISpeechPcmSink() {}
    /** Once, before the first block. False: refuse the format (the call ends with SPEECHERROR_UNSUPPORTED) */
    virtual bool OnSpeechFormat( const CSpeechPcmFormat& format ) = 0;
    /** Whole frames only (the backend keeps a partial sample or frame for the next block). False: stop now */
    virtual bool OnSpeechPcm( const void* interleaved, UInt32 frameCount ) = 0;
};

}; };
```

### 3.2 Backend interfaces and factories

```cpp
class GUCEF_SPEECH_PUBLIC_CPP CISpeechRecognizerBackend
{
    public:
    virtual ~CISpeechRecognizerBackend();
    virtual const CString& GetBackendName( void ) const = 0;
    /** Owner, before any other call; the settings do not change afterwards */
    virtual bool Configure( const CSpeechEngineSettings& settings, CString& error ) = 0;
    /** What the backend accepts: formats, size limit, segments, prompt. No IO */
    virtual void GetCapabilities( CSpeechRecognizerCapabilities& capabilities ) const = 0;
    /** Blocks (IO): reachable, models with languages */
    virtual bool Probe( CSpeechEngineStatus& status ) = 0;
    /** Blocks for as long as the engine takes; any thread; several calls at once are allowed */
    virtual bool Transcribe( const CSpeechRecognitionRequest& request ,
                             const TSpeechCancelTokenPtr& cancel        ,
                             CSpeechRecognitionResult& result           ) = 0;
};
typedef CORE::CTAbstractFactory< CORE::CString, CISpeechRecognizerBackend, MT::CMutex > CSpeechRecognizerBackendFactory;
typedef CSpeechRecognizerBackendFactory::TProductPtr                                    CISpeechRecognizerBackendPtr;

class GUCEF_SPEECH_PUBLIC_CPP CISpeechSynthesizerBackend
{
    public:
    virtual ~CISpeechSynthesizerBackend();
    virtual const CString& GetBackendName( void ) const = 0;
    virtual bool Configure( const CSpeechEngineSettings& settings, CString& error ) = 0;
    /** Streaming, cloned voices, the longest text, the stream format when it is fixed. No IO */
    virtual void GetCapabilities( CSpeechSynthesizerCapabilities& capabilities ) const = 0;
    virtual bool Probe( CSpeechEngineStatus& status ) = 0;
    /** Blocks (IO); language filter optional */
    virtual bool ListVoices( const CString& language, TSpeechVoiceInfoVector& voices, CString& error ) = 0;
    /**
     *  Blocks until the speech of the text is delivered to the sink, the sink says stop, or the token is cancelled.
     *  Blocks go to the sink as the engine sends them (streaming engines) or at the end (others).
     *  A cancel takes effect within one network block: the HTTP body sink makes a short write, which ends the request.
     */
    virtual bool Synthesize( const CSpeechSynthesisRequest& request ,
                             ISpeechPcmSink& sink                   ,
                             const TSpeechCancelTokenPtr& cancel    ,
                             CSpeechSynthesisResult& result         ) = 0;
};
typedef CORE::CTAbstractFactory< CORE::CString, CISpeechSynthesizerBackend, MT::CMutex > CSpeechSynthesizerBackendFactory;
typedef CSpeechSynthesizerBackendFactory::TProductPtr                                    CISpeechSynthesizerBackendPtr;

/** The module global (CModule makes it, as CComGlobal) */
class GUCEF_SPEECH_PUBLIC_CPP CSpeechGlobal
{
    public:
    static CSpeechGlobal* Instance( void );
    CSpeechRecognizerBackendFactory& GetRecognizerBackendFactory( void );
    CSpeechSynthesizerBackendFactory& GetSynthesizerBackendFactory( void );
    /** Creates the backend settings.backend names and configures it. False with the reason (unknown name: which plugin to load) */
    bool CreateRecognizer( const CSpeechEngineSettings& settings, CISpeechRecognizerBackendPtr& backend, CString& error );
    bool CreateSynthesizer( const CSpeechEngineSettings& settings, CISpeechSynthesizerBackendPtr& backend, CString& error );
};
```

**Thread model.** Backends are blocking and stateless after `Configure()`; the caller runs them on its worker threads
(the hub: its thread pool). One instance serves concurrent calls. The sink is called on the calling thread. No backend
creates threads or pulse generators. `CTicketQueue` queuing is the service's (`mcp-speech.md` 5.2), not the backends':
in process the engines queue for themselves.

**Remote later (decision 6).** The client of `gucef.speech.Speech` (WP3 of `mcp-speech.md`) adds a recognizer and a
synthesizer backend registered as `remote`: `Transcribe` uploads and calls `Transcribe`, `Synthesize` calls the server
stream `Synthesize` and hands its PCM blocks to the sink, the token cancels the stream. The hub then sets
`"backend": "remote"` and the credentials path; nothing else changes. The request and result types above are the
fields of that contract (section 5.1 of `mcp-speech.md`) on purpose.

### 3.3 Text and language helpers

```cpp
class GUCEF_SPEECH_PUBLIC_CPP CSpeakableText
{
    public:
    /** Removes what is not read aloud: code fences, link targets (keeps the text), list and heading marks, emphasis,
     *  table bars, emoji; folds white space (text.js 8-17) */
    static CString Clean( const CString& text );
    /** Whether a piece holds a letter or a digit (worth synthesising) */
    static bool HasWords( const CString& text );
};

/** Cuts a streamed text into speakable pieces as it is written (text.js 19-74) */
class GUCEF_SPEECH_PUBLIC_CPP CSentenceSplitter
{
    public:
    /** @param firstClauseChars the first piece may end at , ; : once this long (default 30), so speech starts sooner
     *  @param maximumChars    a piece without an end is cut at the last space before this (default 280) */
    CSentenceSplitter( UInt32 firstClauseChars = 30, UInt32 maximumChars = 280 );
    void Reset( void );
    /** Takes the next piece of the stream, appends the pieces that are complete now (already Clean()ed) */
    void Push( const CString& piece, CORE::CString::StringVector& ready );
    /** The stream ended: the rest */
    void Flush( CORE::CString::StringVector& ready );
};

class GUCEF_SPEECH_PUBLIC_CPP CSpeechLanguage
{
    public:
    /** "English", "en", "EN-gb" → "en"; "" when unknown (text.js 83-87) */
    static CString Normalise( const CString& reported );
    /** A recognition with expectedLanguages and no fixed language: when the detected language is not expected, the
     *  audio is recognised once in each expected language and the most confident result counts, ties to 'previous'
     *  (services.js 61-73). Blocks */
    static bool TranscribeExpecting( CISpeechRecognizerBackend& backend, const CSpeechRecognitionRequest& request,
                                     const CString& previous, const TSpeechCancelTokenPtr& cancel, CSpeechRecognitionResult& result );
};
```

UTF-8 throughout: the splitter cuts only at ASCII punctuation and spaces, never inside a UTF-8 sequence.

### 3.4 `pluginglueOPENAI`, `speechpluginOPENAI`, `speechpluginZONOS`

`plugins/SHARED/pluginglueOPENAI` (shared library, exported classes; depends on gucefSPEECH, gucefWEB, gucefCORE, gucefMT):

```cpp
namespace GUCEF { namespace OPENAIGLUE {

/** POST {baseUrl}/audio/transcriptions, multipart (file, model, language, prompt, response_format=verbose_json,
 *  temperature=0); answer text, language, duration, segments; segments with no_speech_prob > 0.6 and
 *  avg_logprob < -0.7 are dropped (services.js 46-48) */
class PLUGINGLUE_OPENAI_PUBLIC_CPP COpenAiSpeechRecognizer : public SPEECH::CISpeechRecognizerBackend { ... };

/** POST {baseUrl}/audio/speech {model, input, voice, response_format: "pcm", + extra}; the body streamed through a
 *  CIOAccess sink into ISpeechPcmSink. Voice list: none (OpenAI has a fixed set: ListVoices returns it). */
class PLUGINGLUE_OPENAI_PUBLIC_CPP COpenAiSpeechSynthesizer : public SPEECH::CISpeechSynthesizerBackend
{
    public:
    virtual bool Synthesize( ... ) GUCEF_VIRTUAL_OVERRIDE;
    protected:
    /** The JSON body; the default writes model, input, voice, response_format "pcm" and the extra fields */
    virtual void BuildRequest( const SPEECH::CSpeechSynthesisRequest& request, CORE::CDataNode& body ) const;
    /** The format of the answer: default 16 bit mono 24 kHz (OpenAI's pcm) */
    virtual bool ReadStreamFormat( const WEB::CHttpResponseData& head, SPEECH::CSpeechPcmFormat& format ) const;
    /** The voices; default the fixed OpenAI list */
    virtual bool FetchVoices( TSpeechVoiceInfoVector& voices, CString& error );
};

/** A CIOAccess that writes into an ISpeechPcmSink, keeping partial samples between blocks; Write() returns 0 once the
 *  token is cancelled or the sink says stop, which ends the HTTP request (CHttpClientBackendRequestBase.cpp 539-544) */
class PLUGINGLUE_OPENAI_PUBLIC_CPP CPcmStreamBodySink : public CORE::CIOAccess { ... };

}; };
```

The response head (status, `X-Audio-Sample-Rate`) is needed before the first body block. **(unverified)** whether
`CHTTPClient` exposes the head before the body is written to `responseBodySink`; if not, the sink takes the format
lazily at its first `Write()` through an observer callback of the request (`m_observer.OnHttpClientBodyData`,
`CHttpClientBackendRequestBase.cpp` 552 shows an observer exists). WP-V4 settles it and, if needed, adds a "head
received" callback to the client in gucefWEB rather than in the glue.

- `plugins/SPEECH/speechpluginOPENAI`: registers both classes as `openai`. Serves Speaches (`speaches.stt:8000/v1`).
- `plugins/SPEECH/speechpluginZONOS`: `CZonosSpeechSynthesizer : public OPENAIGLUE::COpenAiSpeechSynthesizer`,
  registered as `zonos`. Overrides: `BuildRequest` (adds `language` mapped from ISO to `en_us`, `en_gb`, `nl`, ... as
  `text.js` 77-92, `model` `zonos3`, `seed` from extra), `ReadStreamFormat` (float32 mono, rate from
  `X-Audio-Sample-Rate`, 44100 when absent, as measured in `mcp-speech.md` WP0), `FetchVoices` (`GET /v2/speakers`:
  label, `scope` `piper` → kind trained, `languages`). Voice by name as `services.js` 113-121 (`-` matches space,
  exact then prefix). It needs no other speech plugin loaded.

### 3.5 gucefAUDIO additions

```cpp
/** Converts a stream block by block: any sample type, interleaved channels → mono float at the output rate */
class GUCEF_AUDIO_PUBLIC_CPP CPcmStreamConverter
{
    public:
    bool Configure( const CAudioFormat& input, UInt32 outputRate );   /**< owner; allocates; sinc resampler when rates differ */
    /** Appends the converted frames of the block to 'output'; keeps resampler state between blocks */
    void Process( const void* interleaved, UInt32 frameCount, GUCEF::vector< Float32 >& output );
    void Flush( GUCEF::vector< Float32 >& output );                    /**< the resampler's tail */
    void Reset( void );
};
```

`CUtteranceCollector` moves as is (namespace `AUDIO`, sink `IUtteranceSink`), with `MakeWavFile()` replaced by
`CWavAudioCodec`, `OnUtterance()` given the absolute frame position of the utterance's first frame, and
`GetSpeakingFrames()` (how long voice has been heard in the current utterance, for barge in).

### 3.6 `CSpokenConversation`

```cpp
/** One turn as the application's answerer sees it */
struct GUCEF_SPEECH_PUBLIC_CPP CSpokenTurn { UInt64 id; CString heardText; CString language; CString carriedOver; /* text of a dropped turn */ };

class GUCEF_SPEECH_PUBLIC_CPP ISpokenAnswerSink
{
    public:
    virtual ~ISpokenAnswerSink() {}
    /** The next piece of the written answer, as it comes. False: the turn was interrupted, stop */
    virtual bool OnAnswerText( const CString& piece ) = 0;
};

/** Implemented by the application: its language model, a game script, an agent. Called on a worker thread */
class GUCEF_SPEECH_PUBLIC_CPP ISpokenConversationResponder
{
    public:
    virtual ~ISpokenConversationResponder() {}
    /** Blocks until the answer is written or the token is cancelled. False with the reason when there is no answer */
    virtual bool Respond( const CSpokenTurn& turn, ISpokenAnswerSink& sink, const TSpeechCancelTokenPtr& cancel, CString& error ) = 0;
    /** What the person heard of the answer; interrupted: cut where they spoke. Called on the owner thread (Pulse()) */
    virtual void OnAnswerHeard( UInt64 turnId, const CString& heardText, bool interrupted ) = 0;
    /** The turn got no audible answer: its question is carried over into the next turn (conversation.js 81-86) */
    virtual void OnTurnDropped( UInt64 turnId ) = 0;
};

/** What the application shows. Called on the owner thread (Pulse()) */
class GUCEF_SPEECH_PUBLIC_CPP ISpokenConversationListener
{
    public:
    enum EState { STATE_LISTENING, STATE_THINKING, STATE_SPEAKING };
    enum EStage { STAGE_RECOGNITION, STAGE_ANSWER, STAGE_SYNTHESIS };
    virtual ~ISpokenConversationListener() {}
    virtual void OnConversationState( EState state ) = 0;
    virtual void OnHeard( UInt64 turnId, const CString& text, const CString& language ) = 0;
    virtual void OnAnswerWritten( UInt64 turnId, const CString& fullText ) = 0;
    /** spokenNotice: a short notice was spoken instead ("Sorry, I did not catch that") */
    virtual void OnConversationError( UInt64 turnId, EStage stage, const CString& detail, bool spokenNotice ) = 0;
    virtual void OnTurnMetrics( const CSpokenTurnMetrics& metrics ) = 0;   /**< section 6 */
};

class GUCEF_SPEECH_PUBLIC_CPP CSpokenConversationSettings : public CORE::CIConfigurable
{
    public:
    UInt32 inputRate;                       /**< 16000 */
    UInt32 outputRate;                      /**< 48000 */
    AUDIO::CVoiceActivitySettings vad;
    UInt32 endOfTurnSilenceMs;              /**< 700: pause that ends a turn (the VAD hangover is extended to it) */
    UInt32 minUtteranceMs, maxUtteranceMs, preRollMs;   /**< 300, 30000, 200 */
    UInt32 bargeInMs;                       /**< 300: voice heard this long while speaking pauses the speech */
    Float32 bargeInLevelDb;                 /**< -40: and at least this loud */
    bool echoGuard;                         /**< true: section 5.4 */
    UInt32 outputLatencyMs;                 /**< 120: sent to heard (network and jitter buffer), for "what was heard" */
    UInt32 maxAnswerChars;                  /**< 2000: the rest is not spoken (posted only) */
    UInt32 outputBufferMs;                  /**< 20000: the output ring; synthesis waits for room */
    CString voice, language;                /**< synthesis defaults; language "" follows the person */
    CORE::CString::StringVector expectedLanguages;      /**< "en", "nl" */
    CString greeting;                       /**< spoken at Start(); empty: none */
    CORE::CString::StringMap notices;       /**< "notHeard", "noAnswer", "engineDown" per language: "en:notHeard" */
    CString threadPoolName;
};

class GUCEF_SPEECH_PUBLIC_CPP CSpokenConversation
{
    public:
    CSpokenConversation( const CSpokenConversationSettings& settings      ,
                         const CISpeechRecognizerBackendPtr& recognizer   ,
                         const CISpeechSynthesizerBackendPtr& synthesizer ,   /**< NULL: answers are not spoken */
                         ISpokenConversationResponder* responder          ,
                         ISpokenConversationListener* listener            );
    ~CSpokenConversation();

    bool Start( CString& error );           /**< owner: prepares rings, collector; queues the greeting */
    void Stop( void );                      /**< owner: cancels the turn, waits for the workers to leave */

    /** Audio thread: the person's audio, mono float at inputRate, in order */
    void ProcessInput( const Float32* mono, UInt32 frames );
    /** Audio thread: up to 'frames' of the bot's speech at outputRate; returns how many; the rest is silence */
    UInt32 ReadOutput( Float32* mono, UInt32 frames );
    /** Audio thread: whether speech is waiting or playing (gates the sender) */
    bool IsSpeaking( void ) const;

    /** Owner thread, a few times a second: delivers listener and responder callbacks, starts queued work */
    void Pulse( void );

    /** Any thread: stop the answer now (a "!stop" command, the call ending) */
    void Interrupt( void );
};
```

**Threads.** Three roles. The *audio thread* (the hub: the endpoint's media thread) calls `ProcessInput`,
`ReadOutput` and `IsSpeaking`: no allocation in steady state, no blocking, no logging. *Workers* of the named pool run
recognition, `Respond` and synthesis of one turn; a turn holds at most two workers (one writing the answer, one
synthesising its pieces in order). The *owner thread* calls `Pulse`, `Start`, `Stop`; all callbacks to the
application happen there, so the application needs no locks of its own. Hand over: utterances from the audio thread
to the owner through an `MT::CTSlotDataExchange` (as `CVoiceSender` queues frames, `gucefAUDIO_CVoiceSender.h`
217); speech from the synthesis worker to the audio thread through an `AUDIO::CAudioFrameRing` at `outputRate`, which
the worker fills only as far as `GetFree()` allows, waiting in 20 ms steps (the ring drops what does not fit, so the
writer must not overrun it, `gucefAUDIO_CAudioFrameRing.h` 59-60); control flags (pause, flush, turn generation) as
atomics.

**The turn** (the logic of `conversation.js` 94-188):
1. The collector ends an utterance → owner: if no turn runs, a turn starts; if one runs and is still THINKING
   (nothing audible yet), it is cancelled and dropped, and its heard text is carried over into the new one.
2. Worker: recognition (`TranscribeExpecting` with the expected languages); empty text → no turn (noise on a call
   gets no reply, as `LlmBot.cpp` 798).
3. Worker: `Respond` → pieces → `CSentenceSplitter` → a queue of pieces; a second worker synthesises them in order
   into a `CPcmStreamConverter` to `outputRate` → the ring. The first piece may end at a clause.
4. Audio thread: `ReadOutput` takes from the ring and records, per piece, the output position where it started.
5. End: the answer is heard in full → `OnAnswerHeard( id, full, false )`.

**Barge in** (two steps, so the bot's own voice coming back does not cut it off):
- *Pause*: while SPEAKING, voice for `bargeInMs` at `bargeInLevelDb` or louder → `ReadOutput` returns silence; the
  ring and the work continue.
- *Confirm*: the utterance ends and is recognised. Text that is not an echo (5.4) → the turn is cancelled (token,
  ring flushed by the audio thread), `OnAnswerHeard( id, pieces started before the pause minus outputLatencyMs,
  true )` (as `conversation.js` 87-89), and the utterance starts the next turn. Empty or echo → the pause ends and
  speech resumes where it stopped.
- `bargeInMode` setting: `pause` (default) or `stop` (flush at once, as the voice page does).

**Errors.** Recognition fails: listener error, notice "notHeard" spoken when synthesis works. `Respond` fails:
"noAnswer" spoken. Synthesis fails: `OnConversationError( STAGE_SYNTHESIS )`, the rest of the answer is not spoken;
the application posts it as text. Notices are short fixed phrases per language, synthesised once at `Start()` and
kept as PCM, so they play even when the engine went down after that.

---

## 4. The speaking side of a call in gucefWEB

### 4.1 SDP answer

`SWebRtcAnswerSettings` gains:

```cpp
UInt32 sendSsrc;            /**< 0: the answer does not send (recvonly) */
CORE::CString cname;        /**< random 16 characters per call */
CORE::CString streamId;     /**< msid stream id, random */
CORE::CString trackId;      /**< msid track id, random */
```

`CWebRtcSdp::BuildAnswer` writes, for the accepted audio section:
- the direction from the offer's: offer `sendrecv` → `sendrecv` (with a sender) or `recvonly`; `recvonly` → `sendonly`
  (with a sender) or `inactive`; `sendonly` → `recvonly`; `inactive` → `inactive`;
- when it sends: `a=msid:<streamId> <trackId>` and `a=ssrc:<sendSsrc> cname:<cname>` (and `a=ssrc:<ssrc> msid:...`
  for older parsers); the `msid` is what Element needs (1.1); the SSRC lets the browser map the packets to the
  section without the MID header extension, which the endpoint does not send;
- `a=fmtp:<pt> minptime=10;useinbandfec=1;stereo=0;sprop-stereo=0`; `a=ptime:20`.

Identifiers are random per call (`RandomToken`, `CRandom`), never derived from the bot or the person.

### 4.2 Endpoint

```cpp
/** What a call reports; unchanged, plus: */
class IWebRtcAudioSink { ... virtual void OnWebRtcSendReady( UInt32 sessionId, UInt32 ssrc ) {} };

class CWebRtcEndpoint
{
    public:
    /** 'canSend' makes the answer sendrecv with a fresh SSRC (GetSendSsrc()); without it the answer is recvonly */
    UInt32 AcceptOffer( const CString& offerSdp, IWebRtcAudioSink* sink, bool canSend, CString& answerSdp, CString& error );
    /** 0 when the call does not send */
    UInt32 GetSendSsrc( UInt32 sessionId ) const;
    /**
     *  Pulse generator thread only. Protects an RTP packet (header of 12 bytes, SSRC of the call) and sends it to the
     *  caller. False, and nothing sent, when: the call is unknown, not connected, does not send, its consent expired,
     *  the SSRC or payload type is not the call's, the packet is over 1200 bytes, or the call's rate cap is reached.
     */
    bool SendRtp( UInt32 sessionId, const UInt8* rtpPacket, UInt32 size );
    /** Consent: media stops when no valid check came for this long (default 30 s, RFC 7675) */
    void SetConsentTimeoutInSecs( UInt32 secs );
};
```

- **Packets.** The caller makes the RTP packet (`CRtpVoicePacketCodec::Write()` of a `CVoiceFrame` from
  `CVoiceSender`); the endpoint checks it with `CRtpHeader::Read()`, copies it into a buffer with room for the tag,
  `CSrtpContext::Protect()` with `session.sending` (`gucefWEB_CWebRtcEndpoint.h` 151), `SendPacketTo( session.remote )`.
  Sequence numbers and timestamps are the sender's (`CVoiceSender`: sequence per sent frame, timestamp from the stream
  position at 48 kHz, marker after a gap; `gucefAUDIO_CVoiceSender.h` 89-100).
- **Threading.** `SendRtp` runs on the endpoint's pulse generator thread, as everything of the endpoint
  (`gucefWEB_CWebRtcEndpoint.h` 97: "Everything runs from the pulse generator"); `CSrtpContext` is not thread safe
  (`gucefWEB_CSrtpContext.h` 50-55). The hub moves the endpoint to a pulse generator of its own thread (5.1), so 20 ms
  pacing does not wait for Matrix work on the application thread.
- **Pacing** is the caller's (5.1); the endpoint only caps: at most 100 packets per second per call (a token bucket),
  which also bounds what a confused caller can make the bot send.
- **Consent.** `SSession` gets `lastConsentTicks`, set by every valid check (`OnStun`, `.cpp` 372); `SendRtp` refuses
  after the timeout, and a call without consent closes as `STATE_CLOSED` ("the peer stopped confirming"). The remote
  address changes only through an integrity checked request (`.cpp` 373-378), whose password went only through the
  Matrix signalling: a third party cannot redirect the bot's audio without it.
- **SRTP.** One key per direction per call from DTLS; the sending context is used for one SSRC only. Sequence numbers
  roll over after 65536 packets, about 22 minutes at 50 packets per second: the rollover counter of `Protect()` must
  hold over it (a test with a sender starting at 65500, section 7). No packet is ever sent unprotected; RTCP is not sent
  at all, since `CSrtpContext` has no SRTCP (`gucefWEB_CSrtpContext.h` 50-55, 76-82).
- **RTCP.** Incoming RTCP stays dropped (`.cpp` 435-438). Sender reports are not needed to play audio **(unverified,
  live check)**; if Element Web does not play, or the call is closed for lack of RTCP, a later package adds SRTCP
  (RFC 3711 3.4, index with the E bit) to `CSrtpContext` and a sender report every 5 s.
- **Datagram size.** Opus at 24 to 32 kbit/s in 20 ms frames is 60 to 80 bytes; with header and tag well under 1200.

---

## 5. The hub

### 5.1 The media path of one call

```
 caller -- SRTP --> CWebRtcEndpoint --OnWebRtcAudio--> CBotCall: Opus decode 16 kHz
                       (media thread)                     --> CSpokenConversation::ProcessInput
                                                       every 10 ms tick on the media thread:
                                                          ReadOutput 48 kHz --> CVoiceSender (headless feed)
                                                          --> PopFrame --> CRtpVoicePacketCodec::Write
 caller <-- SRTP -- CWebRtcEndpoint::SendRtp <-------------
 workers (pool):  recognizer backend, CLlmBot responder (ChatStream), synthesizer backend --> output ring
 application thread: CLlmBot timer --> CSpokenConversation::Pulse --> chat posts, memory, call state
```

- **Media thread.** `main.cpp` makes a pulse generator driven by a thread of its own and gives it to the endpoint
  instead of the global one (`main.cpp` 500). **(unverified)** whether CORE has a ready "pulse generator on its own
  thread" helper; `CDRNNode` runs its own thread (`gucefDRN_CDRNNode.h` 293-331, `CDRNNodeSettings::ownThread`), and
  a task of the hub's pool that pulses the generator every millisecond is the fallback. Endpoint callbacks to the bot
  (`OnCallConnected`, `OnCallOver`) are then on the media thread: `CBotCall` queues them and the bot's timer delivers
  them, as `m_overCalls` already does for one of them (`LlmBot.cpp` 487-495).
- **Encoding.** `CVoiceSender` with codec `opus`, 48 kHz mono, 20 ms, 24 kbit/s, in-band FEC, expected loss 5%,
  payload type the offer's Opus type, SSRC `GetSendSsrc()` (`CVoiceSenderConfig::SetStreamId`, `..._CVoiceSenderConfig.h`
  114), redundancy 0 (RED is not negotiated), transmit mode voice activated. Fed headless: `PrepareForCapture()`
  once, then `OnCapturedAudio( block, frames, info )` with `info.firstFrame` the media clock position (frames since
  the call connected, from `MT::PrecisionTickCount()`), `info.voiceActive = conversation.IsSpeaking()`.
  `PopFrame()` right after, on the same thread. While the bot is silent nothing is sent: the timestamps jump with the
  clock and the next talkspurt has the marker, which is how a browser expects discontinuous transmission. **(unverified,
  `mcp-speech.md` WP0 point 5)** that `CVoiceSender` works without an engine; WP-V2 tests it and, if not, adds a
  small `CVoicePcmSender` to gucefAUDIO instead.
- **Pacing.** A 10 ms timer on the media thread; each tick feeds every 20 ms frame that is due by the clock (catching
  up at most 3 frames after a stall, dropping older ones), so the send rate follows the wall clock, not the tick.
- **Resampling.** Synthesis delivers 44.1 kHz float (ZONOS), 22.05 kHz float (Piper) or 24 kHz 16 bit (OpenAI):
  `CPcmStreamConverter` to 48 kHz on the synthesis worker, so the media thread only encodes.

### 5.2 `CBotCall` and `CLlmBot`

- `CBotCall` keeps its decode (`CBotCall.cpp` 147-178), loses the collector (it is in the conversation), and owns the
  `CVoiceSender` and the conversation. It implements nothing of chat.
- `CLlmBot` implements `ISpokenConversationResponder` and `ISpokenConversationListener` per call:
  - The call's turns go into the **same conversation** as the private chat (`call.conversationKey`), so the person can
    type and talk about the same thing; `Respond` runs `ChatStream()` with the system prompt for a call (5.3) and the
    history, and passes the text pieces on; usage counting and the daily limit as for typed messages.
  - `OnAnswerHeard` puts what was heard into the history (with " ... (interrupted)" when cut), not what was written:
    the model must not believe it said what the person never heard.
  - `OnHeard` / `OnAnswerWritten`: with `callTranscript` on (default), "I heard: ..." and the answer are posted in the
    chat, as the hub does for calls without a voice; the conversation's busy rule for recordings (`LlmBot.cpp` 610-613) does not apply to a
    call, whose turns are serialised by the conversation itself.
  - `OnConversationError( STAGE_SYNTHESIS )`: the answer is posted as text with "(I could not speak this)".
- `ChatStream()` in `LlmVendorClient`: `stream: true` for the OpenAI style vendors (deltas in
  `choices[0].delta.content`, usage with `stream_options.include_usage` where the vendor takes it) and the Anthropic
  Messages stream (`content_block_delta` text deltas, `message_delta` usage); SSE read with `WEB::CSseEventReader`
  over a `responseBodySink`; the token cancels it. `llamacpp` keeps `enable_thinking` false for calls (the voice page's
  `VOICE_LLM_EXTRA`, `voice/lib.sh` 21). Until `ChatStream` exists the responder calls `Chat()` and passes the whole
  answer as one piece: the first call works without it, only slower.
- Greeting: at `OnCallConnected`, after DTLS: the bot's `voice.greeting` ("Hello, this is Jarvis.") is spoken; it was
  synthesised at the first call and kept per bot. The text "I'm listening..." (`LlmBot.cpp` 481) becomes "I'm
  listening; I answer by voice and write it here too." for a speaking bot.
- Commands while in a call: `!stop` in the chat interrupts the speech (`Interrupt()`), `!reset` as in a chat.
- Limits: `voice.maxCallMinutes` (default 30): the bot says goodbye and hangs up; at most 2 calls per bot stay
  (`LlmBot.cpp` 404); a call is refused when neither recogniser nor synthesiser can be created.

### 5.3 Settings

Hub level (`hub.json`), the engines (secrets from environment variables, as today):

```json
"stt": { "backend": "openai", "baseUrl": "http://speaches.stt.svc.cluster.local:8000/v1",
         "model": "Systran/faster-whisper-small", "apiKeyEnv": "", "language": "", "timeoutSecs": 120, "echoTranscript": true },
"tts": { "backend": "zonos", "baseUrl": "http://tts.tts.svc.cluster.local:8000/v1", "timeoutSecs": 60 },
"calls": { "enabled": true, "udpPort": 30510, "announcedAddress": "192.168.1.20" }
```

`stt.backend` defaults to `openai`, so a configuration of today keeps working. `stt` and `tts` are read into
`SPEECH::CSpeechEngineSettings`.

Per bot, `voice` (absent: the bot hears calls and answers in text):

```json
"voice": { "speak": true, "voice": "Rupert", "language": "", "english": "en-GB", "languages": "en,nl",
           "greeting": "Hello, this is {name}.", "bargeIn": "pause", "bargeInMs": 300, "endOfTurnMs": 700,
           "callTranscript": true, "maxCallMinutes": 30, "callSystemPrompt": "" }
```

An empty `callSystemPrompt` gives the bot's system prompt with the spoken rules added ("Everything you write is read
aloud: plain spoken sentences, no Markdown, lists, emojis or code; one to three short sentences unless asked for more;
answer in the language the person speaks"), so any bot can be called; jarvis has the voice page's prompt as its own.

### 5.4 Echo of the bot's own voice

- The caller's browser cancels echo (getUserMedia defaults); on a phone held to the ear there is little to cancel.
- On a loudspeaker some of the bot comes back. Barge in is a pause, not a stop (3.6), so an echo costs a short gap,
  not the answer.
- The echo guard: an utterance that started while speech was sent is compared with the text of the pieces sent from
  1 s before its start to its end; when 60% or more of its words (case and punctuation folded) are among them, it is
  an echo: dropped, and the pause ends.
- Not done: running `CAcousticEchoCanceller` on the caller's audio with the sent speech as reference. The delay over
  the network varies by tens of milliseconds within a call and the canceller is built around a capture device clock
  (`gucefAUDIO_CAcousticEchoCanceller.h` 102-129). A later option when the guard is not enough.

### 5.5 Image and configuration under `infra/k3s`

- **Image** (`irc/hub/build-image.sh` 63-65): stage also `libspeechpluginOPENAI.so` and `libspeechpluginZONOS.so`;
  gucefSPEECH, pluginglueOPENAI and the DRNUTILS stack (`mcp-speech.md` decision 9: gucefSPEECH links it) come in
  as libraries of the program **(unverified)** that `stage.sh` follows the library dependencies of the staged files;
  `check_libs.sh` fails the build otherwise. The hub loads the plugins with `LoadPluginFromModuleDir` (`main.cpp`
  134-145); a missing plugin turns speaking off with a log line, as the Opus plugin turns calls off (`main.cpp` 494-497).
- **Memory**: the limit of 256 Mi (`matrix/hub/deployment.yaml.tmpl`) holds per call about 4 MB (output ring of
  20 s at 48 kHz float, Opus state, buffers); unchanged.
- **`matrix/lib.sh`**: `MATRIX_TTS=auto|enabled|none` with `matrix_tts_settings` as `matrix_stt_settings` (135-151):
  `auto` uses `tts.tts` when the Service exists. `MATRIX_CALLS=auto` keeps its rule (on with STT); speaking is on per
  bot when TTS is there and the bot has a `voice`.
- **Jarvis**: `MATRIX_BOTS` default gains `jarvis` (`matrix/lib.sh` 37). The voice settings of the voice page move
  from `voice/lib.sh` 11-21 into `infra/k3s/chathub/voice-defaults.sh`, sourced by `voice/lib.sh` and
  `matrix/lib.sh`, so the page and the bot are one assistant: name, voice `Rupert`, English `en_gb`, languages
  `en,nl`, prompt, 600 tokens. `chathub/bot-defaults.sh` gains `jarvis:VENDOR llamacpp`, `jarvis:BASE_URL` the
  llama-server, `jarvis:DISPLAY_NAME "Jarvis, the voice assistant of this home"`, `jarvis:MAX_TOKENS 600`.
- **Network**: the hub pod reaches `tts.tts:8000` (ClusterIP; no NetworkPolicy found in `tts/`, `stt/`, `matrix/`).
  The call port stays a hostPort UDP 30510 on the hub's node; the phone reaches `MATRIX_CALLS_ADDRESS` directly
  (home network or a VPN; no TURN).
- **Matrix itself is not deployed.** `matrix/setup.sh` needs `MATRIX_HOST` and, for phones, `MATRIX_TLS_ISSUER`;
  `MATRIX_SERVER_NAME` is permanent (`config.env.example`). Section 9.

---

## 6. Latency

From the end of the person's speech to the first sound of the answer. Target: **1.5 s** with the engines on the media
GPU and the local model idle, comparable with the voice page's measured 1.3 to 1.5 s (`voice/README.md`), which has a
turn detector the hub does not; **2.5 s** acceptable.

| Stage | Budget | Notes and what decides it |
|---|---|---|
| End of turn (silence that ends it) | 700 ms | `endOfTurnMs`; the voice page waits less when its turn model judges a sentence finished. Lower it after measuring |
| Utterance to recogniser (WAV, HTTP in cluster) | 20 ms | |
| Recognition, 3 s of speech | 200 ms GPU (large-v3-turbo), 600 ms CPU (small) | **(unverified)**: measured per turn; `TranscribeExpecting` retries double it for an unexpected language |
| Model, first token | 300 ms | idle llama-server; a busy one queues the turn (one request at a time, `voice/README.md`) |
| First piece complete (first clause, 30 chars) | 250 ms | token rate of the model |
| Synthesis, first block | 250 ms | ZONOS on the GPU **(unverified)**; Piper faster |
| Resample, encode, pacing | 30 ms | one 20 ms frame plus a tick |
| Network and browser jitter buffer | 80 ms | LAN; `jitterBufferDelay` in webrtc-internals |
| **Total** | **1.83 s** | without `ChatStream`: plus the whole answer's writing time |

Measured per turn and logged on one line without text (`CSpokenTurnMetrics`, the names of `conversation.js` 99-145 so
the page and the bot compare): `endpointMs` (end of voice to utterance), `transcriptMs`, `firstTokenMs`,
`firstSentenceMs`, `firstSpeechByteMs`, `firstPacketMs` (first RTP of the answer sent), `doneMs`; per call: packets
sent, frames dropped by pacing, barge ins (confirmed, resumed), echoes dropped, engine errors. In the browser
(`chrome://webrtc-internals`): inbound audio `jitterBufferDelay`, `concealedSamples`, `packetsLost`, and the audio
level, to confirm the bot is played.

---

## 7. Tests

Unit and loopback tests run without engines, Matrix or a network beyond loopback.

**gucefSPEECH_TestApp** (new):
- `CSpeakableText`: code fences, links, list and heading marks, emphasis, emoji, Dutch and English text unchanged.
- `CSentenceSplitter`: abbreviations (`dr.`, `e.g.`, `bijv.`), numbered lists, decimal numbers, the first clause,
  the maximum, UTF-8 never cut, the same pieces whatever the delta sizes (push character by character and all at
  once).
- `CSpeechLanguage`: normalising; the retry picks the most confident expected language with a stub recognizer.
- `CSpokenConversation` with stub backends registered in the factories and a stub responder, a synthetic input of
  tone bursts and silence, on a simulated clock: a turn runs in order; the greeting comes first; barge in pauses and
  resumes on an echo (stub transcript equals the spoken text) and stops on real speech, with `OnAnswerHeard` holding
  only the pieces started before the pause; a turn interrupted while THINKING is dropped and carried over; errors at
  each stage give the right callback and notice; `Stop()` during synthesis returns within 100 ms; `ReadOutput` and
  `ProcessInput` allocate nothing after `Start()` (allocation counter of the test framework **(unverified)** that one
  exists; otherwise a check of the vector capacities).
- The glue and plugins, against a **fake engine HTTP server** on `WEB::CHTTPServer` (as `CFakeHttpServer` of
  `tests/gucefChatHub_TestApp/include/TestChatHubSupport.h` 78-107 and `CFakeLlamaServer` of
  `tests/gucefMcpLocalLlm_TestApp/src/TestMcpLocalLlm.cpp` 489-548): the multipart fields sent; `verbose_json` with
  noise segments filtered; HTTP errors and timeouts as error kinds; `pcm` as float32 in blocks of odd sizes (a sample
  split over two blocks) with `X-Audio-Sample-Rate`; ZONOS `language` mapping and `/v2/speakers` with a Piper voice;
  a cancel during a slow stream ends the request within one block and the fake sees the connection close.

**gucefAUDIO_TestApp**: the moved collector tests (from `TestChatHubVoice.cpp` 589); `CPcmStreamConverter` block by
block equals whole buffer within the resampler's tolerance, lengths for 44.1 → 48 kHz and 22.05 → 48 kHz; the headless
`CVoiceSender` feed: timestamps follow `firstFrame`, marker after a gap, nothing sent while not voice active.

**gucefWEB_TestApp** (`TestWebRtc.cpp`): the answer for each offer direction, with `a=msid`, `a=ssrc` and its
`cname` when sending; a loopback call where `CTestBrowser` (173-317) also decrypts what the endpoint sends: the SSRC
of the answer, continuous sequence numbers, Opus payloads; `SendRtp` refuses before DTLS, a wrong SSRC, an unknown
call, a packet over 1200 bytes, the 101st packet in a second, and after consent expired; a sender starting at sequence
65500 sends 100 packets that all decrypt (rollover).

**gucefChatHub_TestApp** (`TestChatHubVoice.cpp`): `CTestCaller` (277) extended to receive: decrypt, Opus decode and
measure the level of the bot's audio. Against fake STT, fake LLM (SSE stream) and fake TTS (a sine as streamed float
PCM): the greeting is heard after connect; a spoken question gets "I heard" and the answer in the chat and the sine on
the call; speaking during the answer stops the bot's packets within 100 ms and the fake TTS sees its request closed;
with TTS down the answer is posted as text and the call stays; a bot without `voice` behaves as today; the Matrix
answer has `a=msid` and no `sdp_stream_metadata`; settings without `stt.backend` still load.

**Only a live call verifies**: that Element Web `v1.12.36` (desktop browser, and in a phone's browser) makes a legacy
call in a chat of two and **plays** the bot (the `msid` and no-RTCP assumptions); Element Classic on Android, as
installed; the path from a phone over Wi-Fi and over a VPN to the node's UDP port; echo with a loudspeaker; latency
numbers with the real engines and model; a call longer than 22 minutes (sequence rollover in a real browser); what
Element does on hold or with `m.call.negotiate` (not answered by the hub).

---

## 8. Work packages

For the implementer: Claude writes every interface (headers) before a package goes to the local model, and reviews the
diff. New modules and files get build files from `ModuleInfo.xml` and a ProjectGenerator run in a scratch worktree
(`CLAUDE.md`). Build and test with `run_and_digest`. Nothing is committed without the maintainer. Marks: **[S]**
security relevant, **[D]** design critical; both stay with the reviewing model (write it, or review all of it).

Ordered for the earliest working call with speech: the first call (milestone M1) needs WP-V1 to WP-V7 and answers
after the whole answer is written; WP-V8 makes it fast; the rest follows.

| WP | Content | Interface (exact, written first) | Depends | Mark |
|---|---|---|---|---|
| V1 | gucefWEB send path: SDP answer fields and directions (4.1), `AcceptOffer( ..., canSend, ...)`, `GetSendSsrc`, `SendRtp`, consent, rate cap; tests of section 7 gucefWEB | 4.1, 4.2 | - | **S**, Claude writes `SendRtp` and consent; SDP writing to the local model |
| V2 | gucefAUDIO: move `CUtteranceCollector` (with `CWavAudioCodec`, start position, speaking frames), `CPcmStreamConverter`, headless `CVoiceSender` test (or `CVoicePcmSender` if it fails); hub uses the moved collector | 3.5 | - | local model; the headless verdict reviewed |
| V3 | gucefSPEECH module: `ModuleInfo.xml` (CORE, MT, COMCORE, AUDIO, DRNUTILS), `CSpeechGlobal`, types, backend interfaces and factories, `CSpeakableText`, `CSentenceSplitter`, `CSpeechLanguage`; `tests/gucefSPEECH_TestApp` | 3.1-3.3 | V2 (AUDIO types) | **D** (interfaces, the remote fit of decision 6); helpers to the local model |
| V4 | gucefWEB `CHttpMultipartFormData`; `pluginglueOPENAI` with `CPcmStreamBodySink`; `speechpluginOPENAI`; the response head question of 3.4; fake engine server tests | 3.4 | V3 | **D** for the stream sink and cancel; the rest local model |
| V5 | `speechpluginZONOS` | 3.4 | V4 | local model |
| V6 | gucefSPEECH `CSpokenConversation` with its tests | 3.6 | V3, V2 | **D** (threads, barge in, what was heard): Claude writes the state machine; tests to the local model |
| V7 | Hub wiring: media thread, `CBotCall` with sender and conversation, `CLlmBot` responder and listener (with `Chat()` as one piece), settings `stt.backend`, `tts`, `voice`, greeting, `!stop`, transcript posts, `SpeechToText.*` removed (recogniser backend), README; chat hub tests | 5.1-5.3 | V1, V4-V6 | **D** and **S** for the thread hand over and the callbacks; settings and tests to the local model |
| V7b | `infra/k3s`: image plugins, `MATRIX_TTS`, `chathub/voice-defaults.sh`, jarvis defaults, hub.json rendering; `irc/hub` tests if present | 5.5 | V7 | local model, reviewed against the public repo rule (no names, hosts or tokens) |
| M1 | Deploy Matrix (needs section 9), call jarvis from Element Web, then Element Classic; the live checks of section 7 | - | V7b | maintainer with Claude |
| V8 | gucefWEB `CSseEventReader`; `LlmVendorClient::ChatStream` (OpenAI style, Anthropic); the responder streams | `ChatStream( settings, system, turns, ILlmDeltaSink&, cancel, result )` | V7 | local model; the Anthropic event handling reviewed |
| V9 | Latency: metrics line, a measurement run per section 6, tune `endOfTurnMs`, `bargeInMs`, first clause length | - | M1, V8 | Claude |
| V10 | Only if M1 shows the need: SRTCP and sender reports in `CSrtpContext` and the endpoint | RFC 3711 3.4 | M1 | **S** |
| V11 | When `gupSpeechService` exists (`mcp-speech.md` WP3, WP4): the `remote` backends in gucefSPEECH; the hub's `stt`/`tts` switched to it | 3.2 | `mcp-speech.md` WP3 | **D** |

V1, V2 and V3 can run in parallel. `mcp-speech.md` WP3 builds the service on the same gucefSPEECH; V3 to V5 are its
engine part, so that work package shrinks to the contract, the service and the client.

---

## 9. Questions for the maintainer

1. **The Matrix host.** `MATRIX_HOST` (a DNS name pointing at the node, or the `nip.io` default), and whether
   `MATRIX_SERVER_NAME` is that name (permanent once the server has run). And `MATRIX_TLS_ISSUER`: a ClusterIssuer that
   can issue for that name. Calls need a secure context in the browser and phones need a certificate they trust;
   without one only a desktop browser that was told to accept the self-signed certificate can call.
2. **Calling from the phone.** Element X calls through Element Call (MatrixRTC with a LiveKit server) and cannot
   call the bot; Element Classic makes the legacy calls the bot answers but leaves the stores on 31.12.2026 (installed
   copies keep working). Choose: (a) Element Classic as installed on the family's phones plus Element Web in the
   phone's browser (recommended for the first phase); (b) additionally, later, a MatrixRTC participant in the
   hub (it joins a LiveKit room as a WebRTC client with full ICE and the LiveKit signalling): a separate design and a
   LiveKit deployment, worth it only if Element X is the family's app.
3. **Reach outside the home.** The phone must reach the node's UDP port 30510 directly. Is the home network enough,
   with a VPN as the way from outside, or is a TURN server wanted
   (the bot's endpoint would then also need to handle relayed candidates, which ICE lite does with no change, but the
   TURN server needs its own deployment and credentials)?

---

## 10. Unverified

Checked in the work packages or the live acceptance: that Element Web `v1.12.36` uses legacy calls in a chat of two
without Element Call settings; that the browser plays the bot without RTCP; that `CVoiceSender` works fed headless;
whether `CHTTPClient` gives the response head before the body sink is written; a CORE helper for a pulse generator on
its own thread; that `stage.sh` follows library dependencies; recognition and synthesis latencies of section 6; an
allocation counter in the test framework. The `msid` and metadata behaviour is from the matrix-js-sdk source of its
development branch, not from the release inside Element Web `v1.12.36`; the Element Classic end date is from Element's
documentation for its server suite customers and may differ for the public app.
