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
    : connection( 0 )
    , name( "main" )
    , machinery( "balanced" )
    , controller( "model" )
    , channel()
    , preset()
    , carriesTransfers( true )
    , warnings()
    , open( DRN_CONNECTIONOPEN_AT_JOIN )
    , topology( DRN_CONNECTIONTOPOLOGY_AS_SESSION )
    , closeAfterIdleUs( 0 )
    , priority( 0 )
    , yieldTo()
    , ackDelayUs( 2000 )
    , ackEveryPackets( 16 )
    , minRetransmitTimeoutUs( 50000 )
    , allowedQueueUs( 25000 )
    , collectDelayUs( 0 )
    , redundancy( 0 )
    , linkTimeoutUs( 10000000 )
    , echoIntervalUs( 250000 )
    , maxBytesPerSecond( DRN_UNLIMITED )
    , maxBytesPerTick( DRN_UNLIMITED )
    , fixedBytesPerSecond( DRN_UNLIMITED )
    , maxProbeIntervalUs( 500000 )
    , probeFromOldest( false )
    , steadyProbingUs( 0 )
    , maxStateBytesPerSecond( DRN_UNLIMITED )
    , leastLatencyBytesPerSecond( 20000 )
    , initialPackets( 10 )
    , maxPacketSize( DRN_DEFAULT_DATAGRAM_SIZE )
    , packetOverhead( 44 )
    , peerMessagesPerSecond( 0 )
    , peerBytesPerSecond( 0 )
    , peerFragmentGroups( 0 )
    , peerFragmentBytes( 0 )
    , transportIsReliable( false )
    , firstSequence( 1 )
    , startBytesPerSecond( 0 )
    , startBaseDelayUs( 0 )
    , peerMinor( 0 )
    , features( DRN_FEATURE_NONE )
    , values()
{GUCEF_TRACE;

    classWeights[ DRN_SENDCLASS_CONTROL ] = 0;
    classWeights[ DRN_SENDCLASS_INTERACTIVE ] = 4;
    classWeights[ DRN_SENDCLASS_STATE ] = 8;
    classWeights[ DRN_SENDCLASS_BACKGROUND ] = 1;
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

    controller = values.GetText( DRN_PLANVALUE_CONTROLLER, controller );
    ackDelayUs = (UInt32) values.GetNumber( DRN_PLANVALUE_ACK_DELAY_US, ackDelayUs );
    ackEveryPackets = (UInt32) values.GetNumber( DRN_PLANVALUE_ACK_EVERY_PACKETS, ackEveryPackets );
    minRetransmitTimeoutUs = (UInt32) values.GetNumber( DRN_PLANVALUE_MIN_RETRANSMIT_TIMEOUT_US, minRetransmitTimeoutUs );
    allowedQueueUs = (UInt32) values.GetNumber( DRN_PLANVALUE_ALLOWED_QUEUE_US, allowedQueueUs );
    collectDelayUs = (UInt32) values.GetNumber( DRN_PLANVALUE_COLLECT_DELAY_US, collectDelayUs );
    redundancy = (UInt32) values.GetNumber( DRN_PLANVALUE_REDUNDANCY, redundancy );
    linkTimeoutUs = values.GetNumber( DRN_PLANVALUE_LINK_TIMEOUT_US, linkTimeoutUs );
    echoIntervalUs = values.GetNumber( DRN_PLANVALUE_ECHO_INTERVAL_US, echoIntervalUs );
    maxPacketSize = (UInt32) values.GetNumber( DRN_PLANVALUE_MAX_PACKET_SIZE, maxPacketSize );
    maxBytesPerSecond = LimitOf( values.GetNumber( DRN_PLANVALUE_MAX_BYTES_PER_SECOND, maxBytesPerSecond ) );
    maxBytesPerTick = LimitOf( values.GetNumber( DRN_PLANVALUE_MAX_BYTES_PER_TICK, maxBytesPerTick ) );
    fixedBytesPerSecond = LimitOf( values.GetNumber( DRN_PLANVALUE_FIXED_BYTES_PER_SECOND, fixedBytesPerSecond ) );
    maxProbeIntervalUs = (UInt32) values.GetNumber( DRN_PLANVALUE_MAX_PROBE_INTERVAL_US, maxProbeIntervalUs );
    steadyProbingUs = (UInt32) values.GetNumber( DRN_PLANVALUE_STEADY_PROBING_US, steadyProbingUs );
    if ( values.IsSet( DRN_PLANVALUE_PROBE_FROM_OLDEST ) )
        CDRNPlanValues::ParseFlag( values.GetText( DRN_PLANVALUE_PROBE_FROM_OLDEST, CORE::CString::Empty ), probeFromOldest );
    maxStateBytesPerSecond = LimitOf( values.GetNumber( DRN_PLANVALUE_STATE_BYTES_PER_SECOND, maxStateBytesPerSecond ) );
    leastLatencyBytesPerSecond = values.GetNumber( DRN_PLANVALUE_LEAST_LATENCY_BYTES, leastLatencyBytesPerSecond );
    initialPackets = (UInt32) values.GetNumber( DRN_PLANVALUE_INITIAL_PACKETS, initialPackets );
    classWeights[ DRN_SENDCLASS_INTERACTIVE ] = (UInt32) values.GetNumber( DRN_PLANVALUE_WEIGHT_INTERACTIVE, classWeights[ DRN_SENDCLASS_INTERACTIVE ] );
    classWeights[ DRN_SENDCLASS_STATE ] = (UInt32) values.GetNumber( DRN_PLANVALUE_WEIGHT_STATE, classWeights[ DRN_SENDCLASS_STATE ] );
    classWeights[ DRN_SENDCLASS_BACKGROUND ] = (UInt32) values.GetNumber( DRN_PLANVALUE_WEIGHT_BACKGROUND, classWeights[ DRN_SENDCLASS_BACKGROUND ] );
}

/*-------------------------------------------------------------------------*/

bool
CDRNLinkPlan::HasFeature( UInt32 feature ) const
{GUCEF_TRACE;

    return feature == ( features & feature );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
