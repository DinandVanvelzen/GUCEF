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

#ifndef GUCEF_CHATHUB_CMATRIXBACKEND_H
#define GUCEF_CHATHUB_CMATRIXBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <deque>
#include <map>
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
#include "gucefChatHub_BotSettings.h"
#include "gucefChatHub_CMatrixWiper.h"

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

struct SMatrixSettings
{
    GUCEF::CORE::CString homeserverUrl;     /**< the client API of the server, without a trailing slash: http://synapse.matrix.svc.cluster.local:8008 */
    GUCEF::CORE::CString serverName;        /**< the part after the colon of the accounts and room aliases of the server */
    GUCEF::UInt32 syncTimeoutInMs;          /**< how long the server may hold a sync request when nothing happens: this is also the longest a stop waits */
    GUCEF::UInt32 requestTimeoutInMs;

    SMatrixSettings( void );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  A bot on a Matrix server (the client-server API v3, with the access token of a password login as the account of
 *  the bot). Two threads of the pool the backend is given run for as long as it is connected: one holds the sync
 *  request that brings in the events, the other sends what the bot says. Pulse() hands the received messages to the sink
 *  on the thread that calls it.
 *
 *  Rooms: the room of the bot and its shared rooms are joined by alias ("claude" is #claude:serverName; a value with a
 *  colon is used as it is). Every other room the bot is invited to is joined, and counts as a private chat when it has
 *  two members. Messages that were there before the bot started are not answered.
 *
 *  What counts as for the bot: everything in a private chat; everything in its room, except what mentions someone else
 *  or starts with the name of another bot; in the shared rooms a message that mentions the bot (the Matrix mention of
 *  the message, or its name at the start: "claude: ..." or "@claude ..."). A voice message (m.audio) is for the bot in
 *  its room and in a private chat.
 *
 *  Encrypted rooms cannot be read (the bot has no device keys): it says so once in the room. Pictures (SendImage())
 *  are uploaded to the media repository of the server and sent as m.image, so only to rooms that are not encrypted,
 *  which are the only ones the bot answers in.
 */
class CMatrixBackend : public IChatBackend
{
    public:

    /**
     *  @param settings        the bot: nick is the account (the part before the colon), password its password
     *  @param server          the server
     *  @param otherBots       the nicks of the other bots, whose messages are never answered (no bot loops)
     *  @param threadPoolName  the thread pool the two threads of the backend run on
     */
    CMatrixBackend( const SBotSettings& settings                        ,
                    const SMatrixSettings& server                       ,
                    const GUCEF::CORE::CString::StringVector& otherBots ,
                    const GUCEF::CORE::CString& threadPoolName          );

