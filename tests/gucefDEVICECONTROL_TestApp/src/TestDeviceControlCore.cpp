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

#include <vector>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_CDSTORECODECREGISTRY_H
#include "CDStoreCodecRegistry.h"
#define GUCEF_CORE_CDSTORECODECREGISTRY_H
#endif /* GUCEF_CORE_CDSTORECODECREGISTRY_H ? */

#ifndef GUCEF_CORE_CTFACTORY_H
#include "CTFactory.h"
#define GUCEF_CORE_CTFACTORY_H
#endif /* GUCEF_CORE_CTFACTORY_H ? */

#ifndef GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#include "gucefDEVICECONTROL_CStateCapabilities.h"
#define GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H
#endif /* GUCEF_DEVICECONTROL_CSTATECAPABILITIES_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICE_H
#include "gucefDEVICECONTROL_CDevice.h"
#define GUCEF_DEVICECONTROL_CDEVICE_H
#endif /* GUCEF_DEVICECONTROL_CDEVICE_H ? */

#ifndef GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#include "gucefDEVICECONTROL_CConfigurableDeviceAccessPolicy.h"
#define GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#endif /* GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#include "gucefDEVICECONTROL_CDeviceBackendBase.h"
#define GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEBACKENDBASE_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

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

UInt64
DcTestNowInMs( void )
{
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

bool
DcTestLoadPlugin( const CORE::CString& name )
{
    #ifdef GUCEF_DEBUG_MODE
    const CORE::CString first = "$MODULEDIR$/" + name + "_d";
    const CORE::CString second = "$MODULEDIR$/" + name;
    #else
    const CORE::CString first = "$MODULEDIR$/" + name;
    const CORE::CString second = "$MODULEDIR$/" + name + "_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return pluginControl.AddPluginFromDir( first, "gucefDEVICECONTROL_TestApp", true ) ||
           pluginControl.AddPluginFromDir( second, "gucefDEVICECONTROL_TestApp", true );
}

/*-------------------------------------------------------------------------*/

bool
DcTestEnsurePlugins( void )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) )
        DcTestLoadPlugin( "dstorepluginJSONPARSER" );
    DcTestLoadPlugin( "codecspluginSTBRUMMEHASH" );
    if ( !CDeviceControlGlobal::Instance()->GetBackendFactory().IsConstructible( "homeassistant" ) )
        DcTestLoadPlugin( "devicecontrolpluginHOMEASSISTANT" );
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) &&
           CDeviceControlGlobal::Instance()->GetBackendFactory().IsConstructible( "homeassistant" );
}

/*-------------------------------------------------------------------------*/

namespace {

/** Takes the commands of a capability and keeps them for the test */
class CRecordingSink : public CIDeviceCommandSink
{
    public:

    std::vector< CDeviceCommandHandlePtr > commands;

    virtual void SubmitCommand( const CDeviceCommandHandlePtr& command ) GUCEF_VIRTUAL_OVERRIDE
    {
        commands.push_back( command );
    }
};

/*-------------------------------------------------------------------------*/

CCapabilityDescription
Describe( const CORE::CString& capabilityId, const CORE::CString& deviceId, const CORE::CString& type )
{
    CCapabilityDescription description;
    description.capabilityId = capabilityId;
    description.deviceId = deviceId;
    description.type = type;
    description.backendCapabilityId = capabilityId;
    description.name = capabilityId;
    return description;
}

/*-------------------------------------------------------------------------*/

CIDevicePtr
MakeDevice( const CORE::CString& deviceId, const CORE::CString& floor, const CORE::CString& room, const CORE::CString& type )
{
    CDeviceInfo info;
    info.deviceId = deviceId;
    info.name = deviceId;
    info.location.path.push_back( floor );
    info.location.path.push_back( room );
    CDevice* device = GUCEF_NEW CDevice( info );
    CICapabilityPtr capability;
    if ( CCapabilityTypeNames::Light == type )
        capability = CICapabilityPtr( GUCEF_NEW CLightCapability( Describe( deviceId + ":c", deviceId, type ) ) );
    else
        capability = CICapabilityPtr( GUCEF_NEW CMediaPlayerCapability( Describe( deviceId + ":c", deviceId, type ) ) );
    device->SetCapability( capability );
    return CIDevicePtr( device );
}

/*-------------------------------------------------------------------------*/

/** A backend whose thread can be made to hang, for the watchdog */
volatile bool g_stallBackend = false;

class CStallingBackend : public CDeviceBackendBase
{
    public:

