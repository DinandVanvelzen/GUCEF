/*
 *  devicecontrolpluginRUSSOUND: Device control backend for Russound CAM6.6 multi-zone controllers (RNET)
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

#include <string>

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#include "devicecontrolpluginRUSSOUND_CRussoundBackend.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace DEVICECONTROLPLUGIN {
namespace RUSSOUND {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const char* CRussoundBackend::TypeName = "russound";

/** How soon after a command the zone is asked for its state, and how often again while the command is not confirmed */
static const UInt32 RefreshAfterCommandMs = 250;
static const UInt32 RefreshWhilePendingMs = 500;

/** The gap between two requests for state: the serial link of the controller is slow */
static const UInt32 RequestGapMs = 100;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

CORE::CString
Trimmed( const CORE::CString& text )
{GUCEF_TRACE;
    std::string value( text.C_String() );
    std::string::size_type first = value.find_first_not_of( " \t\r\n" );
    if ( std::string::npos == first )
        return CORE::CString::Empty;
    std::string::size_type last = value.find_last_not_of( " \t\r\n" );
    return CORE::CString( value.substr( first, last - first + 1 ).c_str() );
}

/*-------------------------------------------------------------------------*/

/** A host name or IPv4 address, without port */
bool
IsValidHost( const CORE::CString& host )
{GUCEF_TRACE;
    std::string text( host.C_String() );
    if ( text.empty() || text.size() > 253 || '-' == text[ 0 ] || '.' == text[ 0 ] )
        return false;
    for ( size_t i=0; i<text.size(); ++i )
    {
        char c = text[ i ];
        if ( !( ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '-' == c || '.' == c ) )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** A comma separated list; entries are trimmed, empty ones stay in place */
CORE::CString::StringVector
ParseList( const CORE::CString& list )
{GUCEF_TRACE;
    CORE::CString::StringVector result;
    if ( list.IsNULLOrEmpty() )
        return result;
    CORE::CString::StringVector items = list.ParseElements( ',', false );
    for ( size_t i=0; i<items.size(); ++i )
        result.push_back( Trimmed( items[ i ] ) );
    return result;
}

/*-------------------------------------------------------------------------*/

bool
ReadBool( const CORE::CVariant& value )
{GUCEF_TRACE;
    return value.IsBoolean() ? value.AsBool() : "true" == value.AsString();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRussoundBackend::CZone::CZone( void )
    : controller( 0 )
    , zone( 0 )
    , name()
    , haveInfo( false )
    , power( false )
    , source( 0 )
    , volume( 0 )
    , bass( 10 )
    , treble( 10 )
    , balance( 10 )
    , loudness( false )
    , volumeBeforeMute( 0 )
    , registered()
    , capability()
    , deviceId()
    , capabilityId()
    , pendingContextId()
    , pending()
    , refreshAtMs( 0 )
    , queued( false )
    , answered( false )
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRussoundBackend::CController::CController( void )
    : index( 0 )
    , registered()
    , sensor()
    , deviceId()
    , sensorId()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRussoundBackend::CRussoundBackend( void )
    : DEVICECONTROL::CDeviceBackendBase()
    , CORE::CObserver()
    , m_host()
    , m_port( 0 )
    , m_controllerCount( 1 )
    , m_zonesPerController( 6 )
    , m_zoneNames()
    , m_sourceNames()
    , m_model( "CAM6.6" )
    , m_reconnectMinMs( 1000 )
    , m_reconnectMaxMs( 30000 )
    , m_connectTimeoutMs( 5000 )
    , m_pollIntervalMs( 10000 )
    , m_responseTimeoutMs( 5000 )
    , m_socket( GUCEF_NULL )
    , m_connection( CONNECTION_IDLE )
    , m_parser()
    , m_zones()
    , m_controllers()
    , m_requests()
    , m_reconnectDelayMs( 1000 )
    , m_reconnectAtMs( 0 )
    , m_connectStartedAtMs( 0 )
    , m_nextPollAtMs( 0 )
    , m_nextRequestAtMs( 0 )
    , m_waitingSinceMs( 0 )
    , m_answeredZones( 0 )
    , m_nextContext( 0 )
    , m_lastError()
{GUCEF_TRACE;
}

/*-------------------------------------------------------------------------*/

CRussoundBackend::~CRussoundBackend()
{GUCEF_TRACE;
    Stop();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CRussoundBackend::GetType( void ) const
{GUCEF_TRACE;
    return TypeName;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CRussoundBackend::GetClassTypeName( void ) const
{GUCEF_TRACE;
    static const CORE::CString typeName = "GUCEF::DEVICECONTROLPLUGIN::RUSSOUND::CRussoundBackend";
    return typeName;
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CRussoundBackend::AsLockable( void ) const
{GUCEF_TRACE;
    return CORE::CObserver::AsLockable();
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CRussoundBackend::Lock( UInt32 lockWaitTimeoutInMs ) const
{GUCEF_TRACE;
    return CORE::CObserver::Lock( lockWaitTimeoutInMs );
}

/*-------------------------------------------------------------------------*/

MT::TLockStatus
CRussoundBackend::Unlock( void ) const
{GUCEF_TRACE;
    return CORE::CObserver::Unlock();
}

/*-------------------------------------------------------------------------*/

bool
CRussoundBackend::OnConfigure( const DEVICECONTROL::CDeviceBackendSettings& settings, CORE::CString& error )
{GUCEF_TRACE;
    if ( SettingsVersion != settings.settingsVersion )
    {
        error = "settingsVersion " + CORE::UInt32ToString( settings.settingsVersion ) + " is not known, this backend takes version " + CORE::UInt32ToString( SettingsVersion );
        return false;
    }
    CORE::CString host = Trimmed( settings.GetSetting( "host" ) );
    if ( host.IsNULLOrEmpty() || !IsValidHost( host ) )
    {
        error = "the setting host is needed: the host name or IPv4 address of the serial-to-TCP bridge of the controller";
        return false;
    }
    UInt32 port = settings.GetSettingAsUInt32( "port", 0 );
    if ( port < 1 || port > 65535 )
    {
        error = "the setting port is needed: the TCP port of the serial-to-TCP bridge, 1 to 65535";
        return false;
    }
    UInt32 controllers = settings.GetSettingAsUInt32( "controllers", 1 );
    if ( controllers < 1 || controllers > 6 )
    {
        error = "the setting controllers is the number of controllers on the RNET bus: 1 to 6";
        return false;
    }
    UInt32 zones = settings.GetSettingAsUInt32( "zonesPerController", 6 );
    if ( zones < 1 || zones > 8 )
    {
        error = "the setting zonesPerController is the number of zones of a controller: 1 to 8";
        return false;
    }
    CORE::CString::StringVector zoneNames = ParseList( settings.GetSetting( "zoneNames" ) );
    if ( zoneNames.size() > controllers * zones )
    {
        error = "the setting zoneNames has " + CORE::UInt32ToString( (UInt32) zoneNames.size() ) + " names for " + CORE::UInt32ToString( controllers * zones ) + " zones";
        return false;
    }
    CORE::CString::StringVector sourceNames = ParseList( settings.GetSetting( "sourceNames" ) );
    if ( sourceNames.empty() )
    {
        for ( UInt32 i=1; i<=6; ++i )
            sourceNames.push_back( "Source " + CORE::UInt32ToString( i ) );
    }
    if ( sourceNames.size() > 8 )
    {
        error = "the setting sourceNames has more than 8 sources";
        return false;
    }
    for ( size_t i=0; i<sourceNames.size(); ++i )
    {
        if ( sourceNames[ i ].IsNULLOrEmpty() )
        {
            error = "the setting sourceNames has an empty name";
            return false;
        }
        for ( size_t j=0; j<i; ++j )
        {
            if ( sourceNames[ j ] == sourceNames[ i ] )
            {
                error = "the setting sourceNames names \"" + sourceNames[ i ] + "\" twice";
                return false;
            }
        }
    }

    m_host = host;
    m_port = (UInt16) port;
    m_controllerCount = controllers;
    m_zonesPerController = zones;
    m_zoneNames = zoneNames;
    m_sourceNames = sourceNames;
    m_model = settings.GetSetting( "model", "CAM6.6" );
    m_reconnectMinMs = settings.GetSettingAsUInt32( "reconnectMinMs", 1000 );
    m_reconnectMaxMs = settings.GetSettingAsUInt32( "reconnectMaxMs", 30000 );
    if ( m_reconnectMaxMs < m_reconnectMinMs )
        m_reconnectMaxMs = m_reconnectMinMs;
    m_connectTimeoutMs = settings.GetSettingAsUInt32( "connectTimeoutMs", 5000 );
    m_pollIntervalMs = settings.GetSettingAsUInt32( "pollIntervalMs", 10000 );
    m_responseTimeoutMs = settings.GetSettingAsUInt32( "responseTimeoutMs", 5000 );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::Clear( void )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_zones.size(); ++i )
    {
        CZone* zone = m_zones[ i ];
        for ( size_t p=0; p<zone->pending.size(); ++p )
            zone->pending[ p ]->Fail( "the backend stopped" );
        GUCEF_DELETE zone;
    }
    m_zones.clear();
    for ( size_t i=0; i<m_controllers.size(); ++i )
        GUCEF_DELETE m_controllers[ i ];
    m_controllers.clear();
    m_requests.clear();
    if ( GUCEF_NULL != m_socket )
    {
        UnsubscribeAllFromObserver();
        m_socket->Close();
        GUCEF_DELETE m_socket;
        m_socket = GUCEF_NULL;
    }
    m_connection = CONNECTION_IDLE;
}

/*-------------------------------------------------------------------------*/

bool
CRussoundBackend::OnBackendThreadStart( void )
{GUCEF_TRACE;
    Clear();
    for ( UInt32 c=0; c<m_controllerCount; ++c )
    {
        CController* controller = GUCEF_NEW CController();
        controller->index = (UInt8) c;
        m_controllers.push_back( controller );
        for ( UInt32 z=0; z<m_zonesPerController; ++z )
        {
            CZone* zone = GUCEF_NEW CZone();
            zone->controller = (UInt8) c;
            zone->zone = (UInt8) z;
            UInt32 number = c * m_zonesPerController + z;
            if ( number < m_zoneNames.size() && !m_zoneNames[ number ].IsNULLOrEmpty() )
                zone->name = m_zoneNames[ number ];
            else
                zone->name = "Zone " + CORE::UInt32ToString( number + 1 );
            m_zones.push_back( zone );
        }
    }
    m_socket = GUCEF_NEW COMCORE::CTCPClientSocket( GetPulseGenerator(), false );
    SubscribeTo( m_socket );
    m_reconnectDelayMs = m_reconnectMinMs;
    Connect();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnBackendThreadStop( void )
{GUCEF_TRACE;
    Clear();
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::Connect( void )
{GUCEF_TRACE;
    m_reconnectAtMs = 0;
    m_parser.Reset();
    m_waitingSinceMs = 0;
    m_requests.clear();
    m_answeredZones = 0;
    for ( size_t i=0; i<m_zones.size(); ++i )
    {
        m_zones[ i ]->queued = false;
        m_zones[ i ]->answered = false;
    }
    m_connection = CONNECTION_CONNECTING;
    m_connectStartedAtMs = DEVICECONTROL::GetDeviceControlTickInMs();
    SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, "connecting to " + m_host + ":" + CORE::UInt32ToString( m_port ) );
    GUCEF_DEBUG_LOG( CORE::LOGLEVEL_NORMAL, "RussoundBackend " + GetName() + ": connecting to " + m_host + ":" + CORE::UInt32ToString( m_port ) );
    if ( !m_socket->ConnectTo( m_host, m_port, false ) )
        OnConnectionLost( "cannot connect to " + m_host + ":" + CORE::UInt32ToString( m_port ) );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::ScheduleReconnect( void )
{GUCEF_TRACE;
    m_reconnectAtMs = DEVICECONTROL::GetDeviceControlTickInMs() + m_reconnectDelayMs;
    m_reconnectDelayMs = m_reconnectDelayMs * 2 > m_reconnectMaxMs ? m_reconnectMaxMs : m_reconnectDelayMs * 2;
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnConnected( void )
{GUCEF_TRACE;
    // the first round of polls now, the next ones every poll interval
    m_connection = CONNECTION_CONNECTED;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "RussoundBackend " + GetName() + ": connected to " + m_host + ":" + CORE::UInt32ToString( m_port ) );
    QueuePollRound();
    m_nextPollAtMs = m_pollIntervalMs > 0 ? DEVICECONTROL::GetDeviceControlTickInMs() + m_pollIntervalMs : 0;
    UpdateBackendStatus();
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnConnectionLost( const CORE::CString& reason )
{GUCEF_TRACE;
    // the socket reports a loss in more than one way: the first one counts
    if ( CONNECTION_IDLE == m_connection )
        return;
    m_connection = CONNECTION_IDLE;
    m_lastError = reason;
    GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RussoundBackend " + GetName() + ": " + reason );
    if ( GUCEF_NULL != m_socket )
        m_socket->Close();

    m_waitingSinceMs = 0;
    m_requests.clear();
    for ( size_t i=0; i<m_zones.size(); ++i )
    {
        CZone& zone = *m_zones[ i ];
        zone.queued = false;
        zone.refreshAtMs = 0;
        for ( size_t p=0; p<zone.pending.size(); ++p )
            zone.pending[ p ]->Fail( reason + " before the controller confirmed" );
        zone.pending.clear();
    }
    SetAllAvailability( DEVICECONTROL::CDeviceAvailability( DEVICECONTROL::DEVICE_AVAILABILITY_UNAVAILABLE, "no connection to the controller: " + reason ) );
    for ( size_t i=0; i<m_controllers.size(); ++i )
        SetControllerOnline( *m_controllers[ i ], false );
    ScheduleReconnect();
    UpdateBackendStatus();
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;
    if ( notifier != m_socket )
        return;
    if ( COMCORE::CTCPClientSocket::ConnectedEvent == eventId )
    {
        if ( CONNECTION_CONNECTING == m_connection )
            OnConnected();
    }
    else
    if ( COMCORE::CTCPClientSocket::DataRecievedEvent == eventId && GUCEF_NULL != eventData )
    {
        const CORE::CDynamicBuffer& data = static_cast< COMCORE::CTCPClientSocket::TDataRecievedEventData* >( eventData )->GetData();
        // data proves the connection, whichever event the socket reports first
        if ( CONNECTION_CONNECTING == m_connection )
            OnConnected();
        if ( CONNECTION_CONNECTED == m_connection )
            OnData( data.GetConstBufferPtr(), data.GetDataSize() );
    }
    else
    if ( COMCORE::CTCPClientSocket::DisconnectedEvent == eventId )
    {
        OnConnectionLost( "the connection to the controller bridge closed" );
    }
    else
    if ( COMCORE::CTCPClientSocket::SocketErrorEvent == eventId )
    {
        Int32 errorCode = GUCEF_NULL != eventData ? static_cast< COMCORE::CTCPClientSocket::TSocketErrorEventData* >( eventData )->GetData() : 0;
        OnConnectionLost( "socket error " + CORE::Int32ToString( errorCode ) + " on the connection to " + m_host + ":" + CORE::UInt32ToString( m_port ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnData( const void* data, size_t size )
{GUCEF_TRACE;
    std::vector< CRnetFrame > frames;
    UInt32 malformedBefore = m_parser.GetMalformedCount();
    m_parser.Feed( data, size, frames );
    if ( m_parser.GetMalformedCount() != malformedBefore )
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "RussoundBackend " + GetName() + ": dropped " +
                           CORE::UInt32ToString( m_parser.GetMalformedCount() - malformedBefore ) + " damaged message(s) from the controller" );
    for ( size_t i=0; i<frames.size(); ++i )
    {
        // any valid message shows the controller is there
        m_waitingSinceMs = 0;
        m_reconnectDelayMs = m_reconnectMinMs;
        OnFrame( frames[ i ] );
        if ( CONNECTION_CONNECTED != m_connection )
            return;
    }
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnFrame( const CRnetFrame& frame )
{GUCEF_TRACE;
    CRnetZoneUpdate update;
    if ( !CRnetProtocol::InterpretZoneData( frame, update ) )
        return;
    CZone* zone = GetZone( update.controller, update.zone );
    if ( GUCEF_NULL == zone )
    {
        GUCEF_DEBUG_LOG( CORE::LOGLEVEL_BELOW_NORMAL, "RussoundBackend " + GetName() + ": a status of controller " + CORE::UInt32ToString( update.controller + 1 ) +
                         " zone " + CORE::UInt32ToString( update.zone + 1 ) + " was ignored: it is not configured" );
        return;
    }
    ApplyUpdate( *zone, update );
}

/*-------------------------------------------------------------------------*/

CRussoundBackend::CZone*
CRussoundBackend::GetZone( UInt8 controller, UInt8 zone )
{GUCEF_TRACE;
    if ( controller >= m_controllerCount || zone >= m_zonesPerController )
        return GUCEF_NULL;
    return m_zones[ (size_t) controller * m_zonesPerController + zone ];
}

/*-------------------------------------------------------------------------*/

CRussoundBackend::CZone*
CRussoundBackend::FindZone( const CORE::CString& capabilityId )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_zones.size(); ++i )
        if ( m_zones[ i ]->capabilityId == capabilityId )
            return m_zones[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::ApplyUpdate( CZone& zone, const CRnetZoneUpdate& update )
{GUCEF_TRACE;
    if ( CRnetZoneUpdate::KIND_NONE == update.kind )
        return;
    if ( !zone.answered )
    {
        zone.answered = true;
        ++m_answeredZones;
    }
    switch ( update.kind )
    {
        case CRnetZoneUpdate::KIND_ZONE_INFO:
        {
            zone.haveInfo = true;
            zone.power = update.power;
            zone.source = update.source;
            zone.volume = update.volume;
            zone.bass = update.bass;
            zone.treble = update.treble;
            zone.loudness = update.loudness;
            zone.balance = update.balance;
            break;
        }
        case CRnetZoneUpdate::KIND_POWER: zone.power = update.power; break;
        case CRnetZoneUpdate::KIND_SOURCE: zone.source = update.source; break;
        case CRnetZoneUpdate::KIND_VOLUME: zone.volume = update.volume; break;
        case CRnetZoneUpdate::KIND_PARAMETER:
        {
            switch ( update.parameterId )
            {
                case CRnetZoneUpdate::PARAMETER_BASS: zone.bass = update.parameterValue; break;
                case CRnetZoneUpdate::PARAMETER_TREBLE: zone.treble = update.parameterValue; break;
                case CRnetZoneUpdate::PARAMETER_BALANCE: zone.balance = update.parameterValue; break;
                case CRnetZoneUpdate::PARAMETER_LOUDNESS: zone.loudness = 0 != update.parameterValue; break;
                default: break;
            }
            break;
        }
        default:
            return;
    }
    if ( !zone.haveInfo )
    {
        // a part of the state of a zone not yet known: ask for all of it
        QueueRequest( zone );
        return;
    }
    // a volume other than the one to restore is the volume somebody chose
    if ( zone.volume > 0 && zone.volume != zone.volumeBeforeMute )
        zone.volumeBeforeMute = 0;
    ApplyState( zone );
    UpdateBackendStatus();
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::ToMediaPlayerState( const CZone& zone, DEVICECONTROL::CMediaPlayerState& typed, CORE::CString& rawState, CORE::CDataNode& rawAttributes ) const
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    typed.state = zone.power ? MEDIAPLAYER_STATE_ON : MEDIAPLAYER_STATE_OFF;
    typed.hasVolume = true;
    typed.volume = (Float32) zone.volume / (Float32) CRnetProtocol::MaxVolume;
    typed.hasMuted = true;
    typed.isMuted = 0 == zone.volume;
    typed.sources = m_sourceNames;
    if ( zone.source < m_sourceNames.size() )
        typed.source = m_sourceNames[ zone.source ];
    else
        typed.source = "Source " + CORE::UInt32ToString( (UInt32) zone.source + 1 );
    typed.supportedCommands.insert( CMediaPlayerState::CommandTurnOn );
    typed.supportedCommands.insert( CMediaPlayerState::CommandTurnOff );
    typed.supportedCommands.insert( CMediaPlayerState::CommandVolumeSet );
    typed.supportedCommands.insert( CMediaPlayerState::CommandVolumeMute );
    typed.supportedCommands.insert( CMediaPlayerState::CommandSelectSource );

    rawState = MediaPlayerStateToString( typed.state );
    rawAttributes.Clear();
    rawAttributes.SetNodeType( GUCEF_DATATYPE_OBJECT );
    rawAttributes.SetAttribute( "source_id", (UInt32) zone.source + 1 );
    rawAttributes.SetAttribute( "volume", (UInt32) zone.volume );
    rawAttributes.SetAttribute( "volume_displayed", (UInt32) zone.volume * 2 );
    rawAttributes.SetAttribute( "bass", (Int32) zone.bass - 10 );
    rawAttributes.SetAttribute( "treble", (Int32) zone.treble - 10 );
    rawAttributes.SetAttribute( "balance", (Int32) zone.balance - 10 );
    rawAttributes.SetAttribute( "loudness", zone.loudness );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::ApplyState( CZone& zone )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    if ( !zone.haveInfo )
        return;
    if ( zone.registered.IsNULL() )
    {
        RegisterZone( zone );
        return;
    }

    CMediaPlayerState typed;
    CORE::CString rawState;
    CORE::CDataNode rawAttributes;
    ToMediaPlayerState( zone, typed, rawState, rawAttributes );

    CDeviceStateChange change;
    change.deviceId = zone.deviceId;
    change.capabilityId = zone.capabilityId;
    change.capabilityType = CCapabilityTypeNames::MediaPlayer;
    change.changedAt = CORE::CDateTime::NowUTCDateTime();
    change.cause.backendContextId = zone.pendingContextId;
    zone.capability->GetStateAsDataNode( change.oldState );

    CMediaPlayerCapability* capability = static_cast< CMediaPlayerCapability* >( const_cast< CICapability* >( zone.capability.GetPointerAlways() ) );
    bool changed = capability->UpdateState( typed, rawState, rawAttributes, change.changedAt, change.cause );
    SetCapabilityAvailability( zone.capability, CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );
    if ( changed )
    {
        zone.pendingContextId.Clear();
        zone.capability->GetStateAsDataNode( change.newState );
        NotifyStateChanged( change );
    }
    SetControllerOnline( *m_controllers[ zone.controller ], true );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::RegisterController( CController& controller )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    const CORE::CString number = CORE::UInt32ToString( (UInt32) controller.index + 1 );
    CDeviceInfo info;
    info.deviceId = MakeDeviceId( "c" + number );
    info.name = "Russound controller " + number;
    info.manufacturer = "Russound";
    info.model = m_model;
    info.backendName = GetName();
    info.backendDeviceId = "c" + number;

    CCapabilityDescription description;
    description.capabilityId = info.deviceId + ":" + CCapabilityTypeNames::BinarySensor;
    description.deviceId = info.deviceId;
    description.type = CCapabilityTypeNames::BinarySensor;
    description.backendCapabilityId = "connected";
    description.name = "Connected";
    description.deviceClass = "connectivity";
    description.category = DEVICE_CATEGORY_DIAGNOSTIC;

    CBinarySensorCapability* sensor = GUCEF_NEW CBinarySensorCapability( description );
    CICapabilityPtr sensorPtr( sensor );
    CBinarySensorState state;
    state.hasValue = true;
    state.isOn = true;
    CDeviceStateCause cause;
    sensor->UpdateState( state, "on", CORE::CDataNode( GUCEF_DATATYPE_OBJECT ), CORE::CDateTime::NowUTCDateTime(), cause );
    sensor->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );

    CDevicePtr device( GUCEF_NEW CDevice( info ) );
    device->SetCapability( sensorPtr );
    if ( !RegisterDevice( device ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RussoundBackend " + GetName() + ": controller " + number + " cannot be registered: its device id " + info.deviceId + " is taken" );
        return;
    }
    controller.registered = device;
    controller.sensor = sensorPtr;
    controller.deviceId = info.deviceId;
    controller.sensorId = description.capabilityId;
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::SetControllerOnline( CController& controller, bool online )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    if ( controller.sensor.IsNULL() )
        return;
    CBinarySensorState state;
    state.hasValue = true;
    state.isOn = online;

    CDeviceStateChange change;
    change.deviceId = controller.deviceId;
    change.capabilityId = controller.sensorId;
    change.capabilityType = CCapabilityTypeNames::BinarySensor;
    change.changedAt = CORE::CDateTime::NowUTCDateTime();
    controller.sensor->GetStateAsDataNode( change.oldState );
    CBinarySensorCapability* sensor = static_cast< CBinarySensorCapability* >( const_cast< CICapability* >( controller.sensor.GetPointerAlways() ) );
    bool changed = sensor->UpdateState( state, online ? "on" : "off", CORE::CDataNode( GUCEF_DATATYPE_OBJECT ), change.changedAt, change.cause );
    // the sensor reports the connection, so it is known also while the connection is gone
    SetCapabilityAvailability( controller.sensor, CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );
    if ( changed )
    {
        controller.sensor->GetStateAsDataNode( change.newState );
        NotifyStateChanged( change );
    }
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::RegisterZone( CZone& zone )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    CController& controller = *m_controllers[ zone.controller ];
    if ( controller.registered.IsNULL() )
        RegisterController( controller );

    const CORE::CString id = "c" + CORE::UInt32ToString( (UInt32) zone.controller + 1 ) + "z" + CORE::UInt32ToString( (UInt32) zone.zone + 1 );
    CDeviceInfo info;
    info.deviceId = MakeDeviceId( id );
    info.name = zone.name;
    info.manufacturer = "Russound";
    info.model = m_model;
    info.parentDeviceId = controller.deviceId;
    info.backendName = GetName();
    info.backendDeviceId = id;

    CCapabilityDescription description;
    description.capabilityId = info.deviceId + ":" + CCapabilityTypeNames::MediaPlayer;
    description.deviceId = info.deviceId;
    description.type = CCapabilityTypeNames::MediaPlayer;
    description.backendCapabilityId = id;
    description.name = zone.name;
    description.deviceClass = "speaker";

    CMediaPlayerCapability* capability = GUCEF_NEW CMediaPlayerCapability( description );
    CICapabilityPtr capabilityPtr( capability );
    CMediaPlayerState typed;
    CORE::CString rawState;
    CORE::CDataNode rawAttributes;
    ToMediaPlayerState( zone, typed, rawState, rawAttributes );
    CDeviceStateCause cause;
    capability->UpdateState( typed, rawState, rawAttributes, CORE::CDateTime::NowUTCDateTime(), cause );
    capability->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );

    CDevicePtr device( GUCEF_NEW CDevice( info ) );
    device->SetCapability( capabilityPtr );
    if ( !RegisterDevice( device ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "RussoundBackend " + GetName() + ": " + zone.name + " cannot be registered: its device id " + info.deviceId + " is taken" );
        return;
    }
    zone.registered = device;
    zone.capability = capabilityPtr;
    zone.deviceId = info.deviceId;
    zone.capabilityId = description.capabilityId;
    zone.pendingContextId.Clear();
    SetControllerOnline( controller, true );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::QueueRequest( CZone& zone )
{GUCEF_TRACE;
    if ( zone.queued || CONNECTION_CONNECTED != m_connection )
        return;
    zone.queued = true;
    m_requests.push_back( &zone );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::QueuePollRound( void )
{GUCEF_TRACE;
    for ( size_t i=0; i<m_zones.size(); ++i )
        QueueRequest( *m_zones[ i ] );
}

/*-------------------------------------------------------------------------*/

bool
CRussoundBackend::Send( const TRnetBytes& wire )
{GUCEF_TRACE;
    if ( GUCEF_NULL == m_socket || CONNECTION_CONNECTED != m_connection || wire.empty() )
        return false;
    return m_socket->Send( &wire[ 0 ], (UInt32) wire.size() );
}

/*-------------------------------------------------------------------------*/

bool
CRussoundBackend::ToWire( CZone& zone, const DEVICECONTROL::CDeviceCommand& command, TRnetBytes& wire, CORE::CString& error )
{GUCEF_TRACE;
    using namespace DEVICECONTROL;
    const CORE::CString& name = command.command;
    if ( CMediaPlayerState::CommandTurnOn == name || CMediaPlayerState::CommandTurnOff == name )
    {
        CRnetProtocol::BuildSetPower( zone.controller, zone.zone, CMediaPlayerState::CommandTurnOn == name, wire );
        return true;
    }
    if ( CMediaPlayerState::CommandVolumeSet == name )
    {
        Float64 level = command.params.GetAttributeValue( "volume_level" ).AsFloat64();
        UInt8 volume = (UInt8) ( level * CRnetProtocol::MaxVolume + 0.5 );
        CRnetProtocol::BuildSetVolume( zone.controller, zone.zone, volume, wire );
        return true;
    }
    if ( CMediaPlayerState::CommandVolumeMute == name )
    {
        // no mute state in RNET: muted is volume 0, unmuted the volume from before
        if ( ReadBool( command.params.GetAttributeValue( "is_volume_muted" ) ) )
        {
            if ( zone.volume > 0 )
                zone.volumeBeforeMute = zone.volume;
            CRnetProtocol::BuildSetVolume( zone.controller, zone.zone, 0, wire );
        }
        else
        {
            UInt8 volume = zone.volumeBeforeMute > 0 ? zone.volumeBeforeMute : (UInt8) ( CRnetProtocol::MaxVolume / 5 );
            CRnetProtocol::BuildSetVolume( zone.controller, zone.zone, volume, wire );
        }
        return true;
    }
    if ( CMediaPlayerState::CommandSelectSource == name )
    {
        CORE::CString source = command.params.GetAttributeValue( "source" ).AsString();
        for ( size_t i=0; i<m_sourceNames.size(); ++i )
        {
            if ( m_sourceNames[ i ] == source )
            {
                CRnetProtocol::BuildSetSource( zone.controller, zone.zone, (UInt8) i, wire );
                return true;
            }
        }
        error = "\"" + source + "\" is not a source of this controller";
        return false;
    }
    error = "the command \"" + name + "\" is not known to this backend";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnCommand( const DEVICECONTROL::CDeviceCommandHandlePtr& command )
{GUCEF_TRACE;
    DEVICECONTROL::CDeviceCommandHandlePtr handle( command );
    CZone* zone = FindZone( handle->GetCommand().capabilityId );
    if ( GUCEF_NULL == zone || zone->registered.IsNULL() )
    {
        handle->Fail( "this backend no longer has the device" );
        return;
    }
    if ( CONNECTION_CONNECTED != m_connection )
    {
        handle->Fail( "there is no connection to the controller" );
        return;
    }
    TRnetBytes wire;
    CORE::CString error;
    if ( !ToWire( *zone, handle->GetCommand(), wire, error ) )
    {
        handle->Fail( error );
        return;
    }
    if ( !Send( wire ) )
    {
        handle->Fail( "the command could not be sent to the controller" );
        return;
    }

    const CORE::CString contextId = GetName() + "-" + CORE::UInt32ToString( ++m_nextContext );
    zone->pendingContextId = contextId;
    zone->pending.push_back( handle );
    zone->refreshAtMs = DEVICECONTROL::GetDeviceControlTickInMs() + RefreshAfterCommandMs;
    DEVICECONTROL::CIBackendCapability* capability = ToBackendCapability( zone->capability );
    if ( GUCEF_NULL != capability )
        capability->OnCommandAccepted( handle, contextId );
    else
        handle->Confirm( "backend" );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::UpdateBackendStatus( void )
{GUCEF_TRACE;
    const CORE::CString address = m_host + ":" + CORE::UInt32ToString( m_port );
    if ( CONNECTION_CONNECTED != m_connection )
    {
        SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, m_lastError.IsNULLOrEmpty() ? "connecting to " + address : m_lastError + "; connecting again" );
        return;
    }
    if ( 0 == m_answeredZones )
    {
        SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTING, "connected to " + address + "; waiting for the controller to answer" );
        return;
    }
    SetStatus( DEVICECONTROL::DEVICE_BACKEND_CONNECTED, CORE::UInt32ToString( m_answeredZones ) + " of " +
               CORE::UInt32ToString( (UInt32) m_zones.size() ) + " zones answer, via " + address );
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnHousekeeping( void )
{GUCEF_TRACE;
    if ( GUCEF_NULL == m_socket )
        return;
    const UInt64 now = DEVICECONTROL::GetDeviceControlTickInMs();

    if ( CONNECTION_IDLE == m_connection )
    {
        if ( 0 != m_reconnectAtMs && now >= m_reconnectAtMs )
            Connect();
        return;
    }
    if ( CONNECTION_CONNECTING == m_connection )
    {
        if ( now - m_connectStartedAtMs >= m_connectTimeoutMs )
            OnConnectionLost( "no connection to " + m_host + ":" + CORE::UInt32ToString( m_port ) + " within " + CORE::UInt32ToString( m_connectTimeoutMs ) + " ms" );
        return;
    }

    // the watchdog of the connection: a request that gets no answer at all means a bridge or a controller that is gone
    if ( 0 != m_waitingSinceMs && now - m_waitingSinceMs >= m_responseTimeoutMs )
    {
        OnConnectionLost( "the controller does not answer within " + CORE::UInt32ToString( m_responseTimeoutMs ) + " ms" );
        return;
    }

    if ( 0 != m_nextPollAtMs && now >= m_nextPollAtMs )
    {
        QueuePollRound();
        m_nextPollAtMs = now + m_pollIntervalMs;
    }

    for ( size_t i=0; i<m_zones.size(); ++i )
    {
        CZone& zone = *m_zones[ i ];
        for ( size_t p=zone.pending.size(); p>0; --p )
            if ( zone.pending[ p - 1 ]->IsDone() )
                zone.pending.erase( zone.pending.begin() + ( p - 1 ) );
        if ( 0 != zone.refreshAtMs && now >= zone.refreshAtMs )
        {
            QueueRequest( zone );
            zone.refreshAtMs = zone.pending.empty() ? 0 : now + RefreshWhilePendingMs;
        }
    }

    if ( !m_requests.empty() && now >= m_nextRequestAtMs )
    {
        CZone* zone = m_requests.front();
        m_requests.pop_front();
        zone->queued = false;
        TRnetBytes wire;
        CRnetProtocol::BuildRequestZoneInfo( zone->controller, zone->zone, wire );
        if ( Send( wire ) )
        {
            // asking a zone that never answered is no proof of a dead controller, unless nothing answered yet
            if ( 0 == m_waitingSinceMs && ( zone->answered || 0 == m_answeredZones ) )
                m_waitingSinceMs = now;
        }
        m_nextRequestAtMs = now + RequestGapMs;
    }
}

/*-------------------------------------------------------------------------*/

void
CRussoundBackend::OnRecoveredFromStall( void )
{GUCEF_TRACE;
    if ( CONNECTION_CONNECTED != m_connection )
        return;
    for ( size_t i=0; i<m_zones.size(); ++i )
    {
        CZone& zone = *m_zones[ i ];
        if ( !zone.capability.IsNULL() )
            SetCapabilityAvailability( zone.capability, DEVICECONTROL::CDeviceAvailability( DEVICECONTROL::DEVICE_AVAILABILITY_AVAILABLE ) );
    }
    QueuePollRound();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace RUSSOUND */
}; /* namespace DEVICECONTROLPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