    virtual ~CMatrixBackend() GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetSink( IChatBackendSink* sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( const GUCEF::CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReady( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Pulse( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendReply( const GUCEF::CORE::CString& replyTarget, EChatScope scope, const GUCEF::CORE::CString& addressee, const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendTyping( const GUCEF::CORE::CString& replyTarget, bool active ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendImage( const GUCEF::CORE::CString& replyTarget, const GUCEF::CORE::CString& mimeType, const GUCEF::CORE::CDynamicBuffer& bytes, const GUCEF::CORE::CString& description, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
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

    /**
     *  Records the messages the bot posts in the index, with the account they answer: the forAccount of SendReply()
     *  and SendImage(), and in a private chat without one the person of the chat. Typing, call events and messages
     *  for no account are not recorded. Also notes every event of an account in volatile mode in the rooms of the bot
     *  (CMatrixEventIndex::RecordOwn()), edits and reactions included. Not owned; NULL: nothing is recorded.
     *  Set before Connect()
     */
    void SetEventIndex( CMatrixEventIndex* index );

    /** The loops of the two threads; called by the thread pool */
    bool RunSyncLoop( GUCEF::UInt32 unused );
    bool RunSendLoop( GUCEF::UInt32 unused );

    /** The alias of a configured room: "claude" gives "#claude:serverName", a value with a colon is used as it is */
    static GUCEF::CORE::CString AliasOf( const GUCEF::CORE::CString& room, const GUCEF::CORE::CString& serverName );

    /** The part of a Matrix user id between the @ and the colon, lower case: "@Alice:server" gives "alice" */
    static GUCEF::CORE::CString LocalPartOf( const GUCEF::CORE::CString& userId );

    /** The account of a user: the local part for one of this home server, the whole id for one of another server */
    static GUCEF::CORE::CString AccountOf( const GUCEF::CORE::CString& userId, const GUCEF::CORE::CString& serverName );

    /** Percent-encoding of a path segment or query value */
    static GUCEF::CORE::CString UrlEncode( const GUCEF::CORE::CString& text );

    /** A string as a JSON string with its quotes */
    static GUCEF::CORE::CString JsonString( const GUCEF::CORE::CString& text );

    /** The file name for a recording of this type: "voice.ogg" for audio/ogg, ... */
    static GUCEF::CORE::CString FileNameForMimeType( const GUCEF::CORE::CString& mimeType );

    /**
     *  The content of the m.image message of an uploaded picture: msgtype, body (the description, else the file name),
     *  filename, url and info (mimetype, size, and w and h when the size can be read from a PNG or JPEG header).
     *  Public for the tests.
     */
    static GUCEF::CORE::CString ImageMessageJson( const GUCEF::CORE::CString& contentUri         ,
                                                  const GUCEF::CORE::CString& mimeType           ,
                                                  const GUCEF::CORE::CDynamicBuffer& bytes       ,
                                                  const GUCEF::CORE::CString& description        );

    /** The width and height of a PNG or JPEG picture from its header; false when they cannot be read */
    static bool ImageSize( const GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::UInt32& width, GUCEF::UInt32& height );

    /**
     *  Decides what a message of a room means for the bot, from the state the backend keeps and the event.
     *  Public for the tests; used by the sync thread.
     *  @param text      the body of the message
     *  @param mentions  the user ids the message mentions
     *  @return false when the message is not for the bot; message then is not filled in
     */
    bool Classify( const GUCEF::CORE::CString& roomId                                  ,
                   const GUCEF::CORE::CString& sender                                  ,
                   const GUCEF::CORE::CString& text                                    ,
                   const GUCEF::CORE::CString::StringVector& mentions                  ,
                   bool isAudio                                                        ,
                   SChatMessage& message                                               );

    /** Makes a room known the way the sync thread learns it; for the tests */
    void TestSetRoom( const GUCEF::CORE::CString& roomId, EChatScope scope, const GUCEF::CORE::CString& name, GUCEF::UInt32 memberCount );

    /** Makes the user id of the bot known; for the tests */
    void TestSetUserId( const GUCEF::CORE::CString& userId );

    private:

    struct SRoomInfo
    {
        EChatScope scope;                       /**< the own room, a shared room, or a private chat (the rest) */
        bool configured;                        /**< one of the rooms of the settings, as opposed to one the bot was invited to */
        GUCEF::CORE::CString name;              /**< for the log and the prompt: the alias of a configured room */
        GUCEF::UInt32 memberCount;              /**< the joined members, as the server last said; 0: not known yet */
        bool encryptedNoticeGiven;

        SRoomInfo( void ) : scope( CHATSCOPE_PRIVATE ), configured( false ), name(), memberCount( 0 ), encryptedNoticeGiven( false ) {}
    };
    typedef std::map< GUCEF::CORE::CString, SRoomInfo > TRoomMap;

    struct SOutgoing
    {
        bool typing;
        bool typingActive;
        GUCEF::CORE::CString roomId;
        GUCEF::CORE::CString text;
        GUCEF::CORE::CString mentionUserId;     /**< notified by the message; empty: nobody */
        GUCEF::CORE::CString eventType;         /**< not empty: an event of this type with rawJson as its content, such as m.call.answer */
        GUCEF::CORE::CString rawJson;
        GUCEF::CORE::CString imageMimeType;     /**< not empty: a picture, uploaded first, with text as its description */
        GUCEF::CORE::CDynamicBuffer imageBytes;
        GUCEF::CORE::CString account;           /**< the account the message answers, for the index; empty: none */
    };

    struct SCallEvent
    {
        bool ended;
        SChatCall call;                         /**< for an end, only the callId is set */
        SCallEvent( void ) : ended( false ), call() {}
    };

    CMatrixBackend( const CMatrixBackend& src );
    CMatrixBackend& operator=( const CMatrixBackend& src );

    bool Login( void );
    void JoinConfiguredRooms( void );
    bool JoinRoom( const GUCEF::CORE::CString& roomIdOrAlias, GUCEF::CORE::CString& roomId );
    bool Sync( bool initial );
    void HandleSyncResponse( const GUCEF::CORE::CDataNode& root, bool initial );
    void HandleJoinedRoom( const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CDataNode& room, bool initial );
    void HandleEvent( const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CDataNode& event );
    void HandleCallEvent( const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CString& type, const GUCEF::CORE::CString& sender, const GUCEF::CORE::CDataNode& event );
    void QueueOutgoing( const SOutgoing& item );
    /** @param eventId  receives the id of the event the server made */
    bool SendOutgoing( const SOutgoing& item, GUCEF::CORE::CString* eventId = GUCEF_NULL );
    /** The account a message to the room answers: see SetEventIndex() */
    GUCEF::CORE::CString AnsweredAccount( const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CString& forAccount ) const;
    bool UploadMedia( const GUCEF::CORE::CString& mimeType, const GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::CORE::CString& contentUri );
    /** A PUT of JSON with the token of the bot, tried again when rate limited. The response body in 'response' */
    bool PutJson( const GUCEF::CORE::CString& url, const GUCEF::CORE::CString& json, GUCEF::CORE::CString& response, GUCEF::CORE::CString& error );
    GUCEF::CORE::CString ApiUrl( const GUCEF::CORE::CString& path ) const;
    GUCEF::CORE::CString AuthToken( void ) const;
    bool IsOtherBot( const GUCEF::CORE::CString& localPart ) const;
    bool WaitWhileRunning( GUCEF::UInt32 delayInMs );

    SBotSettings m_settings;
    SMatrixSettings m_server;
    GUCEF::CORE::CString::StringVector m_otherBots;
    GUCEF::CORE::CString m_threadPoolName;
    IChatBackendSink* m_sink;

    mutable GUCEF::MT::CMutex m_lock;           /**< guards everything below */
    bool m_wantRun;
    bool m_syncRunning;
    bool m_sendRunning;
    bool m_connected;
    bool m_connectedReported;
    GUCEF::CORE::CString m_accessToken;
    GUCEF::CORE::CString m_userId;
    GUCEF::CORE::CString m_nextBatch;
    TRoomMap m_rooms;
    std::vector< SChatMessage > m_inbox;
    std::vector< SCallEvent > m_callInbox;
    std::deque< SOutgoing > m_outbox;
    GUCEF::UInt32 m_nextTransactionId;
    CMatrixEventIndex* m_index;
    std::map< GUCEF::CORE::CString, GUCEF::CORE::CString > m_privateChatAccounts;  /**< per private chat the account of the person in it */
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CMATRIXBACKEND_H ? */
