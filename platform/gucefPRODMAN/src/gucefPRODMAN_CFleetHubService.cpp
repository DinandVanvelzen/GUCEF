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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_COMCORE_CRPCSERVERCALL_H
#include "gucefCOMCORE_CRpcServerCall.h"
#define GUCEF_COMCORE_CRPCSERVERCALL_H
#endif /* GUCEF_COMCORE_CRPCSERVERCALL_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#include "gucefPRODMAN_CFleetHubService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PRODMAN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 CFleetHubService::DefaultLockWaitTimeoutMs;
const UInt32 CFleetHubService::DefaultPollIntervalSecs;
const UInt32 CFleetHubService::MaxProgressEntries;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
ProgressKey( const CORE::CString& machineId, const CORE::CString& orderId )
{GUCEF_TRACE;

    CORE::CString key = machineId;
    key += '\n';
    key += orderId;
    return key;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetHubService::CFleetHubService( CFleetCoordinator& coordinator        ,
                                    MT::CMutex& coordinatorLock           ,
                                    const CIFleetAccessPolicy& policy     )
    : COMCORE::CRpcServiceImpl()
    , m_coordinator( coordinator )
    , m_coordinatorLock( coordinatorLock )
    , m_policy( policy )
    , m_lock()
    , m_pollIntervalSecs( DefaultPollIntervalSecs )
    , m_lockWaitTimeoutMs( DefaultLockWaitTimeoutMs )
    , m_progress()
    , m_announces( 0 )
    , m_reports( 0 )
    , m_ignoredReports( 0 )
    , m_pendingQueries( 0 )
    , m_refusals( 0 )
    , m_busyAnswers( 0 )
    , m_failures( 0 )
{GUCEF_TRACE;

    BindMethod( "Announce", GUCEF_NEW THandler( this, &CFleetHubService::OnAnnounce ) );
    BindMethod( "ReportStatus", GUCEF_NEW THandler( this, &CFleetHubService::OnReportStatus ) );
    BindMethod( "GetPendingOrders", GUCEF_NEW THandler( this, &CFleetHubService::OnGetPendingOrders ) );
}

/*-------------------------------------------------------------------------*/

CFleetHubService::~CFleetHubService()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFleetHubService::RegisterWith( COMCORE::CRpcHost& host                  ,
                                const COMCORE::CRpcContractPtr& contract ,
                                COMCORE::TRpcExecutionMode mode          )
{GUCEF_TRACE;

    if ( contract.IsNULL() )
        return false;
    return host.RegisterService( contract, CFleetContract::FleetServiceName, this, mode );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::SetPollIntervalSecs( UInt32 pollIntervalSecs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_pollIntervalSecs = pollIntervalSecs;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubService::GetPollIntervalSecs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_pollIntervalSecs;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::SetLockWaitTimeoutMs( UInt32 timeoutMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_lockWaitTimeoutMs = timeoutMs;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubService::GetLockWaitTimeoutMs( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_lockWaitTimeoutMs;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubService::GetNodeProgress( const CORE::CString& machineId ,
                                   const CORE::CString& orderId   ,
                                   UInt64& bytesDone              ,
                                   UInt64& bytesTotal             ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TProgressMap::const_iterator i = m_progress.find( ProgressKey( machineId, orderId ) );
    if ( i == m_progress.end() )
        return false;
    bytesDone = (*i).second.bytesDone;
    bytesTotal = (*i).second.bytesTotal;
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64 CFleetHubService::GetAnnounceCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_announces; }
UInt64 CFleetHubService::GetReportCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_reports; }
UInt64 CFleetHubService::GetIgnoredReportCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_ignoredReports; }
UInt64 CFleetHubService::GetPendingOrderQueryCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_pendingQueries; }
UInt64 CFleetHubService::GetRefusedCallCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_refusals; }
UInt64 CFleetHubService::GetBusyAnswerCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_busyAnswers; }
UInt64 CFleetHubService::GetFailedCallCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_failures; }

/*-------------------------------------------------------------------------*/

