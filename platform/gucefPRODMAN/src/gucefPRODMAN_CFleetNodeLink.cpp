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

#ifndef GUCEF_COMCORE_CRPCCALLOPTIONS_H
#include "gucefCOMCORE_CRpcCallOptions.h"
#define GUCEF_COMCORE_CRPCCALLOPTIONS_H
#endif /* GUCEF_COMCORE_CRPCCALLOPTIONS_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#include "gucefPRODMAN_CFleetNodeLink.h"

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

const UInt32 CFleetNodeLink::DefaultCallTimeoutMs;
const UInt32 CFleetNodeLink::DefaultBindTimeoutMs;
const UInt32 CFleetNodeLink::DefaultFirstRetryMs;
const UInt32 CFleetNodeLink::DefaultMaxRetryMs;
const UInt32 CFleetNodeLink::DefaultMaxReportAttempts;
const UInt32 CFleetNodeLink::DefaultMaxQueuedReports;
const UInt32 CFleetNodeLink::DefaultPollIntervalMs;
const UInt32 CFleetNodeLink::DefaultUnsupportedBackoffMs;
const UInt32 CFleetNodeLink::MinHubPollIntervalSecs;
const UInt32 CFleetNodeLink::MaxHubPollIntervalSecs;

/** A call that is not answered this long after its deadline is given up locally */
static const UInt64 CallGraceMs = 5000;

/** The orders of which the link remembers that the hub heard the end state; more than this and it forgets them all (they are reported again once) */
static const size_t MaxDeliveredOutcomes = 4096;

static const char* NoFleetSupport = "the hub has no fleet support";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetNodeLink::CFleetNodeLink( CIFleetNodeHandler& handler )
    : m_lock()
    , m_updateLock()
    , m_handler( handler )
    , m_endpoint()
    , m_node()
    , m_agentVersion()
    , m_state( STATE_NO_SESSION )
    , m_announceWanted( true )
    , m_bindingSinceMs( 0 )
    , m_bindingTimed( false )
    , m_announceFailures( 0 )
    , m_nextAnnounceMs( 0 )
    , m_reports()
    , m_reportAttempts( 0 )
    , m_nextReportMs( 0 )
    , m_localPollIntervalMs( DefaultPollIntervalMs )
    , m_hubPollIntervalSecs( 0 )
    , m_nextPollMs( 0 )
    , m_unsupportedUntilMs( 0 )
    , m_callTimeoutMs( DefaultCallTimeoutMs )
    , m_bindTimeoutMs( DefaultBindTimeoutMs )
    , m_firstRetryMs( DefaultFirstRetryMs )
    , m_maxRetryMs( DefaultMaxRetryMs )
    , m_maxReportAttempts( DefaultMaxReportAttempts )
    , m_maxQueuedReports( DefaultMaxQueuedReports )
    , m_unsupportedBackoffMs( DefaultUnsupportedBackoffMs )
    , m_hubClockOffsetMs( 0 )
    , m_lastOutcome()
    , m_announcesAccepted( 0 )
    , m_reportsSent( 0 )
    , m_reportsDropped( 0 )
    , m_pollsAnswered( 0 )
    , m_actionsPulled( 0 )
    , m_resyncWanted( true )
    , m_deliveredOutcomes()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CALL_KIND_COUNT; ++i )
    {
        m_calls[ i ].future = GUCEF_NULL;
        m_calls[ i ].deadlineMs = 0;
    }
}

/*-------------------------------------------------------------------------*/

