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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

#ifndef GUCEF_COMCORE_MACROS_H
#include "gucefCOMCORE_macros.h"       /* build defines */
#define GUCEF_COMCORE_MACROS_H
#endif /* GUCEF_COMCORE_MACROS_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
  #define FD_SETSIZE 1      /* should set the size of the FD set struct to 1 for VC */
  #include <winsock2.h>
  #include <Ws2tcpip.h>
  #include <Wspiapi.h>
#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #include <fcntl.h>
  #include <unistd.h>
  #include <sys/socket.h>
  #include <sys/types.h>
#endif

#include "socketutils.h"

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

bool
SetBlockingMode( SOCKET sock ,
                 bool block  )
{
    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

	int opts = 0;

	opts = fcntl( sock,F_GETFL);
	if ( opts < 0 )
	{
        return false;
	}
	if ( block )
	{
	    opts = (opts & ~O_NONBLOCK);
	}
	else
	{
	    opts = (opts | O_NONBLOCK);
    }

	if ( fcntl( sock, F_SETFL, opts ) < 0 )
	{
        return false;
	}
	return true;

	#elif ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

    // About ioctlsocket():
    // *argp value       Nonblocking mode
    // 0                 Disabled
    // nonzero           Enabled

	u_long blockmode = ( block ? 0 : 1 );
    return ioctlsocket( sock                    ,
                        FIONBIO                 ,
                        (u_long FAR*)&blockmode ) != SOCKET_ERROR;
    
    #else
    return false;
    #endif
}

/*-------------------------------------------------------------------------*/

SOCKET
CreateSocketForFamily( int socketFamily ,
                       int type         ,
                       int& errorCode   )
{GUCEF_TRACE;

    SOCKET sock = dvsocket_socket( socketFamily                                    ,
                                   type                                            ,
                                   SOCK_DGRAM == type ? IPPROTO_UDP : IPPROTO_TCP ,
                                   &errorCode                                      );
    if ( INVALID_SOCKET == sock || AF_INET6 != socketFamily )
        return sock;

    int ipv6Only = 1;
    if ( 0 > dvsocket_setsockopt( sock, IPPROTO_IPV6, IPV6_V6ONLY, (const char*) &ipv6Only, sizeof( ipv6Only ), &errorCode ) )
    {
        int closeError = 0;
        dvsocket_closesocket( sock, &closeError );
        return INVALID_SOCKET;
    }
    return sock;
}

/*-------------------------------------------------------------------------*/

UInt32
ToSocketAddress( const CIPAddress& address     ,
                 int socketFamily              ,
                 TSocketAddress& socketAddress )
{GUCEF_TRACE;

    memset( &socketAddress, 0, sizeof( socketAddress ) );

    if ( AF_INET6 == socketFamily && address.IsIPv6() )
    {
        const CIPv6Address ipv6 = address.GetIPv6Address();
        socketAddress.ipv6.sin6_family = AF_INET6;
        socketAddress.ipv6.sin6_port = address.GetPort();
        socketAddress.ipv6.sin6_scope_id = address.GetScopeId();
        memcpy( &socketAddress.ipv6.sin6_addr, ipv6.GetBytes(), sizeof( socketAddress.ipv6.sin6_addr ) );
        return (UInt32) sizeof( socketAddress.ipv6 );
    }
    if ( AF_INET == socketFamily && address.IsIPv4() )
    {
        socketAddress.ipv4.sin_family = AF_INET;
        socketAddress.ipv4.sin_port = address.GetPort();
        socketAddress.ipv4.sin_addr.s_addr = address.GetIPv4Address().GetAddress();
        return (UInt32) sizeof( socketAddress.ipv4 );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
FromSocketAddress( const TSocketAddress& socketAddress ,
                   CIPAddress& address                 )
{GUCEF_TRACE;

    if ( AF_INET == socketAddress.generic.sa_family )
    {
        address.SetIPv4( socketAddress.ipv4.sin_addr.s_addr, socketAddress.ipv4.sin_port );
        return true;
    }
    if ( AF_INET6 == socketAddress.generic.sa_family )
    {
        address.SetIPv6( reinterpret_cast< const UInt8* >( &socketAddress.ipv6.sin6_addr ) ,
                         socketAddress.ipv6.sin6_port                                      ,
                         (UInt32) socketAddress.ipv6.sin6_scope_id                         );
        return true;
    }
    address.Clear();
    return false;
}

/*-------------------------------------------------------------------------*/

bool
GetBoundSocketAddress( SOCKET sock         ,
                       CIPAddress& address )
{GUCEF_TRACE;

    TSocketAddress socketAddress;
    memset( &socketAddress, 0, sizeof( socketAddress ) );
    socklen_t size = sizeof( socketAddress );
    return 0 == getsockname( sock, &socketAddress.generic, &size ) && FromSocketAddress( socketAddress, address );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
