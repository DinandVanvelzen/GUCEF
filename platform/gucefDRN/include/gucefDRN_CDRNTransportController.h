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

#ifndef GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H
#define GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H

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
 *  For channels whose transport controls congestion itself: sends as long as little waits in the transport, so that what
 *  is urgent does not wait behind it: about what it sends within the allowed queue. Needs OnTransportQueue() every pass
 */
class GUCEF_DRN_EXPORT_CPP CDRNTransportController : public CIDRNCongestionController
{
    public:

    static const CORE::CString ControllerName;     /**< "transport" */

    CDRNTransportController( void );

    virtual ~CDRNTransportController();

    virtual const CORE::CString& GetControllerName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Start( UInt64 now, const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void ApplyPlan( const CDRNLinkPlan& plan ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetAllowedQueue( UInt32 allowedQueueUs ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SetPacketSize( UInt32 maxPacketSize ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPacketSent( UInt64 now, UInt32 size, UInt64 bytesInFlight, bool senderIsIdle ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnAcknowledged( const CDRNDeliverySample& sample ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPersistentLoss( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnPathChanged( UInt64 now ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnTransportQueue( UInt64 now, UInt32 queuedBytes ) GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetSendRate( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetMaxBytesInFlight( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt64 GetBandwidth( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual UInt32 GetBaseDelay( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual const char* GetStateName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    void UpdateLimit( void );

    UInt32 m_allowedQueueUs;
    UInt32 m_queuedBytes;
    UInt32 m_limitBytes;            /**< what may wait in the transport */
    UInt64 m_bytesPerSecond;        /**< how fast it sends, 0 = not known */
    UInt64 m_spanStart;             /**< of the measurement of that */
    UInt64 m_spanQueuedBytes;
    UInt64 m_spanSentBytes;
    bool m_spanRanDry;
    UInt32 m_baseDelayUs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNTRANSPORTCONTROLLER_H ? */
