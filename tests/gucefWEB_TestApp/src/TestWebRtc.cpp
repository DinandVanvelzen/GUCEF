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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string.h>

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

#include "TestWebRtc.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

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

    CTestBrowser( const COMCORE::COpenSslTlsProvider& provider )
        : CORE::CObservingNotifier()
        , socket( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), false )
        , dtlsContext( GUCEF_NULL ), dtls( GUCEF_NULL )
        , ufrag( "peer" ), pwd( "peerpasswordpeerpassword" )
        , endpoint( "127.0.0.1", EndpointPort )
        , checksAnswered( 0 ), errorsReceived( 0 ), established( false ), tamperedFingerprint( false )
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
        sdp += "a=fingerprint:sha-256 " + fingerprint + "\r\na=setup:actpass\r\na=mid:0\r\na=sendrecv\r\na=rtcp-mux\r\na=rtpmap:111 opus/48000/2\r\na=rtpmap:0 PCMU/8000\r\n";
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

void
PerformWebRtcTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING WebRTC TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "WebRtc" );

    COMCORE::COpenSslTlsProvider provider;
    CORE::CString whyNot;
    CORE::CString dtlsError;
    WEB::CWebRtcDtlsContext* probe = WEB::CWebRtcDtlsContext::Create( provider, dtlsError );
    const bool haveDtls = GUCEF_NULL != probe;
    GUCEF_DELETE probe;
    if ( !haveDtls )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WebRTC tests that need OpenSSL 3 are skipped: " << dtlsError );

    GUCEF_TESTFW_TESTCASE( "Test: AES-128, HMAC-SHA1 and CRC-32 match the published vectors" )
        try
        {
            // FIPS 197 appendix C.1
            UInt8 key[ 16 ], plain[ 16 ], out[ 16 ];
            for ( int i=0; i<16; ++i )
            {
                key[ i ] = (UInt8) i;
                plain[ i ] = (UInt8) ( i * 0x11 );
            }
            WEB::CWebRtcCrypto::CAes128 aes( key );
            aes.EncryptBlock( plain, out );
            const UInt8 expectedAes[ 16 ] = { 0x69, 0xc4, 0xe0, 0xd8, 0x6a, 0x7b, 0x04, 0x30, 0xd8, 0xcd, 0xb7, 0x80, 0x70, 0xb4, 0xc5, 0x5a };
            ASSERT_TRUE( 0 == memcmp( out, expectedAes, 16 ) );

            // RFC 2202 test case 1
            UInt8 hmacKey[ 20 ];
            memset( hmacKey, 0x0b, 20 );
            UInt8 mac[ 20 ];
            WEB::CWebRtcCrypto::HmacSha1( hmacKey, 20, (const UInt8*) "Hi There", 8, mac );
            const UInt8 expectedMac[ 20 ] = { 0xb6, 0x17, 0x31, 0x86, 0x55, 0x05, 0x72, 0x64, 0xe2, 0x8b, 0xc0, 0xb6, 0xfb, 0x37, 0x8c, 0x8e, 0xf1, 0x46, 0xbe, 0x00 };
            ASSERT_TRUE( 0 == memcmp( mac, expectedMac, 20 ) );

            // a key longer than the block is hashed first (RFC 2202 test case 6)
            UInt8 longKey[ 80 ];
            memset( longKey, 0xaa, 80 );
            WEB::CWebRtcCrypto::HmacSha1( longKey, 80, (const UInt8*) "Test Using Larger Than Block-Size Key - Hash Key First", 54, mac );
            const UInt8 expectedLong[ 20 ] = { 0xaa, 0x4a, 0xe5, 0xe1, 0x52, 0x72, 0xd0, 0x0e, 0x95, 0x70, 0x56, 0x37, 0xce, 0x8a, 0x3b, 0x55, 0xed, 0x40, 0x21, 0x12 };
            ASSERT_TRUE( 0 == memcmp( mac, expectedLong, 20 ) );

            ASSERT_TRUE( 0xCBF43926 == WEB::CWebRtcCrypto::Crc32( (const UInt8*) "123456789", 9 ) );

            // the fingerprint text
            const UInt8 digest[ 3 ] = { 0x0A, 0xBC, 0xFF };
            CORE::CString text = WEB::CWebRtcCrypto::ToFingerprintText( digest, 3 );
            ASSERT_TRUE( text == "0A:BC:FF" );
            UInt8 back[ 4 ];
            ASSERT_TRUE( 3 == WEB::CWebRtcCrypto::FromFingerprintText( "0a:bc:ff", back, 4 ) );
            ASSERT_TRUE( 0 == memcmp( back, digest, 3 ) );
            ASSERT_TRUE( 0 == WEB::CWebRtcCrypto::FromFingerprintText( "0A:BC:F", back, 4 ) );
            ASSERT_TRUE( 0 == WEB::CWebRtcCrypto::FromFingerprintText( "0A:BC:FF:00:11", back, 4 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: STUN reads a check built by another implementation and answers it" )
        try
        {
            // made with Python: username abcd:wxyz, password thepasswordisverylong22, priority, use-candidate, integrity and fingerprint
            const UInt8 vector[] = { 0x00, 0x01, 0x00, 0x48, 0x21, 0x12, 0xa4, 0x42, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x00, 0x06, 0x00, 0x09, 0x61, 0x62, 0x63, 0x64, 0x3a, 0x77, 0x78, 0x79, 0x7a, 0x00, 0x00, 0x00, 0x00, 0x24, 0x00, 0x04, 0x6e, 0x00, 0x1e, 0xff, 0x80, 0x2a, 0x00, 0x08, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x00, 0x25, 0x00, 0x00, 0x00, 0x08, 0x00, 0x14, 0xf0, 0x48, 0xf0, 0x91, 0x84, 0x3e, 0x9f, 0xdd, 0x1d, 0xe6, 0x27, 0x58, 0xd2, 0x64, 0xe2, 0xeb, 0xfa, 0x97, 0x50, 0x76, 0x80, 0x28, 0x00, 0x04, 0x65, 0x66, 0x99, 0x12 };
            WEB::CStunMessage request;
            ASSERT_TRUE( WEB::CStunMessage::LooksLikeStun( vector, sizeof( vector ) ) );
            ASSERT_TRUE( request.Read( vector, sizeof( vector ) ) );
            ASSERT_TRUE( WEB::CStunMessage::BindingRequest == request.GetType() );
            ASSERT_TRUE( request.GetUsername() == "abcd:wxyz" );
            ASSERT_TRUE( request.HasPriority() && 1845501695 == request.GetPriority() );
            ASSERT_TRUE( request.HasUseCandidate() );
            ASSERT_TRUE( request.HasValidFingerprint() );
            ASSERT_TRUE( request.HasValidIntegrity( "thepasswordisverylong22" ) );
            ASSERT_FALSE( request.HasValidIntegrity( "thepasswordisverylong23" ) );

            // a bit flipped somewhere is caught
            UInt8 damaged[ sizeof( vector ) ];
            memcpy( damaged, vector, sizeof( vector ) );
            damaged[ 30 ] ^= 0x01;
            WEB::CStunMessage damagedRequest;
            ASSERT_TRUE( damagedRequest.Read( damaged, sizeof( damaged ) ) );
            ASSERT_FALSE( damagedRequest.HasValidFingerprint() );

            // truncated and misaligned messages are not read
            WEB::CStunMessage broken;
            ASSERT_FALSE( broken.Read( vector, sizeof( vector ) - 4 ) );
            ASSERT_FALSE( broken.Read( vector, 10 ) );

            // the answer carries the address of the sender, is authenticated with the same password and has a fingerprint
            UInt8 out[ 256 ];
            UInt32 n = request.BuildBindingSuccess( "thepasswordisverylong22", 0xC0A80102, 54321, out, sizeof( out ) );
            ASSERT_TRUE( n > 0 );
            WEB::CStunMessage response;
            ASSERT_TRUE( response.Read( out, n ) );
            ASSERT_TRUE( WEB::CStunMessage::BindingSuccessResponse == response.GetType() );
            ASSERT_TRUE( 0 == memcmp( response.GetTransactionId(), request.GetTransactionId(), 12 ) );
            ASSERT_TRUE( response.HasValidIntegrity( "thepasswordisverylong22" ) && response.HasValidFingerprint() );
            ASSERT_TRUE( 0 == request.BuildBindingSuccess( "x", 1, 2, out, 10 ) );     // does not fit
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: SDP offer is read and the answer accepts the audio with Opus and refuses the rest" )
        try
        {
            const char* offerText =
                "v=0\r\no=- 1 2 IN IP4 127.0.0.1\r\ns=-\r\nt=0 0\r\na=group:BUNDLE 0 1\r\na=ice-ufrag:abcD\r\na=ice-pwd:0123456789012345678901\r\n"
                "a=fingerprint:sha-256 AA:BB:CC\r\na=setup:actpass\r\n"
                "m=audio 9 UDP/TLS/RTP/SAVPF 111 63 0\r\nc=IN IP4 0.0.0.0\r\na=mid:0\r\na=sendrecv\r\na=rtcp-mux\r\n"
                "a=rtpmap:111 opus/48000/2\r\na=rtpmap:0 PCMU/8000\r\n"
                "m=video 9 UDP/TLS/RTP/SAVPF 96\r\nc=IN IP4 0.0.0.0\r\na=mid:1\r\na=rtpmap:96 VP8/90000\r\n";
            WEB::SWebRtcSdp offer;
            ASSERT_TRUE( WEB::CWebRtcSdp::Parse( offerText, offer ) );
            ASSERT_TRUE( 2 == offer.media.size() );
            ASSERT_TRUE( offer.media[ 0 ].kind == "audio" && 111 == offer.media[ 0 ].opusPayloadType && offer.media[ 0 ].rtcpMux );
            ASSERT_TRUE( offer.media[ 1 ].kind == "video" && offer.media[ 1 ].opusPayloadType < 0 );
            ASSERT_TRUE( offer.EffectiveUfrag( offer.media[ 0 ] ) == "abcD" );
            ASSERT_TRUE( offer.EffectiveFingerprint( offer.media[ 0 ] ) == "AA:BB:CC" );
            ASSERT_TRUE( offer.EffectiveSetup( offer.media[ 0 ] ) == "actpass" );

            WEB::SWebRtcAnswerSettings local;
            local.iceUfrag = "locU";
            local.icePwd = "localpasswordlocalpassword";
            local.fingerprint = "11:22:33";
            local.address = "192.168.1.5";
            local.port = 30500;
            CORE::CString answer;
            UInt32 index = 99;
            ASSERT_TRUE( WEB::CWebRtcSdp::BuildAnswer( offer, local, answer, index ) );
            ASSERT_TRUE( 0 == index );
            ASSERT_TRUE( Contains( answer, "a=ice-lite\r\n" ) );
            ASSERT_TRUE( Contains( answer, "a=group:BUNDLE 0\r\n" ) );
            ASSERT_TRUE( Contains( answer, "m=audio 30500 UDP/TLS/RTP/SAVPF 111\r\n" ) );
            ASSERT_TRUE( Contains( answer, "a=candidate:1 1 udp 2130706431 192.168.1.5 30500 typ host\r\n" ) );
            ASSERT_TRUE( Contains( answer, "a=setup:active\r\n" ) && Contains( answer, "a=recvonly\r\n" ) );
            ASSERT_TRUE( Contains( answer, "a=fingerprint:sha-256 11:22:33\r\n" ) );
            ASSERT_TRUE( Contains( answer, "m=video 0 UDP/TLS/RTP/SAVPF 96\r\n" ) );

            // the answer reads back
            WEB::SWebRtcSdp reread;
            ASSERT_TRUE( WEB::CWebRtcSdp::Parse( answer, reread ) );
            ASSERT_TRUE( reread.iceLite && reread.media[ 0 ].opusPayloadType == 111 );

            // no Opus, no call; and text that is no description
            WEB::SWebRtcSdp noOpus;
            ASSERT_TRUE( WEB::CWebRtcSdp::Parse( "v=0\r\nm=audio 9 UDP/TLS/RTP/SAVPF 0\r\na=mid:0\r\na=rtpmap:0 PCMU/8000\r\n", noOpus ) );
            ASSERT_FALSE( WEB::CWebRtcSdp::BuildAnswer( noOpus, local, answer, index ) );
            WEB::SWebRtcSdp nothing;
            ASSERT_FALSE( WEB::CWebRtcSdp::Parse( "hello", nothing ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: SRTP protects and unprotects, refuses tampering and replays, and follows the rollover" )
        try
        {
            UInt8 masterKey[ 16 ], masterSalt[ 14 ];
            for ( int i=0; i<16; ++i ) masterKey[ i ] = (UInt8) ( i + 1 );
            for ( int i=0; i<14; ++i ) masterSalt[ i ] = (UInt8) ( 0xA0 + i );
            WEB::CSrtpContext sender, receiver;
            ASSERT_FALSE( sender.IsKeyed() );
            sender.SetMasterKey( masterKey, masterSalt );
            receiver.SetMasterKey( masterKey, masterSalt );
            ASSERT_TRUE( sender.IsKeyed() );

            UInt8 plain[ 40 ];
            memset( plain, 0, sizeof( plain ) );
            plain[ 0 ] = 0x80; plain[ 1 ] = 111; plain[ 11 ] = 7;
            for ( int i=12; i<40; ++i ) plain[ i ] = (UInt8) ( i * 3 );

            UInt32 delivered = 0;
            UInt16 seq = 65530;
            for ( int n=0; n<12; ++n )
            {
                UInt8 packet[ 80 ];
                memcpy( packet, plain, 40 );
                packet[ 2 ] = (UInt8) ( seq >> 8 );
                packet[ 3 ] = (UInt8) seq;
                UInt8 original[ 40 ];
                memcpy( original, packet, 40 );
                UInt32 size = 40;
                ASSERT_TRUE( sender.Protect( packet, size ) );
                ASSERT_TRUE( 50 == size );
                ASSERT_TRUE( 0 != memcmp( packet + 12, original + 12, 28 ) );       // encrypted
                UInt8 copy[ 80 ];
                memcpy( copy, packet, size );
                UInt32 copySize = size;
                ASSERT_TRUE( receiver.Unprotect( packet, size ) );
                ASSERT_TRUE( 40 == size && 0 == memcmp( packet, original, 40 ) );
                ++delivered;
                // the same packet again is a replay, one with a bit changed does not authenticate
                UInt8 replay[ 80 ];
                memcpy( replay, copy, copySize );
                UInt32 replaySize = copySize;
                ASSERT_FALSE( receiver.Unprotect( replay, replaySize ) );
                ++seq;      // wraps from 65535 to 0 on the 6th packet
            }
            ASSERT_TRUE( 12 == delivered );

            UInt8 packet[ 80 ];
            memcpy( packet, plain, 40 );
            packet[ 3 ] = 100;
            UInt32 size = 40;
            WEB::CSrtpContext other;
            other.SetMasterKey( masterKey, masterSalt );
            ASSERT_TRUE( other.Protect( packet, size ) );
            packet[ 20 ] ^= 0x10;
            WEB::CSrtpContext fresh;
            fresh.SetMasterKey( masterKey, masterSalt );
            ASSERT_FALSE( fresh.Unprotect( packet, size ) );

            // another key does not open it, a packet that is too short is refused
            UInt8 otherKey[ 16 ];
            memset( otherKey, 9, 16 );
            WEB::CSrtpContext wrong;
            wrong.SetMasterKey( otherKey, masterSalt );
            memcpy( packet, plain, 40 );
            size = 40;
            ASSERT_TRUE( other.Protect( packet, size ) );
            ASSERT_FALSE( wrong.Unprotect( packet, size ) );
            UInt32 tiny = 8;
            ASSERT_FALSE( fresh.Unprotect( packet, tiny ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( haveDtls )
    {
        GUCEF_TESTFW_TESTCASE( "Test: DTLS handshake between two endpoints gives matching SRTP keys and refuses a wrong fingerprint" )
            try
            {
                CORE::CString error;
                WEB::CWebRtcDtlsContext* contextA = WEB::CWebRtcDtlsContext::Create( provider, error );
                WEB::CWebRtcDtlsContext* contextB = WEB::CWebRtcDtlsContext::Create( provider, error );
                ASSERT_TRUE( GUCEF_NULL != contextA && GUCEF_NULL != contextB );
                ASSERT_TRUE( 95 == contextA->GetFingerprint().Length() );       // 32 bytes as AB:CD:...
                ASSERT_TRUE( contextA->GetFingerprint() != contextB->GetFingerprint() );

                {
                    WEB::CWebRtcDtlsTransport client( *contextA, true ), server( *contextB, false );
                    client.SetExpectedRemoteFingerprint( contextB->GetFingerprint() );
                    server.SetExpectedRemoteFingerprint( contextA->GetFingerprint() );
                    ASSERT_TRUE( server.Start() && client.Start() );
                    for ( int round=0; round<20 && !( client.IsEstablished() && server.IsEstablished() ); ++round )
                    {
                        GUCEF::vector< GUCEF::vector< UInt8 > > datagrams;
                        client.TakeDatagrams( datagrams );
                        for ( size_t i=0; i<datagrams.size(); ++i )
                        {
                            ASSERT_TRUE( datagrams[ i ].size() <= 1300 );
                            server.FeedDatagram( &datagrams[ i ][ 0 ], (UInt32) datagrams[ i ].size() );
                        }
                        datagrams.clear();
                        server.TakeDatagrams( datagrams );
                        for ( size_t i=0; i<datagrams.size(); ++i )
                            client.FeedDatagram( &datagrams[ i ][ 0 ], (UInt32) datagrams[ i ].size() );
                    }
                    ASSERT_TRUE( client.IsEstablished() && server.IsEstablished() );
                    ASSERT_FALSE( client.HasFailed() || server.HasFailed() );

                    // what the client sends the server can read and the other way around
                    WEB::CSrtpContext clientSend, clientReceive, serverSend, serverReceive;
                    ASSERT_TRUE( client.GetSrtpContexts( clientSend, clientReceive ) );
                    ASSERT_TRUE( server.GetSrtpContexts( serverSend, serverReceive ) );
                    UInt8 packet[ 80 ];
                    memset( packet, 0, sizeof( packet ) );
                    packet[ 0 ] = 0x80; packet[ 1 ] = 111; packet[ 3 ] = 1; packet[ 11 ] = 3; packet[ 12 ] = 0x42;
                    UInt32 size = 20;
                    ASSERT_TRUE( clientSend.Protect( packet, size ) );
                    ASSERT_TRUE( serverReceive.Unprotect( packet, size ) );
                    ASSERT_TRUE( 20 == size && 0x42 == packet[ 12 ] );
                    memset( packet, 0, sizeof( packet ) );
                    packet[ 0 ] = 0x80; packet[ 1 ] = 111; packet[ 3 ] = 1; packet[ 11 ] = 4; packet[ 12 ] = 0x43;
                    size = 20;
                    ASSERT_TRUE( serverSend.Protect( packet, size ) );
                    ASSERT_TRUE( clientReceive.Unprotect( packet, size ) );
                    ASSERT_TRUE( 0x43 == packet[ 12 ] );
                }
                {
                    WEB::CWebRtcDtlsTransport client( *contextA, true ), server( *contextB, false );
                    client.SetExpectedRemoteFingerprint( "00:11" );
                    server.SetExpectedRemoteFingerprint( contextA->GetFingerprint() );
                    ASSERT_TRUE( server.Start() && client.Start() );
                    for ( int round=0; round<20 && !client.HasFailed(); ++round )
                    {
                        GUCEF::vector< GUCEF::vector< UInt8 > > datagrams;
                        client.TakeDatagrams( datagrams );
                        for ( size_t i=0; i<datagrams.size(); ++i )
                            server.FeedDatagram( &datagrams[ i ][ 0 ], (UInt32) datagrams[ i ].size() );
                        datagrams.clear();
                        server.TakeDatagrams( datagrams );
                        for ( size_t i=0; i<datagrams.size(); ++i )
                            client.FeedDatagram( &datagrams[ i ][ 0 ], (UInt32) datagrams[ i ].size() );
                    }
                    ASSERT_TRUE( client.HasFailed() && !client.IsEstablished() );
                    ASSERT_TRUE( Contains( client.GetError(), "fingerprint" ) );
                }
                GUCEF_DELETE contextA;
                GUCEF_DELETE contextB;
            }
            catch( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Test: A call over UDP: checks, handshake and Opus packets reach the sink" )
            try
            {
                CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
                CTestSink sink;
                WEB::CWebRtcEndpoint endpoint( provider, pulseGenerator );
                CORE::CString error;
                ASSERT_TRUE( endpoint.Open( EndpointPort, "127.0.0.1", error ) );
                ASSERT_TRUE( endpoint.IsOpen() && EndpointPort == endpoint.GetPort() );

                CTestBrowser browser( provider );
                ASSERT_TRUE( browser.Open() );

                CORE::CString answer;
                UInt32 id = endpoint.AcceptOffer( browser.BuildOffer(), &sink, answer, error );
                ASSERT_TRUE( 0 != id );
                ASSERT_TRUE( 1 == endpoint.GetSessionCount() );
                ASSERT_TRUE( Contains( answer, "port" ) || Contains( answer, "m=audio 39870" ) );
                ASSERT_TRUE( browser.ApplyAnswer( answer ) );

                // a check with a wrong password is refused, one with the right password is answered
                browser.SendCheck( "notthepasswordnotthepassword" );
                ASSERT_TRUE( PumpUntilAtLeast( browser.errorsReceived, 1 ) );
                ASSERT_TRUE( 0 == browser.checksAnswered );
                browser.SendCheck( browser.answerPwd );
                ASSERT_TRUE( PumpUntilAtLeast( browser.checksAnswered, 1 ) );

                // the handshake runs on its own from there
                ASSERT_TRUE( PumpUntilAtLeast( sink.connected, 1 ) );
                ASSERT_TRUE( browser.established );
                ASSERT_TRUE( 0 == sink.failed );

                // audio: three packets, then one that was tampered with, which is dropped
                const UInt8 frame[] = { 0x78, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07 };
                for ( UInt16 i=0; i<3; ++i )
                    ASSERT_TRUE( browser.SendRtp( (UInt16) ( 1000 + i ), 48000 + 960 * i, frame, sizeof( frame ) ) );
                ASSERT_TRUE( PumpUntilAtLeast( sink.packets, 3 ) );
                ASSERT_TRUE( 111 == sink.lastPayloadType && 1002 == sink.lastSequence && 48000 + 1920 == sink.lastTimestamp );
                ASSERT_TRUE( sizeof( frame ) == sink.lastPayload.size() && 0 == memcmp( &sink.lastPayload[ 0 ], frame, sizeof( frame ) ) );

                ASSERT_TRUE( browser.SendRtp( 1003, 48000 + 2880, frame, sizeof( frame ), true ) );
                PumpFor( 200 );
                ASSERT_TRUE( 3 == sink.packets );
                ASSERT_TRUE( browser.SendRtp( 1004, 48000 + 3840, frame, sizeof( frame ) ) );
                ASSERT_TRUE( PumpUntilAtLeast( sink.packets, 4 ) );

                endpoint.CloseSession( id );
                ASSERT_TRUE( 0 == endpoint.GetSessionCount() );
            }
            catch( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "Test: A peer whose certificate does not match its offer never connects" )
            try
            {
                CORE::PulseGeneratorPtr pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
                CTestSink sink;
                WEB::CWebRtcEndpoint endpoint( provider, pulseGenerator );
                CORE::CString error;
                ASSERT_TRUE( endpoint.Open( EndpointPort + 2, "127.0.0.1", error ) );

                CTestBrowser browser( provider );
                browser.endpoint = COMCORE::CIPv4Address( "127.0.0.1", EndpointPort + 2 );
                browser.tamperedFingerprint = true;
                ASSERT_TRUE( browser.Open() );

                CORE::CString answer;
                ASSERT_TRUE( 0 != endpoint.AcceptOffer( browser.BuildOffer(), &sink, answer, error ) );
                ASSERT_TRUE( browser.ApplyAnswer( answer ) );
                browser.SendCheck( browser.answerPwd );
                ASSERT_TRUE( PumpUntilAtLeast( sink.failed, 1 ) );
                ASSERT_TRUE( 0 == sink.connected );
                ASSERT_TRUE( Contains( sink.lastDetail, "fingerprint" ) );

                // an offer without audio is refused
                ASSERT_TRUE( 0 == endpoint.AcceptOffer( "v=0\r\nm=video 9 UDP/TLS/RTP/SAVPF 96\r\na=mid:0\r\na=rtpmap:96 VP8/90000\r\n", &sink, answer, error ) );
                ASSERT_TRUE( Contains( error, "audio" ) );
            }
            catch( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL WebRTC TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
