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

#ifndef GUCEF_CHATHUB_CVOLATILEACCOUNTS_H
#define GUCEF_CHATHUB_CVOLATILEACCOUNTS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#include "gucefAGENTIC_CIAgentSessionStore.h"
#include "gucefAGENTIC_CDelegatedTasks.h"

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

struct SVolatileSettings
{
    bool enabled;                       /**< false: "!volatile" is not there */
    GUCEF::UInt32 idleMinutes;          /**< minutes without a message of the account after which volatile mode ends by itself; 0: never */

    SVolatileSettings( void ) : enabled( false ), idleMinutes( 30 ) {}
};

/*-------------------------------------------------------------------------*/

/**
 *  The accounts that are in volatile mode: the hub keeps nothing of them on disk. The modules that write something
 *  about an account (the session store, the event index, the delegated tasks, the voiceprint enrolment) ask this.
 *
 *  An account is on, ending (what it has is being removed: it still counts as volatile, so nothing of it reaches
 *  the disk meanwhile) or off. The state is in memory only. Every call is safe from any thread; the lock is a leaf: no
 *  other lock is taken and nothing is called while it is held.
 */
class CVolatileAccounts : public GUCEF::AGENTIC::IDelegatedTaskPersistence
{
    public:

    explicit CVolatileAccounts( const SVolatileSettings& settings );
    virtual ~CVolatileAccounts() GUCEF_VIRTUAL_OVERRIDE;

    bool IsEnabled( void ) const;

    GUCEF::UInt32 GetIdleSeconds( void ) const;
    void SetIdleSeconds( GUCEF::UInt32 seconds );

    /** On, ending or pinned: nothing of the account may be written to disk */
    bool IsVolatile( const GUCEF::CORE::CString& accountId ) const;

    /**
     *  Makes the account volatile for good, whether or not "!volatile" is enabled: the configuration of its chat system
     *  says so (IChatBackend::GetVolatileAccountsByConfiguration()). Activate(), the end of a period and idle time do
     *  not apply to it; List() and TakeIdle() leave it out
     */
    void Pin( const GUCEF::CORE::CString& accountId );

    bool IsPinned( const GUCEF::CORE::CString& accountId ) const;

    bool IsEnding( const GUCEF::CORE::CString& accountId ) const;

    /** Turns it on. False when the account is volatile already */
    bool Activate( const GUCEF::CORE::CString& accountId );

    /** On to ending. False when the account is not on or already ending */
    bool BeginEnding( const GUCEF::CORE::CString& accountId );

    /** Ends it, from on or ending */
    void End( const GUCEF::CORE::CString& accountId );

    /** The account was active now */
    void Touch( const GUCEF::CORE::CString& accountId );

    /** Seconds since the last activity; 0 for an account that is not volatile */
    GUCEF::UInt32 GetIdleSecondsOf( const GUCEF::CORE::CString& accountId ) const;

    /** Puts the accounts that were idle for GetIdleSeconds() into ending and returns them (as given to Activate()) */
    GUCEF::CORE::CString::StringVector TakeIdle( void );

    /** The accounts that are on or ending, as given to Activate() */
    GUCEF::CORE::CString::StringVector List( void ) const;

    /** The key of an account: lower case */
    static GUCEF::CORE::CString KeyOf( const GUCEF::CORE::CString& accountId );

    virtual bool IsMemoryOnly( const GUCEF::CORE::CString& owner ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    struct SState
    {
        GUCEF::CORE::CString name;      /**< as given to Activate() */
        GUCEF::UInt64 lastActiveSecs;
        bool ending;
    };

    CVolatileAccounts( const CVolatileAccounts& src );
    CVolatileAccounts& operator=( const CVolatileAccounts& src );

    static GUCEF::UInt64 NowSecs( void );

    mutable GUCEF::MT::CMutex m_lock;
    SVolatileSettings m_settings;
    GUCEF::UInt32 m_idleSeconds;
    std::map< GUCEF::CORE::CString, SState > m_accounts;
    std::map< GUCEF::CORE::CString, bool > m_pinned;
};
typedef GUCEF::CORE::CTSharedPtr< CVolatileAccounts, GUCEF::MT::CMutex > TVolatileAccountsPtr;

/*-------------------------------------------------------------------------*/

/**
 *  A session store that keeps the private conversations of volatile accounts in memory and passes everything else to
 *  the store behind it. The key of such a conversation is "bot\nprivate:account" (CWipeService::SessionKeyOf()). What
 *  the store behind it holds of a volatile account from before is read when the memory has nothing, never changed;
 *  saving a conversation without messages also removes it there, so that a wipe works. The conversations of rooms are
 *  shared by people: they go to the store behind it, and the bots leave the turns of volatile accounts out of them.
 */
class CVolatileSessionStore : public GUCEF::AGENTIC::CIAgentSessionStore
{
    public:

    /** @param behind  the store of everything that is not volatile; empty: nothing is kept for others either */
    CVolatileSessionStore( const GUCEF::AGENTIC::CIAgentSessionStorePtr& behind, const TVolatileAccountsPtr& accounts );
    virtual ~CVolatileSessionStore() GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Load( const GUCEF::CORE::CString& sessionKey, GUCEF::AGENTIC::TChatMessageVector& messages ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Save( const GUCEF::CORE::CString& sessionKey, const GUCEF::AGENTIC::TChatMessageVector& messages ) GUCEF_VIRTUAL_OVERRIDE;

    /** The keys of the store behind it only: what is in memory is not kept */
    virtual bool ListKeys( GUCEF::CORE::CString::StringVector& sessionKeys ) GUCEF_VIRTUAL_OVERRIDE;

    /** Forgets the conversations of the account that are in memory. @return how many */
    GUCEF::UInt32 DropAccount( const GUCEF::CORE::CString& accountId );

    /** How many conversations are in memory */
    GUCEF::UInt32 GetMemoryCount( void ) const;

    /** The account a session key is the private conversation of; empty for another key */
    static GUCEF::CORE::CString PrivateAccountOf( const GUCEF::CORE::CString& sessionKey );

    private:

    CVolatileSessionStore( const CVolatileSessionStore& src );
    CVolatileSessionStore& operator=( const CVolatileSessionStore& src );

    mutable GUCEF::MT::CMutex m_lock;
    GUCEF::AGENTIC::CIAgentSessionStorePtr m_behind;
    TVolatileAccountsPtr m_accounts;
    std::map< GUCEF::CORE::CString, GUCEF::AGENTIC::TChatMessageVector > m_memory;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CVOLATILEACCOUNTS_H ? */
