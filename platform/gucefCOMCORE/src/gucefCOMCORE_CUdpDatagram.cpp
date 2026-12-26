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

#ifndef GUCEF_COMCORE_CUDPDATAGRAM_H
#include "gucefCOMCORE_CUdpDatagram.h"
#define GUCEF_COMCORE_CUDPDATAGRAM_H
#endif /* GUCEF_COMCORE_CUDPDATAGRAM_H ? */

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

CUdpDatagram::CUdpDatagram( void )
    : m_destination()
    , m_data( GUCEF_NULL )
    , m_dataSize( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CUdpDatagram::CUdpDatagram( const CIPAddress& destination ,
                            const void* data              ,
                            UInt16 dataSize               )
    : m_destination( destination )
    , m_data( data )
    , m_dataSize( dataSize )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CUdpDatagram::Set( const CIPAddress& destination ,
                   const void* data              ,
                   UInt16 dataSize               )
{GUCEF_TRACE;

    m_destination = destination;
    m_data = data;
    m_dataSize = dataSize;
}

/*-------------------------------------------------------------------------*/

void
CUdpDatagram::SetDestination( const CIPAddress& destination )
{GUCEF_TRACE;

    m_destination = destination;
}

/*-------------------------------------------------------------------------*/

const CIPAddress&
CUdpDatagram::GetDestination( void ) const
{GUCEF_TRACE;

    return m_destination;
}

/*-------------------------------------------------------------------------*/

void
CUdpDatagram::SetData( const void* data ,
                       UInt16 dataSize  )
{GUCEF_TRACE;

    m_data = data;
    m_dataSize = dataSize;
}

/*-------------------------------------------------------------------------*/

const void*
CUdpDatagram::GetData( void ) const
{GUCEF_TRACE;

    return m_data;
}

/*-------------------------------------------------------------------------*/

UInt16
CUdpDatagram::GetDataSize( void ) const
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
