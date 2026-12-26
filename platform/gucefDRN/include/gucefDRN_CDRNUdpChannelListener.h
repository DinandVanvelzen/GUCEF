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

#ifndef GUCEF_DRN_CDRNUDPCHANNELLISTENER_H
#define GUCEF_DRN_CDRNUDPCHANNELLISTENER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

#ifndef GUCEF_DRN_CDRNUDPSENDBATCH_H
#include "gucefDRN_CDRNUdpSendBatch.h"
#define GUCEF_DRN_CDRNUDPSENDBATCH_H
#endif /* GUCEF_DRN_CDRNUDPSENDBATCH_H ? */

#ifndef GUCEF_DRN_CIDRNCHANNELLISTENER_H
#include "gucefDRN_CIDRNChannelListener.h"
#define GUCEF_DRN_CIDRNCHANNELLISTENER_H
#endif /* GUCEF_DRN_CIDRNCHANNELLISTENER_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {

namespace COMCORE {
class CUDPSocket;
}

namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CDRNUdpChannel;

/**
 *  Accepts "udp" channels: one socket, the datagrams are handed to a channel per remote address.
 *
 *  The parameter "bindAddress" names the address to listen on. Without it the host of the endpoint does: what it says
 *  is bound, in the family of that address and no other ("127.0.0.1" loopback only, "0.0.0.0" all of IPv4, "[::]" all
 *  of IPv6, "localhost" 127.0.0.1; another name is not looked up and stands for all of IPv4, with a warning), and
 *  Listen() fails when it cannot be bound, or when the host is digits and dots which are no address. A server whose host is its public address behind a NAT names what to bind with "bindAddress". Without a host both families are listened on,
 *  each with its own socket on the same port: the parameter "ipv6=false" leaves the IPv6 one out, and where it cannot
 *  be had the listener works for IPv4 and says so. The parameter "receiveBuffer" is
 *  the size in bytes of the buffer of the system for what arrives (DefaultReceiveBufferSize). A socket which is
 *  lost is told as ListenerErrorEvent and opened again after a pause; IsListening() is true while one works.
 *
 *  Replies leave from the address the system picks for the destination: on a machine with several addresses of a family,
 *  listen on one of them when peers reach it by another than that one.
 *
 *  A listener is used by one thread at a time, as are its channels.
 *
 *  With stateless cookies (the default, CDRNSecurityPolicy::statelessCookies) nothing is kept for an unknown
 *  address: its DRN packet is answered with a HELLO_RETRY that carries a cookie, an HMAC of family, address, port and
 *  current time window under a secret of the listener. Only a COOKIE_ECHO with a valid cookie (of this window or
 *  the one before) creates a channel. A spoofed address never sees the cookie, so it never gets state; the retry
 *  is never larger than what it answers. Without cookies the first datagram that looks like a DRN packet creates
 *  a channel.
 */
class GUCEF_DRN_EXPORT_CPP CDRNUdpChannelListener : public CIDRNChannelListener
{
    public:

    static const UInt32 DefaultReceiveBufferSize = 1024 * 1024;

    CDRNUdpChannelListener( void );

    virtual ~CDRNUdpChannelListener();

