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

#include <string.h>               /* string utils */

#include "CSocket.h"              /* header for this class */

#ifndef DVSTRUTILS_H
#include "dvstrutils.h"
#define DVSTRUTILS_H
#endif /* DVSTRUTILS_H ? */

#ifndef GUCEF_CORE_CLOGMANAGER_H
#include "CLogManager.h"              /* we want the log manager for its defines */
#define GUCEF_CORE_CLOGMANAGER_H
#endif /* GUCEF_CORE_CLOGMANAGER_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COMCORE_DVSOCKET_H
#include "dvwinsock.h"
#define GUCEF_COMCORE_DVSOCKET_H
#endif /* GUCEF_COMCORE_DVSOCKET_H ? */

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#include "socketutils.h"
#define GUCEF_COMCORE_SOCKETUTILS_H
#endif /* GUCEF_COMCORE_SOCKETUTILS_H ? */

#ifndef GUCEF_COMCORE_CDNSRESOLVER_H
#include "gucefCOMCORE_CDnsResolver.h"
#define GUCEF_COMCORE_CDNSRESOLVER_H
#endif /* GUCEF_COMCORE_CDNSRESOLVER_H ? */

#ifndef CCOM_H
#include "CCom.h"		  /* network manager */
#define CCOM_H
#endif /* CCOM_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )

  #undef FD_SETSIZE
  #define FD_SETSIZE 1      /* should set the size of the FD set struct to 1 for VC */
  #include <winsock2.h>
  #include <Ws2tcpip.h>
  #include <Wspiapi.h>

#elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

  #include <unistd.h>
  #include <sys/socket.h>
  #include <sys/types.h>
  #include <netinet/in.h>
  #include <arpa/inet.h>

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

CSocket::CSocket( void )
{GUCEF_TRACE;

        /*
         *      Register the socket object so that it's capable of
         *      receiving update events.
         */
        CComCoreGlobal::Instance()->GetCom().RegisterSocketObject( this );
}

/*-------------------------------------------------------------------------*/

CSocket::~CSocket()
{GUCEF_TRACE;

        /*
         *      Unregister the socket object so that it's removed
         *      from the update event notification list
         */
        CComCoreGlobal::Instance()->GetCom().UnregisterSocketObject( this );
}

/*-------------------------------------------------------------------------*/

void
CSocket::SetSocketID( UInt32 sid )
{GUCEF_TRACE;
        _sid = sid;
}

/*-------------------------------------------------------------------------*/

UInt32
CSocket::GetSocketID( void ) const
{GUCEF_TRACE;

        return _sid;
}

/*-------------------------------------------------------------------------*/

static bool
CanBindIPv6Socket( const CIPAddress& address )
{GUCEF_TRACE;

    int errorCode = 0;
    SOCKET sock = CreateSocketForFamily( AF_INET6, SOCK_DGRAM, errorCode );
    if ( INVALID_SOCKET == sock )
        return false;

    TSocketAddress socketAddress;
    const UInt32 addressSize = ToSocketAddress( address, AF_INET6, socketAddress );
    const bool isBound = 0 == dvsocket_bind( sock, &socketAddress.generic, (int) addressSize, &errorCode );
    dvsocket_closesocket( sock, &errorCode );
    return isBound;
}

/*-------------------------------------------------------------------------*/

bool
CSocket::IsIPv6Available( void )
{GUCEF_TRACE;

    // the address of every interface: a system can be without a loopback address
    return CanBindIPv6Socket( CIPAddress::GetAny( CIPAddress::FamilyIPv6 ) );
}

/*-------------------------------------------------------------------------*/

bool
CSocket::ConvertToIPAddress( const CORE::CString& destaddrstr ,
                             const UInt16 destport            ,
                             CIPv4Address& resolvedDest         )
{GUCEF_TRACE;

    CIPAddress::TIPAddressVector addresses;
    if ( !CDnsResolver::Resolve( destaddrstr, destport, addresses ) )
        return false;

    for ( size_t i=0; i<addresses.size(); ++i )
    {
        if ( addresses[ i ].IsIPv4() )
        {
            resolvedDest = addresses[ i ].GetIPv4Address();
            resolvedDest.SetPortInHostByteOrder( destport );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CSocket::ConvertFromIPAddress( const CIPv4Address& src     ,
                               CORE::CString& srcaddrstr ,
                               UInt16& srcport           )
{GUCEF_TRACE;

    ::in_addr addrStruct;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    addrStruct.S_un.S_addr = src.GetAddress();
    #elif ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
    addrStruct.s_addr = src.GetAddress();
    #endif

    const char* addrStr = inet_ntoa( addrStruct );
    if ( addrStr != GUCEF_NULL )
    {
        srcaddrstr = addrStr;
        srcport = ntohs( src.GetPort() );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
