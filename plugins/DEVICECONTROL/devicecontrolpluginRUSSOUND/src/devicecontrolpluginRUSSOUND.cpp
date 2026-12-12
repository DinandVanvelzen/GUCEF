/*
 *  devicecontrolpluginRUSSOUND: Device control backend for Russound CAM6.6 multi-zone controllers (RNET)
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

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H
#include "devicecontrolpluginRUSSOUND_CRussoundBackend.h"
#define GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H
#endif /* GUCEF_DEVICECONTROLPLUGIN_RUSSOUND_CRUSSOUNDBACKEND_H ? */

#include "devicecontrolpluginRUSSOUND.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace RUSSOUND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

typedef CORE::CTFactory< DEVICECONTROL::CIDeviceBackend, CRussoundBackend, MT::CMutex > TRussoundBackendFactory;

static TRussoundBackendFactory* g_backendFactory = GUCEF_NULL;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::Int32 GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Load( CORE::UInt32 argc, const char** argv ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Load called on device control plugin RUSSOUND" );

    // The module is in the process already and has registered its backend: one registration serves
    if ( GUCEF_NULL != g_backendFactory )
        return 1;

    // the TCP client socket of the backend belongs to the COMCORE module
    COMCORE::CComCoreGlobal::Instance();

    DEVICECONTROL::CDeviceControlGlobal* deviceControl = DEVICECONTROL::CDeviceControlGlobal::Instance();
    if ( deviceControl->GetBackendFactory().IsConstructible( CRussoundBackend::TypeName ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Device control plugin RUSSOUND: its backend type is registered already" );
        return 0;
    }
    g_backendFactory = GUCEF_NEW TRussoundBackendFactory();
    deviceControl->GetBackendFactory().RegisterConcreteFactory( CRussoundBackend::TypeName, g_backendFactory );
    return 1;
}

/*-------------------------------------------------------------------------*/

void GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_Unload( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Unload called on device control plugin RUSSOUND" );

    // Also called for a Load that failed: what is not ours stays
    if ( GUCEF_NULL == g_backendFactory )
        return;

    DEVICECONTROL::CDeviceControlGlobal* deviceControl = DEVICECONTROL::CDeviceControlGlobal::Instance();
    deviceControl->RemoveBackendsOfType( CRussoundBackend::TypeName );
    deviceControl->GetBackendFactory().UnregisterConcreteFactory( CRussoundBackend::TypeName );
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

    return "gucefDEVICECONTROL plugin that controls Russound multi-zone controllers with the RNET protocol over a serial-to-TCP bridge";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFPlugin_GetLinkBackModuleDependencies( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return "gucefMT,gucefCORE,gucefCOMCORE,gucefDEVICECONTROL";
}

/*-------------------------------------------------------------------------*/

const char* GUCEF_PLUGIN_CALLSPEC_PREFIX
GUCEFDeviceControlPlugin_GetBackendTypes( void ) GUCEF_PLUGIN_CALLSPEC_SUFFIX
{GUCEF_TRACE;

    return CRussoundBackend::TypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RUSSOUND */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
