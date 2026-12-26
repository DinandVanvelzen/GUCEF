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

#ifndef GUCEF_DRN_CDRNDELIVERYSAMPLE_H
#define GUCEF_DRN_CDRNDELIVERYSAMPLE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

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
 *  What one acknowledgement says about the path: made by CDRNLossRecovery, read by the congestion controllers and the
 *  path budget. Sizes are of whole packets as handed to the channel.
 */
class GUCEF_DRN_EXPORT_CPP CDRNDeliverySample
{
    public:

    UInt64 m_now;                     /**< when the acknowledgement arrived */
    UInt64 m_bytesAcked;              /**< acknowledged for the first time by it */
    UInt64 m_bytesLost;               /**< declared lost since the sample before; test packets of the datagram size and packets sent on an earlier path do not count */
    UInt32 m_packetsAcked;
    UInt32 m_packetsLost;
    UInt64 m_bytesNotLost;            /**< of bytesAcked: declared lost before, by this sample or an earlier one, although they were only late; counted as bytesLost is */
    UInt32 m_packetsNotLost;
    UInt64 m_bytesInFlight;           /**< after the acknowledgement and the losses */
    UInt32 m_rttUs;                   /**< round trip of the newest packet acknowledged, without the wait at the receiver; 0 = the acknowledgement measured none */
    UInt32 m_smoothedRttUs;           /**< 0 = nothing measured yet */
    UInt32 m_minRttUs;                /**< the shortest round trip since the path was started; 0 = nothing measured yet */
    UInt64 m_delivered;               /**< all bytes acknowledged since the start */
    UInt64 m_deliveredAtSend;         /**< the value of delivered when the newest packet acknowledged was sent: once it reaches the value of delivered at the start of a round, that round is over */
    UInt64 m_deliveryRate;            /**< bytes per second over the flight of the newest packet acknowledged, 0 = not measured */
    bool m_isSenderLimited;           /**< the sender had less to send than it was allowed around the time that packet left, or did not run for a while: the rate says how much was sent and not what the path carries */
    UInt32 m_endsWaitUs;              /**< how much longer than the round trip it takes of late until an acknowledgement lets the next packet leave: the time between two passes of both ends and the wait at the receiver */

    CDRNDeliverySample( void );
    void Clear( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNDELIVERYSAMPLE_H ? */
