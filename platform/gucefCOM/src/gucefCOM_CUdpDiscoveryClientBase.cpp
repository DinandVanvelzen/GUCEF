/*
 *  gucefCOM: GUCEF module providing communication implementations
 *  for standardized protocols
 *
 *  Copyright (C) 1998 - 2020.  Dinand Vanvelzen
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_COMCORE_CCOM_H
#include "CCom.h"
#define GUCEF_COMCORE_CCOM_H
#endif /* GUCEF_COMCORE_CCOM_H ? */

#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#include "gucefCOM_CUdpDiscoveryClientBase.h"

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

const UInt16 CUdpDiscoveryClientBase::DefaultPort = 47800;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CUdpDiscoveryClientBase::CUdpDiscoveryClientBase( const CORE::CString& defaultClientName      ,
                                                  const CORE::PulseGeneratorPtr& pulseGenerator )
    : COMCORE::CDiscoveryClientBase( defaultClientName, pulseGenerator )
    , m_socket( GetPulseGenerator(), false )
    , m_querySocket( GetPulseGenerator(), false )
    , m_queryPaddingBytes( CUdpDiscoveryCodec::MaxBeaconSizeInBytes )
    , m_answerWildcardQueries( true )
    , m_port( DefaultPort )
    , m_extraTargets()
    , m_destinations()
    , m_sendBuffer( CUdpDiscoveryCodec::MaxBeaconSizeInBytes, true )
    , m_nextAnnounceTimes()
    , m_sendErrorReported( false )
{GUCEF_TRACE;

    m_socket.SetNrOfReceiveBuffers( 4, 2048 );
    m_querySocket.SetNrOfReceiveBuffers( 4, 2048 );
    RegisterSocketEventHandlers();
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::RegisterSocketEventHandlers( void )
{GUCEF_TRACE;

    TEventCallback callback( this, &CUdpDiscoveryClientBase::OnSocketPackets );
    SubscribeTo( &m_socket                                ,
                 COMCORE::CUDPSocket::UDPPacketsRecievedEvent ,
                 callback                                 );
    TEventCallback queryCallback( this, &CUdpDiscoveryClientBase::OnQuerySocketPackets );
    SubscribeTo( &m_querySocket                           ,
                 COMCORE::CUDPSocket::UDPPacketsRecievedEvent ,
                 queryCallback                            );
}

/*-------------------------------------------------------------------------*/

CUdpDiscoveryClientBase::~CUdpDiscoveryClientBase()
{GUCEF_TRACE;

    UnsubscribeFrom( &m_socket );
    UnsubscribeFrom( &m_querySocket );
    m_socket.Close();
    m_querySocket.Close();
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::Shutdown( void )
{GUCEF_TRACE;

    StopAll();
    m_socket.Close();
    m_querySocket.Close();
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::SetPort( UInt16 port )
{GUCEF_TRACE;

    if ( port != m_port )
    {
        m_port = port;
        if ( m_socket.IsActive() )
        {
            m_socket.Close();
            EnsureSocketIsOpen();
        }
    }
}

/*-------------------------------------------------------------------------*/

UInt16
CUdpDiscoveryClientBase::GetPort( void ) const
{GUCEF_TRACE;

    return m_port;
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::AddExtraTarget( const COMCORE::CIPv4Address& target )
{GUCEF_TRACE;

    m_extraTargets.push_back( target );
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::ClearExtraTargets( void )
{GUCEF_TRACE;

    m_extraTargets.clear();
}

/*-------------------------------------------------------------------------*/

UInt32
CUdpDiscoveryClientBase::JoinOnAllInterfaces( COMCORE::CUDPSocket& socket, const COMCORE::CIPv4Address& group )
{GUCEF_TRACE;

    UInt32 joinCount = 0;
    COMCORE::CINetworkInterface::TIPv4InfoVector ipInfo;
    if ( COMCORE::CComCoreGlobal::Instance()->GetCom().GetAllNetworkInterfaceIPInfo( ipInfo ) )
    {
        COMCORE::CIPv4Address::TIPv4AddressSet joined;
        for ( size_t i=0; i<ipInfo.size(); ++i )
        {
            COMCORE::CIPv4Address interfaceAddress( ipInfo[ i ].ip.GetAddress(), 0 );
            if ( 0 == interfaceAddress.GetAddress() || !joined.insert( interfaceAddress ).second )
                continue;
            if ( socket.JoinOnInterface( group, interfaceAddress ) )
                ++joinCount;
        }
    }
    if ( 0 == joinCount && socket.JoinOnInterface( group, COMCORE::CIPv4Address::Any ) )
        ++joinCount;
    return joinCount;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::IsEndpointHostOpen( const CORE::CString& endpoint )
{GUCEF_TRACE;

    Int32 schemeEnd = endpoint.HasSubstr( "://", true );
    CORE::CString rest = endpoint.CutChars( schemeEnd >= 0 ? (UInt32) schemeEnd + 3 : 0, true, 0 );
    return rest.StartsWith( "0.0.0.0" ) || rest.StartsWith( ":" );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUdpDiscoveryClientBase::ResolveEndpointHost( const CORE::CString& endpoint, const CORE::CString& host )
{GUCEF_TRACE;

    if ( !IsEndpointHostOpen( endpoint ) )
        return endpoint;
    Int32 schemeEnd = endpoint.HasSubstr( "://", true );
    UInt32 hostStart = schemeEnd >= 0 ? (UInt32) schemeEnd + 3 : 0;
    CORE::CString rest = endpoint.CutChars( hostStart, true, 0 );
    if ( !rest.StartsWith( ":" ) )
        rest = rest.CutChars( 7, true, 0 );
    return endpoint.SubstrToIndex( hostStart, true ) + host + rest;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::IsActive( void ) const
{GUCEF_TRACE;

    return m_socket.IsActive();
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::IsQuerySocketActive( void ) const
{GUCEF_TRACE;

    return m_querySocket.IsActive();
}

/*-------------------------------------------------------------------------*/

UInt16
CUdpDiscoveryClientBase::GetQuerySocketPort( void ) const
{GUCEF_TRACE;

    return m_querySocket.IsActive() ? m_querySocket.GetPort() : (UInt16) 0;
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::SetQueryPaddingBytes( UInt32 queryPaddingBytes )
{GUCEF_TRACE;

    m_queryPaddingBytes = queryPaddingBytes > CUdpDiscoveryCodec::MaxBeaconSizeInBytes ? CUdpDiscoveryCodec::MaxBeaconSizeInBytes : queryPaddingBytes;
}

/*-------------------------------------------------------------------------*/

UInt32
CUdpDiscoveryClientBase::GetQueryPaddingBytes( void ) const
{GUCEF_TRACE;

    return m_queryPaddingBytes;
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::SetAnswerWildcardQueries( bool answerWildcardQueries )
{GUCEF_TRACE;

    m_answerWildcardQueries = answerWildcardQueries;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::GetAnswerWildcardQueries( void ) const
{GUCEF_TRACE;

    return m_answerWildcardQueries;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::OpenQuerySocket( COMCORE::CUDPSocket& socket )
{GUCEF_TRACE;

    socket.SetAllowBroadcast( true );
    return socket.Open( (UInt16) 0 );
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::EnsureQuerySocketIsOpen( void )
{GUCEF_TRACE;

    if ( m_querySocket.IsActive() )
        return true;
    if ( !OpenQuerySocket( m_querySocket ) )
    {
        ReportDiscoveryError( "Unable to open the socket for discovery queries" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::OnPulseGeneratorChanged( const CORE::PulseGeneratorPtr& pulseGenerator )
{GUCEF_TRACE;

    m_socket.SetPulseGenerator( pulseGenerator );
    m_querySocket.SetPulseGenerator( pulseGenerator );
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::IsVerifiedSource( const COMCORE::CIPv4Address& source ) const
{GUCEF_TRACE;

    // The configuration names the extra targets: answers to them can only reach a host the operator chose
    for ( size_t i=0; i<m_extraTargets.size(); ++i )
    {
        if ( m_extraTargets[ i ].GetAddress() == source.GetAddress() )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::IsOwnDestination( const COMCORE::CIPv4Address& source ) const
{GUCEF_TRACE;

    // A broadcast or group address as the source is forged: no single host sends from it
    for ( size_t i=0; i<m_destinations.size(); ++i )
    {
        if ( m_destinations[ i ].GetAddress() == source.GetAddress() && !IsVerifiedSource( source ) )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::EnsureSocketIsOpen( void )
{GUCEF_TRACE;

    if ( m_socket.IsActive() )
        return true;

    if ( !OpenSocket( m_socket, m_port ) )
    {
        ReportDiscoveryError( "Unable to open the discovery socket on port " + CORE::UInt16ToString( m_port ) );
        return false;
    }

    m_destinations.clear();
    GetDestinations( m_destinations );
    m_sendErrorReported = false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::SendBeacon( const CORE::CDynamicBuffer& beacon )
{GUCEF_TRACE;

    if ( !EnsureSocketIsOpen() )
        return false;
    return SendBeaconFrom( m_socket, beacon );
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::SendBeaconFrom( COMCORE::CUDPSocket& socket, const CORE::CDynamicBuffer& beacon )
{GUCEF_TRACE;

    UInt32 sent = 0;
    UInt32 attempts = 0;
    for ( int list=0; list<2; ++list )
    {
        const TIPv4AddressVector& targets = 0 == list ? m_destinations : m_extraTargets;
        for ( size_t i=0; i<targets.size(); ++i )
        {
            ++attempts;
            Int32 result = socket.SendPacketTo( targets[ i ], beacon.GetConstBufferPtr(), (UInt16) beacon.GetDataSize() );
            if ( result == (Int32) beacon.GetDataSize() )
                ++sent;
            else
                GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): Failed to send a beacon to " << targets[ i ].AddressAndPortAsString() );
        }
    }

    if ( 0 == sent && !m_sendErrorReported )
    {
        // Only once, a network that is not there tends to stay away for a while
        m_sendErrorReported = true;
        ReportDiscoveryError( "None of the " + CORE::UInt32ToString( attempts ) + " destinations of the discovery beacons could be reached" );
        return false;
    }
    if ( sent > 0 )
        m_sendErrorReported = false;
    return sent > 0;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::EncodeToFit( CUdpDiscoveryCodec::TBeaconKind kind, const COMCORE::CIDiscoveryEntry& entry )
{GUCEF_TRACE;

    if ( CUdpDiscoveryCodec::EncodeEntry( kind, entry, m_sendBuffer ) )
        return true;
    const CORE::CString::StringVector& all = entry.GetEndpoints();
    if ( all.empty() )
        return false;

    CORE::CString::StringSet ownAddresses;
    COMCORE::CINetworkInterface::TIPv4InfoVector ipInfo;
    COMCORE::CComCoreGlobal::Instance()->GetCom().GetAllNetworkInterfaceIPInfo( ipInfo );
    for ( size_t i=0; i<ipInfo.size(); ++i )
        ownAddresses.insert( ipInfo[ i ].ip.AddressAsString() );

    // The address that a beacon comes from is one that the receiver can reach this machine at
    CORE::CString::StringVector ordered;
    CORE::CString::StringSet added;
    for ( size_t i=0; i<all.size(); ++i )
    {
        const Int32 schemeEnd = all[ i ].HasSubstr( "://", true );
        if ( schemeEnd < 0 )
            continue;
        const UInt32 hostStart = (UInt32) schemeEnd + 3;
        const CORE::CString rest = all[ i ].CutChars( hostStart, true, 0 );
        const CORE::CString host = rest.SubstrToChar( ':', true );
        if ( ownAddresses.find( host ) == ownAddresses.end() && !host.StartsWith( "127." ) )
            continue;
        const CORE::CString open = all[ i ].SubstrToIndex( hostStart, true ) + "0.0.0.0" + rest.CutChars( host.Length(), true, 0 );
        if ( added.insert( open ).second )
            ordered.push_back( open );
    }
    ordered.insert( ordered.end(), all.begin(), all.end() );

    COMCORE::CDiscoveryEntry reduced;
    CORE::CString instanceId;
    entry.GetApplicationInstanceId( instanceId );
    reduced.SetServiceType( entry.GetServiceType() );
    reduced.SetApplicationInstanceId( instanceId );
    reduced.SetInstanceName( entry.GetInstanceName() );
    reduced.SetTtlInSecs( entry.GetTtlInSecs() );
    reduced.GetAttributes() = entry.GetAttributes();
    reduced.SetEndpoints( ordered );
    CORE::CString::StringVector& endpoints = reduced.GetEndpoints();
    while ( !endpoints.empty() )
    {
        endpoints.pop_back();
        if ( CUdpDiscoveryCodec::EncodeEntry( kind, reduced, m_sendBuffer ) )
        {
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): " << entry.GetEntryKey() << " has "
                << CORE::ToString( (UInt32) all.size() ) << " endpoints, " << CORE::ToString( (UInt32) endpoints.size() ) << " fit in a beacon" );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::Announce( const COMCORE::CIDiscoveryEntry& entry, UInt64 nowInMs )
{GUCEF_TRACE;

    UInt32 ttl = entry.GetTtlInSecs();
    m_nextAnnounceTimes[ entry.GetEntryKey() ] = nowInMs + ( ttl > 0 ? ( ttl * (UInt64) 1000 ) / 3 : (UInt64) 1000 );

    if ( !EncodeToFit( CUdpDiscoveryCodec::BEACONKIND_ANNOUNCE, entry ) )
    {
        ReportDiscoveryError( "The entry " + entry.GetEntryKey() + " does not fit in a discovery beacon" );
        return false;
    }
    return SendBeacon( m_sendBuffer );
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::OnBrowseStarted( const CORE::CString& serviceType )
{GUCEF_TRACE;

    // The main socket hears the announcements, the query socket the answers to our own queries
    if ( !EnsureSocketIsOpen() || !EnsureQuerySocketIsOpen() )
        return false;
    if ( !CUdpDiscoveryCodec::EncodeQuery( serviceType, m_sendBuffer, m_queryPaddingBytes ) )
        return false;
    return SendBeaconFrom( m_querySocket, m_sendBuffer );
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::OnBrowseStopped( const CORE::CString& serviceType )
{GUCEF_TRACE;

    CORE::CString::StringSet browsed;
    GetBrowsedServiceTypes( browsed );
    if ( browsed.empty() )
        m_querySocket.Close();
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::OnAdvertised( const COMCORE::CIDiscoveryEntryPtr& entry )
{GUCEF_TRACE;

    // The socket also has to be open to hear queries, even when this first announcement does not get out
    if ( !EnsureSocketIsOpen() )
        return false;
    Announce( *entry, GetTimeInMs() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::OnWithdrawn( const COMCORE::CIDiscoveryEntryPtr& entry )
{GUCEF_TRACE;

    m_nextAnnounceTimes.erase( entry->GetEntryKey() );
    if ( !m_socket.IsActive() )
        return true;
    if ( !EncodeToFit( CUdpDiscoveryCodec::BEACONKIND_GOODBYE, *entry ) )
        return false;
    return SendBeacon( m_sendBuffer );
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::OnIdle( void )
{GUCEF_TRACE;

    m_socket.Close();
    m_querySocket.Close();
    m_destinations.clear();
    m_nextAnnounceTimes.clear();
    m_sendErrorReported = false;
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::OnHousekeeping( UInt64 nowInMs )
{GUCEF_TRACE;

    TIDiscoveryEntryPtrVector advertised;
    GetAdvertisedEntries( advertised );
    for ( size_t i=0; i<advertised.size(); ++i )
    {
        TAnnounceTimeMap::iterator n = m_nextAnnounceTimes.find( advertised[ i ]->GetEntryKey() );
        if ( n == m_nextAnnounceTimes.end() || (*n).second <= nowInMs )
            Announce( *advertised[ i ], nowInMs );
    }
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::OnQuery( const COMCORE::CIPv4Address& source, UInt32 querySizeInBytes, const CORE::CString& serviceType )
{GUCEF_TRACE;

    bool anyServiceType = serviceType == COMCORE::CIDiscoveryClient::AnyServiceType;
    if ( anyServiceType && !m_answerWildcardQueries )
        return true;

    // Only for what we advertise: a query for anything else costs nothing, not even a token of the asker
    TIDiscoveryEntryPtrVector advertised;
    GetAdvertisedEntries( advertised );
    TIDiscoveryEntryPtrVector matching;
    for ( size_t i=0; i<advertised.size(); ++i )
    {
        if ( anyServiceType || advertised[ i ]->GetServiceType() == serviceType )
            matching.push_back( advertised[ i ] );
    }
    if ( matching.empty() )
        return true;

    COMCORE::CDiscoveryAnswerLimiter& limiter = GetAnswerLimiter();
    if ( IsOwnDestination( source ) || !limiter.AdmitQuery( source, GetTimeInMs() ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): Not answering a query from " << source.AddressAndPortAsString() );
        return true;
    }

    // The answers go to the asker alone, and together they are no larger than the query unless the asker is verified
    UInt32 budget = limiter.GetAnswerBudget( querySizeInBytes, IsVerifiedSource( source ) );
    for ( size_t i=0; i<matching.size(); ++i )
    {
        if ( !EncodeToFit( CUdpDiscoveryCodec::BEACONKIND_ANNOUNCE, *matching[ i ] ) )
            continue;
        UInt32 size = m_sendBuffer.GetDataSize();
        if ( size > budget )
        {
            limiter.CountAnswerWithheld();
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): The answer " << matching[ i ]->GetEntryKey()
                << " of " << size << " bytes does not fit the budget of the query from " << source.AddressAndPortAsString() );
            continue;
        }
        budget -= size;
        if ( m_socket.SendPacketTo( source, m_sendBuffer.GetConstBufferPtr(), (UInt16) size ) != (Int32) size )
            GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): Failed to answer " << source.AddressAndPortAsString() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::OnPacket( const COMCORE::CIPv4Address& source, const CORE::CDynamicBuffer& packet, bool fromQuerySocket )
{GUCEF_TRACE;

    if ( !CUdpDiscoveryCodec::IsBeacon( packet.GetConstBufferPtr(), packet.GetDataSize() ) )
        return true;

    // Nothing we send is larger, what is larger is not ours
    if ( packet.GetDataSize() > CUdpDiscoveryCodec::MaxBeaconSizeInBytes )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): Ignoring an oversized beacon from " << source.AddressAndPortAsString() );
        return true;
    }

    CUdpDiscoveryCodec::TBeaconKind kind = CUdpDiscoveryCodec::BEACONKIND_QUERY;
    COMCORE::CDiscoveryEntry entry;
    if ( !CUdpDiscoveryCodec::Decode( packet.GetConstBufferPtr(), packet.GetDataSize(), kind, entry ) )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_EVERYTHING, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): Ignoring a malformed beacon from " << source.AddressAndPortAsString() );
        return true;
    }

    // The query socket only takes the answers to our own queries
    if ( fromQuerySocket && CUdpDiscoveryCodec::BEACONKIND_ANNOUNCE != kind )
        return true;

    switch ( kind )
    {
        case CUdpDiscoveryCodec::BEACONKIND_QUERY:
        {
            return OnQuery( source, packet.GetDataSize(), entry.GetServiceType() );
        }
        case CUdpDiscoveryCodec::BEACONKIND_ANNOUNCE:
        {
            CORE::CString sourceHost = source.AddressAsString();
            // The port of the source is that of the discovery, not of the service: only the endpoints name that one
            entry.SetHost( COMCORE::CHostAddress( COMCORE::CIPv4Address( source.GetAddress(), 0 ), sourceHost ) );
            CORE::CString::StringVector& endpoints = entry.GetEndpoints();
            for ( size_t i=0; i<endpoints.size(); ++i )
                endpoints[ i ] = ResolveEndpointHost( endpoints[ i ], sourceHost );
            return ProcessHeardEntry( entry );
        }
        case CUdpDiscoveryCodec::BEACONKIND_GOODBYE:
        {
            CORE::CString instanceId;
            entry.GetApplicationInstanceId( instanceId );
            if ( instanceId.IsNULLOrEmpty() )
                instanceId = entry.GetInstanceName();
            return ProcessGoodbye( entry.GetServiceType(), instanceId );
        }
        default:
            return true;
    }
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::ProcessPackets( CORE::CICloneable* eventData, bool fromQuerySocket )
{GUCEF_TRACE;

    if ( GUCEF_NULL == eventData )
        return;

    const COMCORE::CUDPSocket::TUdpPacketsRecievedEventData& data = static_cast< COMCORE::CUDPSocket::UDPPacketsRecievedEventData* >( eventData )->GetData();
    for ( UInt32 i=0; i<data.packetsReceived; ++i )
    {
        const COMCORE::CUDPSocket::TPacketEntry& packet = data.packets[ i ];
        if ( !OnPacket( packet.sourceAddress, packet.dataBuffer.GetData(), fromQuerySocket ) )
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::OnSocketPackets( CORE::CNotifier* notifier    ,
                                          const CORE::CEvent& eventId  ,
                                          CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ProcessPackets( eventData, false );
}

/*-------------------------------------------------------------------------*/

void
CUdpDiscoveryClientBase::OnQuerySocketPackets( CORE::CNotifier* notifier    ,
                                               const CORE::CEvent& eventId  ,
                                               CORE::CICloneable* eventData )
{GUCEF_TRACE;

    ProcessPackets( eventData, true );
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::LoadConfig( const CORE::CDataNode& config )
{GUCEF_TRACE;

    if ( !COMCORE::CDiscoveryClientBase::LoadConfig( config ) )
        return false;

    SetPort( config.GetAttributeValueOrChildValueByName( "port" ).AsUInt16( m_port, true ) );
    SetQueryPaddingBytes( config.GetAttributeValueOrChildValueByName( "queryPaddingBytes" ).AsUInt32( m_queryPaddingBytes, true ) );
    SetAnswerWildcardQueries( config.GetAttributeValueOrChildValueByName( "answerWildcardQueries" ).AsBool( m_answerWildcardQueries, true ) );

    CORE::CString extraTargets = config.GetAttributeValueOrChildValueByName( "extraTargets" ).AsString( CORE::CString::Empty, true );
    if ( !extraTargets.IsNULLOrEmpty() )
    {
        m_extraTargets.clear();
        CORE::CString::StringVector targets = extraTargets.ParseElements( ',', false );
        for ( size_t i=0; i<targets.size(); ++i )
        {
            COMCORE::CHostAddress target( targets[ i ].Trim( true ).Trim( false ) );
            if ( target.GetIPv4Addresses().empty() )
            {
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "UdpDiscoveryClient(" << GetDiscoveryClientName() << "): Unable to resolve the extra target " << targets[ i ] );
                continue;
            }
            m_extraTargets.push_back( target.GetFirstIPv4Address() );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CUdpDiscoveryClientBase::SaveConfig( CORE::CDataNode& config ) const
{GUCEF_TRACE;

    if ( !COMCORE::CDiscoveryClientBase::SaveConfig( config ) )
        return false;

    config.SetAttribute( "port", m_port );
    config.SetAttribute( "queryPaddingBytes", m_queryPaddingBytes );
    config.SetAttribute( "answerWildcardQueries", m_answerWildcardQueries );

    CORE::CString extraTargets;
    for ( size_t i=0; i<m_extraTargets.size(); ++i )
    {
        if ( i > 0 )
            extraTargets += ',';
        extraTargets += m_extraTargets[ i ].AddressAndPortAsString();
    }
    config.SetAttribute( "extraTargets", extraTargets );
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
