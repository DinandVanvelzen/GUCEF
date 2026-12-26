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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#include "TestDRNSimulatedPacket.h"
#define GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H
#endif /* GUCEF_DRN_TESTAPP_TESTDRNSIMULATEDPACKET_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace DRNTEST {

CSimulatedPacket::CSimulatedPacket( void )
    : flow( 0 )
    , from( 0 )
    , to( 0 )
    , packetKind( DRN::DRN_PACKETKIND_AEAD )
    , sendTime( 0 )
    , arrivalTime( 0 )
    , extraDelayUs( 0 )
    , data()
    , keepsOrder( false )
    , copies( 0 )
    , copyDelayUs( 0 )
    , lineEndNs( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const UInt8*
CSimulatedPacket::GetData( void ) const
{GUCEF_TRACE;

    return static_cast< const UInt8* >( data.GetConstBufferPtr() );
}

/*-------------------------------------------------------------------------*/

UInt32
CSimulatedPacket::GetSize( void ) const
{GUCEF_TRACE;

    return data.GetDataSize();
}

}; /* namespace DRNTEST */

/*-------------------------------------------------------------------------*/