    virtual CORE::CString GetType( void ) const GUCEF_VIRTUAL_OVERRIDE { return "test-stalling"; }

    virtual ~CStallingBackend() { Stop(); }

    protected:

    virtual bool OnConfigure( const CDeviceBackendSettings& settings, CORE::CString& error ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnBackendThreadStart( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        CDeviceInfo info;
        info.deviceId = MakeDeviceId( "plug" );
        info.name = "Stall plug";
        info.backendName = GetName();
        CDevicePtr device( GUCEF_NEW CDevice( info ) );
        m_switch = CICapabilityPtr( GUCEF_NEW CSwitchCapability( Describe( MakeDeviceId( "plug-switch" ), info.deviceId, CCapabilityTypeNames::Switch ) ) );
        device->SetCapability( m_switch );
        RegisterDevice( device );
        SetCapabilityAvailability( m_switch, CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );
        SetStatus( DEVICE_BACKEND_CONNECTED, CORE::CString::Empty );
        return true;
    }

    virtual void OnBackendThreadStop( void ) GUCEF_VIRTUAL_OVERRIDE { m_switch.Unlink(); }

    virtual void OnCommand( const CDeviceCommandHandlePtr& command ) GUCEF_VIRTUAL_OVERRIDE
    {
        CDeviceCommandHandlePtr handle( command );
        handle->Confirm( "backend" );
    }

    virtual void OnHousekeeping( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        while ( g_stallBackend )
            MT::PrecisionDelay( 5 );
    }

    virtual void OnRecoveredFromStall( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        SetCapabilityAvailability( m_switch, CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );
    }

    private:

    CICapabilityPtr m_switch;
};

typedef CORE::CTFactory< CIDeviceBackend, CStallingBackend, MT::CMutex > TStallingBackendFactory;

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDeviceControlCoreTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefDEVICECONTROL.Core" );

    GUCEF_TESTFW_TESTCASE( "Commands: a handle ends once, and a pending command past its deadline reads as timed out" )
        try
        {
            CDeviceCommand command;
            command.commandId = CDeviceCommand::NewCommandId();
            command.command = "turn_on";
            command.timeoutInMs = 10000;
            CDeviceCommandHandlePtr handle( GUCEF_NEW CDeviceCommandHandle( command ) );
            ASSERT_TRUE( DEVICE_COMMAND_PENDING == handle->GetStatus() );
            ASSERT_FALSE( handle->IsDone() );
            handle->SetAccepted( "ctx-1" );
            ASSERT_TRUE( handle->IsAccepted() );
            ASSERT_TRUE( "ctx-1" == handle->GetBackendContextId() );
            ASSERT_TRUE( handle->Confirm( "state" ) );
            ASSERT_FALSE( handle->Fail( "too late" ) );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == handle->GetStatus() );
            ASSERT_TRUE( "state" == handle->GetConfirmedBy() );

