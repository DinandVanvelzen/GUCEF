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

#ifndef GUCEF_AGENTIC_TESTAPP_TESTAGENTICSUPPORT_H
#define GUCEF_AGENTIC_TESTAPP_TESTAGENTICSUPPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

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

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace AGENTICTEST {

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

/** A model API that answers every request with the next prepared response, and then again with the last one */
class CFakeModelApi : public IFakeHttpHandler
{
    public:

    CFakeModelApi( void );

    virtual void OnHttpRequest( const GUCEF::WEB::CHttpRequestData& request, GUCEF::WEB::CHttpResponseData& response ) GUCEF_VIRTUAL_OVERRIDE;

    /** Forgets what was prepared and prepares one response */
    void Answer( int status, const GUCEF::CORE::CString& body );

    /** A response for the request after those already prepared */
    void ThenAnswer( int status, const GUCEF::CORE::CString& body );

    GUCEF::CORE::CString LastBody( void );

    /** The body of the request with this number, the first is 0; empty when there is none */
    GUCEF::CORE::CString Body( size_t number );

    size_t RequestCount( void );

    private:

    GUCEF::MT::CMutex m_lock;
    std::vector< std::pair< int, GUCEF::CORE::CString > > m_answers;
    size_t m_next;
    GUCEF::CORE::CString m_lastBody;
    std::vector< GUCEF::CORE::CString > m_bodies;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

bool Contains( const GUCEF::CORE::CString& text, const GUCEF::CORE::CString& part );

bool EnsureJsonCodec( void );

/*-------------------------------------------------------------------------*/

}; /* namespace AGENTICTEST */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_AGENTIC_TESTAPP_TESTAGENTICSUPPORT_H ? */
