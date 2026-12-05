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

#ifndef GUCEF_CHATHUB_LLMBOT_H
#define GUCEF_CHATHUB_LLMBOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#include "gucefChatHub_IChatBackend.h"
#include "gucefChatHub_BotSettings.h"
#include "gucefAGENTIC_CIChatModel.h"
#include "gucefChatHub_CBotCall.h"
#include "gucefChatHub_CCallMedia.h"
#include "gucefChatHub_CVoiceCatalogue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  An LLM as a member of a chat server (IRC or Matrix, whatever its IChatBackend is), logged in as its own account.
 *
 *  It answers every message in its room, messages addressed to it in the shared rooms, and every private message.
 *  What counts as addressed is decided by the backend. Each room and each private chat is a conversation with its own
 *  memory of the last maxHistoryTurns messages. A message that arrives while the model works on an answer in the same
 *  conversation is answered after it, together with any others that arrived meanwhile.
 *
 *  Voice: a recording that comes with a message (a voice message) is transcribed by the speech recognizer, and what was
 *  said is handled as if it had been typed. The bot says what it heard before it answers (SSpeechSettings::echoTranscript).
 *
 *  Calls (SetCallMedia()): a call is a spoken conversation (SPEECH::CSpokenConversation) that continues the private
 *  chat with the caller: what is said and answered is remembered with what is typed, and written in the chat when
 *  SBotVoiceSettings::callTranscript is set. A bot with voice.speak and a speech synthesizer answers aloud; what it
 *  remembers of its answer is what the caller heard of it. Without them it answers in the chat.
 *
 *  Voices (SBotVoiceSettings::switchable): "!voices" lists those of the speech engines, "!voice NAME" picks one for the
 *  conversation, and the model can do the same when asked, with a mark in front of its answer (CVoiceMarkFilter).
 *
 *  Background tasks (SBotSettings::tasks): the accounts of SBotSettings::taskUsers can have the model start longer jobs
 *  of an agent in a private chat or call (AGENTIC::CDelegatedTaskTools). When one ends, its report is posted in that
 *  private chat and remembered as written after content from outside (CChatMessage::fromOutside); a call with the
 *  person hears that it ended.
 *
 *  Slow tools (SBotToolSource::background): in a private chat or call, the call of such a tool returns at once, so the
 *  person can go on, and interrupting does not stop it. When it ends, what it made is posted in that chat, a call hears
 *  about it, and the conversation remembers whether it worked, how long it took and what the tool reported.
 *
 *  Commands, as a message of their own (in a shared room addressed to it): !help, !reset (forget the conversation),
 *  !model, !usage, and !stop (stop talking in a call).
 *
 *  The requests to the speech to text service and to the model run on the thread pool given; their answers are sent
 *  from the thread that pulses the application.
 */
