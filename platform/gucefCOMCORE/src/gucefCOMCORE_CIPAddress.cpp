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

#include <string.h>

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CXXHASH64_H
#include "gucefCORE_CXxHash64.h"
#define GUCEF_CORE_CXXHASH64_H
#endif /* GUCEF_CORE_CXXHASH64_H ? */

#ifndef GUCEF_COMCORE_DVSOCKET_H
#include "dvwinsock.h"
#define GUCEF_COMCORE_DVSOCKET_H
#endif /* GUCEF_COMCORE_DVSOCKET_H ? */

#include "gucefCOMCORE_CIPAddress.h"

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    #include <net/if.h>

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
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define IPV4_OFFSET     12      /* where the IPv4 address is in the mapped form */

static const UInt8 MappedIPv4Prefix[ IPV4_OFFSET ] = { 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0xFF, 0xFF };

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Decimal digits only, up to and including the given maximum */
static bool
ParseDecimal( const char* text, size_t length, UInt32 maxValue, UInt32& result )
{GUCEF_TRACE;

    if ( 0 == length || length > 10 )
        return false;

    UInt64 value = 0;
    for ( size_t i=0; i<length; ++i )
    {
        if ( text[ i ] < '0' || text[ i ] > '9' )
            return false;
        value = value * 10 + (UInt64) ( text[ i ] - '0' );
    }
    if ( value > maxValue )
        return false;
    result = (UInt32) value;
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParsePort( const char* text, size_t length, UInt16& portInNetworkByteOrder )
{GUCEF_TRACE;

    UInt32 port = 0;
    if ( length > 5 || !ParseDecimal( text, length, GUCEF_UINT16MAX, port ) )
        return false;
    portInNetworkByteOrder = CIPv4Address::HostByteOrderToNetworkByteOrder( (UInt16) port );
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
ParseScope( const char* text, size_t length, UInt32& scopeId )
{GUCEF_TRACE;

    if ( ParseDecimal( text, length, GUCEF_UINT32MAX, scopeId ) )
        return true;

    #if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )

    char interfaceName[ IF_NAMESIZE ];
    if ( 0 == length || length >= sizeof( interfaceName ) )
        return false;
    memcpy( interfaceName, text, length );
    interfaceName[ length ] = '\0';
    scopeId = (UInt32) if_nametoindex( interfaceName );
    return 0 != scopeId;

    #else

    return false;

    #endif
}

/*-------------------------------------------------------------------------*/

static bool
ParseIPv4( const char* text, size_t length, UInt32& addressInNetworkByteOrder )
{GUCEF_TRACE;

    char address[ INET_ADDRSTRLEN ];
    if ( 0 == length || length >= sizeof( address ) )
        return false;
    memcpy( address, text, length );
    address[ length ] = '\0';
    return 1 == ::inet_pton( AF_INET, address, &addressInNetworkByteOrder );
}

/*-------------------------------------------------------------------------*/

static bool
ParseIPv6( const char* text, size_t length, UInt8* addressBytes, UInt32& scopeId )
{GUCEF_TRACE;

    scopeId = 0;
    const char* scopeSeparator = static_cast< const char* >( memchr( text, '%', length ) );
    if ( GUCEF_NULL != scopeSeparator )
    {
        const size_t addressLength = (size_t) ( scopeSeparator - text );
        if ( !ParseScope( scopeSeparator + 1, length - addressLength - 1, scopeId ) )
            return false;
        length = addressLength;
    }

    char address[ INET6_ADDRSTRLEN ];
    if ( 0 == length || length >= sizeof( address ) )
        return false;
    memcpy( address, text, length );
    address[ length ] = '\0';
    return 1 == ::inet_pton( AF_INET6, address, addressBytes );
}

/*-------------------------------------------------------------------------*/

CIPAddress::CIPAddress( void )
    : m_scopeId( 0 )
    , m_port( 0 )
    , m_family( FamilyNone )
{GUCEF_TRACE;

    memset( m_address, 0, sizeof( m_address ) );
}

/*-------------------------------------------------------------------------*/

CIPAddress::CIPAddress( const CIPv4Address& address )
{GUCEF_TRACE;

    SetIPv4( address.GetAddress(), address.GetPort() );
}

/*-------------------------------------------------------------------------*/

CIPAddress::CIPAddress( const CIPv6Address& address      ,
                        const UInt16 portInHostByteOrder ,
                        const UInt32 scopeId             )
{GUCEF_TRACE;

    SetIPv6( address.GetBytes(), CIPv4Address::HostByteOrderToNetworkByteOrder( portInHostByteOrder ), scopeId );
}

/*-------------------------------------------------------------------------*/

CIPAddress
CIPAddress::GetAny( EFamily family, const UInt16 portInHostByteOrder )
{GUCEF_TRACE;

    CIPAddress address;
    address.m_family = (UInt8) family;
    if ( FamilyIPv4 == family )
        memcpy( address.m_address, MappedIPv4Prefix, IPV4_OFFSET );
    address.SetPortInHostByteOrder( portInHostByteOrder );
    return address;
}

/*-------------------------------------------------------------------------*/

CIPAddress
CIPAddress::GetLoopback( EFamily family, const UInt16 portInHostByteOrder )
{GUCEF_TRACE;

    CIPAddress address = GetAny( family, portInHostByteOrder );
    if ( FamilyIPv4 == family )
        address.m_address[ IPV4_OFFSET ] = 127;
    if ( FamilyNone != family )
        address.m_address[ 15 ] = 1;
    return address;
}

/*-------------------------------------------------------------------------*/

void
CIPAddress::Clear( void )
{GUCEF_TRACE;

    memset( m_address, 0, sizeof( m_address ) );
    m_scopeId = 0;
    m_port = 0;
    m_family = FamilyNone;
}

/*-------------------------------------------------------------------------*/

void
CIPAddress::SetIPv4( const UInt32 addressInNetworkByteOrder ,
                     const UInt16 portInNetworkByteOrder    )
{GUCEF_TRACE;

    memcpy( m_address, MappedIPv4Prefix, IPV4_OFFSET );
    memcpy( m_address + IPV4_OFFSET, &addressInNetworkByteOrder, sizeof( addressInNetworkByteOrder ) );
    m_scopeId = 0;
    m_port = portInNetworkByteOrder;
    m_family = FamilyIPv4;
}

/*-------------------------------------------------------------------------*/

void
CIPAddress::SetIPv6( const UInt8* address                ,
                     const UInt16 portInNetworkByteOrder ,
                     const UInt32 scopeId                )
{GUCEF_TRACE;

    const bool isMappedIPv4 = 0 == memcmp( address, MappedIPv4Prefix, IPV4_OFFSET );
    memcpy( m_address, address, sizeof( m_address ) );
    m_scopeId = isMappedIPv4 ? 0 : scopeId;
    m_port = portInNetworkByteOrder;
    m_family = isMappedIPv4 ? FamilyIPv4 : FamilyIPv6;
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::FromString( const CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() )
        return false;

    const char* chars = text.C_String();
    const size_t length = strlen( chars );
    if ( length + 1 != text.ByteSize() )
        return false;

    UInt16 port = 0;
    UInt32 scopeId = 0;
    UInt8 ipv6[ 16 ];

    if ( '[' == chars[ 0 ] )
    {
        const char* bracket = strchr( chars, ']' );
        if ( GUCEF_NULL == bracket )
            return false;
        const char* rest = bracket + 1;
        if ( '\0' != *rest && ( ':' != *rest || !ParsePort( rest + 1, strlen( rest + 1 ), port ) ) )
            return false;
        if ( !ParseIPv6( chars + 1, (size_t) ( bracket - chars ) - 1, ipv6, scopeId ) )
            return false;
        SetIPv6( ipv6, port, scopeId );
        return true;
    }

    // one colon separates the port of an IPv4 address, more of them are an IPv6 address without a port
    const char* colon = strchr( chars, ':' );
    if ( GUCEF_NULL != colon && GUCEF_NULL != strchr( colon + 1, ':' ) )
    {
        if ( !ParseIPv6( chars, length, ipv6, scopeId ) )
            return false;
        SetIPv6( ipv6, 0, scopeId );
        return true;
    }

    if ( GUCEF_NULL != colon && !ParsePort( colon + 1, strlen( colon + 1 ), port ) )
        return false;
    UInt32 ipv4 = 0;
    if ( !ParseIPv4( chars, GUCEF_NULL != colon ? (size_t) ( colon - chars ) : length, ipv4 ) )
        return false;
    SetIPv4( ipv4, port );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CIPAddress::AddressAsString( void ) const
{GUCEF_TRACE;

    if ( FamilyIPv4 == m_family )
        return GetIPv4Address().AddressAsString();
    if ( FamilyIPv6 != m_family )
        return CString::Empty;

    CString text = GetIPv6Address().ToString();
    if ( 0 != m_scopeId )
        text += "%" + CORE::ToString( m_scopeId );
    return text;
}

/*-------------------------------------------------------------------------*/

CString
CIPAddress::PortAsString( void ) const
{GUCEF_TRACE;

    return CORE::ToString( GetPortInHostByteOrder() );
}

/*-------------------------------------------------------------------------*/

CString
CIPAddress::AddressAndPortAsString( void ) const
{GUCEF_TRACE;

    if ( FamilyIPv4 == m_family )
        return AddressAsString() + ":" + PortAsString();
    if ( FamilyIPv6 == m_family )
        return "[" + AddressAsString() + "]:" + PortAsString();
    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CIPAddress::EFamily
CIPAddress::GetFamily( void ) const
{GUCEF_TRACE;

    return (EFamily) m_family;
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsValid( void ) const
{GUCEF_TRACE;

    return FamilyNone != m_family;
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsIPv4( void ) const
{GUCEF_TRACE;

    return FamilyIPv4 == m_family;
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsIPv6( void ) const
{GUCEF_TRACE;

    return FamilyIPv6 == m_family;
}

/*-------------------------------------------------------------------------*/

UInt16
CIPAddress::GetPort( void ) const
{GUCEF_TRACE;

    return m_port;
}

/*-------------------------------------------------------------------------*/

void
CIPAddress::SetPort( const UInt16 portInNetworkByteOrder )
{GUCEF_TRACE;

    m_port = portInNetworkByteOrder;
}

/*-------------------------------------------------------------------------*/

UInt16
CIPAddress::GetPortInHostByteOrder( void ) const
{GUCEF_TRACE;

    return ntohs( m_port );
}

/*-------------------------------------------------------------------------*/

void
CIPAddress::SetPortInHostByteOrder( const UInt16 port )
{GUCEF_TRACE;

    m_port = htons( port );
}

/*-------------------------------------------------------------------------*/

UInt32
CIPAddress::GetScopeId( void ) const
{GUCEF_TRACE;

    return m_scopeId;
}

/*-------------------------------------------------------------------------*/

void
CIPAddress::SetScopeId( const UInt32 scopeId )
{GUCEF_TRACE;

    if ( FamilyIPv6 == m_family )
        m_scopeId = scopeId;
}

/*-------------------------------------------------------------------------*/

CIPv4Address
CIPAddress::GetIPv4Address( void ) const
{GUCEF_TRACE;

    UInt32 address = INADDR_NONE;
    if ( FamilyIPv4 == m_family )
        memcpy( &address, m_address + IPV4_OFFSET, sizeof( address ) );
    return CIPv4Address( address, m_port );
}

/*-------------------------------------------------------------------------*/

CIPv6Address
CIPAddress::GetIPv6Address( void ) const
{GUCEF_TRACE;

    return CIPv6Address( m_address );
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsAny( void ) const
{GUCEF_TRACE;

    return IsValid() && 0 == CompareAddress( GetAny( GetFamily() ) );
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsLoopback( void ) const
{GUCEF_TRACE;

    if ( FamilyIPv4 == m_family )
        return 127 == m_address[ IPV4_OFFSET ];
    return FamilyIPv6 == m_family && GetIPv6Address().IsLoopback();
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsMulticast( void ) const
{GUCEF_TRACE;

    if ( FamilyIPv4 == m_family )
        return 0xE0 == ( m_address[ IPV4_OFFSET ] & 0xF0 );
    return FamilyIPv6 == m_family && GetIPv6Address().IsMulticast();
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::IsLinkLocal( void ) const
{GUCEF_TRACE;

    if ( FamilyIPv4 == m_family )
        return 169 == m_address[ IPV4_OFFSET ] && 254 == m_address[ IPV4_OFFSET + 1 ];
    return FamilyIPv6 == m_family && GetIPv6Address().IsLinkLocal();
}

/*-------------------------------------------------------------------------*/

int
CIPAddress::CompareAddress( const CIPAddress& other ) const
{GUCEF_TRACE;

    if ( m_family != other.m_family )
        return m_family < other.m_family ? -1 : 1;
    const int difference = memcmp( m_address, other.m_address, sizeof( m_address ) );
    if ( 0 != difference )
        return difference;
    if ( m_scopeId != other.m_scopeId )
        return m_scopeId < other.m_scopeId ? -1 : 1;
    return 0;
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::HasSameAddress( const CIPAddress& other ) const
{GUCEF_TRACE;

    return 0 == CompareAddress( other );
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::operator==( const CIPAddress& other ) const
{GUCEF_TRACE;

    return m_port == other.m_port && 0 == CompareAddress( other );
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::operator!=( const CIPAddress& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CIPAddress::operator<( const CIPAddress& other ) const
{GUCEF_TRACE;

    const int difference = CompareAddress( other );
    if ( 0 != difference )
        return difference < 0;
    return GetPortInHostByteOrder() < other.GetPortInHostByteOrder();
}

/*-------------------------------------------------------------------------*/

UInt64
CIPAddress::GetHash( void ) const
{GUCEF_TRACE;

    // the values one after the other, without the padding the class may have
    UInt8 bytes[ sizeof( m_address ) + sizeof( m_scopeId ) + sizeof( m_port ) + sizeof( m_family ) ];
    UInt8* target = bytes;
    memcpy( target, m_address, sizeof( m_address ) );
    target += sizeof( m_address );
    memcpy( target, &m_scopeId, sizeof( m_scopeId ) );
    target += sizeof( m_scopeId );
    memcpy( target, &m_port, sizeof( m_port ) );
    target += sizeof( m_port );
    *target = m_family;
    return CORE::CXxHash64::Hash( bytes, sizeof( bytes ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
