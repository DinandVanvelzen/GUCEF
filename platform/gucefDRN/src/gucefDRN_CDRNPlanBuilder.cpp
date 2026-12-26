/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_DRN_CDRNNODESETTINGS_H
#include "gucefDRN_CDRNNodeSettings.h"
#define GUCEF_DRN_CDRNNODESETTINGS_H
#endif /* GUCEF_DRN_CDRNNODESETTINGS_H ? */

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#include "gucefDRN_CDRNEndpoint.h"
#define GUCEF_DRN_CDRNENDPOINT_H
#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */

#ifndef GUCEF_DRN_CDRNGLOBAL_H
#include "gucefDRN_CDRNGlobal.h"
#define GUCEF_DRN_CDRNGLOBAL_H
#endif /* GUCEF_DRN_CDRNGLOBAL_H ? */

#ifndef GUCEF_DRN_CIDRNMACHINERY_H
#include "gucefDRN_CIDRNMachinery.h"
#define GUCEF_DRN_CIDRNMACHINERY_H
#endif /* GUCEF_DRN_CIDRNMACHINERY_H ? */

#ifndef GUCEF_DRN_CDRNPLANPRESETS_H
#include "gucefDRN_CDRNPlanPresets.h"
#define GUCEF_DRN_CDRNPLANPRESETS_H
#endif /* GUCEF_DRN_CDRNPLANPRESETS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNWIREWRITER_H
#include "gucefDRN_CDRNWireWriter.h"
#define GUCEF_DRN_CDRNWIREWRITER_H
#endif /* GUCEF_DRN_CDRNWIREWRITER_H ? */

#include "gucefDRN_CDRNPlanBuilder.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString DefaultMachineryName = "balanced";

/** The smallest and largest datagram a plan can ask for */
static const UInt64 MinPacketSize = 256;
static const UInt64 MaxPacketSize = 65507;

/** Below this a peer that is slow to acknowledge makes a node send again what has arrived */
static const UInt32 MinRetransmitTimeoutFloorUs = 10000;

static const char* SendClassNames[ DRN_SENDCLASS_COUNT ] = { "control", "interactive", "state", "background" };


/** Whether the application chose the value for this plan itself, not counting the settings it has had all along */
static bool
IsChosen( TDRNPlanValueOrigin origin )
{GUCEF_TRACE;

    return DRN_PLANORIGIN_PRESET == origin || DRN_PLANORIGIN_SETTING == origin || DRN_PLANORIGIN_CONNECTION == origin;
}


/** The name a value has in the settings of node, session or grid */
static const char*
BaseSettingName( TDRNPlanValue id )
{GUCEF_TRACE;

    switch ( id )
    {
        case DRN_PLANVALUE_ACK_DELAY_US: return "ackDelayMs of the node settings";
        case DRN_PLANVALUE_ACK_EVERY_PACKETS: return "ackEveryPackets of the node settings";
        case DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US: return "minRetransmitTimeoutMs of the node settings";
        case DRN_PLANVALUE_LINK_TIMEOUT_US: return "linkTimeoutMs of the node settings";
        case DRN_PLANVALUE_ECHO_INTERVAL_US: return "echoIntervalMs of the node settings";
        case DRN_PLANVALUE_MAX_BYTES_PER_TICK: return "maxBytesPerTickPerLink of the session settings";
        case DRN_PLANVALUE_STATE_BYTES_PER_SECOND: return "maxBytesPerSecondPerLink of the session settings";
        case DRN_PLANVALUE_GRID_SEND_INTERVAL_US: return "sendRateHz of the grid settings";
        case DRN_PLANVALUE_GRID_BYTES_PER_TICK: return "maxBytesPerTick of the grid settings";
        case DRN_PLANVALUE_GRID_BYTES_PER_SECOND: return "maxBytesPerSecond of the grid settings";
        default: return "node, session or grid settings";
    }
}


/** A value as messages and descriptions give it: name, value and where it came from */
static CORE::CString
ValueText( const CDRNPlanValues& values, TDRNPlanValue id, const CORE::CString& preset )
{GUCEF_TRACE;

    CORE::CString text = CDRNPlanValues::GetValueName( id );
    text += " = " + values.GetText( id, CORE::CString::Empty );
    const TDRNPlanValueOrigin origin = values.GetOrigin( id );
    switch ( origin )
    {
        case DRN_PLANORIGIN_PRESET: text += " (preset \"" + preset + "\")"; break;
        case DRN_PLANORIGIN_BASE_SETTING: text += CORE::CString( " (" ) + BaseSettingName( id ) + ")"; break;
        default: text += CORE::CString( " (" ) + CDRNPlanValues::GetOriginName( origin ) + ")"; break;
    }
    return text;
}


