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

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#include "gucefChatHub_TextUtils.h"
#include "gucefChatHub_LlmBot.h"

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
static const UInt32 TicksPerSecond = 1000 / TimerIntervalInMs;
/** clients drop a typing indicator that is not repeated within a few seconds */
static const UInt32 TypingRepeatInTicks = 3 * TicksPerSecond;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

SBotSettings::SBotSettings( void )
    : nick()
    , password()
    , displayName()
    , room()
    , channels()
    , systemPrompt()
    , llm()
    , dailyTokensPerAccount( 0 )
    , maxHistoryTurns( 20 )
    , maxChannelReplyLines( 15 )
    , maxPrivateReplyLines( 60 )
    , hearVoice( true )
{
}

/*-------------------------------------------------------------------------*/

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

CLlmBot::CLlmBot( const SBotSettings& settings                ,
                  IChatBackend* backend                       ,
                  const SSttSettings& stt                     ,
                  const CORE::CString& threadPoolName         )
    : CORE::CObserver()
    , IChatBackendSink()
    , m_settings( settings )
    , m_backend( backend )
    , m_calls( GUCEF_NULL )
    , m_activeCalls()
    , m_overCalls()
    , m_stt( stt )
    , m_threadPoolName( threadPoolName )
    , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), TimerIntervalInMs )
    , m_started( false )
    , m_conversations()
    , m_usage()
    , m_usageDay()
    , m_reportedModel()
    , m_ticks( 0 )
    , m_nextJobId( 1 )
    , m_jobs()
    , m_jobsRunning( 0 )
    , m_jobLock()
{GUCEF_TRACE;

    m_backend->SetSink( this );
    SubscribeTo( &m_timer );
}

/*-------------------------------------------------------------------------*/