class CLlmBot : public GUCEF::CORE::CObserver ,
                public IChatBackendSink        ,
                public ICallListener
{
    public:

    /**
     *  @param settings        the bot
     *  @param backend         the connection to the chat server; the bot owns it and deletes it
     *  @param speech          the speech engines, whose backends (plugins) the bot makes here
     *  @param threadPoolName  the thread pool the requests for voice messages and typed messages run on
     */
    CLlmBot( const SBotSettings& settings                  ,
             IChatBackend* backend                         ,
             const SSpeechSettings& speech                 ,
             const GUCEF::CORE::CString& threadPoolName    );

    virtual ~CLlmBot() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Lets people call the bot: calls are answered through this, which is shared by the bots of the hub and has to
     *  outlive the bot. Without it, or without a speech recognizer, a call is refused politely.
     */
    void SetCallMedia( CCallMedia* media );

    bool Start( void );

    /** Disconnects and waits up to waitInMs for requests that are running */
    void Stop( GUCEF::UInt32 waitInMs );

    const SBotSettings& GetSettings( void ) const;

    /** The system prompt for a bot without one of its own */
    /**
     *  Gives a bot a tool source. For a source with a specialist the bot gets one tool: an agent with the model of the
     *  bot, which alone uses the tools of the source and whose results count as content from outside.
     *  @return false when the specialist is not one that is known
     */
    static bool AddToolSource( SBotSettings& bot, const SBotToolSource& source );

    static GUCEF::CORE::CString DefaultSystemPrompt( const SBotSettings& settings, const GUCEF::CORE::CString& chatSystemName );

    /** Runs one request: the recording to text when the job has one, then the model; called on a thread of the pool */
    bool RunJob( GUCEF::UInt32 jobId );

    /**
     *  Starts a tool call in the background; called on a thread of the pool.
     *  @param result   what the model is told
     */
    bool StartBackgroundCall( const GUCEF::AGENTIC::CIAgentToolProviderPtr& provider ,
                              const GUCEF::AGENTIC::CToolCall& call                  ,
                              const GUCEF::CORE::CString& conversationKey            ,
                              const GUCEF::CORE::CString& replyTarget                ,
                              GUCEF::CORE::CString& result                           );

    /** Runs a call StartBackgroundCall() queued; called on a thread of the pool */
    bool RunBackgroundCall( GUCEF::UInt32 id );

    virtual void OnChatConnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatDisconnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatMessage( const SChatMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatCall( const SChatCall& call ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatCallEnded( const GUCEF::CORE::CString& callId ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnCallConnected( const SChatCall& call ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnCallOver( const SChatCall& call, bool wasConnected, const GUCEF::CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier                 ,
                           const GUCEF::CORE::CEvent& eventId               ,
                           GUCEF::CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    class CCallDialog;                          /**< one call: the conversation of it with the chat and the model */
    friend class CCallDialog;

    struct SConversation
    {
        GUCEF::AGENTIC::TChatMessageVector history;
        GUCEF::AGENTIC::TChatMessageVector pending;                /**< messages that arrived while a request ran */
        GUCEF::CORE::CString pendingNick;       /**< who wrote the last of them */
        GUCEF::CORE::CString pendingAccount;
        bool pendingVerified;                   /**< all of them are from that account, as the chat server vouches */
        GUCEF::CORE::CString roomName;          /**< for the system prompt; empty in a private chat */
        GUCEF::CORE::CString voice;             /**< the voice a person picked; empty: that of the settings */
        bool busy;

        SConversation( void ) : history(), pending(), pendingNick(), pendingAccount(), pendingVerified( false ), roomName(), voice(), busy( false ) {}
    };
    typedef std::map< GUCEF::CORE::CString, SConversation > TConversationMap;

    /** The conversation, with what the session store kept of it when this is the first the bot sees of it */
    SConversation& Conversation( const GUCEF::CORE::CString& conversationKey );

    /** Has the session store keep the conversation as it is */
    void Remember( const GUCEF::CORE::CString& conversationKey );

    /** A tool call that goes on beside its conversation */
    struct SBackgroundCall
    {
        GUCEF::AGENTIC::CIAgentToolProviderPtr provider;
        GUCEF::AGENTIC::CToolCall call;
        GUCEF::CORE::CString conversationKey;
        GUCEF::CORE::CString replyTarget;
        GUCEF::CORE::CString result;
        GUCEF::AGENTIC::TAgentAttachmentVector attachments;
        GUCEF::UInt64 startedAtTicks;
        GUCEF::UInt32 tookSecs;
        bool worked;
        bool done;

        SBackgroundCall( void ) : provider(), call(), conversationKey(), replyTarget(), result(), attachments(), startedAtTicks( 0 ), tookSecs( 0 ), worked( false ), done( false ) {}
    };
    typedef std::map< GUCEF::UInt32, SBackgroundCall > TBackgroundCallMap;

    struct SJob
    {
        GUCEF::UInt32 id;
        GUCEF::CORE::CString conversationKey;
        GUCEF::CORE::CString replyTarget;       /**< room or person, as the backend wants it */
        GUCEF::CORE::CString replyNick;         /**< addressed in the answer in a room */
        GUCEF::CORE::CString account;           /**< whose usage it counts as */
        GUCEF::CORE::CString system;
        EChatScope scope;
        GUCEF::AGENTIC::TChatMessageVector turns;
        GUCEF::AGENTIC::TAgentToolProviderVector tools;     /**< what who asks may use */
        bool hasAudio;                          /**< the last turn is the start of what was said in audio */
        SChatAudio audio;
        GUCEF::CORE::CString turnPrefix;        /**< in front of the transcript in the turn: the name of who spoke in a room */
        GUCEF::CORE::CString transcript;        /**< what was heard */
        GUCEF::AGENTIC::CChatModelResult result;
        bool readOutside;                       /**< the answer was written after content from outside was read */
        GUCEF::AGENTIC::TAgentAttachmentVector attachments;     /**< what the tools made, such as pictures: shown after the answer */
        bool done;

        SJob( void ) : id( 0 ), conversationKey(), replyTarget(), replyNick(), account(), system(), scope( CHATSCOPE_PRIVATE ), turns(), tools(),
                       hasAudio( false ), audio(), turnPrefix(), transcript(), result(), readOutside( false ), attachments(), done( false ) {}
    };
    typedef std::map< GUCEF::UInt32, SJob > TJobMap;
    typedef std::map< GUCEF::CORE::CString, GUCEF::UInt64 > TUsageMap;

    CLlmBot( const CLlmBot& src );
    CLlmBot& operator=( const CLlmBot& src );

    void OnTimer( void );
    void ShowAttachments( const GUCEF::CORE::CString& target, EChatScope scope, const GUCEF::CORE::CString& nick, const GUCEF::AGENTIC::TAgentAttachmentVector& attachments );
    bool CanTakeCalls( void ) const;
    bool CanSpeak( void ) const;
    void PulseCalls( void );
    void CountCallUsage( CCallDialog& dialog );
    void ReplyToCaller( const SChatCall& call, const GUCEF::CORE::CString& text );
    GUCEF::CORE::CString SpokenName( void ) const;
    GUCEF::CORE::CString CallSystemPrompt( const SChatCall& call, bool speaks ) const;
    GUCEF::SPEECH::CSpokenConversationSettings CallSettings( void ) const;
    bool CanSwitchVoice( void ) const;
    /** The name of the voice a conversation is spoken in; empty: the default of the engine */
    GUCEF::CORE::CString VoiceOf( const GUCEF::CORE::CString& conversationKey ) const;
    /** Gives a conversation, and its call when there is one, a voice; NULL: the voice of the settings */
    void ChooseVoice( const GUCEF::CORE::CString& conversationKey, const SVoiceChoice* choice );
    bool HandleVoiceCommand( const SChatMessage& message, const GUCEF::CORE::CString& command );
    void CloseCall( const GUCEF::CORE::CString& callId, bool tellTheOtherSide, const GUCEF::CORE::CString& reason );
    void CloseAllCalls( void );
    bool HandleCommand( const SChatMessage& message );
    void Ask( const SChatMessage& message );
    void StartJob( const GUCEF::CORE::CString& conversationKey, SConversation& conversation, const SChatMessage& message );
    void FinishJob( SJob& job );
    void Reply( const SChatMessage& to, const GUCEF::CORE::CString& text );
    void Reply( const GUCEF::CORE::CString& target, EChatScope scope, const GUCEF::CORE::CString& nick, const GUCEF::CORE::CString& text );
    /**
     *  The tools that may be used for what an account asks. The background tasks of the bot come with them for the
     *  accounts of SBotSettings::taskUsers in a private chat or call: their results are reported in 'replyTarget' and
     *  remembered in the conversation 'conversationKey'. In a private chat or call the slow tools run in the background
     */
    GUCEF::AGENTIC::TAgentToolProviderVector ToolsFor( const GUCEF::CORE::CString& accountId, bool accountVerified, EChatScope scope,
                                                       const GUCEF::CORE::CString& conversationKey, const GUCEF::CORE::CString& replyTarget );
    /** Shows what a background tool call made, tells the person and remembers how it went */
    void FinishBackgroundCall( const SBackgroundCall& finished );
    /** Reports a background task that ended in the chat it came from, and in its call when there is one */
    void ReportTask( const GUCEF::AGENTIC::CDelegatedTask& task );
    void TrimHistory( GUCEF::AGENTIC::TChatMessageVector& history ) const;
    GUCEF::CORE::CString SystemPromptFor( const SChatMessage& message ) const;
    GUCEF::UInt64 UsageToday( const GUCEF::CORE::CString& account );

    typedef std::map< GUCEF::CORE::CString, CCallDialog* > TCallMap;

    SBotSettings m_settings;
    IChatBackend* m_backend;
    CCallMedia* m_calls;
    TCallMap m_activeCalls;                     /**< by the id of the call */
    std::vector< GUCEF::CORE::CString > m_overCalls;    /**< calls that ended inside a callback: closed from the timer */
    SSpeechSettings m_speech;
    GUCEF::SPEECH::CISpeechRecognizerBackendPtr m_recognizer;       /**< NULL: nothing is heard */
    CVoiceCatalogue m_voices;                   /**< without a synthesizer nothing is spoken */
    GUCEF::SPEECH::TSpeechCancelTokenPtr m_stopping;                /**< cancelled when the bot stops */
    GUCEF::CORE::CString m_threadPoolName;
    GUCEF::CORE::CTimer m_timer;
    GUCEF::CORE::CTimer m_callTimer;            /**< runs while there are calls: their conversations move on its pace */
    bool m_started;
    TConversationMap m_conversations;
    TUsageMap m_usage;                          /**< tokens per account today */
    GUCEF::CORE::CString m_usageDay;
    GUCEF::CORE::CString m_reportedModel;       /**< the model the API says answered */
    GUCEF::UInt32 m_ticks;
    GUCEF::UInt32 m_nextJobId;
    TJobMap m_jobs;                             /**< shared with the threads of the pool */
    GUCEF::UInt32 m_jobsRunning;                /**< requests and background tool calls */
    TBackgroundCallMap m_backgroundCalls;       /**< shared with the threads of the pool */
    mutable GUCEF::MT::CMutex m_jobLock;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_LLMBOT_H ? */
