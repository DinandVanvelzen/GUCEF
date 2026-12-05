/*
 *  gucefWEB_TestApp: GUCEF test application for the WEB module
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

#ifndef GUCEF_WEB_TESTAPP_TESTWEBRTC_H
#define GUCEF_WEB_TESTAPP_TESTWEBRTC_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>
#include <string>

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_WEB_CWEBRTCCRYPTO_H
#include "gucefWEB_CWebRtcCrypto.h"
#define GUCEF_WEB_CWEBRTCCRYPTO_H
#endif /* GUCEF_WEB_CWEBRTCCRYPTO_H ? */

#ifndef GUCEF_WEB_CSTUNMESSAGE_H
#include "gucefWEB_CStunMessage.h"
#define GUCEF_WEB_CSTUNMESSAGE_H
#endif /* GUCEF_WEB_CSTUNMESSAGE_H ? */

#ifndef GUCEF_WEB_CWEBRTCSDP_H
#include "gucefWEB_CWebRtcSdp.h"
#define GUCEF_WEB_CWEBRTCSDP_H
#endif /* GUCEF_WEB_CWEBRTCSDP_H ? */

#ifndef GUCEF_WEB_CSRTPCONTEXT_H
#include "gucefWEB_CSrtpContext.h"
#define GUCEF_WEB_CSRTPCONTEXT_H
#endif /* GUCEF_WEB_CSRTPCONTEXT_H ? */

#ifndef GUCEF_WEB_CWEBRTCDTLS_H
#include "gucefWEB_CWebRtcDtls.h"
#define GUCEF_WEB_CWEBRTCDTLS_H
#endif /* GUCEF_WEB_CWEBRTCDTLS_H ? */

#ifndef GUCEF_WEB_CWEBRTCENDPOINT_H
#include "gucefWEB_CWebRtcEndpoint.h"
#define GUCEF_WEB_CWEBRTCENDPOINT_H
#endif /* GUCEF_WEB_CWEBRTCENDPOINT_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

// shared by the tests of the receiving and of the sending side of a call

using namespace GUCEF;

static const UInt32 WAIT_TIMEOUT_IN_MS = 5000;
static const UInt16 EndpointPort = 39870;
static const UInt16 PeerPort = 39871;

/*-------------------------------------------------------------------------*/

