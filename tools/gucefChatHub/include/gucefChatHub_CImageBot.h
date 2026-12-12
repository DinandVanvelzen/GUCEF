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

#ifndef GUCEF_CHATHUB_CIMAGEBOT_H
#define GUCEF_CHATHUB_CIMAGEBOT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>
#include <map>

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
#include "gucefChatHub_CWipeService.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a message to an image bot asks for */
enum EImagePromptKind
{
    IMAGEPROMPT_NEW = 0,        /**< a new picture: the text is the prompt, with a new seed */
    IMAGEPROMPT_SAME_SEED,      /**< "again" or "variation": the seed of the previous picture */
    IMAGEPROMPT_CHANGE,         /**< "change:": the previous prompt with the text added, and its seed */
    IMAGEPROMPT_EMPTY,          /**< no text: nothing to make */
    IMAGEPROMPT_NO_EARLIER,     /**< a follow-up without a previous picture in the conversation */
    IMAGEPROMPT_TOO_LONG        /**< the prompt is longer than the picture tool takes */
};

/** The prompt and seed of one picture */
struct SImagePrompt
{
    EImagePromptKind kind;
    GUCEF::CORE::CString prompt;
    GUCEF::Int64 seed;

    SImagePrompt( void ) : kind( IMAGEPROMPT_EMPTY ), prompt(), seed( -1 ) {}
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Decides what a message to an image bot asks for. The keywords are matched at the start of the text, case ignored:
 *  - "again" or "variation", alone or followed by a space, ':' or ',' and text: the seed of the previous picture, with
 *    the text as the prompt, or the previous prompt when there is no text;
 *  - "change:" followed by text: the previous prompt with ", " and the text added, and the seed of the previous picture;
 *  - anything else: a new picture, the text as the prompt and newSeed as the seed.
 *  The text is trimmed; the prompt is never longer than maxPromptLength characters (IMAGEPROMPT_TOO_LONG).
 *  @param lastPrompt  the prompt of the previous picture of the conversation; empty: none
 *  @param lastSeed    its seed; negative: none
 */
SImagePrompt ResolveImagePrompt( const GUCEF::CORE::CString& text       ,
                                 const GUCEF::CORE::CString& lastPrompt ,
                                 GUCEF::Int64 lastSeed                  ,
                                 GUCEF::Int64 newSeed                   ,
                                 GUCEF::UInt32 maxPromptLength          );

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A bot without a language model that makes pictures: the text a person sends it is, verbatim, the prompt of the tool
 *  image_generate of its tool source (tools/gucefMcpImage), and the picture is posted back with IChatBackend::SendImage()
 *  and a line with its seed. The text never goes to a language model.
 *
 *  In a private chat every message is a prompt. In a room, its own room included, only a message that addresses it
 *  (SChatMessage::addressed: its name as a prefix, or a mention) is one, the text after the address being the prompt;
 *  everything else said in a room is ignored completely. Who may use it is decided by its tool sources (SBotToolSource): the account has to be one of the users of a
 *  source and verified by the chat server, and in a room the source needs inRooms. A source with privateResults,
 *  needsVoice or a specialist, or whose pictures may not be shown, is never used: the bot posts pictures where it was
 *  asked. Messages of anyone else are ignored.
 *
 *  Per conversation one picture is made at a time; up to SBotSettings::maxWaiting more wait their turn, beyond that the
 *  bot says it is busy. While a picture is made the bot shows that it is typing, as CLlmBot does. Each conversation
 *  remembers the prompt and seed of its last picture for the follow-ups of ResolveImagePrompt().
 *
 *  It takes no calls: a call is refused with a line in the chat. "!help" gives the usage. With a CWipeService
 *  (SetWipeService()) "!wipe" and "!wipe voiceprint" are handled by it, also for accounts that may not make pictures.
 */
class CImageBot : public GUCEF::CORE::CObserver ,
                  public IChatBackendSink       ,
                  public IWipeParticipant
{
    public:

    /** The name of the tool it calls */
    static const char* ToolName;

    /**
     *  @param settings        the bot, with kind BOTKIND_IMAGE and its tool sources
     *  @param backend         the connection to the chat server; the bot owns it and deletes it
     *  @param threadPoolName  the thread pool the tool calls run on
     */
    CImageBot( const SBotSettings& settings                 ,
               IChatBackend* backend                        ,
               const GUCEF::CORE::CString& threadPoolName   );

    virtual ~CImageBot() GUCEF_VIRTUAL_OVERRIDE;

    bool Start( void );

    /**
     *  Disconnects, cancels the tool calls that heed a cancel and waits up to waitInMs (0: as long as it takes) for them.
     *  @return false when calls still run: they use this bot, so it must not be deleted then
     */
    bool Stop( GUCEF::UInt32 waitInMs );

    /** Whether tool calls still run on the thread pool; they use this bot */
    bool HasRunningRequests( void ) const;

    const SBotSettings& GetSettings( void ) const;

    /** Lets people wipe their data with "!wipe": the service is shared by the bots of the hub and has to outlive the bot */
    void SetWipeService( CWipeService* wipe );

    /** The backend of the bot, for the CWipeService */
    IChatBackend* GetBackend( void ) const;

    /** Forgets the prompts and seeds the account made, and drops its pictures that wait; one that is made is still shown */
    virtual void ForgetAccount( const SWipeSubject& subject, std::map< GUCEF::CORE::CString, GUCEF::UInt32 >& removedTurns, SWipeReport& report ) GUCEF_VIRTUAL_OVERRIDE;

    /** Whether a conversation remembers a prompt; for the tests */
    bool RemembersPrompt( const GUCEF::CORE::CString& conversationKey ) const;

    /**
     *  Whether an image bot can use a tool source: not one with privateResults, needsVoice or a specialist, and not one
     *  whose pictures may not be shown (CIAgentToolProvider::MayShowAttachments()).
     *  @param reason  why not
     */
    static bool CanUseToolSource( const SBotToolSource& source, GUCEF::CORE::CString& reason );

    /** Makes one picture; called on a thread of the pool */
    bool RunRequest( GUCEF::UInt32 id );

    virtual void OnChatConnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatDisconnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatMessage( const SChatMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatCall( const SChatCall& call ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier                 ,
                           const GUCEF::CORE::CEvent& eventId               ,
                           GUCEF::CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SRequest
    {
        GUCEF::UInt32 id;
        GUCEF::CORE::CString conversationKey;
        GUCEF::CORE::CString replyTarget;
        GUCEF::CORE::CString replyNick;         /**< addressed in the answer in a room */
        GUCEF::CORE::CString account;           /**< who asked */
        EChatScope scope;
        GUCEF::CORE::CString prompt;
        GUCEF::Int64 seed;
        GUCEF::AGENTIC::CIAgentToolProviderPtr provider;
        GUCEF::SPEECH::TSpeechCancelTokenPtr cancel;    /**< that of the bot when it started: cancelled when the bot stops */
        GUCEF::CORE::CString result;            /**< what the tool said */
        GUCEF::AGENTIC::TAgentAttachmentVector pictures;
        bool worked;
        bool done;
        bool silenced;                          /**< the volatile mode of the account ended while it was made: nothing is posted */

        SRequest( void ) : id( 0 ), conversationKey(), replyTarget(), replyNick(), account(), scope( CHATSCOPE_PRIVATE ), prompt(), seed( -1 ), provider(), cancel(),
                           result(), pictures(), worked( false ), done( false ), silenced( false ) {}
    };
    typedef std::map< GUCEF::UInt32, SRequest > TRequestMap;

    /** A conversation: a room or a private chat */
    struct SConversation
    {
        GUCEF::UInt32 running;                  /**< the request whose picture is made; 0: none */
        std::deque< GUCEF::UInt32 > waiting;
        GUCEF::CORE::CString lastPrompt;
        GUCEF::Int64 lastSeed;
        GUCEF::CORE::CString lastAccount;       /**< who asked for the last picture */

        SConversation( void ) : running( 0 ), waiting(), lastPrompt(), lastSeed( -1 ), lastAccount() {}
    };
    typedef std::map< GUCEF::CORE::CString, SConversation > TConversationMap;

    CImageBot( const CImageBot& src );
    CImageBot& operator=( const CImageBot& src );

    void OnTimer( void );
    void StartRequest( SConversation& conversation, GUCEF::UInt32 id );
    void FinishRequest( const SRequest& request );
    /** The tool source the account may use in this scope; NULL: none */
    GUCEF::AGENTIC::CIAgentToolProviderPtr ProviderFor( const SChatMessage& message ) const;
    bool IsOwnMessage( const SChatMessage& message ) const;
    GUCEF::Int64 NewSeed( void );
    GUCEF::CORE::CString Usage( void ) const;
    void Reply( const SChatMessage& to, const GUCEF::CORE::CString& text );
    /** @param account  the account the answer is for (IChatBackend::SendReply()) */
    void Reply( const GUCEF::CORE::CString& target, EChatScope scope, const GUCEF::CORE::CString& nick, const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& account );

    SBotSettings m_settings;
    IChatBackend* m_backend;
    CWipeService* m_wipe;                       /**< not owned; NULL: no wipe commands */
    GUCEF::CORE::CString m_threadPoolName;
    GUCEF::CORE::CTimer m_timer;
    GUCEF::SPEECH::TSpeechCancelTokenPtr m_stopping;    /**< cancelled when the bot stops */
    bool m_started;
    GUCEF::UInt32 m_ticks;
    GUCEF::UInt64 m_seedState;
    TConversationMap m_conversations;           /**< on the thread that pulses the application */
    GUCEF::UInt32 m_nextRequestId;
    TRequestMap m_requests;                     /**< shared with the threads of the pool, under m_lock */
    GUCEF::UInt32 m_running;                    /**< tool calls on the thread pool, under m_lock */
    mutable GUCEF::MT::CMutex m_lock;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CIMAGEBOT_H ? */
