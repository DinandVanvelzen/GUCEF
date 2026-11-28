/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestFleetHelpers.h"

using namespace GUCEF;
using namespace GUCEF::PRODMAN;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFleetSim::CFleetSim( CFleetCoordinator& fleetCoordinator, UInt64 startMs )
    : coordinator( fleetCoordinator )
    , nowMs( startMs )
    , outcomes()
    , log()
    , commands()
    , commandTimes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

TFleetSimOutcome
CFleetSim::GetOutcome( const CORE::CString& machineId ) const
{GUCEF_TRACE;

    TOutcomeMap::const_iterator i = outcomes.find( machineId );
    if ( i == outcomes.end() )
        return FLEETSIM_OK;
    return (*i).second;
}

/*-------------------------------------------------------------------------*/

void
CFleetSim::Answer( const CFleetCommand& command )
{GUCEF_TRACE;

    TFleetSimOutcome outcome = GetOutcome( command.machineId );
    const CORE::CString& id = command.machineId;
    const CORE::CString& order = command.orderId;
    switch ( command.type )
    {
        case FLEETCOMMAND_PREPARE:
        {
            if ( FLEETSIM_SILENT == outcome )
                break;
            if ( FLEETSIM_REFUSE_ON_PREPARE == outcome )
            {
                coordinator.OnNodeStatus( id, order, FLEETNODESTATE_REFUSED, "refused by the node", nowMs );
                break;
            }
            coordinator.OnNodeStatus( id, order, FLEETNODESTATE_PREPARING, "", nowMs );
            if ( FLEETSIM_FAIL_PREPARE == outcome )
                coordinator.OnNodeStatus( id, order, FLEETNODESTATE_FAILED, "download failed", nowMs );
            else
                coordinator.OnNodeStatus( id, order, FLEETNODESTATE_PREPARED, "", nowMs );
            break;
        }
        case FLEETCOMMAND_APPLY:
        {
            if ( FLEETSIM_SILENT == outcome || FLEETSIM_PREPARE_ONLY == outcome )
                break;
            coordinator.OnNodeStatus( id, order, FLEETNODESTATE_APPLYING, "", nowMs );
            if ( FLEETSIM_FAIL_APPLY == outcome )
            {
                coordinator.OnNodeStatus( id, order, FLEETNODESTATE_FAILED, "apply failed", nowMs );
                break;
            }
            coordinator.OnNodeStatus( id, order, FLEETNODESTATE_VERIFYING, "", nowMs );
            if ( FLEETSIM_ROLL_BACK == outcome )
                coordinator.OnNodeStatus( id, order, FLEETNODESTATE_ROLLED_BACK, "health check failed", nowMs );
            else
                coordinator.OnNodeStatus( id, order, FLEETNODESTATE_DONE, "", nowMs );
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetSim::Pump( void )
{GUCEF_TRACE;

    UInt32 answered = 0;
    TFleetCommandVector batch;
    while ( coordinator.TakeCommands( batch ) > 0 )
    {
        for ( size_t i=0; i<batch.size(); ++i )
        {
            log.push_back( batch[ i ].ToString() );
            commands.push_back( batch[ i ] );
            commandTimes.push_back( nowMs );
            Answer( batch[ i ] );
            ++answered;
        }
    }
    return answered;
}

/*-------------------------------------------------------------------------*/

void
CFleetSim::RunUntilSettled( const CORE::CString& orderId, UInt64 stepMs, UInt32 maxSteps )
{GUCEF_TRACE;

    Pump();
    for ( UInt32 step=0; step<maxSteps; ++step )
    {
        if ( !IsFleetOrderStatusOpen( GetFleetOrderStatus( coordinator, orderId ) ) )
            return;
        nowMs += stepMs;
        coordinator.Tick( nowMs );
        Pump();
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CFleetSim::CountCommands( TFleetCommandType type, const CORE::CString& machineId ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( size_t i=0; i<commands.size(); ++i )
        if ( commands[ i ].type == type && ( machineId.IsNULLOrEmpty() || commands[ i ].machineId == machineId ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

CFleetNodeInfo
MakeFleetNode( const CORE::CString& machineId     ,
               const CORE::CString& name          ,
               UInt64 installedSequence           ,
               TFleetForcePushPolicy policy       ,
               bool connected                     )
{GUCEF_TRACE;

    CFleetNodeInfo node;
    node.machineId = machineId;
    node.name = name;
    node.os = "linux";
    node.arch = "x86_64";
    node.capabilities.push_back( "mcp" );
    node.approved = true;
    node.connected = connected;

    CFleetNodeTarget target;
    target.product = FLEETTEST_PRODUCT;
    target.channel = FLEETTEST_CHANNEL;
    target.installedSequence = installedSequence;
    target.installedVersion = "1." + CORE::UInt64ToString( installedSequence );
    target.forcePush = policy;
    node.targets.push_back( target );
    return node;
}

/*-------------------------------------------------------------------------*/

CFleetOrder
MakeFleetOrder( const CORE::CString& orderId, UInt64 sequence, UInt64 createdMs )
{GUCEF_TRACE;

    CFleetOrder order;
    order.orderId = orderId;
    order.createdUtcMs = createdMs;
    order.deadlineUtcMs = 0;
    order.product = FLEETTEST_PRODUCT;
    order.channel = FLEETTEST_CHANNEL;
    order.sequence = sequence;
    order.manifestSha256 = FLEETTEST_DIGEST;
    order.selector.namePatterns.push_back( "*" );
    order.mode = FLEETORDERMODE_PREPARE_AND_APPLY;
    order.strategy = FLEETORDERSTRATEGY_ALL_AT_ONCE;
    return order;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
PaddedIndex( UInt32 index )
{GUCEF_TRACE;

    CORE::CString digits = CORE::UInt32ToString( index );
    while ( digits.Length() < 5 )
        digits = "0" + digits;
    return digits;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetMachineId( UInt32 index )
{GUCEF_TRACE;

    return "m" + PaddedIndex( index );
}

/*-------------------------------------------------------------------------*/

CORE::CString
FleetNodeName( UInt32 index )
{GUCEF_TRACE;

    return "node-" + PaddedIndex( index );
}

/*-------------------------------------------------------------------------*/

void
AnnounceFleetNodes( CFleetCoordinator& coordinator, UInt32 count, UInt64 nowMs )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<count; ++i )
        coordinator.OnNodeAnnounced( MakeFleetNode( FleetMachineId( i ), FleetNodeName( i ) ), nowMs );
}

/*-------------------------------------------------------------------------*/

TFleetNodeState
GetFleetNodeState( const CFleetCoordinator& coordinator, const CORE::CString& orderId, const CORE::CString& machineId )
{GUCEF_TRACE;

    CFleetOrderState state;
    if ( !coordinator.GetOrderState( orderId, state ) )
        return FLEETNODESTATE_COUNT;
    const CFleetNodeOrderState* node = state.FindNode( machineId );
    if ( GUCEF_NULL == node )
        return FLEETNODESTATE_COUNT;
    return node->state;
}

/*-------------------------------------------------------------------------*/

TFleetNodeState
GetFleetNodeDisplayState( const CFleetCoordinator& coordinator, const CORE::CString& orderId, const CORE::CString& machineId )
{GUCEF_TRACE;

    CFleetOrderState state;
    if ( !coordinator.GetOrderState( orderId, state ) )
        return FLEETNODESTATE_COUNT;
    const CFleetNodeOrderState* node = state.FindNode( machineId );
    if ( GUCEF_NULL == node )
        return FLEETNODESTATE_COUNT;
    return node->GetDisplayState();
}

/*-------------------------------------------------------------------------*/

TFleetOrderStatus
GetFleetOrderStatus( const CFleetCoordinator& coordinator, const CORE::CString& orderId )
{GUCEF_TRACE;

    CFleetOrderState state;
    if ( !coordinator.GetOrderState( orderId, state ) )
        return FLEETORDERSTATUS_CANCELLED;
    return state.status;
}

/*-------------------------------------------------------------------------*/

bool
HasFleetCommand( const TFleetCommandVector& commands, TFleetCommandType type, const CORE::CString& machineId )
{GUCEF_TRACE;

    for ( size_t i=0; i<commands.size(); ++i )
        if ( commands[ i ].type == type && commands[ i ].machineId == machineId )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
FleetCommandsToText( const TFleetCommandVector& commands )
{GUCEF_TRACE;

    CORE::CString::StringVector text;
    for ( size_t i=0; i<commands.size(); ++i )
        text.push_back( commands[ i ].ToString() );
    return text;
}

/*-------------------------------------------------------------------------*/
