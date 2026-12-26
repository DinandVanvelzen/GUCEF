/*
 *  gucefDRN_TestApp: GUCEF test application for the DRN module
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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#include "TestDRNSimulatedPacket.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H
#include "TestDRNSimulatedPacketQueue.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETQUEUE_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#include "TestDRNSimulatedPacketFilter.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKETFILTER_H ? */

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#include "TestDRNSimulatedRandom.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDRANDOM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  One direction of a network path in simulated time: a line with a rate, a queue in front of it that drops what does not
 *  fit, a delay behind it, and random loss. Any number of flows share it. The same calls give the same result in every run.
 *
 *  A packet passes the filters in the order they were added, the line of its flow when it has one, the random loss, the
 *  queue, the line and the delay. Times are microseconds, given by the caller and never going back. After warming up
 *  nothing allocates.
 */
class CSimulatedBottleneck
{
    public:

    /** What a flow sent and what became of it */
    class CFlowStats
    {
        public:
        UInt64 packetsSent;
        UInt64 bytesSent;
        UInt64 packetsLost;             /**< by random loss */
        UInt64 packetsFiltered;         /**< stopped by a filter */
        UInt64 packetsDropped;          /**< the queue was full */
        UInt64 packetsReceived;
        UInt64 bytesReceived;
        UInt64 packetsInterrupted;      /**< sent while the line was down */
        UInt64 packetsDroppedOwnLine;   /**< of packetsDropped, by the queue of the line of the flow */
        UInt64 packetsDuplicated;       /**< copies made, they also count as received */

        CFlowStats( void );
    };

    CSimulatedBottleneck( void );

    ~CSimulatedBottleneck();

    /**
     *  May be called again while packets are on their way: those keep the times they have
     *  @param bytesPerSecond 0 = no limit
     *  @param delayUs from the end of the line to the receiver
     *  @param queueBytes what may wait before the line, 0 = no limit
     *  @param lossRate 0 to 1
     */
    void Configure( UInt64 bytesPerSecond, UInt32 delayUs, UInt32 queueBytes, Float64 lossRate );

    void SetSeed( UInt32 seed );

    /** @param filter not owned, outlives the use of this object */
    void AddFilter( CSimulatedPacketFilter& filter );

    /**
     *  A line of its own in front of the shared one, for a flow: a sender with its own uplink
     *  @param bytesPerSecond 0 = no limit
     *  @param delayUs from the end of this line to the shared one
     *  @param queueBytes what may wait before this line, 0 = no limit
     */
    void SetAccessLine( UInt32 flow, UInt64 bytesPerSecond, UInt32 delayUs, UInt32 queueBytes );

    /**
     *  As Configure() at that time, but what still waits for the line goes on at the new rate. What has left the line keeps
     *  its delay. The calls, AddInterruption() included, are made in the order of their times
     */
    void AddChange( UInt64 atTime, UInt64 bytesPerSecond, UInt32 delayUs, UInt32 queueBytes, Float64 lossRate );

    /**
     *  For a time the shared line does not work
     *  @param holds true: nothing leaves the line, what waits goes on afterwards. false: what reaches the line is lost
     */
    void AddInterruption( UInt64 atTime, UInt64 durationUs, bool holds );

    void Send( UInt64 now, UInt32 flow, const void* data, UInt32 size, UInt8 packetKind = DRN::DRN_PACKETKIND_AEAD, UInt64 from = 0, UInt64 to = 0 );

    /** The next packet that arrived until now, in the order of arrival; NULL = none. Valid until the next call to this object */
    const CSimulatedPacket* Receive( UInt64 now );

    /** When the next packet arrives, DRN_TIME_NEVER = none is on its way */
    UInt64 GetNextTime( void ) const;

    /** How long a packet sent now waits before the line is free */
    UInt32 GetQueueDelay( UInt64 now ) const;

    /** The longest wait of any packet since the last call */
    UInt32 TakeMaxQueueDelay( void );

    /** The flows get their numbers from the caller, 0 and up */
    const CFlowStats& GetStats( UInt32 flow );

    private:

    class CAccessLine
    {
        public:
        UInt64 bytesPerSecond;
        UInt64 lineFreeNs;
        UInt32 delayUs;
        UInt32 queueBytes;
        bool used;

        CAccessLine( void );
    };

    class CChange
    {
        public:
        UInt64 atTime;
        UInt64 durationUs;          /**< 0 = a change of the line, otherwise an interruption */
        UInt64 bytesPerSecond;
        UInt32 delayUs;
        UInt32 queueBytes;
        Float64 lossRate;
        bool holds;

        CChange( void );
    };

    typedef GUCEF::vector< CSimulatedPacket* > TPacketVector;
    typedef GUCEF::vector< CFlowStats > TStatsVector;
    typedef GUCEF::vector< CSimulatedPacketFilter* > TFilterVector;
    typedef GUCEF::vector< CAccessLine > TAccessLineVector;
    typedef GUCEF::vector< CChange > TChangeVector;

    CSimulatedBottleneck( const CSimulatedBottleneck& src );
    CSimulatedBottleneck& operator=( const CSimulatedBottleneck& src );

    CSimulatedPacket* GetFreePacket( void );
    void Advance( UInt64 now );
    void Apply( const CChange& change );
    void Retime( UInt64 fromNs, UInt64 oldRate, UInt64 newRate, UInt64 shiftNs );
    void EnterLine( UInt64 now, CSimulatedPacket* packet );

    UInt64 m_bytesPerSecond;
    UInt32 m_delayUs;
    UInt32 m_queueBytes;
    Float64 m_lossRate;
    CSimulatedRandom m_random;
    TFilterVector m_filters;
    CSimulatedPacketQueue m_approaching;    /**< on their way to the shared line */
    CSimulatedPacketQueue m_onTheirWay;
    TPacketVector m_free;
    CSimulatedPacket* m_received;       /**< what Receive() gave last */
    UInt64 m_lineFreeNs;                /**< in nanoseconds: a small packet takes less than a microsecond on a fast line */
    UInt32 m_maxQueueDelayUs;
    TStatsVector m_stats;
    TAccessLineVector m_accessLines;    /**< by flow */
    TChangeVector m_changes;
    UInt32 m_nextChange;
    UInt64 m_downUntil;
    UInt64 m_holdUntilNs;
    UInt64 m_lastOrderedArrival;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */
