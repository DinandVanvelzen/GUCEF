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

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#define GUCEF_COMCORE_CIPADDRESS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_COMCORE_CIPV4ADDRESS_H
#include "gucefCOMCORE_CIPv4Address.h"
#define GUCEF_COMCORE_CIPV4ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV4ADDRESS_H ? */

#ifndef GUCEF_COMCORE_CIPV6ADDRESS_H
#include "gucefCOMCORE_CIPv6Address.h"
#define GUCEF_COMCORE_CIPV6ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV6ADDRESS_H ? */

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
 *  The address of one end of a connection: an IPv4 or an IPv6 address with a port and, for IPv6, a scope.
 *
 *  An address always has its normal form: an IPv4 address mapped into IPv6 (::ffff:1.2.3.4, which is how a socket for
 *  both families reports an IPv4 peer) is held as the IPv4 address it stands for. The same peer thus compares equal
 *  and has the same hash whichever socket it was seen on.
 *
 *  Like CIPv4Address this class uses network byte order for the port unless a function says otherwise.
 */
class GUCEF_COMCORE_EXPORT_CPP CIPAddress
{
    public:

    enum EFamily
    {
        FamilyNone = 0,     /**< holds no address */
        FamilyIPv4 = 1,
        FamilyIPv6 = 2
    };

    typedef GUCEF::vector< CIPAddress, gucef_allocator< CIPAddress > >                          TIPAddressVector;
    typedef GUCEF::set< CIPAddress, std::less< CIPAddress >, gucef_allocator< CIPAddress > >    TIPAddressSet;

    /** Holds no address, see IsValid() */
    CIPAddress( void );

    /** The IPv4 address with its port */
    explicit CIPAddress( const CIPv4Address& address );

    /**
     *  @param scopeId  the index of the network interface a link local address belongs to, 0 for none
     */
    CIPAddress( const CIPv6Address& address      ,
                const UInt16 portInHostByteOrder ,
                const UInt32 scopeId = 0         );

    /** The address that stands for every local address of the family */
    static CIPAddress GetAny( EFamily family, const UInt16 portInHostByteOrder = 0 );

    /** The address of the machine itself: 127.0.0.1 or ::1 */
    static CIPAddress GetLoopback( EFamily family, const UInt16 portInHostByteOrder = 0 );

    void Clear( void );

    /** Both values in network byte order */
    void SetIPv4( const UInt32 addressInNetworkByteOrder ,
                  const UInt16 portInNetworkByteOrder    );

    /**
     *  @param address  the 16 bytes of the address in network byte order. A mapped IPv4 address becomes that IPv4 address
     */
    void SetIPv6( const UInt8* address                ,
                  const UInt16 portInNetworkByteOrder ,
                  const UInt32 scopeId = 0            );

    /**
     *  Understands an address with or without a port. An IPv6 address with a port has brackets:
     *      1.2.3.4   1.2.3.4:80   2001:db8::1   [2001:db8::1]   [2001:db8::1]:80   fe80::1%3   [fe80::1%3]:80
     *  The scope is the index of a network interface, or its name on systems other than MS Windows.
     *  Host names are not looked up, see CDnsResolver.
     *
     *  @return false if the text is no such address, this object is then left as it was. Without a port in the text it is 0.
     */
    bool FromString( const CString& text );

    /** The address with the scope if it has one, without brackets. Empty when there is no address */
    CString AddressAsString( void ) const;

    CString PortAsString( void ) const;

    /** What FromString() understands: 1.2.3.4:80 or [2001:db8::1]:80 or [fe80::1%3]:80. Empty when there is no address */
    CString AddressAndPortAsString( void ) const;

    EFamily GetFamily( void ) const;

    bool IsValid( void ) const;

    bool IsIPv4( void ) const;

    bool IsIPv6( void ) const;

    /** Port in network byte order */
    UInt16 GetPort( void ) const;

    void SetPort( const UInt16 portInNetworkByteOrder );

    UInt16 GetPortInHostByteOrder( void ) const;

    void SetPortInHostByteOrder( const UInt16 port );

    /** Index of the network interface a link local IPv6 address belongs to, 0 for none */
    UInt32 GetScopeId( void ) const;

    /** Ignored unless this is an IPv6 address */
    void SetScopeId( const UInt32 scopeId );

    /** With the port. CIPv4Address::None with the port when this is not an IPv4 address */
    CIPv4Address GetIPv4Address( void ) const;

    /** An IPv4 address is given in its mapped form. All zeroes when there is no address */
    CIPv6Address GetIPv6Address( void ) const;

    /** 0.0.0.0 or :: */
    bool IsAny( void ) const;

    /** 127.0.0.0/8 or ::1 */
    bool IsLoopback( void ) const;

    bool IsMulticast( void ) const;

    /** 169.254.0.0/16 or fe80::/10 */
    bool IsLinkLocal( void ) const;

    /** Compares everything but the port */
    bool HasSameAddress( const CIPAddress& other ) const;

    bool operator==( const CIPAddress& other ) const;

    bool operator!=( const CIPAddress& other ) const;

    /** IPv4 before IPv6, then by address, scope and port */
    bool operator<( const CIPAddress& other ) const;

    /** Equal addresses have equal hashes. Not a hash for security */
    UInt64 GetHash( void ) const;

    private:

    int CompareAddress( const CIPAddress& other ) const;

    UInt8 m_address[ 16 ];      /**< network byte order, an IPv4 address in its mapped form */
    UInt32 m_scopeId;
    UInt16 m_port;              /**< network byte order */
    UInt8 m_family;             /**< EFamily */
};

/*-------------------------------------------------------------------------*/

inline CString ToString( const CIPAddress& address ) { return address.AddressAndPortAsString(); }

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COMCORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#ifdef GUCEF_STL_HAVE_CXX11_FEATURES
namespace std {

template <>
struct hash< GUCEF::COMCORE::CIPAddress >
{
    size_t operator()( const GUCEF::COMCORE::CIPAddress& value ) const { return (size_t) value.GetHash(); }
};

} /* namespace std */
#endif /* GUCEF_STL_HAVE_CXX11_FEATURES ? */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */
