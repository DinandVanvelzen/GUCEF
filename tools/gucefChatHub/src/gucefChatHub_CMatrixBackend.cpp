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

#include <string.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefAGENTIC_HttpJson.h"

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */
#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_CMatrixBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

using namespace GUCEF;

using AGENTIC::BufferAsText;
using AGENTIC::HttpExchange;
using AGENTIC::JsonExchange;
using AGENTIC::SHttpReply;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const UInt32 FirstRetryDelayInMs = 2000;
static const UInt32 MaxRetryDelayInMs = 60000;
static const UInt32 RejoinIntervalInMs = 30000;
static const UInt32 StopWaitInMs = 30000;
static const UInt32 SendIdleInMs = 100;
/** the Matrix limit of an event is 65 KB; an answer of a model is nowhere near, this keeps it from ever being refused */
static const UInt32 MaxMessageBytes = 30000;
static const char* PrivateKeyPrefix = "private:";
static const char* SyncFilter =
    "{\"presence\":{\"not_types\":[\"*\"]},\"account_data\":{\"not_types\":[\"*\"]},"
    "\"room\":{\"ephemeral\":{\"not_types\":[\"*\"]},\"account_data\":{\"not_types\":[\"*\"]},"
    "\"state\":{\"lazy_load_members\":true},\"timeline\":{\"limit\":50}}}";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

SMatrixSettings::SMatrixSettings( void )
    : homeserverUrl()
    , serverName()
    , syncTimeoutInMs( 10000 )
    , requestTimeoutInMs( 20000 )
{
}

/*-------------------------------------------------------------------------*/

