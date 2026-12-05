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

#ifndef GUCEF_COM_CMCPCLIENT_H
#define GUCEF_COM_CMCPCLIENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_CORE_CFUTURERESULT_H
#include "gucefCORE_CFutureResult.h"
#define GUCEF_CORE_CFUTURERESULT_H
#endif /* GUCEF_CORE_CFUTURERESULT_H ? */

#ifndef GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#include "gucefCOM_CIMcpClientTransport.h"
#define GUCEF_COM_CIMCPCLIENTTRANSPORT_H
#endif /* GUCEF_COM_CIMCPCLIENTTRANSPORT_H ? */

#ifndef GUCEF_COM_CMCPCLIENTSETTINGS_H
#include "gucefCOM_CMcpClientSettings.h"
#define GUCEF_COM_CMCPCLIENTSETTINGS_H
#endif /* GUCEF_COM_CMCPCLIENTSETTINGS_H ? */

#ifndef GUCEF_COM_CMCPCLIENTTOOLRESULT_H
#include "gucefCOM_CMcpClientToolResult.h"
#define GUCEF_COM_CMCPCLIENTTOOLRESULT_H
#endif /* GUCEF_COM_CMCPCLIENTTOOLRESULT_H ? */

#ifndef GUCEF_COM_CIMCPPROTOCOLREVISION_H
#include "gucefCOM_CIMcpProtocolRevision.h"
#define GUCEF_COM_CIMCPPROTOCOLREVISION_H
#endif /* GUCEF_COM_CIMCPPROTOCOLREVISION_H ? */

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

class CMcpClient;
typedef CORE::CTSharedPtr< CMcpClient, MT::CMutex > CMcpClientPtr;

/**
 *  The client side of the Model Context Protocol, revision 2026-07-28: stateless requests whose _meta carries the
 *  protocol version, the client identity and the client capabilities, which declare the tasks extension
 *  (io.modelcontextprotocol/tasks). A server can then answer a long tools/call with a task, which the client follows
 *  with GetTask() until it is final and can stop with CancelTask().
 *
 *  The JSON-RPC envelope (ids, error responses) is that of CJsonRpcEndpoint; a CIMcpClientTransport carries each
 *  request, made by name from the client transport factory of CComGlobal ("streamable-http" with gucefWEB loaded) or
 *  given with SetTransport().
 *
 *  The synchronous calls run on the calling thread and block it until the response or the deadline. The *Async()
 *  calls queue the same work as a task on the pool of the task manager that the settings name and return its future;
 *  TryGetAsyncResult() gives the outcome once it is ready. The client owns no thread and no timer.
 *  Every call can be made from any thread, also several at once.
 *
 *  The bearer token is read from the token file of the settings whenever the file changed, kept in memory only and
 *  never logged.
 */
class GUCEF_COM_PUBLIC_CPP CMcpClient : public CORE::CTSharedObjCreator< CMcpClient, MT::CMutex >
{
    public:

    /** A client held by a shared pointer, which GetSharedPtr() gives as well */
    static CMcpClientPtr Create( void );

    CMcpClientPtr GetSharedPtr( void ) const;

    virtual ~CMcpClient() GUCEF_VIRTUAL_OVERRIDE;

    /**
     *  Takes the settings. Without a transport given with SetTransport() the transport is made through the factory
     *  by the transportType of the settings. Requests in progress end with the settings they started with.
     *  @return false when the settings are not usable or the transport cannot work with them; nothing changes then
     */
    bool SetSettings( const CMcpClientSettings& settings );

    CMcpClientSettings GetSettings( void ) const;

    /** Uses this transport instead of one of the factory; it is configured with the settings at once when there are any */
    bool SetTransport( const CIMcpClientTransportPtr& transport );

    CIMcpClientTransportPtr GetTransport( void ) const;

    /**
     *  tools/list, following the pages. 'tools' becomes an array node of the Tool objects.
     *  The x-mcp-header annotations of the input schemas are remembered for CallTool().
     */
    bool ListTools( CORE::CDataNode& tools, CMcpClientToolResult& outcome );

    /**
     *  tools/call. The arguments that the tool mirrors into headers (x-mcp-header, known from ListTools(), which is
     *  done once by itself when the server says headers are missing) are sent as Mcp-Param headers.
     *  @param arguments    an object node
     *  @return true when the server answered with a tool result or a task: a tool result with isError is a success
     *          of the request with errorClass MCPCLIENT_ERROR_TOOL. False for a transport, auth or protocol error
     */
    bool CallTool( const CORE::CString& toolName, const CORE::CDataNode& arguments, CMcpClientToolResult& result );

    /** tasks/get: the task, with the tool result once it completed */
    bool GetTask( const CORE::CString& taskId, CMcpClientToolResult& result );

    /** tasks/cancel: asks the server to stop the task; GetTask() shows when it did */
    bool CancelTask( const CORE::CString& taskId, CMcpClientToolResult& result );

    CORE::CFutureResult ListToolsAsync( void );

    CORE::CFutureResult CallToolAsync( const CORE::CString& toolName, const CORE::CDataNode& arguments );

    CORE::CFutureResult GetTaskAsync( const CORE::CString& taskId );