CLlmBot::~CLlmBot()
{GUCEF_TRACE;

    Stop( 0 );
    UnsubscribeAllFromObserver();
    GUCEF_DELETE m_backend;
    m_backend = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const SBotSettings&
CLlmBot::GetSettings( void ) const
{
    return m_settings;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLlmBot::GetClassTypeName( void ) const
{
    static const CORE::CString classTypeName = "GUCEFChatHub::CLlmBot";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

bool
CLlmBot::Start( void )
{GUCEF_TRACE;

    m_started = true;
    m_timer.SetEnabled( true );
    return m_backend->Connect();
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::Stop( UInt32 waitInMs )
{GUCEF_TRACE;

    if ( !m_started )
        return;
    m_started = false;
    m_timer.SetEnabled( false );
    CloseAllCalls();
    m_backend->Disconnect( "Going offline" );

    // requests that run hold a pointer to this bot
    UInt32 waitedInMs = 0;
    while ( true )
    {
        {
            MT::CScopeMutex lock( m_jobLock );
            if ( 0 == m_jobsRunning )
                break;
        }
        if ( waitedInMs >= waitInMs && 0 != waitInMs )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " stops while requests still run" );
            break;
        }
        MT::ThreadDelay( 100 );
        waitedInMs += 100;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLlmBot::DefaultSystemPrompt( const SBotSettings& settings, const CORE::CString& chatSystemName )
{GUCEF_TRACE;

    CORE::CString prompt = "You are " + settings.nick + ", a chat bot in the private " + chatSystemName + " chat of one family";
    if ( !settings.displayName.IsNULLOrEmpty() )
        prompt += "; you are " + settings.displayName;
    prompt += ".\n"
              "- Write plain text: " + chatSystemName + " shows no Markdown, so no headings, tables, bold or code fences. Simple lists with "
              "dashes are fine.\n"
              "- Keep answers short, a few sentences, unless someone asks for more or the question needs it.\n"
              "- Children use this chat too: keep everything suitable for all ages.\n"
              "- If you are not sure of a fact, say so.";
    return prompt;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLlmBot::SystemPromptFor( const SChatMessage& message ) const
{GUCEF_TRACE;

    CORE::CString prompt = m_settings.systemPrompt.IsNULLOrEmpty() ? DefaultSystemPrompt( m_settings, m_backend->GetSystemName() ) : m_settings.systemPrompt;
    if ( CHATSCOPE_PRIVATE == message.scope )
    {
        prompt += "\n\nThis is a private chat with " + message.accountId + ".";
    }
    else
    {
        prompt += "\n\nThis is the room " + message.roomName + ". Every message starts with the name of the person who "
                  "wrote it, followed by a colon. Your answer is shown with the name of the person you answer in front of it, "
                  "so do not start with a name yourself.";
    }
    return prompt;
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnNotify( CORE::CNotifier* notifier    ,
                   const CORE::CEvent& eventId  ,
                   CORE::CICloneable* eventData )
{GUCEF_TRACE;

    if ( notifier == &m_timer && CORE::CTimer::TimerUpdateEvent == eventId )
        OnTimer();
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnChatConnected( void )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " is online on " + m_backend->GetSystemName() );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnChatDisconnected( void )
{GUCEF_TRACE;

    // conversations that waited for an answer can ask again once connected
    TConversationMap::iterator i = m_conversations.begin();
    while ( i != m_conversations.end() )
    {
        (*i).second.pending.clear();
        ++i;
    }
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnTimer( void )
{GUCEF_TRACE;

    m_backend->Pulse();

    // calls that ended while the endpoint was running them are closed here
    std::vector< CORE::CString > over;
    over.swap( m_overCalls );
    for ( size_t i=0; i<over.size(); ++i )
        CloseCall( over[ i ], true, "user_hangup" );

    // the answers of the model, sent from this thread
    std::vector< SJob > finished;
    std::vector< CORE::CString > typingTargets;
    {
        MT::CScopeMutex lock( m_jobLock );
        ++m_ticks;
        if ( 0 == m_ticks % TypingRepeatInTicks )
        {
            TJobMap::iterator t = m_jobs.begin();
            while ( t != m_jobs.end() )
            {
                if ( !(*t).second.done )
                    typingTargets.push_back( (*t).second.replyTarget );
                ++t;
            }
        }
        TJobMap::iterator i = m_jobs.begin();
        while ( i != m_jobs.end() )
        {
            if ( (*i).second.done )
            {
                finished.push_back( (*i).second );
                m_jobs.erase( i++ );
            }
            else
            {
                ++i;
            }
        }
    }
    for ( size_t i=0; i<typingTargets.size(); ++i )
        m_backend->SendTyping( typingTargets[ i ], true );
    for ( size_t i=0; i<finished.size(); ++i )
        FinishJob( finished[ i ] );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnChatMessage( const SChatMessage& message )
{GUCEF_TRACE;

    if ( HandleCommand( message ) )
        return;

    if ( message.hasAudio )
    {
        if ( !m_settings.hearVoice || !m_stt.IsEnabled() )
        {
            // in a shared room a recording is not for the bot unless it is addressed, and then the answer tells why it is not heard
            Reply( message, "Sorry, I can't listen to voice messages yet. Type your message and I will answer." );
            return;
        }
        Ask( message );
        return;
    }

    if ( message.text.IsNULLOrEmpty() )
    {
        Reply( message, "Yes? Ask me anything. !help tells what else I can do." );
        return;
    }
    Ask( message );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::SetCallEndpoint( WEB::CWebRtcEndpoint* endpoint )
{GUCEF_TRACE;

    m_calls = endpoint;
}

/*-------------------------------------------------------------------------*/

bool
CLlmBot::CanTakeCalls( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_calls && m_calls->IsOpen() && m_backend->SupportsCalls() && m_settings.hearVoice && m_stt.IsEnabled();
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnChatCall( const SChatCall& call )
{GUCEF_TRACE;

    static const UInt32 MaxCallsPerBot = 2;
    if ( !CanTakeCalls() )
    {
        m_backend->EndCall( call, false, "user_busy" );
        Reply( call.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, "Sorry, I can't take calls. Type or send me a voice message and I will answer." );
        return;
    }
    if ( m_activeCalls.size() >= MaxCallsPerBot || m_activeCalls.find( call.callId ) != m_activeCalls.end() )
    {
        m_backend->EndCall( call, false, "user_busy" );
        return;
    }

    CBotCall* botCall = GUCEF_NEW CBotCall( call, this );
    CORE::CString error;
    CORE::CString answer;
    UInt32 sessionId = 0;
    if ( botCall->Initialize( error ) )
        sessionId = m_calls->AcceptOffer( call.offerSdp, botCall, answer, error );
    if ( 0 == sessionId )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " cannot take a call: " + error );
        GUCEF_DELETE botCall;
        m_backend->EndCall( call, false, "user_busy" );
        Reply( call.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, "Sorry, I could not take that call: " + error + "." );
        return;
    }
    botCall->SetSessionId( sessionId );
    m_activeCalls[ call.callId ] = botCall;
    m_backend->AnswerCall( call, answer );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnChatCallEnded( const CORE::CString& callId )
{GUCEF_TRACE;

    CloseCall( callId, false, CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::CloseCall( const CORE::CString& callId, bool tellTheOtherSide, const CORE::CString& reason )
{GUCEF_TRACE;

    TCallMap::iterator i = m_activeCalls.find( callId );
    if ( i == m_activeCalls.end() )
        return;
    CBotCall* botCall = (*i).second;
    m_activeCalls.erase( i );
    if ( GUCEF_NULL != m_calls )
        m_calls->CloseSession( botCall->GetSessionId() );
    if ( tellTheOtherSide )
        m_backend->EndCall( botCall->GetCall(), true, reason );
    GUCEF_DELETE botCall;
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::CloseAllCalls( void )
{GUCEF_TRACE;

    while ( !m_activeCalls.empty() )
        CloseCall( (*m_activeCalls.begin()).first, true, "user_hangup" );
    m_overCalls.clear();
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnCallConnected( const SChatCall& call )
{GUCEF_TRACE;

    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " is in a call with " + call.accountId );
    Reply( call.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, "I'm listening. Say something, and I will answer here in the chat." );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnCallOver( const SChatCall& call, bool wasConnected, const CORE::CString& detail )
{GUCEF_TRACE;

    // called from inside the endpoint: the call is closed from the timer
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ( wasConnected ? " ended a call: " : " could not set up a call: " ) + detail );
    if ( !wasConnected )
        Reply( call.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, "Sorry, the call did not connect: " + detail + "." );
    m_overCalls.push_back( call.callId );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnCallSpeech( const SChatCall& call, const CORE::CDynamicBuffer& wavFile, UInt32 durationInMs )
{GUCEF_TRACE;

    SChatMessage message;
    message.scope = CHATSCOPE_PRIVATE;
    message.senderName = call.senderName;
    message.accountId = call.accountId;
    message.conversationKey = call.conversationKey;
    message.replyTarget = call.replyTarget;
    message.hasAudio = true;
    message.audio.hasBytes = true;
    message.audio.bytes = wavFile;
    message.audio.quietWhenSilent = true;
    message.audio.durationInMs = durationInMs;
    message.audio.sizeInBytes = wavFile.GetDataSize();
    message.audio.mimeType = "audio/wav";
    message.audio.fileName = "speech.wav";
    Ask( message );
}

/*-------------------------------------------------------------------------*/

bool
CLlmBot::HandleCommand( const SChatMessage& message )
{GUCEF_TRACE;

    if ( message.hasAudio )
        return false;
    const CORE::CString name = LowerCase( CORE::CString( TrimWhitespace( message.text.STL_String() ) ) );
    if ( "!help" == name )
    {
        CORE::CString help = "I am " + m_settings.displayName + ". ";
        if ( !m_settings.room.IsNULLOrEmpty() )
            help += "In " + m_backend->GetRoomLabel( m_settings.room ) + " and in a private message I answer everything";
        else
            help += "In a private message I answer everything";
        if ( !m_settings.channels.empty() )
            help += "; in the other rooms only what starts with \"" + m_settings.nick + ":\"";
        help += ". !reset makes me forget this conversation, !model tells which model I am, !usage how much you used today.";
        if ( m_settings.hearVoice && m_stt.IsEnabled() )
            help += " You can also send me a voice message.";
        Reply( message, help );
        return true;
    }
    if ( "!reset" == name )
    {
        SConversation& conversation = m_conversations[ message.conversationKey ];
        conversation.history.clear();
        conversation.pending.clear();
        Reply( message, "Done: I forgot this conversation." );
        return true;
    }
    if ( "!model" == name )
    {
        CORE::CString model = m_settings.llm.model;
        if ( !m_reportedModel.IsNULLOrEmpty() )
            model = m_reportedModel;
        if ( model.IsNULLOrEmpty() )
            model = "the model the server runs; ask me something first, then I know its name";
        Reply( message, m_settings.displayName + ": " + model + " (" + m_settings.llm.vendor + ")" );
        return true;
    }
    if ( "!usage" == name )
    {
        CORE::CString text = "You used " + CORE::UInt64ToString( UsageToday( message.accountId ) ) + " tokens of " + m_settings.nick + " today (UTC)";
        if ( m_settings.dailyTokensPerAccount > 0 )
            text += ", of " + CORE::UInt32ToString( m_settings.dailyTokensPerAccount ) + " per day";
        Reply( message, text + "." );
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

UInt64
CLlmBot::UsageToday( const CORE::CString& account )
{GUCEF_TRACE;

    const CORE::CString today( CORE::CDateTime::NowUTCDateTime().ToIso8601DateTimeString( false, false ).STL_String().substr( 0, 8 ) );
    if ( today != m_usageDay )
    {
        m_usage.clear();
        m_usageDay = today;
    }
    TUsageMap::const_iterator i = m_usage.find( account );
    return i != m_usage.end() ? (*i).second : 0;
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::Ask( const SChatMessage& message )
{GUCEF_TRACE;

    if ( m_settings.dailyTokensPerAccount > 0 && UsageToday( message.accountId ) >= m_settings.dailyTokensPerAccount )
    {
        Reply( message, "You reached your limit of " + CORE::UInt32ToString( m_settings.dailyTokensPerAccount ) +
               " tokens for " + m_settings.nick + " today. It starts again at midnight (UTC); the other bots still answer." );
        return;
    }

    SConversation& conversation = m_conversations[ message.conversationKey ];
    conversation.roomName = message.roomName;
    const CORE::CString prefix = CHATSCOPE_PRIVATE == message.scope ? CORE::CString::Empty : message.senderName + ": ";
    SChatTurn turn;
    turn.role = "user";
    turn.content = prefix + message.text;
    if ( conversation.busy )
    {
        if ( message.hasAudio )
        {
            Reply( message, "I am still busy with the previous message. Send the recording again in a moment." );
            return;
        }
        conversation.pending.push_back( turn );
        conversation.pendingNick = message.senderName;
        conversation.pendingAccount = message.accountId;
        return;
    }
    conversation.history.push_back( turn );
    StartJob( message.conversationKey, conversation, message );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::TrimHistory( TChatTurnVector& history ) const
{
    while ( history.size() > m_settings.maxHistoryTurns && !history.empty() )
        history.erase( history.begin() );
    // a conversation starts with a message of a person
    while ( !history.empty() && "user" != history.front().role )
        history.erase( history.begin() );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::StartJob( const CORE::CString& conversationKey ,
                   SConversation& conversation          ,
                   const SChatMessage& message          )
{GUCEF_TRACE;

    TrimHistory( conversation.history );
    conversation.busy = true;

    UInt32 jobId = 0;
    {
        MT::CScopeMutex lock( m_jobLock );
        jobId = m_nextJobId++;
        SJob& job = m_jobs[ jobId ];
        job.id = jobId;
        job.conversationKey = conversationKey;
        job.replyTarget = message.replyTarget;
        job.replyNick = CHATSCOPE_PRIVATE == message.scope ? CORE::CString::Empty : message.senderName;
        job.scope = message.scope;
        job.account = message.accountId;
        job.system = SystemPromptFor( message );
        job.turns = conversation.history;
        job.hasAudio = message.hasAudio;
        job.audio = message.audio;
        job.turnPrefix = CHATSCOPE_PRIVATE == message.scope ? CORE::CString::Empty : message.senderName + ": ";
        ++m_jobsRunning;
    }
    m_backend->SendTyping( message.replyTarget, true );
    // a chain of CASync runs once it is submitted
    CORE::CASync async( m_threadPoolName );
    async.QueueMemberCallback( this, &CLlmBot::RunJob, jobId );
    async.Submit();
}

/*-------------------------------------------------------------------------*/

bool
CLlmBot::RunJob( UInt32 jobId )
{GUCEF_TRACE;

    CORE::CString system;
    TChatTurnVector turns;
    bool hasAudio = false;
    SChatAudio audio;
    CORE::CString turnPrefix;
    {
        MT::CScopeMutex lock( m_jobLock );
        TJobMap::iterator i = m_jobs.find( jobId );
        if ( i == m_jobs.end() )
        {
            --m_jobsRunning;
            return false;
        }
        system = (*i).second.system;
        turns = (*i).second.turns;
        hasAudio = (*i).second.hasAudio;
        audio = (*i).second.audio;
        turnPrefix = (*i).second.turnPrefix;
    }

    SLlmResult result;
    CORE::CString transcript;
    bool heard = true;
    bool heardNothing = false;
    if ( hasAudio )
    {
        // what was said, as text, instead of the (empty) text of the message
        CORE::CDynamicBuffer bytes;
        SSttResult stt;
        heard = false;
        if ( audio.hasBytes )
            bytes = audio.bytes;
        if ( !audio.hasBytes && !m_backend->FetchAudio( audio, bytes, result.error ) )
        {
            result.error = "I could not get the recording: " + result.error;
        }
        else
        if ( !Transcribe( m_stt, bytes, audio.fileName, audio.mimeType, stt ) )
        {
            result.error = "I could not understand the recording: " + stt.error;
        }
        else
        if ( stt.text.IsNULLOrEmpty() )
        {
            result.error = "I could not hear anything in the recording";
            heardNothing = true;
        }
        else
        {
            heard = true;
            transcript = stt.text;
            if ( turns.empty() )
            {
                SChatTurn turn;
                turn.role = "user";
                turns.push_back( turn );
            }
            turns.back().content = turnPrefix + transcript;
        }
    }
    if ( heard )
        Chat( m_settings.llm, system, turns, result );

    MT::CScopeMutex lock( m_jobLock );
    TJobMap::iterator i = m_jobs.find( jobId );
    if ( i != m_jobs.end() )
    {
        (*i).second.result = result;
        (*i).second.transcript = transcript;
        (*i).second.heardNothing = heardNothing;
        (*i).second.done = true;
    }
    --m_jobsRunning;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::FinishJob( SJob& job )
{GUCEF_TRACE;

    m_backend->SendTyping( job.replyTarget, false );
    SConversation& conversation = m_conversations[ job.conversationKey ];
    conversation.busy = false;

    const UInt64 tokens = (UInt64) job.result.inputTokens + job.result.outputTokens;
    UsageToday( job.account );
    m_usage[ job.account ] += tokens;

    // what was heard is what the conversation remembers
    if ( job.hasAudio && !job.transcript.IsNULLOrEmpty() && !conversation.history.empty() && "user" == conversation.history.back().role )
        conversation.history.back().content = job.turnPrefix + job.transcript;

    if ( !job.result.answer.IsNULLOrEmpty() )
    {
        // what was asked and answered stays out of the log
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " answered " + job.account + " in " +
                          ( CHATSCOPE_PRIVATE != job.scope ? CORE::CString( "a room" ) : CORE::CString( "a private chat" ) ) +
                          ( job.hasAudio ? CORE::CString( ", having listened," ) : CORE::CString::Empty ) + " (" +
                          CORE::UInt64ToString( tokens ) + " tokens)" );
        if ( !job.result.model.IsNULLOrEmpty() )
            m_reportedModel = job.result.model;
        SChatTurn turn;
        turn.role = "assistant";
        turn.content = job.result.answer;
        conversation.history.push_back( turn );
        if ( job.hasAudio && m_stt.echoTranscript && !job.transcript.IsNULLOrEmpty() )
            Reply( job.replyTarget, job.scope, job.replyNick, "I heard: " + job.transcript );
        Reply( job.replyTarget, job.scope, job.replyNick, job.result.answer );
    }
    else
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " got no answer: " + job.result.error );
        // the question stays out of the memory, so a conversation keeps taking turns
        if ( !conversation.history.empty() && "user" == conversation.history.back().role )
            conversation.history.pop_back();
        if ( job.result.refused )
            Reply( job.replyTarget, job.scope, job.replyNick, "Sorry, I can't help with that one." );
        else
        if ( job.heardNothing && job.audio.quietWhenSilent )
            ;   // noise on a call is not worth a message
        else
        if ( job.hasAudio && job.transcript.IsNULLOrEmpty() )
            Reply( job.replyTarget, job.scope, job.replyNick, "Sorry, " + job.result.error + "." );
        else
            Reply( job.replyTarget, job.scope, job.replyNick, "Sorry, I could not get an answer from " + m_settings.displayName + ": " + job.result.error );
    }

    // the messages that came in meanwhile, as one
    if ( !conversation.pending.empty() && m_backend->IsReady() )
    {
        SChatTurn turn;
        turn.role = "user";
        for ( size_t i=0; i<conversation.pending.size(); ++i )
            turn.content += ( i > 0 ? "\n" : "" ) + conversation.pending[ i ].content;
        conversation.pending.clear();
        conversation.history.push_back( turn );
        SChatMessage next;
        next.replyTarget = job.replyTarget;
        next.scope = job.scope;
        next.senderName = job.replyNick.IsNULLOrEmpty() ? CORE::CString::Empty : conversation.pendingNick;
        next.accountId = conversation.pendingAccount;
        next.conversationKey = job.conversationKey;
        next.roomName = conversation.roomName;
        StartJob( job.conversationKey, conversation, next );
    }
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::Reply( const SChatMessage& to, const CORE::CString& text )
{GUCEF_TRACE;

    Reply( to.replyTarget, to.scope, CHATSCOPE_PRIVATE == to.scope ? CORE::CString::Empty : to.senderName, text );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::Reply( const CORE::CString& target, EChatScope scope, const CORE::CString& nick, const CORE::CString& text )
{GUCEF_TRACE;

    if ( !m_backend->IsReady() )
        return;
    m_backend->SendReply( target, scope, nick, text );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
