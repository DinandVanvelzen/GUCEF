/*
 *  speechpluginZONOS: ZONOS speech synthesizer backend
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

#ifndef GUCEF_SPEECHPLUGIN_ZONOS_CZONOSSPEECHSYNTHESIZER_H
#define GUCEF_SPEECHPLUGIN_ZONOS_CZONOSSPEECHSYNTHESIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHSYNTHESIZER_H
#include "pluginglueOPENAI_COpenAiSpeechSynthesizer.h"
#define GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHSYNTHESIZER_H
#endif /* GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHSYNTHESIZER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECHPLUGIN {
namespace ZONOS {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The speech service of the cluster (infra/k3s/tts): the OpenAI speech API with its own details. The model is zonos3
 *  unless the settings name one, the language is a field of the request in the engine's codes (en_us, en_gb, nl, ...),
 *  the PCM is 32 bit float mono at the rate of the X-Audio-Sample-Rate header (44100 when absent), and the voices are
 *  those of GET {baseUrl without its last path element}/v2/speakers: a voice of the "piper" scope is a trained one. A
 *  voice is asked by name: '-' stands for a space, an exact match counts before a prefix, case does not count.
 */
class CZonosSpeechSynthesizer : public GUCEF::OPENAIGLUE::COpenAiSpeechSynthesizer
{
    public:

    static const GUCEF::CORE::CString BackendName;          /**< "zonos" */
    static const GUCEF::UInt32 DefaultSampleRate = 44100;

    CZonosSpeechSynthesizer( void );
    virtual ~CZonosSpeechSynthesizer() GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUCEF::CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( GUCEF::SPEECH::CSpeechSynthesizerCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The engine's code for an ISO 639-1 language with an optional region: "en" and "en-US" give "en_us", "en-GB" "en_gb" */
    static GUCEF::CORE::CString ToEngineLanguage( const GUCEF::CORE::CString& language );

    protected:

    virtual void BuildRequest( const GUCEF::SPEECH::CSpeechSynthesisRequest& request, GUCEF::CORE::CDataNode& body ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ReadStreamFormat( const GUCEF::WEB::CHttpResponseData& response, GUCEF::SPEECH::CSpeechPcmFormat& format ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool FetchVoices( GUCEF::SPEECH::TSpeechVoiceInfoVector& voices, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString ResolveVoice( const GUCEF::CORE::CString& asked ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    /** The voices of the service as GET /v2/speakers lists them. Blocks */
    bool ReadSpeakers( GUCEF::SPEECH::TSpeechVoiceInfoVector& voices, GUCEF::CORE::CString& error ) const;

    mutable GUCEF::MT::CMutex m_voicesLock;                 /**< a backend serves several threads */
    mutable GUCEF::SPEECH::TSpeechVoiceInfoVector m_voices; /**< as last read, for the voice names of requests */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ZONOS */
}; /* namespace SPEECHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECHPLUGIN_ZONOS_CZONOSSPEECHSYNTHESIZER_H ? */
