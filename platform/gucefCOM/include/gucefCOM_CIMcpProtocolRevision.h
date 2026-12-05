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

#ifndef GUCEF_COM_CIMCPPROTOCOLREVISION_H
#define GUCEF_COM_CIMCPPROTOCOLREVISION_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTSHAREDPTR_H
#include "CTSharedPtr.h"
#define GUCEF_CORE_CTSHAREDPTR_H
#endif /* GUCEF_CORE_CTSHAREDPTR_H ? */

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

#ifndef GUCEF_COM_MCPTYPES_H
#include "gucefCOM_McpTypes.h"
#define GUCEF_COM_MCPTYPES_H
#endif /* GUCEF_COM_MCPTYPES_H ? */

#ifndef GUCEF_COM_CMCPHEADERRULES_H
#include "gucefCOM_CMcpHeaderRules.h"
#define GUCEF_COM_CMCPHEADERRULES_H
#endif /* GUCEF_COM_CMCPHEADERRULES_H ? */

#ifndef GUCEF_COM_CIMCPREVISIONCALL_H
#include "gucefCOM_CIMcpRevisionCall.h"
#define GUCEF_COM_CIMCPREVISIONCALL_H
#endif /* GUCEF_COM_CIMCPREVISIONCALL_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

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
 *  One revision of the Model Context Protocol as a server speaks it. The server core asks the revision of a request
 *  wherever revisions differ and never compares version strings. A revision holds no state: one object serves every
 *  server, channel and request, and its operations are called on the protocol thread of the server asking.
 *
 *  A revision is made available by registering it (CMcpProtocolRevisionRegistry), which gucefCOM does for those built
 *  into it and which an application or plugin can do for others. A later revision normally derives from an earlier one.
 */
class GUCEF_COM_PUBLIC_CPP CIMcpProtocolRevision
{
    public:

    CIMcpProtocolRevision( void );

    virtual ~CIMcpProtocolRevision();

    /** The version string, "2026-07-28". Revisions are ordered by it, newest first */
    virtual const CORE::CString& GetVersion( void ) const = 0;

    /** MCP_ERA_MODERN: every request carries its context. MCP_ERA_LEGACY: a handshake carries it for a session */
    virtual EMcpProtocolEra GetEra( void ) const = 0;

    /** Whether a server whose settings say nothing about the revision serves it */
    virtual bool IsEnabledByDefault( void ) const;

    /**
     *  How strongly the revision claims a request, 0 not at all. The enabled revision with the strongest claim serves it,
     *  of equal claims the newest.
     *  @param metaVersion          the protocol version named in _meta of the request, null when it names none
     *  @param channelInSession     the channel says the request belongs to a handshake made earlier
     */
    virtual UInt32 ClaimRequest( const SJsonRpcRequest& request      ,
                                 const CORE::CString* metaVersion    ,
                                 bool channelInSession               ) const = 0;

    /** Fills the context of the call. False with the error to answer with */
    virtual bool ReadRequestContext( CIMcpRevisionCall& call            ,
                                     const CORE::CDataNode* params      ,
                                     Int32& errorCode                   ,
                                     CORE::CString& errorMessage        ) const = 0;

    virtual void GetHeaderRules( const CORE::CString& method, CMcpHeaderRules& rules ) const;

    /** Methods only this revision has. True when the method was one of them and was answered */
    virtual bool HandleMethod( CIMcpRevisionCall& call, const CORE::CDataNode* params ) const;

    /** Whether the revision has a method the server core implements, "tools/list" and the like */
    virtual bool HasMethod( const CORE::CString& method ) const = 0;

    /** Adds what every result of the revision carries; 'serverInfo' is null when the server leaves its identity out */
    virtual void FinishResult( CORE::CDataNode& result, const CORE::CDataNode* serverInfo ) const;

    virtual void AddCacheHints( CORE::CDataNode& result, UInt32 ttlMs, EMcpCacheScope scope ) const;

    /** The error code for a resource that does not exist */
    virtual Int32 GetResourceNotFoundCode( void ) const = 0;

    /** Whether a call can end with a request for input from the client that the client answers with a retry */
    virtual bool SupportsInputRequired( void ) const = 0;

    /** Whether the close of a channel that carries one request cancels it */
    virtual bool CancelsExchangeRequestOnClose( void ) const = 0;

    /** Whether a cancellation notification on another channel cancels a request of a channel that carries one request */
    virtual bool TakesExchangeCancelNotification( void ) const = 0;

    // The client role

    /** Whether CMcpClient can speak the revision */
    virtual bool IsClientCapable( void ) const;

    /**
     *  Prepares the params of a request of a client that speaks the revision.
     *  @param meta             the _meta the client has for a revision that carries the context in every request
     *  @param routingHeaders   set when a transport with headers mirrors method and target of the request in them
     */
    virtual void PrepareClientRequest( const CORE::CDataNode& meta, CORE::CDataNode& params, bool& routingHeaders ) const;

    /**
     *  The handshake that opens a connection, for a revision that has one.
     *  @param doneNotification     what the client sends once the handshake is answered
     *  @return false when the revision has no handshake
     */
    virtual bool GetClientHandshake( const CORE::CString& clientName     ,
                                     const CORE::CString& clientVersion  ,
                                     CORE::CString& method               ,
                                     CORE::CDataNode& params             ,
                                     CORE::CString& doneNotification     ) const;

    private:

    CIMcpProtocolRevision( const CIMcpProtocolRevision& src );
    CIMcpProtocolRevision& operator=( const CIMcpProtocolRevision& src );
};

typedef CORE::CTSharedPtr< CIMcpProtocolRevision, MT::CMutex >   CIMcpProtocolRevisionPtr;

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CIMCPPROTOCOLREVISION_H ? */
