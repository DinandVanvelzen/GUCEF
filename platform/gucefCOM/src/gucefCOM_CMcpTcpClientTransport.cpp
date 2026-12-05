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

#include "gucefCOM_CMcpTcpClientTransport.h"

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_MCPTYPES_H
#include "gucefCOM_McpTypes.h"
#define GUCEF_COM_MCPTYPES_H
#endif /* GUCEF_COM_MCPTYPES_H ? */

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

/** A connection with what came in on it */
class CMcpTcpClientTransport::CConnection : public CORE::CObserver
{
    public:

    CORE::PulseGeneratorPtr pulseGenerator;
    COMCORE::CTlsClientConnection socket;
    CORE::CDynamicBuffer received;
    bool connected;
    bool closed;
    bool tlsFailed;

    CConnection( const CORE::PulseGeneratorPtr& pulses )
        : CORE::CObserver()
        , pulseGenerator( pulses )
        , socket( pulses, false )
        , received( 4096, true )
        , connected( false )
        , closed( false )
        , tlsFailed( false )
    {
        SubscribeTo( &socket );
    }

    virtual ~CConnection()
    {
        UnsubscribeAllFromObserver();
        socket.Close();
    }

    void Pulse( void )
    {
        pulseGenerator->ForceDirectPulse();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "GUCEF::COM::CMcpTcpClientTransport::CConnection";
        return classTypeName;
    }

    protected:

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( COMCORE::CTCPConnection::ConnectedEvent == eventId )
            connected = true;
        else
        if ( COMCORE::CTCPConnection::DisconnectedEvent == eventId || COMCORE::CTCPConnection::SocketErrorEvent == eventId )
            closed = true;
        else
        if ( COMCORE::CTlsClientConnection::TlsErrorEvent == eventId )
            tlsFailed = true;
        else
        if ( COMCORE::CTCPConnection::DataRecievedEvent == eventId )
        {
            const CORE::CDynamicBuffer& data = static_cast< COMCORE::CTCPConnection::TDataRecievedEventData* >( eventData )->GetData();
            received.Append( data.GetConstBufferPtr(), data.GetDataSize() );
        }
    }
};

/*-------------------------------------------------------------------------*/

CMcpTcpClientTransport::CMcpTcpClientTransport( void )
    : CMcpLineClientTransport()
    , m_connection( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpTcpClientTransport::~CMcpTcpClientTransport()
{GUCEF_TRACE;

    Disconnect();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpTcpClientTransport::GetTransportName( void ) const
{GUCEF_TRACE;

    return TcpTransportName;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::SplitUrl( const CORE::CString& url, CORE::CString& hostAndPort, bool& useTls )
{GUCEF_TRACE;

    const CORE::CString lower = url.Lowercase();
    useTls = lower.StartsWith( "tls://" );
    if ( !useTls && !lower.StartsWith( "tcp://" ) )
        return false;
    hostAndPort = url.CutChars( 6, true );
    return hostAndPort.HasChar( ':' ) > 0 && hostAndPort.HasChar( '/' ) < 0;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const
{GUCEF_TRACE;

    CORE::CString hostAndPort;
    bool useTls = false;
    if ( !SplitUrl( settings.url, hostAndPort, useTls ) )
    {
        problem = "the url must be tcp://host:port or tls://host:port";
        return false;
    }
    const CORE::CString host = hostAndPort.SubstrToChar( ':', true );
    if ( !useTls && !settings.allowPlainHttp && host != "localhost" && !host.StartsWith( "127." ) )
    {
        problem = "plain TCP goes to this computer only; use tls:// for another";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::Connect( const CMcpClientSettings& settings, SResponse& response )
{GUCEF_TRACE;

    Disconnect();
    CORE::CString hostAndPort;
    bool useTls = false;
    SplitUrl( settings.url, hostAndPort, useTls );
    m_connection = GUCEF_NEW CConnection( CORE::CPulseGenerator::CreateSharedObj() );

    const CORE::CString host = hostAndPort.SubstrToChar( ':', true );
    const UInt16 port = CORE::StringToUInt16( hostAndPort.CutChars( host.Length() + 1, true ) );
    bool started = false;
    if ( useTls )
    {
        COMCORE::CTlsSettings tls;
        if ( !settings.caBundlePath.IsNULLOrEmpty() )
        {
            tls.SetUseSystemTrust( false );
            tls.SetCaBundlePath( settings.caBundlePath );
        }
        started = m_connection->socket.ConnectTo( host, port, &tls, false );
    }
    else
    {
        started = m_connection->socket.ConnectTo( host, port, false );
    }

    const UInt64 deadline = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + settings.connectTimeoutMs;
    while ( started && !m_connection->connected && !m_connection->closed && !m_connection->tlsFailed &&
            CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() < deadline )
    {
        m_connection->Pulse();
        MT::ThreadDelay( 1 );
    }
    if ( m_connection->connected && !m_connection->closed )
        return true;

    response.outcome = m_connection->tlsFailed ? SEND_TLS_FAILED : ( started && !m_connection->closed ? SEND_TIMED_OUT : SEND_CONNECT_FAILED );
    response.problem = "no connection to " + hostAndPort;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::IsConnected( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_connection )
        return false;
    m_connection->Pulse();     // a close by the server shows here
    return m_connection->connected && !m_connection->closed;
}

/*-------------------------------------------------------------------------*/

void
CMcpTcpClientTransport::Disconnect( void )
{GUCEF_TRACE;

    GUCEF_DELETE m_connection;
    m_connection = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::PrepareMessage( const SRequest& request, CORE::CString& messageText ) const
{GUCEF_TRACE;

    messageText = request.messageText;
    if ( request.bearerToken.IsNULLOrEmpty() )
        return true;

    CORE::CDataNode message;
    if ( !CJsonRpcEndpoint::ParseJsonText( request.messageText, message ) )
        return false;
    CORE::CDataNode* params = message.FindChild( "params" );
    if ( GUCEF_NULL == params )
        params = message.AddChild( "params", GUCEF_DATATYPE_OBJECT );
    CORE::CDataNode* meta = params->FindChild( "_meta" );
    if ( GUCEF_NULL == meta )
        meta = params->AddChild( "_meta", GUCEF_DATATYPE_OBJECT );
    meta->SetAttribute( CMcpMetaKeys::GucefAuthToken, CORE::CVariant( request.bearerToken ) );
    return CJsonRpcEndpoint::ToJsonText( message, messageText );
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::SendMessageText( const CORE::CString& messageText )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_connection )
        return false;
    const CORE::CString line = messageText + "\n";
    return m_connection->socket.Send( line.C_String(), line.ByteSize() - 1 );
}

/*-------------------------------------------------------------------------*/

bool
CMcpTcpClientTransport::Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_connection )
        return false;
    const UInt64 deadline = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + waitInMs;
    do
    {
        m_connection->Pulse();
        if ( m_connection->received.GetDataSize() > 0 || m_connection->closed )
            break;
        MT::ThreadDelay( 1 );
    }
    while ( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() < deadline );

    if ( m_connection->received.GetDataSize() > 0 )
    {
        buffer.Append( m_connection->received.GetConstBufferPtr(), m_connection->received.GetDataSize() );
        m_connection->received.SetDataSize( 0 );
    }
    return !m_connection->closed;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
