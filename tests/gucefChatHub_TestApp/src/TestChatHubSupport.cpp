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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#include "gucefWEB_CIHttpServerRequestHandler.h"
#define GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#endif /* GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H ? */

#ifndef GUCEF_AUDIO_CAUDIOGLOBAL_H
#include "gucefAUDIO_CAudioGlobal.h"
#define GUCEF_AUDIO_CAUDIOGLOBAL_H
#endif /* GUCEF_AUDIO_CAUDIOGLOBAL_H ? */

#ifndef GUCEF_AUDIO_CVOICECODECREGISTRY_H
#include "gucefAUDIO_CVoiceCodecRegistry.h"
#define GUCEF_AUDIO_CVOICECODECREGISTRY_H
#endif /* GUCEF_AUDIO_CVOICECODECREGISTRY_H ? */

#ifndef GUCEF_SPEECH_CSPEECHGLOBAL_H
#include "gucefSPEECH_CSpeechGlobal.h"
#define GUCEF_SPEECH_CSPEECHGLOBAL_H
#endif /* GUCEF_SPEECH_CSPEECHGLOBAL_H ? */

#include "TestChatHubSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace CHATHUBTEST {

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Passes the requests of the HTTP server to a CFakeHttpServer */
class CFakeHttpHandler : public WEB::CIHttpServerRequestHandler
{
    public:

    CFakeHttpHandler( void ) : WEB::CIHttpServerRequestHandler(), m_server( GUCEF_NULL ) {}
    virtual ~CFakeHttpHandler() {}

    void SetServer( CFakeHttpServer* server ) { m_server = server; }

