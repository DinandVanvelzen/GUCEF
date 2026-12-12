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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_CIrcBackend.h"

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

/** Pulse() is called every 200 ms */
static const UInt32 PulsesPerSecond = 5;
static const UInt32 FirstReconnectDelayInPulses = 5 * PulsesPerSecond;
static const UInt32 MaxReconnectDelayInPulses = 60 * PulsesPerSecond;
/** bytes of text per IRC message: the server adds the prefix and the target to the 512 bytes of a line */
static const size_t MaxLineBytes = 400;
static const char* PrivateKeyPrefix = "private:";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static CORE::CString
LowerCase( const CORE::CString& text )
{
    std::string result = text.STL_String();
    for ( size_t i=0; i<result.size(); ++i )
    {
        if ( result[ i ] >= 'A' && result[ i ] <= 'Z' )
            result[ i ] = (char) ( result[ i ] - 'A' + 'a' );
    }
    return CORE::CString( result );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIrcBackend::CIrcBackend( const SBotSettings& settings                    ,
                          const COM::CIrcClientSettings& server           ,
                          const CORE::CString& operName                   ,
                          const CORE::CString& operPassword               ,
                          const CORE::CString::StringVector& otherBots    )
    : IChatBackend()
    , CORE::CObserver()
    , m_settings( settings )
    , m_ircSettings( server )
    , m_operName( operName )
    , m_operPassword( operPassword )
    , m_otherBots( otherBots )
    , m_irc()
    , m_sink( GUCEF_NULL )
    , m_started( false )
    , m_reconnectDelayInPulses( FirstReconnectDelayInPulses )
    , m_pulsesUntilReconnect( 0 )
{GUCEF_TRACE;

    m_ircSettings.nick = settings.nick;
    m_ircSettings.alternativeNicks.clear();
    m_ircSettings.userName = settings.nick;
    m_ircSettings.realName = settings.displayName.IsNULLOrEmpty() ? settings.nick : settings.displayName;
    m_ircSettings.saslAccount = settings.nick;
    m_ircSettings.saslPassword = settings.password;
    m_ircSettings.autoJoinChannels.clear();
    if ( !settings.room.IsNULLOrEmpty() )
        m_ircSettings.autoJoinChannels.push_back( settings.room );
    for ( size_t i=0; i<settings.channels.size(); ++i )
        m_ircSettings.autoJoinChannels.push_back( settings.channels[ i ] );

    SubscribeTo( &m_irc );
}

/*-------------------------------------------------------------------------*/

CIrcBackend::~CIrcBackend()
{GUCEF_TRACE;

    Disconnect( "Going offline" );
    UnsubscribeAllFromObserver();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CIrcBackend::GetClassTypeName( void ) const
{
    static const CORE::CString classTypeName = "GUCEFChatHub::CIrcBackend";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::SetSink( IChatBackendSink* sink )
{
    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::Connect( void )
{GUCEF_TRACE;

    m_started = true;
    m_pulsesUntilReconnect = 0;
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " (" + m_settings.displayName +
                      ") connects to IRC server " + m_ircSettings.server + ":" + CORE::UInt32ToString( m_ircSettings.port ) );
    if ( !m_irc.Connect( m_ircSettings ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " could not start connecting; trying again later" );
        m_pulsesUntilReconnect = m_reconnectDelayInPulses;
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::Disconnect( const CORE::CString& reason )
{GUCEF_TRACE;

    if ( !m_started )
        return;
    m_started = false;
    m_pulsesUntilReconnect = 0;
    if ( m_irc.IsConnected() )
        m_irc.Disconnect( reason );
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::IsReady( void ) const
{
    return m_irc.IsRegistered();
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::Pulse( void )
{GUCEF_TRACE;

    if ( 0 != m_pulsesUntilReconnect )
    {
        --m_pulsesUntilReconnect;
        if ( 0 == m_pulsesUntilReconnect && m_started && !m_irc.IsConnected() )
        {
            if ( !m_irc.Connect( m_ircSettings ) )
                OnDisconnected();
        }
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIrcBackend::GetSystemName( void ) const
{
    return "IRC";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CIrcBackend::GetRoomLabel( const CORE::CString& room ) const
{
    return room;
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::ShowsPlainTextOnly( void ) const
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::FetchAudio( const SChatAudio& audio, CORE::CDynamicBuffer& bytes, CORE::CString& error )
{
    error = "IRC has no voice messages";
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::IsChannel( const CORE::CString& target ) const
{
    return target.ByteSize() > 1 && ( '#' == target.C_String()[ 0 ] || '&' == target.C_String()[ 0 ] );
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::IsSharedChannel( const CORE::CString& channel ) const
{
    for ( size_t i=0; i<m_settings.channels.size(); ++i )
    {
        if ( COM::CIrcClient::NamesAreEqual( m_settings.channels[ i ], channel ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CIrcBackend::IsOtherBot( const CORE::CString& nickOrAccount ) const
{
    for ( size_t i=0; i<m_otherBots.size(); ++i )
    {
        if ( COM::CIrcClient::NamesAreEqual( m_otherBots[ i ], nickOrAccount ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::OnNotify( CORE::CNotifier* notifier    ,
                       const CORE::CEvent& eventId  ,
                       CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier != &m_irc )
        return;

    const COM::CIrcMessageEventData* data = static_cast< const COM::CIrcMessageEventData* >( eventData );
    if ( COM::CIrcClient::MessageEvent == eventId && GUCEF_NULL != data )
    {
        OnMessage( *data );
    }
    else
    if ( COM::CIrcClient::RegisteredEvent == eventId )
    {
        OnRegistered();
    }
    else
    if ( COM::CIrcClient::DisconnectedEvent == eventId )
    {
        OnDisconnected();
    }
    else
    if ( COM::CIrcClient::JoinEvent == eventId && GUCEF_NULL != data )
    {
        if ( COM::CIrcClient::NamesAreEqual( data->sourceNick, m_irc.GetNick() ) )
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " joined " + data->target );
    }
    else
    if ( COM::CIrcClient::ErrorEvent == eventId && GUCEF_NULL != data )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ": " + data->text );
    }
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::OnRegistered( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " is logged in" );
    m_reconnectDelayInPulses = FirstReconnectDelayInPulses;
    // a bot (+B) shows as one in clients; the operator block exempts it from the flood limits for long answers
    m_irc.SendRaw( "MODE " + m_irc.GetNick() + " +B" );
    if ( !m_operName.IsNULLOrEmpty() && !m_operPassword.IsNULLOrEmpty() )
        m_irc.SendRaw( "OPER " + m_operName + " " + m_operPassword );
    if ( GUCEF_NULL != m_sink )
        m_sink->OnChatConnected();
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::OnDisconnected( void )
{GUCEF_TRACE;

    if ( !m_started )
        return;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " lost the connection; connecting again in " +
                       CORE::UInt32ToString( m_reconnectDelayInPulses / PulsesPerSecond ) + "s" );
    m_pulsesUntilReconnect = m_reconnectDelayInPulses;
    m_reconnectDelayInPulses *= 2;
    if ( m_reconnectDelayInPulses > MaxReconnectDelayInPulses )
        m_reconnectDelayInPulses = MaxReconnectDelayInPulses;
    if ( GUCEF_NULL != m_sink )
        m_sink->OnChatDisconnected();
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::OnMessage( const COM::CIrcMessageEventData& data )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sink )
        return;

    // our own messages come back (echo-message), other bots are never answered, and messages replayed from the
    // history (in a batch) were answered when they were new
    if ( COM::CIrcClient::NamesAreEqual( data.sourceNick, m_irc.GetNick() ) )
        return;
    if ( IsOtherBot( data.sourceNick ) || ( !data.account.IsNULLOrEmpty() && IsOtherBot( data.account ) ) )
        return;
    CORE::CString batch;
    if ( data.message.GetTag( "batch", batch ) )
        return;

    // every client logs in, so the account is known; without account-tag the nick is the account
    SChatMessage message;
    message.accountId = data.account.IsNULLOrEmpty() ? LowerCase( data.sourceNick ) : data.account;
    message.accountVerified = !data.account.IsNULLOrEmpty();
    message.senderName = data.sourceNick;
    CORE::CString text = data.text;

    if ( !IsChannel( data.target ) )
    {
        message.scope = CHATSCOPE_PRIVATE;
        message.conversationKey = PrivateKeyPrefix + message.accountId;
        message.replyTarget = data.sourceNick;
        message.text = text;
        m_sink->OnChatMessage( message );
        return;
    }

    const bool isRoom = !m_settings.room.IsNULLOrEmpty() && COM::CIrcClient::NamesAreEqual( data.target, m_settings.room );
    CORE::CString rest;
    const bool addressed = IsAddressedTo( text, m_irc.GetNick(), rest );
    if ( addressed )
    {
        text = rest;
    }
    else
    if ( isRoom )
    {
        // in its room it answers everything, except what is said to someone else in it
        CORE::CString::StringVector members;
        m_irc.GetChannelMembers( data.target, members );
        CORE::CString addressee;
        if ( StartsWithAddressOf( text, members, addressee ) && !COM::CIrcClient::NamesAreEqual( addressee, m_irc.GetNick() ) )
            return;
    }
    else
    {
        return;
    }
    if ( !isRoom && !IsSharedChannel( data.target ) )
        return;

    message.scope = isRoom ? CHATSCOPE_OWN_ROOM : CHATSCOPE_SHARED_ROOM;
    message.addressed = addressed;
    message.conversationKey = LowerCase( data.target );
    message.replyTarget = data.target;
    message.roomName = data.target;
    message.text = text;
    m_sink->OnChatMessage( message );
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::SendReply( const CORE::CString& replyTarget ,
                        EChatScope scope                 ,
                        const CORE::CString& addressee   ,
                        const CORE::CString& text        ,
                        const CORE::CString& forAccount  )
{GUCEF_TRACE;

    // IRC keeps nothing the hub could remove: whom a line answers is not noted
    (void) forAccount;

    if ( !m_irc.IsRegistered() )
        return;

    std::vector< std::string > lines;
    SplitForIrc( text.STL_String(), MaxLineBytes, lines );
    const bool inChannel = CHATSCOPE_PRIVATE != scope;
    const size_t maxLines = inChannel ? m_settings.maxChannelReplyLines : m_settings.maxPrivateReplyLines;
    const size_t totalLines = lines.size();
    if ( maxLines > 0 && lines.size() > maxLines )
        lines.resize( maxLines );
    for ( size_t i=0; i<lines.size(); ++i )
    {
        CORE::CString line( lines[ i ] );
        if ( 0 == i && inChannel && !addressee.IsNULLOrEmpty() )
            line = addressee + ": " + line;
        m_irc.PrivMsg( replyTarget, line );
    }
    if ( lines.size() < totalLines )
    {
        m_irc.PrivMsg( replyTarget, "(cut off after " + CORE::UInt32ToString( (UInt32) lines.size() ) + " of " + CORE::UInt32ToString( (UInt32) totalLines ) +
                       " lines" + ( inChannel ? CORE::CString( "; ask me in a private message for long answers)" ) : CORE::CString( ")" ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CIrcBackend::SendTyping( const CORE::CString& replyTarget, bool active )
{GUCEF_TRACE;

    // the typing indicator of IRCv3 (+typing client tag), which many clients show
    if ( m_irc.IsRegistered() && m_irc.HasCapability( "message-tags" ) )
        m_irc.SendRaw( "@+typing=" + CORE::CString( active ? "active" : "done" ) + " TAGMSG " + replyTarget );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
