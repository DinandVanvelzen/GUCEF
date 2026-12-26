/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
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

#ifndef GUCEF_COMCORE_CUDPIPV4DATAGRAM_H
#include "gucefCOMCORE_CUdpIPv4Datagram.h"
#define GUCEF_COMCORE_CUDPIPV4DATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPIPV4DATAGRAM_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CUdpIPv4Datagram::CUdpIPv4Datagram( void )
    : m_destination()
    , m_data( GUCEF_NULL )
    , m_dataSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUdpIPv4Datagram::CUdpIPv4Datagram( const CIPv4Address& destination ,
                            const void* data              ,
                            UInt16 dataSize               )
    : m_destination( destination )
    , m_data( data )
    , m_dataSize( dataSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUdpIPv4Datagram::Set( const CIPv4Address& destination ,
                   const void* data              ,
                   UInt16 dataSize               )
{GUCEF_TRACE;

    m_destination = destination;
    m_data = data;
    m_dataSize = dataSize;
}

/*-------------------------------------------------------------------------*/

void
CUdpIPv4Datagram::SetDestination( const CIPv4Address& destination )
{GUCEF_TRACE;

    m_destination = destination;
}

/*-------------------------------------------------------------------------*/

const CIPv4Address&
CUdpIPv4Datagram::GetDestination( void ) const
{GUCEF_TRACE;

    return m_destination;
}

/*-------------------------------------------------------------------------*/

void
CUdpIPv4Datagram::SetData( const void* data ,
                       UInt16 dataSize  )
{GUCEF_TRACE;

    m_data = data;
    m_dataSize = dataSize;
}

/*-------------------------------------------------------------------------*/

const void*
CUdpIPv4Datagram::GetData( void ) const
{GUCEF_TRACE;

    return m_data;
}

/*-------------------------------------------------------------------------*/

UInt16
CUdpIPv4Datagram::GetDataSize( void ) const
{GUCEF_TRACE;

    return m_dataSize;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
