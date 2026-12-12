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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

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
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const char* const PrivateKeyPrefix = "private:";
static const size_t PrivateKeyPrefixLength = 8;

/*-------------------------------------------------------------------------*/

static bool
StartsWith( const std::string& text, const std::string& start )
{
    return text.size() >= start.size() && 0 == text.compare( 0, start.size(), start );
}

/*-------------------------------------------------------------------------*/

static std::string
LowerAscii( const std::string& text )
{
    std::string lower( text );
    for ( size_t i=0; i<lower.size(); ++i )
    {
        if ( lower[ i ] >= 'A' && lower[ i ] <= 'Z' )
            lower[ i ] = (char) ( lower[ i ] - 'A' + 'a' );
    }
    return lower;
}

/*-------------------------------------------------------------------------*/

bool
IsValidAccountScope( const CORE::CString& scope )
{GUCEF_TRACE;

    const std::string text = scope.STL_String();
    if ( text.empty() || text.size() > 32 )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
    {
        const char c = text[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '_' == c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ScopedAccountId( const CORE::CString& scope, const CORE::CString& accountId )
{GUCEF_TRACE;

    if ( scope.IsNULLOrEmpty() || accountId.IsNULLOrEmpty() )
        return accountId;
    return scope + AccountScopeSeparator + accountId;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ScopedConversationKey( const CORE::CString& scope, const CORE::CString& conversationKey )
{GUCEF_TRACE;

    if ( scope.IsNULLOrEmpty() || conversationKey.IsNULLOrEmpty() )
        return conversationKey;
    const std::string key = conversationKey.STL_String();
    if ( StartsWith( key, PrivateKeyPrefix ) )
        return CORE::CString( PrivateKeyPrefix ) + ScopedAccountId( scope, CORE::CString( key.substr( PrivateKeyPrefixLength ) ) );
    return scope + AccountScopeSeparator + conversationKey;
}

/*-------------------------------------------------------------------------*/

bool
UnscopedAccountId( const CORE::CString& scope, const CORE::CString& scopedId, CORE::CString& accountId )
{GUCEF_TRACE;

    if ( scope.IsNULLOrEmpty() )
    {
        accountId = scopedId;
        return true;
    }
    const std::string prefix = scope.STL_String() + AccountScopeSeparator;
    const std::string id = scopedId.STL_String();
    if ( !StartsWith( id, prefix ) )
        return false;
    accountId = id.substr( prefix.size() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
UnscopedConversationKey( const CORE::CString& scope, const CORE::CString& scopedKey, CORE::CString& conversationKey )
{GUCEF_TRACE;

    if ( scope.IsNULLOrEmpty() )
    {
        conversationKey = scopedKey;
        return true;
    }
    const std::string key = scopedKey.STL_String();
    if ( StartsWith( key, PrivateKeyPrefix ) )
    {
        CORE::CString account;
        if ( !UnscopedAccountId( scope, CORE::CString( key.substr( PrivateKeyPrefixLength ) ), account ) )
            return false;
        conversationKey = CORE::CString( PrivateKeyPrefix ) + account;
        return true;
    }
    return UnscopedAccountId( scope, scopedKey, conversationKey );
}

/*-------------------------------------------------------------------------*/

bool
AccountMatches( const CORE::CString& listEntry, const CORE::CString& scopedAccountId )
{GUCEF_TRACE;

    const std::string account = LowerAscii( scopedAccountId.STL_String() );
    const std::string entry = LowerAscii( listEntry.STL_String() );
    if ( "*" == entry || entry == account )
        return true;
    // "scope/*": every account of that backend
    return entry.size() > 2 && '*' == entry[ entry.size() - 1 ] && AccountScopeSeparator == entry[ entry.size() - 2 ] &&
           account.size() > entry.size() - 1 && StartsWith( account, entry.substr( 0, entry.size() - 1 ) );
}

/*-------------------------------------------------------------------------*/

bool
AccountListMatches( const CORE::CString::StringVector& list, const CORE::CString& scopedAccountId )
{GUCEF_TRACE;

    for ( size_t i=0; i<list.size(); ++i )
    {
        if ( AccountMatches( list[ i ], scopedAccountId ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CScopedChatBackend::CScopedChatBackend( IChatBackend* backend, const CORE::CString& scope )
    : IChatBackend()
    , IChatBackendSink()
    , m_backend( backend )
    , m_sink( GUCEF_NULL )
    , m_scope( scope )
    , m_otherScopes()
{GUCEF_TRACE;

    m_backend->SetSink( this );
}

/*-------------------------------------------------------------------------*/

CScopedChatBackend::~CScopedChatBackend()
{GUCEF_TRACE;

    m_backend->SetSink( GUCEF_NULL );
    GUCEF_DELETE m_backend;
    m_backend = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::SetOtherScopes( const CORE::CString::StringVector& scopes )
{GUCEF_TRACE;

    m_otherScopes = scopes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CScopedChatBackend::GetScope( void ) const
{GUCEF_TRACE;

    return m_scope;
}

/*-------------------------------------------------------------------------*/

IChatBackend*
CScopedChatBackend::GetInner( void ) const
{GUCEF_TRACE;

    return m_backend;
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::CollidesWithOtherScope( const CORE::CString& id ) const
{GUCEF_TRACE;

    return m_scope.IsNULLOrEmpty() && CollidesWithScopes( m_otherScopes, id );
}

/*-------------------------------------------------------------------------*/

bool
CollidesWithScopes( const CORE::CString::StringVector& otherScopes, const CORE::CString& id )
{GUCEF_TRACE;

    std::string text = LowerAscii( id.STL_String() );
    if ( StartsWith( text, PrivateKeyPrefix ) )
        text = text.substr( PrivateKeyPrefixLength );
    for ( size_t i=0; i<otherScopes.size(); ++i )
    {
        if ( StartsWith( text, LowerAscii( otherScopes[ i ].STL_String() ) + AccountScopeSeparator ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

SChatCall
CScopedChatBackend::Unscoped( const SChatCall& call ) const
{GUCEF_TRACE;

    SChatCall own( call );
    UnscopedAccountId( m_scope, call.accountId, own.accountId );
    UnscopedConversationKey( m_scope, call.conversationKey, own.conversationKey );
    return own;
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::SetSink( IChatBackendSink* sink )
{GUCEF_TRACE;

    m_sink = sink;
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::Connect( void )
{GUCEF_TRACE;

    return m_backend->Connect();
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::Disconnect( const CORE::CString& reason )
{GUCEF_TRACE;

    m_backend->Disconnect( reason );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::IsReady( void ) const
{GUCEF_TRACE;

    return m_backend->IsReady();
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::Pulse( void )
{GUCEF_TRACE;

    m_backend->Pulse();
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::SendReply( const CORE::CString& replyTarget, EChatScope scope, const CORE::CString& addressee, const CORE::CString& text, const CORE::CString& forAccount )
{GUCEF_TRACE;

    // the backend knows its accounts without the scope; one of another scope is not one of its own
    CORE::CString account;
    if ( !UnscopedAccountId( m_scope, forAccount, account ) )
        account = CORE::CString::Empty;
    m_backend->SendReply( replyTarget, scope, addressee, text, account );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::SendImage( const CORE::CString& replyTarget, const CORE::CString& mimeType, const CORE::CDynamicBuffer& bytes, const CORE::CString& description, const CORE::CString& forAccount )
{GUCEF_TRACE;

    CORE::CString account;
    if ( !UnscopedAccountId( m_scope, forAccount, account ) )
        account = CORE::CString::Empty;
    return m_backend->SendImage( replyTarget, mimeType, bytes, description, account );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::SendTyping( const CORE::CString& replyTarget, bool active )
{GUCEF_TRACE;

    m_backend->SendTyping( replyTarget, active );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::FetchAudio( const SChatAudio& audio, CORE::CDynamicBuffer& bytes, CORE::CString& error )
{GUCEF_TRACE;

    return m_backend->FetchAudio( audio, bytes, error );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::SupportsCalls( void ) const
{GUCEF_TRACE;

    return m_backend->SupportsCalls();
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::AnswerCall( const SChatCall& call, const CORE::CString& answerSdp )
{GUCEF_TRACE;

    m_backend->AnswerCall( Unscoped( call ), answerSdp );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::EndCall( const SChatCall& call, bool wasAnswered, const CORE::CString& reason )
{GUCEF_TRACE;

    m_backend->EndCall( Unscoped( call ), wasAnswered, reason );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CScopedChatBackend::GetSystemName( void ) const
{GUCEF_TRACE;

    return m_backend->GetSystemName();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CScopedChatBackend::GetRoomLabel( const CORE::CString& room ) const
{GUCEF_TRACE;

    return m_backend->GetRoomLabel( room );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::ShowsPlainTextOnly( void ) const
{GUCEF_TRACE;

    return m_backend->ShowsPlainTextOnly();
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::SupportsServerWipe( void ) const
{GUCEF_TRACE;

    return m_backend->SupportsServerWipe();
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::RedactOwnEvent( const CORE::CString& roomId, const CORE::CString& eventId, CORE::CString& error )
{GUCEF_TRACE;

    return m_backend->RedactOwnEvent( roomId, eventId, error );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::SendTextNow( const CORE::CString& replyTarget, const CORE::CString& text, CORE::CString& error )
{GUCEF_TRACE;

    return m_backend->SendTextNow( replyTarget, text, error );
}

/*-------------------------------------------------------------------------*/

bool
CScopedChatBackend::IsPrivateChat( const CORE::CString& roomId ) const
{GUCEF_TRACE;

    return m_backend->IsPrivateChat( roomId );
}

/*-------------------------------------------------------------------------*/

UInt32
CScopedChatBackend::WipeAccountData( const CORE::CString& accountId )
{GUCEF_TRACE;

    CORE::CString own;
    if ( !UnscopedAccountId( m_scope, accountId, own ) )
        return 0;
    return m_backend->WipeAccountData( own );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::OnAccountVolatileChanged( const CORE::CString& accountId, bool isVolatile )
{GUCEF_TRACE;

    CORE::CString own;
    if ( UnscopedAccountId( m_scope, accountId, own ) )
        m_backend->OnAccountVolatileChanged( own, isVolatile );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::GetVolatileAccountsByConfiguration( CORE::CString::StringVector& accountIds ) const
{GUCEF_TRACE;

    CORE::CString::StringVector own;
    m_backend->GetVolatileAccountsByConfiguration( own );
    for ( size_t i=0; i<own.size(); ++i )
        accountIds.push_back( ScopedAccountId( m_scope, own[ i ] ) );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::OnChatConnected( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sink )
        m_sink->OnChatConnected();
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::OnChatDisconnected( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sink )
        m_sink->OnChatDisconnected();
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::OnChatMessage( const SChatMessage& message )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sink )
        return;
    if ( CollidesWithOtherScope( message.accountId ) || CollidesWithOtherScope( message.conversationKey ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: A message of the " + m_backend->GetSystemName() +
                           " backend is dropped: its account or conversation looks like one of another backend" );
        return;
    }
    if ( m_scope.IsNULLOrEmpty() )
    {
        m_sink->OnChatMessage( message );
        return;
    }
    SChatMessage scoped( message );
    scoped.accountId = ScopedAccountId( m_scope, message.accountId );
    scoped.conversationKey = ScopedConversationKey( m_scope, message.conversationKey );
    m_sink->OnChatMessage( scoped );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::OnChatCall( const SChatCall& call )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sink )
        return;
    if ( CollidesWithOtherScope( call.accountId ) || CollidesWithOtherScope( call.conversationKey ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefChatHub: A call of the " + m_backend->GetSystemName() +
                           " backend is refused: its account looks like one of another backend" );
        m_backend->EndCall( call, false, "user_busy" );
        return;
    }
    SChatCall scoped( call );
    scoped.accountId = ScopedAccountId( m_scope, call.accountId );
    scoped.conversationKey = ScopedConversationKey( m_scope, call.conversationKey );
    m_sink->OnChatCall( scoped );
}

/*-------------------------------------------------------------------------*/

void
CScopedChatBackend::OnChatCallEnded( const CORE::CString& callId )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sink )
        m_sink->OnChatCallEnded( callId );
}

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/
