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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include "speechpluginVOICEPRINT_CVoiceprintSpeakerEmbedder.h"
#include "speechpluginVOICEPRINT.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CTFactory< SPEECH::CISpeakerEmbedderBackend, CVoiceprintSpeakerEmbedder, MT::CMutex >* g_embedderFactory = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Load called on speech plugin VOICEPRINT" );

    // The module is in the process already and has registered its backend: one registration serves
    if ( GUCEF_NULL != g_embedderFactory )
        return 1;

    SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
    if ( speech->GetSpeakerEmbedderBackendFactory().IsConstructible( "voiceprint" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Speech plugin VOICEPRINT: its backend is registered already" );
        return 0;
    }
    g_embedderFactory = GUCEF_NEW CORE::CTFactory< SPEECH::CISpeakerEmbedderBackend, CVoiceprintSpeakerEmbedder, MT::CMutex >();
    speech->GetSpeakerEmbedderBackendFactory().RegisterConcreteFactory( "voiceprint", g_embedderFactory );
    return 1;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unload called on speech plugin VOICEPRINT" );

    // Also called for a Load that failed: what is not ours stays
    if ( GUCEF_NULL == g_embedderFactory )
        return;
    SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
    speech->GetSpeakerEmbedderBackendFactory().UnregisterConcreteFactory( "voiceprint" );
    GUCEF_DELETE g_embedderFactory;
    g_embedderFactory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetVersion( CORE::TVersion* versionInfo ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    if ( GUCEF_NULL != versionInfo )
    {
        versionInfo->major = 0;
        versionInfo->minor = 1;
        versionInfo->patch = 0;
        versionInfo->release = 0;
    }
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetCopyright( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "Copyright (C) Dinand Vanvelzen, Apache License 2.0";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetDescription( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefSPEECH plugin for the voiceprint service: speaker embeddings for speaker verification";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefMT,gucefCORE,gucefCOMCORE,gucefCOM,gucefWEB,gucefAUDIO,gucefSPEECH";
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace VOICEPRINT */
}; /* namespace SPEECHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