static void
FillLinkDefaults( CDRNPlanValues& values )
{GUCEF_TRACE;

    const CDRNLinkPlan plan;
    const TDRNPlanValueOrigin o = DRN_PLANORIGIN_DEFAULT;
    values.Set( DRN_PLANVALUE_CONTROLLER, plan.controller, o );
    values.Set( DRN_PLANVALUE_ACK_DELAY_US, plan.ackDelayUs, o );
    values.Set( DRN_PLANVALUE_ACK_EVERY_PACKETS, plan.ackEveryPackets, o );
    values.Set( DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, plan.minRetransmitTimeoutUs, o );
    values.Set( DRN_PLANVALUE_ALLOWED_QUEUE_US, plan.allowedQueueUs, o );
    values.Set( DRN_PLANVALUE_COLLECT_DELAY_US, plan.collectDelayUs, o );
    values.Set( DRN_PLANVALUE_REDUNDANCY, plan.redundancy, o );
    values.Set( DRN_PLANVALUE_LINK_TIMEOUT_US, plan.linkTimeoutUs, o );
    values.Set( DRN_PLANVALUE_ECHO_INTERVAL_US, plan.echoIntervalUs, o );
    values.Set( DRN_PLANVALUE_MAX_PACKET_SIZE, plan.maxPacketSize, o );
    values.Set( DRN_PLANVALUE_MAX_BYTES_PER_SECOND, (UInt64) 0, o );
    values.Set( DRN_PLANVALUE_MAX_BYTES_PER_TICK, (UInt64) 0, o );
    values.Set( DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, (UInt64) 0, o );
    values.Set( DRN_PLANVALUE_INITIAL_PACKETS, plan.initialPackets, o );
    values.Set( DRN_PLANVALUE_WEIGHT_INTERACTIVE, plan.classWeights[ DRN_SENDCLASS_INTERACTIVE ], o );
    values.Set( DRN_PLANVALUE_WEIGHT_STATE, plan.classWeights[ DRN_SENDCLASS_STATE ], o );
    values.Set( DRN_PLANVALUE_WEIGHT_BACKGROUND, plan.classWeights[ DRN_SENDCLASS_BACKGROUND ], o );
    values.Set( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, plan.maxProbeIntervalUs, o );
    values.Set( DRN_PLANVALUE_STATE_BYTES_PER_SECOND, (UInt64) 0, o );
    values.Set( DRN_PLANVALUE_PROBE_FROM_OLDEST, CORE::CString( plan.probeFromOldest ? "true" : "false" ), o );
    values.Set( DRN_PLANVALUE_STEADY_PROBING_US, plan.steadyProbingUs, o );
    values.Set( DRN_PLANVALUE_LEAST_LATENCY_BYTES, plan.leastLatencyBytesPerSecond, o );
}


static void
FillGridDefaults( CDRNPlanValues& values )
{GUCEF_TRACE;

    const CDRNGridPlan plan;
    const TDRNPlanValueOrigin o = DRN_PLANORIGIN_DEFAULT;
    values.Set( DRN_PLANVALUE_GRID_SEND_INTERVAL_US, plan.sendIntervalUs, o );
    values.Set( DRN_PLANVALUE_GRID_BYTES_PER_TICK, (UInt64) 0, o );
    values.Set( DRN_PLANVALUE_GRID_BYTES_PER_SECOND, (UInt64) 0, o );
    values.Set( DRN_PLANVALUE_GRID_RELEVANCE_US, plan.relevanceIntervalUs, o );
}


/**
 *  Puts the values of one source over those collected so far, those of a link or those of a grid. A source that is for
 *  one of the two only has to leave the other alone
 *  @return false when a value cannot be, or does not belong there
 */
static bool
Overlay( CDRNPlanValues& values            ,
         const CDRNPlanValues& source      ,
         TDRNPlanValueOrigin origin        ,
         bool forGrid                      ,
         bool exclusive                    ,
         const CORE::CString& sourceName   ,
         CORE::CString& refusal            )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
    {
        const TDRNPlanValue id = (TDRNPlanValue) i;
        if ( !source.IsSet( id ) )
            continue;
        CORE::CString whyNot;
        if ( !source.Check( id, whyNot ) )
        {
            refusal = sourceName + ": " + whyNot;
            return false;
        }
        if ( CDRNPlanValues::IsGridValue( id ) != forGrid )
        {
            if ( !exclusive )
                continue;
            refusal = sourceName + ": " + CDRNPlanValues::GetValueName( id ) + ( forGrid ? " is a value of a connection and not of a grid" : " is a value of a grid and not of a connection" );
            return false;
        }
        values.Set( id, source.GetText( id, CORE::CString::Empty ), origin );
    }
    return true;
}


/** The defaults of the plan, over them those of the machinery, the preset */
static bool
CollectFamilyValues( const CORE::CString& machinery     ,
                     const CDRNPlanValues& presetValues ,
                     bool forGrid                       ,
                     CDRNPlanValues& values             ,
                     CORE::CString& refusal             )
{GUCEF_TRACE;

    CIDRNMachineryPtr family( CDRNGlobal::Instance()->GetMachineryFactory().Create( machinery ) );
    if ( family.IsNULL() )
    {
        refusal = "There is no machinery \"" + machinery + "\"";
        return false;
    }
    values.Clear();
    if ( forGrid )
    {
        FillGridDefaults( values );
    }
    else
    {
        FillLinkDefaults( values );
        CDRNPlanPresets::GetRecoveryDefaults( machinery, values );
    }

    CDRNPlanValues familyValues;
    family->GetDefaultValues( familyValues );
    return Overlay( values, familyValues, DRN_PLANORIGIN_MACHINERY, forGrid, false, "The machinery \"" + machinery + "\"", refusal ) &&
           Overlay( values, presetValues, DRN_PLANORIGIN_PRESET, forGrid, false, "The preset", refusal );
}


