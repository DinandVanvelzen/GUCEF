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

#ifndef GUCEF_CHATHUB_CWIPESERVICE_H
#define GUCEF_CHATHUB_CWIPESERVICE_H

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

#include "gucefAGENTIC_CIAgentSessionStore.h"
#include "gucefChatHub_IChatBackend.h"
#include "gucefChatHub_CSpeakerGate.h"
#include "gucefChatHub_CVolatileAccounts.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

class CMatrixWiper;
class CMatrixEventIndex;

/*-------------------------------------------------------------------------//
//                                                                         //
//      TYPES                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Something of a wipe that could not be done */
struct SWipeFailure
{
    GUCEF::UInt32 count;                /**< how many; 0: not counted ("the private chats could not be removed") */
    GUCEF::CORE::CString noun;          /**< one of them: "image" */
    GUCEF::CORE::CString nounPlural;    /**< more of them: "images" */
    GUCEF::CORE::CString problem;       /**< "could not be deleted" */
    GUCEF::CORE::CString reason;        /**< short, for the person: no addresses of servers */

    SWipeFailure( void ) : count( 0 ), noun(), nounPlural(), problem(), reason() {}
    SWipeFailure( GUCEF::UInt32 n, const char* one, const char* more, const char* what, const GUCEF::CORE::CString& why )
        : count( n ), noun( one ), nounPlural( more ), problem( what ), reason( why ) {}
};
typedef std::vector< SWipeFailure > TWipeFailureVector;

/*-------------------------------------------------------------------------*/

/**
 *  What a wipe removed, counted from what the stores and the chat server report as removed (not what was tried), and
 *  what it could not do. FormatWipeReport() makes the reply of it.
 */
struct SWipeReport
{
    GUCEF::UInt32 chatEntries;          /**< turns of the memory of the bots, remembered prompts, and redacted messages of the chat server */
    GUCEF::UInt32 ownMessageRooms;      /**< rooms of the chat server in which the messages of the person were redacted */
    GUCEF::UInt32 images;               /**< pictures and other files deleted from the media store of the chat server */
    GUCEF::UInt32 rooms;                /**< private chats with the bots removed from the chat server, this one not counted */
    GUCEF::UInt32 savedConversations;   /**< files of the session store deleted */
    GUCEF::UInt32 tasks;                /**< background tasks removed */
    bool voiceprintRemoved;
    bool voiceprintEnrolled;            /**< a voiceprint is kept, and was not removed */
    bool removingThisChat;              /**< this private chat is removed from the chat server right after the report */
    TWipeFailureVector failures;
    GUCEF::CORE::CString::StringVector notes;   /**< whole sentences, after the rest */

    SWipeReport( void );

    /** Nothing was removed or found */
    bool IsEmpty( void ) const;
};

/**
 *  The reply of a wipe: "Wiped: 124 chat entries, 17 images, 3 rooms, 2 saved conversations, 1 task. Not removed: your
 *  voiceprint (send !wipe voiceprint to remove it)." Counts of 0 are left out, "Nothing to wipe." when there is
 *  nothing at all; then each failure ("12 images could not be deleted: server refused.") and the notes.
 */
GUCEF::CORE::CString FormatWipeReport( const SWipeReport& report );

/*-------------------------------------------------------------------------*/

/** Who is wiped: the account the chat server vouches for, as the request came */
struct SWipeSubject
{
    GUCEF::CORE::CString accountId;         /**< SChatMessage::accountId */
    GUCEF::CORE::CString senderName;        /**< SChatMessage::senderName */
    GUCEF::CORE::CString privateKey;        /**< the conversation key of private chats with the person: "private:" + accountId */
    GUCEF::CORE::CString scope;             /**< the account scope of the account: only the bots of that scope are asked */
    GUCEF::CORE::CString roomTurnPrefix;    /**< how the turns of the account in rooms start: CWipeService::RoomTurnPrefix() */
    bool volatileEnd;                       /**< the end of volatile mode: answers still being made for the account are not posted */

