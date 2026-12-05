/*
 *  gucefSPEECH: GUCEF module providing speech recognition and speech synthesis
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

#ifndef GUCEF_SPEECH_SPEECHTYPES_H
#define GUCEF_SPEECH_SPEECHTYPES_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <vector>

#ifndef GUCEF_MT_CTATOMIC_H
#include "gucefMT_CTAtomic.h"
#define GUCEF_MT_CTATOMIC_H
#endif /* GUCEF_MT_CTATOMIC_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_CORE_CICONFIGURABLE_H
#include "gucefCORE_CIConfigurable.h"
#define GUCEF_CORE_CICONFIGURABLE_H
#endif /* GUCEF_CORE_CICONFIGURABLE_H ? */

#ifndef GUCEF_AUDIO_ETYPES_H
#include "gucefAUDIO_ETypes.h"
#define GUCEF_AUDIO_ETYPES_H
#endif /* GUCEF_AUDIO_ETYPES_H ? */

#ifndef GUCEF_SPEECH_MACROS_H
#include "gucefSPEECH_macros.h"
#define GUCEF_SPEECH_MACROS_H
#endif /* GUCEF_SPEECH_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CString CString;

/*-------------------------------------------------------------------------*/

enum ESpeechError
{
    SPEECHERROR_NONE = 0 ,
    SPEECHERROR_CANCELLED    ,      /**< the caller stopped it: the cancel token, or a sink that said stop */
    SPEECHERROR_UNREACHABLE  ,      /**< the engine cannot be reached */
    SPEECHERROR_REFUSED      ,      /**< the engine refused the request: credentials, a voice or model it does not have */
    SPEECHERROR_TOO_LARGE    ,      /**< more input than the engine takes */
    SPEECHERROR_UNSUPPORTED  ,      /**< a format or feature the backend or the sink does not have */
    SPEECHERROR_ENGINE       ,      /**< the engine failed, or its answer makes no sense */
    SPEECHERROR_TIMEOUT             /**< the engine took longer than the settings allow */
};

/*-------------------------------------------------------------------------*/

/** Shared by the caller of a blocking operation and the backend that carries it out: set once, read from any thread */
class GUCEF_SPEECH_EXPORT_CPP CSpeechCancelToken
{
    public:

    CSpeechCancelToken( void );
    ~CSpeechCancelToken();

    void Cancel( void );

    bool IsCancelled( void ) const;

    private:

    CSpeechCancelToken( const CSpeechCancelToken& src );               /**< not implemented */
    CSpeechCancelToken& operator=( const CSpeechCancelToken& src );    /**< not implemented */

    MT::CTAtomic< bool > m_cancelled;
};
typedef CORE::CTSharedPtr< CSpeechCancelToken, MT::CMutex > TSpeechCancelTokenPtr;

/** A token that is not cancelled yet */
GUCEF_SPEECH_EXPORT_CPP TSpeechCancelTokenPtr MakeSpeechCancelToken( void );

/** Whether the token is there and cancelled: a NULL token is never cancelled */
GUCEF_SPEECH_EXPORT_CPP bool IsSpeechCancelled( const TSpeechCancelTokenPtr& token );

/*-------------------------------------------------------------------------*/

/**
 *  How to reach one speech engine, and the backend that talks to it. An application reads one for recognition and one
 *  for synthesis from its settings. In a data tree: attributes "backend", "baseUrl", "model", "apiKeyEnv" (the
 *  environment variable that holds the key; the key itself is never in a settings file), "connectTimeoutSecs",
 *  "timeoutSecs", "maxAudioBytes" and a child "extra" whose attributes are fields the backend adds to its requests.
 *  An attribute that is not there keeps its value.
 */
class GUCEF_SPEECH_EXPORT_CPP CSpeechEngineSettings : public CORE::CIConfigurable
{
    public:

    CString backend;                    /**< factory name of the backend: "openai", "zonos", ... */
    CString baseUrl;                    /**< up to and including the API version, without the last slash */
    CString apiKeyEnv;                  /**< the environment variable with the key; empty: no authentication */
    CString apiKey;                     /**< read from apiKeyEnv by LoadConfig(); never saved, never logged */
    CString model;                      /**< empty: not sent, or the backend's default */
    UInt32 connectTimeoutInMs;          /**< 5000 */
    UInt32 timeoutInMs;                 /**< a whole request; 120000 */
    UInt32 maxAudioBytes;               /**< recognizer input that is larger is refused before it is sent; 25 MiB */
    CORE::CValueList extra;             /**< request fields of the backend */