/** A link setting of the node or session counts when it differs from the default of its class */
static void
TakeBaseValue( CDRNPlanValues& values, TDRNPlanValue id, UInt64 value, UInt64 defaultValue, UInt64 unit )
{GUCEF_TRACE;

    if ( value == defaultValue )
        return;
    UInt64 converted = value * unit;
    if ( DRN_PLANVALUE_ACK_DELAY_US == id || DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US == id || DRN_PLANVALUE_ACK_EVERY_PACKETS == id )
        converted = converted > GUCEF_UINT32MAX ? GUCEF_UINT32MAX : converted;
    values.Set( id, converted, DRN_PLANORIGIN_BASE_SETTING );
}


/** Refuses two settings that exclude each other. What a node or session says by settings it has had all along stays accepted */
static bool
Excludes( const CDRNLinkPlan& plan, bool condition, TDRNPlanValue first, TDRNPlanValue second, const char* why, CORE::CString& refusal )
{GUCEF_TRACE;

    if ( !condition )
        return false;
    const TDRNPlanValueOrigin a = plan.values.GetOrigin( first );
    const TDRNPlanValueOrigin b = plan.values.GetOrigin( second );
    if ( ( DRN_PLANORIGIN_BASE_SETTING == a || DRN_PLANORIGIN_BASE_SETTING == b ) && !IsChosen( a ) && !IsChosen( b ) )
        return false;
    refusal = "The connection \"" + plan.name + "\": " + ValueText( plan.values, first, plan.preset ) + " excludes " +
              ValueText( plan.values, second, plan.preset ) + ": " + why;
    return true;
}


static bool
Refuses( const CDRNLinkPlan& plan, bool condition, TDRNPlanValue id, const char* why, CORE::CString& refusal )
{GUCEF_TRACE;

    if ( !condition )
        return false;
    refusal = "The connection \"" + plan.name + "\": " + ValueText( plan.values, id, plan.preset ) + ": " + why;
    return true;
}


