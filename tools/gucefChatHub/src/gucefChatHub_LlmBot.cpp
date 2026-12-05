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

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include <set>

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
static const UInt32 MaxCallsPerBot = 2;
static const UInt32 CallTimerIntervalInMs = 20;
/** how long the goodbye of a call that reached its limit gets before the bot hangs up */
static const UInt32 GoodbyeTimeInMs = 8000;
static const char* SpokenRules =
    "Everything you write is read aloud: plain spoken sentences, no Markdown, lists, emojis or code; one to three short "
    "sentences unless asked for more. Answer in the language the person speaks.";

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
    , voice()
{
}

/*-------------------------------------------------------------------------*/

SSpeechSettings::SSpeechSettings( void )
    : stt()
    , tts()
    , language()
    , echoTranscript( true )
{
}

/*-------------------------------------------------------------------------*/

SBotVoiceSettings::SBotVoiceSettings( void )
    : speak( false )
    , voice()
    , language()
    , english( "en-GB" )
    , languages()
    , greeting( "Hello, this is {name}." )
    , bargeIn( "pause" )
    , bargeInInMs( 300 )
    , endOfTurnInMs( 700 )
    , callTranscript( true )
    , maxCallMinutes( 30 )
    , callSystemPrompt()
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

/** The user turn a conversation ends with takes the text; else the text is a new one */
static void
AppendUserText( TChatTurnVector& history, const CORE::CString& text )
{
    if ( !history.empty() && "user" == history.back().role )
    {
        history.back().content += "\n" + text;
        return;
    }
    SChatTurn turn;
    turn.role = "user";
    turn.content = text;
    history.push_back( turn );
}

/*-------------------------------------------------------------------------*/