    virtual bool Listen( const CDRNEndpoint& local ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void StopListening( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsListening( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CDRNEndpoint GetListenEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void ApplySecurityPolicy( const CDRNSecurityPolicy& policy ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    UInt32 GetChannelCount( void ) const;

    /** Stateless cookies before any state for an address, to be set before Listen(), default true */
    void SetStatelessCookies( bool enabled );

    bool IsUsingStatelessCookies( void ) const;

    /** HELLO_RETRY datagrams sent */
    UInt32 GetCookieRetryCount( void ) const;

    /** COOKIE_ECHO datagrams of unknown addresses with a cookie that was not valid */
    UInt32 GetInvalidCookieCount( void ) const;

    /** The socket of the listener, for asking a STUN server what the port looks like from the outside: that of IPv4 where there is one */
    COMCORE::CUDPSocket* GetSocket( void ) const;

    /** The socket for IPv6, NULL when the listener has none */
    COMCORE::CUDPSocket* GetIPv6Socket( void ) const;

    /** Datagrams that were not sent */
    UInt32 GetSendFailureCount( void ) const;

    /** Calls of a socket that sent what waited in passes */
    UInt32 GetSendCallCount( void ) const;

    /** Datagrams of the IPv6 socket that claimed to come from an IPv4 address, and were dropped */
    UInt32 GetForeignFamilyCount( void ) const;

    protected:

    /** The cookie of a source of IPv6 in a time window: its address, scope and port */
    void MakeCookieMac( const COMCORE::CIPAddress& source, UInt32 window, UInt8* mac ) const;

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNUdpChannel;

    typedef GUCEF::map< COMCORE::CIPv4Address, CDRNUdpChannel* > TChannelMapIPv4;
    typedef GUCEF::map< COMCORE::CIPAddress, CDRNUdpChannel* > TChannelMapIPv6;

    CDRNUdpChannelListener( const CDRNUdpChannelListener& src );
    CDRNUdpChannelListener& operator=( const CDRNUdpChannelListener& src );

    bool SendTo( const COMCORE::CIPv4Address& remote, const void* data, UInt32 size );
    bool SendTo( const COMCORE::CIPAddress& remote, const void* data, UInt32 size );
    void OnChannelClosed( CDRNUdpChannel* channel );
    CDRNUdpChannel* FindChannel( const COMCORE::CIPv4Address& remote );
    CDRNUdpChannel* FindChannel( const COMCORE::CIPAddress& remote );
    void AddChannel( const COMCORE::CIPv4Address& remote, CDRNUdpChannel* channel );
    void AddChannel( const COMCORE::CIPAddress& remote, CDRNUdpChannel* channel );
    void MakeCookieMac( const COMCORE::CIPv4Address& source, UInt32 window, UInt8* mac ) const;
    void MakeCookieMac( UInt8 family, const void* address, UInt32 addressSize, UInt32 scope, UInt16 port, UInt32 window, UInt8* mac ) const;

    /** What happens to a datagram is the same for both families */
    template < class TAddress >
    void OnDatagram( const TAddress& source, const CORE::CDynamicBuffer& data );
    template < class TAddress >
    void AcceptChannel( const TAddress& source, const UInt8* packet, UInt32 packetSize );
    template < class TAddress >
    bool IsCookieValid( const TAddress& source, const UInt8* cookie, UInt32 size ) const;
    template < class TAddress >
    void SendHelloRetry( const TAddress& source );

    /** A received datagram of the socket of either family, a CUDPSocket::TPacketEntry */
    template < class TPacketEntry >
    void OnPacketEntry( bool isIPv6, const TPacketEntry& entry );

    bool Open( COMCORE::CUDPSocket*& socket, const COMCORE::CIPAddress& address, UInt32 receiveBufferSize );
    bool OpenSockets( const CDRNEndpoint& local, UInt16 port, UInt32 receiveBufferSize );
    void SetDontFragment( bool isIPv6, bool dontFragment );
    void BeginSendBatch( void );
    void EndSendBatch( void );
    void TakeRefusals( void );

    COMCORE::CUDPSocket* m_socket;          /**< IPv4 */
    COMCORE::CUDPSocket* m_socket6;         /**< IPv6 */
    bool m_useSocket;                       /**< whether the listener listens with m_socket */
    bool m_useSocket6;
    CDRNUdpSendBatch m_batch;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    CDRNEndpoint m_listenEndpoint;
    UInt32 m_maxPacketSize;
    TChannelMapIPv4 m_channels4;
    TChannelMapIPv6 m_channels6;
    COMCORE::CIPv4Address m_lastSource4;    /**< the channel of the last datagram, saves the lookup for bursts */
    CDRNUdpChannel* m_lastChannel4;
    COMCORE::CIPAddress m_lastSource6;
    CDRNUdpChannel* m_lastChannel6;
    bool m_statelessCookies;
    UInt8 m_cookieSecret[ 32 ];
    UInt32 m_cookieRetries;
    UInt32 m_invalidCookies;
    UInt32 m_foreignFamily;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNUDPCHANNELLISTENER_H ? */
