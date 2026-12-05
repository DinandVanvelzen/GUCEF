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

#include <string.h>
#include <string>

#ifndef GUCEF_CORE_CRANDOM_H
#include "gucefCORE_CRandom.h"
#define GUCEF_CORE_CRANDOM_H
#endif /* GUCEF_CORE_CRANDOM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_WEB_CSTUNMESSAGE_H
#include "gucefWEB_CStunMessage.h"
#define GUCEF_WEB_CSTUNMESSAGE_H
#endif /* GUCEF_WEB_CSTUNMESSAGE_H ? */

#include "gucefWEB_CWebRtcEndpoint.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 TickIntervalInMs = 50;
static const UInt32 MaxDatagramSize = 1500;
static const UInt32 RtpHeaderSize = 12;
static const UInt32 SendTokensPerTick = CWebRtcEndpoint::MaxRtpSendPerSecond * TickIntervalInMs / 1000;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CWebRtcEndpoint::SSession::SSession( void )
    : id( 0 ), sink( GUCEF_NULL ), localUfrag(), localPwd(), remoteUfrag(), dtls( GUCEF_NULL ), sending(), receiving()
    , remote(), hasRemote( false ), dtlsStarted( false ), connected( false ), idleTicks( 0 )
    , consentTicks( 0 ), sendSsrc( 0 ), sendPayloadType( 0 ), lastSentSequence( 0 ), hasSent( false )
    , sendTokens( CWebRtcEndpoint::MaxRtpSendPerSecond )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CWebRtcEndpoint::CWebRtcEndpoint( const COMCORE::COpenSslTlsProvider& provider, const CORE::PulseGeneratorPtr& pulseGenerator )
    : CORE::CObservingNotifier()
    , m_provider( provider )
    , m_dtlsContext( GUCEF_NULL )
    , m_socket( GUCEF_NULL )
    , m_timer( pulseGenerator, TickIntervalInMs )
    , m_announcedAddress()
    , m_sessions()
    , m_nextId( 1 )
    , m_idleTimeoutTicks( 30 * 1000 / TickIntervalInMs )
    , m_consentTimeoutTicks( 30 * 1000 / TickIntervalInMs )
    , m_port( 0 )
    , m_pulseGenerator( pulseGenerator )
{GUCEF_TRACE;

    SubscribeTo( &m_timer );
}

/*-------------------------------------------------------------------------*/

