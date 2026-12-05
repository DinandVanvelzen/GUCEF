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

#include "gucefCOM_CMcpLineClientTransport.h"

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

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
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CMcpLineClientTransport::CMcpLineClientTransport( void )
    : CIMcpClientTransport()
    , m_lock()
    , m_settings()
    , m_configured( false )
    , m_buffer( 4096, true )
    , m_connectionNumber( 0 )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpLineClientTransport::~CMcpLineClientTransport()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

bool
CMcpLineClientTransport::Configure( const CMcpClientSettings& settings, CORE::CString& problem )
{GUCEF_TRACE;

    if ( !CheckSettings( settings, problem ) )
        return false;
    MT::CScopeMutex lock( m_lock );
    Disconnect();
    m_settings = settings;
    m_configured = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpLineClientTransport::PrepareMessage( const SRequest& request, CORE::CString& messageText ) const
{GUCEF_TRACE;

    messageText = request.messageText;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpLineClientTransport::TakeResponse( const CORE::CString& requestIdText, CORE::CString& messageText )
{GUCEF_TRACE;

    const char* data = static_cast< const char* >( m_buffer.GetConstBufferPtr() );
    const UInt32 size = m_buffer.GetDataSize();
    UInt32 start = 0;
    bool found = false;
    for ( UInt32 i=0; i<size && !found; ++i )
    {
        if ( '\n' != data[ i ] )
            continue;
        const UInt32 length = i > start && '\r' == data[ i-1 ] ? i - start - 1 : i - start;
        if ( length > 0 )
        {
            // what the server says on its own, notifications and requests, has a method; the response has the id
            const CORE::CString line( data + start, length );
            CORE::CDataNode message;
            if ( CJsonRpcEndpoint::ParseJsonText( line, message ) && GUCEF_NULL == message.GetAttribute( "method" ) )
            {
                const CORE::CDataNode::TKeyValuePair* id = message.GetAttribute( "id" );
                if ( GUCEF_NULL != id && (*id).second.AsString() == requestIdText )
                {
                    messageText = line;
                    found = true;
                }
            }
        }
        start = i + 1;
    }
    if ( start > 0 )
    {
        CORE::CDynamicBuffer rest( size - start > 4096 ? size - start : 4096, true );
        if ( size > start )
            rest.CopyFrom( size - start, data + start );
        m_buffer = rest;
        m_buffer.SetDataSize( size - start );
    }
    return found;
}

/*-------------------------------------------------------------------------*/

bool
CMcpLineClientTransport::SendRequest( const SRequest& request, SResponse& response )
{GUCEF_TRACE;

    response.Clear();
    MT::CScopeMutex lock( m_lock );
    if ( !m_configured )
    {
        response.outcome = SEND_REFUSED;
        response.problem = "the transport has no settings";
        return false;
    }

    // a session belongs to the connection it was opened on
    CORE::CString sessionId = "connection-" + CORE::ToString( m_connectionNumber );
    if ( !request.sessionId.IsNULLOrEmpty() && ( !IsConnected() || request.sessionId != sessionId ) )
    {
        response.outcome = SEND_SESSION_LOST;
        response.problem = "the connection of the session is gone";
        return false;
    }
    if ( !IsConnected() )
    {
        m_buffer.SetDataSize( 0 );
        if ( !Connect( m_settings, response ) )
        {
            Disconnect();
            return false;
        }
        sessionId = "connection-" + CORE::ToString( ++m_connectionNumber );
    }
    response.sessionId = sessionId;

    CORE::CString messageText;
    if ( !PrepareMessage( request, messageText ) || messageText.HasChar( '\n' ) >= 0 )
    {
        response.outcome = SEND_REFUSED;
        response.problem = "the message cannot be sent as one line";
        return false;
    }
    if ( !SendMessageText( messageText ) )
    {
        Disconnect();
        response.outcome = SEND_CONNECT_FAILED;
        response.problem = "the connection did not take the message";
        return false;
    }
    if ( request.isNotification )
    {
        response.outcome = SEND_RESPONSE;
        return true;
    }

    const UInt32 timeoutInMs = ( request.timeoutInMs > 0 && request.timeoutInMs < m_settings.requestTimeoutMs ) ? request.timeoutInMs : m_settings.requestTimeoutMs;
    const UInt64 deadline = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + timeoutInMs;
    bool open = true;
    for ( ;; )
    {
        if ( TakeResponse( request.requestIdText, response.messageText ) )
        {
            response.outcome = SEND_RESPONSE;
            if ( !open )
                Disconnect();
            return true;
        }
        if ( m_buffer.GetDataSize() > m_settings.maxResponseBytes )
        {
            Disconnect();
            response.outcome = SEND_TOO_LARGE;
            response.problem = "the response is larger than " + CORE::ToString( m_settings.maxResponseBytes ) + " bytes";
            return false;
        }
        if ( !open )
        {
            Disconnect();
            response.outcome = SEND_CONNECT_FAILED;
            response.problem = "the connection ended before the response";
            return false;
        }
        const UInt64 now = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
        if ( now >= deadline )
        {
            response.outcome = SEND_TIMED_OUT;
            response.problem = "no response within " + CORE::ToString( timeoutInMs ) + " ms";
            return false;
        }
        const UInt64 remaining = deadline - now;
        open = Receive( m_buffer, remaining < 50 ? (UInt32) remaining : 50 );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
