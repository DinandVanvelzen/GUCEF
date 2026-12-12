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

#include <string.h>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#include "gucefChatHub_CVolatileAccounts.h"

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

static const char* const PrivateKeyPrefix = "private:";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CVolatileAccounts                                  //
//                                                                         //
//-------------------------------------------------------------------------*/

CVolatileAccounts::CVolatileAccounts( const SVolatileSettings& settings )
    : m_lock()
    , m_settings( settings )
    , m_idleSeconds( settings.idleMinutes * 60 )
    , m_accounts()
    , m_pinned()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CVolatileAccounts::~CVolatileAccounts()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

UInt64
CVolatileAccounts::NowSecs( void )
{
    return (UInt64) CORE::CDateTime::NowUTCDateTime().ToWallClockSecondsSinceUnixEpoch();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVolatileAccounts::KeyOf( const CORE::CString& accountId )
{
    std::string key = accountId.STL_String();
    for ( size_t i=0; i<key.size(); ++i )
        if ( key[ i ] >= 'A' && key[ i ] <= 'Z' )
            key[ i ] = (char) ( key[ i ] - 'A' + 'a' );
    return CORE::CString( key );
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::IsEnabled( void ) const
{
    return m_settings.enabled;
}

/*-------------------------------------------------------------------------*/

UInt32
CVolatileAccounts::GetIdleSeconds( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_idleSeconds;
}

/*-------------------------------------------------------------------------*/

void
CVolatileAccounts::SetIdleSeconds( UInt32 seconds )
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    m_idleSeconds = seconds;
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::IsVolatile( const CORE::CString& accountId ) const
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    MT::CScopeMutex lock( m_lock );
    return m_accounts.end() != m_accounts.find( key ) || m_pinned.end() != m_pinned.find( key );
}

/*-------------------------------------------------------------------------*/

void
CVolatileAccounts::Pin( const CORE::CString& accountId )
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    MT::CScopeMutex lock( m_lock );
    m_pinned[ key ] = true;
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::IsPinned( const CORE::CString& accountId ) const
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    MT::CScopeMutex lock( m_lock );
    return m_pinned.end() != m_pinned.find( key );
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::IsEnding( const CORE::CString& accountId ) const
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    MT::CScopeMutex lock( m_lock );
    std::map< CORE::CString, SState >::const_iterator i = m_accounts.find( key );
    return i != m_accounts.end() && (*i).second.ending;
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::Activate( const CORE::CString& accountId )
{GUCEF_TRACE;

    if ( !m_settings.enabled )
        return false;
    const CORE::CString key = KeyOf( accountId );
    const UInt64 now = NowSecs();
    MT::CScopeMutex lock( m_lock );
    if ( m_accounts.end() != m_accounts.find( key ) || m_pinned.end() != m_pinned.find( key ) )
        return false;
    SState& state = m_accounts[ key ];
    state.name = accountId;
    state.lastActiveSecs = now;
    state.ending = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::BeginEnding( const CORE::CString& accountId )
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    MT::CScopeMutex lock( m_lock );
    std::map< CORE::CString, SState >::iterator i = m_accounts.find( key );
    if ( i == m_accounts.end() || (*i).second.ending )
        return false;
    (*i).second.ending = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CVolatileAccounts::End( const CORE::CString& accountId )
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    MT::CScopeMutex lock( m_lock );
    m_accounts.erase( key );
}

/*-------------------------------------------------------------------------*/

void
CVolatileAccounts::Touch( const CORE::CString& accountId )
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    const UInt64 now = NowSecs();
    MT::CScopeMutex lock( m_lock );
    std::map< CORE::CString, SState >::iterator i = m_accounts.find( key );
    if ( i != m_accounts.end() )
        (*i).second.lastActiveSecs = now;
}

/*-------------------------------------------------------------------------*/

