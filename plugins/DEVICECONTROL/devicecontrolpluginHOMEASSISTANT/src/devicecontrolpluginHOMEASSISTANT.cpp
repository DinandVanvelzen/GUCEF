/*
 *  devicecontrolpluginHOMEASSISTANT: Device control backend compatible with Home Assistant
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

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTBACKEND_H
#include "devicecontrolpluginHOMEASSISTANT_CHomeAssistantBackend.h"
#define GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTBACKEND_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_HOMEASSISTANT_CHOMEASSISTANTBACKEND_H ? */

#include "devicecontrolpluginHOMEASSISTANT.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace HOMEASSISTANT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTFactory< DEVICECONTROL::CIDeviceBackend, CHomeAssistantBackend, MT::CMutex > THomeAssistantBackendFactory;

static THomeAssistantBackendFactory* g_backendFactory = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Load called on device control plugin HOMEASSISTANT" );

    // The module is in the process already and has registered its backend: one registration serves
    if ( GUCEF_NULL != g_backendFactory )
        return 1;

    DEVICECONTROL::CDeviceControlGlobal* deviceControl = DEVICECONTROL::CDeviceControlGlobal::Instance();
    if ( deviceControl->GetBackendFactory().IsConstructible( CHomeAssistantBackend::TypeName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Device control plugin HOMEASSISTANT: its backend type is registered already" );
        return 0;
    }
    g_backendFactory = GUCEF_NEW THomeAssistantBackendFactory();
    deviceControl->GetBackendFactory().RegisterConcreteFactory( CHomeAssistantBackend::TypeName, g_backendFactory );
    return 1;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unload called on device control plugin HOMEASSISTANT" );

    // Also called for a Load that failed: what is not ours stays
    if ( GUCEF_NULL == g_backendFactory )
        return;

    DEVICECONTROL::CDeviceControlGlobal* deviceControl = DEVICECONTROL::CDeviceControlGlobal::Instance();
    deviceControl->RemoveBackendsOfType( CHomeAssistantBackend::TypeName );
    deviceControl->GetBackendFactory().UnregisterConcreteFactory( CHomeAssistantBackend::TypeName );
    GUCEF_DELETE g_backendFactory;
    g_backendFactory = GUCEF_NULL;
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

    return "gucefDEVICECONTROL plugin that mirrors the devices of Home Assistant over its WebSocket API";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefMT,gucefCORE,gucefCOMCORE,gucefCOM,gucefWEB,gucefDEVICECONTROL";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFDeviceControlPlugin_GetBackendTypes( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return CHomeAssistantBackend::TypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace HOMEASSISTANT */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
