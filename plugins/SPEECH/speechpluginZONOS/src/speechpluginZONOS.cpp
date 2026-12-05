/*
 *  speechpluginZONOS: speech plugin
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

#ifndef GUCEF_SPEECHPLUGIN_ZONOS_CZONOSSPEECHSYNTHESIZER_H
#include "speechpluginZONOS_CZonosSpeechSynthesizer.h"
#define GUCEF_SPEECHPLUGIN_ZONOS_CZONOSSPEECHSYNTHESIZER_H
#endif /* GUCEF_SPEECHPLUGIN_ZONOS_CZONOSSPEECHSYNTHESIZER_H ? */

#include "speechpluginZONOS.h"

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
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CTFactory< SPEECH::CISpeechSynthesizerBackend, CZonosSpeechSynthesizer, MT::CMutex >* g_synthesizerFactory = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Load called on speech plugin ZONOS" );

    // The module is in the process already and has registered its backends: one registration serves
    if ( GUCEF_NULL != g_synthesizerFactory )
        return 1;

    SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
    if ( speech->GetSynthesizerBackendFactory().IsConstructible( "zonos" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Speech plugin ZONOS: its backend is registered already" );
        return 0;
    }
    g_synthesizerFactory = GUCEF_NEW CORE::CTFactory< SPEECH::CISpeechSynthesizerBackend, CZonosSpeechSynthesizer, MT::CMutex >();
    speech->GetSynthesizerBackendFactory().RegisterConcreteFactory( "zonos", g_synthesizerFactory );
    return 1;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unload called on speech plugin ZONOS" );

    // Also called for a Load that failed: what is not ours stays
    if ( GUCEF_NULL == g_synthesizerFactory )
        return;
    SPEECH::CSpeechGlobal* speech = SPEECH::CSpeechGlobal::Instance();
    speech->GetSynthesizerBackendFactory().UnregisterConcreteFactory( "zonos" );
    GUCEF_DELETE g_synthesizerFactory;
    g_synthesizerFactory = GUCEF_NULL;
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

    return "gucefSPEECH plugin for the ZONOS speech service: streamed speech with cloned and trained voices";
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

}; /* namespace ZONOS */
}; /* namespace SPEECHPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