static std::string
ToLowerAscii( const std::string& text )
{
    std::string result( text );
    for ( size_t i=0; i<result.size(); ++i )
    {
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::AliasOf( const CORE::CString& room, const CORE::CString& serverName )
{
    std::string name = room.STL_String();
    if ( name.empty() )
        return CORE::CString::Empty;
    if ( '#' != name[ 0 ] )
        name = "#" + name;
    if ( std::string::npos == name.find( ':' ) )
        name += ":" + serverName.STL_String();
    return CORE::CString( name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::LocalPartOf( const CORE::CString& userId )
{
    const std::string id = userId.STL_String();
    const size_t start = ( !id.empty() && '@' == id[ 0 ] ) ? 1 : 0;
    const size_t colon = id.find( ':', start );
    return CORE::CString( ToLowerAscii( id.substr( start, colon == std::string::npos ? std::string::npos : colon - start ) ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::AccountOf( const CORE::CString& userId, const CORE::CString& serverName )
{
    const std::string id = userId.STL_String();
    const size_t colon = id.find( ':' );
    if ( std::string::npos != colon && ToLowerAscii( id.substr( colon + 1 ) ) == ToLowerAscii( serverName.STL_String() ) )
        return LocalPartOf( userId );
    return CORE::CString( ToLowerAscii( id ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::UrlEncode( const CORE::CString& text )
{
    static const char* hex = "0123456789ABCDEF";
    const std::string in = text.STL_String();
    std::string out;
    for ( size_t i=0; i<in.size(); ++i )
    {
        const unsigned char c = (unsigned char) in[ i ];
        if ( ( c >= 'A' && c <= 'Z' ) || ( c >= 'a' && c <= 'z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '.' == c || '_' == c || '~' == c )
        {
            out += (char) c;
        }
        else
        {
            out += '%';
            out += hex[ c >> 4 ];
            out += hex[ c & 15 ];
        }
    }
    return CORE::CString( out );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::JsonString( const CORE::CString& text )
{
    static const char* hex = "0123456789abcdef";
    const std::string in = text.STL_String();
    std::string out = "\"";
    for ( size_t i=0; i<in.size(); ++i )
    {
        const unsigned char c = (unsigned char) in[ i ];
        switch ( c )
        {
            case '"': out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
            {
                if ( c < 0x20 )
                {
                    out += "\\u00";
                    out += hex[ c >> 4 ];
                    out += hex[ c & 15 ];
                }
                else
                {
                    out += (char) c;
                }
            }
        }
    }
    out += "\"";
    return CORE::CString( out );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::FileNameForMimeType( const CORE::CString& mimeType )
{
    const std::string type = ToLowerAscii( mimeType.STL_String() );
    if ( std::string::npos != type.find( "mpeg" ) || std::string::npos != type.find( "mp3" ) )
        return "voice.mp3";
    if ( std::string::npos != type.find( "mp4" ) || std::string::npos != type.find( "m4a" ) || std::string::npos != type.find( "aac" ) )
        return "voice.m4a";
    if ( std::string::npos != type.find( "wav" ) )
        return "voice.wav";
    if ( std::string::npos != type.find( "flac" ) )
        return "voice.flac";
    if ( std::string::npos != type.find( "webm" ) )
        return "voice.webm";
    return "voice.ogg";
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::ImageSize( const CORE::CDynamicBuffer& bytes, UInt32& width, UInt32& height )
{
    const unsigned char* data = static_cast< const unsigned char* >( bytes.GetConstBufferPtr() );
    const UInt32 size = bytes.GetDataSize();
    if ( GUCEF_NULL == data )
        return false;
    // PNG: the signature, then the IHDR chunk with the width and height, big endian
    static const unsigned char pngSignature[ 8 ] = { 0x89, 'P', 'N', 'G', 0x0D, 0x0A, 0x1A, 0x0A };
    if ( size >= 24 && 0 == memcmp( data, pngSignature, 8 ) && 0 == memcmp( data + 12, "IHDR", 4 ) )
    {
        width = ( (UInt32) data[ 16 ] << 24 ) | ( (UInt32) data[ 17 ] << 16 ) | ( (UInt32) data[ 18 ] << 8 ) | data[ 19 ];
        height = ( (UInt32) data[ 20 ] << 24 ) | ( (UInt32) data[ 21 ] << 16 ) | ( (UInt32) data[ 22 ] << 8 ) | data[ 23 ];
        return width > 0 && height > 0;
    }
    // JPEG: the segments up to a start of frame, which holds the height and the width
    if ( size >= 4 && 0xFF == data[ 0 ] && 0xD8 == data[ 1 ] )
    {
        UInt32 at = 2;
        while ( at + 9 < size )
        {
            if ( 0xFF != data[ at ] )
                return false;
            const unsigned char marker = data[ at + 1 ];
            if ( 0xFF == marker )
            {
                ++at;
                continue;
            }
            const UInt32 length = ( (UInt32) data[ at + 2 ] << 8 ) | data[ at + 3 ];
            const bool startOfFrame = marker >= 0xC0 && marker <= 0xCF && 0xC4 != marker && 0xC8 != marker && 0xCC != marker;
            if ( startOfFrame )
            {
                height = ( (UInt32) data[ at + 5 ] << 8 ) | data[ at + 6 ];
                width = ( (UInt32) data[ at + 7 ] << 8 ) | data[ at + 8 ];
                return width > 0 && height > 0;
            }
            if ( length < 2 )
                return false;
            at += 2 + length;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::ImageMessageJson( const CORE::CString& contentUri         ,
                                  const CORE::CString& mimeType           ,
                                  const CORE::CDynamicBuffer& bytes       ,
                                  const CORE::CString& description        )
{
    const std::string type = ToLowerAscii( mimeType.STL_String() );
    const CORE::CString fileName = "picture." + CORE::CString( "image/jpeg" == type ? "jpg" : ( "image/webp" == type ? "webp" : ( "image/gif" == type ? "gif" : "png" ) ) );
    CORE::CString info = "\"mimetype\":" + JsonString( mimeType ) + ",\"size\":" + CORE::UInt32ToString( bytes.GetDataSize() );
    UInt32 width = 0;
    UInt32 height = 0;
    if ( ImageSize( bytes, width, height ) )
        info += ",\"w\":" + CORE::UInt32ToString( width ) + ",\"h\":" + CORE::UInt32ToString( height );
    return "{\"msgtype\":\"m.image\",\"body\":" + JsonString( description.IsNULLOrEmpty() ? fileName : description ) +
           ",\"filename\":" + JsonString( fileName ) + ",\"url\":" + JsonString( contentUri ) + ",\"info\":{" + info + "},\"m.mentions\":{}}";
}

/*-------------------------------------------------------------------------*/

static CORE::CString
NodeText( const CORE::CDataNode& node, const char* name )
{
    const CORE::CVariant& value = node.GetAttributeValue( name );
    return value.IsInitialized() ? value.AsString() : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMatrixBackend::CMatrixBackend( const SBotSettings& settings                        ,
                                const SMatrixSettings& server                       ,
                                const CORE::CString::StringVector& otherBots        ,
                                const CORE::CString& threadPoolName                 )
    : IChatBackend()
    , m_settings( settings )
    , m_server( server )
    , m_otherBots( otherBots )
    , m_threadPoolName( threadPoolName )
    , m_sink( GUCEF_NULL )
    , m_lock()
    , m_wantRun( false )
    , m_syncRunning( false )
    , m_sendRunning( false )
    , m_connected( false )
    , m_connectedReported( false )
    , m_accessToken()
    , m_userId()
    , m_nextBatch()
    , m_rooms()
    , m_inbox()
    , m_outbox()
    , m_nextTransactionId( 1 )
    , m_index( GUCEF_NULL )
    , m_privateChatAccounts()
{GUCEF_TRACE;

    std::string url = m_server.homeserverUrl.STL_String();
    while ( !url.empty() && '/' == url[ url.size() - 1 ] )
        url.erase( url.size() - 1 );
    m_server.homeserverUrl = url;
}

/*-------------------------------------------------------------------------*/

CMatrixBackend::~CMatrixBackend()
{GUCEF_TRACE;

    Disconnect( CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::SetSink( IChatBackendSink* sink )
{
    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::Connect( void )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( m_wantRun )
            return true;
        m_wantRun = true;
        m_syncRunning = true;
        m_sendRunning = true;
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " (" + m_settings.displayName +
                      ") connects to Matrix server " + m_server.serverName + " at " + m_server.homeserverUrl );
    {
        CORE::CASync async( m_threadPoolName );
        async.QueueMemberCallback( this, &CMatrixBackend::RunSyncLoop, (UInt32) 0 );
        async.Submit();
    }
    {
        CORE::CASync async( m_threadPoolName );
        async.QueueMemberCallback( this, &CMatrixBackend::RunSendLoop, (UInt32) 0 );
        async.Submit();
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::Disconnect( const CORE::CString& reason )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        if ( !m_wantRun && !m_syncRunning && !m_sendRunning )
            return;
        m_wantRun = false;
    }
    // the sync request that is held at the server ends within its timeout
    UInt32 waitedInMs = 0;
    while ( waitedInMs < StopWaitInMs + m_server.syncTimeoutInMs )
    {
        {
            MT::CScopeMutex lock( m_lock );
            if ( !m_syncRunning && !m_sendRunning )
                return;
        }
        MT::ThreadDelay( 50 );
        waitedInMs += 50;
    }
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " stops while its Matrix threads still run" );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::IsReady( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_connected;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::Pulse( void )
{GUCEF_TRACE;

    std::vector< SChatMessage > messages;
    std::vector< SCallEvent > calls;
    bool connected = false;
    bool report = false;
    {
        MT::CScopeMutex lock( m_lock );
        messages.swap( m_inbox );
        calls.swap( m_callInbox );
        connected = m_connected;
        report = connected != m_connectedReported;
        m_connectedReported = connected;
    }
    if ( GUCEF_NULL == m_sink )
        return;
    if ( report )
    {
        if ( connected )
            m_sink->OnChatConnected();
        else
            m_sink->OnChatDisconnected();
    }
    for ( size_t i=0; i<messages.size(); ++i )
        m_sink->OnChatMessage( messages[ i ] );
    for ( size_t i=0; i<calls.size(); ++i )
    {
        if ( calls[ i ].ended )
            m_sink->OnChatCallEnded( calls[ i ].call.callId );
        else
            m_sink->OnChatCall( calls[ i ].call );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::GetSystemName( void ) const
{
    return "Matrix";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::GetRoomLabel( const CORE::CString& room ) const
{
    return AliasOf( room, m_server.serverName );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::ShowsPlainTextOnly( void ) const
{
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::ApiUrl( const CORE::CString& path ) const
{
    return m_server.homeserverUrl + path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::AuthToken( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_accessToken;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::IsOtherBot( const CORE::CString& localPart ) const
{
    for ( size_t i=0; i<m_otherBots.size(); ++i )
    {
        if ( ToLowerAscii( m_otherBots[ i ].STL_String() ) == localPart.STL_String() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::WaitWhileRunning( UInt32 delayInMs )
{
    UInt32 waitedInMs = 0;
    while ( waitedInMs < delayInMs )
    {
        {
            MT::CScopeMutex lock( m_lock );
            if ( !m_wantRun )
                return false;
        }
        MT::ThreadDelay( 100 );
        waitedInMs += 100;
    }
    MT::CScopeMutex lock( m_lock );
    return m_wantRun;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::TestSetRoom( const CORE::CString& roomId, EChatScope scope, const CORE::CString& name, UInt32 memberCount )
{
    MT::CScopeMutex lock( m_lock );
    SRoomInfo& info = m_rooms[ roomId ];
    info.scope = scope;
    info.configured = CHATSCOPE_PRIVATE != scope;
    info.name = name;
    info.memberCount = memberCount;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::TestSetUserId( const CORE::CString& userId )
{
    MT::CScopeMutex lock( m_lock );
    m_userId = userId;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::Classify( const CORE::CString& roomId                       ,
                          const CORE::CString& sender                       ,
                          const CORE::CString& text                         ,
                          const CORE::CString::StringVector& mentions       ,
                          bool isAudio                                      ,
                          SChatMessage& message                             )
{GUCEF_TRACE;

    EChatScope scope = CHATSCOPE_PRIVATE;
    CORE::CString roomName;
    CORE::CString myUserId;
    {
        MT::CScopeMutex lock( m_lock );
        TRoomMap::const_iterator r = m_rooms.find( roomId );
        if ( r == m_rooms.end() )
            return false;
        if ( (*r).second.configured )
            scope = (*r).second.scope;
        else
        if ( 2 == (*r).second.memberCount )
            scope = CHATSCOPE_PRIVATE;
        else
            return false;
        roomName = (*r).second.name;
        myUserId = m_userId;
    }

    const CORE::CString localPart = LocalPartOf( sender );
    if ( localPart.IsNULLOrEmpty() || sender == myUserId || IsOtherBot( localPart ) )
        return false;

    bool mentionsMe = false;
    for ( size_t i=0; i<mentions.size(); ++i )
    {
        if ( mentions[ i ] == myUserId )
            mentionsMe = true;
    }
    const bool mentionsOther = !mentions.empty() && !mentionsMe;

    CORE::CString rest;
    const bool addressed = IsAddressedTo( text, m_settings.nick, rest );
    CORE::CString body = addressed ? rest : text;

    if ( CHATSCOPE_OWN_ROOM == scope )
    {
        // in its room it answers everything, except what is said to someone else in it
        if ( mentionsOther )
            return false;
        CORE::CString addressee;
        if ( !addressed && StartsWithAddressOf( text, m_otherBots, addressee ) )
            return false;
    }
    else
    if ( CHATSCOPE_SHARED_ROOM == scope )
    {
        // a recording has no address in it
        if ( isAudio || ( !addressed && !mentionsMe ) )
            return false;
    }

    message = SChatMessage();
    message.scope = scope;
    message.addressed = CHATSCOPE_PRIVATE != scope && ( addressed || mentionsMe );
    message.text = isAudio ? CORE::CString::Empty : body;
    message.senderName = localPart;
    message.accountId = AccountOf( sender, m_server.serverName );
    message.accountVerified = true;
    message.replyTarget = roomId;
    message.roomName = CHATSCOPE_PRIVATE == scope ? CORE::CString::Empty : roomName;
    message.conversationKey = CHATSCOPE_PRIVATE == scope ? CORE::CString( PrivateKeyPrefix ) + message.accountId : roomId;

    // whom the answers in a private chat are for, for the index of posted messages
    if ( CHATSCOPE_PRIVATE == scope )
    {
        MT::CScopeMutex lock( m_lock );
        m_privateChatAccounts[ roomId ] = message.accountId;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::Login( void )
{GUCEF_TRACE;

    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    body.SetAttribute( "type", CORE::CString( "m.login.password" ) );
    CORE::CDataNode* identifier = body.AddChild( "identifier", GUCEF_DATATYPE_OBJECT );
    identifier->SetAttribute( "type", CORE::CString( "m.id.user" ) );
    identifier->SetAttribute( "user", m_settings.nick );
    body.SetAttribute( "password", m_settings.password );
    // one device for the bot, however often it logs in
    body.SetAttribute( "device_id", "chathub-" + m_settings.nick );
    body.SetAttribute( "initial_device_display_name", CORE::CString( "gucefChatHub" ) );

    CORE::CDataNode response;
    CORE::CString error;
    if ( !JsonExchange( "POST", ApiUrl( "/_matrix/client/v3/login" ), CORE::CString::StringMap(), &body, m_server.requestTimeoutInMs, response, error ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " cannot log in to Matrix: " + error );
        return false;
    }
    const CORE::CString token = NodeText( response, "access_token" );
    const CORE::CString userId = NodeText( response, "user_id" );
    if ( token.IsNULLOrEmpty() || userId.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + ": the Matrix login gave no access token" );
        return false;
    }
    MT::CScopeMutex lock( m_lock );
    m_accessToken = token;
    m_userId = userId;
    m_nextBatch = CORE::CString::Empty;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::JoinRoom( const CORE::CString& roomIdOrAlias, CORE::CString& roomId )
{GUCEF_TRACE;

    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + AuthToken();
    CORE::CDataNode body( GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode response;
    CORE::CString error;
    if ( !JsonExchange( "POST", ApiUrl( "/_matrix/client/v3/join/" + UrlEncode( roomIdOrAlias ) ), headers, &body,
                        m_server.requestTimeoutInMs, response, error ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " cannot join " + roomIdOrAlias + ": " + error );
        return false;
    }
    roomId = NodeText( response, "room_id" );
    return !roomId.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::JoinConfiguredRooms( void )
{GUCEF_TRACE;

    std::vector< std::pair< CORE::CString, EChatScope > > wanted;
    if ( !m_settings.room.IsNULLOrEmpty() )
        wanted.push_back( std::make_pair( AliasOf( m_settings.room, m_server.serverName ), CHATSCOPE_OWN_ROOM ) );
    for ( size_t i=0; i<m_settings.channels.size(); ++i )
        wanted.push_back( std::make_pair( AliasOf( m_settings.channels[ i ], m_server.serverName ), CHATSCOPE_SHARED_ROOM ) );

    for ( size_t i=0; i<wanted.size(); ++i )
    {
        bool known = false;
        {
            MT::CScopeMutex lock( m_lock );
            TRoomMap::const_iterator r = m_rooms.begin();
            while ( r != m_rooms.end() )
            {
                if ( (*r).second.configured && (*r).second.name == wanted[ i ].first )
                    known = true;
                ++r;
            }
        }
        if ( known )
            continue;
        CORE::CString roomId;
        if ( JoinRoom( wanted[ i ].first, roomId ) )
        {
            MT::CScopeMutex lock( m_lock );
            SRoomInfo& info = m_rooms[ roomId ];
            info.scope = wanted[ i ].second;
            info.configured = true;
            info.name = wanted[ i ].first;
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " joined " + wanted[ i ].first );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::Sync( bool initial )
{GUCEF_TRACE;

    CORE::CString since;
    {
        MT::CScopeMutex lock( m_lock );
        since = m_nextBatch;
    }
    CORE::CString path = "/_matrix/client/v3/sync?set_presence=offline&filter=" + UrlEncode( SyncFilter ) +
                         "&timeout=" + CORE::UInt32ToString( initial ? 0 : m_server.syncTimeoutInMs );
    if ( !since.IsNULLOrEmpty() )
        path += "&since=" + UrlEncode( since );

    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + AuthToken();
    CORE::CDataNode root;
    CORE::CString error;
    Int32 status = 0;
    if ( !JsonExchange( "GET", ApiUrl( path ), headers, GUCEF_NULL, m_server.syncTimeoutInMs + m_server.requestTimeoutInMs, root, error, &status ) )
    {
        if ( 401 == status )
        {
            // the token is no longer valid: log in again
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ": the Matrix access token was refused, logging in again" );
            MT::CScopeMutex lock( m_lock );
            m_accessToken = CORE::CString::Empty;
        }
        else
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ": Matrix sync failed: " + error );
        }
        return false;
    }
    HandleSyncResponse( root, initial );
    const CORE::CString next = NodeText( root, "next_batch" );
    if ( !next.IsNULLOrEmpty() )
    {
        MT::CScopeMutex lock( m_lock );
        m_nextBatch = next;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::HandleSyncResponse( const CORE::CDataNode& root, bool initial )
{GUCEF_TRACE;

    const CORE::CDataNode* rooms = root.FindChild( "rooms" );
    if ( GUCEF_NULL == rooms )
        return;

    // invitations: a chat with the bot is begun by inviting it
    const CORE::CDataNode* invites = rooms->FindChild( "invite" );
    if ( GUCEF_NULL != invites )
    {
        const CORE::CDataNode* invite = invites->GetFirstChild();
        while ( GUCEF_NULL != invite )
        {
            const CORE::CString roomId = invite->GetName();
            invite = invite->GetNext();
            CORE::CString joinedId;
            if ( JoinRoom( roomId, joinedId ) )
            {
                MT::CScopeMutex lock( m_lock );
                m_rooms[ joinedId ];
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " accepted an invitation" );
            }
        }
    }

    const CORE::CDataNode* joined = rooms->FindChild( "join" );
    if ( GUCEF_NULL == joined )
        return;
    const CORE::CDataNode* room = joined->GetFirstChild();
    while ( GUCEF_NULL != room )
    {
        const CORE::CString roomId = room->GetName();
        HandleJoinedRoom( roomId, *room, initial );
        room = room->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::HandleJoinedRoom( const CORE::CString& roomId, const CORE::CDataNode& room, bool initial )
{GUCEF_TRACE;

    const CORE::CDataNode* summary = room.FindChild( "summary" );
    if ( GUCEF_NULL != summary )
    {
        const CORE::CVariant& count = summary->GetAttributeValue( "m.joined_member_count" );
        if ( count.IsInitialized() )
        {
            MT::CScopeMutex lock( m_lock );
            m_rooms[ roomId ].memberCount = count.AsUInt32();
        }
    }
    else
    {
        MT::CScopeMutex lock( m_lock );
        m_rooms[ roomId ];
    }

    // what was said before the bot started was not for it
    if ( initial )
        return;
    const CORE::CDataNode* timeline = room.FindChild( "timeline" );
    const CORE::CDataNode* events = GUCEF_NULL != timeline ? timeline->FindChild( "events" ) : GUCEF_NULL;
    if ( GUCEF_NULL == events )
        return;
    const CORE::CDataNode* event = events->GetFirstChild();
    while ( GUCEF_NULL != event )
    {
        HandleEvent( roomId, *event );
        event = event->GetNext();
    }
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::HandleEvent( const CORE::CString& roomId, const CORE::CDataNode& event )
{GUCEF_TRACE;

    const CORE::CString type = NodeText( event, "type" );
    const CORE::CString sender = NodeText( event, "sender" );

    // what an account in volatile mode says, edits, reactions and messages for others included, is noted (in memory
    // only) so that the end of the mode redacts exactly those events; the index leaves out every other account
    if ( GUCEF_NULL != m_index && !sender.IsNULLOrEmpty() && "m.room.redaction" != type && GUCEF_NULL == event.FindChild( "state_key" ) &&
         GUCEF_NULL == event.GetAttribute( CORE::CString( "state_key" ) ) )
    {
        CORE::CString myUserId;
        {
            MT::CScopeMutex lock( m_lock );
            myUserId = m_userId;
        }
        const CORE::CString eventId = NodeText( event, "event_id" );
        if ( sender != myUserId && !eventId.IsNULLOrEmpty() )
            m_index->RecordOwn( AccountOf( sender, m_server.serverName ), roomId, eventId );
    }

    if ( "m.room.member" == type )
    {
        // the members of a room, for telling a chat of two from a room
        return;
    }

    if ( "m.room.encrypted" == type )
    {
        bool say = false;
        {
            MT::CScopeMutex lock( m_lock );
            TRoomMap::iterator r = m_rooms.find( roomId );
            if ( r != m_rooms.end() && sender != m_userId && !(*r).second.encryptedNoticeGiven &&
                 ( (*r).second.configured || 2 == (*r).second.memberCount ) )
            {
                (*r).second.encryptedNoticeGiven = true;
                say = true;
            }
        }
        if ( say )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " cannot read an encrypted room" );
            SOutgoing item;
            item.typing = false;
            item.typingActive = false;
            item.roomId = roomId;
            item.text = "I cannot read encrypted rooms. Start a new chat with me and switch encryption off for it.";
            QueueOutgoing( item );
        }
        return;
    }

    if ( 0 == type.HasSubstr( "m.call." ) )
    {
        HandleCallEvent( roomId, type, sender, event );
        return;
    }

    if ( "m.room.message" != type )
        return;
    const CORE::CDataNode* content = event.FindChild( "content" );
    if ( GUCEF_NULL == content )
        return;

    // an edit of an earlier message is not a new message
    const CORE::CDataNode* relation = content->FindChild( "m.relates_to" );
    if ( GUCEF_NULL != relation && "m.replace" == NodeText( *relation, "rel_type" ) )
        return;

    const CORE::CString msgType = NodeText( *content, "msgtype" );
    const bool isAudio = "m.audio" == msgType;
    if ( "m.text" != msgType && !isAudio )
        return;

    CORE::CString::StringVector mentions;
    const CORE::CDataNode* mentionNode = content->FindChild( "m.mentions" );
    const CORE::CDataNode* userIds = GUCEF_NULL != mentionNode ? mentionNode->FindChild( "user_ids" ) : GUCEF_NULL;
    if ( GUCEF_NULL != userIds )
    {
        const CORE::CDataNode* id = userIds->GetFirstChild();
        while ( GUCEF_NULL != id )
        {
            const CORE::CString userId = id->GetValue().AsString();
            if ( !userId.IsNULLOrEmpty() )
                mentions.push_back( userId );
            id = id->GetNext();
        }
    }

    SChatMessage message;
    if ( !Classify( roomId, sender, NodeText( *content, "body" ), mentions, isAudio, message ) )
        return;
    message.eventId = NodeText( event, "event_id" );

    if ( isAudio )
    {
        const CORE::CString url = NodeText( *content, "url" );
        if ( url.IsNULLOrEmpty() )
            return;     // an encrypted recording has a "file" instead of a "url"
        message.hasAudio = true;
        message.audio.source = url;
        const CORE::CDataNode* info = content->FindChild( "info" );
        if ( GUCEF_NULL != info )
        {
            message.audio.mimeType = NodeText( *info, "mimetype" );
            message.audio.sizeInBytes = info->GetAttributeValue( "size" ).AsUInt32( 0 );
            message.audio.durationInMs = info->GetAttributeValue( "duration" ).AsUInt32( 0 );
        }
        message.audio.fileName = FileNameForMimeType( message.audio.mimeType );
    }
    MT::CScopeMutex lock( m_lock );
    m_inbox.push_back( message );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::RunSyncLoop( UInt32 unused )
{GUCEF_TRACE;

    UInt32 retryDelayInMs = FirstRetryDelayInMs;
    UInt32 sinceRejoinInMs = 0;
    bool synced = false;
    while ( true )
    {
        {
            MT::CScopeMutex lock( m_lock );
            if ( !m_wantRun )
                break;
        }

        if ( AuthToken().IsNULLOrEmpty() )
        {
            synced = false;
            if ( !Login() )
            {
                if ( !WaitWhileRunning( retryDelayInMs ) )
                    break;
                retryDelayInMs = retryDelayInMs * 2 > MaxRetryDelayInMs ? MaxRetryDelayInMs : retryDelayInMs * 2;
                continue;
            }
            JoinConfiguredRooms();
            sinceRejoinInMs = 0;
        }

        if ( !synced )
        {
            // the first sync only learns where the rooms stand: nothing in it is answered
            if ( Sync( true ) )
            {
                synced = true;
                retryDelayInMs = FirstRetryDelayInMs;
                MT::CScopeMutex lock( m_lock );
                m_connected = true;
                GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " is logged in as " + m_userId );
            }
            else
            {
                if ( !WaitWhileRunning( retryDelayInMs ) )
                    break;
                retryDelayInMs = retryDelayInMs * 2 > MaxRetryDelayInMs ? MaxRetryDelayInMs : retryDelayInMs * 2;
            }
            continue;
        }

        const UInt32 startTick = MT::PrecisionTickCount();
        if ( Sync( false ) )
        {
            retryDelayInMs = FirstRetryDelayInMs;
            {
                MT::CScopeMutex lock( m_lock );
                m_connected = true;
            }
        }
        else
        {
            {
                MT::CScopeMutex lock( m_lock );
                m_connected = false;
            }
            if ( !WaitWhileRunning( retryDelayInMs ) )
                break;
            retryDelayInMs = retryDelayInMs * 2 > MaxRetryDelayInMs ? MaxRetryDelayInMs : retryDelayInMs * 2;
            continue;
        }

        // a room that could not be joined yet (it did not exist) is tried again now and then
        sinceRejoinInMs += (UInt32) ( MT::PrecisionTickCount() - startTick );
        if ( sinceRejoinInMs >= RejoinIntervalInMs )
        {
            sinceRejoinInMs = 0;
            JoinConfiguredRooms();
        }
    }

    {
        MT::CScopeMutex lock( m_lock );
        m_connected = false;
        m_syncRunning = false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::SendReply( const CORE::CString& replyTarget ,
                           EChatScope scope                 ,
                           const CORE::CString& addressee   ,
                           const CORE::CString& text        ,
                           const CORE::CString& forAccount  )
{GUCEF_TRACE;

    SOutgoing item;
    item.typing = false;
    item.typingActive = false;
    item.roomId = replyTarget;
    CORE::CString body = text;
    if ( body.STL_String().size() > MaxMessageBytes )
        body = CORE::CString( body.STL_String().substr( 0, MaxMessageBytes ) ) + "...";
    if ( CHATSCOPE_PRIVATE != scope && !addressee.IsNULLOrEmpty() )
    {
        body = addressee + ": " + body;
        // a mention puts the message in the notifications of the person: the account asked, of this server or another
        MT::CScopeMutex lock( m_lock );
        const std::string::size_type colon = m_userId.STL_String().find( ':' );
        if ( !forAccount.IsNULLOrEmpty() && '@' == forAccount.STL_String()[ 0 ] )
            item.mentionUserId = forAccount;
        else
        if ( std::string::npos != colon )
            item.mentionUserId = "@" + ( forAccount.IsNULLOrEmpty() ? addressee : forAccount ) + m_userId.STL_String().substr( colon );
    }
    item.text = body;
    item.account = AnsweredAccount( replyTarget, forAccount );
    QueueOutgoing( item );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::SupportsCalls( void ) const
{GUCEF_TRACE;

    return true;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::HandleCallEvent( const CORE::CString& roomId, const CORE::CString& type, const CORE::CString& sender, const CORE::CDataNode& event )
{GUCEF_TRACE;

    const CORE::CDataNode* content = event.FindChild( "content" );
    if ( GUCEF_NULL == content )
        return;
    const CORE::CString callId = NodeText( *content, "call_id" );
    if ( callId.IsNULLOrEmpty() )
        return;

    const CORE::CString localPart = LocalPartOf( sender );
    CORE::CString myUserId;
    bool privateRoom = false;
    {
        MT::CScopeMutex lock( m_lock );
        myUserId = m_userId;
        TRoomMap::const_iterator r = m_rooms.find( roomId );
        if ( r != m_rooms.end() )
            privateRoom = (*r).second.configured ? CHATSCOPE_PRIVATE == (*r).second.scope : 2 == (*r).second.memberCount;
    }
    if ( sender == myUserId || localPart.IsNULLOrEmpty() || IsOtherBot( localPart ) || !privateRoom )
        return;

    SCallEvent item;
    item.call.callId = callId;
    if ( "m.call.hangup" == type || "m.call.reject" == type )
    {
        item.ended = true;
        MT::CScopeMutex lock( m_lock );
        m_callInbox.push_back( item );
        return;
    }
    if ( "m.call.invite" != type )
        return;

    // an invitation that waited longer than its lifetime is not a call anymore
    const CORE::CDataNode* unsignedPart = event.FindChild( "unsigned" );
    const UInt32 age = GUCEF_NULL != unsignedPart ? unsignedPart->GetAttributeValue( "age" ).AsUInt32( 0 ) : 0;
    const UInt32 lifetime = content->GetAttributeValue( "lifetime" ).AsUInt32( 60000 );
    if ( age > lifetime )
        return;

    const CORE::CDataNode* offer = content->FindChild( "offer" );
    if ( GUCEF_NULL == offer || NodeText( *offer, "type" ) != "offer" )
        return;
    item.call.offerSdp = NodeText( *offer, "sdp" );
    item.call.partyId = NodeText( *content, "party_id" );
    item.call.callVersion = NodeText( *content, "version" );
    item.call.senderName = localPart;
    item.call.accountId = AccountOf( sender, m_server.serverName );
    item.call.accountVerified = true;
    item.call.conversationKey = CORE::CString( PrivateKeyPrefix ) + item.call.accountId;
    item.call.replyTarget = roomId;
    if ( item.call.offerSdp.IsNULLOrEmpty() )
        return;
    MT::CScopeMutex lock( m_lock );
    m_privateChatAccounts[ roomId ] = item.call.accountId;
    m_callInbox.push_back( item );
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::AnswerCall( const SChatCall& call, const CORE::CString& answerSdp )
{GUCEF_TRACE;

    // version "1" calls name the device of each side; the older version 0 has no party id
    const bool versionOne = call.callVersion != "0";
    SOutgoing item;
    item.typing = false;
    item.typingActive = false;
    item.roomId = call.replyTarget;
    item.eventType = "m.call.answer";
    item.rawJson = "{\"call_id\":" + JsonString( call.callId ) +
                   ( versionOne ? ",\"party_id\":" + JsonString( "chathub-" + m_settings.nick ) + ",\"version\":\"1\"" : CORE::CString( ",\"version\":0" ) ) +
                   ",\"answer\":{\"type\":\"answer\",\"sdp\":" + JsonString( answerSdp ) + "}}";
    QueueOutgoing( item );
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::EndCall( const SChatCall& call, bool wasAnswered, const CORE::CString& reason )
{GUCEF_TRACE;

    const bool versionOne = call.callVersion != "0";
    SOutgoing item;
    item.typing = false;
    item.typingActive = false;
    item.roomId = call.replyTarget;
    item.eventType = wasAnswered ? "m.call.hangup" : "m.call.reject";
    item.rawJson = "{\"call_id\":" + JsonString( call.callId ) +
                   ( versionOne ? ",\"party_id\":" + JsonString( "chathub-" + m_settings.nick ) + ",\"version\":\"1\"" : CORE::CString( ",\"version\":0" ) ) +
                   ( wasAnswered && !reason.IsNULLOrEmpty() ? ",\"reason\":" + JsonString( reason ) : CORE::CString::Empty ) + "}";
    QueueOutgoing( item );
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::SendTyping( const CORE::CString& replyTarget, bool active )
{GUCEF_TRACE;

    SOutgoing item;
    item.typing = true;
    item.typingActive = active;
    item.roomId = replyTarget;
    QueueOutgoing( item );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::SendImage( const CORE::CString& replyTarget         ,
                           const CORE::CString& mimeType            ,
                           const CORE::CDynamicBuffer& bytes        ,
                           const CORE::CString& description         ,
                           const CORE::CString& forAccount          )
{GUCEF_TRACE;

    if ( mimeType.IsNULLOrEmpty() || 0 == bytes.GetDataSize() )
        return false;
    SOutgoing item;
    item.typing = false;
    item.typingActive = false;
    item.roomId = replyTarget;
    item.text = description;
    item.imageMimeType = mimeType;
    item.imageBytes = bytes;
    item.account = AnsweredAccount( replyTarget, forAccount );
    QueueOutgoing( item );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::UploadMedia( const CORE::CString& mimeType, const CORE::CDynamicBuffer& bytes, CORE::CString& contentUri )
{GUCEF_TRACE;

    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + AuthToken();
    for ( UInt32 attempt=0; attempt<3; ++attempt )
    {
        SHttpReply reply;
        if ( !HttpExchange( "POST", ApiUrl( "/_matrix/media/v3/upload" ), headers, &bytes, mimeType, m_server.requestTimeoutInMs * 3, reply ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " could not upload a picture to Matrix: " + reply.error );
            return false;
        }
        if ( 429 == reply.statusCode )
        {
            if ( !WaitWhileRunning( 1000 ) )
                return false;
            continue;
        }
        CORE::CDataNode root;
        if ( reply.statusCode >= 200 && reply.statusCode <= 299 && COM::CJsonRpcEndpoint::ParseJsonText( BufferAsText( reply.body, reply.body.GetDataSize() ), root ) )
            contentUri = NodeText( root, "content_uri" );
        if ( !contentUri.StartsWith( "mxc://" ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ": Matrix refused a picture: HTTP " +
                               CORE::Int32ToString( reply.statusCode ) + " " + BufferAsText( reply.body, 200 ) );
            return false;
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::QueueOutgoing( const SOutgoing& item )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    if ( item.typing )
    {
        // only the latest state of the indicator of a room matters
        for ( std::deque< SOutgoing >::iterator i = m_outbox.begin(); i != m_outbox.end(); )
        {
            if ( (*i).typing && (*i).roomId == item.roomId )
                i = m_outbox.erase( i );
            else
                ++i;
        }
    }
    m_outbox.push_back( item );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::SendOutgoing( const SOutgoing& item, CORE::CString* eventId )
{GUCEF_TRACE;

    CORE::CString userId;
    UInt32 transactionId = 0;
    {
        MT::CScopeMutex lock( m_lock );
        userId = m_userId;
        transactionId = m_nextTransactionId++;
    }
    CORE::CString url;
    CORE::CString json;
    CORE::CString contentUri;
    if ( !item.imageMimeType.IsNULLOrEmpty() )
    {
        if ( !UploadMedia( item.imageMimeType, item.imageBytes, contentUri ) )
            return false;
        url = ApiUrl( "/_matrix/client/v3/rooms/" + UrlEncode( item.roomId ) + "/send/m.room.message/chathub" +
                      CORE::UInt32ToString( (UInt32) MT::PrecisionTickCount() ) + "x" + CORE::UInt32ToString( transactionId ) );
        json = ImageMessageJson( contentUri, item.imageMimeType, item.imageBytes, item.text );
    }
    else
    if ( !item.eventType.IsNULLOrEmpty() )
    {
        url = ApiUrl( "/_matrix/client/v3/rooms/" + UrlEncode( item.roomId ) + "/send/" + item.eventType + "/chathub" +
                      CORE::UInt32ToString( (UInt32) MT::PrecisionTickCount() ) + "x" + CORE::UInt32ToString( transactionId ) );
        json = item.rawJson;
    }
    else
    if ( item.typing )
    {
        url = ApiUrl( "/_matrix/client/v3/rooms/" + UrlEncode( item.roomId ) + "/typing/" + UrlEncode( userId ) );
        json = item.typingActive ? CORE::CString( "{\"typing\":true,\"timeout\":6000}" ) : CORE::CString( "{\"typing\":false}" );
    }
    else
    {
        url = ApiUrl( "/_matrix/client/v3/rooms/" + UrlEncode( item.roomId ) + "/send/m.room.message/chathub" +
                      CORE::UInt32ToString( (UInt32) MT::PrecisionTickCount() ) + "x" + CORE::UInt32ToString( transactionId ) );
        json = "{\"msgtype\":\"m.text\",\"body\":" + JsonString( item.text ) + ",\"m.mentions\":{" +
               ( item.mentionUserId.IsNULLOrEmpty() ? CORE::CString::Empty : "\"user_ids\":[" + JsonString( item.mentionUserId ) + "]" ) + "}}";
    }
    CORE::CDynamicBuffer body;
    body.Append( json.STL_String().data(), (UInt32) json.STL_String().size() );
    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + AuthToken();

    for ( UInt32 attempt=0; attempt<3; ++attempt )
    {
        SHttpReply reply;
        if ( !HttpExchange( "PUT", url, headers, &body, "application/json", m_server.requestTimeoutInMs, reply ) )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " could not send to Matrix: " + reply.error );
            return false;
        }
        if ( 429 == reply.statusCode )
        {
            // rate limited: the server says when to try again; a second is always enough for a family
            if ( !WaitWhileRunning( 1000 ) )
                return false;
            continue;
        }
        if ( reply.statusCode < 200 || reply.statusCode > 299 )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ": Matrix refused a message: HTTP " +
                               CORE::Int32ToString( reply.statusCode ) + " " + BufferAsText( reply.body, 200 ) );
            return false;
        }
        CORE::CString madeEventId;
        CORE::CDataNode root;
        if ( !item.typing && COM::CJsonRpcEndpoint::ParseJsonText( BufferAsText( reply.body, reply.body.GetDataSize() ), root ) )
            madeEventId = NodeText( root, "event_id" );
        if ( GUCEF_NULL != eventId )
            *eventId = madeEventId;
        // what the bot said for a person, so that a wipe of that person can remove it
        if ( GUCEF_NULL != m_index && !item.account.IsNULLOrEmpty() && !madeEventId.IsNULLOrEmpty() && item.eventType.IsNULLOrEmpty() && !item.typing )
        {
            SMatrixPostedEvent entry;
            entry.account = item.account;
            entry.bot = m_settings.nick;
            entry.roomId = item.roomId;
            entry.eventId = madeEventId;
            entry.mediaUri = contentUri;
            m_index->Record( entry );
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CMatrixBackend::AnsweredAccount( const CORE::CString& roomId, const CORE::CString& forAccount ) const
{GUCEF_TRACE;

    // the account the bot says it answers; in a private chat without one, the person in it. Never guessed in a room
    if ( !forAccount.IsNULLOrEmpty() )
        return forAccount;
    MT::CScopeMutex lock( m_lock );
    std::map< CORE::CString, CORE::CString >::const_iterator p = m_privateChatAccounts.find( roomId );
    TRoomMap::const_iterator r = m_rooms.find( roomId );
    const bool privateChat = r != m_rooms.end() && !(*r).second.configured;
    if ( privateChat && p != m_privateChatAccounts.end() )
        return (*p).second;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

void
CMatrixBackend::SetEventIndex( CMatrixEventIndex* index )
{GUCEF_TRACE;

    m_index = index;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::SupportsServerWipe( void ) const
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::IsPrivateChat( const CORE::CString& roomId ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    TRoomMap::const_iterator r = m_rooms.find( roomId );
    return r != m_rooms.end() && !(*r).second.configured && 2 == (*r).second.memberCount;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::PutJson( const CORE::CString& url, const CORE::CString& json, CORE::CString& response, CORE::CString& error )
{GUCEF_TRACE;

    if ( AuthToken().IsNULLOrEmpty() )
    {
        error = "the bot is not logged in";
        return false;
    }
    CORE::CDynamicBuffer body;
    body.Append( json.STL_String().data(), (UInt32) json.STL_String().size() );
    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + AuthToken();
    for ( UInt32 attempt=0; attempt<5; ++attempt )
    {
        SHttpReply reply;
        if ( !HttpExchange( "PUT", url, headers, &body, "application/json", m_server.requestTimeoutInMs, reply, false ) )
        {
            error = "the server did not answer";
            return false;
        }
        if ( 429 == reply.statusCode )
        {
            MT::ThreadDelay( 1000 );
            continue;
        }
        if ( reply.statusCode < 200 || reply.statusCode > 299 )
        {
            error = 403 == reply.statusCode ? CORE::CString( "server refused" ) : "server refused (" + CORE::Int32ToString( reply.statusCode ) + ")";
            return false;
        }
        response = BufferAsText( reply.body, reply.body.GetDataSize() );
        return true;
    }
    error = "the server is too busy";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::RedactOwnEvent( const CORE::CString& roomId, const CORE::CString& eventId, CORE::CString& error )
{GUCEF_TRACE;

    UInt32 transactionId = 0;
    {
        MT::CScopeMutex lock( m_lock );
        transactionId = m_nextTransactionId++;
    }
    const CORE::CString url = ApiUrl( "/_matrix/client/v3/rooms/" + UrlEncode( roomId ) + "/redact/" + UrlEncode( eventId ) + "/chathubwipe" +
                                      CORE::UInt32ToString( (UInt32) MT::PrecisionTickCount() ) + "x" + CORE::UInt32ToString( transactionId ) );
    CORE::CString response;
    return PutJson( url, "{\"reason\":\"removed at the request of the person it was for\"}", response, error );
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::SendTextNow( const CORE::CString& replyTarget, const CORE::CString& text, CORE::CString& error )
{GUCEF_TRACE;

    SOutgoing item;
    item.typing = false;
    item.typingActive = false;
    item.roomId = replyTarget;
    item.text = text;
    if ( AuthToken().IsNULLOrEmpty() )
    {
        error = "the bot is not logged in";
        return false;
    }
    if ( !SendOutgoing( item ) )
    {
        error = "the message could not be sent";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::RunSendLoop( UInt32 unused )
{GUCEF_TRACE;

    while ( true )
    {
        SOutgoing item;
        bool have = false;
        {
            MT::CScopeMutex lock( m_lock );
            if ( !m_wantRun )
                break;
            if ( !m_outbox.empty() && !m_accessToken.IsNULLOrEmpty() )
            {
                item = m_outbox.front();
                m_outbox.pop_front();
                have = true;
            }
        }
        if ( !have )
        {
            MT::ThreadDelay( SendIdleInMs );
            continue;
        }
        SendOutgoing( item );
    }

    MT::CScopeMutex lock( m_lock );
    m_sendRunning = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMatrixBackend::FetchAudio( const SChatAudio& audio, CORE::CDynamicBuffer& bytes, CORE::CString& error )
{GUCEF_TRACE;

    // mxc://server/mediaId
    const std::string source = audio.source.STL_String();
    const std::string prefix = "mxc://";
    if ( 0 != source.compare( 0, prefix.size(), prefix ) || std::string::npos == source.find( '/', prefix.size() ) )
    {
        error = "not a Matrix media address";
        return false;
    }
    const std::string rest = source.substr( prefix.size() );
    const size_t slash = rest.find( '/' );
    const CORE::CString server = UrlEncode( CORE::CString( rest.substr( 0, slash ) ) );
    const CORE::CString media = UrlEncode( CORE::CString( rest.substr( slash + 1 ) ) );

    CORE::CString::StringMap headers;
    headers[ "Authorization" ] = "Bearer " + AuthToken();

    // media needs the access token since Matrix 1.11; servers that do not have that yet use the older path
    const CORE::CString paths[ 2 ] = { "/_matrix/client/v1/media/download/" + server + "/" + media,
                                       "/_matrix/media/v3/download/" + server + "/" + media };
    for ( int i=0; i<2; ++i )
    {
        SHttpReply reply;
        if ( !HttpExchange( "GET", ApiUrl( paths[ i ] ), headers, GUCEF_NULL, CORE::CString::Empty, m_server.requestTimeoutInMs * 3, reply ) )
        {
            error = reply.error;
            return false;
        }
        if ( reply.statusCode >= 200 && reply.statusCode <= 299 )
        {
            bytes.CopyFrom( reply.body, 0 );
            return true;
        }
        error = "HTTP status " + CORE::Int32ToString( reply.statusCode );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