    SWipeSubject( void ) : accountId(), senderName(), privateKey(), scope(), roomTurnPrefix(), volatileEnd( false ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  What a wipe needs of a bot: it forgets what it keeps of the account in memory. Called on the thread that pulses the
 *  application.
 */
class IWipeParticipant
{
    public:

    virtual ~IWipeParticipant() {}

    /**
     *  Forgets the account: its private conversations, its turns in the conversations of rooms (those that start with
     *  SWipeSubject::roomTurnPrefix), what waits, usage, and the background tasks it owns. Files of the session store
     *  are not deleted here: CWipeService does that. Only called for the bots of the account scope of the subject.
     *  @param removedTurns  per session key (CWipeService::SessionKeyOf()) the turns removed from memory
     */
    virtual void ForgetAccount( const SWipeSubject& subject, std::map< GUCEF::CORE::CString, GUCEF::UInt32 >& removedTurns, SWipeReport& report ) = 0;

    /** The account entered or left volatile mode: what the bot keeps of it on disk is rewritten. Called on the thread that pulses */
    virtual void OnVolatileChanged( const GUCEF::CORE::CString& accountId, bool on ) { (void) accountId; (void) on; }
};

/*-------------------------------------------------------------------------*/

struct SWipeSettings
{
    bool enabled;                       /**< false: the commands are not there */
    GUCEF::UInt32 confirmSeconds;       /**< how long a code of !wipe voiceprint is valid */
    GUCEF::CORE::CString adminAccount;  /**< the account of the server administration: never wiped (nor that of a server part) */
    GUCEF::UInt32 cooldownSeconds;      /**< after a wipe that ran on the thread pool, the next one of the account waits this long */

    SWipeSettings( void ) : enabled( true ), confirmSeconds( 120 ), adminAccount( "hub-admin" ), cooldownSeconds( 30 ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  "!wipe" (also "!forgetme"): a person has the hub forget everything of their account, at once. Only in a private
 *  chat with a bot (in a room the bot says so and does nothing), only for the account of the sender as the chat server
 *  vouches for it, never for a bot of the hub or the administration account. One wipe per account at a time; a
 *  repeat while it runs is ignored, and other messages of the account wait for its report. A wipe that runs on the
 *  thread pool (a session store or a server part) is followed by SWipeSettings::cooldownSeconds before the next one.
 *
 *  It removes, in every bot of the hub: the private conversations of the account, its turns in the conversations of
 *  rooms (with the answers to them), what waits, its usage and its background tasks; the files of the session store
 *  of those conversations; and, with a CMatrixWiper, on the Matrix server: the messages the bots posted for the
 *  account and its own messages (redacted), its uploads and the pictures made for it (deleted), and its private chats
 *  with the bots (purged, this one last, after the report).
 *
 *  The voiceprint is not removed by "!wipe"; the report says when there is one. "!wipe voiceprint" asks for
 *  "!wipe voiceprint confirm CODE" within SWipeSettings::confirmSeconds, with a random code per request; any other
 *  message of the account cancels the request.
 */
class CWipeService
{
    public:

    /**
     *  @param sessions  the session store of the bots; empty: conversations are kept in memory only
     *  @param speaker   the speaker verification with the voiceprints; empty: none
     *  @param matrix    the Matrix part; GUCEF_NULL: the hub memory only. Not owned; has to outlive the service
     */
    CWipeService( const SWipeSettings& settings                            ,
                  const GUCEF::AGENTIC::CIAgentSessionStorePtr& sessions   ,
                  const TSpeakerGatePtr& speaker                           ,
                  CMatrixWiper* matrix                                     ,
                  const GUCEF::CORE::CString& threadPoolName               );

    virtual ~CWipeService();

    /**
     *  A bot of the hub: it forgets what the hub forgets, and its backend reaches the chat server for it.
     *  @param scope  the account scope of the backend (CScopedChatBackend): the wipe of an account reaches the chat
     *                server through the bots of its own backend only
     */
    void AddParticipant( IWipeParticipant* participant, const GUCEF::CORE::CString& nick, IChatBackend* backend,
                         const GUCEF::CORE::CString& scope = GUCEF::CORE::CString::Empty );

    /**
     *  The Matrix part of the backend with that account scope: a wipe of an account of that scope removes what the
     *  server keeps through it, with the account id the backend knows. The part of the empty scope is the one given to
     *  the constructor and to SetVolatile(). Not owned; they have to outlive the service
     *  @param matrix  may be NULL: only the index
     *  @param index   may be NULL
     */
    void AddServerPart( const GUCEF::CORE::CString& scope, CMatrixWiper* matrix, CMatrixEventIndex* index );

    /**
     *  Every message a bot gets goes here first, on the thread that pulses the application.
     *  @return true when it was a wipe command and is handled: the bot does nothing else with it
     */
    bool HandleMessage( const SChatMessage& message, IChatBackend& backend );

    /**
     *  Turns on "!volatile": a person puts their account in volatile mode ahead of time (see CVolatileAccounts), and
     *  ends it with "!volatile off", after the idle time of the accounts, or at EndVolatileOnShutdown(). Ending it
     *  makes the bots forget the account, redacts on the Matrix server what the bots posted for it and what it said
     *  while the mode was on (ids kept in memory by the event index), and deletes the pictures. A normal wipe of such
     *  an account works as for any other.
     *  @param accounts  the accounts in volatile mode; empty or not enabled: the commands are not there
     *  @param sessions  the session store that keeps the conversations of those accounts in memory; may be NULL. Not owned
     *  @param index     the event index; may be NULL. Not owned; has to outlive the service
     */
    void SetVolatile( const TVolatileAccountsPtr& accounts, CVolatileSessionStore* sessions, CMatrixEventIndex* index );

    /**
     *  Ends the volatile mode of accounts that were idle for too long, and does Pulse(); called on the thread that
     *  pulses, as often as you like
     */
    void PulseVolatile( void );

    /**
     *  What the thread pool finished that belongs on the thread that pulses: the reports of wipes without a server part,
     *  and the notices of the end of volatile mode to the bots and backends. The bots call it from their timers; as
     *  often as you like
     */
    void Pulse( void );

    /**
     *  Ends the volatile mode of every account, as far as that works within waitInMs: the bots and their backends have to
     *  be there still. Best effort: what the Matrix server refuses or does not get is reported to the person when it can be.
     */
    void EndVolatileOnShutdown( GUCEF::UInt32 waitInMs );

    /** "!volatile", "!volatile on", "!volatile off" or "!volatile status", lower case and trimmed; another "!volatile ..." as it is; empty when it is not that command */
    static GUCEF::CORE::CString VolatileCommandOf( const SChatMessage& message );

    /** The reply to "!volatile on": what the mode does and what it does not do */
    static GUCEF::CORE::CString VolatileOnText( const IChatBackend& backend, bool serverRemoval, GUCEF::UInt32 idleMinutes );

    /** Whether a wipe of the account runs */
    bool IsRunning( const GUCEF::CORE::CString& accountId ) const;

    /** Whether any wipe runs on the thread pool */
    bool HasRunningWipes( void ) const;

    /**
     *  Waits up to waitInMs for the running wipes, after asking them to stop. False when one still runs: the service
     *  is used by it and may not be destroyed then
     */
    bool Stop( GUCEF::UInt32 waitInMs );

    /** The key a bot keeps a conversation under in the session store */
    static GUCEF::CORE::CString SessionKeyOf( const GUCEF::CORE::CString& botNick, const GUCEF::CORE::CString& conversationKey );

    /**
     *  How a bot starts a turn of a person in the memory of a room, so that a wipe finds the turns of that account and
     *  of no other: "alice: " for an account the chat server vouches for whose own id (without the scope) is its name,
     *  "alice [@alice:other.example]: " with the account id for one whose name differs from its id, and
     *  "alice [unverified]: " for one the server does not vouch for. A session file with turns in the "alice: " form
     *  reads as turns of the account whose id is "alice".
     *  @param scope  the account scope of the backend (SBotSettings::accountScope)
     */
    static GUCEF::CORE::CString RoomTurnPrefix( const GUCEF::CORE::CString& scope, const GUCEF::CORE::CString& senderName,
                                                const GUCEF::CORE::CString& accountId, bool accountVerified );

    /**
     *  Removes the turns of a person from the memory of a room: each user turn with a line that starts with prefix
     *  ("alice: "), with the answers and tool turns that follow it up to the next user turn. User turns that end up next
     *  to each other are joined, and the memory starts with a user turn.
     *  @return the turns removed
     */
    static GUCEF::UInt32 RemoveTurnsOf( GUCEF::AGENTIC::TChatMessageVector& history, const GUCEF::CORE::CString& prefix );

    /** The text of the command, lower case and trimmed, when the message is one of the wipe commands; empty otherwise */
    static GUCEF::CORE::CString CommandOf( const SChatMessage& message );

    /** The session store and the Matrix part of a wipe; called on a thread of the pool */
    bool RunServerWipe( GUCEF::UInt32 jobId );

    /** The Matrix part of the end of volatile mode; called on a thread of the pool */
    bool RunVolatileEnd( GUCEF::UInt32 jobId );

    private:

    struct SParticipant
    {
        IWipeParticipant* participant;
        GUCEF::CORE::CString nick;
        IChatBackend* backend;
        GUCEF::CORE::CString scope;
    };

    /** The Matrix part of the backend of one account scope */
    struct SServerPart
    {
        GUCEF::CORE::CString scope;
        CMatrixWiper* matrix;               /**< NULL: none */
        CMatrixEventIndex* index;           /**< NULL: none */
    };

    struct SPendingVoiceprint
    {
        GUCEF::CORE::CString code;
        GUCEF::UInt64 expiresAtUnixSecs;
    };

    struct SServerJob
    {
        SWipeSubject subject;
        GUCEF::CORE::CString botNick;           /**< the bot that was asked */
        IChatBackend* backend;                  /**< its backend */
        GUCEF::CORE::CString replyTarget;       /**< the private chat it was asked in */
        GUCEF::UInt64 startedAtUnixSecs;
        bool serverPart;                        /**< false: the session store only; the report is given on the thread that pulses */
        std::map< GUCEF::CORE::CString, GUCEF::UInt32 > removedTurns;  /**< per session key, of the hub memory part */
        SWipeReport report;                     /**< with what the hub memory part removed */

        SServerJob( void ) : subject(), botNick(), backend( GUCEF_NULL ), replyTarget(), startedAtUnixSecs( 0 ), serverPart( false ), removedTurns(), report() {}
    };

    enum EVolatileEnd
    {
        VOLATILEEND_REQUESTED,      /**< "!volatile off" */
        VOLATILEEND_IDLE,
        VOLATILEEND_SHUTDOWN
    };

    /** Where a volatile account was last seen in a private chat: where the end of the mode is reported */
    struct SVolatileContext
    {
        IChatBackend* backend;
        GUCEF::CORE::CString botNick;
        GUCEF::CORE::CString replyTarget;
        GUCEF::CORE::CString senderName;

        SVolatileContext( void ) : backend( GUCEF_NULL ), botNick(), replyTarget(), senderName() {}
    };

    struct SVolatileJob
    {
        GUCEF::CORE::CString accountId;
        SVolatileContext context;
        EVolatileEnd reason;
        GUCEF::UInt32 memoryEntries;            /**< turns of the memory of the bots that were forgotten */
        GUCEF::UInt32 idleSeconds;
        bool ownsGuard;                         /**< the end of the mode set the guard of the account (m_running), not a wipe that runs */
        bool onPoolThread;                      /**< the notices to the bots and backends go to the thread that pulses */
        SWipeReport report;

        SVolatileJob( void ) : accountId(), context(), reason( VOLATILEEND_REQUESTED ), memoryEntries( 0 ), idleSeconds( 0 ), ownsGuard( false ), onPoolThread( false ), report() {}
    };

    CWipeService( const CWipeService& src );
    CWipeService& operator=( const CWipeService& src );

    bool HandleVolatileMessage( const SChatMessage& message, IChatBackend& backend );
    void HandleVolatileCommand( const SChatMessage& message, IChatBackend& backend, const GUCEF::CORE::CString& command );
    /** Forgets the hub memory part of a volatile account and ends its mode, on the Matrix server too when there is one. BeginEnding() was called */
    void EndVolatile( const GUCEF::CORE::CString& accountId, EVolatileEnd reason, bool onThisThread );
    void FinishVolatile( SVolatileJob& job );
    void NoteVolatileActivity( const SChatMessage& message, IChatBackend& backend );

    void HandleWipe( const SChatMessage& message, IChatBackend& backend, const GUCEF::CORE::CString& botNick );
    void HandleVoiceprint( const SChatMessage& message, IChatBackend& backend, const GUCEF::CORE::CString& command );
    bool IsRefusedAccount( const GUCEF::CORE::CString& accountId, GUCEF::CORE::CString& reason ) const;
    /** The subject of a wipe of the account, as the chat server gave it */
    SWipeSubject SubjectOf( const GUCEF::CORE::CString& accountId, const GUCEF::CORE::CString& senderName ) const;
    /** What the bots of the scope of the subject keep in memory; on the thread that pulses */
    void ForgetInMemory( const SWipeSubject& subject, SWipeReport& report, std::map< GUCEF::CORE::CString, GUCEF::UInt32 >& removedTurns );
    /** The files of the session store of the scope of the subject; any thread */
    void ForgetInStore( const SWipeSubject& subject, SWipeReport& report, std::map< GUCEF::CORE::CString, GUCEF::UInt32 >& removedTurns );
    /** The account scope of a conversation key: the longest scope of a participant or server part it is one of */
    GUCEF::CORE::CString ScopeOfConversation( const GUCEF::CORE::CString& conversationKey ) const;
    /** Gives the report of a wipe of the session store only; on the thread that pulses */
    void DeliverHubReport( SServerJob& job );
    /** The notices of the end of the volatile mode of the account to the bots and the backends; on the thread that pulses */
    void NotifyVolatileEnded( const GUCEF::CORE::CString& accountId );
    bool HasVoiceprint( const GUCEF::CORE::CString& accountId );
    GUCEF::CORE::CString BotNickOf( const IChatBackend& backend ) const;
    /** The account scope of a scoped account id: the longest scope of a participant or server part it starts with; empty: none */
    GUCEF::CORE::CString ScopeOf( const GUCEF::CORE::CString& accountId ) const;
    /** The server part of the scope of the account, with the account id its backend knows in rawAccountId; NULL: none */
    const SServerPart* ServerPartOf( const GUCEF::CORE::CString& accountId, GUCEF::CORE::CString& rawAccountId ) const;
    /** Whether the server part of the account can remove what the server keeps */
    bool HasServerWipe( const GUCEF::CORE::CString& accountId ) const;
    SServerPart& ServerPartForScope( const GUCEF::CORE::CString& scope );
    /** The bots of the backend of the scope, by nick */
    void BotsOfScope( const GUCEF::CORE::CString& scope, std::vector< std::pair< GUCEF::CORE::CString, IChatBackend* > >& bots, GUCEF::CORE::CString::StringVector& botNicks ) const;
    void Finish( const GUCEF::CORE::CString& accountId );
    static GUCEF::CORE::CString NewCode( void );
    static GUCEF::UInt64 NowUnixSecs( void );
    static void Reply( IChatBackend& backend, const SChatMessage& to, const GUCEF::CORE::CString& text );

    SWipeSettings m_settings;
    TVolatileAccountsPtr m_volatile;
    CVolatileSessionStore* m_volatileSessions;                  /**< not owned */
    std::vector< SServerPart > m_serverParts;                   /**< per account scope; set up before the bots start */
    std::map< GUCEF::CORE::CString, SVolatileContext > m_volatileContexts;  /**< per account, lower case, on the thread that pulses */
    GUCEF::UInt64 m_volatileCheckedAtSecs;
    GUCEF::AGENTIC::CIAgentSessionStorePtr m_sessions;
    TSpeakerGatePtr m_speaker;
    GUCEF::CORE::CString m_threadPoolName;
    std::vector< SParticipant > m_participants;
    std::map< GUCEF::CORE::CString, SPendingVoiceprint > m_pendingVoiceprints;     /**< per account, on the thread that pulses */
    mutable GUCEF::MT::CMutex m_lock;           /**< guards everything below */
    std::set< GUCEF::CORE::CString > m_running; /**< the accounts with a wipe that runs, lower case */
    std::map< GUCEF::UInt32, SServerJob > m_jobs;
    std::map< GUCEF::UInt32, SVolatileJob > m_volatileJobs;     /**< under m_lock */
    std::vector< SServerJob > m_hubReports;     /**< wipes of the session store only, done on the pool: reported on the thread that pulses */
    GUCEF::CORE::CString::StringVector m_volatileEndedNotices;  /**< accounts whose volatile mode ended on the pool */
    std::map< GUCEF::CORE::CString, GUCEF::UInt64 > m_wipedAtSecs;  /**< per account, lower case: when its last wipe on the pool ended */
    GUCEF::UInt32 m_nextJobId;
    GUCEF::UInt32 m_jobsRunning;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CWIPESERVICE_H ? */
