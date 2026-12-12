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

#ifndef GUCEF_CHATHUB_CAUDIOCALLSERVER_H
#define GUCEF_CHATHUB_CAUDIOCALLSERVER_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <map>
#include <vector>

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTIMER_H
#include "CTimer.h"
#define GUCEF_CORE_CTIMER_H
#endif /* GUCEF_CORE_CTIMER_H ? */

#ifndef GUCEF_WEB_CWEBSOCKETSERVER_H
#include "gucefWEB_CWebSocketServer.h"
#define GUCEF_WEB_CWEBSOCKETSERVER_H
#endif /* GUCEF_WEB_CWEBSOCKETSERVER_H ? */

#ifndef GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#include "gucefWEB_CIMcpHttpAuthenticator.h"
#define GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#endif /* GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H ? */

#include "gucefChatHub_LlmBot.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEFChatHub {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

struct SAudioCallSettings
{
    GUCEF::UInt16 port;                     /**< the TCP port of the web socket server */
    GUCEF::CORE::CString token;             /**< the bearer token, when it is not read from tokenFile (tests, embedding) */
    GUCEF::CORE::CString tokenFile;         /**< the file with the bearer token */
    GUCEF::CORE::CString tokenFileMode;     /**< "mounted-secret": a read only secret volume, checked as CORE::ReadMountedSecretFile() does;
                                                 "owner-only": the file is made when it is missing and only its owner can read it */
    GUCEF::CORE::CString serverName;        /**< the Matrix server of the accounts: "@alice:server" is the account "alice" (CMatrixBackend::AccountOf()) */
    GUCEF::CORE::CString accountScope;      /**< the account scope of the backend the accounts are of (CScopedChatBackend); empty: none */
    GUCEF::CORE::CString::StringVector otherScopes;     /**< the scopes of the other backends: with the empty accountScope a call of an account that looks like one of them is refused */
    bool accountsVerified;                  /**< the transport vouches for the account of a call, as a chat server does (SChatCall::accountVerified) */
    GUCEF::UInt32 startTimeoutInMs;         /**< a client that does not send "start" within this time is dropped */

    SAudioCallSettings( void );
};

/*-------------------------------------------------------------------------*/

/**
 *  The audio socket of the hub: a client (the LiveKit bridge of infra/k3s/livekit) moves the audio of a call over a web
 *  socket, and the hub does the conversation: speech to text, the model with its tools and memory, speech synthesis,
 *  barge-in, !stop. A call through the socket is the same CBotCall and CSpokenConversation as one of the chat backend
 *  (CLlmBot::OpenAudioCall()), so the rules of a call apply to it unchanged: the tool sources of the account, privateResults,
 *  localModelOnly, the limits per account, the session store, and needsVoice, which opens for a turn of a call only
 *  when the speaker check of that turn passes (SBotSettings::speaker).
 *
 *  Protocol "gucef-callaudio.1", a web socket on the port of the settings that offers this sub protocol:
 *
 *  - Authentication: the request that opens the socket carries "Authorization: Bearer TOKEN" (the "static-bearer"
 *    authenticator of gucefWEB: compared in constant time, refused with 401, never accepted from the query). Whoever has
 *    the token can name any account, as the chat server does for the backend: it is a secret of the cluster.
 *  - Text messages are JSON objects with a "type".
 *    Client to hub:
 *      {"type":"start","bot":"NICK","user":"@alice:server","room":"!room:server","call":"ID","sampleRate":16000}
 *          "bot": the nick of a bot of the hub; "user": the Matrix id of the caller, the account whose rights apply;
 *          "room": the chat of the call, where the bot writes what it has to write; "call": an id, optional;
 *          "sampleRate": optional, must be 16000.
 *      {"type":"interrupt"}   the caller started talking over the bot (barge-in) or asks it to stop: the answer is cut off
 *      {"type":"end"}         the call is over
 *    Hub to client:
 *      {"type":"started","call":"ID","sampleRate":16000,"format":"pcm_s16le"}
 *      {"type":"speaking","active":true|false}    the bot starts or stops talking (also after !stop or an interrupt)
 *      {"type":"ended","reason":"..."}            the hub ended the call (the time limit of the bot, shutdown); the socket closes
 *      {"type":"error","code":"...","message":"..."}   the message was refused; for a failed "start" the socket closes
 *  - Binary messages carry audio, in both directions: signed 16 bit little endian PCM, mono, 16 kHz, any even number
 *    of bytes up to 64 KiB. The client sends the audio of the caller continuously, silence included: the hub finds
 *    the utterances itself (voice activity and end of turn settings of the bot). The hub sends the speech in real
 *    time, in frames of 20 ms, and nothing while the bot is silent. Audio before "started" is refused.
 *  - The call ends when the client closes the socket, sends "end", or the hub ends it.
 *
 *  All of it happens on the thread that pulses the application, as for the bots.
 */
