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

    UInt32 m_connection;                      /**< index of the connection in the session, 0 = "main" */
    CORE::CString m_name;                     /**< of the connection */
    CORE::CString m_machinery;
    CORE::CString m_controller;               /**< name of the congestion controller */
    CORE::CString m_channel;                  /**< channel type, empty = that of the session */
    CORE::CString m_preset;                   /**< the preset of the session, empty = none */
    bool m_carriesTransfers;                  /**< the transfers of files and resources go over this connection */
    CORE::CString m_warnings;                 /**< values far from what the machinery is made for, one per line */
    TDRNConnectionOpen m_open;
    TDRNConnectionTopology m_topology;
    UInt64 m_closeAfterIdleUs;                /**< 0 = never */
    UInt32 m_priority;                        /**< for CDRNPathBudget: 0 yields to nobody, a higher one yields to the lower ones */
    GUCEF::vector< UInt32 > m_yieldTo;        /**< indices of the connections that go first */

    UInt32 m_ackDelayUs;                      /**< see TDRNPlanValue for these */
    UInt32 m_ackEveryPackets;
    UInt32 m_minRetransmitTimeoutUs;
    UInt32 m_allowedQueueUs;
    UInt32 m_collectDelayUs;
    UInt32 m_redundancy;
    UInt64 m_linkTimeoutUs;
    UInt64 m_echoIntervalUs;
    UInt64 m_maxBytesPerSecond;               /**< DRN_UNLIMITED = no limit */
    UInt64 m_maxBytesPerTick;                 /**< DRN_UNLIMITED = no limit */
    UInt64 m_fixedBytesPerSecond;             /**< DRN_UNLIMITED = no limit */
    UInt32 m_maxProbeIntervalUs;
    bool m_probeFromOldest;
    UInt32 m_steadyProbingUs;                 /**< 0 = the time between two probes doubles at once */
    UInt64 m_maxStateBytesPerSecond;          /**< of grids and streams, DRN_UNLIMITED = no limit */
    UInt64 m_leastLatencyBytesPerSecond;      /**< what messages for others than files and streams may always send, 0 = nothing */
    UInt32 m_initialPackets;
    UInt32 m_classWeights[ DRN_SENDCLASS_COUNT ];     /**< control has none: it goes first */

    UInt32 m_maxPacketSize;                   /**< the budget of a packet before protection; 0 on a channel whose transport is a stream */
    UInt32 m_packetOverhead;                  /**< bytes a packet takes on the line beside its own: protection and the headers below; set by the link */
    UInt32 m_peerMessagesPerSecond;           /**< what the peer accepts, as both sides hold the same policy; 0 = no limit; set by the link */
    UInt32 m_peerBytesPerSecond;              /**< same */
    UInt32 m_peerFragmentGroups;              /**< same: messages of which only a part arrived */
    UInt32 m_peerFragmentBytes;               /**< same: the bytes of these messages */
    bool m_transportIsReliable;               /**< the channel never loses or reorders; set by the link */
    UInt32 m_firstSequence;                   /**< of the first packet, never 0; set by the link */
    UInt64 m_startBytesPerSecond;             /**< what is known of the path from before (CDRNPathMemory), 0 = nothing; set by the link */
    UInt32 m_startBaseDelayUs;                /**< same */
    UInt8 m_peerMinor;                        /**< what the peer announced, set by CDRNPlanBuilder::Negotiate() */
    UInt32 m_features;                        /**< DRN_FEATURE_*: what both sides have, set by CDRNPlanBuilder::Negotiate(); 0 = only what every node takes */

    CDRNPlanValues m_values;                  /**< what the members were made of, and where it came from */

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
