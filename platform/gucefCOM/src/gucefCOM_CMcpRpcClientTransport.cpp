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

#include "gucefCOM_CMcpRpcClientTransport.h"

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_GUCEFCOMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_CORE_GUCEFCOMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_CORE_GUCEFCOMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_COM_CRPCTCPTRANSPORT_H
#include "gucefCOM_CRpcTcpTransport.h"
#define GUCEF_COM_CRPCTCPTRANSPORT_H
#endif /* GUCEF_COM_CRPCTCPTRANSPORT_H ? */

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

static const char* const McpContractName = "gucef.mcp";

/*-------------------------------------------------------------------------*/

CMcpRpcClientTransport::CMcpRpcClientTransport( void )
    : CMcpLineClientTransport()
    , m_pulseGenerator()
    , m_contracts( GUCEF_NULL )
    , m_rpcTransport()
    , m_endpoint()
    , m_relay( GUCEF_NULL )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CMcpRpcClientTransport::~CMcpRpcClientTransport()
{GUCEF_TRACE;

    Disconnect();
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CMcpRpcClientTransport::GetTransportName( void ) const
{GUCEF_TRACE;

    static const CORE::CString name = "rpc";
    return name;
}

/*-------------------------------------------------------------------------*/

bool
CMcpRpcClientTransport::CheckSettings( const CMcpClientSettings& settings, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CORE::CString lower = settings.url.Lowercase();
    if ( !lower.StartsWith( "rpc://" ) && !lower.StartsWith( "rpcs://" ) )
    {
        problem = "the url must be rpc://host:port or rpcs://host:port";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CMcpRpcClientTransport::Connect( const CMcpClientSettings& settings, SResponse& response )
{GUCEF_TRACE;

    Disconnect();
    const bool useTls = settings.url.Lowercase().StartsWith( "rpcs://" );
    const CORE::CString hostAndPort = settings.url.CutChars( useTls ? 7 : 6, true );
    response.outcome = SEND_CONNECT_FAILED;
    response.problem = "no connection to " + hostAndPort;

    m_pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
    m_rpcTransport = COMCORE::CComCoreGlobal::Instance()->GetRpcTransportFactory().Create( "tcp" );
    if ( m_rpcTransport.IsNULL() )
        return false;
    if ( useTls )
    {
        COMCORE::CTlsSettings tls;
        if ( !settings.caBundlePath.IsNULLOrEmpty() )
        {
            tls.SetUseSystemTrust( false );
            tls.SetCaBundlePath( settings.caBundlePath );
        }
        static_cast< CRpcTcpTransport* >( m_rpcTransport.GetPointerAlways() )->SetTlsSettings( tls );
    }
    if ( !m_rpcTransport->SetPulseGenerator( m_pulseGenerator ) || !m_rpcTransport->Connect( CORE::CUri( "tcp://" + hostAndPort ) ) )
        return false;

    m_contracts = GUCEF_NEW COMCORE::CRpcContractRegistry();
    m_contracts->SetCacheDirectory( CORE::CString::Empty );
    COMCORE::CRpcEndpointSettings endpointSettings;
    endpointSettings.contractRegistry = m_contracts;
    m_endpoint = COMCORE::CRpcEndpoint::Create( m_pulseGenerator, endpointSettings );
    m_endpoint->AddWantedContract( McpContractName, 1 );
    if ( !m_endpoint->Start( m_rpcTransport, true ) )
        return false;

    const UInt64 deadline = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + settings.connectTimeoutMs;
    while ( !m_endpoint->IsContractBound( McpContractName, 1 ) )
    {
        if ( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() >= deadline )
        {
            response.problem = hostAndPort + " did not offer the MCP service";
            return false;
        }
        m_pulseGenerator->ForceDirectPulse();
        MT::ThreadDelay( 1 );
    }

    m_relay = GUCEF_NEW CMcpRpcRelay();
    COMCORE::CRpcStatus status;
    return m_relay->Open( m_endpoint, status );
}

/*-------------------------------------------------------------------------*/

bool
CMcpRpcClientTransport::IsConnected( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_relay )
        return false;
    m_pulseGenerator->ForceDirectPulse();
    return m_relay->IsOpen();
}

/*-------------------------------------------------------------------------*/

void
CMcpRpcClientTransport::Disconnect( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_relay )
    {
        m_relay->Close();
        GUCEF_DELETE m_relay;
        m_relay = GUCEF_NULL;
    }
    if ( !m_endpoint.IsNULL() )
    {
        m_endpoint->Close( false );
        m_endpoint.Unlink();
    }
    m_rpcTransport.Unlink();
    GUCEF_DELETE m_contracts;
    m_contracts = GUCEF_NULL;
    m_pulseGenerator.Unlink();
}

/*-------------------------------------------------------------------------*/

bool
CMcpRpcClientTransport::SendMessageText( const CORE::CString& messageText )
{GUCEF_TRACE;

    return GUCEF_NULL != m_relay && m_relay->SendMessage( messageText );
}

/*-------------------------------------------------------------------------*/

bool
CMcpRpcClientTransport::Receive( CORE::CDynamicBuffer& buffer, UInt32 waitInMs )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_relay )
        return false;
    const UInt64 deadline = CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() + waitInMs;
    do
    {
        m_pulseGenerator->ForceDirectPulse();
        CORE::CString message;
        COMCORE::CRpcStatus status;
        if ( m_relay->ReadMessage( message, status, 0 ) )
        {
            buffer.Append( message.C_String(), message.ByteSize() - 1 );
            buffer.Append( "\n", 1 );
            return true;
        }
        if ( !m_relay->IsOpen() )
            return false;
        MT::ThreadDelay( 1 );
    }
    while ( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() < deadline );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace COM */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
