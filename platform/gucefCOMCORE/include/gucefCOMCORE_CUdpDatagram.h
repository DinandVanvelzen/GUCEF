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

#ifndef GUCEF_COMCORE_CUDPDATAGRAM_H
#define GUCEF_COMCORE_CUDPDATAGRAM_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  One datagram to be sent with CUDPSocket::SendPackets(): where to and what.
 *  The data is not copied, it stays with the caller and has to be there while it is being sent.
 */
class GUCEF_COMCORE_EXPORT_CPP CUdpDatagram
{
    public:

    CUdpDatagram( void );

    CUdpDatagram( const CIPAddress& destination ,
                  const void* data              ,
                  UInt16 dataSize               );

    void Set( const CIPAddress& destination ,
              const void* data              ,
              UInt16 dataSize               );

    void SetDestination( const CIPAddress& destination );

    const CIPAddress& GetDestination( void ) const;

    void SetData( const void* data ,
                  UInt16 dataSize  );

    const void* GetData( void ) const;

    UInt16 GetDataSize( void ) const;

    private:

    CIPAddress m_destination;
    const void* m_data;
    UInt16 m_dataSize;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_CUDPDATAGRAM_H ? */