    CSpeechEngineSettings( void );
    CSpeechEngineSettings( const CSpeechEngineSettings& src );
    CSpeechEngineSettings& operator=( const CSpeechEngineSettings& src );
    virtual ~CSpeechEngineSettings() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SaveConfig( CORE::CDataNode& config ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool LoadConfig( const CORE::CDataNode& config ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;
};

/*-------------------------------------------------------------------------*/

/** A stretch of recognised speech */
struct GUCEF_SPEECH_EXPORT_CPP CSpeechSegment
{
    UInt32 startInMs;
    UInt32 endInMs;
    CString text;
    Float32 confidence;                 /**< mean log probability; UnknownConfidence when the engine does not say */

    CSpeechSegment( void );
};
typedef std::vector< CSpeechSegment > TSpeechSegmentVector;

/** The confidence of a result the engine gives no confidence for: below every real one */
static const Float32 UnknownSpeechConfidence = -1000000.0f;

/*-------------------------------------------------------------------------*/

class GUCEF_SPEECH_EXPORT_CPP CSpeechRecognitionRequest
{
    public:

    CORE::CDynamicBuffer audio;         /**< an encoded audio file in memory: WAV, FLAC, OGG, MP3, ... */
    CString fileName;                   /**< with the extension that tells the format */
    CString mimeType;
    CString language;                   /**< ISO 639-1; empty: the engine detects it */
    CORE::CString::StringVector expectedLanguages;  /**< detect among these, see CSpeechLanguage::TranscribeExpecting() */
    CString model;                      /**< empty: the model of the engine settings */
    CString prompt;                     /**< words and names to expect */
    bool wantSegments;

    CSpeechRecognitionRequest( void );
};

class GUCEF_SPEECH_EXPORT_CPP CSpeechRecognitionResult
{
    public:

    CString text;                       /**< trimmed; empty for silence or noise only */
    CString language;                   /**< ISO 639-1 as detected; empty when the engine does not say */
    UInt32 durationInMs;                /**< of the audio; 0 when the engine does not say */
    Float32 confidence;                 /**< mean log probability weighted by length */
    TSpeechSegmentVector segments;      /**< when asked for */
    ESpeechError errorKind;
    CString error;                      /**< for logs and people; never holds the transcript */

    CSpeechRecognitionResult( void );

    void Clear( void );

    /** Sets errorKind and error and returns false */
    bool Fail( ESpeechError kind, const CString& reason );
};

/*-------------------------------------------------------------------------*/

/** PCM as a synthesizer delivers it, interleaved */
struct GUCEF_SPEECH_EXPORT_CPP CSpeechPcmFormat
{
    UInt32 sampleRate;
    UInt32 channels;
    AUDIO::TSampleType sampleType;

    CSpeechPcmFormat( void );

    bool IsValid( void ) const;
};

class GUCEF_SPEECH_EXPORT_CPP CSpeechSynthesisRequest
{
    public:

    CString text;                       /**< one piece: a sentence or a few; a backend does not split */
    CString voice;                      /**< a name of ListVoices(); empty: the backend's default */
    CString language;                   /**< ISO 639-1 with an optional region ("en-GB"); the backend maps it */

    CSpeechSynthesisRequest( void );
};

class GUCEF_SPEECH_EXPORT_CPP CSpeechSynthesisResult
{
    public:

    CSpeechPcmFormat format;
    UInt64 frames;                      /**< delivered to the sink */
    CString voiceUsed;                  /**< may differ from the asked one */
    UInt32 firstBlockInMs;              /**< from the request to the first PCM block */
    ESpeechError errorKind;
    CString error;

    CSpeechSynthesisResult( void );

    void Clear( void );

    bool Fail( ESpeechError kind, const CString& reason );
};

/*-------------------------------------------------------------------------*/

struct GUCEF_SPEECH_EXPORT_CPP CSpeechVoiceInfo
{
    CString name;                       /**< what CSpeechSynthesisRequest::voice takes */
    CString id;                         /**< the engine's identifier; may equal the name */
    CString kind;                       /**< "builtin", "cloned", "trained"; empty when unknown */
    CORE::CString::StringVector languages;
    bool isDefault;

    CSpeechVoiceInfo( void );
};
typedef std::vector< CSpeechVoiceInfo > TSpeechVoiceInfoVector;

/*-------------------------------------------------------------------------*/

/** What a recognizer backend accepts */
struct GUCEF_SPEECH_EXPORT_CPP CSpeechRecognizerCapabilities
{
    UInt32 maxAudioBytes;               /**< 0: no limit known */
    bool segments;
    bool prompt;
    bool languageDetection;

    CSpeechRecognizerCapabilities( void );
};

struct GUCEF_SPEECH_EXPORT_CPP CSpeechSynthesizerCapabilities
{
    bool streaming;                     /**< speech arrives while it is made */
    bool clonedVoices;
    UInt32 maxTextBytes;                /**< 0: no limit known */

    CSpeechSynthesizerCapabilities( void );
};

/** What a probe of an engine found */
struct GUCEF_SPEECH_EXPORT_CPP CSpeechEngineStatus
{
    bool reachable;
    CORE::CString::StringVector models;
    CString detail;                     /**< why it is not reachable, or what it says about itself */

    CSpeechEngineStatus( void );
};

/*-------------------------------------------------------------------------*/

/** Where synthesised speech goes, block by block, on the thread that called Synthesize() */
class GUCEF_SPEECH_EXPORT_CPP ISpeechPcmSink
{
    public:

    virtual ~ISpeechPcmSink();

    /** Once, before the first block. False: the sink does not take the format (SPEECHERROR_UNSUPPORTED) */
    virtual bool OnSpeechFormat( const CSpeechPcmFormat& format ) = 0;

    /** Whole frames only: a backend keeps a partial sample or frame for the next block. False: stop (SPEECHERROR_CANCELLED) */
    virtual bool OnSpeechPcm( const void* interleaved, UInt32 frameCount ) = 0;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_SPEECHTYPES_H ? */
