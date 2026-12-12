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

#ifndef GUCEF_CHATHUB_CMATRIXWIPER_H
#define GUCEF_CHATHUB_CMATRIXWIPER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <set>
#include <vector>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "gucefCORE_CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#include "gucefChatHub_IChatBackend.h"
#include "gucefChatHub_CWipeService.h"
#include "gucefChatHub_CVolatileAccounts.h"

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

/** A message a bot posted on the Matrix server in answer to an account: ids only, never text */
struct SMatrixPostedEvent
{
    GUCEF::CORE::CString account;       /**< the account it answered, as SChatMessage::accountId */
    GUCEF::CORE::CString bot;           /**< the nick of the bot that posted it */
    GUCEF::CORE::CString roomId;
    GUCEF::CORE::CString eventId;
    GUCEF::CORE::CString mediaUri;      /**< the mxc:// address of the picture of an m.image; empty: none */
    GUCEF::UInt64 atUnixSecs;
    bool ownMessage;                    /**< a message of the account itself, not of a bot: only for accounts in volatile mode, in memory only */

    SMatrixPostedEvent( void ) : account(), bot(), roomId(), eventId(), mediaUri(), atUnixSecs( 0 ), ownMessage( false ) {}
};
typedef std::vector< SMatrixPostedEvent > TMatrixPostedEventVector;

/*-------------------------------------------------------------------------*/

/**
 *  The ids of the messages the bots of the hub posted per account, so that a wipe of the account can redact them. One
 *  index is shared by the Matrix backends of the hub; all calls may come from any thread.
 *
 *  The file holds one line per message: account, bot, room, event and media address separated by tabs, and the time.
 *  It is written atomically and restricted to the user of the process, at most once per SaveIntervalSecs while
 *  messages are recorded and at Flush(). The oldest entries go first beyond MaxPerAccount for an account and
 *  MaxEntries in all.
 *
 *  Messages for an account in volatile mode (SetVolatileAccounts()) are kept in memory only: never in the file, and
 *  not in the count of GetCount() of the file. The messages of such an account itself are recorded with
 *  RecordOwn(), also in memory only, so that the end of volatile mode can redact them.
 */
class CMatrixEventIndex
{
    public:

    static const GUCEF::UInt32 MaxPerAccount;       /**< 2000: messages the bots posted for one account */
    static const GUCEF::UInt32 MaxOwnPerAccount;    /**< 5000: messages of one account itself in volatile mode, kept apart */
    static const GUCEF::UInt32 MaxEntries;          /**< 20000 */
    static const GUCEF::UInt32 SaveIntervalSecs;    /**< 10 */

    /** @param path  the file; empty: in memory only */
    explicit CMatrixEventIndex( const GUCEF::CORE::CString& path );
    ~CMatrixEventIndex();

    /** Reads the file; true when there is none yet */
    bool Load( void );

    /** Adds a message; one with a tab or a line break in an id, or without an account, room or event, is left out */
    void Record( const SMatrixPostedEvent& entry );

    /** The messages posted for an account, oldest first: those of the file and those of volatile mode, not its own messages */
    TMatrixPostedEventVector EntriesOf( const GUCEF::CORE::CString& account ) const;

    /** Which accounts are in volatile mode. Not owned by the index; an empty pointer: none */
    void SetVolatileAccounts( const TVolatileAccountsPtr& accounts );

    /**
     *  The account scope of the backend the index belongs to (CScopedChatBackend): the index keeps the account ids of
     *  its backend, the volatile accounts are kept by their scoped ids. Default empty: the ids are the same
     */
    void SetAccountScope( const GUCEF::CORE::CString& scope );

    /**
     *  Notes a message of the account itself; left out unless the account is in volatile mode or ending. Repeats are
     *  left out; beyond MaxOwnPerAccount the oldest goes
     */
    void RecordOwn( const GUCEF::CORE::CString& account, const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CString& eventId );

    /** What is kept in memory only for the account: the messages the bots posted (ownMessage false) or its own */
    TMatrixPostedEventVector VolatileEntriesOf( const GUCEF::CORE::CString& account, bool ownMessages ) const;

    /** Forgets the messages of the account itself. @return how many */
    GUCEF::UInt32 RemoveOwn( const GUCEF::CORE::CString& account );

