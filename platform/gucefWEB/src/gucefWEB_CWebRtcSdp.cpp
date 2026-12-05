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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <sstream>
#include <stdlib.h>

#include "gucefWEB_CWebRtcSdp.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static bool
StartsWith( const std::string& s, const char* prefix )
{
    return 0 == s.compare( 0, strlen( prefix ), prefix );
}

/*-------------------------------------------------------------------------*/

static std::string
Lower( std::string s )
{
    for ( size_t i=0; i<s.size(); ++i )
        if ( s[ i ] >= 'A' && s[ i ] <= 'Z' )
            s[ i ] = (char) ( s[ i ] - 'A' + 'a' );
    return s;
}

/*-------------------------------------------------------------------------*/

static void
SplitWords( const std::string& s, GUCEF::vector< std::string >& words )
{
    size_t pos = 0;
    while ( pos < s.size() )
    {
        while ( pos < s.size() && s[ pos ] == ' ' )
            ++pos;
        size_t end = s.find( ' ', pos );
        if ( end == std::string::npos )
            end = s.size();
        if ( end > pos )
            words.push_back( s.substr( pos, end - pos ) );
        pos = end;
    }
}

/*-------------------------------------------------------------------------*/

/** Sets the credentials and fingerprint attributes, to the session or to the section that is being read */
static void
ApplyAttribute( const std::string& name, const std::string& value, CORE::CString& ufrag, CORE::CString& pwd, CORE::CString& fpAlg, CORE::CString& fp, CORE::CString& setup )
{
    if ( name == "ice-ufrag" )
        ufrag = value.c_str();
    else if ( name == "ice-pwd" )
        pwd = value.c_str();
    else if ( name == "setup" )
        setup = value.c_str();
    else if ( name == "fingerprint" )
    {
        size_t space = value.find( ' ' );
        if ( space != std::string::npos )
        {
            fpAlg = Lower( value.substr( 0, space ) ).c_str();
            fp = value.substr( space + 1 ).c_str();
        }
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SWebRtcSdpMedia::SWebRtcSdpMedia( void )
    : kind(), port( 0 ), protocol(), payloadTypes(), mid(), direction( "sendrecv" ), iceUfrag(), icePwd()
    , fingerprintAlgorithm(), fingerprint(), setup(), rtcpMux( false ), opusPayloadType( -1 ), opusChannels( 2 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

SWebRtcSdp::SWebRtcSdp( void )
    : iceUfrag(), icePwd(), fingerprintAlgorithm(), fingerprint(), setup(), iceLite( false ), media()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString SWebRtcSdp::EffectiveUfrag( const SWebRtcSdpMedia& m ) const { return m.iceUfrag.IsNULLOrEmpty() ? iceUfrag : m.iceUfrag; }
CORE::CString SWebRtcSdp::EffectivePwd( const SWebRtcSdpMedia& m ) const { return m.icePwd.IsNULLOrEmpty() ? icePwd : m.icePwd; }
CORE::CString SWebRtcSdp::EffectiveFingerprint( const SWebRtcSdpMedia& m ) const { return m.fingerprint.IsNULLOrEmpty() ? fingerprint : m.fingerprint; }
CORE::CString SWebRtcSdp::EffectiveFingerprintAlgorithm( const SWebRtcSdpMedia& m ) const { return m.fingerprint.IsNULLOrEmpty() ? fingerprintAlgorithm : m.fingerprintAlgorithm; }
CORE::CString SWebRtcSdp::EffectiveSetup( const SWebRtcSdpMedia& m ) const { return m.setup.IsNULLOrEmpty() ? setup : m.setup; }

/*-------------------------------------------------------------------------*/

SWebRtcAnswerSettings::SWebRtcAnswerSettings( void )
    : iceUfrag(), icePwd(), fingerprint(), address(), port( 0 ), setup( "active" ), sessionId( 1 )
    , sendSsrc( 0 ), cname(), streamId(), trackId()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcSdp::Parse( const CORE::CString& text, SWebRtcSdp& sdp )
{GUCEF_TRACE;

    sdp = SWebRtcSdp();
    const std::string all = text.STL_String();
    std::istringstream lines( all );
    std::string line;
    bool sawVersion = false;
    SWebRtcSdpMedia* current = GUCEF_NULL;
    GUCEF::vector< std::string > rtpmaps;       // "<pt> <encoding>" lines of the section being read

    while ( std::getline( lines, line ) )
    {
        while ( !line.empty() && ( line[ line.size() - 1 ] == '\r' || line[ line.size() - 1 ] == ' ' ) )
            line.erase( line.size() - 1 );
        if ( line.size() < 2 || line[ 1 ] != '=' )
            continue;

        char type = line[ 0 ];
        std::string value = line.substr( 2 );
        if ( 'v' == type )
        {
            sawVersion = ( value == "0" );
        }
        else if ( 'm' == type )
        {
            GUCEF::vector< std::string > words;
            SplitWords( value, words );
            if ( words.size() < 3 )
                return false;
            sdp.media.push_back( SWebRtcSdpMedia() );
            current = &sdp.media.back();
            current->kind = words[ 0 ].c_str();
            current->port = (UInt16) atoi( words[ 1 ].c_str() );
            current->protocol = words[ 2 ].c_str();
            for ( size_t i=3; i<words.size(); ++i )
                current->payloadTypes.push_back( (UInt8) atoi( words[ i ].c_str() ) );
        }
        else if ( 'a' == type )
        {
            std::string name = value, attrValue;
            size_t colon = value.find( ':' );
            if ( colon != std::string::npos )
            {
                name = value.substr( 0, colon );
                attrValue = value.substr( colon + 1 );
            }
            if ( GUCEF_NULL == current )
            {
                if ( name == "ice-lite" )
                    sdp.iceLite = true;
                else
                    ApplyAttribute( name, attrValue, sdp.iceUfrag, sdp.icePwd, sdp.fingerprintAlgorithm, sdp.fingerprint, sdp.setup );
            }
            else
            {
                if ( name == "mid" )
                    current->mid = attrValue.c_str();
                else if ( name == "rtcp-mux" )
                    current->rtcpMux = true;
                else if ( name == "sendrecv" || name == "sendonly" || name == "recvonly" || name == "inactive" )
                    current->direction = name.c_str();
                else if ( name == "rtpmap" )
                {
                    // "111 opus/48000/2": the first Opus wins
                    GUCEF::vector< std::string > words;
                    SplitWords( attrValue, words );
                    if ( words.size() == 2 && current->opusPayloadType < 0 && StartsWith( Lower( words[ 1 ] ), "opus/" ) )
                    {
                        current->opusPayloadType = atoi( words[ 0 ].c_str() );
                        size_t lastSlash = words[ 1 ].rfind( '/' );
                        size_t firstSlash = words[ 1 ].find( '/' );
                        current->opusChannels = ( lastSlash != firstSlash ) ? atoi( words[ 1 ].c_str() + lastSlash + 1 ) : 1;
                    }
                }
                else
                    ApplyAttribute( name, attrValue, current->iceUfrag, current->icePwd, current->fingerprintAlgorithm, current->fingerprint, current->setup );
            }
        }
    }
    return sawVersion && !sdp.media.empty();
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcSdp::BuildAnswer( const SWebRtcSdp& offer, const SWebRtcAnswerSettings& local, CORE::CString& answer, UInt32& audioIndex )
{GUCEF_TRACE;

    // the first audio section with Opus is accepted
    Int32 accepted = -1;
    for ( UInt32 i=0; i<offer.media.size(); ++i )
    {
        if ( offer.media[ i ].kind == "audio" && offer.media[ i ].opusPayloadType >= 0 && offer.media[ i ].port != 0 )
        {
            accepted = (Int32) i;
            break;
        }
    }
    if ( accepted < 0 )
        return false;
    audioIndex = (UInt32) accepted;

    std::ostringstream out;
    out << "v=0\r\n"
        << "o=- " << local.sessionId << " 2 IN IP4 127.0.0.1\r\n"
        << "s=-\r\n"
        << "t=0 0\r\n"
        << "a=ice-lite\r\n"
        << "a=group:BUNDLE " << offer.media[ accepted ].mid.C_String() << "\r\n"
        << "a=msid-semantic: WMS\r\n";

    for ( UInt32 i=0; i<offer.media.size(); ++i )
    {
        const SWebRtcSdpMedia& m = offer.media[ i ];
        if ( (Int32) i != accepted )
        {
            // refused: port 0, the first format of the offer, inactive
            out << "m=" << m.kind.C_String() << " 0 " << m.protocol.C_String() << " "
                << ( m.payloadTypes.empty() ? 0 : (int) m.payloadTypes[ 0 ] ) << "\r\n"
                << "c=IN IP4 0.0.0.0\r\n"
                << "a=mid:" << m.mid.C_String() << "\r\n"
                << "a=inactive\r\n";
            continue;
        }

        // what the peer takes and what it gives
        const bool peerReceives = m.direction == "sendrecv" || m.direction == "recvonly";
        const bool peerSends = m.direction == "sendrecv" || m.direction == "sendonly";
        const bool sends = 0 != local.sendSsrc && peerReceives;
        const char* direction = sends ? ( peerSends ? "sendrecv" : "sendonly" )
                                      : ( peerSends ? "recvonly" : "inactive" );

        out << "m=audio " << local.port << " UDP/TLS/RTP/SAVPF " << m.opusPayloadType << "\r\n"
            << "c=IN IP4 " << local.address.C_String() << "\r\n"
            << "a=rtcp:" << local.port << "\r\n"
            << "a=candidate:1 1 udp 2130706431 " << local.address.C_String() << " " << local.port << " typ host\r\n"
            << "a=ice-ufrag:" << local.iceUfrag.C_String() << "\r\n"
            << "a=ice-pwd:" << local.icePwd.C_String() << "\r\n"
            << "a=fingerprint:sha-256 " << local.fingerprint.C_String() << "\r\n"
            << "a=setup:" << local.setup.C_String() << "\r\n"
            << "a=mid:" << m.mid.C_String() << "\r\n"
            << "a=" << direction << "\r\n"
            << "a=rtcp-mux\r\n"
            << "a=rtpmap:" << m.opusPayloadType << " opus/48000/2\r\n"
            << "a=fmtp:" << m.opusPayloadType << " minptime=10;useinbandfec=1" << ( sends ? ";stereo=0;sprop-stereo=0" : "" ) << "\r\n";
        if ( sends )
        {
            out << "a=ptime:20\r\n"
                << "a=msid:" << local.streamId.C_String() << " " << local.trackId.C_String() << "\r\n"
                << "a=ssrc:" << local.sendSsrc << " cname:" << local.cname.C_String() << "\r\n"
                << "a=ssrc:" << local.sendSsrc << " msid:" << local.streamId.C_String() << " " << local.trackId.C_String() << "\r\n";
        }
    }
    answer = out.str().c_str();
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
