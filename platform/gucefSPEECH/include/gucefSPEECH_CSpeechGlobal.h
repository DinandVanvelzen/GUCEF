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

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#define GUCEF_SPEECH_CSPEECHGLOBAL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#include "gucefSPEECH_CISpeechRecognizerBackend.h"
#define GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHRECOGNIZERBACKEND_H ? */

#ifndef GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#include "gucefSPEECH_CISpeechSynthesizerBackend.h"
#define GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEECHSYNTHESIZERBACKEND_H ? */

#ifndef GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#include "gucefSPEECH_CISpeakerEmbedderBackend.h"
#define GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H
#endif /* GUCEF_SPEECH_CISPEAKEREMBEDDERBACKEND_H ? */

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

/**
 *  The global systems of gucefSPEECH: the factories of the speech backends. The module holds no engine API; a plugin
 *  registers its backend under a name when it loads and takes it away when it unloads (speechpluginOPENAI).
 */
class GUCEF_SPEECH_EXPORT_CPP CSpeechGlobal
{
    public:

    static CSpeechGlobal* Instance( void );

    CSpeechRecognizerBackendFactory& GetRecognizerBackendFactory( void );

    CSpeechSynthesizerBackendFactory& GetSynthesizerBackendFactory( void );

    CSpeakerEmbedderBackendFactory& GetSpeakerEmbedderBackendFactory( void );

    /**
     *  Makes the backend settings.backend names and configures it.
     *  False, with the reason in error, when no backend of that name is registered (its plugin is not loaded) or when the
     *  backend does not take the settings.
     */
    bool CreateRecognizer( const CSpeechEngineSettings& settings, CISpeechRecognizerBackendPtr& backend, CString& error );

    bool CreateSynthesizer( const CSpeechEngineSettings& settings, CISpeechSynthesizerBackendPtr& backend, CString& error );

    /** As CreateRecognizer(), for the speaker embedder backend settings.backend names */
    bool CreateSpeakerEmbedder( const CSpeechEngineSettings& settings, CISpeakerEmbedderBackendPtr& backend, CString& error );

    private:

    friend class CModule;

    static void Deinstance( void );

    CSpeechGlobal( void );
    ~CSpeechGlobal();
    CSpeechGlobal( const CSpeechGlobal& src );               /**< not implemented */
    CSpeechGlobal& operator=( const CSpeechGlobal& src );    /**< not implemented */

    private:

    CSpeechRecognizerBackendFactory* m_recognizerFactory;
    CSpeechSynthesizerBackendFactory* m_synthesizerFactory;
    CSpeakerEmbedderBackendFactory* m_embedderFactory;

    static MT::CMutex g_dataLock;
    static CSpeechGlobal* g_instance;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */
