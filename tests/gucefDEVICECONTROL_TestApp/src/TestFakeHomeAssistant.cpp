/*
 *  gucefDEVICECONTROL_TestApp: GUCEF test application for the DEVICECONTROL module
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_CWEBJSON_H
#include "gucefWEB_CWebJson.h"
#define GUCEF_WEB_CWEBJSON_H
#endif /* GUCEF_WEB_CWEBJSON_H ? */

#include "TestFakeHomeAssistant.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

typedef CORE::CString CString;
typedef CORE::CDataNode CDataNode;

const char* CFakeHomeAssistant::Token = "fake-long-lived-token";
const char* CFakeHomeAssistant::UserId = "fake-user-0001";

static const char* HaVersion = "2026.12.0";

/*-------------------------------------------------------------------------*/

static CString
Now( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToIso8601DateTimeString( true, true );
}

/*-------------------------------------------------------------------------*/

/** A text attribute, or null for an empty one, as Home Assistant writes the optional fields */
static void
SetTextOrNull( CDataNode& node, const char* name, const CString& value )
{
    if ( value.IsNULLOrEmpty() )
        node.SetAttribute( name, CORE::CVariant() );
    else
        node.SetAttribute( name, value );
}

/*-------------------------------------------------------------------------*/

static CString
ToJson( const CDataNode& node )
{
    CString text;
    WEB::CWebJson::ToText( node, text );
    return text;
}

/*-------------------------------------------------------------------------*/