static bool
CheckLink( CDRNLinkPlan& plan, CORE::CString& refusal )
{GUCEF_TRACE;

    const bool isStream = plan.channel == CDRNEndpoint::ChannelTypeTcp || plan.channel == CDRNEndpoint::ChannelTypeWebSocket;
    if ( isStream )
    {
        // the transport controls congestion and there are no datagrams
        if ( !IsChosen( plan.values.GetOrigin( DRN_PLANVALUE_CONTROLLER ) ) )
            plan.values.Set( DRN_PLANVALUE_CONTROLLER, CORE::CString( "transport" ), DRN_PLANORIGIN_DEFAULT );
        if ( DRN_PLANORIGIN_CONNECTION != plan.values.GetOrigin( DRN_PLANVALUE_MAX_PACKET_SIZE ) )
            plan.values.Set( DRN_PLANVALUE_MAX_PACKET_SIZE, (UInt32) 0, DRN_PLANORIGIN_DEFAULT );
    }

    // a default makes room for a longer shortest timeout, a chosen value does not
    const TDRNPlanValueOrigin probeOrigin = plan.values.GetOrigin( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US );
    const UInt64 shortest = plan.values.GetNumber( DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, 0 );
    if ( !IsChosen( probeOrigin ) && plan.values.GetNumber( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, 0 ) < shortest )
        plan.values.Set( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, (UInt32) shortest, probeOrigin );

    plan.ApplyValues();

    if ( !CDRNGlobal::Instance()->GetCongestionControllerFactory().IsConstructible( plan.controller ) )
    {
        refusal = "The connection \"" + plan.name + "\": there is no congestion controller \"" + plan.controller + "\"";
        return false;
    }

    const TDRNPlanValueOrigin controllerOrigin = plan.values.GetOrigin( DRN_PLANVALUE_CONTROLLER );
    if ( isStream && plan.controller == "model" )
    {
        refusal = "The connection \"" + plan.name + "\": channel = " + plan.channel + " excludes " +
                  ValueText( plan.values, DRN_PLANVALUE_CONTROLLER, plan.preset ) + ": it controls datagrams, this transport controls its own";
        return false;
    }
    if ( isStream && 0 != plan.maxPacketSize )
    {
        refusal = "The connection \"" + plan.name + "\": channel = " + plan.channel + " excludes " +
                  ValueText( plan.values, DRN_PLANVALUE_MAX_PACKET_SIZE, plan.preset ) + ": this transport has no datagrams";
        return false;
    }

    // a rate that no controller of this link would read; a controller the connection names goes before a rate of the session
    const TDRNPlanValueOrigin rateOrigin = plan.values.GetOrigin( DRN_PLANVALUE_FIXED_BYTES_PER_SECOND );
    const bool readsNoRate = plan.controller == "model" || plan.controller == "transport" || plan.controller == "none";
    if ( readsNoRate && DRN_UNLIMITED != plan.fixedBytesPerSecond &&
         ( DRN_PLANORIGIN_CONNECTION == rateOrigin || ( DRN_PLANORIGIN_SETTING == rateOrigin && DRN_PLANORIGIN_CONNECTION != controllerOrigin ) ) )
    {
        refusal = "The connection \"" + plan.name + "\": " + ValueText( plan.values, DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, plan.preset ) +
                  " excludes " + ValueText( plan.values, DRN_PLANVALUE_CONTROLLER, plan.preset ) + ": only the controller \"fixed\" sends at a fixed rate";
        return false;
    }

    if ( Refuses( plan, plan.minRetransmitTimeoutUs < MinRetransmitTimeoutFloorUs, DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US,
                  "under 10 ms a peer could make a node send again what has arrived", refusal ) ||
         Refuses( plan, 0 == plan.linkTimeoutUs, DRN_PLANVALUE_LINK_TIMEOUT_US, "a link needs time to hear from the other side", refusal ) ||
         Refuses( plan, 0 == plan.maxProbeIntervalUs, DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, "probes need an interval", refusal ) ||
         Refuses( plan, 0 == plan.initialPackets, DRN_PLANVALUE_INITIAL_PACKETS, "nothing would ever leave", refusal ) ||
         Refuses( plan, 0 == plan.classWeights[ DRN_SENDCLASS_INTERACTIVE ], DRN_PLANVALUE_WEIGHT_INTERACTIVE, "a class without a share never sends on a full link", refusal ) ||
         Refuses( plan, 0 == plan.classWeights[ DRN_SENDCLASS_STATE ], DRN_PLANVALUE_WEIGHT_STATE, "a class without a share never sends on a full link", refusal ) ||
         Refuses( plan, 0 == plan.classWeights[ DRN_SENDCLASS_BACKGROUND ], DRN_PLANVALUE_WEIGHT_BACKGROUND, "a class without a share never sends on a full link", refusal ) ||
         Refuses( plan, !isStream && ( plan.maxPacketSize < MinPacketSize || plan.maxPacketSize > MaxPacketSize ), DRN_PLANVALUE_MAX_PACKET_SIZE, "a datagram has 256 to 65507 bytes", refusal ) )
        return false;

    if ( Excludes( plan, plan.echoIntervalUs >= plan.linkTimeoutUs, DRN_PLANVALUE_ECHO_INTERVAL_US, DRN_PLANVALUE_LINK_TIMEOUT_US,
                   "a link with nothing to say would be closed between two echoes", refusal ) ||
         Excludes( plan, plan.ackDelayUs >= plan.linkTimeoutUs, DRN_PLANVALUE_ACK_DELAY_US, DRN_PLANVALUE_LINK_TIMEOUT_US,
                   "the link would be closed before an acknowledgement is due", refusal ) ||
         Excludes( plan, plan.collectDelayUs >= plan.linkTimeoutUs, DRN_PLANVALUE_COLLECT_DELAY_US, DRN_PLANVALUE_LINK_TIMEOUT_US,
                   "the link would be closed while a packet waits to be filled", refusal ) ||
         Excludes( plan, plan.minRetransmitTimeoutUs > plan.maxProbeIntervalUs, DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, DRN_PLANVALUE_MAX_PROBE_INTERVAL_US,
                   "the shortest timeout is longer than the longest time between two probes", refusal ) )
        return false;
    if ( IsChosen( plan.values.GetOrigin( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US ) ) &&
         Excludes( plan, plan.maxProbeIntervalUs >= plan.linkTimeoutUs, DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, DRN_PLANVALUE_LINK_TIMEOUT_US,
                   "the link would be closed between two probes", refusal ) )
        return false;
    return true;
}


/** A value far from what the machinery is made for is accepted and said once */
static void
Warn( CDRNLinkPlan& plan, bool condition, TDRNPlanValue id, const char* madeFor )
{GUCEF_TRACE;

    if ( !condition || !IsChosen( plan.values.GetOrigin( id ) ) )
        return;
    const CORE::CString warning = "connection \"" + plan.name + "\": " + ValueText( plan.values, id, plan.preset ) +
                                  " is far from what the machinery \"" + plan.machinery + "\" is made for, see \"" + madeFor + "\"";
    plan.warnings += warning + "\n";
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNPlanBuilder: " << warning );
}


static void
AddWarnings( CDRNLinkPlan& plan )
{GUCEF_TRACE;

    if ( plan.controller == "fixed" && DRN_UNLIMITED == plan.fixedBytesPerSecond && DRN_UNLIMITED == plan.maxBytesPerSecond )
    {
        const CORE::CString warning = "connection \"" + plan.name + "\": " + ValueText( plan.values, DRN_PLANVALUE_CONTROLLER, plan.preset ) +
                                      " has no rate and sends without a limit, set fixedBytesPerSecond";
        plan.warnings += warning + "\n";
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNPlanBuilder: " << warning );
    }

    if ( plan.machinery == "latency" )
    {
        Warn( plan, plan.collectDelayUs > 1000, DRN_PLANVALUE_COLLECT_DELAY_US, "throughput" );
        Warn( plan, plan.allowedQueueUs > 50000, DRN_PLANVALUE_ALLOWED_QUEUE_US, "throughput" );
        Warn( plan, plan.ackDelayUs > 10000, DRN_PLANVALUE_ACK_DELAY_US, "balanced" );
    }
    else
    if ( plan.machinery == "throughput" )
    {
        Warn( plan, plan.ackDelayUs < 1000, DRN_PLANVALUE_ACK_DELAY_US, "latency" );
        Warn( plan, 0 != plan.ackEveryPackets && plan.ackEveryPackets < 4, DRN_PLANVALUE_ACK_EVERY_PACKETS, "latency" );
    }
}


