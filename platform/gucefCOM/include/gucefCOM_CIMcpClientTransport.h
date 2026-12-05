/*
 *  gucefCOM: GUCEF module providing communication implementations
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

#ifndef GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#define GUCEF_COM_CIMCPCLIENTTRANSPORT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CITYPENAMED_H
#include "CITypeNamed.h"
#define GUCEF_CORE_CITYPENAMED_H
#endif /* GUCEF_CORE_CITYPENAMED_H ? */

#ifndef GUCEF_CORE_CTABSTRACTFACTORY_H
#include "CTAbstractFactory.h"
#define GUCEF_CORE_CTABSTRACTFACTORY_H
#endif /* GUCEF_CORE_CTABSTRACTFACTORY_H ? */

#ifndef GUCEF_COM_CMCPCLIENTSETTINGS_H
#include "gucefCOM_CMcpClientSettings.h"
#define GUCEF_COM_CMCPCLIENTSETTINGS_H
#endif /* GUCEF_COM_CMCPCLIENTSETTINGS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  Carries one JSON-RPC request of a CMcpClient to an MCP server and returns the response to it: the client side of
 *  a transport. Transports are made by name through the client transport factory of CComGlobal,
 *  GetMcpClientTransportFactory(); gucefWEB registers "streamable-http".
 *
 *  SendRequest() blocks the calling thread until the response with the id of the request came, the deadline passed or
 *  the request failed. It may be called from several threads at once: every call is a request of its own.
 *  A transport never logs the bearer token.
 */
class GUCEF_COM_PUBLIC_CPP CIMcpClientTransport : public virtual CORE::CITypeNamed
{
    public:

    static const CORE::CString StreamableHttpTransportName;     /**< "streamable-http", registered by gucefWEB */
    static const CORE::CString StdioTransportName;              /**< "stdio": a server started as a child process */
    static const CORE::CString TcpTransportName;                /**< "tcp": the line framing of stdio over TCP, with TLS for a tls:// url */

    /** How a request ended */
    enum ESendOutcome
    {
        SEND_RESPONSE       ,   /**< the server answered: see httpStatus and messageText */
        SEND_CONNECT_FAILED ,   /**< the server could not be reached, or the connection was lost */
        SEND_TLS_FAILED     ,   /**< the secure connection failed: an untrusted or mismatching certificate, a failed handshake */
        SEND_TIMED_OUT      ,   /**< the deadline passed */
        SEND_TOO_LARGE      ,   /**< the response was larger than the limit of the settings */
        SEND_REFUSED        ,   /**< the transport refused to send it: the settings do not allow it */
        SEND_SESSION_LOST   ,   /**< the connection the session of the request belonged to is gone: nothing was sent */
        SEND_FAILED             /**< anything else */
    };

    /** One request. The header values are the plain values: the transport encodes them as its wire format needs */
    struct GUCEF_COM_PUBLIC_CPP SRequest
    {
        CORE::CString protocolVersion;          /**< MCP-Protocol-Version */
        CORE::CString method;                   /**< Mcp-Method */
        CORE::CString name;                     /**< Mcp-Name: the tool name, prompt name or resource URI; see hasName */
        bool hasName;
        CORE::CString::StringMap paramHeaders;  /**< Mcp-Param-<key>: the arguments a tool mirrors into headers */
        CORE::CString bearerToken;              /**< empty: no Authorization */
        CORE::CString messageText;              /**< the JSON-RPC request */
        CORE::CString requestIdText;            /**< the id of the request as text, to find the response by */
        UInt32 timeoutInMs;                     /**< the deadline of the request, its answer included */
        bool routingHeaders;                    /**< default true: method and name are mirrored in headers where the transport has those */
        CORE::CString sessionId;                /**< the session a server gave at the handshake; empty: none */
        bool isNotification;                    /**< default false: true when nothing answers the message */

        SRequest( void );
    };

    struct GUCEF_COM_PUBLIC_CPP SResponse
    {
        ESendOutcome outcome;
        Int32 httpStatus;                       /**< the status of an HTTP response; 0 for none or another transport */
        CORE::CString contentType;              /**< the media type of the response body, as the server named it */
        CORE::CString messageText;              /**< the JSON-RPC response with the id of the request, or the body of the response when none had it */
        CORE::CString problem;                  /**< why the request failed, for a log line */
        CORE::CString sessionId;                /**< a session the server opened with this response */

        SResponse( void );

        void Clear( void );
    };

    CIMcpClientTransport( void );

    virtual ~CIMcpClientTransport() GUCEF_VIRTUAL_OVERRIDE;

    /** The name the transport is registered with in the factory */
    virtual const CORE::CString& GetTransportName( void ) const = 0;

    /**
     *  Takes the settings of the client: the URL, the trusted authorities, the timeouts and the limits.
     *  Requests in progress finish with the settings they started with.
     *  @return false with the reason in 'problem' when the transport cannot work with them
     */
    virtual bool Configure( const CMcpClientSettings& settings, CORE::CString& problem ) = 0;

    /**
     *  Sends the request and waits for its response, on the calling thread.
     *  @return whether the server answered (SEND_RESPONSE); the details are in 'response' either way
     */
    virtual bool SendRequest( const SRequest& request, SResponse& response ) = 0;

    static const char* SendOutcomeToString( ESendOutcome outcome );

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    CIMcpClientTransport( const CIMcpClientTransport& src );
    CIMcpClientTransport& operator=( const CIMcpClientTransport& src );
};

typedef CORE::CTAbstractFactory< CORE::CString, CIMcpClientTransport, MT::CMutex >    CMcpClientTransportFactory;
typedef CMcpClientTransportFactory::TProductPtr                                         CIMcpClientTransportPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CIMCPCLIENTTRANSPORT_H ? */