/** The turns with those of one side that follow each other as one: some models insist that the sides take turns */
static TChatTurnVector
AlternatingTurns( const TChatTurnVector& turns )
{
    TChatTurnVector result;
    for ( size_t i=0; i<turns.size(); ++i )
    {
        if ( !result.empty() && result.back().role == turns[ i ].role )
            result.back().content += "\n" + turns[ i ].content;
        else
            result.push_back( turns[ i ] );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
FillIn( const CORE::CString& text, const char* placeholder, const CORE::CString& value )
{
    std::string result = text.STL_String();
    const std::string mark( placeholder );
    const std::string with = value.STL_String();
    size_t at = result.find( mark );
    while ( std::string::npos != at )
    {
        result.replace( at, mark.size(), with );
        at = result.find( mark, at + with.size() );
    }
    return CORE::CString( result );
}

/*-------------------------------------------------------------------------*/

static CORE::CString
TodayUtc( void )
{
    const std::string now = CORE::CDateTime::NowUTCDateTime().ToIso8601DateTimeString( false, false ).STL_String();
    return CORE::CString( now.substr( 0, 4 ) + "-" + now.substr( 4, 2 ) + "-" + now.substr( 6, 2 ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CALLS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Passes the pieces of the model on to the conversation */
class CSpokenDeltaSink : public ILlmDeltaSink
{
    public:

    explicit CSpokenDeltaSink( SPEECH::ISpokenAnswerSink& sink ) : m_sink( sink ) {}

    virtual bool OnLlmDelta( const CORE::CString& text ) GUCEF_VIRTUAL_OVERRIDE { return m_sink.OnAnswerText( text ); }

    private:

    SPEECH::ISpokenAnswerSink& m_sink;
};

/*-------------------------------------------------------------------------*/

/** Ends a request to the model when the turn it is for is over */
class CTurnCancelQuery : public WEB::CIHttpClientCancelQuery
{
    public:

    explicit CTurnCancelQuery( const SPEECH::TSpeechCancelTokenPtr& token ) : m_token( token ) {}

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE { return !m_token.IsNULL() && m_token->IsCancelled(); }

    private:

    SPEECH::TSpeechCancelTokenPtr m_token;
};

/*-------------------------------------------------------------------------*/

/**
 *  What a call is to the bot: the answerer and the viewer of its spoken conversation. Respond() runs on a thread of
 *  the conversation and takes only what OnHeard() left for its turn; everything else runs on the thread of the bot.
 */
class CLlmBot::CCallDialog : public SPEECH::ISpokenConversationResponder ,
                             public SPEECH::ISpokenConversationListener
{
    public:

    /** What the model is asked for a turn */
    struct SRequest
    {
        CORE::CString system;
        TChatTurnVector turns;
        CORE::CString refusal;          /**< not empty: this is said instead of asking the model */
    };

    struct SUsage
    {
        UInt64 tokens;
        CORE::CString model;
    };

    struct STurn
    {
        CORE::CString written;          /**< the whole answer, once it is written */
        bool failed;                    /**< there is no answer */
        bool unspoken;                  /**< it could not be spoken */

        STurn( void ) : written(), failed( false ), unspoken( false ) {}
    };

    CCallDialog( CLlmBot& bot, const SChatCall& chatCall )
        : call( GUCEF_NEW CBotCall( chatCall, &bot ) )
        , connectedAtTicks( 0 )
        , goodbyeAtTicks( 0 )
        , m_bot( bot )
        , m_llm( bot.m_settings.llm )
        , m_lock()
        , m_requests()
        , m_usage()
        , m_turns()
    {
    }

    virtual ~CCallDialog() GUCEF_VIRTUAL_OVERRIDE
    {
        // ends the conversation, which uses this object until then
        GUCEF_DELETE call;
    }

    /** A call that speaks asks a model that does not think first: silence is what a caller hears of thinking */
    void SetSpeaks( bool speaks )
    {
        if ( speaks )
            m_llm.thinking = false;
    }

    void TakeUsage( std::vector< SUsage >& usage )
    {
        MT::CScopeMutex lock( m_lock );
        usage.swap( m_usage );
    }

    virtual bool Respond( const SPEECH::CSpokenTurn& turn, SPEECH::ISpokenAnswerSink& sink, const SPEECH::TSpeechCancelTokenPtr& cancel, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        SRequest request;
        {
            MT::CScopeMutex lock( m_lock );
            std::map< UInt64, SRequest >::iterator i = m_requests.find( turn.id );
            if ( i == m_requests.end() )
            {
                error = "the turn is over";
                return false;
            }
            request = (*i).second;
            m_requests.erase( i );
        }
        if ( !request.refusal.IsNULLOrEmpty() )
        {
            sink.OnAnswerText( request.refusal );
            return true;
        }

        CSpokenDeltaSink delta( sink );
        CTurnCancelQuery cancelQuery( cancel );
        SLlmResult result;
        const bool complete = ChatStream( m_llm, request.system, request.turns, delta, &cancelQuery, result );
        {
            MT::CScopeMutex lock( m_lock );
            SUsage usage;
            usage.tokens = (UInt64) result.inputTokens + result.outputTokens;
            usage.model = result.model;
            m_usage.push_back( usage );
        }
        if ( result.refused && result.answer.IsNULLOrEmpty() )
        {
            sink.OnAnswerText( "Sorry, I can't help with that one." );
            return true;
        }
        if ( !complete || result.answer.IsNULLOrEmpty() )
        {
            error = result.error.IsNULLOrEmpty() ? CORE::CString( "the model gave no answer" ) : result.error;
            return false;
        }
        return true;
    }

    virtual void OnHeard( UInt64 turnId, const CORE::CString& text, const CORE::CString& language ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const SChatCall& chatCall = call->GetCall();
        const SBotSettings& settings = m_bot.m_settings;
        if ( m_bot.m_speech.echoTranscript && ( !call->Speaks() || settings.voice.callTranscript ) )
            m_bot.ReplyToCaller( chatCall, "I heard: " + text );

        SRequest request;
        if ( settings.dailyTokensPerAccount > 0 && m_bot.UsageToday( chatCall.accountId ) >= settings.dailyTokensPerAccount )
        {
            request.refusal = "You reached your limit for today. It starts again at midnight.";
            // neither the question nor this is remembered
            m_turns[ turnId ].failed = true;
        }
        else
        {
            SConversation& conversation = m_bot.m_conversations[ chatCall.conversationKey ];
            AppendUserText( conversation.history, text );
            m_bot.TrimHistory( conversation.history );
            request.system = m_bot.CallSystemPrompt( chatCall, call->Speaks() );
            request.turns = AlternatingTurns( conversation.history );
        }
        MT::CScopeMutex lock( m_lock );
        m_requests[ turnId ] = request;
    }

    virtual void OnAnswerWritten( UInt64 turnId, const CORE::CString& fullText ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        STurn& turn = m_turns[ turnId ];
        turn.written = fullText;
        if ( !call->Speaks() || m_bot.m_settings.voice.callTranscript || turn.unspoken )
            m_bot.ReplyToCaller( call->GetCall(), turn.unspoken ? fullText + " (I could not speak this)" : fullText );
    }

    virtual void OnAnswerHeard( UInt64 turnId, const CORE::CString& heardText, bool interrupted ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const STurn turn = m_turns[ turnId ];
        Forget( turnId );
        if ( turn.failed )
            return;
        // an answer that could not be spoken is read instead
        CORE::CString content = turn.unspoken && !turn.written.IsNULLOrEmpty() ? turn.written : heardText;
        if ( content.IsNULLOrEmpty() )
            return;
        if ( interrupted && !turn.unspoken )
            content += " ... (interrupted)";
        SChatTurn answer;
        answer.role = "assistant";
        answer.content = content;
        m_bot.m_conversations[ call->GetCall().conversationKey ].history.push_back( answer );
    }

    virtual void OnTurnDropped( UInt64 turnId ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // what the person said stays in the memory, and what they say next is added to it
        Forget( turnId );
    }

    virtual void OnConversationState( EState state ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        if ( m_bot.m_backend->IsReady() )
            m_bot.m_backend->SendTyping( call->GetCall().replyTarget, STATE_THINKING == state );
    }

    virtual void OnConversationError( UInt64 turnId, EStage stage, const CORE::CString& detail, bool /* spokenNotice */ ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        const SChatCall& chatCall = call->GetCall();
        const SBotSettings& settings = m_bot.m_settings;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + settings.nick + " in a call: " +
                           ( STAGE_RECOGNITION == stage ? "recognition" : ( STAGE_ANSWER == stage ? "the answer" : "speech synthesis" ) ) + " failed: " + detail );
        if ( STAGE_RECOGNITION == stage )
        {
            m_bot.ReplyToCaller( chatCall, "Sorry, I could not understand that: " + detail );
        }
        else
        if ( STAGE_ANSWER == stage )
        {
            m_turns[ turnId ].failed = true;
            // the question stays out of the memory, so a conversation keeps taking turns
            TChatTurnVector& history = m_bot.m_conversations[ chatCall.conversationKey ].history;
            if ( !history.empty() && "user" == history.back().role )
                history.pop_back();
            m_bot.ReplyToCaller( chatCall, "Sorry, I could not get an answer from " + settings.displayName + ": " + detail );
        }
        else
        if ( 0 != turnId )
        {
            STurn& turn = m_turns[ turnId ];
            turn.unspoken = true;
            if ( !turn.written.IsNULLOrEmpty() )
                m_bot.ReplyToCaller( chatCall, settings.voice.callTranscript ? CORE::CString( "(I could not speak this)" ) : turn.written + " (I could not speak this)" );
        }
    }

    virtual void OnTurnMetrics( const SPEECH::CSpokenTurnMetrics& metrics ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        // times only: what was said stays out of the log
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_bot.m_settings.nick + " call turn " + CORE::UInt64ToString( metrics.turnId ) +
                          " (ms after the person stopped): utterance " + CORE::UInt32ToString( metrics.utteranceMs ) +
                          " long, transcript " + CORE::UInt32ToString( metrics.transcriptMs ) +
                          ", first token " + CORE::UInt32ToString( metrics.firstTokenMs ) +
                          ", first sentence " + CORE::UInt32ToString( metrics.firstSentenceMs ) +
                          ", first speech " + CORE::UInt32ToString( metrics.firstSpeechByteMs ) +
                          ", done " + CORE::UInt32ToString( metrics.doneMs ) +
                          ( metrics.interrupted ? CORE::CString( ", interrupted" ) : CORE::CString::Empty ) );
    }

    CBotCall* call;
    UInt64 connectedAtTicks;            /**< 0 until the call connected */
    UInt64 goodbyeAtTicks;               /**< 0 until the call reached its limit and the goodbye started */

    private:

    void Forget( UInt64 turnId )
    {
        m_turns.erase( turnId );
        MT::CScopeMutex lock( m_lock );
        m_requests.erase( turnId );
    }

    CCallDialog( const CCallDialog& src );
    CCallDialog& operator=( const CCallDialog& src );

    CLlmBot& m_bot;
    SLlmSettings m_llm;                             /**< set before the first turn */
    MT::CMutex m_lock;                              /**< what Respond() shares */
    std::map< UInt64, SRequest > m_requests;
    std::vector< SUsage > m_usage;
    std::map< UInt64, STurn > m_turns;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CLlmBot::CLlmBot( const SBotSettings& settings                ,
                  IChatBackend* backend                       ,
                  const SSpeechSettings& speech               ,
                  const CORE::CString& threadPoolName         )
    : CORE::CObserver()
    , IChatBackendSink()
    , m_settings( settings )
    , m_backend( backend )
    , m_calls( GUCEF_NULL )
    , m_activeCalls()
    , m_overCalls()
    , m_speech( speech )
    , m_recognizer()
    , m_synthesizer()
    , m_stopping( SPEECH::MakeSpeechCancelToken() )
    , m_threadPoolName( threadPoolName )
    , m_timer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), TimerIntervalInMs )
    , m_callTimer( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), CallTimerIntervalInMs )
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

    CORE::CString error;
    if ( m_settings.hearVoice && !m_speech.stt.baseUrl.IsNULLOrEmpty() &&
         !SPEECH::CSpeechGlobal::Instance()->CreateRecognizer( m_speech.stt, m_recognizer, error ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " cannot listen: " + error );
    }
    if ( m_settings.voice.speak && !m_speech.tts.baseUrl.IsNULLOrEmpty() &&
         !SPEECH::CSpeechGlobal::Instance()->CreateSynthesizer( m_speech.tts, m_synthesizer, error ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: Bot " + m_settings.nick + " cannot speak: " + error );
    }
    m_backend->SetSink( this );
    SubscribeTo( &m_timer );
    SubscribeTo( &m_callTimer );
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
    m_stopping = SPEECH::MakeSpeechCancelToken();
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
    m_stopping->Cancel();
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

    if ( CORE::CTimer::TimerUpdateEvent != eventId )
        return;
    if ( notifier == &m_timer )
        OnTimer();
    else
    if ( notifier == &m_callTimer )
        PulseCalls();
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
        if ( m_recognizer.IsNULL() )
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
CLlmBot::SetCallMedia( CCallMedia* media )
{GUCEF_TRACE;

    m_calls = media;
}

/*-------------------------------------------------------------------------*/

bool
CLlmBot::CanTakeCalls( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_calls && m_calls->IsOpen() && m_backend->SupportsCalls() && !m_recognizer.IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
CLlmBot::CanSpeak( void ) const
{GUCEF_TRACE;

    return m_settings.voice.speak && !m_synthesizer.IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLlmBot::SpokenName( void ) const
{GUCEF_TRACE;

    std::string name = m_settings.nick.STL_String();
    if ( !name.empty() && name[ 0 ] >= 'a' && name[ 0 ] <= 'z' )
        name[ 0 ] = (char) ( name[ 0 ] - 'a' + 'A' );
    return CORE::CString( name );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLlmBot::CallSystemPrompt( const SChatCall& call, bool speaks ) const
{GUCEF_TRACE;

    CORE::CString prompt = speaks ? m_settings.voice.callSystemPrompt : CORE::CString::Empty;
    if ( prompt.IsNULLOrEmpty() )
    {
        prompt = m_settings.systemPrompt.IsNULLOrEmpty() ? DefaultSystemPrompt( m_settings, m_backend->GetSystemName() ) : m_settings.systemPrompt;
        if ( speaks )
            prompt += CORE::CString( "\n\n" ) + SpokenRules;
    }
    prompt = FillIn( FillIn( prompt, "{name}", SpokenName() ), "{date}", TodayUtc() );
    return prompt + "\n\nThis is a phone call with " + call.accountId + ".";
}

/*-------------------------------------------------------------------------*/

SPEECH::CSpokenConversationSettings
CLlmBot::CallSettings( void ) const
{GUCEF_TRACE;

    const SBotVoiceSettings& voice = m_settings.voice;
    SPEECH::CSpokenConversationSettings settings;
    settings.endOfTurnSilenceInMs = voice.endOfTurnInMs;
    settings.bargeInInMs = voice.bargeInInMs;
    if ( "stop" == voice.bargeIn )
        settings.bargeInMode = SPEECH::CSpokenConversationSettings::BARGEIN_STOP;
    else
    if ( "off" == voice.bargeIn )
        settings.bargeInMode = SPEECH::CSpokenConversationSettings::BARGEIN_OFF;
    settings.voice = voice.voice;
    settings.language = voice.language.IsNULLOrEmpty() ? voice.english : voice.language;
    settings.recognitionLanguage = m_speech.language;
    settings.expectedLanguages = voice.languages;
    if ( CanSpeak() )
    {
        settings.notHeardNotice = "Sorry, I did not catch that.";
        settings.noAnswerNotice = "Sorry, I could not get an answer.";
    }
    return settings;
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::ReplyToCaller( const SChatCall& call, const CORE::CString& text )
{GUCEF_TRACE;

    Reply( call.replyTarget, CHATSCOPE_PRIVATE, CORE::CString::Empty, text );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnChatCall( const SChatCall& call )
{GUCEF_TRACE;

    if ( !CanTakeCalls() )
    {
        m_backend->EndCall( call, false, "user_busy" );
        ReplyToCaller( call, "Sorry, I can't take calls. Type or send me a voice message and I will answer." );
        return;
    }
    if ( m_activeCalls.size() >= MaxCallsPerBot || m_activeCalls.find( call.callId ) != m_activeCalls.end() )
    {
        m_backend->EndCall( call, false, "user_busy" );
        return;
    }

    CCallDialog* dialog = GUCEF_NEW CCallDialog( *this, call );
    dialog->SetSpeaks( CanSpeak() );
    CORE::CString error;
    CORE::CString answer;
    const SPEECH::CISpeechSynthesizerBackendPtr synthesizer = CanSpeak() ? m_synthesizer : SPEECH::CISpeechSynthesizerBackendPtr();
    if ( !dialog->call->Initialize( CallSettings(), m_recognizer, synthesizer, dialog, dialog, error ) ||
         !m_calls->StartCall( dialog->call, call.offerSdp, answer, error ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + " cannot take a call: " + error );
        GUCEF_DELETE dialog;
        m_backend->EndCall( call, false, "user_busy" );
        ReplyToCaller( call, "Sorry, I could not take that call: " + error + "." );
        return;
    }
    m_activeCalls[ call.callId ] = dialog;
    m_callTimer.SetEnabled( true );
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
CLlmBot::PulseCalls( void )
{GUCEF_TRACE;

    TCallMap::iterator i = m_activeCalls.begin();
    while ( i != m_activeCalls.end() )
    {
        CCallDialog& dialog = *(*i).second;
        dialog.call->Pulse();
        CountCallUsage( dialog );
        // read after the pulse, which is what notes when the call connected
        const UInt64 now = MT::PrecisionTickCount();
        if ( 0 != dialog.goodbyeAtTicks )
        {
            if ( MT::PrecisionTimerTicksToMs( now - dialog.goodbyeAtTicks ) >= GoodbyeTimeInMs )
                m_overCalls.push_back( (*i).first );
        }
        else
        if ( 0 != dialog.connectedAtTicks && m_settings.voice.maxCallMinutes > 0 &&
             MT::PrecisionTimerTicksToMs( now - dialog.connectedAtTicks ) >= m_settings.voice.maxCallMinutes * 60000.0 )
        {
            const CORE::CString goodbye = "We have been talking for a long time, so I am hanging up now. Goodbye.";
            dialog.call->Interrupt();
            dialog.call->Pulse();
            dialog.call->Say( goodbye );
            ReplyToCaller( dialog.call->GetCall(), goodbye );
            dialog.goodbyeAtTicks = now;
        }
        ++i;
    }

    // calls that ended while they were pulsed
    std::vector< CORE::CString > over;
    over.swap( m_overCalls );
    for ( size_t n=0; n<over.size(); ++n )
        CloseCall( over[ n ], true, "user_hangup" );
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::CountCallUsage( CCallDialog& dialog )
{GUCEF_TRACE;

    std::vector< CCallDialog::SUsage > usage;
    dialog.TakeUsage( usage );
    const CORE::CString& account = dialog.call->GetCall().accountId;
    for ( size_t i=0; i<usage.size(); ++i )
    {
        UsageToday( account );
        m_usage[ account ] += usage[ i ].tokens;
        if ( !usage[ i ].model.IsNULLOrEmpty() )
            m_reportedModel = usage[ i ].model;
    }
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::CloseCall( const CORE::CString& callId, bool tellTheOtherSide, const CORE::CString& reason )
{GUCEF_TRACE;

    TCallMap::iterator i = m_activeCalls.find( callId );
    if ( i == m_activeCalls.end() )
        return;
    CCallDialog* dialog = (*i).second;
    m_activeCalls.erase( i );
    if ( m_activeCalls.empty() )
        m_callTimer.SetEnabled( false );
    if ( GUCEF_NULL != m_calls )
        m_calls->EndCall( dialog->call );
    // returns once the requests of the conversation ended
    dialog->call->Close();
    CountCallUsage( *dialog );
    if ( m_backend->IsReady() )
        m_backend->SendTyping( dialog->call->GetCall().replyTarget, false );
    if ( tellTheOtherSide )
        m_backend->EndCall( dialog->call->GetCall(), true, reason );
    GUCEF_DELETE dialog;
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
    TCallMap::iterator i = m_activeCalls.find( call.callId );
    if ( i == m_activeCalls.end() )
        return;
    CCallDialog& dialog = *(*i).second;
    dialog.connectedAtTicks = MT::PrecisionTickCount();
    if ( dialog.call->Speaks() )
    {
        dialog.call->Say( FillIn( m_settings.voice.greeting, "{name}", SpokenName() ) );
        ReplyToCaller( call, "I'm listening; I answer by voice and write it here too." );
    }
    else
    {
        ReplyToCaller( call, "I'm listening. Say something, and I will answer here in the chat." );
    }
}

/*-------------------------------------------------------------------------*/

void
CLlmBot::OnCallOver( const SChatCall& call, bool wasConnected, const CORE::CString& detail )
{GUCEF_TRACE;

    // called while the call is pulsed: it is closed afterwards
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefChatHub: Bot " + m_settings.nick + ( wasConnected ? " ended a call: " : " could not set up a call: " ) + detail );
    if ( !wasConnected )
        ReplyToCaller( call, "Sorry, the call did not connect: " + detail + "." );
    m_overCalls.push_back( call.callId );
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
        if ( !m_recognizer.IsNULL() )
            help += " You can also send me a voice message.";
        if ( CanTakeCalls() )
            help += CanSpeak() ? " Or call me and we talk; !stop makes me stop talking." : " Or call me and say it.";
        Reply( message, help );
        return true;
    }
    if ( "!stop" == name )
    {
        bool stopped = false;
        TCallMap::iterator c = m_activeCalls.begin();
        while ( c != m_activeCalls.end() )
        {
            if ( (*c).second->call->GetCall().conversationKey == message.conversationKey )
            {
                (*c).second->call->Interrupt();
                stopped = true;
            }
            ++c;
        }
        if ( stopped )
        {
            Reply( message, "Okay." );
            return true;
        }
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
        job.turns = AlternatingTurns( conversation.history );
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
    if ( hasAudio )
    {
        // what was said, as text, instead of the (empty) text of the message
        SPEECH::CSpeechRecognitionRequest request;
        SPEECH::CSpeechRecognitionResult recognized;
        heard = false;
        if ( audio.hasBytes )
            request.audio = audio.bytes;
        if ( !audio.hasBytes && !m_backend->FetchAudio( audio, request.audio, result.error ) )
        {
            result.error = "I could not get the recording: " + result.error;
        }
        else
        {
            request.fileName = audio.fileName.IsNULLOrEmpty() ? CORE::CString( "audio.ogg" ) : audio.fileName;
            request.mimeType = audio.mimeType;
            request.language = m_speech.language;
            request.expectedLanguages = m_settings.voice.languages;
            if ( !m_recognizer->Transcribe( request, m_stopping, recognized ) )
            {
                result.error = "I could not understand the recording: " + recognized.error;
            }
            else
            if ( recognized.text.IsNULLOrEmpty() )
            {
                result.error = "I could not hear anything in the recording";
            }
            else
            {
                heard = true;
                transcript = recognized.text;
                if ( turns.empty() )
                {
                    SChatTurn turn;
                    turn.role = "user";
                    turns.push_back( turn );
                }
                turns.back().content = turnPrefix + transcript;
            }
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
        if ( job.hasAudio && m_speech.echoTranscript && !job.transcript.IsNULLOrEmpty() )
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
