/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#include "TestWebRtc.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt16 SendTestPort = 39880;
static const UInt32 RtpPayloadSize = 40;

/*-------------------------------------------------------------------------*/

/** A call that sends, connected: the browser did its check and the handshake */
static UInt32
ConnectSendingCall( WEB::CWebRtcEndpoint& endpoint, CTestBrowser& browser, CTestSink& sink )
{
    browser.endpoint = COMCORE::CIPv4Address( "127.0.0.1", endpoint.GetPort() );
    CORE::CString answer;
    CORE::CString error;
    const UInt32 id = endpoint.AcceptOffer( browser.BuildOffer(), &sink, answer, error, true );
    if ( 0 == id || !browser.ApplyAnswer( answer ) )
        return 0;
    browser.SendCheck( browser.answerPwd );
    if ( !PumpUntilAtLeast( sink.connected, 1 ) || !browser.established )
        return 0;
    return id;
}

/*-------------------------------------------------------------------------*/

/** An RTP packet of the call with a payload that tells the sequence number. @return its size */
static UInt32
BuildRtp( UInt8* packet, UInt32 ssrc, UInt8 payloadType, UInt16 sequence, UInt32 payloadSize = RtpPayloadSize )
{
    memset( packet, 0, 12 );
    packet[ 0 ] = 0x80;
    packet[ 1 ] = payloadType;
    packet[ 2 ] = (UInt8) ( sequence >> 8 );
    packet[ 3 ] = (UInt8) sequence;
    const UInt32 timestamp = 960 * (UInt32) sequence;
    packet[ 4 ] = (UInt8) ( timestamp >> 24 ); packet[ 5 ] = (UInt8) ( timestamp >> 16 ); packet[ 6 ] = (UInt8) ( timestamp >> 8 ); packet[ 7 ] = (UInt8) timestamp;
    packet[ 8 ] = (UInt8) ( ssrc >> 24 ); packet[ 9 ] = (UInt8) ( ssrc >> 16 ); packet[ 10 ] = (UInt8) ( ssrc >> 8 ); packet[ 11 ] = (UInt8) ssrc;
    for ( UInt32 i=0; i<payloadSize; ++i )
        packet[ 12 + i ] = (UInt8) ( sequence + i );
    return 12 + payloadSize;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformWebRtcSendTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING WebRTC SEND TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "WebRtcSend" );

    COMCORE::COpenSslTlsProvider provider;
    CORE::CString dtlsError;
    WEB::CWebRtcDtlsContext* probe = WEB::CWebRtcDtlsContext::Create( provider, dtlsError );
    const bool haveDtls = GUCEF_NULL != probe;
    GUCEF_DELETE probe;
    if ( !haveDtls )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "WebRTC send tests are skipped, they need OpenSSL 3: " << dtlsError );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Test: The answer sends only when asked to and the offer takes it, and then names its source and stream" )
        try
        {
            CTestSink sink;
            WEB::CWebRtcEndpoint endpoint( provider, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CORE::CString error;
            ASSERT_TRUE( endpoint.Open( SendTestPort, "127.0.0.1", error ) );
            CTestBrowser browser( provider );

            struct SCase { const char* offered; bool send; const char* answered; bool sends; };
            const SCase cases[] = { { "sendrecv", true, "sendrecv", true },
                                    { "recvonly", true, "sendonly", true },
                                    { "sendonly", true, "recvonly", false },
                                    { "inactive", true, "inactive", false },
                                    { "sendrecv", false, "recvonly", false },
                                    { "recvonly", false, "inactive", false } };
            UInt32 previousSsrc = 0;
            for ( int i=0; i<6; ++i )
            {
                browser.offeredDirection = cases[ i ].offered;
                CORE::CString answer;
                const UInt32 id = endpoint.AcceptOffer( browser.BuildOffer(), &sink, answer, error, cases[ i ].send );
                ASSERT_TRUE( 0 != id );
                ASSERT_TRUE( Contains( answer, ( CORE::CString( "a=mid:0\r\na=" ) + cases[ i ].answered + "\r\n" ).C_String() ) );
                ASSERT_TRUE( 111 == endpoint.GetSendPayloadType( id ) );
                const UInt32 ssrc = endpoint.GetSendSsrc( id );
                if ( cases[ i ].sends )
                {
                    ASSERT_TRUE( 0 != ssrc && ssrc != previousSsrc );
                    previousSsrc = ssrc;
                    const CORE::CString source = "a=ssrc:" + CORE::ToString( ssrc ) + " cname:";
                    ASSERT_TRUE( Contains( answer, source.C_String() ) );
                    ASSERT_TRUE( Contains( answer, "\r\na=msid:" ) );
                    ASSERT_TRUE( Contains( answer, "a=ptime:20\r\n" ) );
                }
                else
                {
                    ASSERT_TRUE( 0 == ssrc );
                    ASSERT_FALSE( Contains( answer, "a=ssrc:" ) );
                    ASSERT_FALSE( Contains( answer, "a=msid:" ) );
                }
                endpoint.CloseSession( id );
            }
            ASSERT_TRUE( 0 == endpoint.GetSendSsrc( 12345 ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The browser reads what a connected call sends; SendRtp() refuses what is not a packet of the call or would reuse the key stream" )
        try
        {
            CTestSink sink;
            WEB::CWebRtcEndpoint endpoint( provider, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CORE::CString error;
            ASSERT_TRUE( endpoint.Open( SendTestPort + 1, "127.0.0.1", error ) );
            CTestBrowser browser( provider );
            ASSERT_TRUE( browser.Open() );

            // not connected yet: nothing goes out
            {
                CORE::CString answer;
                const UInt32 early = endpoint.AcceptOffer( browser.BuildOffer(), &sink, answer, error, true );
                UInt8 packet[ 64 ];
                const UInt32 size = BuildRtp( packet, endpoint.GetSendSsrc( early ), 111, 1 );
                ASSERT_FALSE( endpoint.SendRtp( early, packet, size ) );
                endpoint.CloseSession( early );
            }

            const UInt32 id = ConnectSendingCall( endpoint, browser, sink );
            ASSERT_TRUE( 0 != id );
            const UInt32 ssrc = endpoint.GetSendSsrc( id );
            PumpFor( 150 );

            UInt8 packet[ 1500 ];
            UInt32 size = BuildRtp( packet, ssrc, 111, 700 );
            ASSERT_TRUE( endpoint.SendRtp( id, packet, size ) );
            ASSERT_TRUE( PumpUntilAtLeast( browser.rtpReceived, 1 ) );
            ASSERT_TRUE( 1 == browser.rtpPackets.size() && size == browser.rtpPackets[ 0 ].size() );
            if ( 1 == browser.rtpPackets.size() && size == browser.rtpPackets[ 0 ].size() )
                ASSERT_TRUE( 0 == memcmp( &browser.rtpPackets[ 0 ][ 0 ], packet, size ) );

            // the same number again and one that goes back
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
            size = BuildRtp( packet, ssrc, 111, 699 );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
            // too far ahead to be told from going back
            size = BuildRtp( packet, ssrc, 111, (UInt16) ( 700 + 0x8000 ) );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
            // not a packet of the call
            size = BuildRtp( packet, ssrc + 1, 111, 701 );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
            size = BuildRtp( packet, ssrc, 0, 701 );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
            size = BuildRtp( packet, ssrc, 111, 701 );
            packet[ 0 ] = 0x90;                                 // an extension
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
            size = BuildRtp( packet, ssrc, 111, 701 );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, 12 ) );
            ASSERT_FALSE( endpoint.SendRtp( id + 1000, packet, size ) );
            ASSERT_FALSE( endpoint.SendRtp( id, GUCEF_NULL, size ) );
            size = BuildRtp( packet, ssrc, 111, 701, WEB::CWebRtcEndpoint::MaxRtpSendSize - 11 );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );

            // none of the refusals used up the number; the largest packet and the marker bit pass
            size = BuildRtp( packet, ssrc, 111, 701, WEB::CWebRtcEndpoint::MaxRtpSendSize - 12 );
            packet[ 1 ] |= 0x80;
            ASSERT_TRUE( endpoint.SendRtp( id, packet, size ) );
            ASSERT_TRUE( PumpUntilAtLeast( browser.rtpReceived, 2 ) );
            ASSERT_TRUE( 2 == browser.rtpPackets.size() && size == browser.rtpPackets[ 1 ].size() );
            PumpFor( 100 );
            ASSERT_TRUE( 2 == browser.rtpReceived && 0 == browser.rtpRejected );

            // a call that only receives sends nothing
            endpoint.CloseSession( id );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: What is sent stays readable when the sequence number rolls over, and a burst is cut at the rate limit" )
        try
        {
            CTestSink sink;
            WEB::CWebRtcEndpoint endpoint( provider, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CORE::CString error;
            ASSERT_TRUE( endpoint.Open( SendTestPort + 2, "127.0.0.1", error ) );
            CTestBrowser browser( provider );
            ASSERT_TRUE( browser.Open() );
            const UInt32 id = ConnectSendingCall( endpoint, browser, sink );
            ASSERT_TRUE( 0 != id );
            const UInt32 ssrc = endpoint.GetSendSsrc( id );

            UInt8 packet[ 64 ];
            UInt16 sequence = 65500;
            PumpFor( 1200 );
            for ( int i=0; i<80; ++i )
            {
                const UInt32 size = BuildRtp( packet, ssrc, 111, sequence++ );
                ASSERT_TRUE( endpoint.SendRtp( id, packet, size ) );
                PumpFor( 2 );
            }
            ASSERT_TRUE( PumpUntilAtLeast( browser.rtpReceived, 80 ) );
            ASSERT_TRUE( 80 == browser.rtpReceived && 0 == browser.rtpRejected );
            if ( 80 == browser.rtpPackets.size() )
                ASSERT_TRUE( (UInt8) 43 == browser.rtpPackets[ 79 ][ 12 ] );     // sequence 43 after the rollover

            // a second of tokens at most, whatever was saved up
            PumpFor( 1500 );
            UInt32 sent = 0;
            for ( int i=0; i<150; ++i )
            {
                const UInt32 size = BuildRtp( packet, ssrc, 111, sequence );
                if ( endpoint.SendRtp( id, packet, size ) )
                {
                    ++sent;
                    ++sequence;
                }
            }
            ASSERT_TRUE( WEB::CWebRtcEndpoint::MaxRtpSendPerSecond == sent );
            // and it refills
            PumpFor( 300 );
            const UInt32 size = BuildRtp( packet, ssrc, 111, sequence );
            ASSERT_TRUE( endpoint.SendRtp( id, packet, size ) );
            ASSERT_TRUE( PumpUntilAtLeast( browser.rtpReceived, 80 + sent + 1 ) );
            ASSERT_TRUE( 0 == browser.rtpRejected );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: Without connectivity checks of the peer the consent expires: nothing is sent and the call closes" )
        try
        {
            CTestSink sink;
            WEB::CWebRtcEndpoint endpoint( provider, CORE::CCoreGlobal::Instance()->GetPulseGenerator() );
            CORE::CString error;
            ASSERT_TRUE( endpoint.Open( SendTestPort + 3, "127.0.0.1", error ) );
            endpoint.SetConsentTimeoutInSecs( 1 );
            CTestBrowser browser( provider );
            ASSERT_TRUE( browser.Open() );
            const UInt32 id = ConnectSendingCall( endpoint, browser, sink );
            ASSERT_TRUE( 0 != id );
            const UInt32 ssrc = endpoint.GetSendSsrc( id );

            // checks keep it alive well beyond the timeout
            UInt16 sequence = 1;
            UInt8 packet[ 64 ];
            for ( int i=0; i<5; ++i )
            {
                browser.SendCheck( browser.answerPwd );
                PumpFor( 400 );
                const UInt32 size = BuildRtp( packet, ssrc, 111, sequence++ );
                ASSERT_TRUE( endpoint.SendRtp( id, packet, size ) );
            }
            ASSERT_TRUE( 0 == sink.closed );

            // a check with the wrong password is no consent
            for ( int i=0; i<4; ++i )
            {
                browser.SendCheck( "notthepasswordnotthepassword" );
                PumpFor( 400 );
            }
            ASSERT_TRUE( 1 == sink.closed );
            ASSERT_TRUE( Contains( sink.lastDetail, "confirming" ) );
            const UInt32 size = BuildRtp( packet, ssrc, 111, sequence++ );
            ASSERT_FALSE( endpoint.SendRtp( id, packet, size ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    CORE::CLogStreamScope::FlushLogs();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ALL WebRTC SEND TESTS COMPLETED" );
}

/*-------------------------------------------------------------------------*/
