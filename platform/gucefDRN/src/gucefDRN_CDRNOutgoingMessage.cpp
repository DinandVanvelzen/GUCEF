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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefDRN_CDRNOutgoingMessage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNOutgoingMessage::CDRNOutgoingMessage( void )
    : lane( DRN_LANE_RELIABLE_ORDERED )
    , msgClass( 0 )
    , opcode( 0 )
    , packetKind( DRN_PACKETKIND_AEAD )
    , sendClass( DRN_SENDCLASS_INTERACTIVE )
    , group( 0 )
    , repeat( false )
    , part1( GUCEF_NULL )
    , size1( 0 )
    , part2( GUCEF_NULL )
    , size2( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNOutgoingMessage::CDRNOutgoingMessage( UInt8 messageLane, UInt8 messageClass, UInt32 messageOpcode, UInt8 messageSendClass, const void* payload, UInt32 payloadSize )
    : lane( messageLane )
    , msgClass( messageClass )
    , opcode( messageOpcode )
    , packetKind( DRN_PACKETKIND_AEAD )
    , sendClass( messageSendClass )
    , group( 0 )
    , repeat( false )
    , part1( payload )
    , size1( payloadSize )
    , part2( GUCEF_NULL )
    , size2( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
