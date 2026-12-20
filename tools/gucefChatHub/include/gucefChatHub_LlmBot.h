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
#include <set>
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
#include "gucefChatHub_CWipeService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/** Wraps the tools of a source with privateResults and notes whether one was called; defined in the source file */
class CPrivateResultTools;

/** What came of the speaker verification of one spoken turn */
enum EVoiceCheck
{
    VOICECHECK_NONE = 0,    /**< the turn was not scored: typed text, or a bot without SBotSettings::speaker */
    VOICECHECK_PASS,        /**< the turn passed */
    VOICECHECK_FAIL         /**< the turn was scored and did not pass: another voice, a failing engine, no voiceprint */
};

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
 *  Flags of a tool source (SBotToolSource), checked per request in ToolsFor():
 *  - localModelOnly: offered only when IsLocalModel() is true for the model of the bot. A cloud vendor never gets the
 *    tools, nor their results, which only travel to the model that asked for them.
 *  - needsVoice: offered only for a spoken turn (call or voice message). With SBotSettings::speaker that turn itself
 *    has to pass the speaker check (a voice message is scored before the tools are chosen, a call utterance by the
 *    session of the call); what another turn of the account recorded meanwhile does not count. Without
 *    SBotSettings::speaker the account needs a NoteVoiceVerified() from elsewhere within
 *    SBotSettings::speakerWindowSecs; the hub itself has no such caller, so the source is not offered. Typed text never
 *    qualifies. Each refusal is logged.
 *  - privateResults. "Private results" means: the answer of a request in which a tool of such a source was called is
 *    still posted (or spoken) to the person, as that is the reply, but (1) it is not kept in the conversation: its
 *    turn in the memory and in the session store is the fixed text PrivateAnswerPlaceholder(); (2) in a call it is not
 *    written to the chat as call transcript, also when callTranscript is set; (3) the failure reason of a tool is not
 *    posted; (4) pictures the tools make are not shown; (5) the source never runs in the background. What the person
 *    typed or said stays in the conversation. The tool results themselves are never part of the saved conversation,
 *    whatever the flag. In a call, a turn in which such a source was offered is treated as private for the
 *    transcript, as the transcript is written before it is known whether a tool was called. (6) Once a tool of such a
 *    source was called, no tool of another source can be called for the rest of the request (CAfterPrivateTools): its
 *    arguments could carry what was read to a server, a background call or a task. (7) Such a source is offered in
 *    private chats and calls only, never in a room, whatever SBotToolSource::inRooms says.
 *
 *  Commands, as a message of their own (in a shared room addressed to it): !help, !reset (forget the conversation),
 *  !model, !usage, !status (the load of the models: counts of the SBotSettings::gateway), !stop (stop talking in a
 *  call, and stop the requests of the conversation that wait for the model or run), and with a CWipeService
 *  (SetWipeService()) !wipe and !wipe voiceprint, which it handles.
 *
 *  Model calls (SBotSettings::gateway): every request asks the model through the gateway, which the bots of every
 *  backend share: a typed or voice message with MODELCALL_PRIORITY_TEXT, the turn of a call with
 *  MODELCALL_PRIORITY_INTERACTIVE, each with its conversation as owner in the fair order.
 *
 *  The requests to the speech to text service and to the model run on the thread pool given; their answers are sent
 *  from the thread that pulses the application. Results of background tool calls and tasks that end while a request of
 *  the same conversation runs are posted at once and added to the memory after the answer of that request.
 */
