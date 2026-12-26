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

#ifndef GUCEF_DRN_CDRNRECEIVEALLOWANCE_H
#define GUCEF_DRN_CDRNRECEIVEALLOWANCE_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

#ifndef GUCEF_DRN_DRNLINKTYPES_H
#include "gucefDRN_DRNLinkTypes.h"
#define GUCEF_DRN_DRNLINKTYPES_H
#endif /* GUCEF_DRN_DRNLINKTYPES_H ? */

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
 *  Protects the downstream line of a receiver: transfers can come from several members at once, which none of the senders
 *  sees. The receiver watches the delay of the connection that has to stay fast and tells every sender of a transfer how
 *  much it may send (DRN_LINK_RECEIVE_ALLOWANCE). One per node.
 */
class GUCEF_DRN_EXPORT_CPP CDRNReceiveAllowance
{
    public:

    CDRNReceiveAllowance( void );

    ~CDRNReceiveAllowance();

    /** @param allowedQueueUs the delay the connection that has to stay fast can bear on top of its shortest round trip */
    void Reset( UInt32 allowedQueueUs );

    /** A member begins to send a transfer. @return the index for the other calls, used again after RemoveSender() */
    UInt32 AddSender( UInt64 now );

    void RemoveSender( UInt32 sender );

    UInt32 GetSenderCount( void ) const;

    /** Bytes of a transfer arrived */
    void OnReceived( UInt32 sender, UInt64 now, UInt32 bytes );

    /** A round trip time of the connection that has to stay fast */
    void OnDelay( UInt64 now, UInt32 rttUs );

    /**
     *  What a sender may send, in bytes per second. DRN_UNLIMITED = as much as its path gives.
     *  @return true when it differs enough from what was given before to tell the sender
     */
    bool GetAllowance( UInt32 sender, UInt64 now, UInt64& bytesPerSecond );

    private:

    typedef GUCEF::vector< bool > TUsedVector;

    CDRNReceiveAllowance( const CDRNReceiveAllowance& src );
    CDRNReceiveAllowance& operator=( const CDRNReceiveAllowance& src );

    TUsedVector m_used;
    UInt32 m_senderCount;
    UInt32 m_allowedQueueUs;
    UInt32 m_minRttUs;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNRECEIVEALLOWANCE_H ? */
