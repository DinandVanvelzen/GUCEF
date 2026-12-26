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

#ifndef GUCEF_DRN_CDRNPATHBUDGET_H
#define GUCEF_DRN_CDRNPATHBUDGET_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#include "gucefDRN_CIDRNCongestionController.h"
#define GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#endif /* GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H ? */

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
 *  What the connections between two members may send over the one path they share: one congestion controller, one allowed
 *  queue. A connection of priority 0 goes first; one with a higher number gets what those below it leave, but never less
 *  than DRN_MIN_PACKETS_PER_ROUND packets per round trip or an eighth of the rate of the path, whichever is less. Those
 *  that go first leave this much, so that all together keep to the rate. A link that shares its path with nobody has a budget of its own
 *  with one connection.
 *
 *  Connections that take another route, but may share the line at one of its ends, are known here by their delay only
 *  (sameRoute false): what yields to them slows down step by step while their delay is above their allowed queue, and
 *  gets faster again when it is not, or when they are quiet.
 *
 *  The links that share a budget belong to the same node and thread.
 */
class GUCEF_DRN_EXPORT_CPP CDRNPathBudget
{
    public:

    CDRNPathBudget( void );

    ~CDRNPathBudget();

    /** Begins with a path and without connections. The controller has been started */
    void Reset( const CIDRNCongestionControllerPtr& controller );

    /** NULL before Reset() */
    CIDRNCongestionController* GetController( void );
    const CIDRNCongestionController* GetController( void ) const;

    /**
     *  @param priority 0 goes first
     *  @param maxBytesPerSecond a limit of its own, DRN_UNLIMITED = none
     *  @param allowedQueueUs the queueing delay it can bear; that of the most sensitive active connection counts for the path
     *  @param sameRoute false: it takes another route and is watched only
     *  @return the index for the other calls, used again after RemoveConnection()
     */
    UInt32 AddConnection( UInt32 priority, UInt64 maxBytesPerSecond, UInt32 allowedQueueUs, bool sameRoute );

    void RemoveConnection( UInt32 connection );

    /** The values of a connection changed while running. Has to follow an ApplyPlan() of the controller, which knows its own plan only */
    void SetConnectionLimits( UInt32 connection, UInt64 maxBytesPerSecond, UInt32 allowedQueueUs );

    /** Whether the connection has anything to send, once per pass: what a quiet one does not use goes to the others */
    void SetActive( UInt32 connection, UInt64 now, bool active );

    /**
     *  Every packet that leaves, also one that wants no acknowledgement: it takes its part of the rate
     *  @param bytesInFlight of this connection, this packet included if it wants an acknowledgement
     */
    void OnPacketSent( UInt32 connection, UInt64 now, UInt32 size, UInt64 bytesInFlight, bool senderIsIdle );

    void OnAcknowledged( UInt32 connection, const CDRNDeliverySample& sample );

    /** A round trip time measured on a connection, also on one of another route */
    void OnDelay( UInt32 connection, UInt64 now, UInt32 rttUs );

    void OnPersistentLoss( UInt32 connection, UInt64 now );

    /** The connections of the same route have another path from here on */
    void OnPathChanged( UInt64 now );

    /** Bytes per second for this connection at this moment, DRN_UNLIMITED = no limit */
    UInt64 GetSendRate( UInt32 connection, UInt64 now ) const;

    /** What this connection may have on its way, DRN_UNLIMITED = no limit. A packet may leave as long as less than this is on its way */
    UInt64 GetMaxBytesInFlight( UInt32 connection ) const;

    /** Whether a connection that goes before this one sends over the route, or did a moment ago */
    bool IsBehindOthers( UInt32 connection ) const;

    /** Of all connections of the route together */
    UInt64 GetBytesInFlight( void ) const;

    private:

    class CConnection
    {
        public:
        bool used;
        bool sameRoute;
        bool active;                /**< has something to send, or had a moment ago */
        bool hasMore;               /**< more waited than it was allowed to send */
        UInt32 priority;
        UInt64 maxBytesPerSecond;
        UInt32 allowedQueueUs;
        UInt64 activeTime;          /**< when it had something to send last */
        UInt64 bytesInFlight;
        UInt64 acknowledgedTime;
        UInt64 waitingSince;        /**< the last acknowledgement, or the first packet that left after everything was */
        UInt32 rttUs;
        UInt32 minRttUs;            /**< of this span of time and of the one before */
        UInt32 previousMinRttUs;
        UInt64 minRttTime;          /**< when the span began */
        UInt64 windowStart;         /**< of the measurement of what it sends */
        UInt64 windowBytes;
        UInt64 bytesPerSecond;      /**< in the window before */

        CConnection( void );
    };

    /** What had been delivered over the path at a time */
    class CDelivered
    {
        public:
        UInt64 time;
        UInt64 bytes;

        CDelivered( void );
    };

    typedef GUCEF::vector< CConnection > TConnectionVector;

    static const UInt32 MaxDelivered = 64;
    static const UInt32 FullShare = 1024;

    CDRNPathBudget( const CDRNPathBudget& src );
    CDRNPathBudget& operator=( const CDRNPathBudget& src );

    void Refresh( UInt64 now );
    void ForgetDelivered( void );
    void UpdateAllowedQueue( void );
    void UpdateQueueShared( void );
    bool IsYielding( const CConnection& connection ) const;
    UInt64 GetCountedBytes( const CConnection& connection ) const;
    UInt64 GetFloor( const CConnection& connection, UInt64 pathRate ) const;
    UInt64 GetUsedRate( const CConnection& connection, UInt64 now ) const;
    void OnDelivered( UInt32 connection, const CDRNDeliverySample& sample, CDRNDeliverySample& pathSample );

    CIDRNCongestionControllerPtr m_controller;
    TConnectionVector m_connections;
    UInt32 m_sameRouteCount;
    bool m_isShared;                /**< several connections had the route: what they deliver is counted together from then on */
    UInt32 m_yieldShare;            /**< the part, in 1/1024, that is left to those that yield to a connection of another route */
    UInt32 m_yieldPriority;         /**< of the connection they yield to */
    UInt64 m_yieldTime;             /**< when the share changed last */
    UInt64 m_yieldDelayTime;        /**< of the last delay it was judged by */
    UInt64 m_acknowledgedTime;      /**< the last acknowledgement on any connection of the route */
    UInt64 m_deliveredBytes;        /**< over the path in all */
    CDelivered m_delivered[ MaxDelivered ];     /**< in a ring */
    UInt32 m_deliveredCount;
    UInt32 m_deliveredNewest;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNPATHBUDGET_H ? */