class CLlmBot : public GUCEF::CORE::CObserver ,
                public IChatBackendSink        ,
                public ICallListener           ,
                public IWipeParticipant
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

    /** Lets people wipe their data with "!wipe": the service is shared by the bots of the hub and has to outlive the bot */
    void SetWipeService( CWipeService* wipe );

    virtual void ForgetAccount( const SWipeSubject& subject, std::map< GUCEF::CORE::CString, GUCEF::UInt32 >& removedTurns, SWipeReport& report ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnVolatileChanged( const GUCEF::CORE::CString& accountId, bool on ) GUCEF_VIRTUAL_OVERRIDE;

    /** The backend of the bot, for the CWipeService */
    IChatBackend* GetBackend( void ) const;

    /**
     *  Takes a call whose audio a transport moves instead of the WebRTC media (CAudioCallServer): the call is the same
     *  as one the chat backend delivers, with the same conversation, memory, tools, rules and !stop, but the bot does
     *  not answer or end it at the chat backend. The caller feeds the audio with CBotCall::PushRawInput() and takes the
     *  speech with CBotCall::PullRawOutput(), on the thread that pulses the application.
     *  @param call   the caller: accountId, accountVerified, senderName, conversationKey and replyTarget as the chat
     *                backend would set them
     *  @return the call, owned by the bot and valid until CloseAudioCall() or until IsAudioCallOpen() is false; NULL
     *          with the reason in error when the bot cannot listen or has too many calls
     */
    CBotCall* OpenAudioCall( const SChatCall& call, GUCEF::CORE::CString& error );

    /** Whether the call is still there: the bot ends it by itself when it reaches its time limit */
    bool IsAudioCallOpen( const GUCEF::CORE::CString& callId ) const;

    /** Ends the call; nothing is sent to the chat backend */
    void CloseAudioCall( const GUCEF::CORE::CString& callId );

    bool Start( void );

    /**
     *  Ends the calls, disconnects, cancels what runs on the thread pool and waits up to waitInMs (0: as long as it
     *  takes) for it to end. A model request that already went out ends within the timeout of the model.
     *  @return true when nothing runs any more; false when requests still run: they use this bot, so it must not be
     *          deleted then (HasRunningRequests())
     */
    bool Stop( GUCEF::UInt32 waitInMs );

    /** Whether requests or background tool calls still run on the thread pool; they use this bot */
    bool HasRunningRequests( void ) const;

    const SBotSettings& GetSettings( void ) const;

    /**
     *  Whether a model runs on this machine or network: a vendor that is not "anthropic" or "openai" whose baseUrl has
     *  as host "localhost"; an IPv4 address in dotted decimal that is loopback (127/8), private (10/8, 172.16/12,
     *  192.168/16) or link-local (169.254/16); an IPv6 address that is ::1, link-local (fe80::/10), unique local
     *  (fc00::/7) or one of those IPv4 addresses mapped (::ffff:a.b.c.d); or a name of letters, digits and dashes that is
     *  a single label (not a number) or ends in .local, .svc or .lan. False for anything else: an empty or unreadable
     *  baseUrl, a name that only starts like an address (10.example.com), a number in another form (2130706433, 0x7f.1).
     *  The model client does not follow redirects, so the request goes to that host only
     */
    static bool IsLocalModel( const GUCEF::AGENTIC::CChatModelSettings& model );

    /** The text a conversation keeps of an answer that used a source with privateResults */
    static GUCEF::CORE::CString PrivateAnswerPlaceholder( void );

    /**
     *  Records that the speaker of the account passed verification at this moment. The bot calls it for a spoken turn
     *  that SBotSettings::speaker passed; that turn gets its tools from its own result, not from this record. On a bot
     *  without SBotSettings::speaker a call from elsewhere opens the sources that need voice for the spoken turns of the
     *  account within SBotSettings::speakerWindowSecs. Never to be called for typed text
     */
    void NoteVoiceVerified( const GUCEF::CORE::CString& accountId );

    /** Takes back what NoteVoiceVerified() recorded: another voice spoke, or the speaker did not pass a later check */
    void NoteVoiceRejected( const GUCEF::CORE::CString& accountId );

    /**
     *  Gives a bot a tool source. For a source with a specialist the bot gets one tool: an agent with the model of the
     *  bot, which alone uses the tools of the source and whose results count as content from outside.
     *  @return false when the specialist is not one that is known
     */
    static bool AddToolSource( SBotSettings& bot, const SBotToolSource& source );

    /** The system prompt for a bot without one of its own */
    static GUCEF::CORE::CString DefaultSystemPrompt( const SBotSettings& settings, const GUCEF::CORE::CString& chatSystemName );

    /** Runs one request: the recording to text when the job has one, then the model; called on a thread of the pool */
    bool RunJob( GUCEF::UInt32 jobId );

    /**
     *  Starts a tool call in the background; called on a thread of the pool.
     *  @param privateRequest  the request that starts it was offered a source with privateResults: the memory of the
     *                         conversation does not get the arguments of the call
     *  @param result   what the model is told
     */
    bool StartBackgroundCall( const GUCEF::AGENTIC::CIAgentToolProviderPtr& provider ,
                              const GUCEF::AGENTIC::CToolCall& call                  ,
                              const GUCEF::CORE::CString& conversationKey            ,
                              const GUCEF::CORE::CString& replyTarget                ,
                              bool privateRequest                                    ,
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
        GUCEF::AGENTIC::TChatMessageVector afterAnswer;     /**< what ended in the background while a request ran: added to the history after its answer */
        GUCEF::CORE::CString cutOffNote;        /**< the person spoke over the last answer of a call: told to the model once, with what they say next. Not in the history, nor in the session store */
        bool busy;

        SConversation( void ) : history(), pending(), pendingNick(), pendingAccount(), pendingVerified( false ), roomName(), voice(), afterAnswer(), cutOffNote(), busy( false ) {}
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
        GUCEF::SPEECH::TSpeechCancelTokenPtr cancel;    /**< that of the bot when it started: cancelled when the bot stops */
        bool privateRequest;                    /**< started by a request that was offered a source with privateResults */
        bool worked;
        bool done;

        SBackgroundCall( void ) : provider(), call(), conversationKey(), replyTarget(), result(), attachments(), startedAtTicks( 0 ), tookSecs( 0 ), cancel(), privateRequest( false ), worked( false ), done( false ) {}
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
        std::vector< CPrivateResultTools* > privateTools;   /**< the wrappers in 'tools' of the sources with privateResults */
        bool hasAudio;                          /**< the last turn is the start of what was said in audio */
        bool toolsAfterSpeakerCheck;            /**< 'tools' is made by RunJob once it has scored the recording of the voice message */
        bool accountVerified;                   /**< as the chat server vouches; for ToolsFor() in RunJob */
        SChatAudio audio;
        GUCEF::CORE::CString turnPrefix;        /**< in front of the transcript in the turn: the name of who spoke in a room */
        GUCEF::CORE::CString transcript;        /**< what was heard */
        GUCEF::AGENTIC::CChatModelResult result;
        bool readOutside;                       /**< the answer was written after content from outside was read */
        GUCEF::AGENTIC::TAgentAttachmentVector attachments;     /**< what the tools made, such as pictures: shown after the answer */
        GUCEF::SPEECH::TSpeechCancelTokenPtr cancel;            /**< that of the bot when it started: cancelled when the bot stops */
        GUCEF::SPEECH::TSpeechCancelTokenPtr stop;              /**< of this request: cancelled by !stop in its conversation */
        bool done;

        SJob( void ) : id( 0 ), conversationKey(), replyTarget(), replyNick(), account(), system(), scope( CHATSCOPE_PRIVATE ), turns(), tools(), privateTools(),
                       hasAudio( false ), toolsAfterSpeakerCheck( false ), accountVerified( false ), audio(), turnPrefix(), transcript(), result(), readOutside( false ), attachments(),
                       cancel(), stop(), done( false ) {}
    };
    typedef std::map< GUCEF::UInt32, SJob > TJobMap;
    typedef std::map< GUCEF::CORE::CString, GUCEF::UInt64 > TUsageMap;

    CLlmBot( const CLlmBot& src );
    CLlmBot& operator=( const CLlmBot& src );

    void OnTimer( void );
    void ShowAttachments( const GUCEF::CORE::CString& target, EChatScope scope, const GUCEF::CORE::CString& nick, const GUCEF::AGENTIC::TAgentAttachmentVector& attachments,
                          const GUCEF::CORE::CString& account );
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
    /** @param account  the account the answer is for (IChatBackend::SendReply()); empty: nobody in particular */
    void Reply( const GUCEF::CORE::CString& target, EChatScope scope, const GUCEF::CORE::CString& nick, const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& account );
    /** How a turn of the sender starts in the memory of a room */
    GUCEF::CORE::CString TurnPrefixOf( const SChatMessage& message ) const;
    /**
     *  The tools that may be used for what an account asks. The background tasks of the bot come with them for the
     *  accounts of SBotSettings::taskUsers in a private chat or call: their results are reported in 'replyTarget' and
     *  remembered in the conversation 'conversationKey'. In a private chat or call the slow tools run in the background.
     *  'spokenTurn': the request is a call utterance or voice message. 'voiceCheck': what the speaker check of this turn
     *  decided, which alone opens a source with needsVoice on a bot with SBotSettings::speaker. 'privateTools' gets,
     *  when not NULL, the wrappers of the sources with privateResults, which stay alive as long as the returned tools
     */
    GUCEF::AGENTIC::TAgentToolProviderVector ToolsFor( const GUCEF::CORE::CString& accountId, bool accountVerified, EChatScope scope,
                                                       const GUCEF::CORE::CString& conversationKey, const GUCEF::CORE::CString& replyTarget,
                                                       bool spokenTurn, EVoiceCheck voiceCheck, std::vector< CPrivateResultTools* >* privateTools );
    /** Shows what a background tool call made, tells the person and remembers how it went */
    void FinishBackgroundCall( const SBackgroundCall& finished );
    /** Reports a background task that ended in the chat it came from, and in its call when there is one */
    void ReportTask( const GUCEF::AGENTIC::CDelegatedTask& task );
    /** Adds what ended in the background to the memory of a conversation: at once, or after the answer of the request that runs */
    void RememberFromBackground( const GUCEF::CORE::CString& conversationKey, const GUCEF::AGENTIC::CChatMessage& turn );
    void TrimHistory( GUCEF::AGENTIC::TChatMessageVector& history ) const;
    GUCEF::CORE::CString SystemPromptFor( const SChatMessage& message ) const;
    GUCEF::UInt64 UsageToday( const GUCEF::CORE::CString& account );

    typedef std::map< GUCEF::CORE::CString, CCallDialog* > TCallMap;

    SBotSettings m_settings;
    IChatBackend* m_backend;
    CCallMedia* m_calls;
    CWipeService* m_wipe;                       /**< not owned; NULL: no wipe commands */
    std::map< GUCEF::CORE::CString, GUCEF::CORE::CString > m_volatileSenders;  /**< "name: " that starts the turns of an account in volatile mode in rooms, to its account; left out of what is saved */
    std::set< GUCEF::UInt32 > m_wipedJobs;      /**< requests of an account that was wiped while they ran: their answers are not kept */
    std::set< GUCEF::UInt32 > m_silencedJobs;   /**< requests of an account whose volatile mode ended while they ran: their answers are not posted either */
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
    std::map< GUCEF::CORE::CString, GUCEF::UInt64 > m_voiceVerifiedAt;   /**< under m_jobLock: the tick count of the last verification per account, lower case */
    TBackgroundCallMap m_backgroundCalls;       /**< shared with the threads of the pool */
    mutable GUCEF::MT::CMutex m_jobLock;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_LLMBOT_H ? */
