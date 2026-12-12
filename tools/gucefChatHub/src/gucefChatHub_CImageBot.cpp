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

#include <set>
#include <string>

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

#ifndef GUCEF_CORE_CJSONLOGGINGFORMATTER_H
#include "gucefCORE_CJsonLoggingFormatter.h"
#define GUCEF_CORE_CJSONLOGGINGFORMATTER_H
#endif /* GUCEF_CORE_CJSONLOGGINGFORMATTER_H ? */

#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_CImageBot.h"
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

static const UInt32 TimerIntervalInMs = 200;
/** clients drop a typing indicator that is not repeated within a few seconds */
static const UInt32 TypingRepeatInTicks = 3 * ( 1000 / TimerIntervalInMs );
/** the largest seed image_generate takes */
static const Int64 MaxSeed = 2147483646;
/** the longest failure reason of the tool that is shown */
static const UInt32 MaxShownReasonLength = 160;

const char* CImageBot::ToolName = "image_generate";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

std::string
LowerAscii( const std::string& text )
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

/**
 *  Whether text starts with the keyword as a word of its own: followed by nothing, a space, ':' or ','.
 *  @param rest  what follows, trimmed
 */
bool
StartsWithKeyword( const std::string& text, const std::string& lowerText, const char* keyword, std::string& rest )
{
    const std::string word( keyword );
    if ( 0 != lowerText.compare( 0, word.size(), word ) )
        return false;
    if ( lowerText.size() > word.size() )
    {
        const char next = lowerText[ word.size() ];
        if ( ' ' != next && '\t' != next && ':' != next && ',' != next )
            return false;
    }
    std::string after = text.substr( word.size() );
    while ( !after.empty() && ( ':' == after[ 0 ] || ',' == after[ 0 ] ) )
        after.erase( 0, 1 );
    rest = TrimWhitespace( after );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The cancel token of the bot as the cancel query of a tool call */
class CStopQuery : public WEB::CIHttpClientCancelQuery
{
    public:

    explicit CStopQuery( const SPEECH::TSpeechCancelTokenPtr& token ) : m_token( token ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return SPEECH::IsSpeechCancelled( m_token ); }

    private:

    SPEECH::TSpeechCancelTokenPtr m_token;
};

/*-------------------------------------------------------------------------*/

/** The reason of a failure as people may see it: one short line without addresses; empty when it is not that */
CORE::CString
ShownReason( const CORE::CString& result )
{
    const std::string text = TrimWhitespace( result.STL_String() );
    if ( text.empty() || text.size() > MaxShownReasonLength || std::string::npos != text.find( "://" ) ||
         std::string::npos != text.find( '\n' ) || std::string::npos != text.find( '\r' ) )
        return CORE::CString::Empty;
    return CORE::CString( text );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

SImagePrompt
ResolveImagePrompt( const CORE::CString& text       ,
                    const CORE::CString& lastPrompt ,
                    Int64 lastSeed                  ,
                    Int64 newSeed                   ,
                    UInt32 maxPromptLength          )
{GUCEF_TRACE;

    SImagePrompt result;
    const std::string trimmed = TrimWhitespace( text.STL_String() );
    if ( trimmed.empty() )
    {
        result.kind = IMAGEPROMPT_EMPTY;
        return result;
    }
    const std::string lower = LowerAscii( trimmed );
    const bool hasEarlier = !lastPrompt.IsNULLOrEmpty() && lastSeed >= 0;
    std::string rest;
    if ( StartsWithKeyword( trimmed, lower, "again", rest ) || StartsWithKeyword( trimmed, lower, "variation", rest ) )
    {
        if ( !hasEarlier )
        {
            result.kind = IMAGEPROMPT_NO_EARLIER;
            return result;
        }
        result.kind = IMAGEPROMPT_SAME_SEED;
        result.prompt = rest.empty() ? lastPrompt : CORE::CString( rest );
        result.seed = lastSeed;
    }
    else
    if ( 0 == lower.compare( 0, 7, "change:" ) )
    {
        rest = TrimWhitespace( trimmed.substr( 7 ) );
        if ( !hasEarlier )
        {
            result.kind = IMAGEPROMPT_NO_EARLIER;
            return result;
        }
        if ( rest.empty() )
        {
            result.kind = IMAGEPROMPT_EMPTY;
            return result;
        }
        result.kind = IMAGEPROMPT_CHANGE;
        result.prompt = lastPrompt + ", " + CORE::CString( rest );
        result.seed = lastSeed;
    }
    else
    {
        result.kind = IMAGEPROMPT_NEW;
        result.prompt = CORE::CString( trimmed );
        result.seed = newSeed;
    }
    if ( result.prompt.Length() > maxPromptLength )
    {
        result.kind = IMAGEPROMPT_TOO_LONG;
        result.prompt = CORE::CString::Empty;
        result.seed = -1;
    }
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CImageBot::CImageBot( const SBotSettings& settings          ,
                      IChatBackend* backend                 ,
                      const CORE::CString& threadPoolName   )
    : CORE::CObserver()
    , IChatBackendSink()
    , m_settings( settings )
    , m_backend( backend )
    , m_wipe( GUCEF_NULL )
    , m_threadPoolName( threadPoolName )
    , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), TimerIntervalInMs )
    , m_stopping( SPEECH::MakeSpeechCancelToken() )
    , m_started( false )
    , m_ticks( 0 )
    , m_seedState( MT::PrecisionTickCount() ^ (UInt64) (size_t) this )
    , m_conversations()
    , m_nextRequestId( 1 )
    , m_requests()
    , m_running( 0 )
    , m_lock()
{GUCEF_TRACE;

    m_backend->SetSink( this );
    SubscribeTo( &m_timer );
}

/*-------------------------------------------------------------------------*/

CImageBot::~CImageBot()
{GUCEF_TRACE;

    // calls that still run use this object: it is not freed under them
    Stop( 0 );
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_backend;
    m_backend = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const SBotSettings&
CImageBot::GetSettings( void ) const
{
    return m_settings;
}

/*-------------------------------------------------------------------------*/

void
CImageBot::SetWipeService( CWipeService* wipe )
{GUCEF_TRACE;

    m_wipe = wipe;
}

/*-------------------------------------------------------------------------*/

IChatBackend*
CImageBot::GetBackend( void ) const
{
    return m_backend;
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::RemembersPrompt( const CORE::CString& conversationKey ) const
{
    TConversationMap::const_iterator c = m_conversations.find( conversationKey );
    return c != m_conversations.end() && !(*c).second.lastPrompt.IsNULLOrEmpty();
}

/*-------------------------------------------------------------------------*/

void
CImageBot::ForgetAccount( const SWipeSubject& subject, std::map< CORE::CString, UInt32 >& removedTurns, SWipeReport& report )
{GUCEF_TRACE;

    (void) report;
    const std::string account = LowerAscii( subject.accountId.STL_String() );
    std::set< UInt32 > dropped;
    {
        MT::CScopeMutex lock( m_lock );
        for ( TRequestMap::iterator r = m_requests.begin(); r != m_requests.end(); )
        {
            // what waits goes; the picture that is made now is still shown, except at the end of volatile mode: after
            // that end it would reach the server and the index on disk
            const bool started = !(*r).second.cancel.IsNULL();
            if ( started && subject.volatileEnd && LowerAscii( (*r).second.account.STL_String() ) == account )
                (*r).second.silenced = true;
            if ( !started && LowerAscii( (*r).second.account.STL_String() ) == account )
            {
                dropped.insert( (*r).first );
                m_requests.erase( r++ );
            }
            else
            {
                ++r;
            }
        }
    }
    for ( TConversationMap::iterator c = m_conversations.begin(); c != m_conversations.end(); ++c )
    {
        SConversation& conversation = (*c).second;
        UInt32 removed = 0;
        for ( std::deque< UInt32 >::iterator w = conversation.waiting.begin(); w != conversation.waiting.end(); )
        {
            if ( dropped.end() != dropped.find( *w ) )
            {
                w = conversation.waiting.erase( w );
                ++removed;
            }
            else
            {
                ++w;
            }
        }
        if ( ( (*c).first == subject.privateKey || LowerAscii( conversation.lastAccount.STL_String() ) == account ) && !conversation.lastPrompt.IsNULLOrEmpty() )
        {
            conversation.lastPrompt = CORE::CString::Empty;
            conversation.lastSeed = -1;
            conversation.lastAccount = CORE::CString::Empty;
            ++removed;
        }
        if ( removed > 0 )
            removedTurns[ CWipeService::SessionKeyOf( m_settings.nick, (*c).first ) ] += removed;
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CImageBot::GetClassTypeName( void ) const
{
    static const CORE::CString classTypeName = "GUCEFChatHub::CImageBot";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::CanUseToolSource( const SBotToolSource& source, CORE::CString& reason )
{GUCEF_TRACE;

    if ( source.provider.IsNULL() )
        reason = "it has no tools";
    else
    if ( source.privateResults )
        reason = "it has privateResults, and the bot posts the pictures in the chat";
    else
    if ( source.needsVoice )
        reason = "it needs a verified voice, and the bot reads typed text only";
    else
    if ( !source.specialist.IsNULLOrEmpty() )
        reason = "it has a specialist, which needs a language model";
    else
    if ( !source.provider->MayShowAttachments() )
        reason = "its pictures may not be shown";
    else
        return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::Start( void )
{GUCEF_TRACE;

    m_started = true;
    {
        MT::CScopeMutex lock( m_lock );
        m_stopping = SPEECH::MakeSpeechCancelToken();
    }
    m_timer.SetEnabled( true );
    return m_backend->Connect();
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::Stop( UInt32 waitInMs )
{GUCEF_TRACE;

    if ( m_started )
    {
        m_started = false;
        m_timer.SetEnabled( false );
        m_stopping->Cancel();
        m_backend->Disconnect( "Going offline" );
    }

    UInt32 waitedInMs = 0;
    while ( HasRunningRequests() )
    {
        if ( 0 != waitInMs && waitedInMs >= waitInMs )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " stopped while pictures are still made" );
            return false;
        }
        MT::ThreadDelay( 100 );
        waitedInMs += 100;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::HasRunningRequests( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return 0 != m_running;
}

/*-------------------------------------------------------------------------*/

void
CImageBot::OnNotify( CORE::CNotifier* notifier    ,
                     const CORE::CEvent& eventId  ,
                     CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == &m_timer && CORE::CTimer::TimerUpdateEvent == eventId )
        OnTimer();
}

/*-------------------------------------------------------------------------*/

void
CImageBot::OnChatConnected( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Image bot " + m_settings.nick + " is online on " + m_backend->GetSystemName() );
}

/*-------------------------------------------------------------------------*/

void
CImageBot::OnChatDisconnected( void )
{GUCEF_TRACE;

    // what waits is made and posted once connected again
}

/*-------------------------------------------------------------------------*/

void
CImageBot::OnChatCall( const SChatCall& call )
{GUCEF_TRACE;

    m_backend->EndCall( call, false, "user_busy" );
    Reply( call.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, "I make pictures and do not take calls: write what the picture should show.", call.accountId );
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::IsOwnMessage( const SChatMessage& message ) const
{GUCEF_TRACE;

    const std::string nick = LowerAscii( m_settings.nick.STL_String() );
    CORE::CString unscoped;
    if ( !UnscopedAccountId( m_settings.accountScope, message.accountId, unscoped ) )
        return false;
    const std::string account = LowerAscii( unscoped.STL_String() );
    return account == nick || 0 == account.compare( 0, nick.size() + 2, "@" + nick + ":" );
}

/*-------------------------------------------------------------------------*/

AGENTIC::CIAgentToolProviderPtr
CImageBot::ProviderFor( const SChatMessage& message ) const
{GUCEF_TRACE;

    if ( !message.accountVerified || message.accountId.IsNULLOrEmpty() )
        return AGENTIC::CIAgentToolProviderPtr();
    const std::string account = LowerAscii( message.accountId.STL_String() );
    for ( size_t i=0; i<m_settings.toolSources.size(); ++i )
    {
        const SBotToolSource& source = m_settings.toolSources[ i ];
        CORE::CString reason;
        if ( !CanUseToolSource( source, reason ) )
            continue;
        if ( CHATSCOPE_PRIVATE != message.scope && !source.inRooms )
            continue;
        for ( size_t u=0; u<source.users.size(); ++u )
        {
            if ( AccountMatches( source.users[ u ], message.accountId ) )
                return source.provider;
        }
    }
    return AGENTIC::CIAgentToolProviderPtr();
}

/*-------------------------------------------------------------------------*/

Int64
CImageBot::NewSeed( void )
{GUCEF_TRACE;

    // a 64 bit linear congruential step, the high bits as the seed
    m_seedState = m_seedState * 6364136223846793005ULL + 1442695040888963407ULL;
    return (Int64) ( ( m_seedState >> 33 ) % (UInt64) ( MaxSeed + 1 ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CImageBot::Usage( void ) const
{GUCEF_TRACE;

    return "Write what the picture should show, in English and in detail. Then \"again\" or \"variation\" (with an "
           "optional new description) makes one with the same seed, and \"change: TEXT\" adds TEXT to the previous "
           "description with the same seed.";
}

/*-------------------------------------------------------------------------*/

void
CImageBot::OnChatMessage( const SChatMessage& message )
{GUCEF_TRACE;

    if ( !m_started || IsOwnMessage( message ) )
        return;
    // in a room only what is addressed to the bot is for it; the rest of the room is not even looked at
    if ( CHATSCOPE_PRIVATE != message.scope && !message.addressed )
        return;
    if ( GUCEF_NULL != m_wipe )
    {
        // the address of the bot is not part of the command
        SChatMessage command( message );
        CORE::CString rest;
        if ( IsAddressedTo( CORE::CString( TrimWhitespace( message.text.STL_String() ) ), m_settings.nick, rest ) )
            command.text = rest;
        if ( m_wipe->HandleMessage( command, *m_backend ) )
            return;
    }
    AGENTIC::CIAgentToolProviderPtr provider = ProviderFor( message );
    if ( provider.IsNULL() )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Image bot " + m_settings.nick + " ignores a message of " + message.accountId +
                          ": no tool source of the bot is for that account here" );
        return;
    }

    CORE::CString text = CORE::CString( TrimWhitespace( message.text.STL_String() ) );
    CORE::CString rest;
    if ( IsAddressedTo( text, m_settings.nick, rest ) )
        text = CORE::CString( TrimWhitespace( rest.STL_String() ) );
    if ( message.hasAudio && text.IsNULLOrEmpty() )
    {
        Reply( message, "I read typed descriptions only. " + Usage() );
        return;
    }
    if ( "!help" == LowerAscii( text.STL_String() ) )
    {
        Reply( message, Usage() + ( GUCEF_NULL != m_wipe ? CORE::CString( " In a private chat, !wipe wipes all your data here at once (and !wipe voiceprint your voiceprint)." ) : CORE::CString::Empty ) );
        return;
    }

    SConversation& conversation = m_conversations[ message.conversationKey ];
    const SImagePrompt request = ResolveImagePrompt( text, conversation.lastPrompt, conversation.lastSeed, NewSeed(), m_settings.maxPromptLength );
    switch ( request.kind )
    {
        case IMAGEPROMPT_EMPTY:
            Reply( message, Usage() );
            return;
        case IMAGEPROMPT_NO_EARLIER:
            Reply( message, "There is no earlier picture here to follow up on: write what the picture should show." );
            return;
        case IMAGEPROMPT_TOO_LONG:
            Reply( message, "That description is too long: at most " + CORE::UInt32ToString( m_settings.maxPromptLength ) + " characters." );
            return;
        default:
            break;
    }
    if ( 0 != conversation.running && conversation.waiting.size() >= m_settings.maxWaiting )
    {
        Reply( message, "I am busy with other pictures: try again in a few minutes." );
        return;
    }

    conversation.lastPrompt = request.prompt;
    conversation.lastSeed = request.seed;
    conversation.lastAccount = message.accountId;
    UInt32 id = 0;
    {
        MT::CScopeMutex lock( m_lock );
        id = m_nextRequestId++;
        SRequest& entry = m_requests[ id ];
        entry.id = id;
        entry.conversationKey = message.conversationKey;
        entry.replyTarget = message.replyTarget;
        entry.replyNick = CHATSCOPE_PRIVATE == message.scope ? CORE::CString::Empty : message.senderName;
        entry.account = message.accountId;
        entry.scope = message.scope;
        entry.prompt = request.prompt;
        entry.seed = request.seed;
        entry.provider = provider;
    }
    if ( 0 == conversation.running )
    {
        StartRequest( conversation, id );
    }
    else
    {
        conversation.waiting.push_back( id );
        Reply( message, "Queued: " + CORE::UInt32ToString( (UInt32) conversation.waiting.size() ) + " picture(s) before this one." );
    }
}

/*-------------------------------------------------------------------------*/

void
CImageBot::StartRequest( SConversation& conversation, UInt32 id )
{GUCEF_TRACE;

    CORE::CString replyTarget;
    {
        MT::CScopeMutex lock( m_lock );
        TRequestMap::iterator i = m_requests.find( id );
        if ( i == m_requests.end() )
            return;
        (*i).second.cancel = m_stopping;
        replyTarget = (*i).second.replyTarget;
        ++m_running;
    }
    conversation.running = id;
    m_backend->SendTyping( replyTarget, true );
    CORE::CASync async( m_threadPoolName );
    async.QueueMemberCallback( this, &CImageBot::RunRequest, id );
    async.Submit();
}

/*-------------------------------------------------------------------------*/

bool
CImageBot::RunRequest( UInt32 id )
{GUCEF_TRACE;

    AGENTIC::CIAgentToolProviderPtr provider;
    AGENTIC::CToolCall call;
    SPEECH::TSpeechCancelTokenPtr cancel;
    {
        MT::CScopeMutex lock( m_lock );
        TRequestMap::iterator i = m_requests.find( id );
        if ( i == m_requests.end() )
        {
            --m_running;
            return false;
        }
        provider = (*i).second.provider;
        cancel = (*i).second.cancel;
        call.id = "image-" + CORE::UInt32ToString( id );
        call.name = ToolName;
        call.arguments = "{\"prompt\":\"" + CORE::CJsonLoggingFormatter::EscapeJson( (*i).second.prompt ) + "\",\"seed\":" +
                         CORE::Int64ToString( (*i).second.seed ) + "}";
    }

    CStopQuery stopping( cancel );
    CORE::CString result;
    UInt32 inputTokens = 0;
    UInt32 outputTokens = 0;
    AGENTIC::TAgentAttachmentVector pictures;
    const bool worked = !stopping.IsCancelRequested() && provider->CallToolWithAttachments( call, &stopping, result, inputTokens, outputTokens, pictures );
    // what was asked stays out of the log
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Image bot " + m_settings.nick + ": " + ( worked ? CORE::CString( "made " ) +
                      CORE::UInt32ToString( (UInt32) pictures.size() ) + " picture(s)" : "the picture failed: " + result ) );

    MT::CScopeMutex lock( m_lock );
    TRequestMap::iterator i = m_requests.find( id );
    if ( i != m_requests.end() )
    {
        (*i).second.result = result;
        (*i).second.pictures.swap( pictures );
        (*i).second.worked = worked;
        (*i).second.done = true;
    }
    --m_running;
    return worked;
}

/*-------------------------------------------------------------------------*/

void
CImageBot::OnTimer( void )
{GUCEF_TRACE;

    m_backend->Pulse();
    if ( GUCEF_NULL != m_wipe )
        m_wipe->Pulse();

    std::vector< SRequest > finished;
    std::vector< CORE::CString > typingTargets;
    {
        MT::CScopeMutex lock( m_lock );
        ++m_ticks;
        const bool repeatTyping = 0 == m_ticks % TypingRepeatInTicks;
        const bool ready = m_backend->IsReady();
        TRequestMap::iterator i = m_requests.begin();
        while ( i != m_requests.end() )
        {
            if ( (*i).second.done && ready )
            {
                finished.push_back( (*i).second );
                m_requests.erase( i++ );
                continue;
            }
            if ( repeatTyping && !(*i).second.done && !(*i).second.cancel.IsNULL() )
                typingTargets.push_back( (*i).second.replyTarget );
            ++i;
        }
    }
    for ( size_t i=0; i<typingTargets.size(); ++i )
        m_backend->SendTyping( typingTargets[ i ], true );
    for ( size_t i=0; i<finished.size(); ++i )
        FinishRequest( finished[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CImageBot::FinishRequest( const SRequest& request )
{GUCEF_TRACE;

    m_backend->SendTyping( request.replyTarget, false );
    if ( request.silenced )
    {
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Image bot " + m_settings.nick + ": a picture is not posted: the volatile mode of the account ended while it was made" );
    }
    else
    if ( request.worked && !request.pictures.empty() )
    {
        bool shown = true;
        const CORE::CString description = request.prompt.Length() > 200 ? request.prompt.SubstrToIndex( 200, true ) : request.prompt;
        for ( size_t i=0; i<request.pictures.size(); ++i )
            shown = m_backend->SendImage( request.replyTarget, request.pictures[ i ].mimeType, request.pictures[ i ].data, description, request.account ) && shown;
        if ( shown )
            Reply( request.replyTarget, request.scope, request.replyNick, "Seed " + CORE::Int64ToString( request.seed ) +
                   " (\"again\", \"variation ...\" or \"change: ...\" for one like it)", request.account );
        else
            Reply( request.replyTarget, request.scope, request.replyNick, "The picture is made, but " + m_backend->GetSystemName() + " cannot show it here.", request.account );
    }
    else
    {
        const CORE::CString reason = request.worked ? CORE::CString( "the tool returned no picture" ) : ShownReason( request.result );
        Reply( request.replyTarget, request.scope, request.replyNick, "The picture could not be made" +
               ( reason.IsNULLOrEmpty() ? CORE::CString( "." ) : ": " + reason ), request.account );
    }

    // the next picture of the conversation
    TConversationMap::iterator c = m_conversations.find( request.conversationKey );
    if ( c == m_conversations.end() )
        return;
    SConversation& conversation = (*c).second;
    if ( conversation.running == request.id )
        conversation.running = 0;
    while ( 0 == conversation.running && !conversation.waiting.empty() )
    {
        const UInt32 next = conversation.waiting.front();
        conversation.waiting.pop_front();
        StartRequest( conversation, next );
    }
}

/*-------------------------------------------------------------------------*/

void
CImageBot::Reply( const SChatMessage& to, const CORE::CString& text )
{GUCEF_TRACE;

    Reply( to.replyTarget, to.scope, CHATSCOPE_PRIVATE == to.scope ? CORE::CString::Empty : to.senderName, text, to.accountId );
}

/*-------------------------------------------------------------------------*/

void
CImageBot::Reply( const CORE::CString& target, EChatScope scope, const CORE::CString& nick, const CORE::CString& text, const CORE::CString& account )
{GUCEF_TRACE;

    if ( m_backend->IsReady() )
        m_backend->SendReply( target, scope, nick, text, account );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
