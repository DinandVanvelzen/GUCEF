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

#include <algorithm>

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefPRODMAN_CFleetCoordinator.h"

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

const UInt32 CFleetCoordinator::CurrentVersion;
const UInt32 CFleetCoordinator::DefaultCommandRetryIntervalMs;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A node as waves sort it: by name, then by machine id */
class CFleetWaveSortKey
{
    public:

    CORE::CString name;
    CORE::CString machineId;

    CFleetWaveSortKey( const CORE::CString& nodeName, const CORE::CString& nodeMachineId )
        : name( nodeName )
        , machineId( nodeMachineId )
    {GUCEF_TRACE;

    }

    bool operator<( const CFleetWaveSortKey& other ) const
    {GUCEF_TRACE;

        if ( name != other.name )
            return name < other.name;
        return machineId < other.machineId;
    }
};

typedef GUCEF::vector< CFleetWaveSortKey > TFleetWaveSortKeyVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetCoordinator::CMember::CMember( void )
    : state()
    , awaitingReport( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCoordinator::COrderRecord::COrderRecord( void )
    : index( 0 )
    , order()
    , status( FLEETORDERSTATUS_ACTIVE )
    , statusReason()
    , statusChangedMs( 0 )
    , currentWave( 0 )
    , waveCount( 1 )
    , currentWaveEnded( false )
    , currentWaveEndedMs( 0 )
    , hasCanaryWave( false )
    , members()
    , waveMembers()
    , waveOpenCounts()
{GUCEF_TRACE;

    for ( UInt32 i=0; i<FLEETNODESTATE_COUNT; ++i )
        stateCounts[ i ] = 0;
}

/*-------------------------------------------------------------------------*/

CFleetCoordinator::CQueuedCommand::CQueuedCommand( void )
    : orderIndex( 0 )
    , emission( 0 )
    , command()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::CQueuedCommand::operator<( const CQueuedCommand& other ) const
{GUCEF_TRACE;

    if ( orderIndex != other.orderIndex )
        return orderIndex < other.orderIndex;
    if ( command.machineId != other.command.machineId )
        return command.machineId < other.command.machineId;
    return emission < other.emission;
}

/*-------------------------------------------------------------------------*/

CFleetCoordinator::CFleetCoordinator( void )
    : CORE::CIDataNodeSerializable()
    , m_retryIntervalMs( DefaultCommandRetryIntervalMs )
    , m_nextOrderIndex( 1 )
    , m_nextEmission( 0 )
    , m_nodes()
    , m_orders()
    , m_orderIndexById()
    , m_commands()
    , m_unknownOrderReports( 0 )
    , m_unknownNodeReports( 0 )
    , m_impossibleTransitions( 0 )
    , m_duplicateReports( 0 )
    , m_invalidAnnouncements( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCoordinator::CFleetCoordinator( const CFleetCoordinator& src )
    : CORE::CIDataNodeSerializable( src )
    , m_retryIntervalMs( src.m_retryIntervalMs )
    , m_nextOrderIndex( src.m_nextOrderIndex )
    , m_nextEmission( src.m_nextEmission )
    , m_nodes( src.m_nodes )
    , m_orders( src.m_orders )
    , m_orderIndexById( src.m_orderIndexById )
    , m_commands( src.m_commands )
    , m_unknownOrderReports( src.m_unknownOrderReports )
    , m_unknownNodeReports( src.m_unknownNodeReports )
    , m_impossibleTransitions( src.m_impossibleTransitions )
    , m_duplicateReports( src.m_duplicateReports )
    , m_invalidAnnouncements( src.m_invalidAnnouncements )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCoordinator::~CFleetCoordinator()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CFleetCoordinator&
CFleetCoordinator::operator=( const CFleetCoordinator& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_retryIntervalMs = src.m_retryIntervalMs;
        m_nextOrderIndex = src.m_nextOrderIndex;
        m_nextEmission = src.m_nextEmission;
        m_nodes = src.m_nodes;
        m_orders = src.m_orders;
        m_orderIndexById = src.m_orderIndexById;
        m_commands = src.m_commands;
        m_unknownOrderReports = src.m_unknownOrderReports;
        m_unknownNodeReports = src.m_unknownNodeReports;
        m_impossibleTransitions = src.m_impossibleTransitions;
        m_duplicateReports = src.m_duplicateReports;
        m_invalidAnnouncements = src.m_invalidAnnouncements;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::SetCommandRetryIntervalMs( UInt64 intervalMs )
{GUCEF_TRACE;

    m_retryIntervalMs = intervalMs;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetCommandRetryIntervalMs( void ) const
{GUCEF_TRACE;

    return m_retryIntervalMs;
}

/*-------------------------------------------------------------------------*/

const CFleetNodeInfo*
CFleetCoordinator::FindNode( const CORE::CString& machineId ) const
{GUCEF_TRACE;

    TNodeMap::const_iterator i = m_nodes.find( machineId );
    if ( i == m_nodes.end() )
        return GUCEF_NULL;
    return &(*i).second;
}

/*-------------------------------------------------------------------------*/

CFleetCoordinator::COrderRecord*
CFleetCoordinator::FindOrder( const CORE::CString& orderId )
{GUCEF_TRACE;

    TOrderIndexMap::const_iterator i = m_orderIndexById.find( orderId );
    if ( i == m_orderIndexById.end() )
        return GUCEF_NULL;
    TOrderMap::iterator n = m_orders.find( (*i).second );
    if ( n == m_orders.end() )
        return GUCEF_NULL;
    return &(*n).second;
}

/*-------------------------------------------------------------------------*/

const CFleetCoordinator::COrderRecord*
CFleetCoordinator::FindOrder( const CORE::CString& orderId ) const
{GUCEF_TRACE;

    TOrderIndexMap::const_iterator i = m_orderIndexById.find( orderId );
    if ( i == m_orderIndexById.end() )
        return GUCEF_NULL;
    TOrderMap::const_iterator n = m_orders.find( (*i).second );
    if ( n == m_orders.end() )
        return GUCEF_NULL;
    return &(*n).second;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::IsAddressed( const CFleetOrder& order, const CFleetNodeInfo& node ) const
{GUCEF_TRACE;

    if ( !node.approved || node.machineId.IsNULLOrEmpty() || !order.selector.Matches( node ) )
        return false;
    const CFleetNodeTarget* target = node.FindTarget( order.product );
    return GUCEF_NULL != target && target->channel == order.channel;
}

/*-------------------------------------------------------------------------*/

TFleetNodeState
CFleetCoordinator::GetInitialState( const CFleetOrder& order, const CFleetNodeInfo& node, CORE::CString* detail )
{GUCEF_TRACE;

    const CFleetNodeTarget* target = node.FindTarget( order.product );
    if ( GUCEF_NULL == target )
        return FLEETNODESTATE_PENDING;
    if ( FLEETFORCEPUSH_ACCEPT != target->forcePush )
        return FLEETNODESTATE_REFUSED;
    if ( !node.SupportsOrderKind( order.kind ) )
    {
        if ( GUCEF_NULL != detail )
            *detail = "the node does not know the order kind " + FleetOrderKindToString( order.kind ) + " (an older node refuses what it does not know)";
        return FLEETNODESTATE_REFUSED;
    }
    if ( FLEETORDERKIND_UPDATE == order.kind )
    {
        if ( target->installedSequence >= order.sequence )
            return FLEETNODESTATE_SKIPPED;
        return FLEETNODESTATE_PENDING;
    }
    // a verify or repair works on the release that is installed: nothing installed, or another release than the one named, is not for it
    if ( 0 == target->installedSequence || ( 0 != order.sequence && target->installedSequence != order.sequence ) )
        return FLEETNODESTATE_SKIPPED;
    return FLEETNODESTATE_PENDING;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::IsApplying( const CFleetNodeOrderState& member )
{GUCEF_TRACE;

    return FLEETNODESTATE_APPLYING == member.state  ||
           FLEETNODESTATE_VERIFYING == member.state ||
           ( FLEETNODESTATE_PREPARED == member.state && member.applyIssued );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::BuildRecord( const CFleetOrder& order, UInt64 nowMs, COrderRecord& record ) const
{GUCEF_TRACE;

    record = COrderRecord();
    record.order = order;
    record.status = FLEETORDERSTATUS_ACTIVE;
    record.statusChangedMs = nowMs;

    TNodeMap::const_iterator i = m_nodes.begin();
    while ( i != m_nodes.end() )
    {
        const CFleetNodeInfo& node = (*i).second;
        if ( IsAddressed( order, node ) )
        {
            CMember member;
            member.state.machineId = node.machineId;
            member.state.name = node.name;
            member.state.state = GetInitialState( order, node, &member.state.detail );
            member.state.lastChangeMs = nowMs;
            record.members[ node.machineId ] = member;
        }
        ++i;
    }
    BuildWaves( record );
    RebuildIndexes( record );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::BuildWaves( COrderRecord& record )
{GUCEF_TRACE;

    record.currentWave = 0;
    record.waveCount = 1;
    record.hasCanaryWave = false;

    TFleetWaveSortKeyVector canaries;
    TFleetWaveSortKeyVector others;
    TMemberMap::iterator i = record.members.begin();
    while ( i != record.members.end() )
    {
        CFleetNodeOrderState& state = (*i).second.state;
        state.wave = 0;
        if ( !IsFleetNodeStateTerminal( state.state ) )
        {
            bool isCanary = FLEETORDERSTRATEGY_WAVES == record.order.strategy &&
                            CFleetTargetSelector::MatchesAnyPattern( state.name, record.order.canaryNames );
            if ( isCanary )
                canaries.push_back( CFleetWaveSortKey( state.name, state.machineId ) );
            else
                others.push_back( CFleetWaveSortKey( state.name, state.machineId ) );
        }
        ++i;
    }
    if ( FLEETORDERSTRATEGY_WAVES != record.order.strategy )
        return;

    // wave 0 is the canary set when there is one, the others follow sorted by name in waves of a fixed size
    UInt64 participants = canaries.size() + others.size();
    UInt64 waveSize = record.order.waveSizeCount;
    if ( 0 == waveSize )
        waveSize = ( participants * record.order.waveSizePercent + 99 ) / 100;
    if ( 0 == waveSize )
        waveSize = 1;

    UInt32 firstRegularWave = 0;
    if ( !canaries.empty() )
    {
        record.hasCanaryWave = true;
        firstRegularWave = 1;
    }
    std::sort( others.begin(), others.end() );
    for ( size_t n=0; n<others.size(); ++n )
        record.members[ others[ n ].machineId ].state.wave = firstRegularWave + (UInt32) ( n / waveSize );

    UInt32 regularWaves = (UInt32) ( ( others.size() + waveSize - 1 ) / waveSize );
    record.waveCount = firstRegularWave + regularWaves;
    if ( 0 == record.waveCount )
        record.waveCount = 1;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::RebuildIndexes( COrderRecord& record )
{GUCEF_TRACE;

    UInt32 waveCount = record.waveCount > 0 ? record.waveCount : 1;
    TMemberMap::const_iterator i = record.members.begin();
    while ( i != record.members.end() )
    {
        if ( (*i).second.state.wave >= waveCount )
            waveCount = (*i).second.state.wave + 1;
        ++i;
    }
    record.waveCount = waveCount;
    if ( record.currentWave >= waveCount )
        record.currentWave = waveCount - 1;

    record.waveMembers.clear();
    record.waveMembers.resize( waveCount );
    record.waveOpenCounts.clear();
    record.waveOpenCounts.resize( waveCount, 0 );
    for ( UInt32 s=0; s<FLEETNODESTATE_COUNT; ++s )
        record.stateCounts[ s ] = 0;

    i = record.members.begin();
    while ( i != record.members.end() )
    {
        const CFleetNodeOrderState& state = (*i).second.state;
        record.waveMembers[ state.wave ].push_back( state.machineId );
        if ( !IsFleetNodeStateTerminal( state.state ) )
            ++record.waveOpenCounts[ state.wave ];
        if ( (UInt32) state.state < (UInt32) FLEETNODESTATE_COUNT )
            ++record.stateCounts[ state.state ];
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::BuildState( const COrderRecord& record, const TNodeMap& nodes, CFleetOrderState& state )
{GUCEF_TRACE;

    state.order = record.order;
    state.status = record.status;
    state.statusReason = record.statusReason;
    state.statusChangedMs = record.statusChangedMs;
    state.currentWave = record.currentWave;
    state.waveCount = record.waveCount;
    state.currentWaveEnded = record.currentWaveEnded;
    state.currentWaveEndedMs = record.currentWaveEndedMs;
    state.nodes.clear();
    state.nodes.reserve( record.members.size() );
    TMemberMap::const_iterator i = record.members.begin();
    while ( i != record.members.end() )
    {
        state.nodes.push_back( (*i).second.state );
        TNodeMap::const_iterator n = nodes.find( (*i).first );
        state.nodes.back().connected = n != nodes.end() && (*n).second.connected;
        ++i;
    }
    state.RecountStates();
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::IsTransitionPossible( const CFleetNodeOrderState& member, TFleetNodeState to )
{GUCEF_TRACE;

    const TFleetNodeState from = member.state;
    if ( IsFleetNodeStateTerminal( from ) || from == to )
        return false;

    const bool toldToApply = FLEETNODESTATE_PREPARED == from && member.applyIssued;
    switch ( to )
    {
        case FLEETNODESTATE_PREPARING:
            return FLEETNODESTATE_PENDING == from;
        case FLEETNODESTATE_PREPARED:
            return FLEETNODESTATE_PENDING == from || FLEETNODESTATE_PREPARING == from;
        case FLEETNODESTATE_APPLYING:
            return toldToApply;
        case FLEETNODESTATE_VERIFYING:
            return toldToApply || FLEETNODESTATE_APPLYING == from;
        case FLEETNODESTATE_DONE:
            // a node that finished while the hub was away reports it from any state: it is the node that knows
            return true;
        case FLEETNODESTATE_ROLLED_BACK:
            return toldToApply || FLEETNODESTATE_APPLYING == from || FLEETNODESTATE_VERIFYING == from;
        case FLEETNODESTATE_REFUSED:
        case FLEETNODESTATE_SKIPPED:
            return FLEETNODESTATE_PENDING == from || FLEETNODESTATE_PREPARING == from ||
                   ( FLEETNODESTATE_PREPARED == from && !member.applyIssued );
        case FLEETNODESTATE_FAILED:
            return true;
        default:
            return false;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetCoordinator::AssignLateWave( COrderRecord& record, const CFleetNodeInfo& node, TFleetNodeState initialState ) const
{GUCEF_TRACE;

    // a node that needs nothing does not hold up a wave, and does not make one
    if ( IsFleetNodeStateTerminal( initialState ) || FLEETORDERSTRATEGY_WAVES != record.order.strategy )
        return FLEETORDERSTRATEGY_WAVES == record.order.strategy ? record.currentWave : 0;

    bool isCanary = CFleetTargetSelector::MatchesAnyPattern( node.name, record.order.canaryNames );
    if ( isCanary && record.hasCanaryWave && 0 == record.currentWave )
        return 0;

    UInt32 wave = record.waveCount > 0 ? record.waveCount - 1 : 0;
    if ( wave < record.currentWave )
        wave = record.currentWave;
    if ( 0 == wave && record.hasCanaryWave && !isCanary )
        wave = 1;
    return wave;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::SetMemberState( COrderRecord& record, CMember& member, TFleetNodeState state, UInt64 nowMs )
{GUCEF_TRACE;

    TFleetNodeState previous = member.state.state;
    if ( previous == state )
        return;
    if ( (UInt32) previous < (UInt32) FLEETNODESTATE_COUNT && record.stateCounts[ previous ] > 0 )
        --record.stateCounts[ previous ];
    if ( (UInt32) state < (UInt32) FLEETNODESTATE_COUNT )
        ++record.stateCounts[ state ];
    if ( !IsFleetNodeStateTerminal( previous ) && IsFleetNodeStateTerminal( state ) &&
         member.state.wave < record.waveOpenCounts.size() && record.waveOpenCounts[ member.state.wave ] > 0 )
        --record.waveOpenCounts[ member.state.wave ];
    member.state.state = state;
    member.state.lastChangeMs = nowMs;
    if ( IsFleetNodeStateTerminal( state ) )
        member.awaitingReport = false;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::SetStatus( COrderRecord& record, TFleetOrderStatus status, const CORE::CString& reason, UInt64 nowMs )
{GUCEF_TRACE;

    record.status = status;
    record.statusReason = reason;
    record.statusChangedMs = nowMs;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetCoordinator: Order \"" << record.order.orderId << "\" is " <<
        FleetOrderStatusToString( status ) << ": " << reason );
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::DeriveAction( const COrderRecord& record, const CMember& member, TFleetCommandType& type ) const
{GUCEF_TRACE;

    const CFleetNodeInfo* node = FindNode( member.state.machineId );
    if ( GUCEF_NULL == node || !node->approved )
        return false;

    const CFleetNodeOrderState& state = member.state;
    if ( IsFleetOrderStatusOpen( record.status ) )
    {
        switch ( state.state )
        {
            case FLEETNODESTATE_PENDING:
            case FLEETNODESTATE_PREPARING:
            {
                type = FLEETCOMMAND_PREPARE;
                return true;
            }
            case FLEETNODESTATE_PREPARED:
            {
                if ( state.applyIssued ||
                     ( FLEETORDERMODE_PREPARE_AND_APPLY == record.order.mode &&
                       FLEETORDERSTATUS_ACTIVE == record.status            &&
                       state.wave <= record.currentWave                    ) )
                {
                    type = FLEETCOMMAND_APPLY;
                    return true;
                }
                return false;
            }
            case FLEETNODESTATE_APPLYING:
            case FLEETNODESTATE_VERIFYING:
            {
                type = FLEETCOMMAND_APPLY;
                return true;
            }
            case FLEETNODESTATE_ABORTED:
            {
                type = FLEETCOMMAND_ABORT;
                return true;
            }
            default:
                return false;
        }
    }
    if ( FLEETORDERSTATUS_COMPLETED != record.status && FLEETNODESTATE_ABORTED == state.state )
    {
        type = FLEETCOMMAND_ABORT;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::IssueCommand( COrderRecord& record          ,
                                 CMember& member               ,
                                 TFleetCommandType type        ,
                                 UInt64 nowMs                  ,
                                 bool queue                    ,
                                 TFleetCommandVector* handedOut )
{GUCEF_TRACE;

    if ( FLEETCOMMAND_PREPARE == type )
    {
        if ( FLEETNODESTATE_PENDING == member.state.state )
            SetMemberState( record, member, FLEETNODESTATE_PREPARING, nowMs );
        member.state.lastCommandMs = nowMs;
        member.awaitingReport = true;
    }
    else
    if ( FLEETCOMMAND_APPLY == type )
    {
        member.state.applyIssued = true;
        member.state.lastCommandMs = nowMs;
        member.awaitingReport = true;
    }

    CFleetCommand command( type                         ,
                           member.state.machineId       ,
                           record.order.orderId         ,
                           record.order.product         ,
                           record.order.channel         ,
                           record.order.sequence        ,
                           record.order.manifestSha256  ,
                           record.order.deadlineUtcMs   ,
                           record.order.kind            );
    if ( queue )
    {
        CQueuedCommand queued;
        queued.orderIndex = record.index;
        queued.emission = m_nextEmission++;
        queued.command = command;
        m_commands.push_back( queued );
    }
    if ( GUCEF_NULL != handedOut )
        handedOut->push_back( command );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::TryApplyMember( COrderRecord& record, CMember& member, UInt64 nowMs )
{GUCEF_TRACE;

    if ( FLEETORDERMODE_PREPARE_AND_APPLY != record.order.mode ||
         FLEETORDERSTATUS_ACTIVE != record.status                ||
         FLEETNODESTATE_PREPARED != member.state.state           ||
         member.state.applyIssued                                ||
         member.state.wave > record.currentWave                  )
        return;

    const CFleetNodeInfo* node = FindNode( member.state.machineId );
    if ( GUCEF_NULL == node || !node->approved || !node->connected )
        return;
    IssueCommand( record, member, FLEETCOMMAND_APPLY, nowMs, true, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::TryApplyWave( COrderRecord& record, UInt32 wave, UInt64 nowMs )
{GUCEF_TRACE;

    if ( wave >= record.waveMembers.size() )
        return;
    const CORE::CString::StringVector& machineIds = record.waveMembers[ wave ];
    for ( size_t i=0; i<machineIds.size(); ++i )
    {
        TMemberMap::iterator m = record.members.find( machineIds[ i ] );
        if ( m != record.members.end() )
            TryApplyMember( record, (*m).second, nowMs );
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::StopOrder( COrderRecord& record, TFleetOrderStatus status, const CORE::CString& reason, UInt64 nowMs )
{GUCEF_TRACE;

    SetStatus( record, status, reason, nowMs );

    // a node that was told to apply cannot safely stop: it reports how its apply ended
    TMemberMap::iterator i = record.members.begin();
    while ( i != record.members.end() )
    {
        CMember& member = (*i).second;
        if ( !IsFleetNodeStateTerminal( member.state.state ) && !IsApplying( member.state ) )
        {
            SetMemberState( record, member, FLEETNODESTATE_ABORTED, nowMs );
            const CFleetNodeInfo* node = FindNode( member.state.machineId );
            if ( GUCEF_NULL != node && node->approved && node->connected )
                IssueCommand( record, member, FLEETCOMMAND_ABORT, nowMs, true, GUCEF_NULL );
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::IsThresholdReached( const COrderRecord& record ) const
{GUCEF_TRACE;

    UInt64 failures = record.stateCounts[ FLEETNODESTATE_FAILED ] + record.stateCounts[ FLEETNODESTATE_ROLLED_BACK ];
    if ( 0 == failures )
        return false;
    if ( record.order.abortFailureCount > 0 && failures >= record.order.abortFailureCount )
        return true;
    if ( record.order.abortFailurePercent > 0 )
    {
        UInt64 notActedOn = record.stateCounts[ FLEETNODESTATE_REFUSED ] + record.stateCounts[ FLEETNODESTATE_SKIPPED ];
        UInt64 actedOn = record.members.size() > notActedOn ? record.members.size() - notActedOn : 0;
        if ( actedOn > 0 && failures * 100 >= (UInt64) record.order.abortFailurePercent * actedOn )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::UpdateProgress( COrderRecord& record, UInt64 nowMs )
{GUCEF_TRACE;

    if ( !IsFleetOrderStatusOpen( record.status ) )
        return;

    if ( IsThresholdReached( record ) )
    {
        CORE::CString reason = "the failure threshold was reached: ";
        reason += CORE::ToString( (UInt64) ( record.stateCounts[ FLEETNODESTATE_FAILED ] + record.stateCounts[ FLEETNODESTATE_ROLLED_BACK ] ) );
        reason += " nodes failed or rolled back";
        StopOrder( record, FLEETORDERSTATUS_HALTED_BY_THRESHOLD, reason, nowMs );
        return;
    }

    if ( FLEETORDERSTATUS_ACTIVE != record.status )
        return;

    if ( FLEETORDERMODE_PREPARE_AND_APPLY == record.order.mode )
    {
        // the next wave starts once every node of the current one ended and the pause has passed since
        while ( record.currentWave < record.waveCount && record.currentWave < record.waveOpenCounts.size() )
        {
            if ( record.waveOpenCounts[ record.currentWave ] > 0 )
            {
                record.currentWaveEnded = false;
                break;
            }
            if ( !record.currentWaveEnded )
            {
                record.currentWaveEnded = true;
                record.currentWaveEndedMs = nowMs;
            }
            if ( record.currentWave + 1 >= record.waveCount )
                break;
            if ( nowMs < record.currentWaveEndedMs || nowMs - record.currentWaveEndedMs < record.order.pauseBetweenWavesMs )
                break;

            ++record.currentWave;
            record.currentWaveEnded = false;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetCoordinator: Order \"" << record.order.orderId << "\" starts wave " <<
                record.currentWave << " of " << record.waveCount );
            TryApplyWave( record, record.currentWave, nowMs );
        }
    }

    if ( record.members.empty() )
        return;
    UInt64 unfinished = record.stateCounts[ FLEETNODESTATE_PENDING ]   +
                        record.stateCounts[ FLEETNODESTATE_PREPARING ] +
                        record.stateCounts[ FLEETNODESTATE_APPLYING ]  +
                        record.stateCounts[ FLEETNODESTATE_VERIFYING ];
    if ( FLEETORDERMODE_PREPARE_AND_APPLY == record.order.mode )
        unfinished += record.stateCounts[ FLEETNODESTATE_PREPARED ];
    if ( 0 == unfinished )
        SetStatus( record, FLEETORDERSTATUS_COMPLETED, "every node finished", nowMs );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::ExpireDue( UInt64 nowMs )
{GUCEF_TRACE;

    TOrderMap::iterator i = m_orders.begin();
    while ( i != m_orders.end() )
    {
        COrderRecord& record = (*i).second;
        if ( IsFleetOrderStatusOpen( record.status ) && 0 != record.order.deadlineUtcMs && nowMs >= record.order.deadlineUtcMs )
            StopOrder( record, FLEETORDERSTATUS_EXPIRED, "the deadline passed", nowMs );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

TFleetAddOrderResult
CFleetCoordinator::AddOrder( const CFleetOrder& order, UInt64 nowMs, CORE::CString* reason )
{GUCEF_TRACE;

    ExpireDue( nowMs );

    CORE::CString why;
    TFleetAddOrderResult result = FLEETADDORDER_ACCEPTED;
    if ( !order.IsValid( why ) )
    {
        result = FLEETADDORDER_REFUSED_INVALID;
    }
    else
    if ( GUCEF_NULL != FindOrder( order.orderId ) )
    {
        result = FLEETADDORDER_REFUSED_DUPLICATE_ID;
        why = "an order with this id is held already";
    }
    else
    if ( 0 != order.deadlineUtcMs && nowMs >= order.deadlineUtcMs )
    {
        result = FLEETADDORDER_REFUSED_EXPIRED;
        why = "the deadline has passed";
    }
    else
    {
        TOrderMap::const_iterator i = m_orders.begin();
        while ( i != m_orders.end() )
        {
            const COrderRecord& other = (*i).second;
            if ( IsFleetOrderStatusOpen( other.status )        &&
                 other.order.product == order.product         &&
                 other.order.channel == order.channel         &&
                 other.order.kind == order.kind               &&
                 other.order.sequence == order.sequence       )
            {
                result = FLEETADDORDER_REFUSED_ACTIVE_DUPLICATE;
                why = "order \"" + other.order.orderId + "\" for the same release is still open";
                break;
            }
            ++i;
        }
    }

    if ( FLEETADDORDER_ACCEPTED != result )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetCoordinator: Refused order \"" << order.orderId << "\": " << why );
        if ( GUCEF_NULL != reason )
            *reason = why;
        return result;
    }

    UInt64 index = m_nextOrderIndex++;
    COrderRecord& record = m_orders[ index ];
    BuildRecord( order, nowMs, record );
    record.index = index;
    m_orderIndexById[ order.orderId ] = index;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FleetCoordinator: Took on the " << FleetOrderKindToString( order.kind ) << " order \"" << order.orderId << "\" for " << order.product <<
        "/" << order.channel << " sequence " << order.sequence << ", addressing " << record.members.size() << " nodes in " <<
        record.waveCount << " waves" );

    // prepare fans out to every connected node at once
    TMemberMap::iterator m = record.members.begin();
    while ( m != record.members.end() )
    {
        CMember& member = (*m).second;
        if ( FLEETNODESTATE_PENDING == member.state.state )
        {
            const CFleetNodeInfo* node = FindNode( member.state.machineId );
            if ( GUCEF_NULL != node && node->connected )
                IssueCommand( record, member, FLEETCOMMAND_PREPARE, nowMs, true, GUCEF_NULL );
        }
        ++m;
    }
    UpdateProgress( record, nowMs );

    if ( GUCEF_NULL != reason )
        reason->Clear();
    return FLEETADDORDER_ACCEPTED;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::PreviewOrder( const CFleetOrder& order    ,
                                 UInt64 nowMs                ,
                                 CFleetOrderState& preview   ,
                                 CORE::CString* reason       ) const
{GUCEF_TRACE;

    CORE::CString why;
    if ( !order.IsValid( why ) )
    {
        if ( GUCEF_NULL != reason )
            *reason = why;
        return false;
    }
    COrderRecord record;
    BuildRecord( order, nowMs, record );
    BuildState( record, m_nodes, preview );
    if ( GUCEF_NULL != reason )
        reason->Clear();
    return true;
}

/*-------------------------------------------------------------------------*/

TFleetControlResult
CFleetCoordinator::HaltOrder( const CORE::CString& orderId, UInt64 nowMs )
{GUCEF_TRACE;

    ExpireDue( nowMs );
    COrderRecord* record = FindOrder( orderId );
    if ( GUCEF_NULL == record )
        return FLEETCONTROL_UNKNOWN_ORDER;
    if ( FLEETORDERSTATUS_ACTIVE != record->status )
        return FLEETCONTROL_NOT_ALLOWED;
    SetStatus( *record, FLEETORDERSTATUS_HALTED_BY_OPERATOR, "halted by the operator", nowMs );
    return FLEETCONTROL_DONE;
}

/*-------------------------------------------------------------------------*/

TFleetControlResult
CFleetCoordinator::ResumeOrder( const CORE::CString& orderId, UInt64 nowMs )
{GUCEF_TRACE;

    ExpireDue( nowMs );
    COrderRecord* record = FindOrder( orderId );
    if ( GUCEF_NULL == record )
        return FLEETCONTROL_UNKNOWN_ORDER;
    if ( FLEETORDERSTATUS_HALTED_BY_OPERATOR != record->status )
        return FLEETCONTROL_NOT_ALLOWED;
    SetStatus( *record, FLEETORDERSTATUS_ACTIVE, "resumed by the operator", nowMs );
    for ( UInt32 wave=0; wave<=record->currentWave; ++wave )
        TryApplyWave( *record, wave, nowMs );
    UpdateProgress( *record, nowMs );
    return FLEETCONTROL_DONE;
}

/*-------------------------------------------------------------------------*/

TFleetControlResult
CFleetCoordinator::CancelOrder( const CORE::CString& orderId, UInt64 nowMs )
{GUCEF_TRACE;

    ExpireDue( nowMs );
    COrderRecord* record = FindOrder( orderId );
    if ( GUCEF_NULL == record )
        return FLEETCONTROL_UNKNOWN_ORDER;
    if ( !IsFleetOrderStatusOpen( record->status ) )
        return FLEETCONTROL_NOT_ALLOWED;
    StopOrder( *record, FLEETORDERSTATUS_CANCELLED, "cancelled by the operator", nowMs );
    return FLEETCONTROL_DONE;
}

/*-------------------------------------------------------------------------*/

TFleetControlResult
CFleetCoordinator::RemoveOrder( const CORE::CString& orderId )
{GUCEF_TRACE;

    TOrderIndexMap::iterator i = m_orderIndexById.find( orderId );
    if ( i == m_orderIndexById.end() )
        return FLEETCONTROL_UNKNOWN_ORDER;
    TOrderMap::iterator n = m_orders.find( (*i).second );
    if ( n != m_orders.end() )
    {
        if ( IsFleetOrderStatusOpen( (*n).second.status ) )
            return FLEETCONTROL_NOT_ALLOWED;
        m_orders.erase( n );
    }
    m_orderIndexById.erase( i );
    return FLEETCONTROL_DONE;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::SyncMember( COrderRecord& record, CMember& member, const CFleetNodeInfo& node, UInt64 nowMs )
{GUCEF_TRACE;

    member.state.name = node.name;
    if ( IsFleetNodeStateTerminal( member.state.state ) )
        return;

    const bool open = IsFleetOrderStatusOpen( record.status );
    const bool applying = IsApplying( member.state );
    if ( !node.approved )
    {
        if ( open && !applying )
        {
            member.state.detail = "the node is no longer approved";
            SetMemberState( record, member, FLEETNODESTATE_ABORTED, nowMs );
        }
        return;
    }

    const CFleetNodeTarget* target = node.FindTarget( record.order.product );
    if ( GUCEF_NULL == target )
        return;
    if ( FLEETORDERKIND_UPDATE != record.order.kind )
    {
        // a verify or repair is finished by the report of the node, never by the sequence it has: it leaves the order
        // only when it no longer has the release the order names
        if ( open && !applying )
        {
            if ( FLEETFORCEPUSH_ACCEPT != target->forcePush )
                SetMemberState( record, member, FLEETNODESTATE_REFUSED, nowMs );
            else
            if ( 0 == target->installedSequence || ( 0 != record.order.sequence && target->installedSequence != record.order.sequence ) )
                SetMemberState( record, member, FLEETNODESTATE_SKIPPED, nowMs );
        }
        return;
    }
    if ( target->installedSequence >= record.order.sequence )
    {
        // a node the hub told to prepare was below the sequence then: at the ordered sequence it got there through the
        // order (above it, the order has nothing to do with it)
        const bool toldToPrepare = FLEETNODESTATE_PREPARING == member.state.state || FLEETNODESTATE_PREPARED == member.state.state;
        const bool reachedByOrder = applying || ( toldToPrepare && target->installedSequence == record.order.sequence );
        SetMemberState( record, member, reachedByOrder ? FLEETNODESTATE_DONE : FLEETNODESTATE_SKIPPED, nowMs );
        return;
    }
    if ( open && !applying && FLEETFORCEPUSH_ACCEPT != target->forcePush )
        SetMemberState( record, member, FLEETNODESTATE_REFUSED, nowMs );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::OnNodeAnnounced( const CFleetNodeInfo& announced, UInt64 nowMs )
{GUCEF_TRACE;

    if ( announced.machineId.IsNULLOrEmpty() )
    {
        ++m_invalidAnnouncements;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetCoordinator: Ignored the announcement of a node without a machine id" );
        return;
    }

    ExpireDue( nowMs );
    m_nodes[ announced.machineId ] = announced;
    const CFleetNodeInfo& node = m_nodes[ announced.machineId ];

    TOrderMap::iterator i = m_orders.begin();
    while ( i != m_orders.end() )
    {
        COrderRecord& record = (*i).second;
        TMemberMap::iterator m = record.members.find( node.machineId );
        if ( m != record.members.end() )
        {
            CMember& member = (*m).second;
            SyncMember( record, member, node, nowMs );
            TFleetCommandType type = FLEETCOMMAND_PREPARE;
            if ( node.connected && DeriveAction( record, member, type ) )
                IssueCommand( record, member, type, nowMs, true, GUCEF_NULL );
        }
        else
        if ( IsFleetOrderStatusOpen( record.status ) && IsAddressed( record.order, node ) )
        {
            CORE::CString initialDetail;
            TFleetNodeState initialState = GetInitialState( record.order, node, &initialDetail );
            CMember& member = record.members[ node.machineId ];
            member.state.machineId = node.machineId;
            member.state.name = node.name;
            member.state.state = initialState;
            member.state.detail = initialDetail;
            member.state.lastChangeMs = nowMs;
            member.state.wave = AssignLateWave( record, node, initialState );

            if ( member.state.wave >= record.waveCount )
                record.waveCount = member.state.wave + 1;
            if ( record.waveMembers.size() < record.waveCount )
                record.waveMembers.resize( record.waveCount );
            if ( record.waveOpenCounts.size() < record.waveCount )
                record.waveOpenCounts.resize( record.waveCount, 0 );
            record.waveMembers[ member.state.wave ].push_back( node.machineId );
            ++record.stateCounts[ initialState ];
            if ( !IsFleetNodeStateTerminal( initialState ) )
                ++record.waveOpenCounts[ member.state.wave ];

            if ( FLEETNODESTATE_PENDING == initialState && node.connected )
                IssueCommand( record, member, FLEETCOMMAND_PREPARE, nowMs, true, GUCEF_NULL );
        }
        UpdateProgress( record, nowMs );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::OnNodeDisconnected( const CORE::CString& machineId, UInt64 nowMs )
{GUCEF_TRACE;

    ExpireDue( nowMs );
    TNodeMap::iterator i = m_nodes.find( machineId );
    if ( i != m_nodes.end() )
        (*i).second.connected = false;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::OnNodeStatus( const CORE::CString& machineId   ,
                                 const CORE::CString& orderId     ,
                                 TFleetNodeState state            ,
                                 const CORE::CString& detail      ,
                                 UInt64 nowMs                     )
{GUCEF_TRACE;

    ExpireDue( nowMs );

    COrderRecord* record = FindOrder( orderId );
    if ( GUCEF_NULL == record )
    {
        ++m_unknownOrderReports;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetCoordinator: Ignored a report of node \"" << machineId <<
            "\" for unknown order \"" << orderId << "\"" );
        return false;
    }
    TMemberMap::iterator m = record->members.find( machineId );
    if ( m == record->members.end() )
    {
        ++m_unknownNodeReports;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetCoordinator: Ignored a report of node \"" << machineId <<
            "\" which order \"" << orderId << "\" does not address" );
        return false;
    }
    CMember& member = (*m).second;
    if ( IsFleetNodeStateReportable( state ) && member.state.state == state )
    {
        // the coordinator records PREPARING when it tells a node to prepare: the node's first PREPARING confirms it
        if ( FLEETNODESTATE_PREPARING == state && member.awaitingReport )
        {
            member.awaitingReport = false;
            member.state.detail = detail;
            return true;
        }
        ++m_duplicateReports;
        return false;
    }
    if ( !IsFleetNodeStateReportable( state ) || !IsTransitionPossible( member.state, state ) )
    {
        ++m_impossibleTransitions;
        GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "FleetCoordinator: Ignored the report \"" << FleetNodeStateToString( state ) <<
            "\" of node \"" << machineId << "\" in order \"" << orderId << "\" which is " << FleetNodeStateToString( member.state.state ) );
        return false;
    }

    member.state.detail = detail;
    member.awaitingReport = false;
    SetMemberState( *record, member, state, nowMs );
    if ( FLEETNODESTATE_PREPARED == state )
        TryApplyMember( *record, member, nowMs );
    UpdateProgress( *record, nowMs );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::OnNodeAlreadyAtSequence( const CORE::CString& machineId   ,
                                            const CORE::CString& orderId     ,
                                            const CORE::CString& detail      ,
                                            UInt64 nowMs                     )
{GUCEF_TRACE;

    TFleetNodeState state = FLEETNODESTATE_SKIPPED;
    const COrderRecord* record = FindOrder( orderId );
    if ( GUCEF_NULL != record )
    {
        TMemberMap::const_iterator m = record->members.find( machineId );
        if ( m != record->members.end() )
        {
            const TFleetNodeState current = (*m).second.state.state;
            if ( FLEETNODESTATE_PREPARING == current || FLEETNODESTATE_PREPARED == current )
                state = FLEETNODESTATE_DONE;
        }
    }
    return OnNodeStatus( machineId, orderId, state, detail, nowMs );
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::Tick( UInt64 nowMs )
{GUCEF_TRACE;

    ExpireDue( nowMs );

    TOrderMap::iterator i = m_orders.begin();
    while ( i != m_orders.end() )
    {
        COrderRecord& record = (*i).second;
        UpdateProgress( record, nowMs );
        if ( IsFleetOrderStatusOpen( record.status ) && m_retryIntervalMs > 0 )
        {
            // commands that got no answer go out again
            TMemberMap::iterator m = record.members.begin();
            while ( m != record.members.end() )
            {
                CMember& member = (*m).second;
                if ( member.awaitingReport && nowMs >= member.state.lastCommandMs &&
                     nowMs - member.state.lastCommandMs >= m_retryIntervalMs )
                {
                    const CFleetNodeInfo* node = FindNode( member.state.machineId );
                    TFleetCommandType type = FLEETCOMMAND_PREPARE;
                    if ( GUCEF_NULL != node && node->connected && DeriveAction( record, member, type ) && FLEETCOMMAND_ABORT != type )
                        IssueCommand( record, member, type, nowMs, true, GUCEF_NULL );
                }
                ++m;
            }
        }
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetCoordinator::TakeCommands( TFleetCommandVector& commands )
{GUCEF_TRACE;

    std::sort( m_commands.begin(), m_commands.end() );
    commands.clear();
    commands.reserve( m_commands.size() );
    for ( size_t i=0; i<m_commands.size(); ++i )
        commands.push_back( m_commands[ i ].command );
    m_commands.clear();
    return (UInt32) commands.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetCoordinator::GetPendingActions( const CORE::CString& machineId ,
                                      UInt64 nowMs                   ,
                                      TFleetCommandVector& actions   )
{GUCEF_TRACE;

    actions.clear();
    ExpireDue( nowMs );
    if ( GUCEF_NULL == FindNode( machineId ) )
        return 0;

    TOrderMap::iterator i = m_orders.begin();
    while ( i != m_orders.end() )
    {
        COrderRecord& record = (*i).second;
        TMemberMap::iterator m = record.members.find( machineId );
        TFleetCommandType type = FLEETCOMMAND_PREPARE;
        if ( m != record.members.end() && DeriveAction( record, (*m).second, type ) )
            IssueCommand( record, (*m).second, type, nowMs, false, &actions );
        ++i;
    }
    return (UInt32) actions.size();
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::GetOrderState( const CORE::CString& orderId, CFleetOrderState& state ) const
{GUCEF_TRACE;

    const COrderRecord* record = FindOrder( orderId );
    if ( GUCEF_NULL == record )
        return false;
    BuildState( *record, m_nodes, state );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::GetOrderIds( CORE::CString::StringVector& orderIds ) const
{GUCEF_TRACE;

    orderIds.clear();
    TOrderMap::const_iterator i = m_orders.begin();
    while ( i != m_orders.end() )
    {
        orderIds.push_back( (*i).second.order.orderId );
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::GetNodeInfo( const CORE::CString& machineId, CFleetNodeInfo& node ) const
{GUCEF_TRACE;

    const CFleetNodeInfo* found = FindNode( machineId );
    if ( GUCEF_NULL == found )
        return false;
    node = *found;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFleetCoordinator::GetNodeIds( CORE::CString::StringVector& machineIds ) const
{GUCEF_TRACE;

    // the map is ordered by machine id
    machineIds.clear();
    machineIds.reserve( m_nodes.size() );
    for ( TNodeMap::const_iterator i = m_nodes.begin(); i != m_nodes.end(); ++i )
        machineIds.push_back( (*i).first );
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetCoordinator::GetNodeCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_nodes.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetCoordinator::GetOrderCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_orders.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetCoordinator::GetQueuedCommandCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_commands.size();
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetUnknownOrderReportCount( void ) const
{GUCEF_TRACE;

    return m_unknownOrderReports;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetUnknownNodeReportCount( void ) const
{GUCEF_TRACE;

    return m_unknownNodeReports;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetImpossibleTransitionCount( void ) const
{GUCEF_TRACE;

    return m_impossibleTransitions;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetDuplicateReportCount( void ) const
{GUCEF_TRACE;

    return m_duplicateReports;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetInvalidAnnouncementCount( void ) const
{GUCEF_TRACE;

    return m_invalidAnnouncements;
}

/*-------------------------------------------------------------------------*/

UInt64
CFleetCoordinator::GetIgnoredReportCount( void ) const
{GUCEF_TRACE;

    return m_unknownOrderReports + m_unknownNodeReports + m_impossibleTransitions;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::Serialize( CORE::CDataNode& domRootNode                        ,
                              const CORE::CDataNodeSerializableSettings& settings ) const
{GUCEF_TRACE;

    domRootNode.SetAttribute( "version", CurrentVersion );
    domRootNode.SetAttribute( "nextOrderIndex", m_nextOrderIndex );

    CORE::CDataNode* nodeList = domRootNode.AddChild( "nodes", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == nodeList )
        return false;
    TNodeMap::const_iterator n = m_nodes.begin();
    while ( n != m_nodes.end() )
    {
        CORE::CDataNode* nodeNode = nodeList->AddChild( "node", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == nodeNode || !(*n).second.Serialize( *nodeNode, settings ) )
            return false;
        ++n;
    }

    CORE::CDataNode* orderList = domRootNode.AddChild( "orders", GUCEF_DATATYPE_ARRAY );
    if ( GUCEF_NULL == orderList )
        return false;
    TOrderMap::const_iterator o = m_orders.begin();
    while ( o != m_orders.end() )
    {
        const COrderRecord& record = (*o).second;
        CFleetOrderState state;
        BuildState( record, m_nodes, state );
        CORE::CDataNode* orderNode = orderList->AddChild( "orderState", GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == orderNode || !state.Serialize( *orderNode, settings ) )
            return false;
        orderNode->SetAttribute( "index", record.index );
        orderNode->SetAttribute( "hasCanaryWave", record.hasCanaryWave );
        ++o;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFleetCoordinator::Deserialize( const CORE::CDataNode& domRootNode                  ,
                                const CORE::CDataNodeSerializableSettings& settings )
{GUCEF_TRACE;

    UInt32 version = domRootNode.GetAttributeValueOrChildValueByName( "version" ).AsUInt32( 0, true );
    if ( version < 1 || version > CurrentVersion )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetCoordinator: Cannot restore a state of version " << version );
        return false;
    }

    m_nodes.clear();
    m_orders.clear();
    m_orderIndexById.clear();
    m_commands.clear();
    m_nextOrderIndex = domRootNode.GetAttributeValueOrChildValueByName( "nextOrderIndex" ).AsUInt64( 1, true );
    if ( 0 == m_nextOrderIndex )
        m_nextOrderIndex = 1;

    bool allRead = true;
    const CORE::CDataNode* nodeList = domRootNode.FindChild( "nodes" );
    if ( GUCEF_NULL != nodeList )
    {
        for ( CORE::CDataNode::const_iterator i = nodeList->ConstBegin(); i != nodeList->ConstEnd(); ++i )
        {
            CFleetNodeInfo node;
            if ( node.Deserialize( *(*i), settings ) )
            {
                // a link does not survive a restart: the node announces itself again
                node.connected = false;
                m_nodes[ node.machineId ] = node;
            }
            else
            {
                allRead = false;
            }
        }
    }

    const CORE::CDataNode* orderList = domRootNode.FindChild( "orders" );
    if ( GUCEF_NULL != orderList )
    {
        for ( CORE::CDataNode::const_iterator i = orderList->ConstBegin(); i != orderList->ConstEnd(); ++i )
        {
            const CORE::CDataNode& orderNode = *(*i);
            CFleetOrderState state;
            if ( !state.Deserialize( orderNode, settings ) )
                allRead = false;
            UInt64 index = orderNode.GetAttributeValueOrChildValueByName( "index" ).AsUInt64( 0, true );
            if ( 0 == index || !state.order.IsValid() || GUCEF_NULL != FindOrder( state.order.orderId ) || m_orders.find( index ) != m_orders.end() )
            {
                allRead = false;
                continue;
            }

            COrderRecord& record = m_orders[ index ];
            record.index = index;
            record.order = state.order;
            record.status = state.status;
            record.statusReason = state.statusReason;
            record.statusChangedMs = state.statusChangedMs;
            record.currentWave = state.currentWave;
            record.waveCount = state.waveCount;
            record.currentWaveEnded = state.currentWaveEnded;
            record.currentWaveEndedMs = state.currentWaveEndedMs;
            record.hasCanaryWave = orderNode.GetAttributeValueOrChildValueByName( "hasCanaryWave" ).AsBool( false, true );
            for ( size_t n=0; n<state.nodes.size(); ++n )
            {
                CMember member;
                member.state = state.nodes[ n ];
                member.state.connected = false;
                record.members[ member.state.machineId ] = member;
            }
            RebuildIndexes( record );
            m_orderIndexById[ record.order.orderId ] = index;
            if ( index >= m_nextOrderIndex )
                m_nextOrderIndex = index + 1;
        }
    }

    if ( !allRead )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "FleetCoordinator: Parts of the stored state could not be read and were left out" );
    return allRead;
}

/*-------------------------------------------------------------------------*/

CORE::CICloneable*
CFleetCoordinator::Clone( void ) const
{GUCEF_TRACE;

    return GUCEF_NEW CFleetCoordinator( *this );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFleetCoordinator::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::PRODMAN::CFleetCoordinator";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PRODMAN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