class CAudioCallServer : public GUCEF::CORE::CObserver
{
    public:

    static const char* SubProtocol;                         /**< "gucef-callaudio.1" */
    static const GUCEF::UInt32 FrameSamples = 320;          /**< 20 ms at CBotCall::RawRate */
    static const GUCEF::UInt32 MaxBinaryMessageBytes = 65536;
    static const GUCEF::UInt32 TickInMs = 10;

    explicit CAudioCallServer( const SAudioCallSettings& settings );

    virtual ~CAudioCallServer() GUCEF_VIRTUAL_OVERRIDE;

    /** Calls can name this bot. The bot has to outlive the server or be removed first */
    void AddBot( CLlmBot* bot );

    /** Prepares the token and starts listening. False with the reason in error */
    bool Open( GUCEF::CORE::CString& error );

    /** Ends the calls and stops listening */
    void Close( void );

    bool IsOpen( void ) const;

    GUCEF::UInt16 GetPort( void ) const;

    GUCEF::UInt32 GetSessionCount( void ) const;

    /** The conversation key a call of the account has: the private chat with the person, as the Matrix backend names it */
    static GUCEF::CORE::CString ConversationKeyOf( const GUCEF::CORE::CString& account );

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier                 ,
                           const GUCEF::CORE::CEvent& eventId               ,
                           GUCEF::CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CAudioCallServer( const CAudioCallServer& src );
    CAudioCallServer& operator=( const CAudioCallServer& src );

    class CUpgradeGate;
    friend class CUpgradeGate;

    struct SSession
    {
        GUCEF::WEB::TWebSocketConnectionPtr connection;
        GUCEF::UInt64 openedAtTicks;
        CLlmBot* bot;                       /**< NULL until "start" */
        CBotCall* call;
        GUCEF::CORE::CString callId;
        GUCEF::UInt64 clockStartTicks;      /**< 0 until the speech started: the clock of the 20 ms frames */
        GUCEF::UInt64 samplesSent;
        bool speaking;

        SSession( void );
    };

    typedef std::map< GUCEF::UInt32, SSession > TSessionMap;

    bool Authorize( const GUCEF::WEB::CHttpRequestData& request, GUCEF::WEB::CHttpResponseData& response );
    void OnText( SSession& session, const GUCEF::CORE::CString& text );
    void OnBinary( SSession& session, const GUCEF::CORE::CDynamicBuffer& data );
    void StartCall( SSession& session, const GUCEF::CORE::CDataNode& message );
    void Tick( void );
    void TickSession( SSession& session, GUCEF::UInt64 now );
    void EndSession( GUCEF::UInt32 connectionId, bool closeSocket, const GUCEF::CORE::CString& endReason );
    void SendError( SSession& session, const char* code, const GUCEF::CORE::CString& message );
    CLlmBot* FindBot( const GUCEF::CORE::CString& nick ) const;

    private:

    SAudioCallSettings m_settings;
    GUCEF::WEB::CWebSocketServer m_server;
    CUpgradeGate* m_gate;
    GUCEF::WEB::CIMcpHttpAuthenticatorPtr m_authenticator;
    GUCEF::CORE::CTimer m_timer;
    std::vector< CLlmBot* > m_bots;
    TSessionMap m_sessions;
    GUCEF::UInt32 m_nextCallNumber;
    bool m_open;
    std::vector< GUCEF::Float32 > m_samples;    /**< scratch, one frame or message */
};

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CAUDIOCALLSERVER_H ? */
