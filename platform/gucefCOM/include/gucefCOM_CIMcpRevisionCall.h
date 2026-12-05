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

#ifndef GUCEF_COM_CIMCPREVISIONCALL_H
#define GUCEF_COM_CIMCPREVISIONCALL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_COM_MACROS_H
#include "gucefCOM_macros.h"
#define GUCEF_COM_MACROS_H
#endif /* GUCEF_COM_MACROS_H ? */

#ifndef GUCEF_COM_MCPTYPES_H
#include "gucefCOM_McpTypes.h"
#define GUCEF_COM_MCPTYPES_H
#endif /* GUCEF_COM_MCPTYPES_H ? */

#ifndef GUCEF_COM_CMCPREQUESTMETA_H
#include "gucefCOM_CMcpRequestMeta.h"
#define GUCEF_COM_CMCPREQUESTMETA_H
#endif /* GUCEF_COM_CMCPREQUESTMETA_H ? */

#ifndef GUCEF_COM_CMCPPRINCIPAL_H
#include "gucefCOM_CMcpPrincipal.h"
#define GUCEF_COM_CMCPPRINCIPAL_H
#endif /* GUCEF_COM_CMCPPRINCIPAL_H ? */

#ifndef GUCEF_COM_CMCPLEGACYSESSION_H
#include "gucefCOM_CMcpLegacySession.h"
#define GUCEF_COM_CMCPLEGACYSESSION_H
#endif /* GUCEF_COM_CMCPLEGACYSESSION_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      PREDEFINITIONS                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

class CMcpChannel;
class CMcpServer;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The request a protocol revision is asked about, as the server hands it to the revision: what it is, and the ways to
 *  answer it. Lives on the protocol thread of the server for the duration of the call only.
 */
class GUCEF_COM_PUBLIC_CPP CIMcpRevisionCall
{
    public:

    CIMcpRevisionCall( void );

    virtual ~CIMcpRevisionCall();

    virtual CMcpServer& GetServer( void ) = 0;

    virtual CMcpChannel& GetChannel( void ) = 0;

    virtual const CORE::CString& GetMethod( void ) const = 0;

    virtual const CMcpPrincipal& GetPrincipal( void ) const = 0;

    /** The context of the request: protocol version, client identity and capabilities */
    virtual CMcpRequestMeta& GetMeta( void ) = 0;

    /** What the request is about, for the events and the audit record */
    virtual void SetTarget( const CORE::CString& target ) = 0;

    /** Opens the session of the channel, replacing one it had. The session is of the revision that serves the request */
    virtual CMcpLegacySession& OpenSession( void ) = 0;

    /** The version a handshake asking for 'requested' gets: that one when an enabled handshake revision has it, else the newest of those */
    virtual CORE::CString NegotiateSessionVersion( const CORE::CString& requested ) const = 0;

    /** Writes the identity of the server as a child of 'parent' named 'name' and gives its instructions, empty when it has none */
    virtual void AddServerInfo( CORE::CDataNode& parent, const CORE::CString& name, CORE::CString& instructions ) const = 0;

    /** Whether the access policy lets the principal see the resource */
    virtual bool IsResourceVisible( const CORE::CString& uri ) const = 0;

    virtual void SendResult( CORE::CDataNode& result ) = 0;

    virtual void SendError( Int32 code, const CORE::CString& message, const CORE::CDataNode* data = GUCEF_NULL ) = 0;

    private:

    CIMcpRevisionCall( const CIMcpRevisionCall& src );
    CIMcpRevisionCall& operator=( const CIMcpRevisionCall& src );
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_COM_CIMCPREVISIONCALL_H ? */