static CDataNode
MakeAttributes( void )
{
    return CDataNode( GUCEF_DATATYPE_OBJECT );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CFakeHomeAssistant::CRunner::CRunner( CFakeHomeAssistant& owner )
    : MT::CActiveObject()
    , m_owner( owner )
{
}

/*-------------------------------------------------------------------------*/

CFakeHomeAssistant::CRunner::~CRunner()
{
    Deactivate( false, true );
}

/*-------------------------------------------------------------------------*/

const MT::CILockable*
CFakeHomeAssistant::CRunner::AsLockable( void ) const
{
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CFakeHomeAssistant::CRunner::OnThreadStart( void* taskdata )
{
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFakeHomeAssistant::CRunner::OnThreadCycle( void* taskdata )
{
    m_owner.m_pulseGenerator->ForceDirectPulse();
    m_owner.Process();
    return false;
}

/*-------------------------------------------------------------------------*/

CFakeHomeAssistant::CFakeHomeAssistant( void )
    : CORE::CObserver()
    , m_lock()
    , m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() )
    , m_server( GUCEF_NULL )
    , m_runner( GUCEF_NULL )
    , m_port( 0 )
    , m_token( Token )
    , m_floorsSupported( true )
    , m_answerPings( true )
    , m_floors()
    , m_areas()
    , m_devices()
    , m_entities()
    , m_states()
    , m_failing()
    , m_silent()
    , m_connections()
    , m_outbound()
    , m_dropRequested( false )
    , m_signedIn( 0 )
    , m_authFailures( 0 )
    , m_serviceCalls( 0 )
    , m_pings( 0 )
    , m_fetches( 0 )
    , m_nextContext( 1 )
    , m_lastDomain()
    , m_lastService()
    , m_lastEntityId()
    , m_lastServiceData()
    , m_lastContextId()
{
}

/*-------------------------------------------------------------------------*/

CFakeHomeAssistant::~CFakeHomeAssistant()
{
    Stop();
}

/*-------------------------------------------------------------------------*/

bool
CFakeHomeAssistant::Start( void )
{
    m_server = GUCEF_NEW WEB::CWebSocketServer( m_pulseGenerator );
    SubscribeTo( m_server );
    if ( !m_server->Listen( 0 ) )
        return false;
    m_port = m_server->GetHttpServer().GetBoundPort();
    m_runner = GUCEF_NEW CRunner( *this );
    return m_runner->Activate( GUCEF_NULL, 1, 1 );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::Stop( void )
{
    if ( GUCEF_NULL != m_runner )
    {
        m_runner->Deactivate( false, true );
        GUCEF_DELETE m_runner;
        m_runner = GUCEF_NULL;
    }
    UnsubscribeAllFromObserver();
    if ( GUCEF_NULL != m_server )
    {
        m_server->Close();
        GUCEF_DELETE m_server;
        m_server = GUCEF_NULL;
    }
    m_connections.clear();
}

/*-------------------------------------------------------------------------*/

CString
CFakeHomeAssistant::GetUrl( void ) const
{
    return "ws://127.0.0.1:" + CORE::UInt32ToString( m_port ) + "/api/websocket";
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SetToken( const CString& token )
{
    MT::CScopeMutex lock( m_lock );
    m_token = token;
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SetFloorsSupported( bool supported )
{
    MT::CScopeMutex lock( m_lock );
    m_floorsSupported = supported;
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SetAnswerPings( bool answer )
{
    MT::CScopeMutex lock( m_lock );
    m_answerPings = answer;
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::AddFloor( const CString& floorId, const CString& name )
{
    MT::CScopeMutex lock( m_lock );
    SFloor floor;
    floor.floorId = floorId;
    floor.name = name;
    m_floors.push_back( floor );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::AddArea( const CString& areaId, const CString& name, const CString& floorId )
{
    MT::CScopeMutex lock( m_lock );
    SArea area;
    area.areaId = areaId;
    area.name = name;
    area.floorId = floorId;
    m_areas.push_back( area );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::AddDevice( const CString& deviceId, const CString& name, const CString& manufacturer, const CString& model,
                               const CString& areaId, const CString& disabledBy )
{
    MT::CScopeMutex lock( m_lock );
    SDevice device;
    device.deviceId = deviceId;
    device.name = name;
    device.manufacturer = manufacturer;
    device.model = model;
    device.areaId = areaId;
    device.disabledBy = disabledBy;
    m_devices.push_back( device );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::AddRegistryEntity( const CString& entityId, const CString& uniqueId, const CString& platform, const CString& deviceId,
                                       const CString& name, const CString& entityCategory )
{
    MT::CScopeMutex lock( m_lock );
    SEntity entity;
    entity.entityId = entityId;
    entity.uniqueId = uniqueId;
    entity.platform = platform;
    entity.deviceId = deviceId;
    entity.name = name;
    entity.entityCategory = entityCategory;
    m_entities[ entityId ] = entity;

    CDataNode event( GUCEF_DATATYPE_OBJECT );
    event.SetAttribute( "event_type", "entity_registry_updated" );
    CDataNode* data = event.AddChild( "data", GUCEF_DATATYPE_OBJECT );
    data->SetAttribute( "action", "create" );
    data->SetAttribute( "entity_id", entityId );
    QueueEvent( "entity_registry_updated", event );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SetState( const CString& entityId, const CString& state, const CDataNode& attributes, bool push )
{
    MT::CScopeMutex lock( m_lock );
    std::map< CString, SState >::iterator existing = m_states.find( entityId );
    bool had = existing != m_states.end();
    SState old;
    if ( had )
        old = (*existing).second;

    SState& now = m_states[ entityId ];
    now.lastChanged = ( had && old.state == state ) ? old.lastChanged : Now();
    now.state = state;
    now.attributes = attributes;
    now.attributes.SetName( "attributes" );
    now.contextId = NewContextId();
    now.parentId = CString::Empty;
    now.userId = CString::Empty;
    if ( push )
        QueueStateChanged( entityId, had ? &old : GUCEF_NULL, &now );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::RemoveEntity( const CString& entityId )
{
    MT::CScopeMutex lock( m_lock );
    if ( m_entities.erase( entityId ) > 0 )
    {
        CDataNode event( GUCEF_DATATYPE_OBJECT );
        event.SetAttribute( "event_type", "entity_registry_updated" );
        CDataNode* data = event.AddChild( "data", GUCEF_DATATYPE_OBJECT );
        data->SetAttribute( "action", "remove" );
        data->SetAttribute( "entity_id", entityId );
        QueueEvent( "entity_registry_updated", event );
    }
    std::map< CString, SState >::iterator state = m_states.find( entityId );
    if ( state != m_states.end() )
    {
        SState old = (*state).second;
        m_states.erase( state );
        QueueStateChanged( entityId, &old, GUCEF_NULL );
    }
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::RenameEntity( const CString& entityId, const CString& newEntityId )
{
    MT::CScopeMutex lock( m_lock );
    std::map< CString, SEntity >::iterator entity = m_entities.find( entityId );
    if ( entity != m_entities.end() )
    {
        SEntity renamed = (*entity).second;
        renamed.entityId = newEntityId;
        m_entities.erase( entity );
        m_entities[ newEntityId ] = renamed;

        CDataNode event( GUCEF_DATATYPE_OBJECT );
        event.SetAttribute( "event_type", "entity_registry_updated" );
        CDataNode* data = event.AddChild( "data", GUCEF_DATATYPE_OBJECT );
        data->SetAttribute( "action", "update" );
        data->SetAttribute( "entity_id", newEntityId );
        data->SetAttribute( "old_entity_id", entityId );
        QueueEvent( "entity_registry_updated", event );
    }
    std::map< CString, SState >::iterator state = m_states.find( entityId );
    if ( state != m_states.end() )
    {
        SState moved = (*state).second;
        m_states.erase( state );
        QueueStateChanged( entityId, &moved, GUCEF_NULL );
        moved.contextId = NewContextId();
        m_states[ newEntityId ] = moved;
        QueueStateChanged( newEntityId, GUCEF_NULL, &moved );
    }
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::RenameDevice( const CString& deviceId, const CString& name )
{
    MT::CScopeMutex lock( m_lock );
    for ( size_t i=0; i<m_devices.size(); ++i )
    {
        if ( m_devices[ i ].deviceId == deviceId )
            m_devices[ i ].nameByUser = name;
    }
    CDataNode event( GUCEF_DATATYPE_OBJECT );
    event.SetAttribute( "event_type", "device_registry_updated" );
    CDataNode* data = event.AddChild( "data", GUCEF_DATATYPE_OBJECT );
    data->SetAttribute( "action", "update" );
    data->SetAttribute( "device_id", deviceId );
    QueueEvent( "device_registry_updated", event );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SetFailing( const CString& entityId, bool failing )
{
    MT::CScopeMutex lock( m_lock );
    if ( failing )
        m_failing.insert( entityId );
    else
        m_failing.erase( entityId );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SetSilent( const CString& entityId, bool silent )
{
    MT::CScopeMutex lock( m_lock );
    if ( silent )
        m_silent.insert( entityId );
    else
        m_silent.erase( entityId );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::DropConnections( void )
{
    MT::CScopeMutex lock( m_lock );
    m_dropRequested = true;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeHomeAssistant::GetSignedInCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_signedIn;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeHomeAssistant::GetAuthFailureCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_authFailures;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeHomeAssistant::GetServiceCallCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_serviceCalls;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeHomeAssistant::GetPingCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_pings;
}

/*-------------------------------------------------------------------------*/

UInt32
CFakeHomeAssistant::GetFetchCount( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_fetches;
}

/*-------------------------------------------------------------------------*/

bool
CFakeHomeAssistant::GetLastServiceCall( CString& domain, CString& service, CString& entityId, CDataNode& serviceData, CString& contextId ) const
{
    MT::CScopeMutex lock( m_lock );
    if ( 0 == m_serviceCalls )
        return false;
    domain = m_lastDomain;
    service = m_lastService;
    entityId = m_lastEntityId;
    serviceData = m_lastServiceData;
    contextId = m_lastContextId;
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CFakeHomeAssistant::GetStateText( const CString& entityId ) const
{
    MT::CScopeMutex lock( m_lock );
    std::map< CString, SState >::const_iterator i = m_states.find( entityId );
    return i == m_states.end() ? CString::Empty : (*i).second.state;
}

/*-------------------------------------------------------------------------*/

CString
CFakeHomeAssistant::NewContextId( void )
{
    // Home Assistant uses ULIDs; any unique text serves the client
    return "01FAKECONTEXT" + CORE::UInt32ToString( m_nextContext++ );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::SeedHome( void )
{
    AddFloor( "ground", "Ground floor" );
    AddArea( "living_room", "Living room", "ground" );
    AddArea( "kitchen", "Kitchen", "ground" );

    AddDevice( "dev-streamer", "Living room streamer", "Linkplay", "WiiM Pro", "living_room" );
    AddDevice( "dev-ceiling", "Kitchen ceiling", "Signify", "Hue White Ambiance", "kitchen" );
    AddDevice( "dev-plug", "Coffee plug", "TP-Link", "P110", "kitchen" );
    AddDevice( "dev-door", "Front door sensor", "Aqara", "MCCGQ11LM", "living_room" );
    AddDevice( "dev-old", "Old thing", "Nobody", "Gone", "kitchen", "user" );

    AddRegistryEntity( "media_player.living_room_streamer", "wiim-0001", "linkplay", "dev-streamer" );
    AddRegistryEntity( "light.kitchen_ceiling", "hue-0001", "hue", "dev-ceiling" );
    AddRegistryEntity( "switch.coffee_machine", "plug-0001", "tplink", "dev-plug", "Coffee machine" );
    AddRegistryEntity( "sensor.coffee_machine_power", "plug-0001-power", "tplink", "dev-plug" );
    AddRegistryEntity( "sensor.coffee_plug_signal", "plug-0001-rssi", "tplink", "dev-plug", CString::Empty, "diagnostic" );
    AddRegistryEntity( "binary_sensor.front_door", "door-0001", "zha", "dev-door" );
    AddRegistryEntity( "sensor.old_thing", "old-0001", "nobody", "dev-old" );
    AddRegistryEntity( "automation.morning", "auto-0001", "automation", CString::Empty );

    CDataNode a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Living room streamer" );
    a.SetAttribute( "supported_features", (UInt32) ( 1 | 4 | 8 | 16 | 32 | 128 | 256 | 2048 | 4096 | 16384 ) );
    a.SetAttribute( "volume_level", 0.25f );
    a.SetAttribute( "is_volume_muted", false );
    a.SetAttribute( "source", "Wi-Fi" );
    CDataNode* sources = a.AddChild( "source_list", GUCEF_DATATYPE_ARRAY );
    sources->AddValueAsChild( CString( "Wi-Fi" ) );
    sources->AddValueAsChild( CString( "Bluetooth" ) );
    sources->AddValueAsChild( CString( "Line In" ) );
    a.SetAttribute( "media_title", "Track 1" );
    SetState( "media_player.living_room_streamer", "paused", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Kitchen ceiling" );
    CDataNode* modes = a.AddChild( "supported_color_modes", GUCEF_DATATYPE_ARRAY );
    modes->AddValueAsChild( CString( "color_temp" ) );
    a.SetAttribute( "min_color_temp_kelvin", (UInt32) 2200 );
    a.SetAttribute( "max_color_temp_kelvin", (UInt32) 6500 );
    a.SetAttribute( "color_mode", CORE::CVariant() );
    a.SetAttribute( "brightness", CORE::CVariant() );
    SetState( "light.kitchen_ceiling", "off", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Coffee machine" );
    SetState( "switch.coffee_machine", "off", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Coffee plug power" );
    a.SetAttribute( "unit_of_measurement", "W" );
    a.SetAttribute( "device_class", "power" );
    a.SetAttribute( "state_class", "measurement" );
    SetState( "sensor.coffee_machine_power", "1.5", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Coffee plug signal" );
    a.SetAttribute( "unit_of_measurement", "dBm" );
    SetState( "sensor.coffee_plug_signal", "-61", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Front door" );
    a.SetAttribute( "device_class", "door" );
    SetState( "binary_sensor.front_door", "off", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Old thing" );
    SetState( "sensor.old_thing", "3", a, false );

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Morning" );
    SetState( "automation.morning", "on", a, false );

    // russound_rnet configured in YAML: the zones have no unique id, so no registry entry and no device
    for ( UInt32 zone=1; zone<=2; ++zone )
    {
        a = MakeAttributes();
        a.SetAttribute( "friendly_name", 1 == zone ? "Living Room Zone" : "Kitchen Zone" );
        a.SetAttribute( "supported_features", (UInt32) ( 4 | 8 | 128 | 256 | 2048 ) );
        a.SetAttribute( "volume_level", 0.4f );
        a.SetAttribute( "source", "Streamer" );
        CDataNode* zoneSources = a.AddChild( "source_list", GUCEF_DATATYPE_ARRAY );
        zoneSources->AddValueAsChild( CString( "Streamer" ) );
        zoneSources->AddValueAsChild( CString( "Tuner" ) );
        SetState( "media_player.zone_" + CORE::UInt32ToString( zone ), 1 == zone ? "on" : "off", a, false );
    }

    a = MakeAttributes();
    a.SetAttribute( "friendly_name", "Outside temperature" );
    a.SetAttribute( "unit_of_measurement", "\xC2\xB0" "C" );
    a.SetAttribute( "device_class", "temperature" );
    SetState( "sensor.outside_temperature", "11.5", a, false );

    MT::CScopeMutex lock( m_lock );
    m_outbound.clear();
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{
    if ( WEB::CWebSocketServer::ClientConnectedEvent == eventId && GUCEF_NULL != eventData )
    {
        WEB::TWebSocketConnectionPtr connection = static_cast< WEB::TWebSocketServerConnectedEventData* >( eventData )->GetData();
        MT::CScopeMutex lock( m_lock );
        SConnection& state = m_connections[ connection ];
        state.authenticated = false;
        CDataNode message( GUCEF_DATATYPE_OBJECT );
        message.SetAttribute( "type", "auth_required" );
        message.SetAttribute( "ha_version", HaVersion );
        Reply( connection, message );
    }
    else
    if ( WEB::CWebSocketServer::TextMessageEvent == eventId && GUCEF_NULL != eventData )
    {
        const WEB::SWebSocketServerTextMessage& message = static_cast< WEB::TWebSocketServerTextMessageEventData* >( eventData )->GetData();
        OnText( message.connection, message.text );
    }
    else
    if ( WEB::CWebSocketServer::ClientDisconnectedEvent == eventId && GUCEF_NULL != eventData )
    {
        WEB::TWebSocketConnectionPtr connection = static_cast< WEB::TWebSocketServerClosedEventData* >( eventData )->GetData().connection;
        MT::CScopeMutex lock( m_lock );
        m_connections.erase( connection );
    }
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::OnText( const WEB::TWebSocketConnectionPtr& connection, const CString& text )
{
    CDataNode message;
    if ( !WEB::CWebJson::FromText( text, message ) )
        return;

    MT::CScopeMutex lock( m_lock );
    TConnectionMap::iterator i = m_connections.find( connection );
    if ( i == m_connections.end() )
        return;
    SConnection& state = (*i).second;

    CString type = message.GetAttributeValue( "type" ).AsString();
    if ( !state.authenticated )
    {
        if ( "auth" == type && message.GetAttributeValue( "access_token" ).AsString() == m_token )
        {
            state.authenticated = true;
            ++m_signedIn;
            CDataNode answer( GUCEF_DATATYPE_OBJECT );
            answer.SetAttribute( "type", "auth_ok" );
            answer.SetAttribute( "ha_version", HaVersion );
            Reply( connection, answer );
        }
        else
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FakeHomeAssistant: refused the sign in message " + text );
            ++m_authFailures;
            CDataNode answer( GUCEF_DATATYPE_OBJECT );
            answer.SetAttribute( "type", "auth_invalid" );
            answer.SetAttribute( "message", "Invalid access token or password" );
            Reply( connection, answer );
            SOutbound close;
            close.connection = connection;
            close.close = true;
            m_outbound.push_back( close );
        }
        return;
    }
    HandleCommand( connection, state, message );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::HandleCommand( const WEB::TWebSocketConnectionPtr& connection, SConnection& state, const CDataNode& message )
{
    UInt32 id = message.GetAttributeValue( "id" ).AsUInt32( 0 );
    CString type = message.GetAttributeValue( "type" ).AsString();

    if ( "ping" == type )
    {
        ++m_pings;
        if ( !m_answerPings )
            return;
        CDataNode answer( GUCEF_DATATYPE_OBJECT );
        answer.SetAttribute( "id", id );
        answer.SetAttribute( "type", "pong" );
        Reply( connection, answer );
        return;
    }
    if ( "subscribe_events" == type )
    {
        state.subscriptions[ message.GetAttributeValue( "event_type" ).AsString() ] = id;
        ReplyResult( connection, id, GUCEF_NULL );
        return;
    }
    if ( "config/floor_registry/list" == type )
    {
        if ( !m_floorsSupported )
        {
            ReplyError( connection, id, "unknown_command", "Unknown command." );
            return;
        }
        CDataNode result( GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_floors.size(); ++i )
        {
            CDataNode* floor = result.AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
            floor->SetAttribute( "floor_id", m_floors[ i ].floorId );
            floor->SetAttribute( "name", m_floors[ i ].name );
            floor->SetAttribute( "level", (Int32) 0 );
        }
        ReplyResult( connection, id, &result );
        return;
    }
    if ( "config/area_registry/list" == type )
    {
        CDataNode result( GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_areas.size(); ++i )
        {
            CDataNode* area = result.AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
            area->SetAttribute( "area_id", m_areas[ i ].areaId );
            area->SetAttribute( "name", m_areas[ i ].name );
            SetTextOrNull( *area, "floor_id", m_areas[ i ].floorId );
        }
        ReplyResult( connection, id, &result );
        return;
    }
    if ( "config/device_registry/list" == type )
    {
        CDataNode result( GUCEF_DATATYPE_ARRAY );
        for ( size_t i=0; i<m_devices.size(); ++i )
        {
            const SDevice& d = m_devices[ i ];
            CDataNode* device = result.AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
            device->SetAttribute( "id", d.deviceId );
            device->SetAttribute( "name", d.name );
            SetTextOrNull( *device, "name_by_user", d.nameByUser );
            device->SetAttribute( "manufacturer", d.manufacturer );
            device->SetAttribute( "model", d.model );
            device->SetAttribute( "sw_version", "1.0" );
            SetTextOrNull( *device, "area_id", d.areaId );
            SetTextOrNull( *device, "via_device_id", CString::Empty );
            SetTextOrNull( *device, "disabled_by", d.disabledBy );
            device->AddChild( "labels", GUCEF_DATATYPE_ARRAY );
        }
        ReplyResult( connection, id, &result );
        return;
    }
    if ( "config/entity_registry/list" == type )
    {
        CDataNode result( GUCEF_DATATYPE_ARRAY );
        std::map< CString, SEntity >::const_iterator i = m_entities.begin();
        while ( i != m_entities.end() )
        {
            const SEntity& e = (*i).second;
            CDataNode* entity = result.AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
            entity->SetAttribute( "entity_id", e.entityId );
            entity->SetAttribute( "unique_id", e.uniqueId );
            entity->SetAttribute( "platform", e.platform );
            SetTextOrNull( *entity, "device_id", e.deviceId );
            SetTextOrNull( *entity, "area_id", CString::Empty );
            SetTextOrNull( *entity, "name", e.name );
            SetTextOrNull( *entity, "entity_category", e.entityCategory );
            SetTextOrNull( *entity, "disabled_by", CString::Empty );
            SetTextOrNull( *entity, "hidden_by", CString::Empty );
            ++i;
        }
        ReplyResult( connection, id, &result );
        return;
    }
    if ( "get_states" == type )
    {
        ++m_fetches;
        CDataNode result( GUCEF_DATATYPE_ARRAY );
        std::map< CString, SState >::const_iterator i = m_states.begin();
        while ( i != m_states.end() )
        {
            CDataNode* node = result.AddChild( CString::Empty, GUCEF_DATATYPE_OBJECT );
            StateToNode( (*i).first, (*i).second, *node );
            ++i;
        }
        ReplyResult( connection, id, &result );
        return;
    }
    if ( "call_service" == type )
    {
        CallService( connection, id, message );
        return;
    }
    ReplyError( connection, id, "unknown_command", "Unknown command." );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::CallService( const WEB::TWebSocketConnectionPtr& connection, UInt32 id, const CDataNode& message )
{
    ++m_serviceCalls;
    m_lastDomain = message.GetAttributeValue( "domain" ).AsString();
    m_lastService = message.GetAttributeValue( "service" ).AsString();
    m_lastEntityId = CString::Empty;
    const CDataNode* target = message.FindChild( "target" );
    if ( GUCEF_NULL != target )
        m_lastEntityId = target->GetAttributeValue( "entity_id" ).AsString();
    const CDataNode* data = message.FindChild( "service_data" );
    m_lastServiceData = GUCEF_NULL != data ? *data : CDataNode( GUCEF_DATATYPE_OBJECT );
    m_lastContextId = CString::Empty;

    std::map< CString, SState >::iterator entity = m_states.find( m_lastEntityId );
    if ( entity == m_states.end() )
    {
        ReplyError( connection, id, "not_found", "Entity " + m_lastEntityId + " not found" );
        return;
    }
    if ( m_failing.find( m_lastEntityId ) != m_failing.end() )
    {
        ReplyError( connection, id, "home_assistant_error", "The device did not answer" );
        return;
    }

    SState old = (*entity).second;
    SState now = old;
    CString error;
    if ( !ApplyService( m_lastDomain, m_lastService, m_lastServiceData, now, error ) )
    {
        ReplyError( connection, id, "service_validation_error", error );
        return;
    }

    CString contextId = NewContextId();
    m_lastContextId = contextId;
    if ( m_silent.find( m_lastEntityId ) == m_silent.end() )
    {
        // the state the service made goes out before the result, with the context of the call
        if ( now.state != old.state )
            now.lastChanged = Now();
        now.contextId = contextId;
        now.parentId = CString::Empty;
        now.userId = UserId;
        (*entity).second = now;
        QueueStateChanged( m_lastEntityId, &old, &now );
    }

    CDataNode result( GUCEF_DATATYPE_OBJECT );
    CDataNode* context = result.AddChild( "context", GUCEF_DATATYPE_OBJECT );
    context->SetAttribute( "id", contextId );
    context->SetAttribute( "parent_id", CORE::CVariant() );
    context->SetAttribute( "user_id", UserId );
    result.SetAttribute( "response", CORE::CVariant() );
    ReplyResult( connection, id, &result );
}

/*-------------------------------------------------------------------------*/

bool
CFakeHomeAssistant::ApplyService( const CString& domain, const CString& service, const CDataNode& data, SState& state, CString& error )
{
    CDataNode& a = state.attributes;
    if ( "media_player" == domain )
    {
        if ( "turn_on" == service ) { if ( "off" == state.state ) state.state = "on"; return true; }
        if ( "turn_off" == service ) { state.state = "off"; return true; }
        if ( "media_play" == service ) { state.state = "playing"; return true; }
        if ( "media_pause" == service ) { state.state = "paused"; return true; }
        if ( "media_stop" == service ) { state.state = "idle"; return true; }
        if ( "media_next_track" == service || "media_previous_track" == service )
        {
            a.SetAttribute( "media_title", "media_next_track" == service ? "Track 2" : "Track 0" );
            return true;
        }
        if ( "volume_set" == service )
        {
            a.SetAttribute( "volume_level", (Float32) data.GetAttributeValue( "volume_level" ).AsFloat64( 0.0 ) );
            return true;
        }
        if ( "volume_mute" == service )
        {
            a.SetAttribute( "is_volume_muted", data.GetAttributeValue( "is_volume_muted" ).AsBool( false ) );
            return true;
        }
        if ( "select_source" == service )
        {
            CString source = data.GetAttributeValue( "source" ).AsString();
            CORE::CString::StringVector sources;
            const CDataNode* list = a.FindChild( "source_list" );
            bool known = false;
            if ( GUCEF_NULL != list )
            {
                CDataNode::TVariantVector values = list->GetChildrenValues();
                for ( size_t i=0; i<values.size(); ++i )
                    known = known || values[ i ].AsString() == source;
            }
            if ( !known )
            {
                error = "Source " + source + " is not known";
                return false;
            }
            a.SetAttribute( "source", source );
            return true;
        }
    }
    else
    if ( "light" == domain )
    {
        bool toOn = "turn_on" == service || ( "toggle" == service && "off" == state.state );
        bool toOff = "turn_off" == service || ( "toggle" == service && "on" == state.state );
        if ( toOn )
        {
            state.state = "on";
            UInt32 brightness = a.GetAttributeValue( "brightness" ).AsUInt32( 255 );
            if ( 0 == brightness )
                brightness = 255;
            if ( data.GetAttributeValue( "brightness" ).IsNumber() )
                brightness = data.GetAttributeValue( "brightness" ).AsUInt32( 255 );
            if ( data.GetAttributeValue( "brightness_pct" ).IsNumber() )
                brightness = (UInt32) ( data.GetAttributeValue( "brightness_pct" ).AsFloat64( 100.0 ) * 255.0 / 100.0 + 0.5 );
            a.SetAttribute( "brightness", brightness );
            a.SetAttribute( "color_mode", "color_temp" );
            UInt32 kelvin = a.GetAttributeValue( "color_temp_kelvin" ).AsUInt32( 2700 );
            if ( data.GetAttributeValue( "color_temp_kelvin" ).IsNumber() )
                kelvin = data.GetAttributeValue( "color_temp_kelvin" ).AsUInt32( 2700 );
            a.SetAttribute( "color_temp_kelvin", kelvin );
            return true;
        }
        if ( toOff )
        {
            state.state = "off";
            a.SetAttribute( "brightness", CORE::CVariant() );
            a.SetAttribute( "color_mode", CORE::CVariant() );
            a.SetAttribute( "color_temp_kelvin", CORE::CVariant() );
            return true;
        }
    }
    else
    if ( "switch" == domain )
    {
        if ( "turn_on" == service ) { state.state = "on"; return true; }
        if ( "turn_off" == service ) { state.state = "off"; return true; }
        if ( "toggle" == service ) { state.state = "on" == state.state ? "off" : "on"; return true; }
    }
    error = "Service " + domain + "." + service + " not found.";
    return false;
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::StateToNode( const CString& entityId, const SState& state, CDataNode& node ) const
{
    node.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.SetAttribute( "entity_id", entityId );
    node.SetAttribute( "state", state.state );
    CDataNode attributes( state.attributes );
    attributes.SetName( "attributes" );
    attributes.SetNodeType( GUCEF_DATATYPE_OBJECT );
    node.AddChild( attributes );
    node.SetAttribute( "last_changed", state.lastChanged );
    node.SetAttribute( "last_reported", state.lastChanged );
    node.SetAttribute( "last_updated", state.lastChanged );
    CDataNode* context = node.AddChild( "context", GUCEF_DATATYPE_OBJECT );
    context->SetAttribute( "id", state.contextId );
    SetTextOrNull( *context, "parent_id", state.parentId );
    SetTextOrNull( *context, "user_id", state.userId );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::QueueStateChanged( const CString& entityId, const SState* oldState, const SState* newState )
{
    CDataNode event( GUCEF_DATATYPE_OBJECT );
    event.SetAttribute( "event_type", "state_changed" );
    CDataNode* data = event.AddChild( "data", GUCEF_DATATYPE_OBJECT );
    data->SetAttribute( "entity_id", entityId );
    if ( GUCEF_NULL != oldState )
    {
        CDataNode* node = data->AddChild( "old_state", GUCEF_DATATYPE_OBJECT );
        StateToNode( entityId, *oldState, *node );
    }
    else
        data->SetAttribute( "old_state", CORE::CVariant() );
    if ( GUCEF_NULL != newState )
    {
        CDataNode* node = data->AddChild( "new_state", GUCEF_DATATYPE_OBJECT );
        StateToNode( entityId, *newState, *node );
    }
    else
        data->SetAttribute( "new_state", CORE::CVariant() );
    event.SetAttribute( "origin", "LOCAL" );
    event.SetAttribute( "time_fired", Now() );
    const SState* contextOf = GUCEF_NULL != newState ? newState : oldState;
    CDataNode* context = event.AddChild( "context", GUCEF_DATATYPE_OBJECT );
    context->SetAttribute( "id", GUCEF_NULL != newState ? contextOf->contextId : NewContextId() );
    SetTextOrNull( *context, "parent_id", GUCEF_NULL != newState ? contextOf->parentId : CString::Empty );
    SetTextOrNull( *context, "user_id", GUCEF_NULL != newState ? contextOf->userId : CString::Empty );
    QueueEvent( "state_changed", event );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::QueueEvent( const CString& eventType, const CDataNode& event )
{
    SOutbound outbound;
    outbound.eventType = eventType;
    outbound.text = ToJson( event );
    outbound.close = false;
    m_outbound.push_back( outbound );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::Reply( const WEB::TWebSocketConnectionPtr& connection, const CDataNode& message )
{
    SOutbound outbound;
    outbound.connection = connection;
    outbound.text = ToJson( message );
    outbound.close = false;
    m_outbound.push_back( outbound );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::ReplyResult( const WEB::TWebSocketConnectionPtr& connection, UInt32 id, const CDataNode* result )
{
    CDataNode message( GUCEF_DATATYPE_OBJECT );
    message.SetAttribute( "id", id );
    message.SetAttribute( "type", "result" );
    message.SetAttribute( "success", true );
    if ( GUCEF_NULL != result )
    {
        CDataNode copy( *result );
        copy.SetName( "result" );
        message.AddChild( copy );
    }
    else
        message.SetAttribute( "result", CORE::CVariant() );
    Reply( connection, message );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::ReplyError( const WEB::TWebSocketConnectionPtr& connection, UInt32 id, const CString& code, const CString& text )
{
    CDataNode message( GUCEF_DATATYPE_OBJECT );
    message.SetAttribute( "id", id );
    message.SetAttribute( "type", "result" );
    message.SetAttribute( "success", false );
    CDataNode* error = message.AddChild( "error", GUCEF_DATATYPE_OBJECT );
    error->SetAttribute( "code", code );
    error->SetAttribute( "message", text );
    Reply( connection, message );
}

/*-------------------------------------------------------------------------*/

void
CFakeHomeAssistant::Process( void )
{
    // what to send is put together under the lock and sent without it: a close calls back into OnNotify
    struct SSend { WEB::TWebSocketConnectionPtr connection; CString text; bool close; };
    std::vector< SSend > sends;
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_outbound.size(); ++i )
        {
            const SOutbound& outbound = m_outbound[ i ];
            if ( outbound.eventType.IsNULLOrEmpty() )
            {
                SSend send;
                send.connection = outbound.connection;
                send.text = outbound.text;
                send.close = outbound.close;
                sends.push_back( send );
                continue;
            }
            TConnectionMap::iterator c = m_connections.begin();
            while ( c != m_connections.end() )
            {
                std::map< CString, UInt32 >::iterator subscription = (*c).second.subscriptions.find( outbound.eventType );
                if ( (*c).second.authenticated && subscription != (*c).second.subscriptions.end() )
                {
                    SSend send;
                    send.connection = (*c).first;
                    send.text = "{\"id\":" + CORE::UInt32ToString( (*subscription).second ) + ",\"type\":\"event\",\"event\":" + outbound.text + "}";
                    send.close = false;
                    sends.push_back( send );
                }
                ++c;
            }
        }
        m_outbound.clear();
        if ( m_dropRequested )
        {
            m_dropRequested = false;
            TConnectionMap::iterator c = m_connections.begin();
            while ( c != m_connections.end() )
            {
                SSend send;
                send.connection = (*c).first;
                send.close = true;
                sends.push_back( send );
                ++c;
            }
        }
    }
    for ( size_t i=0; i<sends.size(); ++i )
    {
        WEB::TWebSocketConnectionPtr connection = sends[ i ].connection;
        if ( connection.IsNULL() )
            continue;
        if ( sends[ i ].close )
            connection->Close( WEB::WEBSOCKET_CLOSE_GOING_AWAY, "going away" );
        else
            connection->SendText( sends[ i ].text );
    }
}

/*-------------------------------------------------------------------------*/
