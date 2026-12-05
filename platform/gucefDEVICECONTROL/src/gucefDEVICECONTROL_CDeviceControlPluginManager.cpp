/*
 *  gucefDEVICECONTROL: GUCEF module providing control of devices through backend plugins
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_CGENERICPLUGIN_H
#include "CGenericPlugin.h"
#define GUCEF_CORE_CGENERICPLUGIN_H
#endif /* GUCEF_CORE_CGENERICPLUGIN_H ? */

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_DEVICECONTROL_PLUGINAPI_H
#include "gucefDEVICECONTROL_PluginAPI.h"
#define GUCEF_DEVICECONTROL_PLUGINAPI_H
#endif /* GUCEF_DEVICECONTROL_PLUGINAPI_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#include "gucefDEVICECONTROL_CDeviceControlPluginManager.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDeviceControlPluginManager::PluginTypeName = "GucefDeviceControlPlugin";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The backend types the module says it brings; false when it is no device control plugin */
bool
GetBackendTypes( void* modulePtr, CORE::CString::StringVector& types )
{GUCEF_TRACE;
    types.clear();
    if ( GUCEF_NULL == modulePtr )
        return false;
    CORE::TDefaultFuncPtr func = CORE::GetFunctionAddress( modulePtr, GUCEF_DEVICECONTROL_PLUGIN_GETBACKENDTYPES_NAME, 0 ).funcPtr;
    if ( GUCEF_NULL == func )
        return false;
    const char* list = reinterpret_cast< TDeviceControlPluginGetBackendTypesFunc >( func )();
    CORE::CString::StringVector items = CORE::CString( GUCEF_NULL != list ? list : "" ).ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
    {
        CORE::CString item = items[ i ].Trim( true ).Trim( false );
        if ( !item.IsNULLOrEmpty() )
            types.push_back( item );
    }
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDeviceControlPluginManager::CDeviceControlPluginManager( void )
    : CORE::CPluginManager()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CDeviceControlPluginManager::~CDeviceControlPluginManager()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDeviceControlPluginManager::GetPluginType( void ) const
{GUCEF_TRACE;
    return PluginTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::TPluginPtr
CDeviceControlPluginManager::RegisterPlugin( void* modulePtr                         ,
                                             CORE::TPluginMetaDataPtr pluginMetaData )
{GUCEF_TRACE;
    CORE::CString::StringVector types;
    if ( !GetBackendTypes( modulePtr, types ) )
        return CORE::TPluginPtr();

    CORE::CGenericPlugin* plugin = GUCEF_NEW CORE::CGenericPlugin();
    if ( !pluginMetaData.IsNULL() )
    {
        CORE::CValueList pluginParams;
        pluginMetaData->GetParams( pluginParams );
        plugin->SetPluginParams( pluginParams );
    }
    if ( !plugin->Link( modulePtr, pluginMetaData ) )
    {
        GUCEF_DELETE plugin;
        return CORE::TPluginPtr();
    }

    CDeviceBackendFactory& factory = CDeviceControlGlobal::Instance()->GetBackendFactory();
    for ( size_t i=0; i<types.size(); ++i )
    {
        if ( !factory.IsConstructible( types[ i ] ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DeviceControlPluginManager: the plugin did not register its backend type \"" + types[ i ] + "\"" );
            plugin->Unlink();
            GUCEF_DELETE plugin;
            return CORE::TPluginPtr();
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceControlPluginManager: backend type \"" + types[ i ] + "\" is available" );
    }
    return CORE::TPluginPtr( plugin );
}

/*-------------------------------------------------------------------------*/

bool
CDeviceControlPluginManager::UnregisterPlugin( CORE::TPluginPtr plugin )
{GUCEF_TRACE;
    if ( plugin.IsNULL() )
        return true;
    CORE::CGenericPluginPtr ourPlugin = plugin.StaticCast< CORE::CGenericPlugin >();
    if ( ourPlugin.IsNULL() )
        return false;

    // the backends of the plugin run its code: they go first
    CORE::CString::StringVector types;
    GetBackendTypes( ourPlugin->GetModulePointer(), types );
    for ( size_t i=0; i<types.size(); ++i )
        CDeviceControlGlobal::Instance()->RemoveBackendsOfType( types[ i ] );

    return ourPlugin->Unlink();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
