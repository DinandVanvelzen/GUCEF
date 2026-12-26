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

#include "gucefDRN_CDRNLinkPlan.h"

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

CDRNLinkPlan::CDRNLinkPlan( void )
    : m_connection( 0 )
    , m_name( "main" )
    , m_machinery( "balanced" )
    , m_controller( "model" )
    , m_channel()
    , m_preset()
    , m_carriesTransfers( true )
    , m_warnings()
    , m_open( DRN_CONNECTIONOPEN_AT_JOIN )
    , m_topology( DRN_CONNECTIONTOPOLOGY_AS_SESSION )
    , m_closeAfterIdleUs( 0 )
    , m_priority( 0 )
    , m_yieldTo()
    , m_ackDelayUs( 2000 )
    , m_ackEveryPackets( 16 )
    , m_minRetransmitTimeoutUs( 50000 )
    , m_allowedQueueUs( 25000 )
    , m_collectDelayUs( 0 )
    , m_redundancy( 0 )
    , m_linkTimeoutUs( 10000000 )
    , m_echoIntervalUs( 250000 )
    , m_maxBytesPerSecond( DRN_UNLIMITED )
    , m_maxBytesPerTick( DRN_UNLIMITED )
    , m_fixedBytesPerSecond( DRN_UNLIMITED )
    , m_maxProbeIntervalUs( 500000 )
    , m_probeFromOldest( false )
    , m_steadyProbingUs( 0 )
    , m_maxStateBytesPerSecond( DRN_UNLIMITED )
    , m_leastLatencyBytesPerSecond( 20000 )
    , m_initialPackets( 10 )
    , m_maxPacketSize( DRN_DEFAULT_DATAGRAM_SIZE )
    , m_packetOverhead( 44 )
    , m_peerMessagesPerSecond( 0 )
    , m_peerBytesPerSecond( 0 )
    , m_peerFragmentGroups( 0 )
    , m_peerFragmentBytes( 0 )
    , m_transportIsReliable( false )
    , m_firstSequence( 1 )
    , m_startBytesPerSecond( 0 )
    , m_startBaseDelayUs( 0 )
    , m_peerMinor( 0 )
    , m_features( DRN_FEATURE_NONE )
    , m_values()
{GUCEF_TRACE;

    m_classWeights[ DRN_SENDCLASS_CONTROL ] = 0;
    m_classWeights[ DRN_SENDCLASS_INTERACTIVE ] = 4;
    m_classWeights[ DRN_SENDCLASS_STATE ] = 8;
    m_classWeights[ DRN_SENDCLASS_BACKGROUND ] = 1;
}

/*-------------------------------------------------------------------------*/

/** 0 stands for no limit in the settings */
static UInt64
LimitOf( UInt64 value )
{GUCEF_TRACE;

    return 0 != value ? value : DRN_UNLIMITED;
}

/*-------------------------------------------------------------------------*/

void
CDRNLinkPlan::ApplyValues( void )
{GUCEF_TRACE;

    m_controller = m_values.GetText( DRN_PLANVALUE_CONTROLLER, m_controller );
    m_ackDelayUs = (UInt32) m_values.GetNumber( DRN_PLANVALUE_ACK_DELAY_US, m_ackDelayUs );
    m_ackEveryPackets = (UInt32) m_values.GetNumber( DRN_PLANVALUE_ACK_EVERY_PACKETS, m_ackEveryPackets );
    m_minRetransmitTimeoutUs = (UInt32) m_values.GetNumber( DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, m_minRetransmitTimeoutUs );
    m_allowedQueueUs = (UInt32) m_values.GetNumber( DRN_PLANVALUE_ALLOWED_QUEUE_US, m_allowedQueueUs );
    m_collectDelayUs = (UInt32) m_values.GetNumber( DRN_PLANVALUE_COLLECT_DELAY_US, m_collectDelayUs );
    m_redundancy = (UInt32) m_values.GetNumber( DRN_PLANVALUE_REDUNDANCY, m_redundancy );
    m_linkTimeoutUs = m_values.GetNumber( DRN_PLANVALUE_LINK_TIMEOUT_US, m_linkTimeoutUs );
    m_echoIntervalUs = m_values.GetNumber( DRN_PLANVALUE_ECHO_INTERVAL_US, m_echoIntervalUs );
    m_maxPacketSize = (UInt32) m_values.GetNumber( DRN_PLANVALUE_MAX_PACKET_SIZE, m_maxPacketSize );
    m_maxBytesPerSecond = LimitOf( m_values.GetNumber( DRN_PLANVALUE_MAX_BYTES_PER_SECOND, m_maxBytesPerSecond ) );
    m_maxBytesPerTick = LimitOf( m_values.GetNumber( DRN_PLANVALUE_MAX_BYTES_PER_TICK, m_maxBytesPerTick ) );
    m_fixedBytesPerSecond = LimitOf( m_values.GetNumber( DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, m_fixedBytesPerSecond ) );
    m_maxProbeIntervalUs = (UInt32) m_values.GetNumber( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, m_maxProbeIntervalUs );
    m_steadyProbingUs = (UInt32) m_values.GetNumber( DRN_PLANVALUE_STEADY_PROBING_US, m_steadyProbingUs );
    if ( m_values.IsSet( DRN_PLANVALUE_PROBE_FROM_OLDEST ) )
        CDRNPlanValues::ParseFlag( m_values.GetText( DRN_PLANVALUE_PROBE_FROM_OLDEST, CORE::CString::Empty ), m_probeFromOldest );
    m_maxStateBytesPerSecond = LimitOf( m_values.GetNumber( DRN_PLANVALUE_STATE_BYTES_PER_SECOND, m_maxStateBytesPerSecond ) );
    m_leastLatencyBytesPerSecond = m_values.GetNumber( DRN_PLANVALUE_LEAST_LATENCY_BYTES, m_leastLatencyBytesPerSecond );
    m_initialPackets = (UInt32) m_values.GetNumber( DRN_PLANVALUE_INITIAL_PACKETS, m_initialPackets );
    m_classWeights[ DRN_SENDCLASS_INTERACTIVE ] = (UInt32) m_values.GetNumber( DRN_PLANVALUE_WEIGHT_INTERACTIVE, m_classWeights[ DRN_SENDCLASS_INTERACTIVE ] );
    m_classWeights[ DRN_SENDCLASS_STATE ] = (UInt32) m_values.GetNumber( DRN_PLANVALUE_WEIGHT_STATE, m_classWeights[ DRN_SENDCLASS_STATE ] );
    m_classWeights[ DRN_SENDCLASS_BACKGROUND ] = (UInt32) m_values.GetNumber( DRN_PLANVALUE_WEIGHT_BACKGROUND, m_classWeights[ DRN_SENDCLASS_BACKGROUND ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkPlan::HasFeature( UInt32 feature ) const
{GUCEF_TRACE;

    return feature == ( m_features & feature );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