CFleetNodeLink::~CFleetNodeLink()
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    ReleaseCalls();
    m_endpoint.Unlink();
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::ReleaseCalls( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<CALL_KIND_COUNT; ++i )
    {
        GUCEF_DELETE m_calls[ i ].future;
        m_calls[ i ].future = GUCEF_NULL;
        m_calls[ i ].deadlineMs = 0;
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::ResetSession( void )
{GUCEF_TRACE;

    ReleaseCalls();
    m_state = STATE_NO_SESSION;
    m_announceWanted = true;
    m_bindingTimed = false;
    m_announceFailures = 0;
    m_nextAnnounceMs = 0;
    m_reportAttempts = 0;
    m_nextReportMs = 0;
    m_nextPollMs = 0;
    m_resyncWanted = true;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::SetNodeInfo( const CFleetNodeInfo& node, const CORE::CString& agentVersion )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( node == m_node && agentVersion == m_agentVersion )
        return;
    m_node = node;
    m_agentVersion = agentVersion;
    m_announceWanted = true;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::SetTargets( const TFleetNodeTargetVector& targets )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( targets == m_node.targets )
        return;
    m_node.targets = targets;
    m_announceWanted = true;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::SetEndpoint( const COMCORE::CRpcEndpointPtr& endpoint )
{GUCEF_TRACE;

    // the old endpoint goes outside the lock
    COMCORE::CRpcEndpointPtr previous;
    {
        MT::CScopeMutex lock( m_lock );
        if ( m_endpoint.GetPointerAlways() == endpoint.GetPointerAlways() )
            return;
        previous = m_endpoint;
        m_endpoint = endpoint;
        ResetSession();
    }
    COMCORE::CRpcEndpointPtr wanting( endpoint );
    if ( !wanting.IsNULL() )
        wanting->AddWantedContract( CFleetContract::ContractName, CFleetContract::ContractMajor );
}

/*-------------------------------------------------------------------------*/

COMCORE::CRpcEndpointPtr
CFleetNodeLink::GetEndpoint( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_endpoint;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeLink::ReportStatus( const CFleetNodeOrderStatus& status )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );

    // progress of the same state replaces the one that waits (not the one on its way)
    const size_t firstWaiting = GUCEF_NULL != m_calls[ CALL_REPORT ].future ? 1 : 0;
    if ( m_reports.size() > firstWaiting )
    {
        CFleetNodeOrderStatus& last = m_reports.back();
        if ( last.orderId == status.orderId && last.state == status.state )
        {
            last = status;
            return true;
        }
    }
    if ( m_reports.size() >= m_maxQueuedReports )
    {
        ++m_reportsDropped;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: The report queue is full, dropped the report " <<
            CFleetContract::NodeStateToWire( status.state ) << " of order " << status.orderId );
        return false;
    }
    m_reports.push_back( status );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::PollPendingOrders( UInt32 intervalMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_localPollIntervalMs = intervalMs;
    m_nextPollMs = 0;
}

/*-------------------------------------------------------------------------*/

void CFleetNodeLink::SetCallTimeoutMs( UInt32 timeoutMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_callTimeoutMs = timeoutMs; }
void CFleetNodeLink::SetBindTimeoutMs( UInt32 timeoutMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_bindTimeoutMs = timeoutMs; }
void CFleetNodeLink::SetMaxReportAttempts( UInt32 attempts ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_maxReportAttempts = attempts > 0 ? attempts : 1; }
void CFleetNodeLink::SetMaxQueuedReports( UInt32 maxReports ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_maxQueuedReports = maxReports > 0 ? maxReports : 1; }
void CFleetNodeLink::SetUnsupportedBackoffMs( UInt64 backoffMs ) {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); m_unsupportedBackoffMs = backoffMs; }

void
CFleetNodeLink::SetRetryDelays( UInt32 firstRetryMs, UInt32 maxRetryMs )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_firstRetryMs = firstRetryMs > 0 ? firstRetryMs : 1;
    m_maxRetryMs = maxRetryMs >= m_firstRetryMs ? maxRetryMs : m_firstRetryMs;
}

/*-------------------------------------------------------------------------*/

CFleetNodeLink::TState CFleetNodeLink::GetState( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_state; }
CORE::CString CFleetNodeLink::GetLastOutcome( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_lastOutcome; }
bool CFleetNodeLink::IsHubWithoutFleetSupport( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return STATE_UNSUPPORTED == m_state; }
Int64 CFleetNodeLink::GetHubClockOffsetMs( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_hubClockOffsetMs; }
UInt32 CFleetNodeLink::GetQueuedReportCount( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return (UInt32) m_reports.size(); }
UInt64 CFleetNodeLink::GetAnnouncementsAccepted( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_announcesAccepted; }
UInt64 CFleetNodeLink::GetReportsSent( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_reportsSent; }
UInt64 CFleetNodeLink::GetReportsDropped( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_reportsDropped; }
UInt64 CFleetNodeLink::GetPollsAnswered( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_pollsAnswered; }
UInt64 CFleetNodeLink::GetActionsPulled( void ) const {GUCEF_TRACE; MT::CScopeMutex lock( m_lock ); return m_actionsPulled; }

