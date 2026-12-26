/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COMCORE_CDNSRESOLVER_H
#include "gucefCOMCORE_CDnsResolver.h"
#define GUCEF_COMCORE_CDNSRESOLVER_H
#endif /* GUCEF_COMCORE_CDNSRESOLVER_H ? */

#include "gucefDRN_CDRNEndpoint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CDRNEndpoint::ChannelTypeTcp = "tcp";
const CORE::CString CDRNEndpoint::ChannelTypeUdp = "udp";
const CORE::CString CDRNEndpoint::ChannelTypeWebSocket = "websocket";
const CORE::CString CDRNEndpoint::ChannelTypeRelay = "relay";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** A port of an address: 1 to 5 digits of at most 65535 */
static bool
IsPortText( const CORE::CString& text )
{GUCEF_TRACE;

    if ( text.IsNULLOrEmpty() || text.Length() > 5 )
        return false;
    for ( UInt32 i=0; i<text.Length(); ++i )
        if ( text[ i ] < '0' || text[ i ] > '9' )
            return false;
    return CORE::StringToUInt32( text, 65536 ) <= 65535;
}

/*-------------------------------------------------------------------------*/

/** The IPv4 address that an IPv6 address of a transition mechanism stands for */
static bool
GetCarriedIPv4( const UInt8* address, UInt8* ipv4 )
{GUCEF_TRACE;

    static const UInt8 zero[ 12 ] = { 0 };
    static const UInt8 sixToFour[ 2 ] = { 0x20, 0x02 };
    static const UInt8 teredo[ 4 ] = { 0x20, 0x01, 0x00, 0x00 };
    static const UInt8 nat64[ 12 ] = { 0x00, 0x64, 0xff, 0x9b, 0, 0, 0, 0, 0, 0, 0, 0 };

    if ( 0 == memcmp( address, sixToFour, sizeof( sixToFour ) ) )
    {
        memcpy( ipv4, address + 2, 4 );
        return true;
    }
    if ( 0 == memcmp( address, teredo, sizeof( teredo ) ) )
    {
        // the client address is kept inverted
        for ( UInt32 i=0; i<4; ++i )
            ipv4[ i ] = (UInt8) ~address[ 12+i ];
        return true;
    }
    // ::a.b.c.d with an a other than 0, so that :: and ::1 are not taken for it
    if ( 0 == memcmp( address, nat64, sizeof( nat64 ) ) || ( 0 == memcmp( address, zero, sizeof( zero ) ) && 0 != address[ 12 ] ) )
    {
        memcpy( ipv4, address + 12, 4 );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNEndpoint::CDRNEndpoint( void )
    : m_channelType()
    , m_address()
    , m_params()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNEndpoint::CDRNEndpoint( const CORE::CString& channelType, const CORE::CString& address )
    : m_channelType( channelType )
    , m_address( address )
    , m_params()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNEndpoint::CDRNEndpoint( const CORE::CString& uri )
    : m_channelType()
    , m_address()
    , m_params()
{GUCEF_TRACE;

    FromString( uri );
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint::CDRNEndpoint( const CDRNEndpoint& src )
    : m_channelType( src.m_channelType )
    , m_address( src.m_address )
    , m_params( src.m_params )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNEndpoint::~CDRNEndpoint()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNEndpoint&
CDRNEndpoint::operator=( const CDRNEndpoint& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_channelType = src.m_channelType;
        m_address = src.m_address;
        m_params = src.m_params;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::operator==( const CDRNEndpoint& other ) const
{GUCEF_TRACE;

    return GetCanonicalString() == other.GetCanonicalString();
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::operator!=( const CDRNEndpoint& other ) const
{GUCEF_TRACE;

    return !( *this == other );
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::operator<( const CDRNEndpoint& other ) const
{GUCEF_TRACE;

    return GetCanonicalString() < other.GetCanonicalString();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::SchemeForChannelType( const CORE::CString& channelType )
{GUCEF_TRACE;

    if ( channelType == ChannelTypeWebSocket )
        return "ws";
    return channelType;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::ChannelTypeForScheme( const CORE::CString& scheme )
{GUCEF_TRACE;

    CORE::CString lowerScheme = scheme.Lowercase();
    if ( lowerScheme == "ws" )
        return ChannelTypeWebSocket;
    return lowerScheme;
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::FromString( const CORE::CString& uri )
{GUCEF_TRACE;

    Clear();

    Int32 schemeEnd = uri.HasSubstr( "://", true );
    if ( schemeEnd <= 0 )
        return false;

    m_channelType = ChannelTypeForScheme( uri.SubstrToIndex( (UInt32) schemeEnd, true ) );
    CORE::CString rest = uri.SubstrFromRange( (UInt32) schemeEnd + 3, uri.Length() );

    Int32 paramStart = rest.HasChar( '?', true );
    if ( paramStart >= 0 )
    {
        CORE::CString paramStr = rest.SubstrFromRange( (UInt32) paramStart + 1, rest.Length() );
        m_address = rest.SubstrToIndex( (UInt32) paramStart, true );

        CORE::CString::StringVector pairs = paramStr.ParseElements( '&', false );
        CORE::CString::StringVector::iterator i = pairs.begin();
        while ( i != pairs.end() )
        {
            const CORE::CString& pair = (*i);
            Int32 eq = pair.HasChar( '=', true );
            if ( eq > 0 )
                m_params.Set( pair.SubstrToIndex( (UInt32) eq, true ), pair.SubstrFromRange( (UInt32) eq + 1, pair.Length() ) );
            else
            if ( !pair.IsNULLOrEmpty() )
                m_params.Set( pair, CORE::CVariant( CORE::CString::Empty ) );
            ++i;
        }
    }
    else
    {
        m_address = rest;
    }

    return IsValid();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::ToStringWithAddress( const CORE::CString& address ) const
{GUCEF_TRACE;

    CORE::CString uri = SchemeForChannelType( m_channelType ) + "://" + address;
    UInt32 paramCount = m_params.GetKeyCount();
    for ( UInt32 i=0; i<paramCount; ++i )
    {
        uri += ( 0 == i ) ? "?" : "&";
        uri += m_params.GetKey( i ).AsString() + "=" + m_params.GetValue( i ).AsString();
    }
    return uri;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::ToString( void ) const
{GUCEF_TRACE;

    return ToStringWithAddress( m_address );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::GetCanonicalString( void ) const
{GUCEF_TRACE;

    CORE::CString host;
    CORE::CString port;
    COMCORE::CIPAddress address;
    if ( !SplitAddress( host, port ) || host.IsNULLOrEmpty() || !address.FromString( MakeHostAndPort( host, GetPort() ) ) )
        return ToString();
    return ToStringWithAddress( address.AddressAndPortAsString() + GetPath() );
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::IsValid( void ) const
{GUCEF_TRACE;

    CORE::CString host;
    CORE::CString port;
    return !m_channelType.IsNULLOrEmpty() && !m_address.IsNULLOrEmpty() && SplitAddress( host, port );
}

/*-------------------------------------------------------------------------*/

void
CDRNEndpoint::Clear( void )
{GUCEF_TRACE;

    m_channelType.Clear();
    m_address.Clear();
    m_params.Clear();
}

/*-------------------------------------------------------------------------*/

void
CDRNEndpoint::SetChannelType( const CORE::CString& channelType )
{GUCEF_TRACE;

    m_channelType = channelType;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNEndpoint::GetChannelType( void ) const
{GUCEF_TRACE;

    return m_channelType;
}

/*-------------------------------------------------------------------------*/

void
CDRNEndpoint::SetAddress( const CORE::CString& address )
{GUCEF_TRACE;

    m_address = address;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNEndpoint::GetAddress( void ) const
{GUCEF_TRACE;

    return m_address;
}

/*-------------------------------------------------------------------------*/

CORE::CValueList&
CDRNEndpoint::GetParams( void )
{GUCEF_TRACE;

    return m_params;
}

/*-------------------------------------------------------------------------*/

const CORE::CValueList&
CDRNEndpoint::GetParams( void ) const
{GUCEF_TRACE;

    return m_params;
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::SplitAddress( CORE::CString& host, CORE::CString& port ) const
{GUCEF_TRACE;

    host.Clear();
    port.Clear();

    CORE::CString hostAndPort = m_address;
    Int32 slash = hostAndPort.HasChar( '/', true );
    if ( slash >= 0 )
        hostAndPort = hostAndPort.SubstrToIndex( (UInt32) slash, true );

    if ( !hostAndPort.IsNULLOrEmpty() && '[' == hostAndPort[ 0 ] )
    {
        Int32 bracket = hostAndPort.HasChar( ']', true );
        if ( bracket < 0 )
            return false;
        CORE::CString inner = hostAndPort.SubstrFromRange( 1, (UInt32) bracket );
        CORE::CString rest = hostAndPort.SubstrFromRange( (UInt32) bracket + 1, hostAndPort.Length() );

        // the scope is the name or number of a network interface of the machine that uses the endpoint
        CORE::CString ip = inner;
        Int32 percent = inner.HasChar( '%', true );
        if ( percent >= 0 )
        {
            CORE::CString scope = inner.SubstrFromRange( (UInt32) percent + 1, inner.Length() );
            if ( scope.IsNULLOrEmpty() || scope.HasChar( '%', true ) >= 0 || scope.HasChar( '[', true ) >= 0 )
                return false;
            ip = inner.SubstrToIndex( (UInt32) percent, true );
        }
        COMCORE::CIPAddress parsed;
        if ( ip.HasChar( ':', true ) < 0 || ip.HasChar( '[', true ) >= 0 || !parsed.FromString( "[" + ip + "]" ) )
            return false;

        if ( !rest.IsNULLOrEmpty() )
        {
            if ( ':' != rest[ 0 ] )
                return false;
            port = rest.SubstrFromRange( 1, rest.Length() );
            if ( !IsPortText( port ) )
                return false;
        }
        host = inner;
        return true;
    }

    // an IPv6 address without brackets cannot be told apart from its port
    Int32 colon = hostAndPort.HasChar( ':', false );
    if ( colon != hostAndPort.HasChar( ':', true ) || hostAndPort.HasChar( '[', true ) >= 0 || hostAndPort.HasChar( ']', true ) >= 0 )
        return false;
    if ( colon >= 0 )
    {
        host = hostAndPort.SubstrToIndex( (UInt32) colon, true );
        port = hostAndPort.SubstrFromRange( (UInt32) colon + 1, hostAndPort.Length() );
        if ( !IsPortText( port ) )
        {
            port.Clear();
            host.Clear();
            return false;
        }
    }
    else
    {
        host = hostAndPort;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::GetHost( void ) const
{GUCEF_TRACE;

    CORE::CString host;
    CORE::CString port;
    SplitAddress( host, port );
    return host;
}

/*-------------------------------------------------------------------------*/

UInt16
CDRNEndpoint::GetPort( void ) const
{GUCEF_TRACE;

    CORE::CString host;
    CORE::CString port;
    if ( !SplitAddress( host, port ) || port.IsNULLOrEmpty() )
        return 0;
    return CORE::StringToUInt16( port, 0 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::MakeHostAndPort( const CORE::CString& host, UInt16 port )
{GUCEF_TRACE;

    if ( host.HasChar( ':', true ) >= 0 )
        return "[" + host + "]:" + CORE::UInt16ToString( port );
    return host + ":" + CORE::UInt16ToString( port );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::GetAddressKey( const CORE::CString& host )
{GUCEF_TRACE;

    UInt8 bytes[ 16 ];
    if ( host.HasChar( '/', true ) >= 0 )
    {
        UInt32 bits = 0;
        return ParseAddressPrefix( host, bytes, bits ) ? MakeAddressPrefix( bytes, bits ) : host;
    }

    COMCORE::CIPAddress address;
    if ( !address.FromString( host ) )
        return host;
    address.SetPort( 0 );
    if ( !address.IsIPv6() || address.IsLinkLocal() )
    {
        address.SetScopeId( 0 );
        return address.AddressAsString();
    }

    memcpy( bytes, address.GetIPv6Address().GetBytes(), sizeof( bytes ) );
    UInt8 ipv4[ 4 ];
    if ( GetCarriedIPv4( bytes, ipv4 ) )
    {
        return CORE::UInt32ToString( ipv4[ 0 ] ) + "." + CORE::UInt32ToString( ipv4[ 1 ] ) + "." +
               CORE::UInt32ToString( ipv4[ 2 ] ) + "." + CORE::UInt32ToString( ipv4[ 3 ] );
    }
    return MakeAddressPrefix( bytes, 64 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::GetWideAddressKey( const CORE::CString& host )
{GUCEF_TRACE;

    // the address, or a prefix of one as GetAddressKey() gives it
    UInt8 bytes[ 16 ];
    UInt32 bits = 0;
    if ( !ParseAddressPrefix( host, bytes, bits ) )
    {
        COMCORE::CIPAddress address;
        if ( !address.FromString( host ) || !address.IsIPv6() || address.IsLinkLocal() )
            return CORE::CString::Empty;
        memcpy( bytes, address.GetIPv6Address().GetBytes(), sizeof( bytes ) );
    }
    UInt8 ipv4[ 4 ];
    if ( GetCarriedIPv4( bytes, ipv4 ) )
        return CORE::CString::Empty;
    return MakeAddressPrefix( bytes, 48 );
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::ParseAddressPrefix( const CORE::CString& text, UInt8* bytes, UInt32& bits )
{GUCEF_TRACE;

    Int32 slash = text.HasChar( '/', true );
    if ( slash < 0 )
        return false;
    const CORE::CString length = text.SubstrFromRange( (UInt32) slash + 1, text.Length() );
    if ( !IsPortText( length ) )
        return false;
    bits = CORE::StringToUInt32( length, 0 );
    if ( bits < 32 || bits > 64 )
        return false;
    COMCORE::CIPAddress address;
    if ( !address.FromString( text.SubstrToIndex( (UInt32) slash, true ) ) || !address.IsIPv6() )
        return false;
    memcpy( bytes, address.GetIPv6Address().GetBytes(), 16 );
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::MakeAddressPrefix( const UInt8* bytes, UInt32 bits )
{GUCEF_TRACE;

    UInt8 masked[ 16 ];
    memset( masked, 0, sizeof( masked ) );
    memcpy( masked, bytes, bits / 8 );
    if ( 0 != bits % 8 )
        masked[ bits / 8 ] = (UInt8) ( bytes[ bits / 8 ] & ( 0xFF << ( 8 - bits % 8 ) ) );
    COMCORE::CIPAddress prefix;
    prefix.SetIPv6( masked, 0, 0 );
    return prefix.AddressAsString() + "/" + CORE::UInt32ToString( bits );
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::ResolveAddress( COMCORE::CIPAddress& address ) const
{GUCEF_TRACE;

    CORE::CString host;
    CORE::CString port;
    if ( !SplitAddress( host, port ) || host.IsNULLOrEmpty() )
        return false;
    const UInt16 portNumber = GetPort();

    if ( !address.FromString( MakeHostAndPort( host, portNumber ) ) )
    {
        COMCORE::CIPAddress::TIPAddressVector addresses;
        if ( !COMCORE::CDnsResolver::Resolve( host, portNumber, addresses ) || addresses.empty() )
            return false;
        size_t choice = 0;
        for ( size_t i=0; i<addresses.size(); ++i )
        {
            if ( addresses[ i ].IsIPv4() )
            {
                choice = i;
                break;
            }
        }
        address = addresses[ choice ];
    }

    // a scope says something for a link local address only, and the sender of a packet has none for another
    if ( !address.IsLinkLocal() )
        address.SetScopeId( 0 );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNEndpoint::ResolveEndpoints( TEndpointVector& endpoints ) const
{GUCEF_TRACE;

    endpoints.clear();
    CORE::CString host;
    CORE::CString port;
    if ( !SplitAddress( host, port ) || host.IsNULLOrEmpty() )
        return false;

    COMCORE::CIPAddress::TIPAddressVector addresses;
    if ( !COMCORE::CDnsResolver::Resolve( host, GetPort(), addresses ) || addresses.empty() )
        return false;

    COMCORE::CIPAddress::TIPAddressVector first;
    COMCORE::CIPAddress::TIPAddressVector other;
    for ( size_t i=0; i<addresses.size(); ++i )
        ( addresses[ i ].GetFamily() == addresses[ 0 ].GetFamily() ? first : other ).push_back( addresses[ i ] );

    const CORE::CString path = GetPath();
    for ( size_t i=0; i<first.size() || i<other.size(); ++i )
    {
        for ( int family=0; family<2; ++family )
        {
            const COMCORE::CIPAddress::TIPAddressVector& list = 0 == family ? first : other;
            if ( i >= list.size() )
                continue;
            CDRNEndpoint endpoint( *this );
            endpoint.m_address = list[ i ].AddressAndPortAsString() + path;
            endpoints.push_back( endpoint );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNEndpoint::GetPath( void ) const
{GUCEF_TRACE;

    Int32 slash = m_address.HasChar( '/', true );
    if ( slash < 0 )
        return CORE::CString::Empty;
    return m_address.SubstrFromRange( (UInt32) slash, m_address.Length() );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