    /** Forgets messages by room and event id. @return how many were forgotten */
    GUCEF::UInt32 Remove( const TMatrixPostedEventVector& entries );

    /** Forgets the messages of an account in these rooms */
    GUCEF::UInt32 RemoveRooms( const GUCEF::CORE::CString& account, const std::set< GUCEF::CORE::CString >& roomIds );

    GUCEF::UInt32 GetCount( void ) const;

    /** Writes what changed since the last write. False when the file cannot be written */
    bool Flush( void );

    private:

    CMatrixEventIndex( const CMatrixEventIndex& src );
    CMatrixEventIndex& operator=( const CMatrixEventIndex& src );

    bool SaveLocked( void );
    bool IsVolatileAccount( const GUCEF::CORE::CString& account ) const;
    void TrimLocked( const GUCEF::CORE::CString& account );

    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::CORE::CString m_path;
    TMatrixPostedEventVector m_entries;         /**< oldest first */
    TMatrixPostedEventVector m_volatileEntries; /**< oldest first; never written */
    TVolatileAccountsPtr m_volatile;
    GUCEF::CORE::CString m_accountScope;
    bool m_dirty;
    GUCEF::UInt64 m_savedAtUnixSecs;
};

/*-------------------------------------------------------------------------*/

struct SMatrixWipeSettings
{
    GUCEF::CORE::CString homeserverUrl;     /**< the client and admin API of the server, cluster internal: the admin API is not routed to the outside */
    GUCEF::CORE::CString serverName;
    GUCEF::CORE::CString adminAccount;      /**< a server administrator, used for the admin API only */
    GUCEF::CORE::CString adminPassword;     /**< its token comes from a login and is kept in memory only, never logged */
    GUCEF::UInt32 requestTimeoutInMs;
    GUCEF::UInt32 statusTimeoutInMs;        /**< how long a wipe waits for a redaction or purge the server runs in the background */
    GUCEF::UInt32 statusPollInMs;

