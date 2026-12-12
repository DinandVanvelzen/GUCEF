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

#ifndef GUCEF_CHATHUB_CIRCBACKEND_H
#define GUCEF_CHATHUB_CIRCBACKEND_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_COM_CIRCCLIENT_H
#include "gucefCOM_CIrcClient.h"
#define GUCEF_COM_CIRCCLIENT_H
#endif /* GUCEF_COM_CIRCCLIENT_H ? */

#ifndef GUCEF_COM_CIRCCLIENTSETTINGS_H
#include "gucefCOM_CIrcClientSettings.h"
#define GUCEF_COM_CIRCCLIENTSETTINGS_H
#endif /* GUCEF_COM_CIRCCLIENTSETTINGS_H ? */

#include "gucefChatHub_IChatBackend.h"
#include "gucefChatHub_BotSettings.h"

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

/**
 *  A bot on an IRC server: one IRC connection, logged in with SASL as its own account.
 *
 *  The bot answers every message in its room, messages addressed to it ("nick: ..." or "@nick") in the shared
 *  channels, and every private message. Messages replayed from the history and the messages of other bots are
 *  left out. Answers are split into lines that fit an IRC message; a long answer is cut off after the lines the
 *  settings of the bot allow. The typing indicator is the IRCv3 +typing tag.
 *  A lost connection is made again, with increasing delays up to a minute.
 */
class CIrcBackend : public IChatBackend ,
                    public GUCEF::CORE::CObserver
{
    public:

    /**
     *  @param settings    the bot; nick, account and channels come from here
     *  @param server      the server to connect to
     *  @param operName    an operator block that exempts the bot from flood limits; empty: none
     *  @param operPassword its password
     *  @param otherBots   the nicks of the other bots, whose messages are never answered (no bot loops)
     */
    CIrcBackend( const SBotSettings& settings                           ,
                 const GUCEF::COM::CIrcClientSettings& server           ,
                 const GUCEF::CORE::CString& operName                   ,
                 const GUCEF::CORE::CString& operPassword               ,
                 const GUCEF::CORE::CString::StringVector& otherBots    );

    virtual ~CIrcBackend() GUCEF_VIRTUAL_OVERRIDE;

    virtual void SetSink( IChatBackendSink* sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( const GUCEF::CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReady( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Pulse( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendReply( const GUCEF::CORE::CString& replyTarget, EChatScope scope, const GUCEF::CORE::CString& addressee, const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendTyping( const GUCEF::CORE::CString& replyTarget, bool active ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool FetchAudio( const SChatAudio& audio, GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString GetSystemName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString GetRoomLabel( const GUCEF::CORE::CString& room ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ShowsPlainTextOnly( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const GUCEF::CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual void OnNotify( GUCEF::CORE::CNotifier* notifier                 ,
                           const GUCEF::CORE::CEvent& eventId               ,
                           GUCEF::CORE::CICloneable* eventData = GUCEF_NULL ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CIrcBackend( const CIrcBackend& src );
    CIrcBackend& operator=( const CIrcBackend& src );

    void OnRegistered( void );
    void OnDisconnected( void );
    void OnMessage( const GUCEF::COM::CIrcMessageEventData& data );
    bool IsChannel( const GUCEF::CORE::CString& target ) const;
    bool IsSharedChannel( const GUCEF::CORE::CString& channel ) const;
    bool IsOtherBot( const GUCEF::CORE::CString& nickOrAccount ) const;

    SBotSettings m_settings;
    GUCEF::COM::CIrcClientSettings m_ircSettings;
    GUCEF::CORE::CString m_operName;
    GUCEF::CORE::CString m_operPassword;
    GUCEF::CORE::CString::StringVector m_otherBots;
    GUCEF::COM::CIrcClient m_irc;
    IChatBackendSink* m_sink;
    bool m_started;
    GUCEF::UInt32 m_reconnectDelayInPulses;
    GUCEF::UInt32 m_pulsesUntilReconnect;       /**< 0: no reconnect planned */
};

/*-------------------------------------------------------------------------*/

}; /* namespace GUCEFChatHub */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_CIRCBACKEND_H ? */
