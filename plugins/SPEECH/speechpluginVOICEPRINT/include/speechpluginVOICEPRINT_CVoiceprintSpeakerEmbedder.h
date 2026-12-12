/*
 *  speechpluginVOICEPRINT: speech plugin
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

#ifndef GUCEF_SPEECHPLUGIN_VOICEPRINT_CVOICEPRINTSPEAKEREMBEDDER_H
#define GUCEF_SPEECHPLUGIN_VOICEPRINT_CVOICEPRINTSPEAKEREMBEDDER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#include "gucefSPEECH_CISpeakerEmbedderBackend.h"
#define GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H ? */

#ifndef GUCEF_SPEECHPLUGIN_VOICEPRINT_MACROS_H
#include "speechpluginVOICEPRINT_macros.h"
#define GUCEF_SPEECHPLUGIN_VOICEPRINT_MACROS_H
#endif /* GUCEF_SPEECHPLUGIN_VOICEPRINT_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECHPLUGIN {
namespace VOICEPRINT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The speaker embedder of the voiceprint service (infra/k3s/voiceprint). The service is stateless: it embeds what it is
 *  sent, keeps no audio and no voiceprints.
 *
 *  POST {baseUrl}/audio/embeddings as multipart/form-data with the field file (a WAV; the service resamples), the field
 *  model when the settings name one (the service refuses a model it does not run) and the extra fields of the settings,
 *  with the key as bearer token. The answer is JSON: model (the id of the model: embeddings only compare with those of
 *  the same id), dimension, embedding (the numbers) and speech_ms (the speech the service's voice activity detection
 *  found). GET {baseUrl}/models lists the model it runs, as the OpenAI API does.
 */
class CVoiceprintSpeakerEmbedder : public GUCEF::SPEECH::CISpeakerEmbedderBackend
{
    public:

    static const GUCEF::CORE::CString BackendName;          /**< "voiceprint" */

    CVoiceprintSpeakerEmbedder( void );
    virtual ~CVoiceprintSpeakerEmbedder() GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUCEF::CORE::CString& GetBackendName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    /** Needs a baseUrl such as http://voiceprint.voiceprint.svc.cluster.local:38799/v1 */
    virtual bool Configure( const GUCEF::SPEECH::CSpeechEngineSettings& settings, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetCapabilities( GUCEF::SPEECH::CSpeakerEmbedderCapabilities& capabilities ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Probe( GUCEF::SPEECH::CSpeechEngineStatus& status ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Embed( const GUCEF::SPEECH::CSpeakerEmbeddingRequest& request ,
                        const GUCEF::SPEECH::TSpeechCancelTokenPtr& cancel      ,
                        GUCEF::SPEECH::CSpeakerEmbeddingResult& result          ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    GUCEF::SPEECH::CSpeechEngineSettings m_settings;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VOICEPRINT */
}; /* namespace SPEECHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECHPLUGIN_VOICEPRINT_CVOICEPRINTSPEAKEREMBEDDER_H ? */
