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

#ifndef GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H
#define GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#include "gucefDRN_CDRNDeliverySample.h"
#define GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#endif /* GUCEF_DRN_CDRNDELIVERYSAMPLE_H ? */

#ifndef GUCEF_DRN_CDRNLINKPLAN_H
#include "gucefDRN_CDRNLinkPlan.h"
#define GUCEF_DRN_CDRNLINKPLAN_H
#endif /* GUCEF_DRN_CDRNLINKPLAN_H ? */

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
 *  Decides how much a path gets: a rate, and a limit of what is on its way. Works on the numbers it is given: it has no
 *  clock, timer or lock. One object per path; connections that share a path share it through CDRNPathBudget.
 *
 *  Made by name with CDRNGlobal::GetCongestionControllerFactory(): "model", "fixed", "transport", "none" or that of a
 *  plugin. Start() comes first, the calls after it are made by one thread at a time. None of them allocates.
 */
class GUCEF_DRN_EXPORT_CPP CIDRNCongestionController
{
    public:

    CIDRNCongestionController( void );

    virtual ~CIDRNCongestionController();

    /** The name it is registered under */
    virtual const CORE::CString& GetControllerName( void ) const = 0;

    /**
     *  Begins with a new path. What it reads of the plan: fixedBytesPerSecond, allowedQueueUs, initialPackets,
     *  maxPacketSize, startBytesPerSecond and startBaseDelayUs
     */
    virtual void Start( UInt64 now, const CDRNLinkPlan& plan ) = 0;

    /** Values of the plan changed while running; what was measured stays */
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) = 0;

    /** The delay the path may get in its queues, that of the most sensitive connection on it, in microseconds */
    virtual void SetAllowedQueue( UInt32 allowedQueueUs ) = 0;

    /**
     *  Whether several connections send over the path and one that sends less bears the queue of the one that sends most, although
     *  it is as sensitive or more so. A queue that is made to find out more about the path is not only to the cost of its maker then.
     *  Does nothing unless it is overridden
     */
    virtual void SetQueueShared( bool isShared );

    /** The size of a full packet changed */
    virtual void SetPacketSize( UInt32 maxPacketSize ) = 0;

    /**
     *  A packet leaves, also one that wants no acknowledgement
     *  @param bytesInFlight of the whole path, this packet included if it wants an acknowledgement
     *  @param senderIsIdle less waited to be sent than was allowed
     */
    virtual void OnPacketSent( UInt64 now, UInt32 size, UInt64 bytesInFlight, bool senderIsIdle ) = 0;

    /** An acknowledgement arrived, or packets were declared lost (a sample with bytesLost only) */
    virtual void OnAcknowledged( const CDRNDeliverySample& sample ) = 0;

    /** Nothing was acknowledged for three probe timeouts */
    virtual void OnPersistentLoss( UInt64 now ) = 0;

    /** Another path from here on: other relay, direct link, new address */
    virtual void OnPathChanged( UInt64 now ) = 0;

    /** Channels whose transport controls congestion: what waits in it (CIDRNChannel::GetQueuedSendBytes()), once per pass */
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) = 0;

    /** Bytes per second, DRN_UNLIMITED = no limit, 0 = nothing at this moment. Asked once per pass and not per packet */
    virtual UInt64 GetSendRate( void ) const = 0;

    /**
     *  DRN_UNLIMITED = no limit. A packet may leave as long as less than this is on its way: who waits until the packet fits
     *  under it sends next to nothing where the limit is a few packets
     */
    virtual UInt64 GetMaxBytesInFlight( void ) const = 0;

    /** The bandwidth measured in bytes per second, 0 = not known */
    virtual UInt64 GetBandwidth( void ) const = 0;

    /** Whether GetBandwidth() says what the path carries, and not only what was sent so far. It is known unless this is overridden */
    virtual bool IsPathMeasured( void ) const;

    /** The round trip time of the path with empty queues in microseconds, 0 = not known */
    virtual UInt32 GetBaseDelay( void ) const = 0;

    /** What it is doing, for telemetry */
    virtual const char* GetStateName( void ) const = 0;

    private:

    CIDRNCongestionController( const CIDRNCongestionController& src );
    CIDRNCongestionController& operator=( const CIDRNCongestionController& src );
};

/*-------------------------------------------------------------------------*/

typedef CORE::CTSharedPtr< CIDRNCongestionController, MT::CMutex >                         CIDRNCongestionControllerPtr;
typedef CORE::CTAbstractFactory< CORE::CString, CIDRNCongestionController, MT::CMutex >    CDRNCongestionControllerFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CIDRNCONGESTIONCONTROLLER_H ? */