    SMatrixWipeSettings( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  The Matrix server part of a wipe (CWipeService), through the client API as the bots and the Synapse admin API as
 *  SMatrixWipeSettings::adminAccount:
 *  - CheckAccount(): the user exists, is local, and is not a server administrator, a bot of the hub or the admin account;
 *  - the messages the bots posted for the account (CMatrixEventIndex) are redacted by the bots that posted them
 *    (PUT /_matrix/client/v3/rooms/{room}/redact/{event}/{txn});
 *  - the pictures posted for it are deleted (DELETE /_synapse/admin/v1/media/{server}/{media}), as are its own uploads
 *    (DELETE /_synapse/admin/v1/users/{user}/media, repeated until none are left);
 *  - its own messages are redacted in every room it is in (POST /_synapse/admin/v1/user/{user}/redact, followed until done);
 *  - its private chats with the bots are purged (DELETE /_synapse/admin/v2/rooms/{room} with purge, followed until done),
 *    which also removes the account from them.
 *  Every id in a path is percent-encoded. Requests that are rate limited are tried again after the time the server asks
 *  for. All calls block: make them from a worker thread.
 */
class CMatrixWiper
{
    public:

    /** @param index  the messages the bots posted; not owned, may be GUCEF_NULL */
    CMatrixWiper( const SMatrixWipeSettings& settings, CMatrixEventIndex* index );
    ~CMatrixWiper();

    /** Configured with an admin account and password */
    bool IsEnabled( void ) const;

    CMatrixEventIndex* GetIndex( void ) const;

    const SMatrixWipeSettings& GetSettings( void ) const;

    /** Makes the waits of a running wipe end */
    void RequestStop( void );

    /**
     *  Whether the account may be wiped on the server, and its user id. Refused: an account that is not a plain local
     *  part, one of botNicks or the admin account, a user the server does not know, a server administrator.
     *  @param reason  for the person
     */
    bool CheckAccount( const GUCEF::CORE::CString& accountId, const GUCEF::CORE::CString::StringVector& botNicks,
                       GUCEF::CORE::CString& userId, GUCEF::CORE::CString& reason );

    /**
     *  The private chats of the user with the bots: rooms of exactly the user and one bot, that the backend of that bot
     *  counts as a private chat. In 'bots' order of the backends: nick and backend
     */
    bool FindPrivateChats( const GUCEF::CORE::CString& userId                                            ,
                           const std::vector< std::pair< GUCEF::CORE::CString, IChatBackend* > >& bots   ,
                           std::vector< std::pair< GUCEF::CORE::CString, GUCEF::CORE::CString > >& chats ,
                           GUCEF::CORE::CString& error                                                   );

    /**
     *  Redacts the messages the bots posted for the account before 'beforeUnixSecs', except those in skipRooms, and
     *  deletes the pictures of all of them. What is done is forgotten by the index.
     *  @param volatileOnly  only those recorded in volatile mode
     */
    void RemoveBotMessages( const GUCEF::CORE::CString& accountId                                         ,
                            GUCEF::UInt64 beforeUnixSecs                                                  ,
                            const std::vector< std::pair< GUCEF::CORE::CString, IChatBackend* > >& bots   ,
                            const std::set< GUCEF::CORE::CString >& skipRooms                             ,
                            SWipeReport& report                                                           ,
                            bool volatileOnly = false                                                     );

    /**
     *  Redacts the messages of the account itself that the index noted in volatile mode (RecordOwn()), each by its
     *  event id, and forgets them: as the user, with a token of the admin API (POST /_synapse/admin/v1/users/{user}/login)
     *  that is kept in memory only, never logged, and logged out afterwards. A server that does not give such a token
     *  gets the bulk redaction of the admin API instead, per room the latest as many messages as were noted.
     *  report.chatEntries counts those the server did not refuse.
     */
    void RedactVolatileOwnMessages( const GUCEF::CORE::CString& accountId, const GUCEF::CORE::CString& userId, SWipeReport& report );

    /** Deletes what the user uploaded */
    void DeleteOwnMedia( const GUCEF::CORE::CString& userId, SWipeReport& report );

    /** Redacts the messages of the user in all rooms it is in */
    void RedactOwnMessages( const GUCEF::CORE::CString& userId, SWipeReport& report );

    /** Purges a room from the server and waits until that is done. False with the reason */
    bool PurgeRoom( const GUCEF::CORE::CString& roomId, GUCEF::CORE::CString& error );

    /** The media id of an mxc:// address of this server; empty for another server or something else */
    static GUCEF::CORE::CString LocalMediaIdOf( const GUCEF::CORE::CString& mxcUri, const GUCEF::CORE::CString& serverName );

    /** Whether an account is a plain Matrix local part: a-z, 0-9 and . _ = - / + */
    static bool IsLocalPart( const GUCEF::CORE::CString& accountId );

    private:

    CMatrixWiper( const CMatrixWiper& src );
    CMatrixWiper& operator=( const CMatrixWiper& src );

    bool EnsureAdminToken( GUCEF::CORE::CString& error );
    /** An exchange with the admin token; logs in again once when the token is refused, waits out rate limits */
    bool AdminExchange( const GUCEF::CORE::CString& method, const GUCEF::CORE::CString& path, const GUCEF::CORE::CString& jsonBody,
                        GUCEF::CORE::CDataNode& response, GUCEF::CORE::CString& error, GUCEF::Int32* status = GUCEF_NULL );
    /** An exchange of the client API with the token of a user; waits out rate limits. Neither the token nor the body is logged */
    bool UserExchange( const GUCEF::CORE::CString& token, const GUCEF::CORE::CString& method, const GUCEF::CORE::CString& path,
                       const GUCEF::CORE::CString& jsonBody, GUCEF::CORE::CString& error, GUCEF::Int32* status = GUCEF_NULL );
    /** The bulk redaction of the admin API per room: the latest as many messages of the user as the entries hold there */
    void RedactOwnInBulk( const TMatrixPostedEventVector& entries, const GUCEF::CORE::CString& userId, SWipeReport& report );
    /** Follows a task of the server (redaction, purge) until it is complete or failed */
    bool WaitForStatus( const GUCEF::CORE::CString& statusPath, GUCEF::CORE::CDataNode& final, GUCEF::CORE::CString& error );
    bool Sleep( GUCEF::UInt32 delayInMs );
    GUCEF::CORE::CString AdminToken( void ) const;

    SMatrixWipeSettings m_settings;
    CMatrixEventIndex* m_index;
    mutable GUCEF::MT::CMutex m_lock;           /**< guards the token and m_stop */
    GUCEF::CORE::CString m_adminToken;
    bool m_stop;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CMATRIXWIPER_H ? */
