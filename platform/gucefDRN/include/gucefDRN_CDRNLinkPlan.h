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

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#define GUCEF_DRN_CDRNLINKPLAN_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CDRNPLANVALUES_H
#include "gucefDRN_CDRNPlanValues.h"
#define GUCEF_DRN_CDRNPLANVALUES_H
#endif /* GUCEF_DRN_CDRNPLANVALUES_H ? */

#ifndef GUCEF_DRN_CDRNCONNECTIONSETTINGS_H
#include "gucefDRN_CDRNConnectionSettings.h"
#define GUCEF_DRN_CDRNCONNECTIONSETTINGS_H
#endif /* GUCEF_DRN_CDRNCONNECTIONSETTINGS_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

#ifndef GUCEF_DRN_DRNPROTOCOL_H
#include "gucefDRN_DRNProtocol.h"
#define GUCEF_DRN_DRNPROTOCOL_H
#endif /* GUCEF_DRN_DRNPROTOCOL_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  How one connection works, decided at setup by CDRNPlanBuilder. The parts of the link read these members, which are in
 *  the units they work in; names are for messages and for the factories only.
 */
class GUCEF_DRN_EXPORT_CPP CDRNLinkPlan
{
    public:

    UInt32 connection;                      /**< index of the connection in the session, 0 = "main" */
    CORE::CString name;                     /**< of the connection */
    CORE::CString machinery;
    CORE::CString controller;               /**< name of the congestion controller */
    CORE::CString channel;                  /**< channel type, empty = that of the session */
    CORE::CString preset;                   /**< the preset of the session, empty = none */
    bool carriesTransfers;                  /**< the transfers of files and resources go over this connection */
    CORE::CString warnings;                 /**< values far from what the machinery is made for, one per line */
    TDRNConnectionOpen open;
    TDRNConnectionTopology topology;
    UInt64 closeAfterIdleUs;                /**< 0 = never */
    UInt32 priority;                        /**< for CDRNPathBudget: 0 yields to nobody, a higher one yields to the lower ones */
    GUCEF::vector< UInt32 > yieldTo;        /**< indices of the connections that go first */

    UInt32 ackDelayUs;                      /**< see TDRNPlanValue for these */
    UInt32 ackEveryPackets;
    UInt32 minRetransmitTimeoutUs;
    UInt32 allowedQueueUs;
    UInt32 collectDelayUs;
    UInt32 redundancy;
    UInt64 linkTimeoutUs;
    UInt64 echoIntervalUs;
    UInt64 maxBytesPerSecond;               /**< DRN_UNLIMITED = no limit */
    UInt64 maxBytesPerTick;                 /**< DRN_UNLIMITED = no limit */
    UInt64 fixedBytesPerSecond;             /**< DRN_UNLIMITED = no limit */
    UInt32 maxProbeIntervalUs;
    bool probeFromOldest;
    UInt32 steadyProbingUs;                 /**< 0 = the time between two probes doubles at once */
    UInt64 maxStateBytesPerSecond;          /**< of grids and streams, DRN_UNLIMITED = no limit */
    UInt64 leastLatencyBytesPerSecond;      /**< what messages for others than files and streams may always send, 0 = nothing */
    UInt32 initialPackets;
    UInt32 classWeights[ DRN_SENDCLASS_COUNT ];     /**< control has none: it goes first */

    UInt32 maxPacketSize;                   /**< the budget of a packet before protection; 0 on a channel whose transport is a stream */
    UInt32 packetOverhead;                  /**< bytes a packet takes on the line beside its own: protection and the headers below; set by the link */
    UInt32 peerMessagesPerSecond;           /**< what the peer accepts, as both sides hold the same policy; 0 = no limit; set by the link */
    UInt32 peerBytesPerSecond;              /**< same */
    UInt32 peerFragmentGroups;              /**< same: messages of which only a part arrived */
    UInt32 peerFragmentBytes;               /**< same: the bytes of these messages */
    bool transportIsReliable;               /**< the channel never loses or reorders; set by the link */
    UInt32 firstSequence;                   /**< of the first packet, never 0; set by the link */
    UInt64 startBytesPerSecond;             /**< what is known of the path from before (CDRNPathMemory), 0 = nothing; set by the link */
    UInt32 startBaseDelayUs;                /**< same */
    UInt8 peerMinor;                        /**< what the peer announced, set by CDRNPlanBuilder::Negotiate() */
    UInt32 features;                        /**< DRN_FEATURE_*: what both sides have, set by CDRNPlanBuilder::Negotiate(); 0 = only what every node takes */

    CDRNPlanValues values;                  /**< what the members were made of, and where it came from */

    CDRNLinkPlan( void );

    /** Sets the members that have a value; values that are not set leave their member alone */
    void ApplyValues( void );

    bool HasFeature( UInt32 feature ) const;
};

/*-------------------------------------------------------------------------*/

typedef GUCEF::vector< CDRNLinkPlan > TDRNLinkPlanVector;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */
