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

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#include "TestDRNSimulatedBottleneck.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDBOTTLENECK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

using namespace GUCEF;

/**
 *  A sender that always has data and controls its rate by loss, after CUBIC (RFC 9438): slow start, a window that is cut to
 *  0.7 on a loss, grows back along a cubic curve and at least as fast as the window of an additive increase would, and fast
 *  convergence. It does not send lost data again. Every packet is acknowledged by itself; a packet is lost when one sent
 *  three later is acknowledged, or after a timeout. The way back is a fixed delay without loss. Integer arithmetic only.
 *
 *  Its packets go into a CSimulatedBottleneck that other flows may share. The test hands it every packet of its flow that
 *  arrives, calls Pass() and lets the time go on to GetNextTime().
 */
class CSimulatedCubicFlow
{
    public:

    CSimulatedCubicFlow( void );

    /** @param packetSize at least 8 */
    void Start( UInt64 now, CSimulatedBottleneck& line, UInt32 flow, UInt32 packetSize, UInt32 ackDelayUs );

    /** Sends nothing anymore */
    void Stop( void );

    UInt32 GetFlow( void ) const;

    void OnDelivered( const CSimulatedPacket& packet );

    void Pass( UInt64 now );

    /** When a pass is due, DRN_TIME_NEVER = not before something arrives */
    UInt64 GetNextTime( void ) const;

    UInt64 GetCongestionWindow( void ) const;
    UInt64 GetBytesInFlight( void ) const;
    UInt64 GetBytesAcknowledged( void ) const;

    /** Times the window was cut because of loss */
    UInt32 GetCongestionEvents( void ) const;

    /** The window the last cut started from and when it was */
    UInt64 GetLastCutWindow( void ) const;
    UInt64 GetLastCutTime( void ) const;

    UInt32 GetTimeouts( void ) const;

    private:

    class CSent
    {
        public:
        UInt64 sendTime;
        bool done;
    };

    class CAck
    {
        public:
        UInt64 time;
        UInt64 sequence;
    };

    static UInt64 CubeRoot( UInt64 value );

    void OnAck( UInt64 ackTime, UInt64 sequence );
    void OnLoss( UInt64 now, UInt64 sequence );
    void Grow( UInt64 now );

    CSimulatedBottleneck* m_line;
    UInt32 m_flow;
    UInt32 m_packetSize;
    UInt32 m_ackDelayUs;
    bool m_running;
    GUCEF::vector< UInt8 > m_payload;
    GUCEF::vector< CSent > m_sent;          /**< a ring, by sequence; the size is a power of 2 */
    GUCEF::vector< CAck > m_acks;           /**< a ring, in the order of their times; the size is a power of 2 */
    UInt32 m_ackHead;
    UInt32 m_ackCount;
    UInt64 m_oldest;                        /**< the first sequence that is not settled */
    UInt64 m_next;
    UInt64 m_highestAcked;
    UInt64 m_recoveryEnd;                   /**< losses before this sequence belong to the last cut */
    UInt64 m_window;                        /**< the windows are in 1/65536 bytes */
    UInt64 m_threshold;
    UInt64 m_maxWindow;
    UInt64 m_friendlyWindow;
    UInt64 m_origin;
    UInt64 m_epochStart;
    UInt64 m_kMs;
    UInt64 m_rttUs;
    UInt64 m_bytesInFlight;
    UInt64 m_bytesAcked;
    UInt64 m_progressTime;
    UInt64 m_startTime;
    UInt64 m_lastCutWindow;
    UInt64 m_lastCutTime;
    UInt32 m_cuts;
    UInt32 m_timeouts;
};

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDCUBICFLOW_H ? */