/*-------------------------------------------------------------------------*/

UInt64
CFleetNodeLink::NextRetryDelay( UInt32 failures ) const
{GUCEF_TRACE;

    UInt64 delay = m_firstRetryMs;
    for ( UInt32 i=1; i<failures && delay < m_maxRetryMs; ++i )
        delay *= 2;
    return delay > m_maxRetryMs ? m_maxRetryMs : delay;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetNodeLink::GetPollIntervalMs( void ) const
{GUCEF_TRACE;

    if ( 0 != m_hubPollIntervalSecs )
        return (UInt64) m_hubPollIntervalSecs * 1000;
    return m_localPollIntervalMs;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::EnterUnsupported( UInt64 nowMs, const CORE::CString& why )
{GUCEF_TRACE;

    ReleaseCalls();
    if ( !m_reports.empty() )
    {
        m_reportsDropped += m_reports.size();
        m_reports.clear();
    }
    m_state = STATE_UNSUPPORTED;
    m_unsupportedUntilMs = nowMs + m_unsupportedBackoffMs;
    m_lastOutcome = why;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: " << why << "; trying again in " << ( m_unsupportedBackoffMs / 1000 ) << " seconds" );
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeLink::PrepareCall( const char* path, COMCORE::CRpcMethodRef& ref, COMCORE::CRpcMessage& request )
{GUCEF_TRACE;

    COMCORE::CRpcStatus status;
    if ( !m_endpoint->ResolveMethod( path, ref, status ) )
    {
        m_lastOutcome = CORE::CString( path ) + ": " + status.ToString();
        return false;
    }
    request = m_endpoint->NewRequest( ref );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::StartCall( ECallKind kind, const COMCORE::CRpcMethodRef& ref, const COMCORE::CRpcMessage& request, UInt64 nowMs )
{GUCEF_TRACE;

    COMCORE::CRpcCallOptions options;
    options.deadlineMs = m_callTimeoutMs;
    GUCEF_DELETE m_calls[ kind ].future;
    m_calls[ kind ].future = GUCEF_NEW CORE::CFutureResult( m_endpoint->CallAsync( ref, request, options ) );
    m_calls[ kind ].deadlineMs = nowMs + m_callTimeoutMs + CallGraceMs;
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeLink::TakeResult( ECallKind kind, UInt64 nowMs, COMCORE::CRpcCallResult& result, bool& done )
{GUCEF_TRACE;

    done = false;
    SPendingCall& call = m_calls[ kind ];
    if ( GUCEF_NULL == call.future )
        return false;
    if ( call.future->IsReady() )
    {
        if ( !COMCORE::CRpcEndpoint::TryGetCallResult( *call.future, result ) )
            result.status = COMCORE::CRpcStatus( COMCORE::RPC_STATUS_UNKNOWN, "the call ended without a result" );
        done = true;
    }
    else
    if ( nowMs > call.deadlineMs )
    {
        call.future->RequestCancellation();
        result.status = COMCORE::CRpcStatus( COMCORE::RPC_STATUS_DEADLINE_EXCEEDED, "no answer in time" );
        done = true;
    }
    if ( done )
    {
        GUCEF_DELETE call.future;
        call.future = GUCEF_NULL;
        call.deadlineMs = 0;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::SendAnnounce( UInt64 nowMs )
{GUCEF_TRACE;

    COMCORE::CRpcMethodRef ref;
    COMCORE::CRpcMessage request;
    if ( !PrepareCall( CFleetContract::AnnouncePath, ref, request ) )
    {
        ++m_announceFailures;
        m_nextAnnounceMs = nowMs + NextRetryDelay( m_announceFailures );
        return;
    }
    CFleetContract::WriteAnnounceRequest( m_node, m_agentVersion, request );
    m_announceWanted = false;
    StartCall( CALL_ANNOUNCE, ref, request, nowMs );
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::SendReport( UInt64 nowMs )
{GUCEF_TRACE;

    COMCORE::CRpcMethodRef ref;
    COMCORE::CRpcMessage request;
    if ( !PrepareCall( CFleetContract::ReportStatusPath, ref, request ) )
    {
        ++m_reportAttempts;
        m_nextReportMs = nowMs + NextRetryDelay( m_reportAttempts );
        return;
    }
    CFleetContract::WriteReportStatusRequest( m_node.machineId, m_reports.front(), request );
    StartCall( CALL_REPORT, ref, request, nowMs );
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::SendPoll( UInt64 nowMs )
{GUCEF_TRACE;

    COMCORE::CRpcMethodRef ref;
    COMCORE::CRpcMessage request;
    if ( !PrepareCall( CFleetContract::GetPendingOrdersPath, ref, request ) )
    {
        m_nextPollMs = nowMs + m_firstRetryMs;
        return;
    }
    CFleetContract::WriteGetPendingOrdersRequest( m_node.machineId, request );
    StartCall( CALL_POLL, ref, request, nowMs );
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::OnAnnounceAnswer( const COMCORE::CRpcCallResult& result, UInt64 nowMs )
{GUCEF_TRACE;

    bool accepted = false;
    UInt64 hubTimeUtcMs = 0;
    UInt32 pollIntervalSecs = 0;
    if ( result.status.IsOk() )
        CFleetContract::ReadAnnounceResponse( result.response, accepted, hubTimeUtcMs, pollIntervalSecs );
    if ( result.status.IsOk() && accepted )
    {
        if ( 0 == m_announcesAccepted || m_announceFailures > 0 )
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: Machine " << m_node.machineId << " is announced to the hub with " <<
                m_node.targets.size() << " targets" );
        ++m_announcesAccepted;
        m_announceFailures = 0;
        m_state = STATE_LINKED;
        m_lastOutcome = "announced to the hub";
        if ( 0 != pollIntervalSecs )
        {
            if ( pollIntervalSecs < MinHubPollIntervalSecs )
                pollIntervalSecs = MinHubPollIntervalSecs;
            if ( pollIntervalSecs > MaxHubPollIntervalSecs )
                pollIntervalSecs = MaxHubPollIntervalSecs;
        }
        m_hubPollIntervalSecs = pollIntervalSecs;
        if ( 0 != hubTimeUtcMs )
            m_hubClockOffsetMs = (Int64) hubTimeUtcMs - (Int64) nowMs;

        // the pull path at the start of every session
        m_nextPollMs = nowMs;
        return;
    }

    ++m_announceFailures;
    m_announceWanted = true;
    m_nextAnnounceMs = nowMs + NextRetryDelay( m_announceFailures );
    m_lastOutcome = "the hub did not take the announcement: " + ( result.status.IsOk() ? CORE::CString( "not accepted" ) : result.status.ToString() );
    if ( COMCORE::RPC_STATUS_PERMISSION_DENIED == result.status.code )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: " << m_lastOutcome );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: " << m_lastOutcome );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::OnReportAnswer( const COMCORE::CRpcCallResult& result, UInt64 nowMs )
{GUCEF_TRACE;

    if ( m_reports.empty() )
        return;
    const CFleetNodeOrderStatus& report = m_reports.front();
    if ( result.status.IsOk() )
    {
        if ( !CFleetContract::ReadReportStatusResponse( result.response ) )
            GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetNodeLink: The hub ignored the report " << CFleetContract::NodeStateToWire( report.state ) <<
                " of order " << report.orderId );
        ++m_reportsSent;
        if ( IsFleetNodeStateTerminal( report.state ) )
        {
            if ( m_deliveredOutcomes.size() >= MaxDeliveredOutcomes )
                m_deliveredOutcomes.clear();
            m_deliveredOutcomes.insert( report.orderId );
        }
        m_reports.erase( m_reports.begin() );
        m_reportAttempts = 0;
        m_nextReportMs = nowMs;
        return;
    }

    const bool permanent = COMCORE::RPC_STATUS_PERMISSION_DENIED == result.status.code || COMCORE::RPC_STATUS_INVALID_ARGUMENT == result.status.code;
    ++m_reportAttempts;
    if ( permanent || m_reportAttempts >= m_maxReportAttempts )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: Dropped the report " << CFleetContract::NodeStateToWire( report.state ) <<
            " of order " << report.orderId << " after " << m_reportAttempts << " attempts: " << result.status.ToString() );
        ++m_reportsDropped;
        m_reports.erase( m_reports.begin() );
        m_reportAttempts = 0;
        m_nextReportMs = nowMs;
        return;
    }
    m_nextReportMs = nowMs + NextRetryDelay( m_reportAttempts );
    m_lastOutcome = "a report failed, sent again later: " + result.status.ToString();
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::OnPollAnswer( const COMCORE::CRpcCallResult& result, UInt64 nowMs, TFleetCommandVector& actions )
{GUCEF_TRACE;

    const UInt64 interval = GetPollIntervalMs();
    if ( result.status.IsOk() )
    {
        if ( !CFleetContract::ReadGetPendingOrdersResponse( result.response, CORE::CString::Empty, actions ) )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: The hub sent pending actions this node cannot read: they are left out" );
        ++m_pollsAnswered;
        m_actionsPulled += actions.size();
        m_nextPollMs = 0 != interval ? nowMs + interval : GUCEF_UINT64MAX;
        return;
    }
    m_nextPollMs = nowMs + m_firstRetryMs;
    m_lastOutcome = "the query of pending orders failed: " + result.status.ToString();
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::HandActions( const TFleetCommandVector& actions )
{GUCEF_TRACE;

    for ( size_t i=0; i<actions.size(); ++i )
    {
        const CFleetCommand& action = actions[ i ];
        CORE::CString reason;
        TFleetNodeDecision decision = FLEETDECISION_BUSY;
        try
        {
            if ( FLEETCOMMAND_PREPARE == action.type )
                decision = m_handler.OnPrepare( action, reason );
            else
            if ( FLEETCOMMAND_APPLY == action.type )
                decision = m_handler.OnApply( action, reason );
            else
                decision = m_handler.OnAbort( action.orderId, reason );
        }
        catch ( ... )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: The handler failed on the pulled " << action.ToString() << "; asked again at the next poll" );
            continue;
        }

        // what a pushed call would have answered goes as a report
        TFleetNodeState state = FLEETNODESTATE_PENDING;
        if ( CFleetContract::GetReportedStateOfDecision( action.type, decision, state ) )
        {
            if ( FLEETDECISION_ALREADY_DONE == decision )
            {
                // the handler knows how the order ended here: an order it finished is done, not skipped
                CFleetNodeOrderStatus held;
                if ( GetHandlerState( action.orderId, held ) )
                {
                    ReportStatus( CFleetNodeOrderStatus( action.orderId, held.state, held.detail.IsNULLOrEmpty() ? reason : held.detail ) );
                    continue;
                }
            }
            ReportStatus( CFleetNodeOrderStatus( action.orderId, state, reason ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetNodeLink::GetHandlerState( const CORE::CString& orderId, CFleetNodeOrderStatus& status )
{GUCEF_TRACE;

    // without the lock of the link: the handler is the application's
    TFleetNodeOrderStatusVector orders;
    TFleetNodeTargetVector targets;
    try
    {
        m_handler.GetStatus( orders, targets );
    }
    catch ( ... )
    {
        return false;
    }
    for ( size_t i=0; i<orders.size(); ++i )
    {
        if ( orders[ i ].orderId == orderId )
        {
            status = orders[ i ];
            return IsFleetNodeStateTerminal( status.state ) && IsFleetNodeStateReportable( status.state );
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::ReportUndeliveredOutcomes( void )
{GUCEF_TRACE;

    TFleetNodeOrderStatusVector orders;
    TFleetNodeTargetVector targets;
    try
    {
        m_handler.GetStatus( orders, targets );
    }
    catch ( ... )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeLink: The handler failed to give its status; the end states of its orders are reported at the next session" );
        MT::CScopeMutex lock( m_lock );
        m_resyncWanted = true;
        return;
    }

    for ( size_t i=0; i<orders.size(); ++i )
    {
        const CFleetNodeOrderStatus& order = orders[ i ];
        if ( !IsFleetNodeStateTerminal( order.state ) || !IsFleetNodeStateReportable( order.state ) )
            continue;
        {
            MT::CScopeMutex lock( m_lock );
            if ( m_deliveredOutcomes.find( order.orderId ) != m_deliveredOutcomes.end() )
                continue;
        }
        ReportStatus( order );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetNodeLink::Update( UInt64 nowMs )
{GUCEF_TRACE;

    MT::CScopeMutex updateLock( m_updateLock );
    MT::CScopeMutex lock( m_lock );

    if ( m_endpoint.IsNULL() )
    {
        m_state = STATE_NO_SESSION;
        return;
    }
    if ( STATE_UNSUPPORTED == m_state )
    {
        if ( nowMs < m_unsupportedUntilMs )
            return;
        ResetSession();
    }

    // the answers first: a call may have ended with its session
    COMCORE::CRpcCallResult result;
    bool done = false;
    TFleetCommandVector actions;
    if ( TakeResult( CALL_ANNOUNCE, nowMs, result, done ) && done )
    {
        if ( COMCORE::RPC_STATUS_UNIMPLEMENTED == result.status.code )
        {
            EnterUnsupported( nowMs, NoFleetSupport );
            return;
        }
        OnAnnounceAnswer( result, nowMs );
    }
    result = COMCORE::CRpcCallResult();
    if ( TakeResult( CALL_REPORT, nowMs, result, done ) && done )
    {
        if ( COMCORE::RPC_STATUS_UNIMPLEMENTED == result.status.code )
        {
            EnterUnsupported( nowMs, NoFleetSupport );
            return;
        }
        OnReportAnswer( result, nowMs );
    }
    result = COMCORE::CRpcCallResult();
    if ( TakeResult( CALL_POLL, nowMs, result, done ) && done )
    {
        if ( COMCORE::RPC_STATUS_UNIMPLEMENTED == result.status.code )
        {
            EnterUnsupported( nowMs, NoFleetSupport );
            return;
        }
        OnPollAnswer( result, nowMs, actions );
    }
    if ( !actions.empty() )
    {
        // the handler is the application's: called without the lock (it may report from inside)
        lock.EarlyUnlock();
        HandActions( actions );
        lock.ReLock();
        if ( m_endpoint.IsNULL() || STATE_UNSUPPORTED == m_state )
            return;
    }

    // the session: established, with gucef.patch bound
    const COMCORE::TRpcSessionState sessionState = m_endpoint->GetState();
    if ( COMCORE::RPC_SESSIONSTATE_ESTABLISHED != sessionState )
    {
        if ( STATE_NO_SESSION != m_state )
        {
            m_state = STATE_NO_SESSION;
            m_announceWanted = true;
            m_resyncWanted = true;
            m_lastOutcome = COMCORE::RPC_SESSIONSTATE_CLOSED == sessionState ? "the session to the hub closed" : "the session to the hub is not up";
        }
        return;
    }
    if ( !m_endpoint->IsContractBound( CFleetContract::ContractName, CFleetContract::ContractMajor ) )
    {
        if ( STATE_BINDING != m_state )
        {
            m_state = STATE_BINDING;
            m_bindingSinceMs = nowMs;
        }
        else
        if ( nowMs - m_bindingSinceMs >= m_bindTimeoutMs )
        {
            EnterUnsupported( nowMs, CORE::CString( NoFleetSupport ) + ": it does not offer " + CFleetContract::ContractName );
        }
        return;
    }
    if ( STATE_NO_SESSION == m_state || STATE_BINDING == m_state )
    {
        // a new session, or one that resumed: the hub hears of the node again
        m_state = STATE_ANNOUNCING;
        m_announceWanted = true;
    }

    // what the node tells the hub reaches it in the order the node made it: the announcement of changed targets (the
    // installed sequence moved) does not pass a report that is on its way or waits, or the hub would see the order end
    // before the reports of its progress (and count them as impossible); and a report waits for an announcement on its way
    const bool reportsPending = !m_reports.empty() || GUCEF_NULL != m_calls[ CALL_REPORT ].future;
    if ( m_announceWanted && GUCEF_NULL == m_calls[ CALL_ANNOUNCE ].future && nowMs >= m_nextAnnounceMs && ( STATE_LINKED != m_state || !reportsPending ) )
        SendAnnounce( nowMs );
    if ( STATE_LINKED != m_state )
        return;
    if ( !m_reports.empty() && GUCEF_NULL == m_calls[ CALL_REPORT ].future && GUCEF_NULL == m_calls[ CALL_ANNOUNCE ].future && nowMs >= m_nextReportMs )
        SendReport( nowMs );
    if ( GUCEF_NULL == m_calls[ CALL_POLL ].future && nowMs >= m_nextPollMs )
        SendPoll( nowMs );

    if ( m_resyncWanted && m_reports.empty() )
    {
        // the first moment of a session in which the hub knows the node and nothing older waits to be sent: what the
        // hub may have missed goes again, in order behind the reports of the time
        m_resyncWanted = false;
        lock.EarlyUnlock();
        ReportUndeliveredOutcomes();
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