UInt32
CVolatileAccounts::GetIdleSecondsOf( const CORE::CString& accountId ) const
{GUCEF_TRACE;

    const CORE::CString key = KeyOf( accountId );
    const UInt64 now = NowSecs();
    MT::CScopeMutex lock( m_lock );
    std::map< CORE::CString, SState >::const_iterator i = m_accounts.find( key );
    if ( i == m_accounts.end() || now <= (*i).second.lastActiveSecs )
        return 0;
    return (UInt32) ( now - (*i).second.lastActiveSecs );
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CVolatileAccounts::TakeIdle( void )
{GUCEF_TRACE;

    CORE::CString::StringVector idle;
    const UInt64 now = NowSecs();
    MT::CScopeMutex lock( m_lock );
    if ( 0 == m_idleSeconds )
        return idle;
    for ( std::map< CORE::CString, SState >::iterator i = m_accounts.begin(); i != m_accounts.end(); ++i )
    {
        SState& state = (*i).second;
        if ( !state.ending && now >= state.lastActiveSecs + m_idleSeconds )
        {
            state.ending = true;
            idle.push_back( state.name );
        }
    }
    return idle;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
CVolatileAccounts::List( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector accounts;
    MT::CScopeMutex lock( m_lock );
    for ( std::map< CORE::CString, SState >::const_iterator i = m_accounts.begin(); i != m_accounts.end(); ++i )
        accounts.push_back( (*i).second.name );
    return accounts;
}

/*-------------------------------------------------------------------------*/

bool
CVolatileAccounts::IsMemoryOnly( const CORE::CString& owner ) const
{
    return IsVolatile( owner );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION: CVolatileSessionStore                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CVolatileSessionStore::CVolatileSessionStore( const AGENTIC::CIAgentSessionStorePtr& behind, const TVolatileAccountsPtr& accounts )
    : AGENTIC::CIAgentSessionStore()
    , m_lock()
    , m_behind( behind )
    , m_accounts( accounts )
    , m_memory()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CVolatileSessionStore::~CVolatileSessionStore()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CVolatileSessionStore::PrivateAccountOf( const CORE::CString& sessionKey )
{
    const std::string key = sessionKey.STL_String();
    const size_t newline = key.find( '\n' );
    if ( std::string::npos == newline )
        return CORE::CString::Empty;
    const std::string conversation = key.substr( newline + 1 );
    if ( 0 != conversation.compare( 0, strlen( PrivateKeyPrefix ), PrivateKeyPrefix ) )
        return CORE::CString::Empty;
    return CORE::CString( conversation.substr( strlen( PrivateKeyPrefix ) ) );
}

/*-------------------------------------------------------------------------*/

bool
CVolatileSessionStore::Load( const CORE::CString& sessionKey, AGENTIC::TChatMessageVector& messages )
{GUCEF_TRACE;

    const CORE::CString account = PrivateAccountOf( sessionKey );
    if ( account.IsNULLOrEmpty() || m_accounts.IsNULL() || !m_accounts->IsVolatile( account ) )
        return m_behind.IsNULL() ? ( messages.clear(), true ) : m_behind->Load( sessionKey, messages );
    {
        MT::CScopeMutex lock( m_lock );
        std::map< CORE::CString, AGENTIC::TChatMessageVector >::const_iterator i = m_memory.find( sessionKey );
        if ( i != m_memory.end() )
        {
            messages = (*i).second;
            return true;
        }
    }
    // what was kept before the mode was turned on is read, so the conversation goes on; it is not changed
    if ( m_behind.IsNULL() )
    {
        messages.clear();
        return true;
    }
    return m_behind->Load( sessionKey, messages );
}

/*-------------------------------------------------------------------------*/

bool
CVolatileSessionStore::Save( const CORE::CString& sessionKey, const AGENTIC::TChatMessageVector& messages )
{GUCEF_TRACE;

    const CORE::CString account = PrivateAccountOf( sessionKey );
    if ( account.IsNULLOrEmpty() || m_accounts.IsNULL() || !m_accounts->IsVolatile( account ) )
        return m_behind.IsNULL() ? true : m_behind->Save( sessionKey, messages );
    {
        MT::CScopeMutex lock( m_lock );
        if ( messages.empty() )
            m_memory.erase( sessionKey );
        else
            m_memory[ sessionKey ] = messages;
    }
    // removing what is kept is always allowed: that is what a wipe does
    if ( messages.empty() && !m_behind.IsNULL() )
        return m_behind->Save( sessionKey, messages );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CVolatileSessionStore::ListKeys( CORE::CString::StringVector& sessionKeys )
{GUCEF_TRACE;

    return m_behind.IsNULL() ? true : m_behind->ListKeys( sessionKeys );
}

/*-------------------------------------------------------------------------*/

UInt32
CVolatileSessionStore::DropAccount( const CORE::CString& accountId )
{GUCEF_TRACE;

    const CORE::CString wanted = CVolatileAccounts::KeyOf( accountId );
    UInt32 dropped = 0;
    MT::CScopeMutex lock( m_lock );
    for ( std::map< CORE::CString, AGENTIC::TChatMessageVector >::iterator i = m_memory.begin(); i != m_memory.end(); )
    {
        if ( CVolatileAccounts::KeyOf( PrivateAccountOf( (*i).first ) ) == wanted )
        {
            m_memory.erase( i++ );
            ++dropped;
        }
        else
        {
            ++i;
        }
    }
    return dropped;
}

/*-------------------------------------------------------------------------*/

UInt32
CVolatileSessionStore::GetMemoryCount( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_memory.size();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
