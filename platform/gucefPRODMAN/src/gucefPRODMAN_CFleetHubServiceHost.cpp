/*
 *  gucefPRODMAN: GUCEF module providing product management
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

#ifndef GUCEF_COMCORE_CRPCSERVICESET_H
#include "gucefCOMCORE_CRpcServiceSet.h"
#define GUCEF_COMCORE_CRPCSERVICESET_H
#endif /* GUCEF_COMCORE_CRPCSERVICESET_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEACCESSRULES_H
#include "gucefDRNUTILS_CDeviceAccessRules.h"
#define GUCEF_DRNUTILS_CDEVICEACCESSRULES_H
#endif /* GUCEF_DRNUTILS_CDEVICEACCESSRULES_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

#include "gucefPRODMAN_CFleetHubServiceHost.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFleetHubServiceHost::NodeDeviceKind = "fleet-node";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetHubServiceHost::SDispatcherTimes::SDispatcherTimes( void )
    : callTimeoutMs( CFleetHubDispatcher::DefaultCallTimeoutMs )
    , busyRetryMs( CFleetHubDispatcher::DefaultBusyRetryMs )
    , parkTimeoutMs( CFleetHubDispatcher::DefaultParkTimeoutMs )
    , bindWaitMs( CFleetHubDispatcher::DefaultBindWaitMs )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetHubServiceHost::CFleetHubServiceHost( DRNUTILS::CRemoteServiceHost& host    ,
                                            CFleetCoordinator& coordinator        ,
                                            MT::CMutex& coordinatorLock           )
    : CORE::CObserver()
    , CIFleetAccessPolicy()
    , m_host( host )
    , m_coordinator( coordinator )
    , m_coordinatorLock( coordinatorLock )
    , m_contract()
    , m_hubService( coordinator, coordinatorLock, *this )
    , m_dispatcher( GUCEF_NULL )
    , m_times()
    , m_nodeRoles()
    , m_attached( false )
    , m_registered( false )
{GUCEF_TRACE;

    m_nodeRoles.insert( CFleetHubLink::FleetNodeRole );
}

/*-------------------------------------------------------------------------*/