CWebRtcEndpoint::~CWebRtcEndpoint()
{GUCEF_TRACE;

    m_timer.SetEnabled( false );
    while ( !m_sessions.empty() )
        Remove( m_sessions.back() );
    if ( GUCEF_NULL != m_socket )
    {
        UnsubscribeFrom( m_socket );
        GUCEF_DELETE m_socket;
    }
    GUCEF_DELETE m_dtlsContext;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWebRtcEndpoint::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::WEB::CWebRtcEndpoint";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CWebRtcEndpoint::RandomToken( UInt32 length )
{GUCEF_TRACE;

    static const char alphabet[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    CORE::CString token;
    for ( UInt32 i=0; i<length; ++i )
    {
        char c[ 2 ] = { alphabet[ CORE::CRandom::GetRandomUInt32( 0, (UInt32) sizeof( alphabet ) - 2 ) ], 0 };
        token += c;
    }
    return token;
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcEndpoint::Open( UInt16 port, const CORE::CString& announcedAddress, CORE::CString& error )
{GUCEF_TRACE;

    if ( IsOpen() )
        return true;

    if ( GUCEF_NULL == m_dtlsContext )
    {
        m_dtlsContext = CWebRtcDtlsContext::Create( m_provider, error );
        if ( GUCEF_NULL == m_dtlsContext )
            return false;
    }

    m_socket = GUCEF_NEW COMCORE::CUDPSocket( m_pulseGenerator, false );
    if ( !m_socket->Open( port ) )
    {
        error = "Cannot open UDP port " + CORE::ToString( port );
        GUCEF_DELETE m_socket;
        m_socket = GUCEF_NULL;
        return false;
    }
    SubscribeTo( m_socket );
    m_port = port;
    m_announcedAddress = announcedAddress;
    m_timer.SetEnabled( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool CWebRtcEndpoint::IsOpen( void ) const { return GUCEF_NULL != m_socket && m_socket->IsActive(); }
UInt16 CWebRtcEndpoint::GetPort( void ) const { return m_port; }
UInt32 CWebRtcEndpoint::GetSessionCount( void ) const { return (UInt32) m_sessions.size(); }

/*-------------------------------------------------------------------------*/

const CORE::CString&
CWebRtcEndpoint::GetFingerprint( void ) const
{GUCEF_TRACE;

    static const CORE::CString none;
    return GUCEF_NULL != m_dtlsContext ? m_dtlsContext->GetFingerprint() : none;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::SetIdleTimeoutInSecs( UInt32 secs )
{GUCEF_TRACE;

    m_idleTimeoutTicks = secs * 1000 / TickIntervalInMs;
}

/*-------------------------------------------------------------------------*/

CWebRtcEndpoint::SSession*
CWebRtcEndpoint::FindById( UInt32 id )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sessions.size(); ++i )
        if ( m_sessions[ i ]->id == id )
            return m_sessions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CWebRtcEndpoint::SSession*
CWebRtcEndpoint::FindById( UInt32 id ) const
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sessions.size(); ++i )
        if ( m_sessions[ i ]->id == id )
            return m_sessions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWebRtcEndpoint::SSession*
CWebRtcEndpoint::FindByUfrag( const CORE::CString& localUfrag )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sessions.size(); ++i )
        if ( m_sessions[ i ]->localUfrag == localUfrag )
            return m_sessions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWebRtcEndpoint::SSession*
CWebRtcEndpoint::FindByAddress( const COMCORE::CIPv4Address& address )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sessions.size(); ++i )
        if ( m_sessions[ i ]->hasRemote && m_sessions[ i ]->remote == address )
            return m_sessions[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::Remove( SSession* session )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_sessions.size(); ++i )
    {
        if ( m_sessions[ i ] == session )
        {
            m_sessions.erase( m_sessions.begin() + i );
            break;
        }
    }
    GUCEF_DELETE session->dtls;
    GUCEF_DELETE session;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::CloseSession( UInt32 sessionId )
{GUCEF_TRACE;

    SSession* session = FindById( sessionId );
    if ( GUCEF_NULL == session )
        return;
    if ( GUCEF_NULL != session->dtls && session->hasRemote )
    {
        session->dtls->Close();
        FlushDtls( *session );
    }
    Remove( session );
}

/*-------------------------------------------------------------------------*/

UInt32
CWebRtcEndpoint::AcceptOffer( const CORE::CString& offerSdp, IWebRtcAudioSink* sink, CORE::CString& answerSdp, CORE::CString& error, bool send )
{GUCEF_TRACE;

    if ( !IsOpen() )
    {
        error = "the endpoint is not open";
        return 0;
    }
    SWebRtcSdp offer;
    if ( !CWebRtcSdp::Parse( offerSdp, offer ) )
    {
        error = "the session description is not valid";
        return 0;
    }

    UInt32 audioIndex = 0;
    SWebRtcAnswerSettings local;
    local.iceUfrag = RandomToken( 8 );
    local.icePwd = RandomToken( 24 );
    local.fingerprint = m_dtlsContext->GetFingerprint();
    local.address = m_announcedAddress;
    local.port = m_port;
    local.setup = "active";
    local.sessionId = (UInt64) CORE::CRandom::GetRandomUInt32( 1, 0x7FFFFFFF );
    if ( send )
    {
        local.sendSsrc = CORE::CRandom::GetRandomUInt32( 1, 0xFFFFFFFE );
        local.cname = RandomToken( 16 );
        local.streamId = RandomToken( 24 );
        local.trackId = RandomToken( 24 );
    }
    if ( !CWebRtcSdp::BuildAnswer( offer, local, answerSdp, audioIndex ) )
    {
        error = "the offer has no audio with Opus";
        return 0;
    }

    const SWebRtcSdpMedia& media = offer.media[ audioIndex ];
    CORE::CString setup = offer.EffectiveSetup( media );
    if ( setup == "active" )
    {
        // the peer wants to start the handshake: both sides cannot be the client
        error = "the peer wants to be the DTLS client; this endpoint is the client";
        return 0;
    }
    if ( offer.EffectiveFingerprintAlgorithm( media ) != "sha-256" || offer.EffectiveFingerprint( media ).IsNULLOrEmpty() )
    {
        error = "the offer has no SHA-256 fingerprint";
        return 0;
    }

    SSession* session = GUCEF_NEW SSession();
    session->id = m_nextId++;
    session->sink = sink;
    session->localUfrag = local.iceUfrag;
    session->localPwd = local.icePwd;
    session->remoteUfrag = offer.EffectiveUfrag( media );
    session->sendPayloadType = (UInt8) media.opusPayloadType;
    if ( send && ( media.direction == "sendrecv" || media.direction == "recvonly" ) )
        session->sendSsrc = local.sendSsrc;
    session->dtls = GUCEF_NEW CWebRtcDtlsTransport( *m_dtlsContext, true );
    session->dtls->SetExpectedRemoteFingerprint( offer.EffectiveFingerprint( media ) );
    m_sessions.push_back( session );
    return session->id;
}

/*-------------------------------------------------------------------------*/

UInt32
CWebRtcEndpoint::GetSendSsrc( UInt32 sessionId ) const
{GUCEF_TRACE;

    const SSession* session = FindById( sessionId );
    return GUCEF_NULL != session ? session->sendSsrc : 0;
}

/*-------------------------------------------------------------------------*/

UInt8
CWebRtcEndpoint::GetSendPayloadType( UInt32 sessionId ) const
{GUCEF_TRACE;

    const SSession* session = FindById( sessionId );
    return GUCEF_NULL != session ? session->sendPayloadType : 0;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::SetConsentTimeoutInSecs( UInt32 secs )
{GUCEF_TRACE;

    m_consentTimeoutTicks = secs * 1000 / TickIntervalInMs;
}

/*-------------------------------------------------------------------------*/

bool
CWebRtcEndpoint::SendRtp( UInt32 sessionId, const UInt8* packet, UInt32 size )
{GUCEF_TRACE;

    SSession* session = FindById( sessionId );
    if ( GUCEF_NULL == session || GUCEF_NULL == m_socket || GUCEF_NULL == packet )
        return false;
    if ( !session->connected || !session->hasRemote || 0 == session->sendSsrc || !session->sending.IsKeyed() )
        return false;
    if ( session->consentTicks > m_consentTimeoutTicks || 0 == session->sendTokens )
        return false;

    // version 2 without padding, extension or contributing sources
    if ( size <= RtpHeaderSize || size > MaxRtpSendSize || 0x80 != packet[ 0 ] )
        return false;
    const UInt32 ssrc = ( (UInt32) packet[ 8 ] << 24 ) | ( (UInt32) packet[ 9 ] << 16 ) | ( (UInt32) packet[ 10 ] << 8 ) | packet[ 11 ];
    if ( ssrc != session->sendSsrc || ( packet[ 1 ] & 0x7F ) != session->sendPayloadType )
        return false;
    const UInt16 sequence = (UInt16) ( ( packet[ 2 ] << 8 ) | packet[ 3 ] );
    if ( session->hasSent )
    {
        const UInt16 ahead = (UInt16) ( sequence - session->lastSentSequence );
        if ( 0 == ahead || ahead >= 0x8000 )
            return false;
    }

    UInt8 out[ MaxRtpSendSize + CSrtpContext::AuthTagSize ];
    memcpy( out, packet, size );
    UInt32 outSize = size;
    if ( !session->sending.Protect( out, outSize ) )
        return false;
    session->hasSent = true;
    session->lastSentSequence = sequence;
    --session->sendTokens;
    return m_socket->SendPacketTo( session->remote, out, (UInt16) outSize ) > 0;
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::SetState( SSession& session, IWebRtcAudioSink::EState state, const char* detail )
{GUCEF_TRACE;

    if ( GUCEF_NULL != session.sink )
        session.sink->OnWebRtcState( session.id, state, detail );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::FlushDtls( SSession& session )
{GUCEF_TRACE;

    if ( GUCEF_NULL == session.dtls || !session.hasRemote || GUCEF_NULL == m_socket )
        return;
    GUCEF::vector< GUCEF::vector< UInt8 > > datagrams;
    session.dtls->TakeDatagrams( datagrams );
    for ( size_t i=0; i<datagrams.size(); ++i )
        m_socket->SendPacketTo( session.remote, &datagrams[ i ][ 0 ], (UInt16) datagrams[ i ].size() );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::OnStun( const COMCORE::CIPv4Address& source, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    CStunMessage request;
    if ( !request.Read( data, size ) || CStunMessage::BindingRequest != request.GetType() || !request.HasValidFingerprint() )
        return;

    // the username is "<our ufrag>:<their ufrag>"
    const std::string username = request.GetUsername().STL_String();
    size_t colon = username.find( ':' );
    if ( colon == std::string::npos )
        return;
    SSession* session = FindByUfrag( username.substr( 0, colon ).c_str() );
    UInt8 out[ MaxDatagramSize ];
    if ( GUCEF_NULL == session || !request.HasValidIntegrity( session->localPwd ) )
    {
        UInt32 n = request.BuildBindingError( 401, "Unauthorized", out, sizeof( out ) );
        if ( n > 0 )
            m_socket->SendPacketTo( source, out, (UInt16) n );
        return;
    }

    session->idleTicks = 0;
    session->consentTicks = 0;
    if ( !session->hasRemote || !( session->remote == source ) )
    {
        // the peer checks from the address it will use; the latest valid check wins
        session->remote = source;
        session->hasRemote = true;
    }
    UInt32 n = request.BuildBindingSuccess( session->localPwd, source.GetAddressInHostByteOrder(), source.GetPortInHostByteOrder(), out, sizeof( out ) );
    if ( n > 0 )
        m_socket->SendPacketTo( source, out, (UInt16) n );

    // the path works: begin the DTLS handshake as the client
    if ( !session->dtlsStarted )
    {
        session->dtlsStarted = true;
        if ( !session->dtls->Start() )
        {
            SetState( *session, IWebRtcAudioSink::STATE_FAILED, session->dtls->GetError().C_String() );
            return;
        }
        FlushDtls( *session );
    }
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::OnDtls( SSession& session, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( !session.dtlsStarted )
        return;
    session.idleTicks = 0;
    bool wasEstablished = session.dtls->IsEstablished();
    if ( !session.dtls->FeedDatagram( data, size ) )
    {
        FlushDtls( session );
        SetState( session, IWebRtcAudioSink::STATE_FAILED, session.dtls->GetError().C_String() );
        return;
    }
    FlushDtls( session );
    if ( !wasEstablished && session.dtls->IsEstablished() )
    {
        if ( session.dtls->GetSrtpContexts( session.sending, session.receiving ) )
        {
            session.connected = true;
            SetState( session, IWebRtcAudioSink::STATE_CONNECTED, "" );
        }
        else
            SetState( session, IWebRtcAudioSink::STATE_FAILED, "no SRTP keys" );
    }
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::OnSrtp( SSession& session, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( !session.connected || size > MaxDatagramSize )
        return;
    session.idleTicks = 0;

    // RTCP (payload types 192 to 223 once the marker bit is included) is not used
    UInt8 pt = (UInt8) ( data[ 1 ] & 0x7F );
    if ( data[ 1 ] >= 192 && data[ 1 ] <= 223 && pt >= 64 )
        return;

    UInt8 packet[ MaxDatagramSize ];
    memcpy( packet, data, size );
    UInt32 plainSize = size;
    if ( !session.receiving.Unprotect( packet, plainSize ) )
        return;

    // the header: fixed part, contributing sources and an extension
    UInt32 headerSize = 12 + ( packet[ 0 ] & 0x0F ) * 4;
    if ( packet[ 0 ] & 0x10 )
    {
        if ( plainSize < headerSize + 4 )
            return;
        headerSize += 4 + 4 * ( (UInt32) ( ( packet[ headerSize + 2 ] << 8 ) | packet[ headerSize + 3 ] ) );
    }
    UInt32 end = plainSize;
    if ( packet[ 0 ] & 0x20 && end > headerSize )
    {
        UInt8 padding = packet[ end - 1 ];
        if ( padding > end - headerSize )
            return;
        end -= padding;
    }
    if ( headerSize > end || GUCEF_NULL == session.sink )
        return;

    UInt16 sequence = (UInt16) ( ( packet[ 2 ] << 8 ) | packet[ 3 ] );
    UInt32 timestamp = ( (UInt32) packet[ 4 ] << 24 ) | ( (UInt32) packet[ 5 ] << 16 ) | ( (UInt32) packet[ 6 ] << 8 ) | packet[ 7 ];
    session.sink->OnWebRtcAudio( session.id, (UInt8) ( packet[ 1 ] & 0x7F ), sequence, timestamp, packet + headerSize, end - headerSize );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::OnDatagram( const COMCORE::CIPv4Address& source, const UInt8* data, UInt32 size )
{GUCEF_TRACE;

    if ( size < 2 )
        return;

    // RFC 7983: the first byte tells STUN (0-3), DTLS (20-63) and SRTP (128-191) apart
    if ( data[ 0 ] <= 3 )
    {
        OnStun( source, data, size );
        return;
    }
    SSession* session = FindByAddress( source );
    if ( GUCEF_NULL == session )
        return;
    if ( data[ 0 ] >= 20 && data[ 0 ] <= 63 )
        OnDtls( *session, data, size );
    else if ( data[ 0 ] >= 128 && data[ 0 ] <= 191 )
        OnSrtp( *session, data, size );
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::OnTick( void )
{GUCEF_TRACE;

    // sessions can be removed while the sinks are called, so work from a copy of the ids
    GUCEF::vector< UInt32 > ids;
    for ( size_t i=0; i<m_sessions.size(); ++i )
        ids.push_back( m_sessions[ i ]->id );

    for ( size_t i=0; i<ids.size(); ++i )
    {
        SSession* session = FindById( ids[ i ] );
        if ( GUCEF_NULL == session )
            continue;

        if ( session->dtlsStarted && !session->dtls->IsEstablished() && !session->dtls->HasFailed() )
        {
            session->dtls->HandleTimeout();
            FlushDtls( *session );
            if ( session->dtls->HasFailed() )
                SetState( *session, IWebRtcAudioSink::STATE_FAILED, session->dtls->GetError().C_String() );
        }
        else if ( session->dtlsStarted && session->dtls->HasFailed() && session->connected )
        {
            session->connected = false;
            SetState( *session, IWebRtcAudioSink::STATE_CLOSED, session->dtls->GetError().C_String() );
        }

        session = FindById( ids[ i ] );
        if ( GUCEF_NULL != session )
        {
            session->sendTokens += SendTokensPerTick;
            if ( session->sendTokens > MaxRtpSendPerSecond )
                session->sendTokens = MaxRtpSendPerSecond;

            // consent counts from the first check on; a call that sends does not outlive it
            if ( session->hasRemote && ++session->consentTicks > m_consentTimeoutTicks && 0 != session->sendSsrc && session->connected )
            {
                session->connected = false;
                session->idleTicks = 0;
                SetState( *session, IWebRtcAudioSink::STATE_CLOSED, "the peer stopped confirming" );
            }
        }

        session = FindById( ids[ i ] );
        if ( GUCEF_NULL != session && ++session->idleTicks > m_idleTimeoutTicks )
        {
            bool wasConnected = session->connected;
            session->idleTicks = 0;
            session->connected = false;
            SetState( *session, wasConnected ? IWebRtcAudioSink::STATE_CLOSED : IWebRtcAudioSink::STATE_FAILED, wasConnected ? "the peer went silent" : "the peer never connected" );
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CWebRtcEndpoint::OnNotify( CORE::CNotifier* notifier   ,
                           const CORE::CEvent& eventId ,
                           CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == m_socket && GUCEF_NULL != m_socket )
    {
        if ( COMCORE::CUDPSocket::UDPPacketsRecievedEvent == eventId && GUCEF_NULL != eventData )
        {
            const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventData )->GetData();
            for ( UInt32 i=0; i<data.packetsReceived; ++i )
            {
                const CORE::CDynamicBuffer& buffer = data.packets[ i ].dataBuffer.GetData();
                OnDatagram( data.packets[ i ].sourceAddress, (const UInt8*) buffer.GetConstBufferPtr(), buffer.GetDataSize() );
            }
        }
        return;
    }
    if ( notifier == &m_timer && CORE::CTimer::TimerUpdateEvent == eventId )
        OnTick();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
