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

#include <math.h>
#include <exception>

#include <vector>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H
#include "TestFakeHomeAssistant.h"
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H
#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H ? */

#include "TestDeviceControl.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::DEVICECONTROL;

/*-------------------------------------------------------------------------*/

bool
DcTestAddHomeAssistantBackend( const CFakeHomeAssistant& fake, const CORE::CString& name, const CORE::CString& token, CORE::CString& error )
{
    CORE::CString tokenFile = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( tokenFile, "gucefDEVICECONTROL_TestApp_" + name + "_token.txt" );
    if ( !CORE::WriteStringAsTextFile( tokenFile, token + "\n" ) )
    {
        error = "the token file cannot be written";
        return false;
    }
    CDeviceBackendSettings settings;
    settings.backendType = "homeassistant";
    settings.name = name;
    settings.settingsVersion = 1;
    settings.settings.SetAttribute( "url", fake.GetUrl() );
    settings.settings.SetAttribute( "tokenFile", tokenFile );
    settings.settings.SetAttribute( "pingIntervalMs", (UInt32) 300 );
    settings.settings.SetAttribute( "pongTimeoutMs", (UInt32) 500 );
    settings.settings.SetAttribute( "reconnectMinMs", (UInt32) 100 );
    settings.settings.SetAttribute( "reconnectMaxMs", (UInt32) 400 );
    settings.settings.SetAttribute( "refreshDelayMs", (UInt32) 100 );
    return CDeviceControlGlobal::Instance()->AddBackend( settings, error );
}

/*-------------------------------------------------------------------------*/

namespace {

/** Keeps what the registry tells its listeners, for the test thread */
class CRecordingListener : public CIDeviceEventListener
{
    public:

    struct SAvailability { CORE::CString capabilityId; CDeviceAvailability availability; };

    virtual void OnStateChanged( const CDeviceStateChange& change ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        m_changes.push_back( change );
    }

    virtual void OnAvailabilityChanged( const CORE::CString& deviceId, const CORE::CString& capabilityId, const CDeviceAvailability& availability ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        SAvailability entry;
        entry.capabilityId = capabilityId;
        entry.availability = availability;
        m_availability.push_back( entry );
    }

    /** The last state change of the capability; false when there was none */
    bool LastChange( const CORE::CString& capabilityId, CDeviceStateChange& change ) const
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=m_changes.size(); i>0; --i )
        {
            if ( m_changes[ i-1 ].capabilityId == capabilityId )
            {
                change = m_changes[ i-1 ];
                return true;
            }
        }
        return false;
    }

    bool SawUnavailable( const CORE::CString& capabilityId ) const
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_availability.size(); ++i )
        {
            if ( m_availability[ i ].capabilityId == capabilityId && !m_availability[ i ].availability.IsAvailable() )
                return true;
        }
        return false;
    }

    void Clear( void )
    {
        MT::CScopeMutex lock( m_lock );
        m_changes.clear();
        m_availability.clear();
    }

    private:

    mutable MT::CMutex m_lock;
    std::vector< CDeviceStateChange > m_changes;
    std::vector< SAvailability > m_availability;
};

/*-------------------------------------------------------------------------*/

CICapabilityPtr
FindCapability( const CORE::CString& capabilityId )
{
    CIDevicePtr device;
    CICapabilityPtr capability;
    CDeviceControlGlobal::Instance()->GetDeviceRegistry().FindCapability( capabilityId, device, capability );
    return capability;
}

/*-------------------------------------------------------------------------*/

