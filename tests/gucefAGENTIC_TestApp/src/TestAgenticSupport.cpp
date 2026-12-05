/*
 *  gucefAGENTIC_TestApp: tests of the gucefAGENTIC module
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

#include "TestAgenticSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace AGENTICTEST {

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

CFakeModelApi::CFakeModelApi( void )
    : m_lock()
    , m_answers()
    , m_next( 0 )
    , m_lastBody()
    , m_bodies()
{
}

/*-------------------------------------------------------------------------*/

void
CFakeModelApi::OnHttpRequest( const WEB::CHttpRequestData& request, WEB::CHttpResponseData& response )
{
    MT::CScopeMutex scope( m_lock );
    m_lastBody = request.content.GetDataSize() > 0 ? CORE::CString( std::string( (const char*) request.content.GetConstBufferPtr(), request.content.GetDataSize() ) ) : CORE::CString::Empty;
    m_bodies.push_back( m_lastBody );
    if ( m_answers.empty() )
    {
        response.statusCode = 500;
        return;
    }
    const std::pair< int, CORE::CString >& answer = m_answers[ m_next < m_answers.size() ? m_next : m_answers.size()-1 ];
    ++m_next;
    const bool isStream = 200 == answer.first && !( answer.second.STL_String().size() > 0 && '{' == answer.second.STL_String()[ 0 ] );
    response.statusCode = answer.first;
    response.contentType = isStream ? "text/event-stream" : "application/json";
    response.content.Clear( true );
    response.content.CopyFrom( answer.second.ByteSize() - 1, answer.second.C_String() );
}

/*-------------------------------------------------------------------------*/

void
CFakeModelApi::Answer( int status, const CORE::CString& body )
{
    MT::CScopeMutex scope( m_lock );
    m_answers.clear();
    m_answers.push_back( std::make_pair( status, body ) );
    m_next = 0;
    m_bodies.clear();
}

/*-------------------------------------------------------------------------*/

void
CFakeModelApi::ThenAnswer( int status, const CORE::CString& body )
{
    MT::CScopeMutex scope( m_lock );
    m_answers.push_back( std::make_pair( status, body ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeModelApi::LastBody( void )
{
    MT::CScopeMutex scope( m_lock );
    return m_lastBody;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeModelApi::Body( size_t number )
{
    MT::CScopeMutex scope( m_lock );
    return number < m_bodies.size() ? m_bodies[ number ] : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

size_t
CFakeModelApi::RequestCount( void )
{
    MT::CScopeMutex scope( m_lock );
    return m_bodies.size();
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
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "gucefAGENTIC_TestApp", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "gucefAGENTIC_TestApp", true );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false );
}

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTICTEST */

/*-------------------------------------------------------------------------*/
