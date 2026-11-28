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

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_COMCORE_CRPCCALLRESULT_H
#include "gucefCOMCORE_CRpcCallResult.h"
#define GUCEF_COMCORE_CRPCCALLRESULT_H
#endif /* GUCEF_COMCORE_CRPCCALLRESULT_H ? */

#ifndef GUCEF_COMCORE_CRPCCALLOPTIONS_H
#include "gucefCOMCORE_CRpcCallOptions.h"
#define GUCEF_COMCORE_CRPCCALLOPTIONS_H
#endif /* GUCEF_COMCORE_CRPCCALLOPTIONS_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#include "gucefPRODMAN_CFleetHubDispatcher.h"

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

const UInt32 CFleetHubDispatcher::DefaultCallTimeoutMs;
const UInt32 CFleetHubDispatcher::DefaultBusyRetryMs;
const UInt32 CFleetHubDispatcher::DefaultParkTimeoutMs;
const UInt32 CFleetHubDispatcher::DefaultMaxCallsInFlight;
const UInt32 CFleetHubDispatcher::DefaultLockWaitTimeoutMs;
const UInt32 CFleetHubDispatcher::DefaultBindWaitMs;

/** A call that is not answered this long after its deadline is given up locally */
static const UInt64 CallGraceMs = 5000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetHubDispatcher::CFleetHubDispatcher( COMCORE::CRpcHost& host            ,
                                          CFleetCoordinator& coordinator     ,
                                          MT::CMutex& coordinatorLock        ,
                                          const CIFleetAccessPolicy& policy  )
    : CORE::CObserver()
    , m_host( host )
    , m_coordinator( coordinator )
    , m_coordinatorLock( coordinatorLock )
    , m_policy( policy )
    , m_pumpLock()
    , m_lock()
    , m_sessions()
    , m_nextSerial( 1 )
    , m_disconnected()
    , m_calls()
    , m_queue()
    , m_outcomes()
    , m_callTimeoutMs( DefaultCallTimeoutMs )
    , m_busyRetryMs( DefaultBusyRetryMs )
    , m_parkTimeoutMs( DefaultParkTimeoutMs )
    , m_maxCallsInFlight( DefaultMaxCallsInFlight )
    , m_lockWaitTimeoutMs( DefaultLockWaitTimeoutMs )
    , m_bindWaitMs( DefaultBindWaitMs )
    , m_commandsSent( 0 )
    , m_answers( 0 )
    , m_callFailures( 0 )
    , m_leftToPull( 0 )
{GUCEF_TRACE;

    typedef CORE::CTEventHandlerFunctor< CFleetHubDispatcher > TEventCallback;
    TEventCallback created( this, &CFleetHubDispatcher::OnEndpointCreated );
    TEventCallback closed( this, &CFleetHubDispatcher::OnEndpointClosed );
    SubscribeTo( &m_host, COMCORE::CRpcHost::EndpointCreatedEvent, created );
    SubscribeTo( &m_host, COMCORE::CRpcHost::EndpointClosedEvent, closed );

    // sessions that came before the dispatcher; one that comes meanwhile is added once
    GUCEF::vector< COMCORE::CRpcEndpointPtr > endpoints;
    m_host.GetEndpoints( endpoints );
    for ( size_t i=0; i<endpoints.size(); ++i )
        AddSession( endpoints[ i ] );
}

/*-------------------------------------------------------------------------*/

CFleetHubDispatcher::~CFleetHubDispatcher()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_calls.size(); ++i )
        GUCEF_DELETE m_calls[ i ].future;
    m_calls.clear();
    m_sessions.clear();
}

/*-------------------------------------------------------------------------*/

