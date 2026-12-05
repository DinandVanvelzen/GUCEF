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

#ifndef GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHRECOGNIZER_H
#define GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHRECOGNIZER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#include "gucefSPEECH_CISpeechRecognizerBackend.h"
#define GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H ? */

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
 *  Speech to text over the OpenAI transcription API: OpenAI itself, or a service with the same API such as Speaches.
 *  POST {baseUrl}/audio/transcriptions as multipart/form-data with the fields file, model, language, prompt,
 *  response_format "verbose_json", temperature "0" and the extra fields of the settings. The answer gives text,
 *  language, duration and segments; segments with no_speech_prob above 0.6 and avg_logprob below -0.7 are noise the
 *  model made words of, and are left out of the text.
 */
class GUCEF_PLUGINGLUE_OPENAI_EXPORT_CPP COpenAiSpeechRecognizer : public SPEECH::CISpeechRecognizerBackend
{
    public:

    static const CORE::CString BackendName;                 /**< "openai" */

    COpenAiSpeechRecognizer( void );
    virtual ~COpenAiSpeechRecognizer() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    /** Needs a baseUrl */
    virtual bool Configure( const SPEECH::CSpeechEngineSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( SPEECH::CSpeechRecognizerCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;
    /** GET {baseUrl}/models */
    virtual bool Probe( SPEECH::CSpeechEngineStatus& status ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Transcribe( const SPEECH::CSpeechRecognitionRequest& request ,
                             const SPEECH::TSpeechCancelTokenPtr& cancel      ,
                             SPEECH::CSpeechRecognitionResult& result         ) GUCEF_VIRTUAL_OVERRIDE;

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

#endif /* GUCEF_PLUGINGLUE_OPENAI_COPENAISPEECHRECOGNIZER_H ? */