    CORE::CFutureResult CancelTaskAsync( const CORE::CString& taskId );

    /**
     *  The outcome of a call made with one of the *Async() functions, once its future is ready.
     *  @param tools    receives the tools of ListToolsAsync(), when given
     *  @return false while the future is not ready or when it is not one of a CMcpClient
     */
    static bool TryGetAsyncResult( const CORE::CFutureResult& future, CMcpClientToolResult& result, CORE::CDataNode* tools = GUCEF_NULL );

    /** The protocol version agreed with the server; empty until the first request settled it */
    CORE::CString GetProtocolVersion( void ) const;

    /** The requests the JSON-RPC endpoint still waits for: 0 when no call is in progress */
    UInt32 GetPendingCallCount( void ) const;

    virtual const CORE::CString& GetClassTypeName( void ) const;

    private:

    friend class CORE::CTSharedObjCreator< CMcpClient, MT::CMutex >;

    /** The revision and session requests are made with, agreed with the server first when needed */
    bool Negotiate( CIMcpProtocolRevisionPtr& revision, CORE::CString& sessionId, CMcpClientToolResult& outcome );

    bool Handshake( const CIMcpProtocolRevisionPtr& revision, CORE::CString& sessionId, CMcpClientToolResult& outcome );

    void ForgetRevision( void );

    /** One request in a given revision */
    bool ExchangeAs( const CIMcpProtocolRevisionPtr& revision        ,
                     const CORE::CString& sessionId                  ,
                     const CORE::CString& method                     ,
                     const CORE::CString& name                       ,
                     bool hasName                                    ,
                     const CORE::CDataNode& params                   ,
                     const CORE::CString::StringMap* paramHeaders    ,
                     CORE::CDataNode& resultNode                     ,
                     CORE::CDataNode* errorData                      ,
                     CORE::CString* newSessionId                     ,
                     bool logFailure                                 ,
                     CMcpClientToolResult& outcome                   );

    class CEndpointBridge;

    /** An argument a tool mirrors into a header: the header name, the property path to it and its schema type */
    struct SHeaderParam
    {
        CORE::CString headerName;
        CORE::CString::StringVector path;
        CORE::CString type;
    };
    typedef GUCEF::vector< SHeaderParam > THeaderParamVector;
    typedef GUCEF::map< CORE::CString, THeaderParamVector > TToolHeaderParamMap;

    CMcpClient( void );
    CMcpClient( const CMcpClient& src );
    CMcpClient& operator=( const CMcpClient& src );

    /** One request: true when a result object came back, which is put in 'resultNode' */
    bool Exchange( const CORE::CString& method                      ,
                   const CORE::CString& name                        ,
                   bool hasName                                     ,
                   const CORE::CDataNode& params                    ,
                   const CORE::CString::StringMap* paramHeaders     ,
                   CORE::CDataNode& resultNode                      ,
                   CMcpClientToolResult& outcome                    );

    bool CallToolOnce( const CORE::CString& toolName, const CORE::CDataNode& arguments, bool& knownTool, CMcpClientToolResult& result );

    /** The bearer token of the token file, read again when the file changed. False with the reason when it cannot be used */
    bool GetBearerToken( const CMcpClientSettings& settings, CORE::CString& token, CORE::CString& problem );

    void RememberHeaderParams( const CORE::CDataNode& tools );

    /** The Mcp-Param headers of a call; false when the tool is not known from tools/list */
    bool GetParamHeaders( const CORE::CString& toolName, const CORE::CDataNode& arguments, CORE::CString::StringMap& headers ) const;

    static void CollectHeaderParams( const CORE::CDataNode& schema, CORE::CString::StringVector& path, THeaderParamVector& params );

    CORE::CFutureResult QueueAsync( int operation, const CORE::CString& name, const CORE::CDataNode* arguments );

    void BuildMeta( const CMcpClientSettings& settings );

    void LogFailure( const CORE::CString& method, const CMcpClientToolResult& outcome ) const;

    private:

    mutable MT::CMutex m_settingsLock;
    CMcpClientSettings m_settings;
    bool m_hasSettings;
    CIMcpClientTransportPtr m_transport;
    bool m_transportGiven;
    UInt64 m_nextProgressToken;
    CORE::CDataNode m_meta;                 /**< the _meta of every request, made from the settings */

    mutable MT::CMutex m_endpointLock;
    CEndpointBridge* m_bridge;              /**< the JSON-RPC endpoint and what it writes and answers */

    mutable MT::CMutex m_tokenLock;
    CORE::CString m_tokenFile;              /**< the file m_token was read from */
    CORE::CString m_token;
    CORE::CString m_tokenProblem;
    bool m_tokenStatKnown;
    bool m_tokenReadInsideTimeResolution;
    UInt64 m_tokenFileSize;
    UInt64 m_tokenModifiedInMs;

    mutable MT::CMutex m_negotiationLock;   /**< held while the revision is agreed: other calls wait for it */
    CIMcpProtocolRevisionPtr m_revision;    /**< the one agreed with the server, null until then */
    CORE::CString m_sessionId;
    mutable MT::CMutex m_toolsLock;
    TToolHeaderParamMap m_headerParams;
    bool m_toolsListed;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CMCPCLIENT_H ? */
