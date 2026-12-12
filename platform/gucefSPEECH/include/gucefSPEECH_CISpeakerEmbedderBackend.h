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

#ifndef GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#define GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_SPEECH_SPEAKERTYPES_H
#include "gucefSPEECH_SpeakerTypes.h"
#define GUCEF_SPEECH_SPEAKERTYPES_H
#endif /* GUCEF_SPEECH_SPEAKERTYPES_H ? */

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

/**
 *  An engine that turns a recording of speech into a speaker embedding: a vector that is close (cosine) to the
 *  embeddings of the same voice and further from those of others. Backends are made by name through CSpeechGlobal;
 *  plugins register them ("voiceprint" is the plugin that talks to infra/k3s/voiceprint). The engine behind a backend
 *  is replaceable: the verification logic (CSpeakerVerifier) compares embeddings and knows nothing of the model, except
 *  that embeddings only compare when their modelId is the same. After Configure() a backend does not change, so one
 *  instance serves calls of several threads at once. A backend makes no threads and keeps no audio.
 */
class GUCEF_SPEECH_EXPORT_CPP CISpeakerEmbedderBackend
{
    public:

    CISpeakerEmbedderBackend( void );
    virtual ~CISpeakerEmbedderBackend();

    virtual const CString& GetBackendName( void ) const = 0;

    /** Once, before any other call. False with the reason in error when the settings cannot be used */
    virtual bool Configure( const CSpeechEngineSettings& settings, CString& error ) = 0;

    /** What the backend accepts and makes. No IO */
    virtual void GetCapabilities( CSpeakerEmbedderCapabilities& capabilities ) const = 0;

    /** Asks the engine whether it is there and what it has. Blocks */
    virtual bool Probe( CSpeechEngineStatus& status ) = 0;

    /**
     *  The embedding of a recording. Blocks for as long as the engine takes.
     *  @param cancel  may be NULL
     *  @return false with result.errorKind and result.error. A recording with no speech is a success with speechMs 0
     */
    virtual bool Embed( const CSpeakerEmbeddingRequest& request ,
                        const TSpeechCancelTokenPtr& cancel      ,
                        CSpeakerEmbeddingResult& result          ) = 0;

    private:

    CISpeakerEmbedderBackend( const CISpeakerEmbedderBackend& src );              /**< not implemented */
    CISpeakerEmbedderBackend& operator=( const CISpeakerEmbedderBackend& src );   /**< not implemented */
};

typedef CORE::CTAbstractFactory< CORE::CString, CISpeakerEmbedderBackend, MT::CMutex > CSpeakerEmbedderBackendFactory;
typedef CSpeakerEmbedderBackendFactory::TProductPtr                                     CISpeakerEmbedderBackendPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H ? */
