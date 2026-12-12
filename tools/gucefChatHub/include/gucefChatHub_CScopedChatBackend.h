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

#ifndef GUCEF_CHATHUB_CSCOPEDCHATBACKEND_H
#define GUCEF_CHATHUB_CSCOPEDCHATBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefChatHub_IChatBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/*
 *  Account scopes. Every backend of the hub has a scope: the prefix of its account ids and conversation keys as the
 *  rest of the hub sees them, so that the same account name on two backends is two accounts. The scoped id of account
 *  "alice" of backend scope "web" is "web/alice"; the private conversation key "private:alice" becomes
 *  "private:web/alice" (it stays "private:" + the account id); another conversation key "#family" becomes
 *  "web/#family". The empty scope leaves ids as they are: the backend of a configuration with one backend.
 */

/** The separator of scope and id */
static const char AccountScopeSeparator = '/';

/** Whether the name can be a scope: letters, digits, '-' and '_', at most 32 */
bool IsValidAccountScope( const GUCEF::CORE::CString& scope );

/** The account id as the hub sees it */
GUCEF::CORE::CString ScopedAccountId( const GUCEF::CORE::CString& scope, const GUCEF::CORE::CString& accountId );

/** The conversation key as the hub sees it */
GUCEF::CORE::CString ScopedConversationKey( const GUCEF::CORE::CString& scope, const GUCEF::CORE::CString& conversationKey );

/**
 *  The account id as the backend of the scope knows it.
 *  @return false when the id is not one of the scope (for the empty scope: never)
 */
bool UnscopedAccountId( const GUCEF::CORE::CString& scope, const GUCEF::CORE::CString& scopedId, GUCEF::CORE::CString& accountId );

/** UnscopedAccountId() for a conversation key */
bool UnscopedConversationKey( const GUCEF::CORE::CString& scope, const GUCEF::CORE::CString& scopedKey, GUCEF::CORE::CString& conversationKey );

/**
 *  Whether an account is in a list of the configuration (the users of a tool source, of tasks), case ignored: "*" is
 *  everybody; "scope/*" every account of that backend; "scope/name" and a bare "name" are compared with the scoped id,
 *  so a bare name is an account of the backend with the empty scope only
 */
bool AccountListMatches( const GUCEF::CORE::CString::StringVector& list, const GUCEF::CORE::CString& scopedAccountId );

/**
 *  Whether an account id or conversation key of the backend with the empty scope looks like one of another scope
 *  ("irc/alice", "private:irc/alice" with "irc" among otherScopes), case ignored: the rest of the hub would take it for
 *  an account of that backend
 */
bool CollidesWithScopes( const GUCEF::CORE::CString::StringVector& otherScopes, const GUCEF::CORE::CString& id );

/** AccountListMatches() for one entry of a list */
bool AccountMatches( const GUCEF::CORE::CString& entry, const GUCEF::CORE::CString& scopedAccountId );

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A backend as one of several: it hands the bot the account ids and conversation keys of its scope, and gives the
 *  backend its own ids back where it gets an account (WipeAccountData(), OnAccountVolatileChanged(), the calls of
 *  AnswerCall() and EndCall()). Reply targets, room ids, event ids and call ids are the backend's own and pass as they
 *  are. Owns the backend it wraps.
 *
 *  The backend with the empty scope passes ids as they are; it drops a message or call whose account id or
 *  conversation key starts with the scope of another backend and the separator, as that would be an account of the
 *  other backend to the rest of the hub (SetOtherScopes()).
 */
class CScopedChatBackend : public IChatBackend ,
                           public IChatBackendSink
{
    public:

    /** @param backend  owned from now on */
    CScopedChatBackend( IChatBackend* backend, const GUCEF::CORE::CString& scope );

    virtual ~CScopedChatBackend();

    /** The scopes of the other backends of the hub: what the backend with the empty scope may not give as an id */
    void SetOtherScopes( const GUCEF::CORE::CString::StringVector& scopes );

    const GUCEF::CORE::CString& GetScope( void ) const;

    IChatBackend* GetInner( void ) const;

    virtual void SetSink( IChatBackendSink* sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( const GUCEF::CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReady( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Pulse( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendReply( const GUCEF::CORE::CString& replyTarget, EChatScope scope, const GUCEF::CORE::CString& addressee, const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendImage( const GUCEF::CORE::CString& replyTarget, const GUCEF::CORE::CString& mimeType, const GUCEF::CORE::CDynamicBuffer& bytes, const GUCEF::CORE::CString& description, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendTyping( const GUCEF::CORE::CString& replyTarget, bool active ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool FetchAudio( const SChatAudio& audio, GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SupportsCalls( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void AnswerCall( const SChatCall& call, const GUCEF::CORE::CString& answerSdp ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void EndCall( const SChatCall& call, bool wasAnswered, const GUCEF::CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString GetSystemName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString GetRoomLabel( const GUCEF::CORE::CString& room ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ShowsPlainTextOnly( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SupportsServerWipe( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool RedactOwnEvent( const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CString& eventId, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendTextNow( const GUCEF::CORE::CString& replyTarget, const GUCEF::CORE::CString& text, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsPrivateChat( const GUCEF::CORE::CString& roomId ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::UInt32 WipeAccountData( const GUCEF::CORE::CString& accountId ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnAccountVolatileChanged( const GUCEF::CORE::CString& accountId, bool isVolatile ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void GetVolatileAccountsByConfiguration( GUCEF::CORE::CString::StringVector& accountIds ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnChatConnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatDisconnected( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatMessage( const SChatMessage& message ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatCall( const SChatCall& call ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void OnChatCallEnded( const GUCEF::CORE::CString& callId ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CScopedChatBackend( const CScopedChatBackend& src );
    CScopedChatBackend& operator=( const CScopedChatBackend& src );

    /** Whether an id of the backend would look like one of another scope */
    bool CollidesWithOtherScope( const GUCEF::CORE::CString& id ) const;
    SChatCall Unscoped( const SChatCall& call ) const;

    IChatBackend* m_backend;
    IChatBackendSink* m_sink;
    GUCEF::CORE::CString m_scope;
    GUCEF::CORE::CString::StringVector m_otherScopes;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CSCOPEDCHATBACKEND_H ? */
