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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefCOM_CIMcpClientTransport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace COM {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString CIMcpClientTransport::StreamableHttpTransportName = "streamable-http";
const CORE::CString CIMcpClientTransport::StdioTransportName = "stdio";
const CORE::CString CIMcpClientTransport::TcpTransportName = "tcp";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CIMcpClientTransport::SRequest::SRequest( void )
    : protocolVersion()
    , method()
    , name()
    , hasName( false )
    , paramHeaders()
    , bearerToken()
    , messageText()
    , requestIdText()
    , timeoutInMs( 0 )
    , routingHeaders( true )
    , sessionId()
    , isNotification( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIMcpClientTransport::SResponse::SResponse( void )
    : outcome( SEND_FAILED )
    , httpStatus( 0 )
    , contentType()
    , messageText()
    , problem()
    , sessionId()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CIMcpClientTransport::SResponse::Clear( void )
{GUCEF_TRACE;

    sessionId.Clear();
    outcome = SEND_FAILED;
    httpStatus = 0;
    contentType.Clear();
    messageText.Clear();
    problem.Clear();
}

/*-------------------------------------------------------------------------*/

CIMcpClientTransport::CIMcpClientTransport( void )
    : CORE::CITypeNamed()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CIMcpClientTransport::~CIMcpClientTransport()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const char*
CIMcpClientTransport::SendOutcomeToString( ESendOutcome outcome )
{GUCEF_TRACE;

    switch ( outcome )
    {
        case SEND_RESPONSE:         return "response";
        case SEND_CONNECT_FAILED:   return "connect-failed";
        case SEND_TLS_FAILED:       return "tls-failed";
        case SEND_TIMED_OUT:        return "timed-out";
        case SEND_TOO_LARGE:        return "too-large";
        case SEND_REFUSED:          return "refused";
        case SEND_SESSION_LOST:     return "session-lost";
        case SEND_FAILED:
        default:                    return "failed";
    }
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CIMcpClientTransport::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::COM::CIMcpClientTransport";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