UInt64
CFleetHubService::GetUtcNowMs( void ) const
{GUCEF_TRACE;

    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::Count( UInt64& counter )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ++counter;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::AnswerBusy( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    Count( m_busyAnswers );
    call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNAVAILABLE, "the hub is busy, try again" ) );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::AnswerFailure( COMCORE::CRpcServerCall& call, const char* what )
{GUCEF_TRACE;

    Count( m_failures );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubService: " << what << " of " << call.GetPrincipal().subject << " failed with an exception" );
    call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INTERNAL, CORE::CString( "the hub could not take the " ) + what ) );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::RecordNotApproved( const CORE::CString& machineId )
{GUCEF_TRACE;

    MT::TLockStatus lockStatus = MT::LOCKSTATUS_OPERATION_FAILED;
    MT::CScopeMutex lock( m_coordinatorLock, GetLockWaitTimeoutMs(), lockStatus );
    if ( !lock.IsLocked() )
        return;
    CFleetNodeInfo node;
    if ( m_coordinator.GetNodeInfo( machineId, node ) && node.approved )
    {
        node.approved = false;
        m_coordinator.OnNodeAnnounced( node, GetUtcNowMs() );
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubService::Admit( COMCORE::CRpcServerCall& call, const CORE::CString& requestMachineId )
{GUCEF_TRACE;

    const COMCORE::CRpcPrincipal& principal = call.GetPrincipal();
    CORE::CString verified;
    bool isMachine = false;
    bool isApproved = false;
    try
    {
        isMachine = m_policy.GetVerifiedMachineId( principal, verified );
        isApproved = isMachine && verified == requestMachineId && m_policy.IsApprovedMachine( principal, verified );
    }
    catch ( ... )
    {
        AnswerFailure( call, "access check" );
        return false;
    }

    if ( !isMachine )
    {
        Count( m_refusals );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubService: Refused a call of " << principal.subject << ": not a verified machine" );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "not a verified machine" ) );
        return false;
    }
    if ( verified != requestMachineId )
    {
        Count( m_refusals );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubService: Refused a call of machine " << verified << " for machine \"" <<
            requestMachineId << "\": a node speaks only for itself" );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "the request is of another machine than the caller" ) );
        return false;
    }
    if ( !isApproved )
    {
        Count( m_refusals );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubService: Refused a call of machine " << verified << ": it is not approved" );
        try
        {
            RecordNotApproved( verified );
        }
        catch ( ... )
        {
            Count( m_failures );
        }
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_PERMISSION_DENIED, "the machine is not approved" ) );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetHubService::OnAnnounce( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    CFleetNodeInfo node;
    CORE::CString agentVersion;
    const bool readable = CFleetContract::ReadAnnounceRequest( call.GetRequest(), node, agentVersion );
    if ( !Admit( call, node.machineId ) )
        return COMCORE::RPC_HANDLER_DONE;
    if ( !readable )
    {
        Count( m_refusals );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "the announcement has a target without a product" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    // the access check passed: the machine is verified and approved, and it has a session now
    node.approved = true;
    node.connected = true;
    const UInt64 nowMs = GetUtcNowMs();
    try
    {
        MT::TLockStatus lockStatus = MT::LOCKSTATUS_OPERATION_FAILED;
        MT::CScopeMutex lock( m_coordinatorLock, GetLockWaitTimeoutMs(), lockStatus );
        if ( !lock.IsLocked() )
        {
            AnswerBusy( call );
            return COMCORE::RPC_HANDLER_DONE;
        }
        m_coordinator.OnNodeAnnounced( node, nowMs );
    }
    catch ( ... )
    {
        AnswerFailure( call, "announcement" );
        return COMCORE::RPC_HANDLER_DONE;
    }
    Count( m_announces );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetHubService: Node " << node.machineId << " (" << node.name << ", " << agentVersion <<
        ") announced " << node.targets.size() << " targets" );

    COMCORE::CRpcMessage response = call.NewResponse();
    CFleetContract::WriteAnnounceResponse( true, nowMs, GetPollIntervalSecs(), response );
    call.Reply( response );
    return COMCORE::RPC_HANDLER_DONE;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubService::KeepProgress( const CORE::CString& machineId, const CFleetNodeOrderStatus& status )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    const CORE::CString key = ProgressKey( machineId, status.orderId );
    if ( IsFleetNodeStateTerminal( status.state ) )
    {
        m_progress.erase( key );
        return;
    }
    if ( 0 == status.bytesDone && 0 == status.bytesTotal )
        return;
    TProgressMap::iterator i = m_progress.find( key );
    if ( i == m_progress.end() )
    {
        if ( m_progress.size() >= MaxProgressEntries )
            return;
        SProgress progress;
        progress.bytesDone = status.bytesDone;
        progress.bytesTotal = status.bytesTotal;
        m_progress[ key ] = progress;
        return;
    }
    (*i).second.bytesDone = status.bytesDone;
    (*i).second.bytesTotal = status.bytesTotal;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetHubService::OnReportStatus( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    CORE::CString machineId;
    CFleetNodeOrderStatus status;
    const bool readable = CFleetContract::ReadReportStatusRequest( call.GetRequest(), machineId, status );
    if ( !Admit( call, machineId ) )
        return COMCORE::RPC_HANDLER_DONE;
    if ( !readable )
    {
        Count( m_refusals );
        call.Fail( COMCORE::CRpcStatus( COMCORE::RPC_STATUS_INVALID_ARGUMENT, "a report needs an order id and a known state" ) );
        return COMCORE::RPC_HANDLER_DONE;
    }

    bool ok = false;
    try
    {
        MT::TLockStatus lockStatus = MT::LOCKSTATUS_OPERATION_FAILED;
        MT::CScopeMutex lock( m_coordinatorLock, GetLockWaitTimeoutMs(), lockStatus );
        if ( !lock.IsLocked() )
        {
            AnswerBusy( call );
            return COMCORE::RPC_HANDLER_DONE;
        }
        const UInt64 ignoredBefore = m_coordinator.GetIgnoredReportCount();
        const bool taken = m_coordinator.OnNodeStatus( machineId, status.orderId, status.state, status.detail, GetUtcNowMs() );
        ok = taken || m_coordinator.GetIgnoredReportCount() == ignoredBefore;
    }
    catch ( ... )
    {
        AnswerFailure( call, "report" );
        return COMCORE::RPC_HANDLER_DONE;
    }

    if ( ok )
    {
        Count( m_reports );
        KeepProgress( machineId, status );
    }
    else
        Count( m_ignoredReports );

    COMCORE::CRpcMessage response = call.NewResponse();
    CFleetContract::WriteReportStatusResponse( ok, response );
    call.Reply( response );
    return COMCORE::RPC_HANDLER_DONE;
}

/*-------------------------------------------------------------------------*/

COMCORE::TRpcHandlerResult
CFleetHubService::OnGetPendingOrders( COMCORE::CRpcServerCall& call )
{GUCEF_TRACE;

    const CORE::CString machineId = CFleetContract::ReadGetPendingOrdersRequest( call.GetRequest() );
    if ( !Admit( call, machineId ) )
        return COMCORE::RPC_HANDLER_DONE;

    TFleetCommandVector actions;
    try
    {
        MT::TLockStatus lockStatus = MT::LOCKSTATUS_OPERATION_FAILED;
        MT::CScopeMutex lock( m_coordinatorLock, GetLockWaitTimeoutMs(), lockStatus );
        if ( !lock.IsLocked() )
        {
            AnswerBusy( call );
            return COMCORE::RPC_HANDLER_DONE;
        }
        m_coordinator.GetPendingActions( machineId, GetUtcNowMs(), actions );
    }
    catch ( ... )
    {
        AnswerFailure( call, "query of pending orders" );
        return COMCORE::RPC_HANDLER_DONE;
    }
    Count( m_pendingQueries );

    COMCORE::CRpcMessage response = call.NewResponse();
    CFleetContract::WriteGetPendingOrdersResponse( actions, response );
    call.Reply( response );
    return COMCORE::RPC_HANDLER_DONE;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
