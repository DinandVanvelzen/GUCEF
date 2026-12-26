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

#ifndef GUCEF_DRN_CDRNENDPOINT_H
#define GUCEF_DRN_CDRNENDPOINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CVALUELIST_H
#include "CValueList.h"
#define GUCEF_CORE_CVALUELIST_H
#endif /* GUCEF_CORE_CVALUELIST_H ? */

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

#ifndef GUCEF_DRN_MACROS_H
#include "gucefDRN_macros.h"
#define GUCEF_DRN_MACROS_H
#endif /* GUCEF_DRN_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Where a channel connects to or listens on.
 *
 *  The URI form is <scheme>://<address>[?key=value&key=value]: tcp://host:port, udp://host:port,
 *  ws://host:port/path (channel type "websocket"), relay://relayhost:port/session/peerId.
 *  The address is everything between "://" and the parameters. Unknown schemes are channel types of their own
 *  (plugins, test decorators).
 *
 *  The host is a name, an IPv4 address or an IPv6 address in brackets, with a scope for a link local one:
 *  udp://[2001:db8::1]:4000, udp://[fe80::1%eth0]:4000. An empty host (udp://:4000) is for listening on every
 *  address of both families. Text with brackets or more than one colon which is not of that form is not an
 *  endpoint: FromString() fails and IsValid() is false.
 *
 *  The text is kept as it was given: ToString() of a parsed endpoint parses back to the same endpoint. Endpoints are
 *  compared by their address where the host is one, however it is written (GetCanonicalString()).
 */
class GUCEF_DRN_EXPORT_CPP CDRNEndpoint
{
    public:

    static const CORE::CString ChannelTypeTcp;
    static const CORE::CString ChannelTypeUdp;
    static const CORE::CString ChannelTypeWebSocket;
    static const CORE::CString ChannelTypeRelay;

    typedef GUCEF::vector< CDRNEndpoint > TEndpointVector;

    CDRNEndpoint( void );

    CDRNEndpoint( const CORE::CString& channelType, const CORE::CString& address );

    /** Parses the URI form, see IsValid() for the outcome */
    explicit CDRNEndpoint( const CORE::CString& uri );

    CDRNEndpoint( const CDRNEndpoint& src );

    ~CDRNEndpoint();

    CDRNEndpoint& operator=( const CDRNEndpoint& src );

    bool operator==( const CDRNEndpoint& other ) const;
    bool operator!=( const CDRNEndpoint& other ) const;
    bool operator<( const CDRNEndpoint& other ) const;

    bool FromString( const CORE::CString& uri );

    CORE::CString ToString( void ) const;

    bool IsValid( void ) const;

    void Clear( void );

    void SetChannelType( const CORE::CString& channelType );
    const CORE::CString& GetChannelType( void ) const;

    void SetAddress( const CORE::CString& address );
    const CORE::CString& GetAddress( void ) const;

    CORE::CValueList& GetParams( void );
    const CORE::CValueList& GetParams( void ) const;

    /** The host part of a host:port[/path] address, an IPv6 address without its brackets */
    CORE::CString GetHost( void ) const;

    /** The port of a host:port[/path] address, 0 if there is none */
    UInt16 GetPort( void ) const;

    /** The path of a host:port/path address including the leading '/', empty if there is none */
    CORE::CString GetPath( void ) const;

    /** host:port for an address, with the brackets an IPv6 address needs */
    static CORE::CString MakeHostAndPort( const CORE::CString& host, UInt16 port );

    /** ToString() with a literal address written one way only: what endpoints are compared by, for use as a key */
    CORE::CString GetCanonicalString( void ) const;

    /**
     *  What limits and bans count as one remote address: an IPv4 address by itself, also when it is given in its
     *  mapped form; an IPv6 address which carries an IPv4 address (6to4, Teredo, NAT64, IPv4-compatible) as that
     *  IPv4 address; any other IPv6 address as the /64 it is in, "2001:db8:1:2::/64", which is also understood as
     *  input, as are other prefixes of 32 to 63 bits. A link local address counts by itself, without its scope.
     *  Other text is returned as it is.
     */
    static CORE::CString GetAddressKey( const CORE::CString& host );

    /** The /48 an IPv6 address counted by its /64, or such a /64, is in, empty for any other */
    static CORE::CString GetWideAddressKey( const CORE::CString& host );

    /**
     *  Reads "address/bits" of an IPv6 address with 32 to 64 bits
     *  @param bytes 16 bytes which get the address
     */
    static bool ParseAddressPrefix( const CORE::CString& text, UInt8* bytes, UInt32& bits );

    /** "address/bits" for the first bits of the 16 bytes of an IPv6 address */
    static CORE::CString MakeAddressPrefix( const UInt8* bytes, UInt32 bits );

    /**
     *  The address to use for the host and port: the address in the text, or else the first IPv4 address of the name,
     *  or its first address when it has no IPv4 one. Blocks for the duration of a name lookup.
     */
    bool ResolveAddress( COMCORE::CIPAddress& address ) const;

    /**
     *  One endpoint per address of the host, with the address written out and the same path and parameters. They are
     *  in the order in which the system advises to try them, with the families alternating (RFC 8305).
     *  Blocks for the duration of a name lookup. @return false if the host has no address
     */
    bool ResolveEndpoints( TEndpointVector& endpoints ) const;

    /** The URI scheme used for a channel type: "ws" for "websocket", the type itself otherwise */
    static CORE::CString SchemeForChannelType( const CORE::CString& channelType );

    /** The channel type for a URI scheme: "websocket" for "ws", the scheme itself otherwise */
    static CORE::CString ChannelTypeForScheme( const CORE::CString& scheme );

    private:

    /** @return false if the host and port part of the address is malformed */
    bool SplitAddress( CORE::CString& host, CORE::CString& port ) const;

    /** The URI form with this address */
    CORE::CString ToStringWithAddress( const CORE::CString& address ) const;

    CORE::CString m_channelType;
    CORE::CString m_address;
    CORE::CValueList m_params;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNENDPOINT_H ? */
