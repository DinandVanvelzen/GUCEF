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

#ifndef GUCEF_COMCORE_SOCKETUTILS_H
#include "socketutils.h"
#define GUCEF_COMCORE_SOCKETUTILS_H
#endif /* GUCEF_COMCORE_SOCKETUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVSTRUTILS_H
#include "dvstrutils.h"
#define GUCEF_CORE_DVSTRUTILS_H
#endif /* GUCEF_CORE_DVSTRUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefCOMCORE_CDnsResolver.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COMCORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

bool
CDnsResolver::Resolve( const CORE::CString& dns               ,
                       const UInt16 portInHostByteOrder       ,
                       CORE::CString::StringVector& aliases   ,
                       CIPv4Address::TIPv4AddressVector& ipv4 ,
                       CIPv6Address::TIPv6AddressVector& ipv6 )
{GUCEF_TRACE;

    if ( dns.IsNULLOrEmpty() ) 
        return false;
    
    CORE::CString dnsToResolve = CORE::ResolveVars( dns );

    if ( CORE::Check_If_IPv4( dnsToResolve.C_String() ) )
    {
        // No DNS resolution is needed
        
        CIPv4Address ipv4Entry( dnsToResolve, portInHostByteOrder );
        if ( ipv4Entry.GetAddress() != INADDR_NONE )    
        {
            ipv4.push_back( ipv4Entry );
            return true;
        }
        return false;
    }

    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "CDnsResolver: Resolving DNS name: " + dnsToResolve );

    // gethostbyname() knows IPv4 and the aliases, IPv6 addresses come from getaddrinfo()
    bool hasIPv4 = false;
    bool hasIPv6 = false;
    CIPAddress::TIPAddressVector addresses;
    if ( Resolve( dnsToResolve, portInHostByteOrder, addresses ) )
    {
        for ( size_t i=0; i<addresses.size(); ++i )
        {
            if ( addresses[ i ].IsIPv6() )
            {
                ipv6.push_back( addresses[ i ].GetIPv6Address() );
                hasIPv6 = true;
            }
            else
                hasIPv4 = true;
        }
    }

    int errorCode = 0;
    struct hostent* retval = dvsocket_gethostbyname( dnsToResolve.C_String(), &errorCode );
    if ( retval != GUCEF_NULL )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, CORE::CString( "CDnsResolver: DNS resolution: gethostbyname(): full name: " ) + retval->h_name );

        if ( GUCEF_NULL != retval->h_aliases )
        {
            CORE::CString::StringSet sortedAliases;
            for ( char** alias = retval->h_aliases; *alias != 0; alias++ ) 
            {
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CDnsResolver: DNS resolution: Alternate name: " + CORE::CString( *alias ) );
                sortedAliases.insert( *alias );
            }
            
            // We sort them because the results may be presented in random order
            CORE::StringSetToStringVector( sortedAliases, aliases );
        }

        // gethostbyname() gives 127.0.0.1 for a name the hosts file has for ::1 only: that name has no IPv4 address
        if ( hasIPv6 && !hasIPv4 )
            return true;

        if ( GUCEF_NULL != retval->h_addr_list )
        {
            CIPv4Address::TIPv4AddressSet sortedIpv4;
            UInt32 i=0;
            while ( retval->h_addr_list[ i ] != 0 ) 
            {
                UInt32 ipv4AddressInNetworkByteOrder = *(UInt32*) retval->h_addr_list[ i ];
                CIPv4Address ipv4Addr( ipv4AddressInNetworkByteOrder, CIPv4Address::HostByteOrderToNetworkByteOrder( portInHostByteOrder ) );

                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CDnsResolver: DNS resolution: IPv4: " + ipv4Addr.AddressAndPortAsString() );
                sortedIpv4.insert( ipv4Addr );
                ++i;
            }

            // We sort them because the results may be presented in random order
            COMCORE::IPv4AddressSetToIPv4AddressVector( sortedIpv4, ipv4 );

            return true;
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "CDnsResolver: Could not obtain IPv4 result structure" );
            return hasIPv6;
        }
    }
    else
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CDnsResolver: Failed to resolve DNS name: " + dns + " ( " + dnsToResolve + " )- ErrorCode: " + CORE::Int32ToString( errorCode ) );
        return hasIPv6;
    }
}

/*-------------------------------------------------------------------------*/

bool
CDnsResolver::Resolve( const CORE::CString& dns                ,
                       const UInt16 portInHostByteOrder        ,
                       CIPAddress::TIPAddressVector& addresses )
{GUCEF_TRACE;

    addresses.clear();

    const CORE::CString dnsToResolve = CORE::ResolveVars( dns );
    if ( dnsToResolve.IsNULLOrEmpty() )
        return false;

    CIPAddress address;
    if ( address.FromString( dnsToResolve ) && 0 == address.GetPort() )
    {
        address.SetPortInHostByteOrder( portInHostByteOrder );
        addresses.push_back( address );
        return true;
    }

    // one type of socket, otherwise every address is given once for each type
    struct addrinfo hints;
    memset( &hints, 0, sizeof( hints ) );
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo* results = GUCEF_NULL;
    const int errorCode = getaddrinfo( dnsToResolve.C_String(), GUCEF_NULL, &hints, &results );
    if ( 0 != errorCode )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "CDnsResolver: Failed to resolve DNS name: " << dnsToResolve << ". Error code: " << errorCode );
        return false;
    }

    for ( const struct addrinfo* entry = results; GUCEF_NULL != entry; entry = entry->ai_next )
    {
        TSocketAddress socketAddress;
        if ( GUCEF_NULL == entry->ai_addr || (size_t) entry->ai_addrlen > sizeof( socketAddress ) )
            continue;
        memset( &socketAddress, 0, sizeof( socketAddress ) );
        memcpy( &socketAddress, entry->ai_addr, (size_t) entry->ai_addrlen );
        if ( !FromSocketAddress( socketAddress, address ) )
            continue;
        address.SetPortInHostByteOrder( portInHostByteOrder );

        bool isKnown = false;
        for ( size_t i=0; i<addresses.size() && !isKnown; ++i )
            isKnown = addresses[ i ] == address;
        if ( !isKnown )
            addresses.push_back( address );
    }
    freeaddrinfo( results );
    return !addresses.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
