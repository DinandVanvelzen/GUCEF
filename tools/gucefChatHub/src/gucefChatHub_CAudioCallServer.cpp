/*
 *  gucefChatHub: chat hub with LLM bots for the family chat servers (IRC, Matrix)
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

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_CMCPPRINCIPAL_H
#include "gucefCOM_CMcpPrincipal.h"
#define GUCEF_COM_CMCPPRINCIPAL_H
#endif /* GUCEF_COM_CMCPPRINCIPAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_WEB_CWEBSOCKETHANDSHAKE_H
#include "gucefWEB_CWebSocketHandshake.h"
#define GUCEF_WEB_CWEBSOCKETHANDSHAKE_H
#endif /* GUCEF_WEB_CWEBSOCKETHANDSHAKE_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#include "gucefWEB_CMcpStaticBearerAuthenticator.h"
#define GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H
#endif /* GUCEF_WEB_CMCPSTATICBEARERAUTHENTICATOR_H ? */

#include "gucefChatHub_CMatrixBackend.h"
#include "gucefChatHub_CAudioCallServer.h"
#include "gucefChatHub_CScopedChatBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CAudioCallServer::SubProtocol = "gucef-callaudio.1";

static const char* PrivateKeyPrefix = "private:";        /**< as in CMatrixBackend */
static const UInt32 MaxCatchUpFrames = 3;
static const UInt32 MinTokenLength = 16;
static const UInt32 MaxNameLength = 256;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
SendJson( WEB::TWebSocketConnectionPtr connection, const CORE::CDataNode& message )
{GUCEF_TRACE;

    CORE::CString text;
    if ( !connection.IsNULL() && connection->IsOpen() && COM::CJsonRpcEndpoint::ToJsonText( message, text ) )
        connection->SendText( text );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
AttributeOf( const CORE::CDataNode& node, const char* name )
{GUCEF_TRACE;

    return node.GetAttributeValue( name ).AsString( CORE::CString::Empty, true );
}

/*-------------------------------------------------------------------------*/

/** The web socket handshake needs the SHA-1 codec, which a plugin next to the program provides */
static bool
EnsureHandshakeCodec( void )
{GUCEF_TRACE;

    if ( WEB::CWebSocketHandshake::IsAvailable() )
        return true;
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/codecspluginSTBRUMMEHASH_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/codecspluginSTBRUMMEHASH";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/codecspluginSTBRUMMEHASH";
    CORE::CString secondPluginPath = "$MODULEDIR$/codecspluginSTBRUMMEHASH_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefChatHub", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefChatHub", true );
    return WEB::CWebSocketHandshake::IsAvailable();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
LowerOf( const CORE::CString& text )
{GUCEF_TRACE;

    return text.Lowercase();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

SAudioCallSettings::SAudioCallSettings( void )
    : port( 0 )
    , token()
    , tokenFile()
    , tokenFileMode( "mounted-secret" )
    , serverName()
    , accountScope()
    , otherScopes()
    , accountsVerified( true )
    , startTimeoutInMs( 10000 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CAudioCallServer::SSession::SSession( void )
    : connection()
    , openedAtTicks( 0 )
    , bot( GUCEF_NULL )
    , call( GUCEF_NULL )
    , callId()
    , clockStartTicks( 0 )
    , samplesSent( 0 )
    , speaking( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

/** Stands between the HTTP server and the web socket server: only requests with the token and the sub protocol are upgraded */
class CAudioCallServer::CUpgradeGate : public WEB::CIWebSocketUpgradeHandler
{
    public:

    CUpgradeGate( CAudioCallServer& owner, WEB::CIWebSocketUpgradeHandler& inner )
        : WEB::CIWebSocketUpgradeHandler(), m_owner( owner ), m_inner( inner ) {}

    virtual bool OnWebSocketUpgradeRequested( WEB::CHTTPServer& server                 ,
                                              COMCORE::CTCPServerConnection& connection ,
                                              const WEB::CHttpRequestData& request      ,
                                              WEB::CHttpResponseData& response          ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( !m_owner.Authorize( request, response ) )
            return false;
        WEB::CHttpRequestData::TStringMap::const_iterator protocols = request.otherHeaders.find( "sec-websocket-protocol" );
        if ( protocols == request.otherHeaders.end() || std::string::npos == protocols->second.STL_String().find( SubProtocol ) )
        {
            response.statusCode = 400;
            return false;
        }
        return m_inner.OnWebSocketUpgradeRequested( server, connection, request, response );
    }

    virtual void OnWebSocketConnectionEstablished( WEB::CHTTPServer& server                 ,
                                                   COMCORE::CTCPServerConnection& connection ,
                                                   const WEB::CHttpRequestData& request      ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_inner.OnWebSocketConnectionEstablished( server, connection, request );
    }

    private:

    CAudioCallServer& m_owner;
    WEB::CIWebSocketUpgradeHandler& m_inner;
};

/*-------------------------------------------------------------------------*/

CAudioCallServer::CAudioCallServer( const SAudioCallSettings& settings )
    : CORE::CObserver()
    , m_settings( settings )
    , m_server()
    , m_gate( GUCEF_NULL )
    , m_authenticator()
    , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), TickInMs )
    , m_bots()
    , m_sessions()
    , m_nextCallNumber( 1 )
    , m_open( false )
    , m_samples()
{GUCEF_TRACE;

    WEB::CWebGlobal::Instance();
    WEB::CWebSocketServer::TStringVector protocols;
    protocols.push_back( SubProtocol );
    m_server.SetSupportedSubProtocols( protocols );
    m_server.SetMaxMessageSize( MaxBinaryMessageBytes );
    m_gate = GUCEF_NEW CUpgradeGate( *this, m_server );
    m_server.GetHttpServer().SetWebSocketUpgradeHandler( m_gate );
    SubscribeTo( &m_server );
    SubscribeTo( &m_timer );
}

/*-------------------------------------------------------------------------*/

CAudioCallServer::~CAudioCallServer()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    Close();
    m_server.GetHttpServer().SetWebSocketUpgradeHandler( &m_server );
    GUCEF_DELETE m_gate;
    m_gate = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::AddBot( CLlmBot* bot )
{GUCEF_TRACE;

    if ( GUCEF_NULL != bot )
        m_bots.push_back( bot );
}

/*-------------------------------------------------------------------------*/

bool
CAudioCallServer::Open( CORE::CString& error )
{GUCEF_TRACE;

    if ( m_open )
        return true;
    if ( 0 == m_settings.port )
    {
        error = "no port";
        return false;
    }
    if ( !EnsureHandshakeCodec() )
    {
        error = "the SHA-1 codec plugin codecspluginSTBRUMMEHASH is not available";
        return false;
    }
    m_authenticator = WEB::CWebGlobal::Instance()->GetMcpHttpAuthenticatorFactory().Create( WEB::CIMcpHttpAuthenticator::StaticBearerAuthenticatorName );
    if ( m_authenticator.IsNULL() )
    {
        error = "the bearer token authenticator is not available";
        return false;
    }
    WEB::CMcpStaticBearerAuthenticator* bearer = static_cast< WEB::CMcpStaticBearerAuthenticator* >( m_authenticator.GetPointerAlways() );
    bearer->SetTokenLabel( "audio-call" );
    CORE::CString token = m_settings.token;
    if ( token.IsNULLOrEmpty() )
    {
        if ( m_settings.tokenFile.IsNULLOrEmpty() )
        {
            error = "no token and no token file";
            return false;
        }
        if ( "owner-only" == m_settings.tokenFileMode )
        {
            bearer->SetTokenFile( m_settings.tokenFile );
        }
        else
        if ( "mounted-secret" == m_settings.tokenFileMode )
        {
            CORE::CDynamicBuffer content;
            if ( !CORE::ReadMountedSecretFile( m_settings.tokenFile, content, error ) )
                return false;
            token = WEB::CIMcpHttpAuthenticator::GetTokenOfFileContent( content );
        }
        else
        {
            error = "the token file mode \"" + m_settings.tokenFileMode + "\" is not known";
            return false;
        }
    }
    if ( !token.IsNULLOrEmpty() )
    {
        if ( token.Length() < MinTokenLength || !WEB::CIMcpHttpAuthenticator::IsBearerToken68( token.C_String(), token.Length() ) )
        {
            error = "the token is shorter than 16 characters or not a bearer token";
            return false;
        }
        bearer->SetToken( token );
    }
    if ( !m_authenticator->Prepare( error ) )
        return false;
    if ( !m_server.Listen( m_settings.port ) )
    {
        error = "cannot listen on port " + CORE::UInt32ToString( m_settings.port );
        return false;
    }
    m_timer.SetEnabled( true );
    m_open = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::Close( void )
{GUCEF_TRACE;

    m_timer.SetEnabled( false );
    while ( !m_sessions.empty() )
        EndSession( m_sessions.begin()->first, true, "the hub is stopping" );
    m_server.Close();
    m_open = false;
}

/*-------------------------------------------------------------------------*/

bool CAudioCallServer::IsOpen( void ) const { return m_open; }
UInt16 CAudioCallServer::GetPort( void ) const { return m_server.GetPort(); }
UInt32 CAudioCallServer::GetSessionCount( void ) const { return (UInt32) m_sessions.size(); }

/*-------------------------------------------------------------------------*/

CORE::CString
CAudioCallServer::ConversationKeyOf( const CORE::CString& account )
{GUCEF_TRACE;

    return CORE::CString( PrivateKeyPrefix ) + account;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CAudioCallServer::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEFChatHub::CAudioCallServer";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CAudioCallServer::Authorize( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
{GUCEF_TRACE;

    COM::CMcpPrincipal principal;
    WEB::CHttpResponseData challenge;
    if ( !m_authenticator.IsNULL() && m_authenticator->Authenticate( request, principal, challenge ) )
        return true;
    response.statusCode = challenge.statusCode >= 400 ? challenge.statusCode : 401;
    response.otherHeaders = challenge.otherHeaders;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: A client of the audio call socket was refused: no valid token" );
    return false;
}

/*-------------------------------------------------------------------------*/

CLlmBot*
CAudioCallServer::FindBot( const CORE::CString& nick ) const
{GUCEF_TRACE;

    const CORE::CString wanted = LowerOf( nick );
    for ( size_t i=0; i<m_bots.size(); ++i )
    {
        if ( LowerOf( m_bots[ i ]->GetSettings().nick ) == wanted )
            return m_bots[ i ];
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::OnNotify( CORE::CNotifier* notifier   ,
                            const CORE::CEvent& eventId ,
                            CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == &m_timer )
    {
        if ( CORE::CTimer::TimerUpdateEvent == eventId )
            Tick();
        return;
    }
    if ( notifier != &m_server || GUCEF_NULL == eventData )
        return;

    if ( WEB::CWebSocketServer::ClientConnectedEvent == eventId )
    {
        const WEB::TWebSocketConnectionPtr& connection = static_cast< WEB::TWebSocketServerConnectedEventData* >( eventData )->GetData();
        if ( connection.IsNULL() )
            return;
        SSession& session = m_sessions[ connection->GetId() ];
        session.connection = connection;
        session.openedAtTicks = MT::PrecisionTickCount();
    }
    else
    if ( WEB::CWebSocketServer::TextMessageEvent == eventId )
    {
        const WEB::SWebSocketServerTextMessage& message = static_cast< WEB::TWebSocketServerTextMessageEventData* >( eventData )->GetData();
        TSessionMap::iterator i = m_sessions.find( message.connection->GetId() );
        if ( i != m_sessions.end() )
            OnText( (*i).second, message.text );
    }
    else
    if ( WEB::CWebSocketServer::BinaryMessageEvent == eventId )
    {
        const WEB::SWebSocketServerBinaryMessage& message = static_cast< WEB::TWebSocketServerBinaryMessageEventData* >( eventData )->GetData();
        TSessionMap::iterator i = m_sessions.find( message.connection->GetId() );
        if ( i != m_sessions.end() )
            OnBinary( (*i).second, message.data );
    }
    else
    if ( WEB::CWebSocketServer::ClientDisconnectedEvent == eventId )
    {
        const WEB::SWebSocketServerClosedInfo& info = static_cast< WEB::TWebSocketServerClosedEventData* >( eventData )->GetData();
        if ( !info.connection.IsNULL() )
            EndSession( info.connection->GetId(), false, CORE::CString::Empty );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::SendError( SSession& session, const char* code, const CORE::CString& message )
{GUCEF_TRACE;

    CORE::CDataNode node( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "type", CORE::CString( "error" ) );
    node.SetAttribute( "code", CORE::CString( code ) );
    node.SetAttribute( "message", message );
    SendJson( session.connection, node );
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::OnText( SSession& session, const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDataNode message;
    if ( !COM::CJsonRpcEndpoint::ParseJsonText( text, message ) )
    {
        SendError( session, "bad_json", "the message is not JSON" );
        if ( GUCEF_NULL == session.call )
            EndSession( session.connection->GetId(), true, CORE::CString::Empty );
        return;
    }
    const CORE::CString type = AttributeOf( message, "type" );
    if ( "start" == type )
    {
        if ( GUCEF_NULL != session.call )
            SendError( session, "already_started", "the call started already" );
        else
            StartCall( session, message );
        return;
    }
    if ( GUCEF_NULL == session.call )
    {
        SendError( session, "not_started", "send start first" );
        return;
    }
    if ( "interrupt" == type )
    {
        session.call->Interrupt();
    }
    else
    if ( "end" == type )
    {
        EndSession( session.connection->GetId(), true, CORE::CString::Empty );
    }
    else
    {
        SendError( session, "unknown_type", "the message type is not known" );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::OnBinary( SSession& session, const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    if ( GUCEF_NULL == session.call )
    {
        SendError( session, "not_started", "audio before start" );
        EndSession( session.connection->GetId(), true, CORE::CString::Empty );
        return;
    }
    const UInt32 count = data.GetDataSize() / 2;
    if ( 0 == count )
        return;
    const UInt8* bytes = static_cast< const UInt8* >( data.GetConstBufferPtr() );
    m_samples.resize( count );
    for ( UInt32 i=0; i<count; ++i )
    {
        const Int16 value = (Int16) ( (UInt16) bytes[ i * 2 ] | ( (UInt16) bytes[ i * 2 + 1 ] << 8 ) );
        m_samples[ i ] = (Float32) value / 32768.0f;
    }
    session.call->PushRawInput( &m_samples[ 0 ], count );
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::StartCall( SSession& session, const CORE::CDataNode& message )
{GUCEF_TRACE;

    const CORE::CString botNick = AttributeOf( message, "bot" );
    const CORE::CString user = AttributeOf( message, "user" );
    const CORE::CString room = AttributeOf( message, "room" );
    const CORE::CString requestedId = AttributeOf( message, "call" );
    const UInt32 rate = message.GetAttributeValue( "sampleRate" ).AsUInt32( CBotCall::RawRate );
    const UInt32 connectionId = session.connection->GetId();

    CORE::CString problemCode;
    CORE::CString problem;
    CLlmBot* bot = GUCEF_NULL;
    if ( rate != CBotCall::RawRate )
    {
        problemCode = "bad_sample_rate";
        problem = "the audio is 16000 Hz mono";
    }
    else
    if ( user.IsNULLOrEmpty() || room.IsNULLOrEmpty() || user.Length() > MaxNameLength || room.Length() > MaxNameLength || requestedId.Length() > MaxNameLength )
    {
        problemCode = "bad_start";
        problem = "start needs a user and a room of at most 256 characters";
    }
    else
    {
        bot = FindBot( botNick );
        if ( GUCEF_NULL == bot )
        {
            problemCode = "unknown_bot";
            problem = "there is no such bot";
        }
    }
    if ( !problemCode.IsNULLOrEmpty() )
    {
        SendError( session, problemCode.C_String(), problem );
        EndSession( connectionId, true, CORE::CString::Empty );
        return;
    }

    SChatCall call;
    call.callId = "audio:" + ( requestedId.IsNULLOrEmpty() ? CORE::UInt32ToString( m_nextCallNumber++ ) : requestedId );
    call.partyId = "audio-bridge";
    call.callVersion = "audio";
    call.accountId = CMatrixBackend::AccountOf( user, m_settings.serverName );
    call.senderName = call.accountId;
    call.accountVerified = m_settings.accountsVerified;
    call.conversationKey = ConversationKeyOf( call.accountId );
    // the backend with the empty scope passes ids as they are: one that looks like an account of another backend is
    // refused, as CScopedChatBackend does for the messages of that backend
    if ( m_settings.accountScope.IsNULLOrEmpty() &&
         ( CollidesWithScopes( m_settings.otherScopes, call.accountId ) || CollidesWithScopes( m_settings.otherScopes, call.conversationKey ) ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: An audio call is refused: its account looks like one of another backend" );
        SendError( session, "bad_user", "that user is not one of this backend" );
        EndSession( connectionId, true, CORE::CString::Empty );
        return;
    }
    // the call is one of an account of the backend the socket belongs to, as that backend hands its accounts to the bots
    call.accountId = ScopedAccountId( m_settings.accountScope, call.accountId );
    call.conversationKey = ScopedConversationKey( m_settings.accountScope, call.conversationKey );
    call.replyTarget = room;

    CBotCall* botCall = bot->OpenAudioCall( call, problem );
    if ( GUCEF_NULL == botCall )
    {
        SendError( session, "cannot_take_call", problem );
        EndSession( connectionId, true, CORE::CString::Empty );
        return;
    }
    session.bot = bot;
    session.call = botCall;
    session.callId = call.callId;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Audio call " + call.callId + " of " + call.accountId + " with bot " + bot->GetSettings().nick );

    CORE::CDataNode started( GUCEF_DATATYPE_OBJECT );
    started.SetAttribute( "type", CORE::CString( "started" ) );
    started.SetAttribute( "call", call.callId );
    started.SetAttribute( "sampleRate", (UInt32) CBotCall::RawRate );
    started.SetAttribute( "format", CORE::CString( "pcm_s16le" ) );
    SendJson( session.connection, started );
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::Tick( void )
{GUCEF_TRACE;

    const UInt64 now = MT::PrecisionTickCount();
    std::vector< UInt32 > over;
    for ( TSessionMap::iterator i = m_sessions.begin(); i != m_sessions.end(); ++i )
    {
        SSession& session = (*i).second;
        if ( GUCEF_NULL == session.call )
        {
            if ( MT::PrecisionTimerTicksToMs( now - session.openedAtTicks ) >= m_settings.startTimeoutInMs )
            {
                SendError( session, "start_timeout", "no start was sent" );
                over.push_back( (*i).first );
            }
        }
        else
        if ( !session.bot->IsAudioCallOpen( session.callId ) )
        {
            over.push_back( (*i).first );
        }
        else
        {
            TickSession( session, now );
        }
    }
    for ( size_t i=0; i<over.size(); ++i )
    {
        TSessionMap::iterator found = m_sessions.find( over[ i ] );
        // the bot ended a call by itself: the client hears why
        EndSession( over[ i ], true, found != m_sessions.end() && GUCEF_NULL != found->second.call ? CORE::CString( "the call is over" ) : CORE::CString::Empty );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::TickSession( SSession& session, UInt64 now )
{GUCEF_TRACE;

    if ( 0 == session.clockStartTicks )
    {
        session.clockStartTicks = now;
        session.samplesSent = 0;
    }
    const UInt64 due = (UInt64) ( MT::PrecisionTimerTicksToMs( now - session.clockStartTicks ) * ( CBotCall::RawRate / 1000 ) );
    if ( due > session.samplesSent + (UInt64) MaxCatchUpFrames * FrameSamples )
        session.samplesSent = ( ( due - (UInt64) MaxCatchUpFrames * FrameSamples ) / FrameSamples ) * FrameSamples;

    bool sentAudio = false;
    Float32 speech[ FrameSamples ];
    Int16 pcm[ FrameSamples ];
    while ( session.samplesSent + FrameSamples <= due )
    {
        const UInt32 spoken = session.call->PullRawOutput( speech, FrameSamples );
        session.samplesSent += FrameSamples;
        if ( 0 == spoken )
            continue;
        for ( UInt32 n=0; n<spoken; ++n )
        {
            Float32 value = speech[ n ] * 32767.0f;
            value = value > 32767.0f ? 32767.0f : ( value < -32768.0f ? -32768.0f : value );
            pcm[ n ] = (Int16) value;
        }
        // little endian on the wire whatever the machine is
        UInt8 bytes[ FrameSamples * 2 ];
        for ( UInt32 n=0; n<spoken; ++n )
        {
            bytes[ n * 2 ] = (UInt8) ( (UInt16) pcm[ n ] & 0xFF );
            bytes[ n * 2 + 1 ] = (UInt8) ( (UInt16) pcm[ n ] >> 8 );
        }
        session.connection->SendBinary( bytes, spoken * 2 );
        sentAudio = true;
    }

    const bool speaking = sentAudio || session.call->IsSpeaking();
    if ( speaking != session.speaking )
    {
        session.speaking = speaking;
        CORE::CDataNode node( GUCEF_DATATYPE_OBJECT );
        node.SetAttribute( "type", CORE::CString( "speaking" ) );
        node.SetAttribute( "active", speaking );
        SendJson( session.connection, node );
    }
}

/*-------------------------------------------------------------------------*/

void
CAudioCallServer::EndSession( UInt32 connectionId, bool closeSocket, const CORE::CString& endReason )
{GUCEF_TRACE;

    TSessionMap::iterator i = m_sessions.find( connectionId );
    if ( i == m_sessions.end() )
        return;
    SSession session = (*i).second;
    m_sessions.erase( i );
    if ( GUCEF_NULL != session.bot && GUCEF_NULL != session.call )
        session.bot->CloseAudioCall( session.callId );
    if ( closeSocket && !session.connection.IsNULL() && session.connection->IsOpen() )
    {
        if ( !endReason.IsNULLOrEmpty() )
        {
            CORE::CDataNode node( GUCEF_DATATYPE_OBJECT );
            node.SetAttribute( "type", CORE::CString( "ended" ) );
            node.SetAttribute( "reason", endReason );
            SendJson( session.connection, node );
        }
        session.connection->Close();
    }
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
