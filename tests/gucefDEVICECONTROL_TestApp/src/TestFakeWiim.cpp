/*
 *  gucefDEVICECONTROL_TestApp: GUCEF test application for the DEVICECONTROL module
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

#include <string>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#include "gucefWEB_CIHttpServerRequestHandler.h"
#define GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H
#endif /* GUCEF_WEB_CIHTTPSERVERREQUESTHANDLER_H ? */

#ifndef GUCEF_WEB_CURLPATHTEMPLATE_H
#include "gucefWEB_CUrlPathTemplate.h"
#define GUCEF_WEB_CURLPATHTEMPLATE_H
#endif /* GUCEF_WEB_CURLPATHTEMPLATE_H ? */

#include "TestFakeWiim.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace {

/** Passes the requests of the HTTP server to a CFakeWiim */
class CFakeWiimHandler : public WEB::CIHttpServerRequestHandler
{
    public:

    CFakeWiimHandler( void ) : WEB::CIHttpServerRequestHandler(), m_device( GUCEF_NULL ) {}
    virtual ~CFakeWiimHandler() {}

    void SetDevice( CFakeWiim* device ) { m_device = device; }

    virtual bool OnRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUCEF_NULL == m_device )
        {
            response.statusCode = 503;
            return true;
        }
        m_device->Handle( request, response );
        return true;
    }

    virtual bool OnRead( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE { return OnRequest( request, response ); }
    virtual bool OnReadMetaData( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE { return OnRequest( request, response ); }
    virtual bool OnUpdate( const WEB::CHttpRequestData&, bool, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnCreate( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool OnDelete( const WEB::CHttpRequestData&, WEB::CHttpResponseData& ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual bool SetRouterController( WEB::CIHTTPServerRouterController* ) GUCEF_VIRTUAL_OVERRIDE { return false; }
    virtual WEB::CIHTTPServerRouterController* GetRouterController( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    private:

    CFakeWiim* m_device;
};

/*-------------------------------------------------------------------------*/

class CFakeWiimHandlerFactory : public CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeWiimHandler, MT::CMutex >
{
    public:

    typedef CORE::CTFactory< WEB::CIHttpServerRequestHandler, CFakeWiimHandler, MT::CMutex > TBase;

    explicit CFakeWiimHandlerFactory( CFakeWiim* device ) : TBase(), m_device( device ) {}
    virtual ~CFakeWiimHandlerFactory() {}

    virtual TProductPtr Create( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        TProductPtr product = TBase::Create();
        CFakeWiimHandler* handler = static_cast< CFakeWiimHandler* >( product.GetPointerAlways() );
        if ( GUCEF_NULL != handler )
            handler->SetDevice( m_device );
        return product;
    }

    private:

    CFakeWiim* m_device;
};

/*-------------------------------------------------------------------------*/

CORE::CString
Hex( const CORE::CString& text )
{
    static const char* const digits = "0123456789ABCDEF";
    std::string out;
    const char* chars = text.C_String();
    for ( UInt32 i=0; text.ByteSize() > 0 && i<text.ByteSize()-1; ++i )
    {
        unsigned char c = (unsigned char) chars[ i ];
        out += digits[ c >> 4 ];
        out += digits[ c & 0x0F ];
    }
    return CORE::CString( out.c_str() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
Quote( const CORE::CString& text )
{
    return "\"" + text + "\"";
}

/*-------------------------------------------------------------------------*/

void
Respond( WEB::CHttpResponseData& response, int status, const CORE::CString& body )
{
    response.statusCode = status;
    response.content.Clear( true );
    response.contentType = "text/html";
    if ( !body.IsNULLOrEmpty() )
        response.content.CopyFrom( body.ByteSize() - 1, body.C_String() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CFakeWiim::Uuid = "FF970016A6FE22C1660AB4D8";

/*-------------------------------------------------------------------------*/

CFakeWiim::CFakeWiim( void )
    : MT::CActiveObject()
    , m_lock()
    , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
    , m_server( GUCEF_NULL )
    , m_factory( GUCEF_NULL )
    , m_running( false )
    , m_offline( false )
    , m_refusing( false )
    , m_presetsSupported( true )
    , m_name( "Living Room WiiM" )
    , m_status( "pause" )
    , m_mode( 10 )
    , m_volume( 39 )
    , m_muted( false )
    , m_presetPlayed( 0 )
    , m_track( 1 )
    , m_skips( 0 )
    , m_requests( 0 )
    , m_commandLog()
{
}

/*-------------------------------------------------------------------------*/

CFakeWiim::~CFakeWiim()
{
    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CFakeWiim::Start( void )
{
    CFakeWiimHandlerFactory* factory = GUCEF_NEW CFakeWiimHandlerFactory( this );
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
CFakeWiim::Stop( void )
{
    if ( GUCEF_NULL == m_server )
        return;
    if ( m_running )
        Deactivate( false, true );
    m_running = false;
    m_server->Close();
    GUCEF_DELETE m_server;
    m_server = GUCEF_NULL;
    GUCEF_DELETE static_cast< CFakeWiimHandlerFactory* >( m_factory );
    m_factory = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeWiim::GetHost( void ) const
{
    return "127.0.0.1:" + CORE::UInt16ToString( GUCEF_NULL != m_server ? m_server->GetBoundPort() : 0 );
}

/*-------------------------------------------------------------------------*/

void CFakeWiim::SetOffline( bool offline ) { MT::CScopeMutex lock( m_lock ); m_offline = offline; }
void CFakeWiim::SetRefusing( bool refusing ) { MT::CScopeMutex lock( m_lock ); m_refusing = refusing; }
void CFakeWiim::SetPresetsSupported( bool supported ) { MT::CScopeMutex lock( m_lock ); m_presetsSupported = supported; }
void CFakeWiim::SetName( const CString& name ) { MT::CScopeMutex lock( m_lock ); m_name = name; }
Int32 CFakeWiim::GetVolume( void ) const { MT::CScopeMutex lock( m_lock ); return m_volume; }
bool CFakeWiim::IsMuted( void ) const { MT::CScopeMutex lock( m_lock ); return m_muted; }
Int32 CFakeWiim::GetMode( void ) const { MT::CScopeMutex lock( m_lock ); return m_mode; }
CORE::CString CFakeWiim::GetStatus( void ) const { MT::CScopeMutex lock( m_lock ); return m_status; }
UInt32 CFakeWiim::GetPresetPlayed( void ) const { MT::CScopeMutex lock( m_lock ); return m_presetPlayed; }
UInt32 CFakeWiim::GetTrackSkips( void ) const { MT::CScopeMutex lock( m_lock ); return m_skips; }
CORE::CString CFakeWiim::GetCommandLog( void ) const { MT::CScopeMutex lock( m_lock ); return m_commandLog; }
UInt32 CFakeWiim::GetRequestCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_requests; }

/*-------------------------------------------------------------------------*/

void
CFakeWiim::SetPlayback( const CString& status, Int32 mode, Int32 volume )
{
    MT::CScopeMutex lock( m_lock );
    m_status = status;
    m_mode = mode;
    m_volume = volume;
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CFakeWiim::AsLockable( void ) const
{
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFakeWiim::OnThreadStart( void* taskdata )
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFakeWiim::OnThreadCycle( void* taskdata )
{
    m_pulseGenerator->ForceDirectPulse();
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeWiim::Answer( const CString& command )
{
    // under the lock
    if ( "getStatusEx" == command )
    {
        return "{\"language\":\"en_us\",\"ssid\":\"WiiM Pro-1A2B\",\"firmware\":\"Linkplay.4.8.618780\",\"build\":\"release\","
               "\"project\":\"WiiM_Pro_with_gc4a\",\"uuid\":" + Quote( Uuid ) + ",\"MAC\":\"08:E9:F6:00:00:01\","
               "\"plm_support\":\"0x300016\",\"preset_key\":\"12\",\"security\":\"https/2.0\",\"DeviceName\":" + Quote( m_name ) +
               ",\"GroupName\":" + Quote( m_name ) + "}";
    }
    if ( "getPlayerStatusEx" == command )
    {
        const CString title = "Track " + CORE::UInt32ToString( m_track );
        return "{\"type\":\"0\",\"ch\":\"0\",\"mode\":" + Quote( CORE::Int32ToString( m_mode ) ) + ",\"loop\":\"4\",\"eq\":\"0\","
               "\"status\":" + Quote( m_status ) + ",\"curpos\":\"1000\",\"totlen\":\"180000\",\"Title\":" + Quote( Hex( title ) ) +
               ",\"Artist\":" + Quote( Hex( "The Fakes" ) ) + ",\"Album\":" + Quote( Hex( "Test Album" ) ) +
               ",\"vol\":" + Quote( CORE::Int32ToString( m_volume ) ) + ",\"mute\":" + Quote( m_muted ? "1" : "0" ) + "}";
    }
    if ( "getMetaInfo" == command )
    {
        return "{\"metaData\":{\"album\":\"unknow\",\"title\":\"Track " + CORE::UInt32ToString( m_track ) +
               "\",\"artist\":\"The Fakes\",\"albumArtURI\":\"un_known\",\"sampleRate\":\"44100\",\"bitDepth\":\"16\"}}";
    }
    if ( "getPresetInfo" == command )
    {
        if ( !m_presetsSupported )
            return "unknown command";
        return "{\"preset_num\":3,\"preset_list\":["
               "{\"number\":1,\"name\":\"Radio Paradise\",\"url\":\"http:\\/\\/stream.example.org\\/flac\",\"source\":\"RadioParadise\",\"picurl\":\"\"},"
               "{\"number\":2,\"name\":\"\",\"url\":\"unknow\",\"source\":\"Prime\",\"picurl\":\"\"},"
               "{\"number\":3,\"name\":\"Line In\",\"url\":\"unknow\",\"source\":\"Tidal\",\"picurl\":\"\"}]}";
    }

    const CString commandPrefix = "setPlayerCmd:";
    const bool isPlayerCommand = command.StartsWith( commandPrefix );
    const bool isPreset = command.StartsWith( "MCUKeyShortClick:" );
    if ( !isPlayerCommand && !isPreset )
        return "unknown command";
    if ( m_refusing )
        return "{\"status\":\"Failed\"}";

    if ( isPreset )
    {
        UInt32 number = CORE::StringToUInt32( command.CutChars( 17, true ), 0 );
        if ( number < 1 || number > 12 )
            return "{\"status\":\"Failed\"}";
        m_presetPlayed = number;
        m_mode = 10;
        m_status = "play";
        m_commandLog += command + "\n";
        return "OK";
    }
    const CString action = command.CutChars( commandPrefix.Length(), true );
    if ( "pause" == action )
        m_status = "pause";
    else
    if ( "resume" == action )
        m_status = "play";
    else
    if ( "stop" == action )
        m_status = "stop";
    else
    if ( "next" == action )
    {
        ++m_track;
        ++m_skips;
    }
    else
    if ( "prev" == action )
    {
        if ( m_track > 1 )
            --m_track;
    }
    else
    if ( action.StartsWith( "vol:" ) )
        m_volume = CORE::StringToInt32( action.CutChars( 4, true ), m_volume );
    else
    if ( action.StartsWith( "mute:" ) )
        m_muted = "1" == action.CutChars( 5, true );
    else
    if ( action.StartsWith( "switchmode:" ) )
    {
        const CString input = action.CutChars( 11, true );
        if ( "line-in" == input ) m_mode = 40;
        else if ( "bluetooth" == input ) m_mode = 41;
        else if ( "optical" == input ) m_mode = 43;
        else if ( "wifi" == input ) m_mode = 10;
        else return "{\"status\":\"Failed\"}";
    }
    else
        return "unknown command";
    m_commandLog += command + "\n";
    return "OK";
}

/*-------------------------------------------------------------------------*/

void
CFakeWiim::Handle( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
{
    MT::CScopeMutex lock( m_lock );
    ++m_requests;
    if ( m_offline )
    {
        Respond( response, 503, CString::Empty );
        return;
    }
    if ( request.requestType.Uppercase() != "GET" || request.requestUri != "/httpapi.asp" || !request.requestUriParams.StartsWith( "command=" ) )
    {
        Respond( response, 404, "Not Found" );
        return;
    }
    const CString command = WEB::CUrlPathTemplate::PercentDecode( request.requestUriParams.CutChars( 8, true ) );
    Respond( response, 200, Answer( command ) );
}

/*-------------------------------------------------------------------------*/
