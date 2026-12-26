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

#ifndef GUCEF_DRN_CDRNUDPCHANNEL_H
#define GUCEF_DRN_CDRNUDPCHANNEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COMCORE_CIPADDRESS_H
#include "gucefCOMCORE_CIPAddress.h"
#define GUCEF_COMCORE_CIPADDRESS_H
#endif /* GUCEF_COMCORE_CIPADDRESS_H ? */

#ifndef GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#include "gucefCOMCORE_CDestructionWatch.h"
#define GUCEF_COMCORE_CDESTRUCTIONWATCH_H
#endif /* GUCEF_COMCORE_CDESTRUCTIONWATCH_H ? */

#ifndef GUCEF_DRN_CIDRNCHANNEL_H
#include "gucefDRN_CIDRNChannel.h"
#define GUCEF_DRN_CIDRNCHANNEL_H
#endif /* GUCEF_DRN_CIDRNCHANNEL_H ? */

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

class CDRNUdpChannelListener;
class CDRNUdpSendBatch;

/**
 *  The "udp" channel: one DRN packet is one datagram, with a budget of 1200 bytes (endpoint parameter
 *  "maxPacketSize", from MinDatagramSize to MaxDatagramSize: what is outside of that is taken as the nearest of them,
 *  as endpoints come from other nodes too). The transport loses and reorders: the link layer adds the reliability for the reliable lanes.
 *  A connecting channel owns a socket on an ephemeral port and is connected as soon as Connect() returns;
 *  an accepted channel shares the socket of its CDRNUdpChannelListener.
 *  A connecting channel answers a HELLO_RETRY of the listener: it sends its last packet again with the cookie in
 *  front (COOKIE_ECHO) and keeps the cookie in front of what it sends until a DRN packet of the listener arrives.
 *
 *  A connecting channel opens a socket of the family of the address it connects to, with a buffer of the system for
 *  what arrives as large as that of a listener (endpoint parameter "receiveBuffer", 0 = that of the socket class): what
 *  arrives between two pulses has to fit. What is sent while several
 *  received datagrams are delivered, or between BeginSendBatch() and EndSendBatch(), leaves together at the end.
 *  Sending opens no socket. A datagram that could not be sent is lost like one the network drops, and is counted.
 *
 *  Datagrams may be fragmented, unless SetDontFragment() says otherwise. One that the system then refuses as too
 *  large is told by TakeRefusedPacketSize().
 *
 *  A channel is used by one thread at a time.
 */
class GUCEF_DRN_EXPORT_CPP CDRNUdpChannel : public CIDRNChannel
{
    public:

    /** The largest budget: a jumbo frame. With a cookie it fits in the 9216 bytes a COMCORE::CUDPSocket reads a datagram into; of a larger one the end is lost */
    static const UInt32 MaxDatagramSize = 9000;

    /** The smallest budget: every IPv4 network passes this much, and a handshake fits */
    static const UInt32 MinDatagramSize = 548;

    /** The budget an endpoint asks for, within the limits */
    static UInt32 GetDatagramSize( const CDRNEndpoint& endpoint );

    /** The largest datagram an Ethernet interface takes */
    static const UInt32 EthernetPacketLimitIPv4 = 1472;
    static const UInt32 EthernetPacketLimitIPv6 = 1452;

    CDRNUdpChannel( void );

    virtual ~CDRNUdpChannel();

    virtual bool Connect( const CDRNEndpoint& remote ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SendPacket( const void* data, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CDRNChannelCapabilities& GetCapabilities( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CDRNEndpoint GetRemoteEndpoint( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::CString GetChannelType( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE;

    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Datagrams are not to be fragmented, for a search of the size the path takes. An accepted channel sets this on
     *  the socket of its listener, for every peer of its family
     */
    void SetDontFragment( bool dontFragment );

    /** A pass of the sender begins: what is sent until EndSendBatch() leaves together. Passes nest */
    void BeginSendBatch( void );

    void EndSendBatch( void );

    /**
     *  What the network interface takes in one datagram of the family of the remote address: the size of Ethernet, or
     *  the configured "maxPacketSize" when that is more. An interface which takes less refuses, see
     *  TakeRefusedPacketSize(). GetCapabilities().maxPacketSize is what is sent.
     */
    UInt32 GetInterfacePacketLimit( void ) const;

    /** The size of the smallest datagram refused as too large since the last call, 0 for none */
    UInt32 TakeRefusedPacketSize( void );

    /** Datagrams that were not sent; for an accepted channel those of its listener */
    UInt32 GetSendFailureCount( void ) const;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier                 ,
                           const CORE::CEvent& eventid               ,
                           CORE::CICloneable* eventdata = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    friend class CDRNUdpChannelListener;

    /** An accepted channel of an IPv4 peer */
    CDRNUdpChannel( CDRNUdpChannelListener* listener, const COMCORE::CIPv4Address& remote, CORE::PulseGeneratorPtr pulseGenerator, UInt32 maxPacketSize );

    /** An accepted channel of an IPv6 peer */
    CDRNUdpChannel( CDRNUdpChannelListener* listener, const COMCORE::CIPAddress& remote, CORE::PulseGeneratorPtr pulseGenerator, UInt32 maxPacketSize );

    /** A datagram of the socket of a connecting channel. @return false if the channel must not be touched anymore */
    bool OnDatagram( const COMCORE::CIPv4Address& source4, const COMCORE::CIPAddress& source6, const CORE::CDynamicBuffer& data );

    CDRNUdpChannel( const CDRNUdpChannel& src );
    CDRNUdpChannel& operator=( const CDRNUdpChannel& src );

    /** @return false if the channel must not be touched anymore */
    bool OnPacket( const void* data, UInt32 size );

    /** The listener goes away */
    void OnListenerGone( void );

    /** Connecting side: a HELLO_RETRY of the listener. @return false if the channel must not be touched anymore */
    bool OnHelloRetry( const UInt8* data, UInt32 size );

    bool SendRaw( const void* data, UInt32 size );

    /** The system refused a datagram of this size for the remote address as too large */
    void OnDatagramRefused( UInt32 size );

    void TakeRefusals( void );

    /** @return false if the channel must not be touched anymore */
    bool ReleaseSendBatches( void );

    COMCORE::CUDPSocket* m_socket;
    CDRNUdpChannelListener* m_listener;
    CDRNUdpSendBatch* m_batch;              /**< connecting side */
    UInt32 m_heldBatches;                   /**< accepted: passes begun on the batch of the listener */
    UInt32 m_refusedPacketSize;
    bool m_isIPv6;                          /**< the family of the remote address */
    COMCORE::CIPv4Address m_remoteAddress4;
    COMCORE::CIPAddress m_remoteAddress6;
    bool m_dontFragment;
    bool m_warnedOfRefusal;
    COMCORE::CDestructionWatch::CWatchedObject m_watchedObject;
    CORE::PulseGeneratorPtr m_pulseGenerator;
    CDRNChannelCapabilities m_capabilities;
    CDRNEndpoint m_remote;
    CORE::CDynamicBuffer m_rxView;
    CDRNPacketEventData m_rxEventData;
    bool m_connected;
    bool m_answered;                        /**< connecting side: a DRN packet of the listener arrived */
    UInt8 m_cookie[ DRN_UDP_COOKIE_SIZE ];
    bool m_haveCookie;
    CORE::CDynamicBuffer m_lastUnanswered;  /**< connecting side: the last packet sent before the listener answered */
    CORE::CDynamicBuffer m_cookieScratch;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_DRN_CDRNUDPCHANNEL_H ? */
