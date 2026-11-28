/*
 *  gucefWEB: GUCEF module providing WEB application functionality
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */

#ifndef GUCEF_WEB_CWEBRTCENDPOINT_H
#define GUCEF_WEB_CWEBRTCENDPOINT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_WEB_CWEBRTCDTLS_H
#include "gucefWEB_CWebRtcDtls.h"
#define GUCEF_WEB_CWEBRTCDTLS_H
#endif /* GUCEF_WEB_CWEBRTCDTLS_H ? */

#ifndef GUCEF_WEB_CWEBRTCSDP_H
#include "gucefWEB_CWebRtcSdp.h"
#define GUCEF_WEB_CWEBRTCSDP_H
#endif /* GUCEF_WEB_CWEBRTCSDP_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a WebRTC call reports to its user. Called from the thread that drives the endpoint's pulse generator. */
class GUCEF_WEB_PUBLIC_CPP IWebRtcAudioSink
{
    public:

    enum EState
    {
        STATE_CONNECTING = 0 ,      /**< answer made, waiting for the peer */
        STATE_CONNECTED      ,      /**< the DTLS handshake is done: media can flow */
        STATE_FAILED         ,      /**< could not be set up, or the peer is not who it said it is */
        STATE_CLOSED                /**< the peer left, or went silent */
    };

    virtual ~IWebRtcAudioSink() {}

    virtual void OnWebRtcState( UInt32 sessionId, EState state, const CORE::CString& detail ) = 0;

    /** One RTP packet of audio, decrypted: the payload is Opus frames for an Opus section */
    virtual void OnWebRtcAudio( UInt32 sessionId, UInt8 payloadType, UInt16 sequence, UInt32 timestamp, const UInt8* payload, UInt32 size ) = 0;
};

/**
 *  The receiving end of WebRTC audio calls, ICE lite: one UDP port for every call, any number of calls at a time.
 *  A call is made from the offer of the peer (AcceptOffer), which gives the answer to send back through the signaling
 *  (for Matrix an m.call.answer). The endpoint then answers the connectivity checks of the peer, does the DTLS
 *  handshake as the client, and hands decrypted RTP to the sink. The peer has to reach the announced address and
 *  port directly (a LAN, a published port or a VPN): there is no relay.
 *
 *  Everything runs from the pulse generator the endpoint is made with.
 */
class GUCEF_WEB_PUBLIC_CPP CWebRtcEndpoint : public CORE::CObservingNotifier
{
    public:

    /** @param provider the OpenSSL provider, which has to outlive the endpoint */
    CWebRtcEndpoint( const COMCORE::COpenSslTlsProvider& provider, const CORE::PulseGeneratorPtr& pulseGenerator );

    virtual ~CWebRtcEndpoint() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Opens the UDP port. @param announcedAddress the IPv4 address the peers reach this machine at (put in the
     *  answer as the only candidate): for a pod or a machine behind NAT the address of the node or of the router.
     *  @return false with the reason in error
     */
    bool Open( UInt16 port, const CORE::CString& announcedAddress, CORE::CString& error );

    bool IsOpen( void ) const;
    UInt16 GetPort( void ) const;
    const CORE::CString& GetFingerprint( void ) const;

    /** Seconds without any packet of the peer after which a call is closed (default 30) */
    void SetIdleTimeoutInSecs( UInt32 secs );

    /**
     *  Makes a call from an offer. @return the id of the call (not 0) with the answer filled in, or 0 with the reason
     *  in error: no audio section with Opus, a description that is not valid, or no DTLS
     */
    UInt32 AcceptOffer( const CORE::CString& offerSdp, IWebRtcAudioSink* sink, CORE::CString& answerSdp, CORE::CString& error );

    /** Ends a call; the sink is not called for it anymore */
    void CloseSession( UInt32 sessionId );

    UInt32 GetSessionCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier   ,
                           const CORE::CEvent& eventId ,
                           CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SSession
    {
        UInt32 id;
        IWebRtcAudioSink* sink;
        CORE::CString localUfrag;
        CORE::CString localPwd;
        CORE::CString remoteUfrag;
        CWebRtcDtlsTransport* dtls;
        CSrtpContext sending;
        CSrtpContext receiving;
        COMCORE::CIPv4Address remote;
        bool hasRemote;
        bool dtlsStarted;
        bool connected;
        UInt32 idleTicks;

        SSession( void );
    };

    typedef GUCEF::vector< SSession* > TSessionVector;

    CWebRtcEndpoint( const CWebRtcEndpoint& src );
    CWebRtcEndpoint& operator=( const CWebRtcEndpoint& src );

    void OnDatagram( const COMCORE::CIPv4Address& source, const UInt8* data, UInt32 size );
    void OnStun( const COMCORE::CIPv4Address& source, const UInt8* data, UInt32 size );
    void OnDtls( SSession& session, const UInt8* data, UInt32 size );
    void OnSrtp( SSession& session, const UInt8* data, UInt32 size );
    void OnTick( void );
    void FlushDtls( SSession& session );
    void SetState( SSession& session, IWebRtcAudioSink::EState state, const char* detail );
    SSession* FindById( UInt32 id );
    SSession* FindByUfrag( const CORE::CString& localUfrag );
    SSession* FindByAddress( const COMCORE::CIPv4Address& address );
    void Remove( SSession* session );
    static CORE::CString RandomToken( UInt32 length );

    private:

    const COMCORE::COpenSslTlsProvider& m_provider;
    CWebRtcDtlsContext* m_dtlsContext;
    COMCORE::CUDPSocket* m_socket;
    CORE::CTimer m_timer;
    CORE::CString m_announcedAddress;
    TSessionVector m_sessions;
    UInt32 m_nextId;
    UInt32 m_idleTimeoutTicks;
    UInt16 m_port;
    CORE::PulseGeneratorPtr m_pulseGenerator;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CWEBRTCENDPOINT_H ? */