static void
PumpFor( UInt32 durationInMs )
{
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    UInt64 startTicks = MT::PrecisionTickCount();
    Float64 ticksPerMs = MT::PrecisionTimerResolution() / 1000.0;
    while ( ( MT::PrecisionTickCount() - startTicks ) / ticksPerMs < durationInMs )
    {
        pulseGenerator->ForceDirectPulse();
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Pumps until the counter reaches the value or the time is up */
static bool
PumpUntilAtLeast( const UInt32& counter, UInt32 expected, UInt32 timeoutInMs = WAIT_TIMEOUT_IN_MS )
{
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    UInt64 startTicks = MT::PrecisionTickCount();
    Float64 ticksPerMs = MT::PrecisionTimerResolution() / 1000.0;
    while ( counter < expected )
    {
        if ( ( MT::PrecisionTickCount() - startTicks ) / ticksPerMs > timeoutInMs )
            return false;
        pulseGenerator->ForceDirectPulse();
        MT::ThreadDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** What a call reports */
class CTestSink : public WEB::IWebRtcAudioSink
{
    public:

    UInt32 connected;
    UInt32 failed;
    UInt32 closed;
    UInt32 packets;
    UInt8 lastPayloadType;
    UInt16 lastSequence;
    UInt32 lastTimestamp;
    GUCEF::vector< UInt8 > lastPayload;
    CORE::CString lastDetail;

    CTestSink( void ) : connected( 0 ), failed( 0 ), closed( 0 ), packets( 0 ), lastPayloadType( 0 ), lastSequence( 0 ), lastTimestamp( 0 ) {}

    virtual void OnWebRtcState( UInt32 sessionId, EState state, const CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {
        lastDetail = detail;
        if ( STATE_CONNECTED == state ) ++connected;
        else if ( STATE_FAILED == state ) ++failed;
        else if ( STATE_CLOSED == state ) ++closed;
    }

    virtual void OnWebRtcAudio( UInt32 sessionId, UInt8 payloadType, UInt16 sequence, UInt32 timestamp, const UInt8* payload, UInt32 size ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++packets;
        lastPayloadType = payloadType;
        lastSequence = sequence;
        lastTimestamp = timestamp;
        lastPayload.assign( payload, payload + size );
    }
};

/*-------------------------------------------------------------------------*/

/**
 *  A stand in for the browser: offers a call, makes the connectivity checks, answers the DTLS handshake as the server
 *  and sends SRTP, all over a real UDP socket
 */
class CTestBrowser : public CORE::CObservingNotifier
{
    public:

    COMCORE::CUDPSocket socket;
    WEB::CWebRtcDtlsContext* dtlsContext;
    WEB::CWebRtcDtlsTransport* dtls;
    WEB::CSrtpContext sending;
    WEB::CSrtpContext receiving;
    CORE::CString ufrag;
    CORE::CString pwd;
    CORE::CString answerUfrag;
    CORE::CString answerPwd;
    COMCORE::CIPv4Address endpoint;
    UInt32 checksAnswered;
    UInt32 errorsReceived;
    bool established;
    bool tamperedFingerprint;
    CORE::CString offeredDirection;             /**< of the audio section of the offer */
    UInt32 rtpReceived;                         /**< RTP of the endpoint that decrypted and authenticated */
    UInt32 rtpRejected;
    GUCEF::vector< GUCEF::vector< UInt8 > > rtpPackets;

    CTestBrowser( const COMCORE::COpenSslTlsProvider& provider )
        : CORE::CObservingNotifier()
        , socket( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false )
        , dtlsContext( GUCEF_NULL ), dtls( GUCEF_NULL )
        , ufrag( "peer" ), pwd( "peerpasswordpeerpassword" )
        , endpoint( "127.0.0.1", EndpointPort )
        , checksAnswered( 0 ), errorsReceived( 0 ), established( false ), tamperedFingerprint( false )
        , offeredDirection( "sendrecv" ), rtpReceived( 0 ), rtpRejected( 0 ), rtpPackets()
    {
        CORE::CString error;
        dtlsContext = WEB::CWebRtcDtlsContext::Create( provider, error );
        SubscribeTo( &socket );
    }

    virtual ~CTestBrowser()
    {
        GUCEF_DELETE dtls;
        GUCEF_DELETE dtlsContext;
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "CTestBrowser";
        return name;
    }

    bool Open( void ) { return socket.Open( PeerPort ); }

    CORE::CString BuildOffer( void ) const
    {
        CORE::CString fingerprint = tamperedFingerprint ? CORE::CString( "00:11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:EE:FF:00:11:22:33:44:55:66:77:88:99:AA:BB:CC:DD:EE:FF" ) : dtlsContext->GetFingerprint();
        CORE::CString sdp = "v=0\r\no=- 4611731400430051336 2 IN IP4 127.0.0.1\r\ns=-\r\nt=0 0\r\na=group:BUNDLE 0 1\r\na=msid-semantic: WMS\r\n";
        sdp += "m=audio 9 UDP/TLS/RTP/SAVPF 111 63 9 0\r\nc=IN IP4 0.0.0.0\r\na=ice-ufrag:" + ufrag + "\r\na=ice-pwd:" + pwd + "\r\n";
        sdp += "a=fingerprint:sha-256 " + fingerprint + "\r\na=setup:actpass\r\na=mid:0\r\na=" + offeredDirection + "\r\na=rtcp-mux\r\na=rtpmap:111 opus/48000/2\r\na=rtpmap:0 PCMU/8000\r\n";
        sdp += "m=video 9 UDP/TLS/RTP/SAVPF 96\r\nc=IN IP4 0.0.0.0\r\na=mid:1\r\na=rtpmap:96 VP8/90000\r\n";
        return sdp;
    }

    bool ApplyAnswer( const CORE::CString& answer )
    {
        WEB::SWebRtcSdp sdp;
        if ( !WEB::CWebRtcSdp::Parse( answer, sdp ) || sdp.media.empty() )
            return false;
        answerUfrag = sdp.EffectiveUfrag( sdp.media[ 0 ] );
        answerPwd = sdp.EffectivePwd( sdp.media[ 0 ] );
        dtls = GUCEF_NEW WEB::CWebRtcDtlsTransport( *dtlsContext, false );
        dtls->SetExpectedRemoteFingerprint( sdp.EffectiveFingerprint( sdp.media[ 0 ] ) );
        return dtls->Start();
    }

    void SendCheck( const CORE::CString& password )
    {
        UInt8 tid[ 12 ];
        for ( int i=0; i<12; ++i )
            tid[ i ] = (UInt8) ( 100 + i );
        UInt8 out[ 256 ];
        UInt32 n = WEB::CStunMessage::BuildBindingRequest( tid, answerUfrag + ":" + ufrag, password, 1845501695, true, out, sizeof( out ) );
        socket.SendPacketTo( endpoint, out, (UInt16) n );
    }

    void Flush( void )
    {
        GUCEF::vector< GUCEF::vector< UInt8 > > datagrams;
        dtls->TakeDatagrams( datagrams );
        for ( size_t i=0; i<datagrams.size(); ++i )
            socket.SendPacketTo( endpoint, &datagrams[ i ][ 0 ], (UInt16) datagrams[ i ].size() );
    }

    bool SendRtp( UInt16 sequence, UInt32 timestamp, const UInt8* payload, UInt32 size, bool tamper = false )
    {
        UInt8 packet[ 512 ];
        memset( packet, 0, 12 );
        packet[ 0 ] = 0x80;
        packet[ 1 ] = 111;
        packet[ 2 ] = (UInt8) ( sequence >> 8 );
        packet[ 3 ] = (UInt8) sequence;
        packet[ 4 ] = (UInt8) ( timestamp >> 24 ); packet[ 5 ] = (UInt8) ( timestamp >> 16 ); packet[ 6 ] = (UInt8) ( timestamp >> 8 ); packet[ 7 ] = (UInt8) timestamp;
        packet[ 11 ] = 42;
        memcpy( packet + 12, payload, size );
        UInt32 total = 12 + size;
        if ( !sending.Protect( packet, total ) )
            return false;
        if ( tamper )
            packet[ 14 ] ^= 0x01;
        socket.SendPacketTo( endpoint, packet, (UInt16) total );
        return true;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( notifier != &socket || COMCORE::CUDPSocket::UDPPacketsRecievedEvent != eventId || GUCEF_NULL == eventData )
            return;
        const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventData )->GetData();
        for ( UInt32 i=0; i<data.packetsReceived; ++i )
        {
            const CORE::CDynamicBuffer& buffer = data.packets[ i ].dataBuffer.GetData();
            const UInt8* bytes = (const UInt8*) buffer.GetConstBufferPtr();
            UInt32 size = buffer.GetDataSize();
            if ( size < 2 )
                continue;
            if ( bytes[ 0 ] <= 3 )
            {
                WEB::CStunMessage response;
                if ( response.Read( bytes, size ) )
                {
                    if ( WEB::CStunMessage::BindingSuccessResponse == response.GetType() && response.HasValidIntegrity( answerPwd ) && response.HasValidFingerprint() )
                        ++checksAnswered;
                    else if ( WEB::CStunMessage::BindingErrorResponse == response.GetType() )
                        ++errorsReceived;
                }
            }
            else if ( bytes[ 0 ] >= 128 && bytes[ 0 ] <= 191 )
            {
                GUCEF::vector< UInt8 > packet( bytes, bytes + size );
                UInt32 packetSize = size;
                if ( established && receiving.Unprotect( &packet[ 0 ], packetSize ) )
                {
                    packet.resize( packetSize );
                    rtpPackets.push_back( packet );
                    ++rtpReceived;
                }
                else
                    ++rtpRejected;
            }
            else if ( bytes[ 0 ] >= 20 && bytes[ 0 ] <= 63 && GUCEF_NULL != dtls )
            {
                dtls->FeedDatagram( bytes, size );
                Flush();
                if ( !established && dtls->IsEstablished() )
                    established = dtls->GetSrtpContexts( sending, receiving );
            }
        }
    }
};

/*-------------------------------------------------------------------------*/

static bool
Contains( const CORE::CString& text, const char* part )
{
    return text.STL_String().find( part ) != std::string::npos;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Tests the WebRTC audio receiver:
 *  - the primitives against published vectors (AES-128, HMAC-SHA1, CRC-32)
 *  - STUN connectivity checks (a request built by an independent implementation)
 *  - SDP offer parsing and the answer
 *  - SRTP: protection, tampering, replay, rollover of the sequence number
 *  - the DTLS-SRTP handshake between two endpoints, and a refused fingerprint
 *  - a call over UDP: a simulated browser sends the connectivity checks, does the handshake and sends Opus packets
 *  The DTLS tests need OpenSSL 3 and are reported as skipped without it.
 */
void
PerformWebRtcTests( void );

/**
 *  Tests the sending side of a call: the direction and source of the answer, SRTP of the endpoint as the browser reads
 *  it, what SendRtp() refuses, its rate limit and the consent of the peer
 */
void
PerformWebRtcSendTests( void );

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_TESTAPP_TESTWEBRTC_H ? */
