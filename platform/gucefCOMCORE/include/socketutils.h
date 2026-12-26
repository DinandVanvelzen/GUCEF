/*
 *  gucefCOMCORE: GUCEF module providing basic communication facilities
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#define GUCEF_COMCORE_SOCKETUTILS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_MACROS_H
#include "gucefCOMCORE_macros.h"       /* build defines */
#define GUCEF_COMCORE_MACROS_H
#endif /* GUCEF_COMCORE_MACROS_H ? */

#ifndef GUCEF_COMCORE_DVSOCKET_H
#include "dvwinsock.h"
#define GUCEF_COMCORE_DVSOCKET_H
#endif /* GUCEF_COMCORE_DVSOCKET_H ? */

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

#if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

  #include <netinet/in.h>

#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifdef GUCEF_LINUX_BUILD
#define SOCKET int
#endif /* GUCEF_LINUX_BUILD ? */

/*-------------------------------------------------------------------------*/

/**
 *  Room for a socket address of either family. A union of these structures because the socket functions of the
 *  operating system prescribe the layout.
 */
union USocketAddress
{
    struct sockaddr generic;
    struct sockaddr_in ipv4;
    struct sockaddr_in6 ipv6;
};
typedef union USocketAddress TSocketAddress;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Attempts to set whether or not the socket operations will block
 *  If they block the socket is in what is called blocking mode.
 */
GUCEF_COMCORE_EXPORT_CPP bool
SetBlockingMode( SOCKET sock ,
                 bool block  );

/*-------------------------------------------------------------------------*/

/**
 *  Creates a socket. One of the family AF_INET6 takes IPv6 only, whatever the default of the system is, unless it is
 *  asked to take both families.
 *
 *  @param socketFamily AF_INET or AF_INET6
 *  @param type SOCK_DGRAM or SOCK_STREAM
 *  @return INVALID_SOCKET on failure, also when the system cannot handle both families with one socket
 */
GUCEF_COMCORE_EXPORT_CPP SOCKET
CreateSocketForFamily( int socketFamily  ,
                       int type          ,
                       int& errorCode    );

/*-------------------------------------------------------------------------*/

/**
 *  Gives the address in the form a socket of the given family needs: an IPv4 address is mapped for an AF_INET6 socket.
 *
 *  @return the size of the address in bytes, 0 when a socket of the family cannot reach such an address
 */
GUCEF_COMCORE_EXPORT_CPP UInt32
ToSocketAddress( const CIPAddress& address     ,
                 int socketFamily              ,
                 TSocketAddress& socketAddress );

/*-------------------------------------------------------------------------*/

/**
 *  @return false for an address that is neither IPv4 nor IPv6, the result then holds no address
 */
GUCEF_COMCORE_EXPORT_CPP bool
FromSocketAddress( const TSocketAddress& socketAddress ,
                   CIPAddress& address                 );

/*-------------------------------------------------------------------------*/

/**
 *  The address a socket is bound to, with the port the system picked if it was asked to
 */
GUCEF_COMCORE_EXPORT_CPP bool
GetBoundSocketAddress( SOCKET sock         ,
                       CIPAddress& address );
                 
/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_SOCKETUTILS_H */

/*-------------------------------------------------------------------------//
//                                                                         //
//      Info & Changes                                                     //
//                                                                         //
//-------------------------------------------------------------------------//

- 12-04-2007 :
        - Dinand: Moved some generic socket code here to clean things up

-----------------------------------------------------------------------------*/