/**
 *  Depth first through what yields to what: the priority of a connection is one more than the highest it yields to
 *  @param state per connection 0 = not seen, 1 = on the way down, 2 = done
 */
static bool
SetPriority( TDRNLinkPlanVector& links, UInt32 index, GUCEF::vector< UInt8 >& state, CORE::CString& refusal )
{GUCEF_TRACE;

    if ( 2 == state[ index ] )
        return true;
    state[ index ] = 1;
    UInt32 priority = 0;
    for ( UInt32 i=0; i<links[ index ].yieldTo.size(); ++i )
    {
        const UInt32 other = links[ index ].yieldTo[ i ];
        if ( 1 == state[ other ] )
        {
            refusal = "The connections \"" + links[ index ].name + "\" and \"" + links[ other ].name + "\" yield to each other";
            return false;
        }
        if ( !SetPriority( links, other, state, refusal ) )
            return false;
        if ( links[ other ].priority + 1 > priority )
            priority = links[ other ].priority + 1;
    }
    links[ index ].priority = priority;
    state[ index ] = 2;
    return true;
}


bool
CDRNPlanBuilder::BuildLinks( const CDRNSessionSettings& session  ,
                             const CDRNPlanSettings& settings    ,
                             TDRNLinkPlanVector& links           ,
                             CORE::CString& refusal              ,
                             const CDRNNodeSettings* node        )
{GUCEF_TRACE;

    links.clear();
    refusal.Clear();

    CORE::CString sessionMachinery = DefaultMachineryName;
    CDRNPlanValues presetValues;
    if ( !settings.preset.IsNULLOrEmpty() && !CDRNPlanPresets::Get( settings.preset, sessionMachinery, presetValues ) )
    {
        refusal = "There is no preset \"" + settings.preset + "\"";
        return false;
    }
    if ( !settings.machinery.IsNULLOrEmpty() )
        sessionMachinery = settings.machinery;
    if ( !CDRNGlobal::Instance()->GetMachineryFactory().IsConstructible( sessionMachinery ) )
    {
        refusal = "There is no machinery \"" + sessionMachinery + "\"";
        return false;
    }

    CDRNPlanValues baseValues;
    if ( GUCEF_NULL != node )
    {
        const CDRNNodeSettings defaults;
        TakeBaseValue( baseValues, DRN_PLANVALUE_ACK_DELAY_US, node->ackDelayMs, defaults.ackDelayMs, 1000 );
        TakeBaseValue( baseValues, DRN_PLANVALUE_ACK_EVERY_PACKETS, node->ackEveryPackets, defaults.ackEveryPackets, 1 );
        TakeBaseValue( baseValues, DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, node->minRetransmitTimeoutMs, defaults.minRetransmitTimeoutMs, 1000 );
        TakeBaseValue( baseValues, DRN_PLANVALUE_LINK_TIMEOUT_US, node->linkTimeoutMs, defaults.linkTimeoutMs, 1000 );
        TakeBaseValue( baseValues, DRN_PLANVALUE_ECHO_INTERVAL_US, node->echoIntervalMs, defaults.echoIntervalMs, 1000 );
    }
    TakeBaseValue( baseValues, DRN_PLANVALUE_MAX_BYTES_PER_TICK, session.maxBytesPerTickPerLink, 0, 1 );
    TakeBaseValue( baseValues, DRN_PLANVALUE_STATE_BYTES_PER_SECOND, session.maxBytesPerSecondPerLink, 0, 1 );

    // "main" goes first
    TDRNConnectionSettingsVector connections;
    const CDRNConnectionSettings* main = settings.FindConnection( CDRNConnectionSettings::MainConnectionName );
    connections.push_back( GUCEF_NULL != main ? *main : CDRNConnectionSettings( CDRNConnectionSettings::MainConnectionName ) );
    for ( UInt32 i=0; i<settings.connections.size(); ++i )
        if ( &settings.connections[ i ] != main )
            connections.push_back( settings.connections[ i ] );

    TDRNLinkPlanVector plans;
    for ( UInt32 i=0; i<connections.size(); ++i )
    {
        const CDRNConnectionSettings& connection = connections[ i ];
        if ( connection.name.IsNULLOrEmpty() || connection.name.HasChar( ',' ) >= 0 || connection.name != connection.name.Trim( true ).Trim( false ) )
        {
            refusal = "\"" + connection.name + "\" is not a name for a connection: it is empty, holds a comma or begins or ends with a space";
            return false;
        }
        if ( DRN_INVALID_INDEX != FindConnection( plans, connection.name ) )
        {
            refusal = "The name \"" + connection.name + "\" is declared for two connections";
            return false;
        }
        const CORE::CString subject = "The connection \"" + connection.name + "\"";
        if ( connection.IsMain() && DRN_CONNECTIONOPEN_AT_JOIN != connection.open )
        {
            refusal = "The connection \"main\" excludes open=onDemand: it carries the membership (both settings of the connection)";
            return false;
        }
        if ( connection.IsMain() && DRN_CONNECTIONTOPOLOGY_AS_SESSION != connection.topology )
        {
            refusal = "The connection \"main\" excludes topology=direct: it carries the membership (both settings of the connection)";
            return false;
        }
        if ( DRN_CONNECTIONTOPOLOGY_DIRECT == connection.topology && session.securityPolicy.relayOnly )
        {
            refusal = "relayOnly of the security policy excludes topology=direct of the connection \"" + connection.name + "\"";
            return false;
        }
        if ( !connection.channel.IsNULLOrEmpty() )
        {
            if ( !CDRNGlobal::Instance()->GetChannelFactory().IsConstructible( connection.channel ) )
            {
                refusal = subject + ": there is no channel type \"" + connection.channel + "\"";
                return false;
            }
            if ( !session.securityPolicy.IsChannelTypeAllowed( connection.channel ) )
            {
                refusal = "allowedChannelTypes of the security policy excludes channel=" + connection.channel + " of the connection \"" + connection.name + "\"";
                return false;
            }
        }

        CDRNLinkPlan plan;
        plan.connection = i;
        plan.name = connection.name;
        plan.preset = settings.preset;
        plan.machinery = connection.machinery.IsNULLOrEmpty() ? sessionMachinery : connection.machinery;
        plan.channel = connection.channel;
        plan.open = connection.open;
        plan.topology = connection.topology;
        plan.closeAfterIdleUs = DRN_CONNECTIONOPEN_ON_DEMAND == connection.open ? (UInt64) connection.closeAfterIdleMs * 1000 : 0;
        if ( !CollectFamilyValues( plan.machinery, presetValues, false, plan.values, refusal ) ||
             !Overlay( plan.values, baseValues, DRN_PLANORIGIN_BASE_SETTING, false, false, "The settings of node and session", refusal ) ||
             !Overlay( plan.values, settings.values, DRN_PLANORIGIN_SETTING, false, false, "The plan settings", refusal ) ||
             !Overlay( plan.values, connection.values, DRN_PLANORIGIN_CONNECTION, false, true, subject, refusal ) ||
             !CheckLink( plan, refusal ) )
            return false;
        AddWarnings( plan );
        plans.push_back( plan );
    }

    for ( UInt32 i=0; i<connections.size(); ++i )
    {
        for ( UInt32 n=0; n<connections[ i ].yieldTo.size(); ++n )
        {
            const CORE::CString& otherName = connections[ i ].yieldTo[ n ];
            const UInt32 other = otherName.IsNULLOrEmpty() ? DRN_INVALID_INDEX : FindConnection( plans, otherName );
            if ( DRN_INVALID_INDEX == other )
            {
                refusal = "The connection \"" + connections[ i ].name + "\" yields to \"" + otherName + "\", which is not declared";
                return false;
            }
            if ( other == i )
            {
                refusal = "The connection \"" + connections[ i ].name + "\" yields to itself";
                return false;
            }
            for ( UInt32 p=0; p<plans[ i ].yieldTo.size(); ++p )
            {
                if ( plans[ i ].yieldTo[ p ] == other )
                {
                    refusal = "The connection \"" + connections[ i ].name + "\" yields to \"" + otherName + "\" twice";
                    return false;
                }
            }
            plans[ i ].yieldTo.push_back( other );
        }
    }
    GUCEF::vector< UInt8 > state;
    state.resize( plans.size(), 0 );
    for ( UInt32 i=0; i<plans.size(); ++i )
        if ( !SetPriority( plans, i, state, refusal ) )
            return false;

    const UInt32 transfers = GetTransfersConnection( settings, plans );
    if ( DRN_INVALID_INDEX == transfers )
    {
        refusal = "The transfers go over the connection \"" + settings.transfersConnection + "\", which is not declared";
        return false;
    }
    for ( UInt32 i=0; i<plans.size(); ++i )
        plans[ i ].carriesTransfers = i == transfers;
    links.swap( plans );
    return true;
}


