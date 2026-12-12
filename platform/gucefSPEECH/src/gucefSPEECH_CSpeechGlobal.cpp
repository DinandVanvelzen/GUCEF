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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <stdlib.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefSPEECH_CSpeechGlobal.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

MT::CMutex CSpeechGlobal::g_dataLock;
CSpeechGlobal* CSpeechGlobal::g_instance = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CSpeechGlobal*
CSpeechGlobal::Instance( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == g_instance )
    {
        MT::CScopeMutex lock( g_dataLock );
        if ( GUCEF_NULL == g_instance )
        {
            g_instance = GUCEF_NEW CSpeechGlobal();
            if ( GUCEF_NULL != g_instance )
                atexit( CSpeechGlobal::Deinstance );
        }
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CSpeechGlobal::Deinstance( void )
{GUCEF_TRACE;

    MT::CScopeMutex lock( g_dataLock );
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CSpeechGlobal::CSpeechGlobal( void )
    : m_recognizerFactory( GUCEF_NULL )
    , m_synthesizerFactory( GUCEF_NULL )
    , m_embedderFactory( GUCEF_NULL )
{GUCEF_TRACE;

    // The module we depend on
    CORE::CCoreGlobal::Instance();

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefSPEECH Global systems initializing" );

    m_recognizerFactory = GUCEF_NEW CSpeechRecognizerBackendFactory();
    m_synthesizerFactory = GUCEF_NEW CSpeechSynthesizerBackendFactory();
    m_embedderFactory = GUCEF_NEW CSpeakerEmbedderBackendFactory();
}

/*-------------------------------------------------------------------------*/

CSpeechGlobal::~CSpeechGlobal()
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefSPEECH Global systems shutting down" );

    GUCEF_DELETE m_embedderFactory;
    m_embedderFactory = GUCEF_NULL;
    GUCEF_DELETE m_synthesizerFactory;
    m_synthesizerFactory = GUCEF_NULL;
    GUCEF_DELETE m_recognizerFactory;
    m_recognizerFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CSpeechRecognizerBackendFactory&
CSpeechGlobal::GetRecognizerBackendFactory( void )
{GUCEF_TRACE;

    return *m_recognizerFactory;
}

/*-------------------------------------------------------------------------*/

CSpeechSynthesizerBackendFactory&
CSpeechGlobal::GetSynthesizerBackendFactory( void )
{GUCEF_TRACE;

    return *m_synthesizerFactory;
}

/*-------------------------------------------------------------------------*/

CSpeakerEmbedderBackendFactory&
CSpeechGlobal::GetSpeakerEmbedderBackendFactory( void )
{GUCEF_TRACE;

    return *m_embedderFactory;
}

/*-------------------------------------------------------------------------*/

bool
CSpeechGlobal::CreateRecognizer( const CSpeechEngineSettings& settings ,
                                 CISpeechRecognizerBackendPtr& backend ,
                                 CString& error                        )
{GUCEF_TRACE;

    backend = CISpeechRecognizerBackendPtr();

    if ( settings.backend.IsNULLOrEmpty() )
    {
        error = "no backend name is set for the speech recognizer";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    if ( !m_recognizerFactory->IsConstructible( settings.backend ) )
    {
        error = "no speech recognizer backend named \"" + settings.backend + "\" is registered, its plugin may not be loaded";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    backend = m_recognizerFactory->Create( settings.backend );
    if ( backend.IsNULL() )
    {
        error = "the speech recognizer backend \"" + settings.backend + "\" did not construct";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    CString backendError;
    if ( !backend->Configure( settings, backendError ) )
    {
        error = "the speech recognizer backend \"" + settings.backend + "\" does not take these settings";
        if ( !backendError.IsNULLOrEmpty() )
            error += ": " + backendError;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        backend = CISpeechRecognizerBackendPtr();
        return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpeechGlobal::CreateSynthesizer( const CSpeechEngineSettings& settings     ,
                                  CISpeechSynthesizerBackendPtr& backend    ,
                                  CString& error                            )
{GUCEF_TRACE;

    backend = CISpeechSynthesizerBackendPtr();

    if ( settings.backend.IsNULLOrEmpty() )
    {
        error = "no backend name is set for the speech synthesizer";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    if ( !m_synthesizerFactory->IsConstructible( settings.backend ) )
    {
        error = "no speech synthesizer backend named \"" + settings.backend + "\" is registered, its plugin may not be loaded";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    backend = m_synthesizerFactory->Create( settings.backend );
    if ( backend.IsNULL() )
    {
        error = "the speech synthesizer backend \"" + settings.backend + "\" did not construct";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    CString backendError;
    if ( !backend->Configure( settings, backendError ) )
    {
        error = "the speech synthesizer backend \"" + settings.backend + "\" does not take these settings";
        if ( !backendError.IsNULLOrEmpty() )
            error += ": " + backendError;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        backend = CISpeechSynthesizerBackendPtr();
        return false;
    }

    return true;
}

/*-------------------------------------------------------------------------*/

bool
CSpeechGlobal::CreateSpeakerEmbedder( const CSpeechEngineSettings& settings    ,
                                      CISpeakerEmbedderBackendPtr& backend     ,
                                      CString& error                           )
{GUCEF_TRACE;

    backend = CISpeakerEmbedderBackendPtr();

    if ( settings.backend.IsNULLOrEmpty() )
    {
        error = "no backend name is set for the speaker embedder";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    if ( !m_embedderFactory->IsConstructible( settings.backend ) )
    {
        error = "no speaker embedder backend named \"" + settings.backend + "\" is registered, its plugin may not be loaded";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    backend = m_embedderFactory->Create( settings.backend );
    if ( backend.IsNULL() )
    {
        error = "the speaker embedder backend \"" + settings.backend + "\" did not construct";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        return false;
    }

    CString backendError;
    if ( !backend->Configure( settings, backendError ) )
    {
        error = "the speaker embedder backend \"" + settings.backend + "\" does not take these settings";
        if ( !backendError.IsNULLOrEmpty() )
            error += ": " + backendError;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CSpeechGlobal: " + error );
        backend = CISpeakerEmbedderBackendPtr();
        return false;
    }

    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
