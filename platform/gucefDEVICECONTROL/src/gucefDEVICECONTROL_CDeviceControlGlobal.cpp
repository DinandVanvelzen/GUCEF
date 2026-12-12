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

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLPLUGINMANAGER_H
#include "gucefDEVICECONTROL_CDeviceControlPluginManager.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLPLUGINMANAGER_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLPLUGINMANAGER_H ? */

#ifndef GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#include "gucefDEVICECONTROL_CConfigurableDeviceAccessPolicy.h"
#define GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#endif /* GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H ? */

#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"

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

MT::CMutex CDeviceControlGlobal::g_dataLock;
CDeviceControlGlobal* CDeviceControlGlobal::g_instance = GUCEF_NULL;
const CORE::CString CDeviceControlGlobal::ConfigNodeName = "DeviceControl";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDeviceControlGlobal*
CDeviceControlGlobal::Instance( void )
{GUCEF_TRACE;
    if ( GUCEF_NULL == g_instance )
    {
        MT::CScopeMutex lock( g_dataLock );
        if ( GUCEF_NULL == g_instance )
        {
            g_instance = GUCEF_NEW CDeviceControlGlobal();
            if ( GUCEF_NULL != g_instance )
                atexit( CDeviceControlGlobal::Deinstance );
        }
    }
    return g_instance;
}

/*-------------------------------------------------------------------------*/

