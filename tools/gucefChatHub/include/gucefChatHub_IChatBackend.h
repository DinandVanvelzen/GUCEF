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

#ifndef GUCEF_CHATHUB_ICHATBACKEND_H
#define GUCEF_CHATHUB_ICHATBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CDYNAMICBUFFER_H
#include "CDynamicBuffer.h"
#define GUCEF_CORE_CDYNAMICBUFFER_H
#endif /* GUCEF_CORE_CDYNAMICBUFFER_H ? */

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

/** Where a message was said, from the point of view of the bot */
enum EChatScope
{
    CHATSCOPE_PRIVATE = 0,      /**< a chat between the bot and one person */
    CHATSCOPE_OWN_ROOM,         /**< the room of the bot, where it answers everything */
    CHATSCOPE_SHARED_ROOM       /**< a room of the family, where it answers when addressed */
};

/*-------------------------------------------------------------------------*/

/** A voice message or other recorded speech that came with a chat message */
struct SChatAudio
{
    GUCEF::CORE::CString mimeType;      /**< "audio/ogg", "audio/mpeg", ... as the sender says; may be empty */
    GUCEF::CORE::CString source;        /**< what IChatBackend::FetchAudio() needs to get the bytes: opaque to the bot */
    GUCEF::CORE::CString fileName;      /**< a name with an extension that tells the format, for the speech to text service */
    GUCEF::UInt32 sizeInBytes;          /**< 0: not known */
    GUCEF::UInt32 durationInMs;         /**< 0: not known */
    bool hasBytes;                      /**< the recording is in bytes already (a call): FetchAudio() is not needed */
    GUCEF::CORE::CDynamicBuffer bytes;