            command.commandId = CDeviceCommand::NewCommandId();
            command.timeoutInMs = 30;
            CDeviceCommandHandlePtr late( GUCEF_NEW CDeviceCommandHandle( command ) );
            ASSERT_TRUE( DEVICE_COMMAND_TIMED_OUT == late->Wait( 2000 ) );
            ASSERT_FALSE( late->Confirm( "state" ) );
            ASSERT_TRUE( DEVICE_COMMAND_TIMED_OUT == late->GetStatus() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Capabilities: a media player checks commands against its state and confirms them when its state shows them" )
        try
        {
            CRecordingSink sink;
            CMediaPlayerCapability* player = GUCEF_NEW CMediaPlayerCapability( Describe( "test:player", "test:dev", CCapabilityTypeNames::MediaPlayer ) );
            CICapabilityPtr playerPtr( player );
            player->AttachSink( &sink );
            player->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );

            CMediaPlayerState state;
            state.state = MEDIAPLAYER_STATE_PAUSED;
            state.hasVolume = true;
            state.volume = 0.2f;
            state.sources.push_back( "Streamer" );
            state.sources.push_back( "Tuner" );
            state.source = "Streamer";
            state.supportedCommands.insert( CMediaPlayerState::CommandVolumeSet );
            state.supportedCommands.insert( CMediaPlayerState::CommandSelectSource );
            state.supportedCommands.insert( CMediaPlayerState::CommandPlay );
            CORE::CDataNode attributes( GUCEF_DATATYPE_OBJECT );
            CDeviceStateCause cause;
            player->UpdateState( state, "paused", attributes, CORE::CDateTime::NowUTCDateTime(), cause );

            CDeviceCaller alice( "test:alice", true );
            CDeviceCommandHandlePtr tooLoud = player->SetVolume( 1.5f, alice );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == tooLoud->GetStatus() );
            ASSERT_FALSE( tooLoud->GetError().IsNULLOrEmpty() );
            CDeviceCommandHandlePtr unknownSource = player->SelectSource( "Phono", alice );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == unknownSource->GetStatus() );
            CDeviceCommandHandlePtr unsupported = player->TurnOff( alice );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == unsupported->GetStatus() );
            ASSERT_FALSE( unsupported->GetError().IsNULLOrEmpty() );
            ASSERT_TRUE( sink.commands.empty() );

            CDeviceCommandHandlePtr volume = player->SetVolume( 0.5f, alice );
            ASSERT_TRUE( DEVICE_COMMAND_PENDING == volume->GetStatus() );
            ASSERT_TRUE( 1 == sink.commands.size() );
            ASSERT_TRUE( "volume_set" == sink.commands[ 0 ]->GetCommand().command );

            player->OnCommandAccepted( volume, "ctx-volume" );
            ASSERT_TRUE( DEVICE_COMMAND_PENDING == volume->GetStatus() );

            state.volume = 0.5f;
            CDeviceStateCause change;
            change.backendContextId = "ctx-volume";
            ASSERT_TRUE( player->UpdateState( state, "paused", attributes, CORE::CDateTime::NowUTCDateTime(), change ) );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == volume->GetStatus() );
            ASSERT_TRUE( "state" == volume->GetConfirmedBy() );
            ASSERT_TRUE( "test:alice" == change.subject );
            ASSERT_TRUE( volume->GetCommand().commandId == change.commandId );

            // the state confirms media_play; a change that no context links to a command has no subject
            CDeviceCommandHandlePtr play = player->Play( alice );
            ASSERT_TRUE( DEVICE_COMMAND_PENDING == play->GetStatus() );
            state.state = MEDIAPLAYER_STATE_PLAYING;
            CDeviceStateCause other;
            player->UpdateState( state, "playing", attributes, CORE::CDateTime::NowUTCDateTime(), other );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == play->GetStatus() );
            ASSERT_TRUE( other.subject.IsNULLOrEmpty() );

            player->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_UNAVAILABLE, "unplugged" ) );
            CDeviceCommandHandlePtr whileAway = player->SetVolume( 0.3f, alice );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == whileAway->GetStatus() );

            player->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );
            player->AttachSink( GUCEF_NULL );
            CDeviceCommandHandlePtr noSink = player->SetVolume( 0.3f, alice );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == noSink->GetStatus() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Capabilities: a light takes the parameters of turn_on within its range and refuses others" )
        try
        {
            CRecordingSink sink;
            CLightCapability* light = GUCEF_NEW CLightCapability( Describe( "test:light", "test:dev", CCapabilityTypeNames::Light ) );
            CICapabilityPtr lightPtr( light );
            light->AttachSink( &sink );
            light->SetAvailability( CDeviceAvailability( DEVICE_AVAILABILITY_AVAILABLE ) );

            CLightState state;
            state.isKnown = true;
            state.isOn = false;
            state.supportedColorModes.push_back( "color_temp" );
            state.minColorTempKelvin = 2200;
            state.maxColorTempKelvin = 6500;
            state.supportedCommands.insert( CLightState::CommandTurnOn );
            state.supportedCommands.insert( CLightState::CommandTurnOff );
            state.supportedCommands.insert( CLightState::CommandToggle );
            CORE::CDataNode attributes( GUCEF_DATATYPE_OBJECT );
            CDeviceStateCause cause;
            light->UpdateState( state, "off", attributes, CORE::CDateTime::NowUTCDateTime(), cause );

            CDeviceCaller bob( "test:bob", true );
            CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "color_temp_kelvin", (UInt32) 9000 );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == light->Execute( "turn_on", params, bob, 0 )->GetStatus() );

            params.Clear();
            params.SetNodeType( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "flash", "long" );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == light->Execute( "turn_on", params, bob, 0 )->GetStatus() );

            params.Clear();
            params.SetNodeType( GUCEF_DATATYPE_OBJECT );
            params.SetAttribute( "brightness_pct", (UInt32) 150 );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == light->Execute( "turn_on", params, bob, 0 )->GetStatus() );
            ASSERT_TRUE( sink.commands.empty() );

            CLightTurnOnSettings settings;
            settings.setBrightness = true;
            settings.brightnessPercent = 50;
            settings.setColorTemp = true;
            settings.colorTempKelvin = 3000;
            CDeviceCommandHandlePtr on = light->TurnOn( settings, bob );
            if ( DEVICE_COMMAND_PENDING != on->GetStatus() )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "turn_on with settings: " + on->GetError() );
            ASSERT_TRUE( DEVICE_COMMAND_PENDING == on->GetStatus() );
            ASSERT_TRUE( 1 == sink.commands.size() );
            if ( 1 == sink.commands.size() )
            {
                const CORE::CDataNode& sent = sink.commands[ 0 ]->GetCommand().params;
                ASSERT_TRUE( 50 == sent.GetAttributeValue( "brightness_pct" ).AsUInt32( 0 ) );
                ASSERT_TRUE( 3000 == sent.GetAttributeValue( "color_temp_kelvin" ).AsUInt32( 0 ) );
            }

            state.isOn = true;
            state.hasBrightness = true;
            state.brightness = 128;
            state.hasColorTemp = true;
            state.colorTempKelvin = 3000;
            CDeviceStateCause change;
            light->UpdateState( state, "on", attributes, CORE::CDateTime::NowUTCDateTime(), change );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == on->GetStatus() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Access: the first rule that applies decides; nothing applies hides and denies; unauthenticated only matches its rules" )
        try
        {
            CORE::CDataNode config( "DeviceAccessPolicy", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* rule = config.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "roles", "adult" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "allow" );
            rule = config.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "roles", "child" );
            rule->SetAttribute( "locations", "Kids room" );
            rule->SetAttribute( "capabilityTypes", "light,media_player" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "allow" );
            rule = config.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "roles", "child" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "deny" );
            rule = config.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "sharedDevice", "true" );
            rule->SetAttribute( "capabilityTypes", "light" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "allow" );
            rule = config.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "devices", "test:lobby" );
            rule->SetAttribute( "allowUnauthenticated", true );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "deny" );

            CConfigurableDeviceAccessPolicy policy;
            ASSERT_TRUE( policy.LoadConfig( config ) );
            ASSERT_TRUE( 5 == policy.GetRules().size() );

            CIDevicePtr kidsLight = MakeDevice( "test:kidslight", "First floor", "Kids room", CCapabilityTypeNames::Light );
            CIDevicePtr livingPlayer = MakeDevice( "test:living", "Ground floor", "Living room", CCapabilityTypeNames::MediaPlayer );
            CIDevicePtr lobbyLight = MakeDevice( "test:lobby", "Ground floor", "Lobby", CCapabilityTypeNames::Light );
            CICapabilityPtr kidsCap = kidsLight->GetCapabilityOfType( CCapabilityTypeNames::Light );
            CICapabilityPtr livingCap = livingPlayer->GetCapabilityOfType( CCapabilityTypeNames::MediaPlayer );
            CICapabilityPtr lobbyCap = lobbyLight->GetCapabilityOfType( CCapabilityTypeNames::Light );

            CDeviceCaller adult( "test:parent", true );
            adult.roles.insert( "adult" );
            CDeviceCaller child( "test:kid", true );
            child.roles.insert( "child" );
            CDeviceCaller guest( "test:guest", true );
            CDeviceCaller panel( "test:panel", true );
            panel.isSharedDevice = true;
            CDeviceCaller stranger( "anonymous", false );
            stranger.roles.insert( "adult" );

            CORE::CString reason;
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW == policy.AuthorizeCommand( adult, *livingPlayer, *livingCap, "volume_set", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW == policy.AuthorizeCommand( child, *kidsLight, *kidsCap, "turn_on", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_DENY == policy.AuthorizeCommand( child, *livingPlayer, *livingCap, "volume_set", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW == policy.AuthorizeQuery( child, *livingPlayer, reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_HIDE == policy.AuthorizeQuery( guest, *livingPlayer, reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW != policy.AuthorizeCommand( guest, *livingPlayer, *livingCap, "turn_on", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW == policy.AuthorizeCommand( panel, *kidsLight, *kidsCap, "turn_on", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW != policy.AuthorizeCommand( panel, *livingPlayer, *livingCap, "turn_on", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_HIDE == policy.AuthorizeQuery( stranger, *livingPlayer, reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW == policy.AuthorizeQuery( stranger, *lobbyLight, reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_DENY == policy.AuthorizeCommand( stranger, *lobbyLight, *lobbyCap, "turn_on", reason ) );

            CORE::CDataNode bad( "DeviceAccessPolicy", GUCEF_DATATYPE_OBJECT );
            bad.AddChild( "Rule", GUCEF_DATATYPE_OBJECT )->SetAttribute( "query", "maybe" );
            CConfigurableDeviceAccessPolicy badPolicy;
            ASSERT_FALSE( badPolicy.LoadConfig( bad ) );

            // an invalid deny in front of an allow: without the deny the allow would apply, so no rule is used at all
            CORE::CDataNode badDeny( "DeviceAccessPolicy", GUCEF_DATATYPE_OBJECT );
            rule = badDeny.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "roles", "child" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "dney" );
            rule = badDeny.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "allow" );
            CConfigurableDeviceAccessPolicy badDenyPolicy;
            ASSERT_FALSE( badDenyPolicy.LoadConfig( badDeny ) );
            ASSERT_TRUE( badDenyPolicy.GetRules().empty() );
            ASSERT_TRUE( DEVICE_ACCESS_DENY == badDenyPolicy.AuthorizeCommand( child, *livingPlayer, *livingCap, "volume_set", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_DENY == badDenyPolicy.AuthorizeCommand( adult, *livingPlayer, *livingCap, "volume_set", reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_HIDE == badDenyPolicy.AuthorizeQuery( adult, *livingPlayer, reason ) );

            // a location matches a whole place name, case insensitive, never a part of one
            CORE::CDataNode byPlace( "DeviceAccessPolicy", GUCEF_DATATYPE_OBJECT );
            rule = byPlace.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "locations", "bed" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "allow" );
            CConfigurableDeviceAccessPolicy placePolicy;
            ASSERT_TRUE( placePolicy.LoadConfig( byPlace ) );
            CIDevicePtr flowerbedLight = MakeDevice( "test:flowerbed", "Garden", "Flowerbed", CCapabilityTypeNames::Light );
            CIDevicePtr bedLight = MakeDevice( "test:bed", "First floor", "Bed", CCapabilityTypeNames::Light );
            ASSERT_TRUE( DEVICE_ACCESS_HIDE == placePolicy.AuthorizeQuery( adult, *flowerbedLight, reason ) );
            ASSERT_TRUE( DEVICE_ACCESS_ALLOW == placePolicy.AuthorizeQuery( adult, *bedLight, reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Watchdog: a backend whose thread hangs is marked stalled with its devices unavailable, and recovers" )
        try
        {
            CDeviceControlGlobal* global = CDeviceControlGlobal::Instance();
            TStallingBackendFactory factory;
            global->GetBackendFactory().RegisterConcreteFactory( "test-stalling", &factory );
            global->GetWatchdog().SetStallTimeInMs( 400 );
            global->GetWatchdog().SetCheckIntervalInMs( 50 );

            CDeviceBackendSettings settings;
            settings.backendType = "test-stalling";
            settings.name = "stalltest";
            settings.settingsVersion = 1;
            CORE::CString error;
            ASSERT_TRUE( global->AddBackend( settings, error ) );
            CIDeviceBackendPtr backend = global->GetBackend( "stalltest" );
            ASSERT_FALSE( backend.IsNULL() );

            CDeviceRegistry& registry = global->GetDeviceRegistry();
            DC_WAIT_UNTIL( !registry.GetDevice( "stalltest:plug" ).IsNULL() && DEVICE_BACKEND_CONNECTED == backend->GetStatus(), 3000 );
            CIDevicePtr device = registry.GetDevice( "stalltest:plug" );
            ASSERT_FALSE( device.IsNULL() );
            if ( !device.IsNULL() )
            {
                CICapabilityPtr capability = device->GetCapabilityOfType( CCapabilityTypeNames::Switch );
                ASSERT_TRUE( capability->GetAvailability().IsAvailable() );

                CORE::CDataNode none( GUCEF_DATATYPE_OBJECT );
                CDeviceCommandHandlePtr before = capability->Execute( "turn_on", none, CDeviceCaller::System(), 0 );
                ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == before->Wait( 3000 ) );

                g_stallBackend = true;
                DC_WAIT_UNTIL( DEVICE_BACKEND_STALLED == backend->GetStatus(), 5000 );
                ASSERT_TRUE( DEVICE_BACKEND_STALLED == backend->GetStatus() );
                ASSERT_FALSE( capability->GetAvailability().IsAvailable() );
                CDeviceCommandHandlePtr during = capability->Execute( "turn_off", none, CDeviceCaller::System(), 0 );
                ASSERT_TRUE( DEVICE_COMMAND_FAILED == during->GetStatus() );

                g_stallBackend = false;
                DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == backend->GetStatus() && capability->GetAvailability().IsAvailable(), 5000 );
                ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == backend->GetStatus() );
                ASSERT_TRUE( capability->GetAvailability().IsAvailable() );
            }
            g_stallBackend = false;
            backend.Unlink();
            ASSERT_TRUE( global->RemoveBackend( "stalltest" ) );
            ASSERT_TRUE( registry.GetDevice( "stalltest:plug" ).IsNULL() );
            global->GetBackendFactory().UnregisterConcreteFactory( "test-stalling" );
            global->GetWatchdog().SetStallTimeInMs( CDeviceBackendWatchdog::DefaultStallTimeInMs );
            global->GetWatchdog().SetCheckIntervalInMs( 250 );
        }
        catch ( ... )
        {
            g_stallBackend = false;
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