bool
CDRNPlanBuilder::BuildGrid( const CDRNDataGridSettings& grid             ,
                            const CDRNGridPlanSettings& gridSettings     ,
                            const CDRNPlanSettings& settings             ,
                            const TDRNLinkPlanVector& links              ,
                            CDRNGridPlan& plan                           ,
                            CORE::CString& refusal                       )
{GUCEF_TRACE;

    refusal.Clear();
    plan = CDRNGridPlan();
    const CORE::CString subject = "The grid \"" + grid.name + "\"";
    UInt32 connection = FindConnection( links, gridSettings.connection );
    if ( DRN_INVALID_INDEX == connection )
    {
        refusal = subject + " goes over the connection \"" + gridSettings.connection + "\", which is not declared";
        return false;
    }

    CORE::CString presetMachinery;
    CDRNPlanValues presetValues;
    if ( !settings.preset.IsNULLOrEmpty() && !CDRNPlanPresets::Get( settings.preset, presetMachinery, presetValues ) )
    {
        refusal = "There is no preset \"" + settings.preset + "\"";
        return false;
    }
    if ( gridSettings.sendClass <= DRN_SENDCLASS_CONTROL || gridSettings.sendClass >= DRN_SENDCLASS_COUNT )
    {
        refusal = subject + ": sendClass has to be interactive, state or background; control is for the messages of link and session";
        return false;
    }
    if ( grid.sendRateHz > 1000000 )
    {
        refusal = subject + ": sendRateHz = " + CORE::ToString( grid.sendRateHz ) + " is more than once a microsecond";
        return false;
    }

    plan.name = grid.name;
    plan.machinery = gridSettings.machinery.IsNULLOrEmpty() ? links[ connection ].machinery : gridSettings.machinery;
    plan.connection = connection;
    plan.sendClass = gridSettings.sendClass;
    plan.capacity = grid.capacity;
    plan.maxSubscribers = gridSettings.maxSubscribers;
    plan.relevance = gridSettings.relevance;
    plan.valueType = grid.valueType;
    plan.quantisation = grid.defaultQuantisation;
    plan.reliable = grid.reliable;

    const CDRNDataGridSettings defaults;
    CDRNPlanValues baseValues;
    if ( grid.sendRateHz != defaults.sendRateHz )
        baseValues.Set( DRN_PLANVALUE_GRID_SEND_INTERVAL_US, 0 != grid.sendRateHz ? 1000000 / grid.sendRateHz : 0, DRN_PLANORIGIN_BASE_SETTING );
    TakeBaseValue( baseValues, DRN_PLANVALUE_GRID_BYTES_PER_TICK, grid.maxBytesPerTick, defaults.maxBytesPerTick, 1 );
    TakeBaseValue( baseValues, DRN_PLANVALUE_GRID_BYTES_PER_SECOND, grid.maxBytesPerSecond, defaults.maxBytesPerSecond, 1 );

    if ( !CollectFamilyValues( plan.machinery, presetValues, true, plan.values, refusal ) ||
         !Overlay( plan.values, settings.values, DRN_PLANORIGIN_SETTING, true, false, "The plan settings", refusal ) ||
         !Overlay( plan.values, baseValues, DRN_PLANORIGIN_BASE_SETTING, true, false, subject, refusal ) ||
         !Overlay( plan.values, gridSettings.values, DRN_PLANORIGIN_CONNECTION, true, true, subject, refusal ) )
        return false;
    plan.ApplyValues();

    if ( plan.relevance && 0 == plan.relevanceIntervalUs )
    {
        refusal = subject + ": relevance = true excludes " + ValueText( plan.values, DRN_PLANVALUE_GRID_RELEVANCE_US, settings.preset ) +
                  ": the policy would never be asked";
        return false;
    }
    if ( !plan.relevance )
    {
        if ( DRN_PLANORIGIN_CONNECTION == plan.values.GetOrigin( DRN_PLANVALUE_GRID_RELEVANCE_US ) && 0 != plan.relevanceIntervalUs )
        {
            refusal = subject + ": relevance = false excludes " + ValueText( plan.values, DRN_PLANVALUE_GRID_RELEVANCE_US, settings.preset ) +
                      ": there is no policy to ask";
            return false;
        }
        plan.relevanceIntervalUs = 0;
        plan.values.Unset( DRN_PLANVALUE_GRID_RELEVANCE_US );
    }
    return true;
}


