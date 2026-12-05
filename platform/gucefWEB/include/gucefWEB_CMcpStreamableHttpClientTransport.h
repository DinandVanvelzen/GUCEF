/*
 *  gucefWEB: GUCEF module providing Web application functionality
 *  for standardized protocols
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

#ifndef GUCEF_WEB_CMCPSTREAMABLEHTTPCLIENTTRANSPORT_H
#define GUCEF_WEB_CMCPSTREAMABLEHTTPCLIENTTRANSPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#include "gucefCOM_CIMcpClientTransport.h"
#define GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#endif /* GUCEF_COM_CIMCPCLIENTTRANSPORT_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace WEB {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The client side of the Streamable HTTP transport of MCP (factory name "streamable-http" in the client transport
 *  factory of CComGlobal): every request is a POST to the URL of the settings with the JSON-RPC request as its body,
 *  Authorization: Bearer when there is a token, MCP-Protocol-Version, Mcp-Method, Mcp-Name and the Mcp-Param headers.
 *  The answer is a JSON body, or an event stream that is read up to the event with the response to the request.
 *
 *  The request runs on the calling thread through CHTTPClient::Execute(). The TLS peer is always verified; with a
 *  caBundlePath only those authorities are trusted. Redirects are not followed, so the token never goes to another
 *  host. Plain http:// is refused for another than a loopback host unless the settings allow it.
 */
class GUCEF_WEB_PUBLIC_CPP CMcpStreamableHttpClientTransport : public COM::CIMcpClientTransport
{
    public:

    CMcpStreamableHttpClientTransport( void );

    virtual ~CMcpStreamableHttpClientTransport() GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetTransportName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual bool Configure( const COM::CMcpClientSettings& settings, CORE::CString& problem ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool SendRequest( const SRequest& request, SResponse& response ) GUCEF_VIRTUAL_OVERRIDE;

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  A header value as it is sent: as it is when it is visible ASCII with spaces or tabs inside only, otherwise
     *  "=?base64?<base64 of the UTF-8 bytes>?=", the form the Streamable HTTP transport defines for other values
     */
    static CORE::CString EncodeHeaderValue( const CORE::CString& value );

    /**
     *  Finds the JSON-RPC response with the id in the body of an event stream
     *  @return whether one of its events holds it; it is put in 'messageText'
     */
    static bool FindResponseInEventStream( const void* data           ,
                                           UInt32 dataSize            ,
                                           const CORE::CString& idText,
                                           UInt32 maxEventBytes       ,
                                           CORE::CString& messageText );

    /** Whether the host of a URL is this computer: 127.0.0.0/8, localhost or ::1 */
    static bool IsLoopbackHost( const CORE::CString& hostName );

    private:

    CMcpStreamableHttpClientTransport( const CMcpStreamableHttpClientTransport& src );
    CMcpStreamableHttpClientTransport& operator=( const CMcpStreamableHttpClientTransport& src );

    mutable MT::CMutex m_lock;
    COM::CMcpClientSettings m_settings;
    bool m_configured;
    CHTTPClient m_httpClient;
};

typedef CORE::CTFactory< COM::CIMcpClientTransport, CMcpStreamableHttpClientTransport, MT::CMutex > TMcpStreamableHttpClientTransportFactory;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace WEB */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_WEB_CMCPSTREAMABLEHTTPCLIENTTRANSPORT_H ? */
