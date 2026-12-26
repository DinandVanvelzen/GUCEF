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

#include <math.h>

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

#include "CHostAddress.h"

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

CHostAddress::CHostAddress( void )
    : m_hostname()
    , m_aliases()
    , m_ipv4()
    , m_ipv6()
    , m_ipv6Port( 0 )
    , m_ipv6ScopeId( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHostAddress::CHostAddress( const CHostAddress& src )
    : m_hostname( src.m_hostname )
    , m_aliases( src.m_aliases )
    , m_ipv4( src.m_ipv4 )
    , m_ipv6( src.m_ipv6 )
    , m_ipv6Port( src.m_ipv6Port )
    , m_ipv6ScopeId( src.m_ipv6ScopeId )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CHostAddress::CHostAddress( const CIPv4Address& ipAddress ,
                            const CORE::CString& hostname )
    : m_hostname( hostname )
    , m_aliases()
    , m_ipv4()
    , m_ipv6()
    , m_ipv6Port( 0 )
    , m_ipv6ScopeId( 0 )
{GUCEF_TRACE;

    m_ipv4.push_back( ipAddress );
}

/*-------------------------------------------------------------------------*/

CHostAddress::CHostAddress( const CIPAddress& ipAddress   ,
                            const CORE::CString& hostname )
    : m_hostname()
    , m_aliases()
    , m_ipv4()
    , m_ipv6()
    , m_ipv6Port( 0 )
    , m_ipv6ScopeId( 0 )
{GUCEF_TRACE;

    *this = ipAddress;
    m_hostname = hostname;
}

/*-------------------------------------------------------------------------*/

CHostAddress::CHostAddress( const CORE::CString& hostname ,
                            const UInt16 port             )
    : m_hostname( hostname )
    , m_aliases()
    , m_ipv4()
    , m_ipv6()
    , m_ipv6Port( 0 )
    , m_ipv6ScopeId( 0 )
{GUCEF_TRACE;

    SetHostnameAndPort( hostname, port );
}

/*-------------------------------------------------------------------------*/

CHostAddress::CHostAddress( const CORE::CString& hostAndPort )
    : m_hostname()
    , m_aliases()
    , m_ipv4()
    , m_ipv6()
    , m_ipv6Port( 0 )
    , m_ipv6ScopeId( 0 )
{GUCEF_TRACE;

    SetHostnameAndPort( hostAndPort );
}

/*-------------------------------------------------------------------------*/

CHostAddress::~CHostAddress()
{GUCEF_TRACE;

    Clear();
}

/*-------------------------------------------------------------------------*/

/** Whether the text is a number which is no port */
static bool
IsNumberBeyondPorts( const char* text )
{GUCEF_TRACE;

    const bool isNegative = '-' == *text;
    if ( isNegative )
        ++text;
    if ( '\0' == *text )
        return false;

    UInt32 value = 0;
    for ( ; '\0' != *text; ++text )
    {
        if ( *text < '0' || *text > '9' )
            return false;
        if ( value <= GUCEF_UINT16MAX )
            value = value * 10 + (UInt32) ( *text - '0' );
    }
    return value > GUCEF_UINT16MAX || ( isNegative && value > 0 );
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::SetHostnameAndPort( const CORE::CString& hostAndPort )
{GUCEF_TRACE;

    UInt16 newPort = 0;
    UInt16 currentPort = GetPortInHostByteOrder();
    CORE::CString varResolvedHostAndPort = CORE::ResolveVars( hostAndPort );

    Clear();

    if ( !varResolvedHostAndPort.IsNULLOrEmpty() )
    {
        const char* chars = varResolvedHostAndPort.C_String();
        const char* colon = strchr( chars, ':' );

        // a bracket or a second colon: an IPv6 address, which there is nothing to look up for
        if ( '[' == chars[ 0 ] || ( GUCEF_NULL != colon && GUCEF_NULL != strchr( colon+1, ':' ) ) )
        {
            CIPAddress literal;
            if ( !literal.FromString( varResolvedHostAndPort ) || !literal.IsIPv6() )
                return false;

            // only a port after brackets replaces the current one
            if ( '[' != chars[ 0 ] || ']' == chars[ strlen( chars )-1 ] )
                literal.SetPortInHostByteOrder( currentPort );
            *this = literal;
            return true;
        }

        if ( GUCEF_NULL != colon && IsNumberBeyondPorts( colon+1 ) )
            return false;
    }

    Int32 sepCharIndex = varResolvedHostAndPort.HasChar( ':', false );
    if ( sepCharIndex >= 0 )
    {
        m_hostname = varResolvedHostAndPort.SubstrToIndex( sepCharIndex, true );
        newPort = CORE::StringToUInt16( varResolvedHostAndPort.SubstrToIndex( sepCharIndex+1, false ), currentPort );
    }
    else
    {
        m_hostname = varResolvedHostAndPort;
        newPort = currentPort;
    }

    if ( !m_hostname.IsNULLOrEmpty() )
    {
        return CDnsResolver::Resolve( m_hostname ,
                                      newPort    ,
                                      m_aliases  ,
                                      m_ipv4     ,
                                      m_ipv6     );
    }

    return false;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::SetHostnameAndPort( const CORE::CString& host ,
                                  UInt16 portInHostOrder    )
{GUCEF_TRACE;

    Clear();

    if ( !host.IsNULLOrEmpty() )
    {
        // the colons of an IPv6 address are part of it
        CIPAddress literal;
        const bool isIPv6Literal = literal.FromString( host ) && literal.IsIPv6() && 0 == literal.GetPort();

        Int32 sepCharIndex = host.HasChar( ':', false );
        if ( sepCharIndex >= 0 && !isIPv6Literal )
        {
            // we only take the dns portion not the port since a port was explicitly distinctly provided
            // as such we'd consider that an override
            m_hostname = host.SubstrToIndex( sepCharIndex, true );
        }
        else
        {
            // brackets are not part of the address
            m_hostname = isIPv6Literal && '[' == host.C_String()[ 0 ] ? literal.AddressAsString() : host;
        }

        m_ipv6Port = CIPv4Address::HostByteOrderToNetworkByteOrder( portInHostOrder );
        return CDnsResolver::Resolve( m_hostname      ,
                                      portInHostOrder ,
                                      m_aliases       ,
                                      m_ipv4          ,
                                      m_ipv6          );
    }
    else
    {
        CIPv4Address ipv4;
        ipv4.SetAddress( INADDR_ANY );
        ipv4.SetPortInHostByteOrder( portInHostOrder );
        m_ipv4.push_back( ipv4 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::SetPortInHostByteOrder( UInt16 portInHostOrder )
{GUCEF_TRACE;

    CIPv4Address::TIPv4AddressVector::iterator i = m_ipv4.begin();
    while ( i != m_ipv4.end() )
    {
        CIPv4Address& ipv4 = (*i);
        ipv4.SetPortInHostByteOrder( portInHostOrder );
        ++i;
    }
    if ( !m_ipv6.empty() )
        m_ipv6Port = CIPv4Address::HostByteOrderToNetworkByteOrder( portInHostOrder );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::SetHostname( const CORE::CString& hostName )
{GUCEF_TRACE;

    UInt16 currentPort = GetPortInHostByteOrder();

    Clear();

    m_hostname = hostName;
    m_ipv6Port = CIPv4Address::HostByteOrderToNetworkByteOrder( currentPort );
    return CDnsResolver::Resolve( m_hostname  ,
                                  currentPort ,
                                  m_aliases   ,
                                  m_ipv4      ,
                                  m_ipv6      );
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CHostAddress::GetHostname( void ) const
{GUCEF_TRACE;

    return m_hostname;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::Refresh( void )
{GUCEF_TRACE;

    // made from an IPv6 address: there is no name to look up again
    if ( m_ipv4.empty() && !m_ipv6.empty() && !HasDnsBasedHostname() )
        return true;

    UInt16 currentPort = GetPortInHostByteOrder();

    m_aliases.clear();
    m_ipv4.clear();
    m_ipv6.clear();
    m_ipv6Port = CIPv4Address::HostByteOrderToNetworkByteOrder( currentPort );

    return CDnsResolver::Resolve( m_hostname  ,
                                  currentPort ,
                                  m_aliases   ,
                                  m_ipv4      ,
                                  m_ipv6      );
}

/*-------------------------------------------------------------------------*/

UInt16
CHostAddress::GetPortInHostByteOrder( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        return m_ipv4.front().GetPortInHostByteOrder();
    }
    if ( !m_ipv6.empty() )
    {
        return ntohs( m_ipv6Port );
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

UInt16
CHostAddress::GetPortInNetworkByteOrder( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        return m_ipv4.front().GetPort();
    }
    if ( !m_ipv6.empty() )
    {
        return m_ipv6Port;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHostAddress::PortAsString( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        return m_ipv4.front().PortAsString();
    }
    if ( !m_ipv6.empty() )
    {
        return GetFirstIPAddress().PortAsString();
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHostAddress::HostnameAndPortAsString( void ) const
{GUCEF_TRACE;

    // the colons of an IPv6 address would run into the one of the port
    if ( m_hostname.HasChar( ':', false ) >= 0 )
        return "[" + m_hostname + "]:" + PortAsString();
    return m_hostname + ':' + PortAsString();
}

/*-------------------------------------------------------------------------*/

void
CHostAddress::Clear( void )
{GUCEF_TRACE;

    m_hostname.Clear();
    m_aliases.clear();
    m_ipv4.clear();
    m_ipv6.clear();
    m_ipv6Port = 0;
    m_ipv6ScopeId = 0;
}

/*-------------------------------------------------------------------------*/

CHostAddress&
CHostAddress::operator=( const CHostAddress& src )
{GUCEF_TRACE;

    Assign( src, true );
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CHostAddress::Assign( const CHostAddress& src, bool copyPort )
{
    if ( this != &src )
    {
        if ( copyPort )
        {
            m_hostname = src.m_hostname;
            m_aliases = src.m_aliases;
            m_ipv4 = src.m_ipv4;
            m_ipv6 = src.m_ipv6;
            m_ipv6Port = src.m_ipv6Port;
            m_ipv6ScopeId = src.m_ipv6ScopeId;
        }
        else
        {
            UInt16 currentPortInNetworkByteOrder = GetPortInNetworkByteOrder();
            Clear();

            m_hostname = src.m_hostname;
            m_aliases = src.m_aliases;

            CIPv4Address::TIPv4AddressVector::const_iterator i = src.m_ipv4.begin();
            while ( i != src.m_ipv4.end() )
            {
                const CIPv4Address& srcIpv4 = (*i);
                m_ipv4.push_back( CIPv4Address( srcIpv4.GetAddress(), currentPortInNetworkByteOrder ) );
                ++i;
            }
            if ( !src.m_ipv6.empty() )
            {
                m_ipv6 = src.m_ipv6;
                m_ipv6Port = currentPortInNetworkByteOrder;
                m_ipv6ScopeId = src.m_ipv6ScopeId;
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::Equals( const CHostAddress& other, bool compareEverything )
{GUCEF_TRACE;

    if ( m_hostname != other.m_hostname )
        return false;

    if ( compareEverything )
    {
        return m_aliases == other.m_aliases &&
               m_ipv4 == other.m_ipv4       &&
               m_ipv6 == other.m_ipv6       &&
               m_ipv6Port == other.m_ipv6Port &&
               m_ipv6ScopeId == other.m_ipv6ScopeId;
    }

    return true;
}


/*-------------------------------------------------------------------------*/

CHostAddress&
CHostAddress::operator=( const CIPv4Address& src )
{GUCEF_TRACE;

    Clear();

    m_hostname = src.AddressAsString();
    m_ipv4.push_back( src );

    return *this;
}

/*-------------------------------------------------------------------------*/

CHostAddress&
CHostAddress::operator=( const CIPAddress& src )
{GUCEF_TRACE;

    Clear();

    m_hostname = src.AddressAsString();
    if ( src.IsIPv4() )
    {
        m_ipv4.push_back( src.GetIPv4Address() );
    }
    else
    if ( src.IsIPv6() )
    {
        m_ipv6.push_back( src.GetIPv6Address() );
        m_ipv6Port = src.GetPort();
        m_ipv6ScopeId = src.GetScopeId();
    }

    return *this;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::operator==( const CHostAddress& other ) const
{GUCEF_TRACE;

    return m_hostname == other.m_hostname;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::operator!=( const CHostAddress& other ) const
{GUCEF_TRACE;

    return m_hostname != other.m_hostname;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::operator<( const CHostAddress& other ) const
{GUCEF_TRACE;

    return m_hostname < other.m_hostname;
}

/*-------------------------------------------------------------------------*/

CIPv4Address::TIPv4AddressVector&
CHostAddress::GetIPv4Addresses( void )
{GUCEF_TRACE;

    return m_ipv4;
}

/*-------------------------------------------------------------------------*/

const CIPv4Address::TIPv4AddressVector&
CHostAddress::GetIPv4Addresses( void ) const
{GUCEF_TRACE;

    return m_ipv4;
}

/*-------------------------------------------------------------------------*/

CString 
CHostAddress::GetIPv4AddressesAsString( char delimiter ) const
{GUCEF_TRACE;

    CString result;
    CIPv4Address::TIPv4AddressVector::const_iterator i = m_ipv4.begin();
    while ( i != m_ipv4.end() )
    {
        if ( !result.IsNULLOrEmpty() )
            result += delimiter; 
        result += (*i).AddressAndPortAsString();
        ++i;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

const CIPv4Address&
CHostAddress::GetRandomIPv4Address( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        float fractionalIndex = ( static_cast< float >( std::rand() ) / RAND_MAX ) * static_cast< float >( m_ipv4.size() );
        UInt32 index = static_cast< UInt32 >( round( fractionalIndex ) );
        if ( index >= m_ipv4.size() )
            index = static_cast< UInt32 >( m_ipv4.size() - 1 );
        return m_ipv4[ index ];
    }
    return CIPv4Address::None;
}

/*-------------------------------------------------------------------------*/

const CIPv4Address&
CHostAddress::GetFirstIPv4Address( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        return m_ipv4.front();
    }
    return CIPv4Address::None;
}

/*-------------------------------------------------------------------------*/

CIPAddress
CHostAddress::GetFirstIPAddress( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
        return CIPAddress( m_ipv4.front() );
    if ( !m_ipv6.empty() )
        return CIPAddress( m_ipv6.front(), GetPortInHostByteOrder(), m_ipv6ScopeId );
    return CIPAddress();
}

/*-------------------------------------------------------------------------*/

CIPv6Address::TIPv6AddressVector&
CHostAddress::GetIPv6Addresses( void )
{GUCEF_TRACE;

    return m_ipv6;
}

/*-------------------------------------------------------------------------*/

const CIPv6Address::TIPv6AddressVector&
CHostAddress::GetIPv6Addresses( void ) const
{GUCEF_TRACE;

    return m_ipv6;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHostAddress::GetFirstAddressAndPortAsString( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        return m_ipv4.front().AddressAndPortAsString();
    }
    if ( !m_ipv6.empty() )
    {
        return GetFirstIPAddress().AddressAndPortAsString();
    }
    return m_hostname;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CHostAddress::GetFirstAddressAsString( void ) const
{GUCEF_TRACE;

    if ( !m_ipv4.empty() )
    {
        return m_ipv4.front().AddressAsString();
    }
    if ( !m_ipv6.empty() )
    {
        return GetFirstIPAddress().AddressAsString();
    }
    return m_hostname;
}

/*-------------------------------------------------------------------------*/

bool
CHostAddress::IsIPv4Only( void ) const
{GUCEF_TRACE;

    bool hostnameIsIPv4 = false;
    if ( !m_hostname.IsNULLOrEmpty() )
    {
        hostnameIsIPv4 = ( 0 != CORE::Check_If_IPv4( m_hostname.C_String() ) );
    }    
    
    return hostnameIsIPv4 && !m_ipv4.empty() && m_ipv6.empty(); 
}

/*-------------------------------------------------------------------------*/

bool 
CHostAddress::IsDnsWithIPv4Only( void ) const
{GUCEF_TRACE;

    return !m_hostname.IsNULLOrEmpty() && !m_ipv4.empty() && m_ipv6.empty(); 
}

/*-------------------------------------------------------------------------*/

bool 
CHostAddress::HasDnsBasedHostname( void ) const
{GUCEF_TRACE;

    // a colon is part of every IPv6 address and of no DNS name
    return !m_hostname.IsNULLOrEmpty() && ( 0 == CORE::Check_If_IPv4( m_hostname.C_String() ) ) && m_hostname.HasChar( ':', false ) < 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