CFleetHubServiceHost::~CFleetHubServiceHost()
{GUCEF_TRACE;

    Detach();
    SignalUpcomingObserverDestruction();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetHubServiceHost::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetHubServiceHost";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::SetNodeRoles( const CORE::CString::StringSet& roles )
{GUCEF_TRACE;

    m_nodeRoles = roles;
}

/*-------------------------------------------------------------------------*/

const CORE::CString::StringSet&
CFleetHubServiceHost::GetNodeRoles( void ) const
{GUCEF_TRACE;

    return m_nodeRoles;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::SetDispatcherTimes( const SDispatcherTimes& times )
{GUCEF_TRACE;

    m_times = times;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::SetPollIntervalSecs( UInt32 pollIntervalSecs )
{GUCEF_TRACE;

    m_hubService.SetPollIntervalSecs( pollIntervalSecs );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubServiceHost::GetRoleList( void ) const
{GUCEF_TRACE;

    CORE::CString list;
    CORE::CString::StringSet::const_iterator i = m_nodeRoles.begin();
    for ( ; i != m_nodeRoles.end(); ++i )
    {
        if ( !list.IsNULLOrEmpty() )
            list += ',';
        list += (*i);
    }
    return list;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubServiceHost::Attach( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_attached )
        return true;
    if ( m_contract.IsNULL() )
    {
        m_contract = CFleetContract::BuildFleetContract( error );
        if ( m_contract.IsNULL() )
            return false;
    }

    // a node may call the Fleet service; nothing else of the contract is the host's
    m_host.GetAccessRules().AddRule( CORE::CString( CFleetContract::ContractName ) + "." + CFleetContract::FleetServiceName + "/*", m_nodeRoles, CORE::CString::StringSet() );
    m_host.Subscribe( this );
    m_attached = true;
    if ( m_host.IsRunning() && !Serve() )
    {
        error = "the Fleet service cannot be registered on the host";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::Detach( void )
{GUCEF_TRACE;

    if ( !m_attached )
        return;
    StopServing();
    m_host.Unsubscribe( this );
    m_host.GetAccessRules().RemoveRule( CORE::CString( CFleetContract::ContractName ) + "." + CFleetContract::FleetServiceName + "/*" );
    m_attached = false;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubServiceHost::Serve( void )
{GUCEF_TRACE;

    COMCORE::CRpcHost* rpcHost = m_host.GetRpcHost();
    if ( GUCEF_NULL == rpcHost )
        return false;
    if ( !m_registered )
    {
        if ( !m_host.RegisterService( m_contract, CFleetContract::FleetServiceName, &m_hubService, COMCORE::RPC_EXECUTION_THREAD_POOL ) )
            return false;
        m_registered = true;
    }
    if ( GUCEF_NULL == m_dispatcher )
    {
        m_dispatcher = GUCEF_NEW CFleetHubDispatcher( *rpcHost, m_coordinator, m_coordinatorLock, *this );
        m_dispatcher->SetCallTimeoutMs( m_times.callTimeoutMs );
        m_dispatcher->SetBusyRetryMs( m_times.busyRetryMs );
        m_dispatcher->SetParkTimeoutMs( m_times.parkTimeoutMs );
        m_dispatcher->SetBindWaitMs( m_times.bindWaitMs );
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubServiceHost: the fleet is served on " << m_host.GetSettings().serviceName << " for the roles " << GetRoleList() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::StopServing( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_dispatcher )
    {
        GUCEF_DELETE m_dispatcher;
        m_dispatcher = GUCEF_NULL;
    }
    if ( m_registered )
    {
        // waits for the handlers on the pool threads, so the service may go after this
        COMCORE::CRpcServiceSetPtr services = m_host.GetServiceSet();
        if ( !services.IsNULL() )
            services->UnregisterService( m_contract, CFleetContract::FleetServiceName );
        m_registered = false;
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier != &m_host )
        return;
    if ( DRNUTILS::CRemoteServiceHost::RpcHostStartedEvent == eventId )
    {
        // a new RPC host: the registration of the old one went with it
        m_registered = false;
        if ( GUCEF_NULL != m_dispatcher )
        {
            GUCEF_DELETE m_dispatcher;
            m_dispatcher = GUCEF_NULL;
        }
        if ( !Serve() )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "FleetHubServiceHost: the Fleet service cannot be registered on the started host" );
    }
    else
    if ( DRNUTILS::CRemoteServiceHost::RpcHostStoppingEvent == eventId )
    {
        StopServing();
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubServiceHost::Pump( UInt64 nowUtcMs )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_dispatcher )
        m_dispatcher->Pump( nowUtcMs );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubServiceHost::IsServing( void ) const
{GUCEF_TRACE;

    return m_registered && GUCEF_NULL != m_dispatcher;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::CPairingWindowRequest
CFleetHubServiceHost::MakePairingWindowRequest( UInt32 seconds, UInt32 count ) const
{GUCEF_TRACE;

    DRNUTILS::CPairingWindowRequest request;
    request.deviceKind = NodeDeviceKind;
    request.roles = m_nodeRoles;
    request.seconds = seconds;
    request.count = count;
    request.hasRequireConfirmation = true;
    request.requireConfirmation = false;      // the code is the operator's approval: the node pairs unattended
    return request;
}

/*-------------------------------------------------------------------------*/

CFleetHubService&
CFleetHubServiceHost::GetHubService( void )
{GUCEF_TRACE;

    return m_hubService;
}

/*-------------------------------------------------------------------------*/

CFleetHubDispatcher*
CFleetHubServiceHost::GetDispatcher( void ) const
{GUCEF_TRACE;

    return m_dispatcher;
}

/*-------------------------------------------------------------------------*/

DRNUTILS::CRemoteServiceHost&
CFleetHubServiceHost::GetHost( void ) const
{GUCEF_TRACE;

    return m_host;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubServiceHost::GetVerifiedMachineId( const COMCORE::CRpcPrincipal& principal, CORE::CString& machineId ) const
{GUCEF_TRACE;

    // the transport verified the device token: "drn:<deviceId>"
    if ( !principal.isAuthenticated )
        return false;
    machineId = DRNUTILS::CDeviceAccessRules::DeviceIdOfPrincipal( principal );
    return !machineId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubServiceHost::IsApprovedMachine( const COMCORE::CRpcPrincipal& principal, const CORE::CString& machineId ) const
{GUCEF_TRACE;

    // the registry as it is now: a revoked device or one without a node role is not part of the fleet any more
    DRNUTILS::CDeviceRecord record;
    if ( !m_host.GetDeviceRegistry().Find( machineId, record ) || !record.IsActive() )
        return false;
    CORE::CString::StringSet::const_iterator i = m_nodeRoles.begin();
    for ( ; i != m_nodeRoles.end(); ++i )
        if ( record.HasRole( *i ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