bool
HasCapability( const CORE::CString& capabilityId )
{
    return !FindCapability( capabilityId ).IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
HasDevice( const CORE::CString& deviceId )
{
    return !CDeviceControlGlobal::Instance()->GetDeviceRegistry().GetDevice( deviceId ).IsNULL();
}

/*-------------------------------------------------------------------------*/

CORE::CString
DeviceName( const CORE::CString& deviceId )
{
    CIDevicePtr device = CDeviceControlGlobal::Instance()->GetDeviceRegistry().GetDevice( deviceId );
    return device.IsNULL() ? CORE::CString::Empty : device->GetInfo().name;
}

/*-------------------------------------------------------------------------*/

bool
IsAvailable( const CORE::CString& capabilityId )
{
    CICapabilityPtr capability = FindCapability( capabilityId );
    return !capability.IsNULL() && capability->GetAvailability().IsAvailable();
}

/*-------------------------------------------------------------------------*/

CORE::CString
BackendIdOf( const CORE::CString& capabilityId )
{
    CICapabilityPtr capability = FindCapability( capabilityId );
    return capability.IsNULL() ? CORE::CString::Empty : capability->GetBackendCapabilityId();
}

/*-------------------------------------------------------------------------*/

CMediaPlayerState
PlayerState( const CORE::CString& capabilityId )
{
    CICapabilityPtr capability = FindCapability( capabilityId );
    const CIMediaPlayer* player = capability.IsNULL() ? GUCEF_NULL : dynamic_cast< const CIMediaPlayer* >( capability.GetPointerAlways() );
    return GUCEF_NULL != player ? player->GetMediaPlayerState() : CMediaPlayerState();
}

/*-------------------------------------------------------------------------*/

EDeviceBackendStatus
BackendStatus( const CORE::CString& name )
{
    CIDeviceBackendPtr backend = CDeviceControlGlobal::Instance()->GetBackend( name );
    return backend.IsNULL() ? DEVICE_BACKEND_STOPPED : backend->GetStatus();
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
Command( const CORE::CString& capabilityId, const CORE::CString& command, const CORE::CDataNode& params, const CORE::CString& subject, UInt32 timeoutInMs = 0 )
{
    CICapabilityPtr capability = FindCapability( capabilityId );
    if ( capability.IsNULL() )
    {
        // a handle that failed, so that a test goes on to its next assertion
        CDeviceCommand missing;
        missing.capabilityId = capabilityId;
        missing.command = command;
        return CCapabilityCommandSupport::CreateFailed( missing, "no capability " + capabilityId );
    }
    return capability->Execute( command, params, CDeviceCaller( subject, true ), timeoutInMs );
}

const char* Streamer = "ha:entity:linkplay:wiim-0001";
const char* CeilingLight = "ha:entity:hue:hue-0001";
const char* CoffeeSwitch = "ha:entity:tplink:plug-0001";
const char* CoffeePower = "ha:entity:tplink:plug-0001-power";
const char* CoffeeSignal = "ha:entity:tplink:plug-0001-rssi";
const char* FrontDoor = "ha:entity:zha:door-0001";
const char* Zone1 = "ha:entity_id:media_player.zone_1";
const char* Zone2 = "ha:entity_id:media_player.zone_2";
const char* Outside = "ha:entity_id:sensor.outside_temperature";

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformHomeAssistantBackendTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefDEVICECONTROL.HomeAssistant" );

    bool havePlugins = false;
    CFakeHomeAssistant fake;
    CRecordingListener listener;
    CDeviceControlGlobal* global = CDeviceControlGlobal::Instance();
    CDeviceRegistry& registry = global->GetDeviceRegistry();
    registry.AddListener( &listener );

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: the plugin registers the backend type; the backend signs in and mirrors the home" )
        try
        {
            havePlugins = DcTestEnsurePlugins();
            ASSERT_TRUE( havePlugins );
            fake.SeedHome();
            ASSERT_TRUE( fake.Start() );

            CORE::CString error;
            ASSERT_TRUE( DcTestAddHomeAssistantBackend( fake, "ha", CFakeHomeAssistant::Token, error ) );
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == BackendStatus( "ha" ), 5000 );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == BackendStatus( "ha" ) );
            ASSERT_TRUE( 1 == fake.GetSignedInCount() );
            if ( DEVICE_BACKEND_CONNECTED != BackendStatus( "ha" ) || !HasDevice( "ha:dev-streamer" ) || !HasDevice( "ha:dev-plug" ) )
                throw std::exception();

            // a device of the device registry, with its place from area and floor
            CIDevicePtr streamer = registry.GetDevice( "ha:dev-streamer" );
            ASSERT_FALSE( streamer.IsNULL() );
            CDeviceInfo info = streamer->GetInfo();
            ASSERT_TRUE( "Living room streamer" == info.name );
            ASSERT_TRUE( "Linkplay" == info.manufacturer );
            ASSERT_TRUE( 2 == info.location.path.size() && "Ground floor" == info.location.path[ 0 ] && "Living room" == info.location.path[ 1 ] );
            ASSERT_TRUE( "ha" == info.backendName );
            CICapabilityPtr player = streamer->GetCapabilityOfType( CCapabilityTypeNames::MediaPlayer );
            if ( player.IsNULL() )
                throw std::exception();
            ASSERT_TRUE( Streamer == player->GetCapabilityId() );
            ASSERT_TRUE( "media_player.living_room_streamer" == player->GetBackendCapabilityId() );
            ASSERT_TRUE( player->GetAvailability().IsAvailable() );
            CMediaPlayerState state = PlayerState( Streamer );
            ASSERT_TRUE( MEDIAPLAYER_STATE_PAUSED == state.state );
            ASSERT_TRUE( state.hasVolume && fabs( state.volume - 0.25f ) < 0.001f );
            ASSERT_TRUE( 3 == state.sources.size() );
            ASSERT_TRUE( state.supportedCommands.find( CMediaPlayerState::CommandVolumeSet ) != state.supportedCommands.end() );

            // one device, three entities; the diagnostic one is marked so
            CIDevicePtr plug = registry.GetDevice( "ha:dev-plug" );
            ASSERT_FALSE( plug.IsNULL() );
            TCapabilityVector capabilities;
            plug->GetCapabilities( capabilities );
            ASSERT_TRUE( 3 == capabilities.size() );
            ASSERT_TRUE( HasCapability( CoffeeSwitch ) && "Coffee machine" == FindCapability( CoffeeSwitch )->GetName() );
            ASSERT_TRUE( HasCapability( CoffeeSignal ) && DEVICE_CATEGORY_DIAGNOSTIC == FindCapability( CoffeeSignal )->GetCategory() );
            const CISensor* power = dynamic_cast< const CISensor* >( FindCapability( CoffeePower ).GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != power && power->GetSensorState().isNumeric && fabs( power->GetSensorState().numericValue - 1.5 ) < 0.001 );
            ASSERT_TRUE( GUCEF_NULL != power && "W" == power->GetSensorState().unit );

            // disabled devices and ignored domains stay out
            ASSERT_FALSE( HasDevice( "ha:dev-old" ) );
            ASSERT_FALSE( HasCapability( "ha:entity:automation:auto-0001" ) );

            // the zones of the amplifier, configured in YAML: no registry entry, no device; each is a device of its own
            ASSERT_TRUE( HasDevice( Zone1 ) );
            ASSERT_TRUE( HasDevice( Zone2 ) );
            ASSERT_TRUE( "Living Room Zone" == DeviceName( Zone1 ) );
            CMediaPlayerState zone = PlayerState( Zone1 );
            ASSERT_TRUE( MEDIAPLAYER_STATE_ON == zone.state );
            ASSERT_TRUE( "Streamer" == zone.source );
            ASSERT_TRUE( zone.supportedCommands.find( CMediaPlayerState::CommandSelectSource ) != zone.supportedCommands.end() );
            ASSERT_TRUE( zone.supportedCommands.find( CMediaPlayerState::CommandPlay ) == zone.supportedCommands.end() );
            ASSERT_TRUE( IsAvailable( Zone1 ) );
            ASSERT_TRUE( MEDIAPLAYER_STATE_OFF == PlayerState( Zone2 ).state );

            const CISensor* outside = dynamic_cast< const CISensor* >( FindCapability( Outside ).GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != outside && fabs( outside->GetSensorState().numericValue - 11.5 ) < 0.001 );
            const CIBinarySensor* door = dynamic_cast< const CIBinarySensor* >( FindCapability( FrontDoor ).GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != door && door->GetBinarySensorState().hasValue && !door->GetBinarySensorState().isOn );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( !havePlugins || DEVICE_BACKEND_CONNECTED != BackendStatus( "ha" ) )
    {
        registry.RemoveListener( &listener );
        global->RemoveBackend( "ha" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: a command is a service call, confirmed by the state it makes and attributed to its caller" )
        try
        {
            listener.Clear();
            CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "volume_level", 0.6f );
            CDeviceCommandHandlePtr volume = Command( Streamer, "volume_set", params, "test:alice" );
            ASSERT_FALSE( volume.IsNULL() );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == volume->Wait( 5000 ) );
            ASSERT_TRUE( "state" == volume->GetConfirmedBy() );
            ASSERT_TRUE( fabs( PlayerState( Streamer ).volume - 0.6f ) < 0.001f );

            CORE::CString domain, service, entityId, contextId;
            CORE::CDataNode serviceData;
            ASSERT_TRUE( fake.GetLastServiceCall( domain, service, entityId, serviceData, contextId ) );
            ASSERT_TRUE( "media_player" == domain && "volume_set" == service && "media_player.living_room_streamer" == entityId );
            ASSERT_TRUE( fabs( serviceData.GetAttributeValue( "volume_level" ).AsFloat64( 0.0 ) - 0.6 ) < 0.001 );
            ASSERT_TRUE( contextId == volume->GetBackendContextId() );

            CDeviceStateChange change;
            DC_WAIT_UNTIL( listener.LastChange( Streamer, change ), 2000 );
            ASSERT_TRUE( listener.LastChange( Streamer, change ) );
            ASSERT_TRUE( "test:alice" == change.cause.subject );
            ASSERT_TRUE( volume->GetCommand().commandId == change.cause.commandId );
            ASSERT_TRUE( contextId == change.cause.backendContextId );
            ASSERT_TRUE( CFakeHomeAssistant::UserId == change.cause.backendUserId );

            // the zones of the amplifier take commands like any media player
            params.Clear();
            params.SetNodeType( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "source", "Tuner" );
            CDeviceCommandHandlePtr source = Command( Zone1, "select_source", params, "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == source->Wait( 5000 ) );
            ASSERT_TRUE( "Tuner" == PlayerState( Zone1 ).source );
            ASSERT_TRUE( fake.GetLastServiceCall( domain, service, entityId, serviceData, contextId ) );
            ASSERT_TRUE( "media_player.zone_1" == entityId );

            params.Clear();
            params.SetNodeType( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "is_volume_muted", true );
            CDeviceCommandHandlePtr mute = Command( Zone1, "volume_mute", params, "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == mute->Wait( 5000 ) );
            ASSERT_TRUE( PlayerState( Zone1 ).isMuted );
            ASSERT_TRUE( fake.GetLastServiceCall( domain, service, entityId, serviceData, contextId ) );
            ASSERT_TRUE( serviceData.GetAttributeValue( "is_volume_muted" ).IsBoolean() && serviceData.GetAttributeValue( "is_volume_muted" ).AsBool() );

            params.Clear();
            params.SetNodeType( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "brightness_pct", (UInt32) 40 );
            CDeviceCommandHandlePtr light = Command( CeilingLight, "turn_on", params, "test:alice" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == light->Wait( 5000 ) );
            ASSERT_TRUE( "on" == fake.GetStateText( "light.kitchen_ceiling" ) );
            const CILight* ceiling = dynamic_cast< const CILight* >( FindCapability( CeilingLight ).GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != ceiling && ceiling->GetLightState().isOn && 102 == ceiling->GetLightState().brightness );

            CORE::CDataNode none( GUCEF_DATATYPE_OBJECT );
            CDeviceCommandHandlePtr toggle = Command( CoffeeSwitch, "toggle", none, "test:alice" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == toggle->Wait( 5000 ) );
            ASSERT_TRUE( "on" == fake.GetStateText( "switch.coffee_machine" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: a refused call fails with the reason, a call without effect times out, bad parameters never leave" )
        try
        {
            CORE::CDataNode none( GUCEF_DATATYPE_OBJECT );
            fake.SetFailing( "switch.coffee_machine", true );
            CDeviceCommandHandlePtr refused = Command( CoffeeSwitch, "turn_off", none, "test:alice" );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == refused->Wait( 5000 ) );
            ASSERT_TRUE( refused->GetError().HasSubstr( "did not answer" ) >= 0 );
            fake.SetFailing( "switch.coffee_machine", false );

            fake.SetSilent( "light.kitchen_ceiling", true );
            CDeviceCommandHandlePtr silent = Command( CeilingLight, "turn_off", none, "test:alice", 400 );
            ASSERT_TRUE( DEVICE_COMMAND_TIMED_OUT == silent->Wait( 5000 ) );
            ASSERT_TRUE( silent->IsAccepted() );
            fake.SetSilent( "light.kitchen_ceiling", false );

            UInt32 calls = fake.GetServiceCallCount();
            CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "volume_level", 3.0f );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == Command( Streamer, "volume_set", params, "test:alice" )->GetStatus() );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == Command( Zone1, "media_play", none, "test:alice" )->GetStatus() );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == Command( Outside, "turn_on", none, "test:alice" )->GetStatus() );
            ASSERT_TRUE( calls == fake.GetServiceCallCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: a change made outside comes in with no caller" )
        try
        {
            listener.Clear();
            CORE::CDataNode attributes( GUCEF_DATATYPE_OBJECT );
            attributes.SetAttribute( "friendly_name", "Front door" );
            attributes.SetAttribute( "device_class", "door" );
            fake.SetState( "binary_sensor.front_door", "on", attributes );
            CDeviceStateChange change;
            DC_WAIT_UNTIL( listener.LastChange( FrontDoor, change ), 3000 );
            ASSERT_TRUE( listener.LastChange( FrontDoor, change ) );
            ASSERT_TRUE( change.cause.subject.IsNULLOrEmpty() );
            ASSERT_FALSE( change.cause.backendContextId.IsNULLOrEmpty() );
            const CIBinarySensor* door = dynamic_cast< const CIBinarySensor* >( FindCapability( FrontDoor ).GetPointerAlways() );
            ASSERT_TRUE( GUCEF_NULL != door && door->GetBinarySensorState().isOn );

            fake.SetState( "binary_sensor.front_door", "unavailable", attributes );
            DC_WAIT_UNTIL( !IsAvailable( FrontDoor ), 3000 );
            ASSERT_FALSE( IsAvailable( FrontDoor ) );
            fake.SetState( "binary_sensor.front_door", "off", attributes );
            DC_WAIT_UNTIL( IsAvailable( FrontDoor ), 3000 );
            ASSERT_TRUE( IsAvailable( FrontDoor ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: the registry follows renames, new and removed entities; an entity with a unique id keeps its id" )
        try
        {
            // a rename of the entity id: the capability keeps its id and commands go to the new entity id
            fake.RenameEntity( "media_player.living_room_streamer", "media_player.lounge" );
            DC_WAIT_UNTIL( "media_player.lounge" == BackendIdOf( Streamer ), 3000 );
            ASSERT_TRUE( "media_player.lounge" == BackendIdOf( Streamer ) );
            ASSERT_FALSE( HasDevice( "ha:entity_id:media_player.lounge" ) );
            ASSERT_TRUE( IsAvailable( Streamer ) );
            CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "volume_level", 0.3f );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == Command( Streamer, "volume_set", params, "test:alice" )->Wait( 5000 ) );
            CORE::CString domain, service, entityId, contextId;
            CORE::CDataNode serviceData;
            fake.GetLastServiceCall( domain, service, entityId, serviceData, contextId );
            ASSERT_TRUE( "media_player.lounge" == entityId );

            // an entity without unique id (YAML) is known by its entity id: another entity id is another device
            fake.RenameEntity( "media_player.zone_2", "media_player.zone_2_kitchen" );
            DC_WAIT_UNTIL( !HasDevice( Zone2 ) && HasDevice( "ha:entity_id:media_player.zone_2_kitchen" ), 3000 );
            ASSERT_FALSE( HasDevice( Zone2 ) );
            ASSERT_TRUE( HasDevice( "ha:entity_id:media_player.zone_2_kitchen" ) );

            // a new device with an entity
            fake.AddDevice( "dev-lamp", "Reading lamp", "IKEA", "TRADFRI", "living_room" );
            fake.AddRegistryEntity( "light.reading_lamp", "lamp-0001", "tradfri", "dev-lamp" );
            CORE::CDataNode attributes( GUCEF_DATATYPE_OBJECT );
            attributes.SetAttribute( "friendly_name", "Reading lamp" );
            fake.SetState( "light.reading_lamp", "off", attributes );
            DC_WAIT_UNTIL( HasCapability( "ha:entity:tradfri:lamp-0001" ), 3000 );
            ASSERT_TRUE( HasDevice( "ha:dev-lamp" ) );
            ASSERT_TRUE( "Reading lamp" == DeviceName( "ha:dev-lamp" ) );

            // an entity that goes takes its device along when it was the last one
            fake.RemoveEntity( "binary_sensor.front_door" );
            DC_WAIT_UNTIL( !HasDevice( "ha:dev-door" ), 3000 );
            ASSERT_FALSE( HasDevice( "ha:dev-door" ) );
            ASSERT_FALSE( HasCapability( FrontDoor ) );

            fake.RenameDevice( "dev-plug", "Espresso plug" );
            DC_WAIT_UNTIL( "Espresso plug" == DeviceName( "ha:dev-plug" ), 3000 );
            ASSERT_TRUE( "Espresso plug" == DeviceName( "ha:dev-plug" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: a lost connection makes the devices unavailable until the backend is back" )
        try
        {
            listener.Clear();
            UInt32 signedIn = fake.GetSignedInCount();
            fake.DropConnections();
            DC_WAIT_UNTIL( listener.SawUnavailable( Streamer ), 3000 );
            ASSERT_TRUE( listener.SawUnavailable( Streamer ) );
            DC_WAIT_UNTIL( fake.GetSignedInCount() > signedIn && DEVICE_BACKEND_CONNECTED == BackendStatus( "ha" ) && IsAvailable( Streamer ), 5000 );
            ASSERT_TRUE( fake.GetSignedInCount() > signedIn );
            ASSERT_TRUE( IsAvailable( Streamer ) );
            ASSERT_TRUE( IsAvailable( Zone1 ) );

            // a server that stops answering pings is left and connected to again
            signedIn = fake.GetSignedInCount();
            fake.SetAnswerPings( false );
            DC_WAIT_UNTIL( fake.GetSignedInCount() > signedIn, 5000 );
            fake.SetAnswerPings( true );
            ASSERT_TRUE( fake.GetPingCount() > 0 );
            ASSERT_TRUE( fake.GetSignedInCount() > signedIn );
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == BackendStatus( "ha" ) && IsAvailable( Streamer ), 5000 );
            ASSERT_TRUE( IsAvailable( Streamer ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: a refused token fails the backend; a server without floors gives places of one level" )
        try
        {
            CORE::CString error;
            UInt32 failures = fake.GetAuthFailureCount();
            ASSERT_TRUE( DcTestAddHomeAssistantBackend( fake, "habad", "not-the-token", error ) );
            DC_WAIT_UNTIL( DEVICE_BACKEND_FAILED == BackendStatus( "habad" ), 5000 );
            ASSERT_TRUE( DEVICE_BACKEND_FAILED == BackendStatus( "habad" ) );
            ASSERT_TRUE( fake.GetAuthFailureCount() > failures );
            ASSERT_FALSE( HasDevice( "habad:dev-plug" ) );
            ASSERT_TRUE( global->RemoveBackend( "habad" ) );

            fake.SetFloorsSupported( false );
            ASSERT_TRUE( DcTestAddHomeAssistantBackend( fake, "hb", CFakeHomeAssistant::Token, error ) );
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == BackendStatus( "hb" ) && HasDevice( "hb:dev-plug" ), 5000 );
            CIDevicePtr plug = registry.GetDevice( "hb:dev-plug" );
            ASSERT_FALSE( plug.IsNULL() );
            ASSERT_TRUE( !plug.IsNULL() && 1 == plug->GetInfo().location.path.size() && "Kitchen" == plug->GetInfo().location.path[ 0 ] );
            ASSERT_TRUE( global->RemoveBackend( "hb" ) );
            ASSERT_FALSE( HasDevice( "hb:dev-plug" ) );
            fake.SetFloorsSupported( true );

            CDeviceBackendSettings settings;
            settings.backendType = "homeassistant";
            settings.name = "hanotoken";
            settings.settingsVersion = 1;
            settings.settings.SetAttribute( "url", fake.GetUrl() );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_FALSE( error.IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "HomeAssistant: removing the backend takes its devices out of the registry" )
        try
        {
            ASSERT_TRUE( global->RemoveBackend( "ha" ) );
            ASSERT_FALSE( HasDevice( "ha:dev-plug" ) );
            ASSERT_FALSE( HasDevice( Zone1 ) );
            TDeviceVector devices;
            registry.GetDevices( devices );
            ASSERT_TRUE( devices.empty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    registry.RemoveListener( &listener );
    fake.Stop();
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

void
PerformHomeAssistantLiveTests( const CORE::CString& url, const CORE::CString& tokenFile, bool sendCommands )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefDEVICECONTROL.HomeAssistantLive" );

    CDeviceControlGlobal* global = CDeviceControlGlobal::Instance();
    CDeviceRegistry& registry = global->GetDeviceRegistry();

    GUCEF_TESTFW_TESTCASE( "HomeAssistant live: the backend signs in and mirrors the home" )
        try
        {
            ASSERT_TRUE( DcTestEnsurePlugins() );
            CDeviceBackendSettings settings;
            settings.backendType = "homeassistant";
            settings.name = "live";
            settings.settingsVersion = 1;
            settings.settings.SetAttribute( "url", url );
            settings.settings.SetAttribute( "tokenFile", tokenFile );
            CORE::CString error;
            ASSERT_TRUE( global->AddBackend( settings, error ) );
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == BackendStatus( "live" ), 20000 );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == BackendStatus( "live" ) );
            CIDeviceBackendPtr backend = global->GetBackend( "live" );
            if ( !backend.IsNULL() )
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LIVE: backend " + CORE::CString( DeviceBackendStatusToString( backend->GetStatus() ) ) + " " + backend->GetStatusDetail() );

            TDeviceVector devices;
            registry.GetDevices( devices );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LIVE: devices " + CORE::ToString( (UInt32) devices.size() ) );
            for ( size_t i=0; i<devices.size(); ++i )
            {
                CDeviceInfo info = devices[ i ]->GetInfo();
                CORE::CString place;
                for ( size_t p=0; p<info.location.path.size(); ++p )
                    place += "/" + info.location.path[ p ];
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LIVE: device \"" + info.name + "\" id=" + info.deviceId + " maker=" + info.manufacturer + " place=" + place );
                TCapabilityVector capabilities;
                devices[ i ]->GetCapabilities( capabilities );
                for ( size_t c=0; c<capabilities.size(); ++c )
                {
                    CORE::CString state;
                    CORE::CDataNode attributes;
                    capabilities[ c ]->GetRawState( state, attributes );
                    CORE::CString::StringVector commands;
                    capabilities[ c ]->GetCommandNames( commands );
                    CORE::CString names;
                    for ( size_t n=0; n<commands.size(); ++n )
                        names += commands[ n ] + " ";
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LIVE:   " + capabilities[ c ]->GetType() + " " + capabilities[ c ]->GetBackendCapabilityId() + " state=" + state + " commands=" + names );
                }
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( sendCommands )
    {
        // switches real devices: only for an installation that exists to be tested
        GUCEF_TESTFW_TESTCASE( "HomeAssistant live: commands to lights, switches and media players are confirmed" )
            try
            {
                TDeviceVector devices;
                registry.GetDevices( devices );
                UInt32 sent = 0;
                for ( size_t i=0; i<devices.size(); ++i )
                {
                    TCapabilityVector capabilities;
                    devices[ i ]->GetCapabilities( capabilities );
                    for ( size_t c=0; c<capabilities.size(); ++c )
                    {
                        if ( !capabilities[ c ]->GetAvailability().IsAvailable() )
                            continue;
                        const CORE::CString type = capabilities[ c ]->GetType();
                        CORE::CString::StringVector commands;
                        CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
                        if ( CCapabilityTypeNames::Light == type || CCapabilityTypeNames::Switch == type )
                        {
                            commands.push_back( "turn_off" );
                            commands.push_back( "turn_on" );
                        }
                        else if ( CCapabilityTypeNames::MediaPlayer == type )
                        {
                            const CIMediaPlayer* player = dynamic_cast< const CIMediaPlayer* >( capabilities[ c ].GetPointerAlways() );
                            if ( GUCEF_NULL == player )
                                continue;
                            const CMediaPlayerState state = player->GetMediaPlayerState();
                            if ( state.state == MEDIAPLAYER_STATE_OFF || state.supportedCommands.find( CMediaPlayerState::CommandVolumeSet ) == state.supportedCommands.end() )
                                continue;
                            commands.push_back( CMediaPlayerState::CommandVolumeSet );
                            params.SetAttribute( "volume_level", 0.33f );
                        }
                        for ( size_t n=0; n<commands.size(); ++n )
                        {
                            CDeviceCommandHandlePtr handle = capabilities[ c ]->Execute( commands[ n ], params, CDeviceCaller( "test:live", true ), 10000 );
                            const EDeviceCommandStatus status = handle->Wait( 12000 );
                            ++sent;
                            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LIVE: " + commands[ n ] + " " + capabilities[ c ]->GetBackendCapabilityId() + " -> " +
                                       DeviceCommandStatusToString( status ) + " by=" + handle->GetConfirmedBy() + " context=" + handle->GetBackendContextId() + " " + handle->GetError() );
                            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == status );
                        }
                    }
                }
                ASSERT_TRUE( sent > 0 );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    global->RemoveBackend( "live" );
}

/*-------------------------------------------------------------------------*/