    SChatAudio( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  A message the bot has to react to. The backend only passes on what is for the bot: messages in a private chat,
 *  in the room of the bot (except what is said to someone else) and the ones in a shared room that address the bot.
 */
struct SChatMessage
{
    GUCEF::CORE::CString text;              /**< what was said, without the address of the bot; empty for voice only or a bare address */
    GUCEF::CORE::CString senderName;        /**< what people see the sender as; addressed in the answer in a room */
    GUCEF::CORE::CString accountId;         /**< the stable name of the sender, whose usage it counts as */
    bool accountVerified;                   /**< the chat server vouches that the sender is that account: only then does it give rights */
    GUCEF::CORE::CString conversationKey;   /**< one memory per key: the room, or the private chat with the person */
    GUCEF::CORE::CString replyTarget;       /**< what IChatBackend::SendReply() needs to answer: the room or the person */
    GUCEF::CORE::CString roomName;          /**< the name of the room for the log; empty in a private chat */
    EChatScope scope;
    bool hasAudio;                          /**< the message is, or has, a recording: see audio */
    SChatAudio audio;

    SChatMessage( void );
};

/*-------------------------------------------------------------------------*/

/** What a backend tells the bot. All calls are made from the thread that calls IChatBackend::Pulse() */
/** A call that a person starts with the bot (a Matrix call in a chat of two) */
struct SChatCall
{
    GUCEF::CORE::CString callId;            /**< the id the chat system gave the call */
    GUCEF::CORE::CString partyId;           /**< the id of the caller's device in the call */
    GUCEF::CORE::CString callVersion;       /**< the signaling version of the caller, echoed in what the bot sends back */
    GUCEF::CORE::CString offerSdp;          /**< the session description of the caller */
    GUCEF::CORE::CString senderName;        /**< what people see the caller as */
    GUCEF::CORE::CString accountId;         /**< the stable name of the caller */
    bool accountVerified;                   /**< as in SChatMessage */
    GUCEF::CORE::CString conversationKey;   /**< as in SChatMessage: the private chat with the caller */
    GUCEF::CORE::CString replyTarget;       /**< the chat the call comes from, where the bot says what it heard */
    SChatCall( void );
};

class IChatBackendSink
{
    public:

    virtual ~IChatBackendSink() {}

    /** The backend is connected and able to send and receive */
    virtual void OnChatConnected( void ) = 0;

    /** The connection is lost, or closed on request. The backend tries to restore it by itself while it is connected on request */
    virtual void OnChatDisconnected( void ) = 0;

    virtual void OnChatMessage( const SChatMessage& message ) = 0;

    /** A person calls the bot. Only backends that SupportsCalls() deliver these */
    virtual void OnChatCall( const SChatCall& call ) { (void) call; }

    /** The caller ended the call, or gave up before it was answered */
    virtual void OnChatCallEnded( const GUCEF::CORE::CString& callId ) { (void) callId; }
};

/*-------------------------------------------------------------------------*/

/**
 *  A chat system a bot is a member of: IRC, Matrix. One backend is one connection of one bot, logged in as the bot.
 *  It keeps the connection (and makes it again, with increasing delays), joins the rooms of the bot, decides which
 *  messages are for the bot and turns them into SChatMessage; the bot decides what to answer.
 */
class IChatBackend
{
    public:

    virtual ~IChatBackend() {}

    virtual void SetSink( IChatBackendSink* sink ) = 0;

    /** Starts connecting; the sink hears when it is done. False when connecting could not even be started: the backend retries by itself */
    virtual bool Connect( void ) = 0;

    /** Closes the connection and stops reconnecting. May wait for the threads of the backend */
    virtual void Disconnect( const GUCEF::CORE::CString& reason ) = 0;

    /** Connected and able to send */
    virtual bool IsReady( void ) const = 0;

    /** Called regularly (a few times a second) from the thread of the application: reconnecting, and delivering what arrived */
    virtual void Pulse( void ) = 0;

    /**
     *  Says text in a room or to a person. Never blocks for long. The backend splits and limits the text as the chat system needs.
     *  @param addressee  the name of the person to address in a room, empty for none; ignored in a private chat
     */
    virtual void SendReply( const GUCEF::CORE::CString& replyTarget ,
                            EChatScope scope                        ,
                            const GUCEF::CORE::CString& addressee   ,
                            const GUCEF::CORE::CString& text        ) = 0;

    /**
     *  Shows a picture in a room or to a person. Never blocks for long: the backend sends it in the background.
     *  @param description  what it shows, as the text of the picture for those who cannot see it; may be empty
     *  @return false when the chat system cannot show pictures (nothing is sent)
     */
    virtual bool SendImage( const GUCEF::CORE::CString& replyTarget        ,
                            const GUCEF::CORE::CString& mimeType           ,
                            const GUCEF::CORE::CDynamicBuffer& bytes       ,
                            const GUCEF::CORE::CString& description        ) { (void) replyTarget; (void) mimeType; (void) bytes; (void) description; return false; }

    /** Shows or hides that the bot is working on an answer, where the chat system has such a thing */
    virtual void SendTyping( const GUCEF::CORE::CString& replyTarget, bool active ) = 0;

    /** Gets the bytes of a recording. Blocks: call it from a worker thread. False with the reason in error when not available */
    virtual bool FetchAudio( const SChatAudio& audio                ,
                             GUCEF::CORE::CDynamicBuffer& bytes     ,
                             GUCEF::CORE::CString& error            ) = 0;

    /** Whether people can call the bot through this chat system */
    virtual bool SupportsCalls( void ) const { return false; }

    /** Answers a call with the session description of the bot. Never blocks for long */
    virtual void AnswerCall( const SChatCall& call, const GUCEF::CORE::CString& answerSdp ) { (void) call; (void) answerSdp; }

    /** Ends a call, or refuses it when it was not answered. @param reason for the other side, "user_hangup" or "user_busy" */
    virtual void EndCall( const SChatCall& call, bool wasAnswered, const GUCEF::CORE::CString& reason ) { (void) call; (void) wasAnswered; (void) reason; }

    /** The name of the chat system: "IRC", "Matrix" */
    virtual GUCEF::CORE::CString GetSystemName( void ) const = 0;

    /** Where the bot is, for people: what to call the room in the help of the bot */
    virtual GUCEF::CORE::CString GetRoomLabel( const GUCEF::CORE::CString& room ) const = 0;

    /** The answer of the bot is shown without formatting: no Markdown, one paragraph per message line */
    virtual bool ShowsPlainTextOnly( void ) const = 0;
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_ICHATBACKEND_H ? */