    virtual bool OnRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == m_server )
        {
            response.statusCode = 503;
            return true;
        }
        m_server->Handle( request, response );
        return true;
    }

    virtual bool OnRead( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE { return OnRequest( request, response ); }
    virtual bool OnReadMetaData( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnUpdate( const WEB::CHttpRequestData&, bool, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnCreate( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnDelete( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SetRouterController( WEB::CIHTTPServerRouterController* ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual WEB::CIHTTPServerRouterController* GetRouterController( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    private:

    CFakeHttpServer* m_server;
};

/*-------------------------------------------------------------------------*/

class CFakeHttpHandlerFactory : public CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeHttpHandler, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeHttpHandler, MT::CMutex > TBase;

    explicit CFakeHttpHandlerFactory( CFakeHttpServer* server ) : TBase(), m_server( server ) {}
    virtual ~CFakeHttpHandlerFactory() {}

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        TProductPtr product = TBase::Create();
        CFakeHttpHandler* handler = static_cast< CFakeHttpHandler* >( product.GetPointerAlways() );
        if ( GUCEF_NULL != handler )
            handler->SetServer( m_server );
        return product;
    }

    private:

    CFakeHttpServer* m_server;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFakeHttpServer::CFakeHttpServer( IFakeHttpHandler* handler )
    : MT::CActiveObject()
    , m_handler( handler )
    , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
    , m_server( GUCEF_NULL )
    , m_factory( GUCEF_NULL )
    , m_running( false )
{
}

/*-------------------------------------------------------------------------*/

CFakeHttpServer::~CFakeHttpServer()
{
    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CFakeHttpServer::Start( void )
{
    CFakeHttpHandlerFactory* factory = GUCEF_NEW CFakeHttpHandlerFactory( this );
    m_factory = factory;
    WEB::CHttpServerSettings settings;
    settings.bindAddress = "127.0.0.1";
    settings.keepAliveConnections = false;
    settings.processRequestsAsync = false;
    settings.allowWebSocketUpgrades = false;
    m_server = GUCEF_NEW WEB::CHTTPServer( m_pulseGenerator, factory, &settings );
    if ( !m_server->ListenOnPort( 0 ) )
        return false;
    m_running = true;
    return Activate( GUCEF_NULL, 1, 1 );
}

/*-------------------------------------------------------------------------*/

void
CFakeHttpServer::Stop( void )
{
    if ( !m_running )
        return;
    m_running = false;
    Deactivate( false, true );
    m_server->Close();
    GUCEF_DELETE m_server;
    m_server = GUCEF_NULL;
    GUCEF_DELETE static_cast< CFakeHttpHandlerFactory* >( m_factory );
    m_factory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeHttpServer::GetUrl( void ) const
{
    return "http://127.0.0.1:" + CORE::UInt16ToString( GUCEF_NULL != m_server ? m_server->GetBoundPort() : 0 );
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CFakeHttpServer::AsLockable( void ) const
{
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFakeHttpServer::OnThreadStart( void* taskdata )
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFakeHttpServer::OnThreadCycle( void* taskdata )
{
    m_pulseGenerator->ForceDirectPulse();
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFakeHttpServer::Handle( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
{
    m_handler->OnHttpRequest( request, response );
}

/*-------------------------------------------------------------------------*/

void
RespondJson( WEB::CHttpResponseData& response, int status, const CORE::CString& json )
{
    response.statusCode = status;
    response.content.Clear( true );
    if ( !json.IsNULLOrEmpty() )
    {
        response.contentType = "application/json";
        response.content.CopyFrom( json.ByteSize() - 1, json.C_String() );
    }
}

/*-------------------------------------------------------------------------*/

void
RespondBytes( WEB::CHttpResponseData& response, int status, const CORE::CString& contentType, const CORE::CString& bytes )
{
    response.statusCode = status;
    response.content.Clear( true );
    response.contentType = contentType;
    response.content.CopyFrom( bytes.ByteSize() - 1, bytes.C_String() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
BodyOf( const WEB::CHttpRequestData& request )
{
    if ( 0 == request.content.GetDataSize() )
        return CORE::CString::Empty;
    return CORE::CString( std::string( (const char*) request.content.GetConstBufferPtr(), request.content.GetDataSize() ) );
}

/*-------------------------------------------------------------------------*/

bool
Contains( const CORE::CString& text, const CORE::CString& part )
{
    return std::string::npos != text.STL_String().find( part.STL_String() );
}

/*-------------------------------------------------------------------------*/

bool
EnsureJsonCodec( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        return true;
    const CORE::CString pluginName = "dstorepluginJSONPARSER";
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefChatHub_TestApp", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefChatHub_TestApp", true );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

bool
EnsureOpusCodec( void )
{
    GUCEF::AUDIO::CVoiceCodecRegistry::TRegisteredFactoryPtr factory;
    if ( GUCEF::AUDIO::CAudioGlobal::Instance()->GetVoiceCodecRegistry().TryFindFactory( "opus", factory ) )
        return true;
    const CORE::CString pluginName = "audiovoicecodecOPUS";
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefChatHub_TestApp", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefChatHub_TestApp", true );
    return GUCEF::AUDIO::CAudioGlobal::Instance()->GetVoiceCodecRegistry().TryFindFactory( "opus", factory );
}

/*-------------------------------------------------------------------------*/

bool
EnsureSpeechPlugins( void )
{
    GUCEF::SPEECH::CSpeechGlobal* speech = GUCEF::SPEECH::CSpeechGlobal::Instance();
    if ( !speech->GetRecognizerBackendFactory().IsConstructible( "openai" ) )
    {
        #ifdef GUCEF_DEBUG_MODE
        const CORE::CString first = "$MODULEDIR$/speechpluginOPENAI_d";
        const CORE::CString second = "$MODULEDIR$/speechpluginOPENAI";
        #else
        const CORE::CString first = "$MODULEDIR$/speechpluginOPENAI";
        const CORE::CString second = "$MODULEDIR$/speechpluginOPENAI_d";
        #endif
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        if ( !pluginControl.AddPluginFromDir( first, "gucefChatHub_TestApp", true ) )
            pluginControl.AddPluginFromDir( second, "gucefChatHub_TestApp", true );
    }
    return speech->GetRecognizerBackendFactory().IsConstructible( "openai" ) && speech->GetSynthesizerBackendFactory().IsConstructible( "openai" );
}

/*-------------------------------------------------------------------------*/

bool
PumpUntil( bool* done, UInt32 timeoutInMs )
{
    UInt32 waitedInMs = 0;
    while ( waitedInMs < timeoutInMs )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        if ( *done )
            return true;
        MT::ThreadDelay( 25 );
        waitedInMs += 25;
    }
    return *done;
}

/*-------------------------------------------------------------------------*/

CFakeBackend::CFakeBackend( void )
    : IChatBackend()
    , sink( GUCEF_NULL )
    , systemName( "Fake" )
    , serverWipe( false )
    , failRedactions( false )
    , privateChats()
    , m_lock()
    , m_replies()
    , m_audioBytes()
    , m_audioError()
    , m_audioSource()
{
}

/*-------------------------------------------------------------------------*/

void
CFakeBackend::SetAudio( const CORE::CString& bytes, const CORE::CString& audioError )
{
    MT::CScopeMutex lock( m_lock );
    m_audioBytes = bytes;
    m_audioError = audioError;
}

/*-------------------------------------------------------------------------*/

std::vector< CFakeBackend::SReply >
CFakeBackend::GetReplies( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_replies;
}

/*-------------------------------------------------------------------------*/

std::vector< CFakeBackend::SImage >
CFakeBackend::GetImages( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_images;
}

/*-------------------------------------------------------------------------*/

bool
CFakeBackend::SendImage( const CORE::CString& replyTarget, const CORE::CString& mimeType, const CORE::CDynamicBuffer& bytes, const CORE::CString&, const CORE::CString& forAccount )
{
    SImage image;
    image.target = replyTarget;
    image.mimeType = mimeType;
    image.size = bytes.GetDataSize();
    image.account = forAccount;
    MT::CScopeMutex lock( m_lock );
    m_images.push_back( image );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeBackend::GetReplyCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return (UInt32) m_replies.size();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeBackend::GetAudioSource( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_audioSource;
}

/*-------------------------------------------------------------------------*/

void CFakeBackend::SetSink( GUCEFChatHub::IChatBackendSink* newSink ) { sink = newSink; }
bool CFakeBackend::Connect( void ) { return true; }
void CFakeBackend::Disconnect( const CORE::CString& ) {}
bool CFakeBackend::IsReady( void ) const { return true; }
void CFakeBackend::Pulse( void ) {}
void CFakeBackend::SendTyping( const CORE::CString&, bool ) {}
CORE::CString CFakeBackend::GetSystemName( void ) const { return systemName; }
bool CFakeBackend::SupportsServerWipe( void ) const { return serverWipe; }
bool CFakeBackend::IsPrivateChat( const CORE::CString& roomId ) const { return privateChats.end() != privateChats.find( roomId ); }

bool
CFakeBackend::RedactOwnEvent( const CORE::CString& roomId, const CORE::CString& eventId, CORE::CString& error )
{
    if ( failRedactions )
    {
        error = "server refused";
        return false;
    }
    MT::CScopeMutex lock( m_lock );
    m_redactions.push_back( roomId + " " + eventId );
    return true;
}

bool
CFakeBackend::SendTextNow( const CORE::CString& replyTarget, const CORE::CString& text, CORE::CString& error )
{
    MT::CScopeMutex lock( m_lock );
    m_textsNow.push_back( replyTarget + " " + text );
    return true;
}

std::vector< CORE::CString >
CFakeBackend::GetRedactions( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_redactions;
}

std::vector< CORE::CString >
CFakeBackend::GetTextsNow( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_textsNow;
}
CORE::CString CFakeBackend::GetRoomLabel( const CORE::CString& room ) const { return "room " + room; }
bool CFakeBackend::ShowsPlainTextOnly( void ) const { return true; }

/*-------------------------------------------------------------------------*/

void
CFakeBackend::SendReply( const CORE::CString& replyTarget, GUCEFChatHub::EChatScope scope, const CORE::CString& addressee, const CORE::CString& text, const CORE::CString& forAccount )
{
    SReply reply;
    reply.target = replyTarget;
    reply.scope = scope;
    reply.addressee = addressee;
    reply.text = text;
    reply.account = forAccount;
    MT::CScopeMutex lock( m_lock );
    m_replies.push_back( reply );
}

/*-------------------------------------------------------------------------*/

bool
CFakeBackend::FetchAudio( const GUCEFChatHub::SChatAudio& audio, CORE::CDynamicBuffer& bytes, CORE::CString& error )
{
    MT::CScopeMutex lock( m_lock );
    m_audioSource = audio.source;
    if ( !m_audioError.IsNULLOrEmpty() )
    {
        error = m_audioError;
        return false;
    }
    bytes.Clear( false );
    bytes.Append( m_audioBytes.C_String(), m_audioBytes.ByteSize() - 1 );
    return true;
}

/*-------------------------------------------------------------------------*/

}; /* namespace CHATHUBTEST */

/*-------------------------------------------------------------------------*/
