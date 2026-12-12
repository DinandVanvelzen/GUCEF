/*
 *  gucefChatHub_TestApp: tests of the gucefChatHub chat hub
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

#ifndef GUCEF_CHATHUB_TESTAPP_TESTCHATHUBSUPPORT_H
#define GUCEF_CHATHUB_TESTAPP_TESTCHATHUBSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <set>
#include <vector>

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#include "gucefChatHub_IChatBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CHATHUBTEST {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** What a fake server does with a request */
class IFakeHttpHandler
{
    public:

    virtual ~IFakeHttpHandler() {}
    virtual void OnHttpRequest( const GUCEF::WEB::CHttpRequestData& request, GUCEF::WEB::CHttpResponseData& response ) = 0;
};

/*-------------------------------------------------------------------------*/

/** An HTTP server on 127.0.0.1 that hands every request to a handler. The handler runs on one thread, one request at a time */
class CFakeHttpServer : public GUCEF::MT::CActiveObject
{
    public:

    explicit CFakeHttpServer( IFakeHttpHandler* handler );
    virtual ~CFakeHttpServer();

    bool Start( void );
    void Stop( void );

    /** http://127.0.0.1:<port> */
    GUCEF::CORE::CString GetUrl( void ) const;

    void Handle( const GUCEF::WEB::CHttpRequestData& request, GUCEF::WEB::CHttpResponseData& response );

    virtual const GUCEF::MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE;

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    CFakeHttpServer( const CFakeHttpServer& src );
    CFakeHttpServer& operator=( const CFakeHttpServer& src );

    IFakeHttpHandler* m_handler;
    GUCEF::CORE::PulseGeneratorPtr m_pulseGenerator;
    GUCEF::WEB::CHTTPServer* m_server;
    void* m_factory;
    bool m_running;
};

/*-------------------------------------------------------------------------*/

/** Fills in a response with a JSON body */
void RespondJson( GUCEF::WEB::CHttpResponseData& response, int status, const GUCEF::CORE::CString& json );

/** Fills in a response with bytes */
void RespondBytes( GUCEF::WEB::CHttpResponseData& response, int status, const GUCEF::CORE::CString& contentType, const GUCEF::CORE::CString& bytes );

/** The body of a request as text */
GUCEF::CORE::CString BodyOf( const GUCEF::WEB::CHttpRequestData& request );

/** Whether text holds part */
bool Contains( const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& part );

/** Loads the JSON codec plugin next to the test application; false when it is not there */
bool EnsureJsonCodec( void );

/** Loads the Opus voice codec plugin; false when it is not next to the test application */
bool EnsureOpusCodec( void );

/** Loads the speech engine plugins; false when the "openai" recognizer and synthesizer are not available */
bool EnsureSpeechPlugins( void );

/** Lets the application pulse (timers of the bots) and waits; true when 'done' became true before the timeout */
bool PumpUntil( bool* done, GUCEF::UInt32 timeoutInMs );

/*-------------------------------------------------------------------------*/

/** A chat backend that records what the bot says and lets a test say things as people */
class CFakeBackend : public GUCEFChatHub::IChatBackend
{
    public:

    struct SReply
    {
        GUCEF::CORE::CString target;
        GUCEFChatHub::EChatScope scope;
        GUCEF::CORE::CString addressee;
        GUCEF::CORE::CString text;
        GUCEF::CORE::CString account;       /**< the forAccount it was sent with */
    };

    CFakeBackend( void );

    /** What FetchAudio() gives, or the reason it fails when audioError is not empty */
    void SetAudio( const GUCEF::CORE::CString& bytes, const GUCEF::CORE::CString& audioError );

    struct SImage
    {
        GUCEF::CORE::CString target;
        GUCEF::CORE::CString mimeType;
        GUCEF::UInt32 size;
        GUCEF::CORE::CString account;       /**< the forAccount it was sent with */
    };

    std::vector< SReply > GetReplies( void ) const;
    std::vector< SImage > GetImages( void ) const;
    GUCEF::UInt32 GetReplyCount( void ) const;
    GUCEF::CORE::CString GetAudioSource( void ) const;

    virtual void SetSink( GUCEFChatHub::IChatBackendSink* sink ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool Connect( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void Disconnect( const GUCEF::CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsReady( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual void Pulse( void ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendReply( const GUCEF::CORE::CString& replyTarget, GUCEFChatHub::EChatScope scope, const GUCEF::CORE::CString& addressee, const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual void SendTyping( const GUCEF::CORE::CString& replyTarget, bool active ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendImage( const GUCEF::CORE::CString& replyTarget, const GUCEF::CORE::CString& mimeType, const GUCEF::CORE::CDynamicBuffer& bytes, const GUCEF::CORE::CString& description, const GUCEF::CORE::CString& forAccount ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool FetchAudio( const GUCEFChatHub::SChatAudio& audio, GUCEF::CORE::CDynamicBuffer& bytes, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString GetSystemName( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual GUCEF::CORE::CString GetRoomLabel( const GUCEF::CORE::CString& room ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool ShowsPlainTextOnly( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SupportsServerWipe( void ) const GUCEF_VIRTUAL_OVERRIDE;
    virtual bool RedactOwnEvent( const GUCEF::CORE::CString& roomId, const GUCEF::CORE::CString& eventId, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool SendTextNow( const GUCEF::CORE::CString& replyTarget, const GUCEF::CORE::CString& text, GUCEF::CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE;
    virtual bool IsPrivateChat( const GUCEF::CORE::CString& roomId ) const GUCEF_VIRTUAL_OVERRIDE;

    /** "room event" per RedactOwnEvent() that worked */
    std::vector< GUCEF::CORE::CString > GetRedactions( void ) const;
    /** What SendTextNow() said, as "target text" */
    std::vector< GUCEF::CORE::CString > GetTextsNow( void ) const;

    GUCEFChatHub::IChatBackendSink* sink;
    GUCEF::CORE::CString systemName;            /**< "Fake" */
    bool serverWipe;                            /**< SupportsServerWipe() */
    bool failRedactions;                        /**< RedactOwnEvent() fails */
    std::set< GUCEF::CORE::CString > privateChats;  /**< IsPrivateChat() */

    private:

    mutable GUCEF::MT::CMutex m_lock;
    std::vector< SReply > m_replies;
    std::vector< SImage > m_images;
    GUCEF::CORE::CString m_audioBytes;
    GUCEF::CORE::CString m_audioError;
    GUCEF::CORE::CString m_audioSource;
    std::vector< GUCEF::CORE::CString > m_redactions;
    std::vector< GUCEF::CORE::CString > m_textsNow;
};

/*-------------------------------------------------------------------------*/

}; /* namespace CHATHUBTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_CHATHUB_TESTAPP_TESTCHATHUBSUPPORT_H ? */