UInt32
CDRNPlanBuilder::GetTransfersConnection( const CDRNPlanSettings& settings, const TDRNLinkPlanVector& links )
{GUCEF_TRACE;

    return FindConnection( links, settings.transfersConnection );
}


UInt32
CDRNPlanBuilder::FindConnection( const TDRNLinkPlanVector& links, const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString& wanted = name.IsNULLOrEmpty() ? CDRNConnectionSettings::MainConnectionName : name;
    for ( UInt32 i=0; i<links.size(); ++i )
        if ( links[ i ].name == wanted )
            return i;
    return DRN_INVALID_INDEX;
}


void
CDRNPlanBuilder::Negotiate( UInt32 localFeatures, UInt8 peerMinor, UInt32 peerFeatures, CDRNLinkPlan& plan )
{GUCEF_TRACE;

    plan.peerMinor = peerMinor;
    plan.features = peerMinor >= DRN_PROTOCOL_MINOR_LINK_FEATURES ? localFeatures & peerFeatures : DRN_FEATURE_NONE;
}


void
CDRNPlanBuilder::GetAgreementHash( const TDRNLinkPlanVector& links, UInt8* hash )
{GUCEF_TRACE;

    typedef GUCEF::map< CORE::CString, UInt32 > TNameMap;
    TNameMap byName;
    for ( UInt32 i=0; i<links.size(); ++i )
        byName[ links[ i ].name ] = i;

    CORE::CDynamicBuffer buffer;
    CDRNWireWriter writer( buffer );
    writer.WriteVarUInt32( (UInt32) links.size() );
    for ( TNameMap::const_iterator i = byName.begin(); i != byName.end(); ++i )
    {
        const CDRNLinkPlan& link = links[ (*i).second ];
        writer.WriteString( link.name );
        writer.WriteUInt8( (UInt8) link.topology );
        writer.WriteString( link.channel );

        GUCEF::set< CORE::CString > yieldsTo;
        for ( UInt32 n=0; n<link.yieldTo.size(); ++n )
            yieldsTo.insert( links[ link.yieldTo[ n ] ].name );
        writer.WriteVarUInt32( (UInt32) yieldsTo.size() );
        for ( GUCEF::set< CORE::CString >::const_iterator n = yieldsTo.begin(); n != yieldsTo.end(); ++n )
            writer.WriteString( *n );
    }
    CDRNCrypto::Sha256( buffer.GetConstBufferPtr(), writer.GetOffset(), hash );
}


