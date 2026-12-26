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

#ifndef GUCEF_DRN_CDRNOUTGOINGMESSAGE_H
#define GUCEF_DRN_CDRNOUTGOINGMESSAGE_H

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
 *  A message as it is given to a link sender. The payload is part1 followed by part2 and is copied: it has to stay valid
 *  during the call only.
 */
class GUCEF_DRN_EXPORT_CPP CDRNOutgoingMessage
{
    public:

    UInt8 m_lane;                 /**< TDRNLane, or CDRNReceiveGroups::GroupLane */
    UInt8 m_msgClass;             /**< TDRNMessageClass */
    UInt32 m_opcode;
    UInt8 m_packetKind;           /**< TDRNPacketKind: a sender may protect a message more strongly than asked, never less */
    UInt8 m_sendClass;            /**< TDRNSendClass */
    UInt32 m_group;               /**< ordering group, on GroupLane only */
    bool m_repeat;                /**< unreliable and small: it may be repeated in the next packets, see CDRNLinkPlan::redundancy */
    const void* m_part1;
    UInt32 m_size1;
    const void* m_part2;
    UInt32 m_size2;

    CDRNOutgoingMessage( void );

    /** One part, the packet kind AEAD */
    CDRNOutgoingMessage( UInt8 messageLane, UInt8 messageClass, UInt32 messageOpcode, UInt8 messageSendClass, const void* payload, UInt32 payloadSize )
        : m_lane( messageLane )
        , m_msgClass( messageClass )
        , m_opcode( messageOpcode )
        , m_packetKind( DRN_PACKETKIND_AEAD )
        , m_sendClass( messageSendClass )
        , m_group( 0 )
        , m_repeat( false )
        , m_part1( payload )
        , m_size1( payloadSize )
        , m_part2( GUCEF_NULL )
        , m_size2( 0 )
    {GUCEF_TRACE;}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNOUTGOINGMESSAGE_H ? */
