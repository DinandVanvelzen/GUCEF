/*
 *  gucefMcpWeb: MCP server with tools that search the web and read pages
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

#include <string>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_COMCORE_CDNSRESOLVER_H
#include "gucefCOMCORE_CDnsResolver.h"
#define GUCEF_COMCORE_CDNSRESOLVER_H
#endif /* GUCEF_COMCORE_CDNSRESOLVER_H ? */

#include "gucefMcpWeb_CAddressPolicy.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFMcpWeb {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What is not part of the public internet (RFC 6890 and the IANA special purpose registry) */
static const char* const SpecialRanges[] =
{
    "0.0.0.0/8",            // "this network"
    "10.0.0.0/8",           // private
    "100.64.0.0/10",        // carrier grade NAT, also used by VPNs
    "127.0.0.0/8",          // loopback
    "169.254.0.0/16",       // link local, cloud metadata
    "172.16.0.0/12",        // private
    "192.0.0.0/24",         // protocol assignments
    "192.0.2.0/24",         // documentation
    "192.31.196.0/24",      // AS112
    "192.52.193.0/24",      // AMT
    "192.88.99.0/24",       // 6to4 relay
    "192.168.0.0/16",       // private
    "192.175.48.0/24",      // AS112
    "198.18.0.0/15",        // benchmarking
    "198.51.100.0/24",      // documentation
    "203.0.113.0/24",       // documentation
    "224.0.0.0/4",          // multicast
    "240.0.0.0/4"           // reserved, broadcast included
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAddressPolicy::CAddressPolicy( void )
    : m_denied()
    , m_allowed()
{
    for ( size_t i=0; i<sizeof(SpecialRanges)/sizeof(SpecialRanges[0]); ++i )
        Deny( SpecialRanges[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CAddressPolicy::ParseIPv4( const CORE::CString& text, UInt32& address )
{
    const std::string& s = text.STL_String();
    UInt32 value = 0;
    size_t i = 0;
    for ( int part=0; part<4; ++part )
    {
        if ( part > 0 && ( i >= s.size() || '.' != s[ i++ ] ) )
            return false;
        UInt32 number = 0;
        size_t digits = 0;
        while ( i < s.size() && s[ i ] >= '0' && s[ i ] <= '9' && digits < 4 )
        {
            number = number * 10 + ( s[ i++ ] - '0' );
            ++digits;
        }
        // a leading zero means octal to some parsers: not accepted
        if ( 0 == digits || digits > 3 || number > 255 || ( digits > 1 && '0' == s[ i - digits ] ) )
            return false;
        value = ( value << 8 ) | number;
    }
    if ( i != s.size() )
        return false;
    address = value;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddressPolicy::ParseRange( const CORE::CString& text, SRange& range )
{
    const std::string& s = text.STL_String();
    const size_t slash = s.find( '/' );
    UInt32 bits = 32;
    if ( std::string::npos != slash )
    {
        const std::string length = s.substr( slash + 1 );
        if ( length.empty() || length.size() > 2 || std::string::npos != length.find_first_not_of( "0123456789" ) )
            return false;
        bits = 0;
        for ( size_t i=0; i<length.size(); ++i )
            bits = bits * 10 + ( length[ i ] - '0' );
        if ( bits > 32 )
            return false;
    }
    UInt32 address = 0;
    if ( !ParseIPv4( CORE::CString( s.substr( 0, slash ) ), address ) )
        return false;
    range.mask = 0 == bits ? 0 : 0xFFFFFFFFu << ( 32 - bits );
    range.network = address & range.mask;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddressPolicy::Covers( const TRangeVector& ranges, UInt32 address )
{
    for ( size_t i=0; i<ranges.size(); ++i )
    {
        if ( ( address & ranges[ i ].mask ) == ranges[ i ].network )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CAddressPolicy::Deny( const CORE::CString& range )
{
    SRange parsed;
    if ( !ParseRange( range, parsed ) )
        return false;
    m_denied.push_back( parsed );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddressPolicy::AllowForTesting( const CORE::CString& range )
{
    SRange parsed;
    if ( !ParseRange( range, parsed ) )
        return false;
    m_allowed.push_back( parsed );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAddressPolicy::IsAllowed( const CORE::CString& address, CORE::CString& reason ) const
{
    UInt32 value = 0;
    if ( !ParseIPv4( address, value ) )
    {
        reason = address + " is not an IPv4 address";
        return false;
    }
    if ( Covers( m_allowed, value ) )
        return true;
    if ( Covers( m_denied, value ) )
    {
        reason = address + " is not an address of the public internet";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDnsHostResolver::Resolve( const CORE::CString& host, CORE::CString::StringVector& addresses )
{
    // gethostbyname, which the resolver uses, gives its answer in memory all threads share
    static MT::CMutex lock;

    addresses.clear();
    CORE::CString::StringVector aliases;
    COMCORE::CIPv4Address::TIPv4AddressVector ipv4;
    COMCORE::CIPv6Address::TIPv6AddressVector ipv6;
    {
        MT::CScopeMutex scope( lock );
        if ( !COMCORE::CDnsResolver::Resolve( host, 80, aliases, ipv4, ipv6 ) )
            return false;
    }
    for ( size_t i=0; i<ipv4.size(); ++i )
        addresses.push_back( ipv4[ i ].AddressAsString() );
    return !addresses.empty();
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFMcpWeb */

/*-------------------------------------------------------------------------*/