/** One line per value that is set; a limit of 0 is none */
static void
AppendValues( CORE::CString& text, const CDRNPlanValues& values, const CORE::CString& preset )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<DRN_PLANVALUE_COUNT; ++i )
    {
        const TDRNPlanValue id = (TDRNPlanValue) i;
        if ( !values.IsSet( id ) )
            continue;
        text += "  " + ValueText( values, id, preset );
        const bool isLimit = DRN_PLANVALUE_MAX_BYTES_PER_SECOND == id || DRN_PLANVALUE_MAX_BYTES_PER_TICK == id ||
                             DRN_PLANVALUE_FIXED_BYTES_PER_SECOND == id || DRN_PLANVALUE_STATE_BYTES_PER_SECOND == id ||
                             DRN_PLANVALUE_GRID_BYTES_PER_TICK == id || DRN_PLANVALUE_GRID_BYTES_PER_SECOND == id;
        if ( isLimit && 0 == values.GetNumber( id, 0 ) )
            text += " no limit";
        text += "\n";
    }
}


CORE::CString
CDRNPlanBuilder::DescribePlan( const TDRNLinkPlanVector& links, const TDRNGridPlanVector& grids )
{GUCEF_TRACE;

    CORE::CString text;
    CORE::CString preset;
    for ( UInt32 i=0; i<links.size(); ++i )
    {
        const CDRNLinkPlan& link = links[ i ];
        preset = link.preset;
        text += "connection \"" + link.name + "\": machinery " + link.machinery + ", controller " + link.controller + "\n";
        if ( !link.preset.IsNULLOrEmpty() )
            text += "  preset " + link.preset + "\n";
        if ( DRN_CONNECTIONOPEN_AT_JOIN == link.open )
            text += "  opened at the join";
        else
        if ( 0 != link.closeAfterIdleUs )
            text += "  opened on demand, closed after " + CORE::ToString( link.closeAfterIdleUs / 1000 ) + " ms without use";
        else
            text += "  opened on demand";
        text += DRN_CONNECTIONTOPOLOGY_DIRECT == link.topology ? ", directly between members" : ", topology of the session";
        text += ", channel " + ( link.channel.IsNULLOrEmpty() ? CORE::CString( "of the session" ) : link.channel ) + "\n";
        text += "  yields to ";
        if ( link.yieldTo.empty() )
            text += "nobody";
        for ( UInt32 n=0; n<link.yieldTo.size(); ++n )
        {
            if ( 0 != n )
                text += ", ";
            if ( link.yieldTo[ n ] < links.size() )
                text += "\"" + links[ link.yieldTo[ n ] ].name + "\"";
        }
        if ( link.carriesTransfers )
            text += "; carries the transfers";
        text += "\n";
        if ( 0 != link.peerMinor )
        {
            text += "  peer: protocol minor " + CORE::ToString( (UInt32) link.peerMinor ) + ", features in common " +
                    CORE::ToString( link.features ) + "\n";
        }
        AppendValues( text, link.values, link.preset );
        if ( !link.warnings.IsNULLOrEmpty() )
            text += "  warnings:\n" + link.warnings;
    }
    for ( UInt32 i=0; i<grids.size(); ++i )
    {
        const CDRNGridPlan& grid = grids[ i ];
        text += "grid \"" + grid.name + "\": machinery " + grid.machinery;
        if ( grid.connection < links.size() )
            text += ", connection \"" + links[ grid.connection ].name + "\"";
        if ( grid.sendClass >= 0 && grid.sendClass < DRN_SENDCLASS_COUNT )
            text += CORE::CString( ", send class " ) + SendClassNames[ grid.sendClass ];
        text += "\n  values of ";
        text += CORE::DATATABLE_TYPE_UNSUPPORTED != grid.valueType ? CORE::CString( "type " ) + CORE::DataTableLogicalTypeToString( grid.valueType ) : CORE::CString( "any type" );
        if ( !grid.quantisation.IsFull() )
            text += ", quantised";
        text += grid.reliable ? ", reliable" : ", unreliable";
        text += ", room for " + CORE::ToString( grid.capacity ) + " keys and " + CORE::ToString( grid.maxSubscribers ) + " subscribers";
        text += grid.relevance ? ", relevance on\n" : ", relevance off\n";
        AppendValues( text, grid.values, preset );
    }
    return text;
}


}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
