/*
 *  gucefDRN: GUCEF module providing RAD networking trough data replication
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERSOCKET_H
#include "CTCPServerSocket.h"
#define GUCEF_COMCORE_CTCPSERVERSOCKET_H
#endif /* GUCEF_COMCORE_CTCPSERVERSOCKET_H ? */

#ifndef GUCEF_COMCORE_CTCPSERVERCONNECTION_H
#include "CTCPServerConnection.h"
#define GUCEF_COMCORE_CTCPSERVERCONNECTION_H
#endif /* GUCEF_COMCORE_CTCPSERVERCONNECTION_H ? */

#ifndef GUCEF_DRN_CDRNTCPCHANNEL_H
#include "gucefDRN_CDRNTcpChannel.h"
#define GUCEF_DRN_CDRNTCPCHANNEL_H
#endif /* GUCEF_DRN_CDRNTCPCHANNEL_H ? */

#include "gucefDRN_CDRNTcpChannelListener.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DRN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CDRNTcpChannelListener::CDRNTcpChannelListener( void )
    : CIDRNChannelListener()
    , m_serverSocket( GUCEF_NULL )
    , m_serverSocket6( GUCEF_NULL )
    , m_maxConnections( 256 )
    , m_foreignFamily( 0 )
    , m_pulseGenerator()
    , m_listenEndpoint()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CDRNTcpChannelListener::~CDRNTcpChannelListener()
{GUCEF_TRACE;

    m_watchedObject.SignalDestruction();
    SignalUpcomingObserverDestruction();
    StopListening();
    GUCEF_DELETE m_serverSocket6;
    m_serverSocket6 = GUCEF_NULL;
    m_connections.clear();
    GUCEF_DELETE m_serverSocket;
    m_serverSocket = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CDRNTcpChannelListener::SetPulseGenerator( CORE::PulseGeneratorPtr pulseGenerator )
{GUCEF_TRACE;

    m_pulseGenerator = pulseGenerator;
}

/*-------------------------------------------------------------------------*/

CORE::PulseGeneratorPtr
CDRNTcpChannelListener::GetPulseGenerator( void ) const
{GUCEF_TRACE;

    return m_pulseGenerator;
}

/*-------------------------------------------------------------------------*/

COMCORE::CTCPServerSocket*
CDRNTcpChannelListener::CreateServerSocket( void )
{GUCEF_TRACE;

    COMCORE::CTCPServerSocket* serverSocket = GUCEF_NEW COMCORE::CTCPServerSocket( m_pulseGenerator, false, m_maxConnections );
    SubscribeTo( serverSocket );
    return serverSocket;
}

/*-------------------------------------------------------------------------*/

bool
CDRNTcpChannelListener::Listen( const CDRNEndpoint& local )
{GUCEF_TRACE;

    COMCORE::CDestructionWatch watch( m_watchedObject );
    StopListening();
    if ( !local.IsValid() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNTcpChannelListener: Not an endpoint: " << local.ToString() );
        return false;
    }

    // port 0: the system chooses, the endpoint the listener reports carries the bound port
    UInt16 port = local.GetPort();

    if ( m_pulseGenerator.IsNULL() )
        m_pulseGenerator = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    m_maxConnections = local.GetParams().GetValueAlways( "maxConnections", CORE::CVariant( (UInt32) 256 ) ).AsUInt32( 256 );
    m_listenEndpoint = local;

    // an explicit bind address only: the host of a listen endpoint is also what peers are told, not an interface
    const CORE::CString bindAddress = local.GetParams().GetValueAlways( "bindAddress" ).AsString( CORE::CString::Empty, true );
    COMCORE::CIPAddress hostAddress;
    const CORE::CString host = local.GetHost();
    if ( bindAddress.IsNULLOrEmpty() &&
         ( host.Equals( "localhost", false ) ||
           ( hostAddress.FromString( host.HasChar( ':', true ) >= 0 ? "[" + host + "]" : host ) && hostAddress.IsLoopback() ) ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNTcpChannelListener: The host of a listen endpoint is no bind address, every interface is listened on. For loopback clients only name it with the parameter bindAddress: " << local.ToString() );
    }
    if ( !OpenSockets( local, bindAddress, port ) )
    {
        if ( watch.IsDestroyed() )
            return false;
        StopListening();
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNTcpChannelListener: Failed to listen on " << local.ToString() );
        return false;
    }
    if ( 0 == port )
    {
        const UInt16 boundPort = ( GUCEF_NULL != m_serverSocket && m_serverSocket->IsActive() ? m_serverSocket : m_serverSocket6 )->GetBoundPort();
        m_listenEndpoint.SetAddress( CDRNEndpoint::MakeHostAndPort( local.GetHost(), boundPort ) + local.GetPath() );
    }
    GUCEF_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "DRNTcpChannelListener: Listening on " << local.ToString() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNTcpChannelListener::OpenSocket( COMCORE::CTCPServerSocket*& serverSocket, const COMCORE::CIPAddress& address )
{GUCEF_TRACE;

    if ( GUCEF_NULL == serverSocket )
        serverSocket = CreateServerSocket();
    else
    if ( serverSocket->GetMaxConnections() != m_maxConnections )
        serverSocket->SetMaxConnections( m_maxConnections, false );
    serverSocket->SetAutoReOpenOnError( false );
    if ( !serverSocket->ListenOnAddress( address ) )
        return false;
    serverSocket->SetAutoReOpenOnError( true );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CDRNTcpChannelListener::OpenSockets( const CDRNEndpoint& local, const CORE::CString& bindAddress, UInt16 port )
{GUCEF_TRACE;

    // a bind address opens its family only
    if ( !bindAddress.IsNULLOrEmpty() )
    {
        COMCORE::CIPAddress address;
        if ( !address.FromString( bindAddress ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "DRNTcpChannelListener: The bind address \"" << bindAddress << "\" is not an IP address: " << local.ToString() );
            return false;
        }
        address.SetPortInHostByteOrder( port );
        return OpenSocket( address.IsIPv6() ? m_serverSocket6 : m_serverSocket, address );
    }

    const bool wantIPv6 = local.GetParams().GetValueAlways( "ipv6", CORE::CVariant( true ) ).AsBool( true );
    const bool useIPv6 = wantIPv6 && COMCORE::CSocket::IsIPv6Available();

    // a server socket which cannot listen tells of it, and an observer of the listener's error can destroy this object:
    // no member is used anymore then
    COMCORE::CDestructionWatch watch( m_watchedObject );

    // a port the system chooses for IPv4 can be taken for IPv6: then another one for both
    const UInt32 attempts = 0 == port && useIPv6 ? 5 : 1;
    for ( UInt32 i=0; i<attempts; ++i )
    {
        if ( !OpenSocket( m_serverSocket, COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv4, port ) ) )
            return false;
        if ( !useIPv6 )
            break;
        if ( OpenSocket( m_serverSocket6, COMCORE::CIPAddress::GetAny( COMCORE::CIPAddress::FamilyIPv6, m_serverSocket->GetBoundPort() ) ) )
            return true;
        if ( watch.IsDestroyed() )
            return false;
        if ( i+1 < attempts )
            m_serverSocket->Close();
    }
    if ( wantIPv6 )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "DRNTcpChannelListener: IPv6 cannot be listened on, listening for IPv4: " << local.ToString() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDRNTcpChannelListener::StopListening( void )
{GUCEF_TRACE;

    // no auto reopen first: a socket which was lost is not to come back
    if ( GUCEF_NULL != m_serverSocket )
    {
        m_serverSocket->SetAutoReOpenOnError( false );
        if ( m_serverSocket->IsActive() )
            m_serverSocket->Close();
    }
    if ( GUCEF_NULL != m_serverSocket6 )
    {
        m_serverSocket6->SetAutoReOpenOnError( false );
        if ( m_serverSocket6->IsActive() )
            m_serverSocket6->Close();
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNTcpChannelListener::IsListening( void ) const
{GUCEF_TRACE;

    return ( GUCEF_NULL != m_serverSocket && m_serverSocket->IsActive() ) ||
           ( GUCEF_NULL != m_serverSocket6 && m_serverSocket6->IsActive() );
}

/*-------------------------------------------------------------------------*/

CDRNEndpoint
CDRNTcpChannelListener::GetListenEndpoint( void ) const
{GUCEF_TRACE;

    return m_listenEndpoint;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDRNTcpChannelListener::GetChannelType( void ) const
{GUCEF_TRACE;

    return CDRNEndpoint::ChannelTypeTcp;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CDRNTcpChannelListener::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CORE::CString classTypeName = "GUCEF::DRN::CDRNTcpChannelListener";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CDRNTcpChannelListener::OnNotify( CORE::CNotifier* notifier                 ,
                                  const CORE::CEvent& eventid               ,
                                  CORE::CICloneable* eventdata /* = NULL */ )
{GUCEF_TRACE;

    if ( GUCEF_NULL == notifier || ( notifier != m_serverSocket && notifier != m_serverSocket6 ) )
        return;

    if ( COMCORE::CTCPServerSocket::ClientConnectedEvent == eventid )
    {
        if ( GUCEF_NULL == eventdata )
            return;
        COMCORE::CTCPServerSocket::TConnectionInfo& info = static_cast< COMCORE::CTCPServerSocket::TClientConnectedEventData* >( eventdata )->GetData();
        if ( GUCEF_NULL == info.connection )
            return;

        // an IPv4 peer on the IPv6 socket is not one of ours
        if ( notifier == m_serverSocket6 && info.connection->GetRemoteIPAddress().IsIPv4() )
        {
            ++m_foreignFamily;
            info.connection->Close();
            return;
        }

        // each socket counts its own connections only
        if ( !TakeConnectionSlot( info.connection ) )
        {
            info.connection->Close();
            return;
        }

        CIDRNChannelPtr channel( GUCEF_NEW CDRNTcpChannel( info.connection, m_pulseGenerator ) );
        CDRNChannelEventData channelData( channel );
        NotifyObservers( ChannelAcceptedEvent, &channelData );
    }
    else
    if ( COMCORE::CTCPServerSocket::ServerSocketErrorEvent == eventid )
    {
        CDRNChannelErrorEventData errorData( "server socket error" );
        NotifyObservers( ListenerErrorEvent, &errorData );
    }
}

/*-------------------------------------------------------------------------*/

bool
CDRNTcpChannelListener::TakeConnectionSlot( COMCORE::CTCPServerConnection* connection )
{GUCEF_TRACE;

    // counted here: a server socket knows of its own connections only, and not yet of one it is telling about
    UInt32 i = 0;
    while ( i < m_connections.size() )
    {
        if ( m_connections[ i ] == connection || !m_connections[ i ]->IsActive() )
        {
            m_connections[ i ] = m_connections.back();
            m_connections.pop_back();
        }
        else
            ++i;
    }

    if ( m_connections.size() >= m_maxConnections )
        return false;

    m_connections.push_back( connection );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CDRNTcpChannelListener::GetForeignFamilyCount( void ) const
{GUCEF_TRACE;

    return m_foreignFamily;
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace DRN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