void CFleetHubDispatcher::SetCallTimeoutMs( UInt32 timeoutMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_callTimeoutMs = timeoutMs; }
void CFleetHubDispatcher::SetBusyRetryMs( UInt32 retryMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_busyRetryMs = retryMs; }
void CFleetHubDispatcher::SetParkTimeoutMs( UInt32 timeoutMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_parkTimeoutMs = timeoutMs; }
void CFleetHubDispatcher::SetMaxCallsInFlight( UInt32 maxCalls ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_maxCallsInFlight = maxCalls > 0 ? maxCalls : 1; }
void CFleetHubDispatcher::SetLockWaitTimeoutMs( UInt32 timeoutMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_lockWaitTimeoutMs = timeoutMs; }
void CFleetHubDispatcher::SetBindWaitMs( UInt32 waitMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_bindWaitMs = waitMs; }

UInt32 CFleetHubDispatcher::GetCallsInFlight( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return (UInt32) m_calls.size(); }
UInt32 CFleetHubDispatcher::GetQueuedCommandCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return (UInt32) m_queue.size(); }
UInt64 CFleetHubDispatcher::GetCommandsSent( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_commandsSent; }
UInt64 CFleetHubDispatcher::GetAnswersReceived( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_answers; }
UInt64 CFleetHubDispatcher::GetCallFailures( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_callFailures; }
UInt64 CFleetHubDispatcher::GetCommandsLeftToPull( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_leftToPull; }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetHubDispatcher::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetHubDispatcher";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetHubDispatcher::GetMachineCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    CORE::CString::StringSet machines;
    for ( size_t i=0; i<m_sessions.size(); ++i )
        machines.insert( m_sessions[ i ].machineId );
    return (UInt32) machines.size();
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubDispatcher::HasSession( const CORE::CString& machineId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_sessions.size(); ++i )
        if ( m_sessions[ i ].machineId == machineId )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubDispatcher::HasPushPath( const CORE::CString& machineId ) const
{GUCEF_TRACE;

    COMCORE::CRpcEndpointPtr endpoint;
    COMCORE::CRpcMethodRef ref;
    UInt64 serial = 0;
    bool mayAppear = false;
    return FindPushSession( machineId, endpoint, ref, FLEETCOMMAND_PREPARE, serial, mayAppear );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFleetHubDispatcher::QueueKey( const CFleetCommand& command )
{GUCEF_TRACE;

    CORE::CString key = command.machineId;
    key += '\n';
    key += command.orderId;
    return key;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::AddSession( const COMCORE::CRpcEndpointPtr& endpoint )
{GUCEF_TRACE;

    if ( endpoint.IsNULL() )
        return;

    // only sessions of verified, approved machines are followed; asked outside the lock (code of the application)
    const COMCORE::CRpcPrincipal principal = endpoint->GetPeerPrincipal();
    CORE::CString machineId;
    bool approved = false;
    try
    {
        approved = m_policy.GetVerifiedMachineId( principal, machineId ) && m_policy.IsApprovedMachine( principal, machineId );
    }
    catch ( ... )
    {
        approved = false;
    }
    if ( !approved )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetHubDispatcher: A session of " << principal.subject << " is not of an approved machine: no commands go over it" );
        return;
    }

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_sessions.size(); ++i )
        if ( m_sessions[ i ].endpoint.GetPointerAlways() == endpoint.GetPointerAlways() )
            return;
    SSession session;
    session.endpoint = endpoint;
    session.machineId = machineId;
    session.serial = m_nextSerial++;
    session.push = PUSH_UNKNOWN;
    session.establishedSeenMs = 0;
    m_sessions.push_back( session );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetHubDispatcher: Machine " << machineId << " has a new session" );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::RemoveSession( const COMCORE::CRpcEndpoint* endpoint )
{GUCEF_TRACE;

    // the reference to the endpoint goes after the lock
    COMCORE::CRpcEndpointPtr removed;
    {
        MT::CScopeMutex lock( m_lock );
        CORE::CString machineId;
        for ( size_t i=0; i<m_sessions.size(); ++i )
        {
            if ( m_sessions[ i ].endpoint.GetPointerAlways() == endpoint )
            {
                machineId = m_sessions[ i ].machineId;
                removed = m_sessions[ i ].endpoint;
                m_sessions.erase( m_sessions.begin() + i );
                break;
            }
        }
        if ( machineId.IsNULLOrEmpty() )
            return;
        for ( size_t i=0; i<m_sessions.size(); ++i )
            if ( m_sessions[ i ].machineId == machineId )
                return;
        m_disconnected.push_back( machineId );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::OnEndpointCreated( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    COMCORE::CRpcEndpointEventData* data = static_cast< COMCORE::CRpcEndpointEventData* >( eventData );
    if ( GUCEF_NULL != data )
        AddSession( data->endpoint );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::OnEndpointClosed( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    COMCORE::CRpcEndpointEventData* data = static_cast< COMCORE::CRpcEndpointEventData* >( eventData );
    if ( GUCEF_NULL != data && !data->endpoint.IsNULL() )
        RemoveSession( data->endpoint.GetPointerAlways() );
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::SetSessionPush( UInt64 serial, EPushState push )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_sessions.size(); ++i )
    {
        if ( m_sessions[ i ].serial == serial )
        {
            m_sessions[ i ].push = push;
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::ClassifySessions( UInt64 nowMs )
{GUCEF_TRACE;

    // the sessions to look at, copied: the endpoints are called without the lock
    GUCEF::vector< SSession > unknown;
    GUCEF::vector< const COMCORE::CRpcEndpoint* > closed;
    UInt32 bindWaitMs = 0;
    {
        MT::CScopeMutex lock( m_lock );
        bindWaitMs = m_bindWaitMs;
        for ( size_t i=0; i<m_sessions.size(); ++i )
            if ( PUSH_UNKNOWN == m_sessions[ i ].push )
                unknown.push_back( m_sessions[ i ] );
    }

    for ( size_t i=0; i<unknown.size(); ++i )
    {
        SSession& session = unknown[ i ];
        const COMCORE::TRpcSessionState state = session.endpoint->GetState();
        if ( COMCORE::RPC_SESSIONSTATE_CLOSED == state )
        {
            closed.push_back( session.endpoint.GetPointerAlways() );
            continue;
        }
        if ( COMCORE::RPC_SESSIONSTATE_ESTABLISHED != state )
            continue;

        // the HELLO of the node listed what it offers: binding is decided at once for a contract this side has, after
        // a fetch of the contract from the node otherwise
        if ( 0 == session.establishedSeenMs )
        {
            session.establishedSeenMs = nowMs > 0 ? nowMs : 1;
            session.endpoint->AddWantedContract( CFleetContract::ContractName, CFleetContract::ContractMajor );
        }
        EPushState push = PUSH_UNKNOWN;
        if ( session.endpoint->IsContractBound( CFleetContract::ContractName, CFleetContract::ContractMajor ) )
        {
            COMCORE::CRpcStatus status;
            if ( session.endpoint->ResolveMethod( CFleetContract::PreparePath, session.refs[ 0 ], status ) &&
                 session.endpoint->ResolveMethod( CFleetContract::ApplyPath, session.refs[ 1 ], status ) &&
                 session.endpoint->ResolveMethod( CFleetContract::AbortPath, session.refs[ 2 ], status ) )
                push = PUSH_AVAILABLE;
            else
                push = PUSH_NONE;
        }
        else
        if ( nowMs >= session.establishedSeenMs + bindWaitMs )
        {
            push = PUSH_NONE;
        }
        if ( PUSH_NONE == push )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubDispatcher: The session of machine " << session.machineId <<
                " does not offer " << CFleetContract::ContractName << ": the node gets its orders by pulling them" );
        }

        MT::CScopeMutex lock( m_lock );
        for ( size_t s=0; s<m_sessions.size(); ++s )
        {
            if ( m_sessions[ s ].serial == session.serial )
            {
                m_sessions[ s ].push = push;
                m_sessions[ s ].establishedSeenMs = session.establishedSeenMs;
                for ( UInt32 r=0; r<3; ++r )
                    m_sessions[ s ].refs[ r ] = session.refs[ r ];
                break;
            }
        }
    }
    unknown.clear();

    // a session that closed without the event of the host (yet): forgotten as on the event
    for ( size_t i=0; i<closed.size(); ++i )
        RemoveSession( closed[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CFleetHubDispatcher::FindPushSession( const CORE::CString& machineId    ,
                                      COMCORE::CRpcEndpointPtr& endpoint ,
                                      COMCORE::CRpcMethodRef& ref        ,
                                      TFleetCommandType type             ,
                                      UInt64& serial                     ,
                                      bool& mayAppear                    ) const
{GUCEF_TRACE;

    const UInt32 refIndex = FLEETCOMMAND_APPLY == type ? 1 : ( FLEETCOMMAND_ABORT == type ? 2 : 0 );
    mayAppear = true;
    bool hasSession = false;
    bool hasCandidate = false;
    GUCEF::vector< SSession > candidates;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_sessions.size(); ++i )
        {
            const SSession& session = m_sessions[ i ];
            if ( session.machineId != machineId )
                continue;
            hasSession = true;
            if ( PUSH_NONE != session.push )
                hasCandidate = true;
            if ( PUSH_AVAILABLE == session.push )
                candidates.push_back( session );
        }
    }

    // the newest established session that takes commands
    const SSession* best = GUCEF_NULL;
    for ( size_t i=0; i<candidates.size(); ++i )
    {
        if ( COMCORE::RPC_SESSIONSTATE_ESTABLISHED != candidates[ i ].endpoint->GetState() )
            continue;
        if ( GUCEF_NULL == best || candidates[ i ].serial > best->serial )
            best = &candidates[ i ];
    }

    // without any session the machine's session may not be known yet; with sessions that all refuse commands it pulls
    mayAppear = !hasSession || hasCandidate;
    if ( GUCEF_NULL == best )
        return false;
    endpoint = best->endpoint;
    ref = best->refs[ refIndex ];
    serial = best->serial;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::HandleAnswer( const SCall& call, const COMCORE::CRpcCallResult& result, UInt64 nowMs )
{GUCEF_TRACE;

    const CFleetCommand& command = call.command;
    if ( result.status.IsOk() )
    {
        TFleetNodeDecision decision = FLEETDECISION_BUSY;
        CORE::CString reason;
        if ( !CFleetContract::ReadDecisionResponse( result.response, decision, reason ) )
        {
            MT::CScopeMutex lock( m_lock );
            ++m_callFailures;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubDispatcher: Machine " << command.machineId <<
                " answered " << command.ToString() << " with a result this hub does not know" );
            return;
        }

        MT::CScopeMutex lock( m_lock );
        ++m_answers;
        TFleetNodeState state = FLEETNODESTATE_PENDING;
        if ( CFleetContract::GetReportedStateOfDecision( command.type, decision, state ) )
        {
            SOutcome outcome;
            outcome.machineId = command.machineId;
            outcome.orderId = command.orderId;
            outcome.state = state;
            outcome.detail = reason;
            outcome.alreadyAtSequence = FLEETDECISION_ALREADY_DONE == decision && FLEETCOMMAND_PREPARE == command.type;
            m_outcomes.push_back( outcome );
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetHubDispatcher: Machine " << command.machineId << " answered " <<
                CFleetContract::DecisionToWire( decision ) << " to " << command.ToString() << ": " << reason );
        }
        else
        if ( FLEETDECISION_BUSY == decision )
        {
            // again later, unless a newer command for the node and order is waiting already
            const CORE::CString key = QueueKey( command );
            if ( m_queue.find( key ) == m_queue.end() )
            {
                SQueued queued;
                queued.command = command;
                queued.dueMs = nowMs + m_busyRetryMs;
                queued.queuedMs = nowMs;
                queued.waitsForSession = false;
                m_queue[ key ] = queued;
            }
        }
        return;
    }

    switch ( result.status.code )
    {
        case COMCORE::RPC_STATUS_UNIMPLEMENTED:
        case COMCORE::RPC_STATUS_NOT_FOUND:
        case COMCORE::RPC_STATUS_PERMISSION_DENIED:
        case COMCORE::RPC_STATUS_FAILED_PRECONDITION:
        {
            // this session does not take commands: the node pulls over it
            SetSessionPush( call.sessionSerial, PUSH_NONE );
            MT::CScopeMutex lock( m_lock );
            ++m_callFailures;
            ++m_leftToPull;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubDispatcher: Machine " << command.machineId << " does not take commands over its session (" <<
                result.status.ToString() << "): it gets " << command.ToString() << " by pulling" );
            break;
        }
        default:
        {
            MT::CScopeMutex lock( m_lock );
            ++m_callFailures;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubDispatcher: " << command.ToString() << " failed: " << result.status.ToString() <<
                "; the coordinator sends it again" );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::CollectAnswers( UInt64 nowMs )
{GUCEF_TRACE;

    TCallVector done;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_calls.size(); )
        {
            SCall& call = m_calls[ i ];
            const bool late = nowMs > call.sentMs + m_callTimeoutMs + CallGraceMs;
            if ( call.future->IsReady() || late )
            {
                done.push_back( call );
                m_calls.erase( m_calls.begin() + i );
            }
            else
                ++i;
        }
    }

    for ( size_t i=0; i<done.size(); ++i )
    {
        COMCORE::CRpcCallResult result;
        if ( !done[ i ].future->IsReady() || !COMCORE::CRpcEndpoint::TryGetCallResult( *done[ i ].future, result ) )
        {
            done[ i ].future->RequestCancellation();
            result.status = COMCORE::CRpcStatus( COMCORE::RPC_STATUS_DEADLINE_EXCEEDED, "no answer in time" );
        }
        GUCEF_DELETE done[ i ].future;
        done[ i ].future = GUCEF_NULL;
        HandleAnswer( done[ i ], result, nowMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::UpdateCoordinator( UInt64 nowMs, TFleetCommandVector& commands )
{GUCEF_TRACE;

    TOutcomeVector outcomes;
    CORE::CString::StringVector disconnected;
    UInt32 lockWaitTimeoutMs = 0;
    {
        MT::CScopeMutex lock( m_lock );
        outcomes.swap( m_outcomes );
        disconnected.swap( m_disconnected );
        lockWaitTimeoutMs = m_lockWaitTimeoutMs;
    }

    bool handed = false;
    try
    {
        MT::TLockStatus lockStatus = MT::LOCKSTATUS_OPERATION_FAILED;
        MT::CScopeMutex coordinatorLock( m_coordinatorLock, lockWaitTimeoutMs, lockStatus );
        if ( coordinatorLock.IsLocked() )
        {
            for ( size_t i=0; i<disconnected.size(); ++i )
            {
                // a machine that has a session again (it came back before this Pump) is not disconnected
                if ( !HasSession( disconnected[ i ] ) )
                    m_coordinator.OnNodeDisconnected( disconnected[ i ], nowMs );
            }
            for ( size_t i=0; i<outcomes.size(); ++i )
            {
                if ( outcomes[ i ].alreadyAtSequence )
                    m_coordinator.OnNodeAlreadyAtSequence( outcomes[ i ].machineId, outcomes[ i ].orderId, outcomes[ i ].detail, nowMs );
                else
                    m_coordinator.OnNodeStatus( outcomes[ i ].machineId, outcomes[ i ].orderId, outcomes[ i ].state, outcomes[ i ].detail, nowMs );
            }
            m_coordinator.Tick( nowMs );
            m_coordinator.TakeCommands( commands );
            handed = true;
        }
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetHubDispatcher: The coordinator failed with an exception" );
        handed = true;
    }

    if ( !handed )
    {
        // the coordinator is busy: what it was to be told waits for the next Pump
        MT::CScopeMutex lock( m_lock );
        m_outcomes.insert( m_outcomes.begin(), outcomes.begin(), outcomes.end() );
        m_disconnected.insert( m_disconnected.begin(), disconnected.begin(), disconnected.end() );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::QueueCommands( const TFleetCommandVector& commands, UInt64 nowMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<commands.size(); ++i )
    {
        // a newer command for the node and order replaces one that waits
        SQueued queued;
        queued.command = commands[ i ];
        queued.dueMs = nowMs;
        queued.queuedMs = nowMs;
        queued.waitsForSession = false;
        m_queue[ QueueKey( commands[ i ] ) ] = queued;
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::SendQueued( UInt64 nowMs )
{GUCEF_TRACE;

    // what is due, copied: the endpoints are called without the lock
    GUCEF::vector< SQueued > due;
    UInt32 room = 0;
    UInt32 callTimeoutMs = 0;
    UInt32 parkTimeoutMs = 0;
    {
        MT::CScopeMutex lock( m_lock );
        room = m_calls.size() < m_maxCallsInFlight ? m_maxCallsInFlight - (UInt32) m_calls.size() : 0;
        callTimeoutMs = m_callTimeoutMs;
        parkTimeoutMs = m_parkTimeoutMs;
        TQueueMap::iterator i = m_queue.begin();
        while ( i != m_queue.end() && due.size() < room )
        {
            if ( (*i).second.dueMs <= nowMs )
            {
                due.push_back( (*i).second );
                m_queue.erase( i++ );
            }
            else
                ++i;
        }
    }

    for ( size_t i=0; i<due.size(); ++i )
    {
        SQueued& queued = due[ i ];
        const CFleetCommand& command = queued.command;
        COMCORE::CRpcEndpointPtr endpoint;
        COMCORE::CRpcMethodRef ref;
        UInt64 serial = 0;
        bool mayAppear = false;
        if ( !FindPushSession( command.machineId, endpoint, ref, command.type, serial, mayAppear ) )
        {
            MT::CScopeMutex lock( m_lock );
            if ( !queued.waitsForSession )
            {
                queued.waitsForSession = true;
                queued.queuedMs = nowMs;
            }
            const CORE::CString key = QueueKey( command );
            if ( mayAppear && nowMs - queued.queuedMs < parkTimeoutMs && m_queue.find( key ) == m_queue.end() )
            {
                m_queue[ key ] = queued;
            }
            else
            {
                ++m_leftToPull;
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetHubDispatcher: No session of machine " << command.machineId <<
                    " takes commands: it gets " << command.ToString() << " by pulling" );
            }
            continue;
        }

        COMCORE::CRpcMessage request = endpoint->NewRequest( ref );
        if ( FLEETCOMMAND_ABORT == command.type )
            CFleetContract::WriteAbortRequest( command.orderId, request );
        else
            CFleetContract::WriteOrderRequest( command, request );
        COMCORE::CRpcCallOptions options;
        options.deadlineMs = callTimeoutMs;

        SCall call;
        call.command = command;
        call.future = GUCEF_NEW CORE::CFutureResult( endpoint->CallAsync( ref, request, options ) );
        call.sentMs = nowMs;
        call.sessionSerial = serial;

        MT::CScopeMutex lock( m_lock );
        m_calls.push_back( call );
        ++m_commandsSent;
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetHubDispatcher::Pump( UInt64 nowMs )
{GUCEF_TRACE;

    MT::CScopeMutex pumpLock( m_pumpLock );

    ClassifySessions( nowMs );
    CollectAnswers( nowMs );
    TFleetCommandVector commands;
    UpdateCoordinator( nowMs, commands );
    QueueCommands( commands, nowMs );
    SendQueued( nowMs );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