void
CDeviceControlGlobal::Deinstance( void )
{GUCEF_TRACE;
    MT::CScopeMutex lock( g_dataLock );
    GUCEF_DELETE g_instance;
    g_instance = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDeviceControlGlobal::CDeviceControlGlobal( void )
    : m_registry( GUCEF_NULL )
    , m_backendFactory( GUCEF_NULL )
    , m_pluginManager( GUCEF_NULL )
    , m_access( GUCEF_NULL )
    , m_watchdog( GUCEF_NULL )
    , m_backends()
    , m_backendLock()
{GUCEF_TRACE;
    CORE::CCoreGlobal::Instance();
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefDEVICECONTROL Global systems initializing" );

    m_registry = GUCEF_NEW CDeviceRegistry();
    m_backendFactory = GUCEF_NEW CDeviceBackendFactory();
    m_access = GUCEF_NEW CDeviceAccess( *m_registry );
    m_watchdog = GUCEF_NEW CDeviceBackendWatchdog();
    m_pluginManager = GUCEF_NEW CDeviceControlPluginManager();
    CORE::CCoreGlobal::Instance()->GetPluginControl().ListModuleForLinkBack( "gucefDEVICECONTROL" );
}

/*-------------------------------------------------------------------------*/

CDeviceControlGlobal::~CDeviceControlGlobal()
{GUCEF_TRACE;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefDEVICECONTROL Global systems shutting down" );

    RemoveAllBackends();
    GUCEF_DELETE m_watchdog;
    m_watchdog = GUCEF_NULL;
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnlistModuleForLinkBack( "gucefDEVICECONTROL" );
    GUCEF_DELETE m_pluginManager;
    m_pluginManager = GUCEF_NULL;
    GUCEF_DELETE m_access;
    m_access = GUCEF_NULL;
    GUCEF_DELETE m_backendFactory;
    m_backendFactory = GUCEF_NULL;
    GUCEF_DELETE m_registry;
    m_registry = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CDeviceRegistry&
CDeviceControlGlobal::GetDeviceRegistry( void )
{GUCEF_TRACE;
    return *m_registry;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendFactory&
CDeviceControlGlobal::GetBackendFactory( void )
{GUCEF_TRACE;
    return *m_backendFactory;
}

/*-------------------------------------------------------------------------*/

CDeviceControlPluginManager&
CDeviceControlGlobal::GetPluginManager( void )
{GUCEF_TRACE;
    return *m_pluginManager;
}

/*-------------------------------------------------------------------------*/

CDeviceAccess&
CDeviceControlGlobal::GetDeviceAccess( void )
{GUCEF_TRACE;
    return *m_access;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendWatchdog&
CDeviceControlGlobal::GetWatchdog( void )
{GUCEF_TRACE;
    return *m_watchdog;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceControlGlobal::AddBackend( const CDeviceBackendSettings& settings, CORE::CString& error )
{GUCEF_TRACE;
    if ( !settings.IsNameValid() )
    {
        error = "the backend name \"" + settings.name + "\" is not usable: letters, digits, '-' and '_' only";
        return false;
    }
    {
        MT::CScopeMutex lock( m_backendLock );
        if ( m_backends.find( settings.name ) != m_backends.end() )
        {
            error = "a backend named \"" + settings.name + "\" exists already";
            return false;
        }
    }
    if ( !m_backendFactory->IsConstructible( settings.backendType ) )
    {
        error = "no device backend type \"" + settings.backendType + "\" is registered, its plugin may not be loaded";
        return false;
    }
    CIDeviceBackendPtr backend = m_backendFactory->Create( settings.backendType );
    if ( backend.IsNULL() )
    {
        error = "the device backend type \"" + settings.backendType + "\" did not construct";
        return false;
    }
    CORE::CString backendError;
    if ( !backend->Configure( settings, backendError ) )
    {
        error = "the device backend \"" + settings.name + "\" does not take its settings: " + backendError;
        return false;
    }
    {
        MT::CScopeMutex lock( m_backendLock );
        if ( m_backends.find( settings.name ) != m_backends.end() )
        {
            error = "a backend named \"" + settings.name + "\" exists already";
            return false;
        }
        m_backends[ settings.name ] = backend;
    }
    if ( !settings.enabled )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceControl: backend " + settings.name + " is configured and disabled" );
        return true;
    }
    if ( !backend->Start( backendError ) )
    {
        error = "the device backend \"" + settings.name + "\" did not start: " + backendError;
        MT::CScopeMutex lock( m_backendLock );
        m_backends.erase( settings.name );
        return false;
    }
    m_watchdog->Watch( backend );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceControl: backend " + settings.name + " of type " + settings.backendType + " started" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDeviceControlGlobal::RemoveBackend( const CORE::CString& name )
{GUCEF_TRACE;
    CIDeviceBackendPtr backend;
    {
        MT::CScopeMutex lock( m_backendLock );
        TBackendMap::iterator i = m_backends.find( name );
        if ( i == m_backends.end() )
            return false;
        backend = (*i).second;
        m_backends.erase( i );
    }
    m_watchdog->Unwatch( backend );
    backend->Stop();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "DeviceControl: backend " + name + " removed" );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDeviceControlGlobal::RemoveBackendsOfType( const CORE::CString& backendType )
{GUCEF_TRACE;
    CORE::CString::StringVector names;
    {
        MT::CScopeMutex lock( m_backendLock );
        TBackendMap::iterator i = m_backends.begin();
        while ( i != m_backends.end() )
        {
            if ( (*i).second->GetType() == backendType )
                names.push_back( (*i).first );
            ++i;
        }
    }
    for ( size_t i=0; i<names.size(); ++i )
        RemoveBackend( names[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CDeviceControlGlobal::RemoveAllBackends( void )
{GUCEF_TRACE;
    CORE::CString::StringVector names;
    GetBackendNames( names );
    for ( size_t i=0; i<names.size(); ++i )
        RemoveBackend( names[ i ] );
}

/*-------------------------------------------------------------------------*/

CIDeviceBackendPtr
CDeviceControlGlobal::GetBackend( const CORE::CString& name ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_backendLock );
    TBackendMap::const_iterator i = m_backends.find( name );
    if ( i == m_backends.end() )
        return CIDeviceBackendPtr();
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

void
CDeviceControlGlobal::GetBackendNames( CORE::CString::StringVector& names ) const
{GUCEF_TRACE;
    MT::CScopeMutex lock( m_backendLock );
    names.clear();
    TBackendMap::const_iterator i = m_backends.begin();
    while ( i != m_backends.end() )
    {
        names.push_back( (*i).first );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDeviceControlGlobal::LoadConfig( const CORE::CDataNode& config, CORE::CString& error )
{GUCEF_TRACE;
    bool allTaken = true;
    UInt32 stallTimeInMs = config.GetAttributeValue( "stallTimeInMs" ).AsUInt32( 0, true );
    if ( stallTimeInMs > 0 )
        m_watchdog->SetStallTimeInMs( stallTimeInMs );

    const CORE::CDataNode* policyNode = config.FindChild( CConfigurableDeviceAccessPolicy::NodeName );
    if ( GUCEF_NULL != policyNode )
    {
        CConfigurableDeviceAccessPolicy* policy = GUCEF_NEW CConfigurableDeviceAccessPolicy();
        if ( !policy->LoadConfig( *policyNode ) )
        {
            error += "the device access policy has rules that are not valid, so none of its rules are used: every device is hidden and every command denied; ";
            allTaken = false;
        }
        m_access->SetPolicy( CIDeviceAccessPolicyPtr( policy ) );
    }

    const CORE::CDataNode* child = config.GetFirstChild();
    while ( GUCEF_NULL != child )
    {
        if ( CDeviceBackendSettings::NodeName == child->GetName() )
        {
            CDeviceBackendSettings settings;
            CORE::CString backendError;
            if ( !settings.LoadConfig( *child ) )
            {
                error += "a DeviceBackend node has no type or no usable name; ";
                allTaken = false;
            }
            else
            if ( !AddBackend( settings, backendError ) )
            {
                error += backendError + "; ";
                allTaken = false;
            }
        }
        child = child->GetNext();
    }
    return allTaken;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DEVICECONTROL */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
