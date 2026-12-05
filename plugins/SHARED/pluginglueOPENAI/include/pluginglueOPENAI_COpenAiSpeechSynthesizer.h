/*
 *  pluginglueOPENAI: Speech recognition and synthesis backends for the OpenAI audio API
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

#ifndef GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHSYNTHESIZER_H
#define GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHSYNTHESIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_WEB_CHTTPRESPONSEDATA_H
#include "gucefWEB_CHttpResponseData.h"
#define GUCEF_WEB_CHTTPRESPONSEDATA_H
#endif /* GUCEF_WEB_CHTTPRESPONSEDATA_H ? */

#ifndef GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#include "gucefSPEECH_CISpeechSynthesizerBackend.h"
#define GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H ? */

#ifndef GUCEF_PLUGINGLUE_OPENAI_MACROS_H
#include "pluginglueOPENAI_macros.h"
#define GUCEF_PLUGINGLUE_OPENAI_MACROS_H
#endif /* GUCEF_PLUGINGLUE_OPENAI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace OPENAIGLUE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Text to speech over the OpenAI speech API: POST {baseUrl}/audio/speech with a JSON body, the answer being raw PCM
 *  that is handed to the sink block by block as it arrives. A cancelled token or a sink that says stop ends the
 *  request within one block. An answer that is not a success is never handed to the sink: its text goes into the error.
 *  Services whose API differs in details derive from this class and override the protected members.
 */
class GUCEF_PLUGINGLUE_OPENAI_EXPORT_CPP COpenAiSpeechSynthesizer : public SPEECH::CISpeechSynthesizerBackend
{
    public:

    static const CORE::CString BackendName;                 /**< "openai" */

    COpenAiSpeechSynthesizer( void );
    virtual ~COpenAiSpeechSynthesizer() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    /** Needs a baseUrl */
    virtual bool Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( SPEECH::CSpeechSynthesizerCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;
    /** GET {baseUrl}/models */
    virtual bool Probe( SPEECH::CSpeechEngineStatus& status ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ListVoices( const CORE::CString& language, SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Synthesize( const SPEECH::CSpeechSynthesisRequest& request ,
                             SPEECH::ISpeechPcmSink& sink                   ,
                             const SPEECH::TSpeechCancelTokenPtr& cancel    ,
                             SPEECH::CSpeechSynthesisResult& result         ) GUCEF_VIRTUAL_OVERRIDE;

    protected:

    /** The JSON body of a speech request. Here: model, input, voice, response_format "pcm" and the extra settings */
    virtual void BuildRequest( const SPEECH::CSpeechSynthesisRequest& request, CORE::CDataNode& body ) const;

    /**
     *  The format of the PCM of a successful answer, from its status and header fields. Here: 16 bit mono at 24000 Hz,
     *  or at the rate of an X-Audio-Sample-Rate header, float when an X-Audio-Format header says float32.
     */
    virtual bool ReadStreamFormat( const WEB::CHttpResponseData& response, SPEECH::CSpeechPcmFormat& format ) const;

    /** All voices of the service. Here: the fixed voices of the OpenAI API. Blocks */
    virtual bool FetchVoices( SPEECH::TSpeechVoiceInfoVector& voices, CORE::CString& error );

    /** The value of the voice field for a request. Here: the asked voice, or "alloy" when none is asked */
    virtual CORE::CString ResolveVoice( const CORE::CString& asked ) const;

    /** GET of a path below the base URL, or of a whole http(s) URL, that answers JSON, with the key of the settings. Blocks */
    bool GetJson( const CORE::CString& path, CORE::CDataNode& answer, CORE::CString& error ) const;

    const SPEECH::CSpeechEngineSettings& GetSettings( void ) const;

    private:

    SPEECH::CSpeechEngineSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace OPENAIGLUE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHSYNTHESIZER_H ? */
