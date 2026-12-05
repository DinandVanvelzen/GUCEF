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

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEWIIM_H
#include "TestFakeWiim.h"
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEWIIM_H
#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEWIIM_H ? */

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

namespace {

const char* WiimDevice = "wiim:FF970016A6FE22C1660AB4D8";
const char* WiimPlayer = "wiim:FF970016A6FE22C1660AB4D8:media_player";

/*-------------------------------------------------------------------------*/

/** Keeps the state changes the registry tells its listeners */
class CChangeRecorder : public CIDeviceEventListener
{
    public:

    virtual void OnStateChanged( const CDeviceStateChange& change ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex lock( m_lock );
        m_changes.push_back( change );
    }

    /** Whether a change of the capability was caused by the subject */
    bool SawChangeBy( const CORE::CString& capabilityId, const CORE::CString& subject ) const
    {
        MT::CScopeMutex lock( m_lock );
        for ( size_t i=0; i<m_changes.size(); ++i )
            if ( m_changes[ i ].capabilityId == capabilityId && m_changes[ i ].cause.subject == subject )
                return true;
        return false;
    }

    void Clear( void )
    {
        MT::CScopeMutex lock( m_lock );
        m_changes.clear();
    }

    private:

    mutable MT::CMutex m_lock;
    std::vector< CDeviceStateChange > m_changes;
};

/*-------------------------------------------------------------------------*/

CICapabilityPtr
FindWiimCapability( const CORE::CString& capabilityId )
{
    CIDevicePtr device;
    CICapabilityPtr capability;
    CDeviceControlGlobal::Instance()->GetDeviceRegistry().FindCapability( capabilityId, device, capability );
    return capability;
}

/*-------------------------------------------------------------------------*/

CMediaPlayerState
WiimState( void )
{
    CICapabilityPtr capability = FindWiimCapability( WiimPlayer );
    const CIMediaPlayer* player = capability.IsNULL() ? GUCEF_NULL : dynamic_cast< const CIMediaPlayer* >( capability.GetPointerAlways() );
    return GUCEF_NULL != player ? player->GetMediaPlayerState() : CMediaPlayerState();
}

/*-------------------------------------------------------------------------*/

bool
WiimAvailable( void )
{
    CICapabilityPtr capability = FindWiimCapability( WiimPlayer );
    return !capability.IsNULL() && capability->GetAvailability().IsAvailable();
}

/*-------------------------------------------------------------------------*/

EDeviceBackendStatus
WiimBackendStatus( const CORE::CString& name )
{
    CIDeviceBackendPtr backend = CDeviceControlGlobal::Instance()->GetBackend( name );
    return backend.IsNULL() ? DEVICE_BACKEND_STOPPED : backend->GetStatus();
}

/*-------------------------------------------------------------------------*/

CDeviceCommandHandlePtr
WiimCommand( const CORE::CString& command, const CORE::CDataNode& params, const CORE::CString& subject )
{
    CICapabilityPtr capability = FindWiimCapability( WiimPlayer );
    if ( capability.IsNULL() )
    {
        CDeviceCommand missing;
        missing.capabilityId = WiimPlayer;
        missing.command = command;
        return CCapabilityCommandSupport::CreateFailed( missing, "no capability" );
    }
    return capability->Execute( command, params, CDeviceCaller( subject, true ), 5000 );
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
Params( const char* name, const CORE::CVariant& value )
{
    CORE::CDataNode params( GUCEF_DATATYPE_OBJECT );
    if ( GUCEF_NULL != name )
        params.SetAttribute( name, value );
    return params;
}

/*-------------------------------------------------------------------------*/

CDeviceBackendSettings
WiimSettings( const CORE::CString& name, const CORE::CString& hosts )
{
    CDeviceBackendSettings settings;
    settings.backendType = "wiim";
    settings.name = name;
    settings.settingsVersion = 1;
    settings.settings.SetAttribute( "hosts", hosts );
    settings.settings.SetAttribute( "scheme", "http" );
    settings.settings.SetAttribute( "pollIntervalMs", (UInt32) 100 );
    settings.settings.SetAttribute( "infoIntervalMs", (UInt32) 1000 );
    settings.settings.SetAttribute( "requestTimeoutMs", (UInt32) 1000 );
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
HasSource( const CMediaPlayerState& state, const CORE::CString& source )
{
    for ( size_t i=0; i<state.sources.size(); ++i )
        if ( state.sources[ i ] == source )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

/** A port on 127.0.0.1 where nothing listens: a server took it and gave it up */
CORE::CString
ClosedHost( void )
{
    CFakeWiim scratch;
    if ( !scratch.Start() )
        return "127.0.0.1:9";
    CORE::CString host = scratch.GetHost();
    scratch.Stop();
    return host;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformWiimBackendTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefDEVICECONTROL.Wiim" );

    CDeviceControlGlobal* global = CDeviceControlGlobal::Instance();
    CDeviceRegistry& registry = global->GetDeviceRegistry();
    CFakeWiim fake;
    CChangeRecorder recorder;
    registry.AddListener( &recorder );
    bool running = false;
    const CORE::CString closedHost = ClosedHost();

    GUCEF_TESTFW_TESTCASE( "Wiim: the plugin registers the backend type; settings that cannot work are refused" )
        try
        {
            if ( !global->GetBackendFactory().IsConstructible( "wiim" ) )
                DcTestLoadPlugin( "devicecontrolpluginWIIM" );
            ASSERT_TRUE( DcTestEnsurePlugins() );
            ASSERT_TRUE( global->GetBackendFactory().IsConstructible( "wiim" ) );

            CORE::CString error;
            CDeviceBackendSettings settings = WiimSettings( "wiimbad", "" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( 0 <= error.HasSubstr( "hosts" ) );

            // HTTPS with neither a certificate to verify against nor the choice not to verify
            settings = WiimSettings( "wiimbad", "192.0.2.10" );
            settings.settings.DelAttribute( "scheme" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( 0 <= error.HasSubstr( "self-signed" ) );

            // a name for the certificate needs addresses to connect to
            settings.settings.SetAttribute( "caBundlePath", "/nonexistent/wiim.pem" );
            settings.settings.SetAttribute( "tlsServerName", "wiim.example" );
            settings.settings.SetAttribute( "hosts", "wiim-kitchen.example" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );

            settings = WiimSettings( "wiimbad", "192.0.2.10, 192.0.2.10" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            settings = WiimSettings( "wiimbad", "192.0.2.10:notaport" );
            ASSERT_FALSE( global->AddBackend( settings, error ) );
            ASSERT_TRUE( global->GetBackend( "wiimbad" ).IsNULL() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wiim: a streamer that answers becomes one device with its name, inputs, presets and playback" )
        try
        {
            ASSERT_TRUE( fake.Start() );
            CORE::CString error;
            running = global->AddBackend( WiimSettings( "wiim", fake.GetHost() + "," + closedHost ), error );
            ASSERT_TRUE( running );
            DC_WAIT_UNTIL( WiimAvailable(), 5000 );
            ASSERT_TRUE( WiimAvailable() );
            if ( !WiimAvailable() )
                throw std::exception();

            CIDevicePtr device = registry.GetDevice( WiimDevice );
            ASSERT_FALSE( device.IsNULL() );
            CDeviceInfo info = device->GetInfo();
            ASSERT_TRUE( "Living Room WiiM" == info.name );
            ASSERT_TRUE( "WiiM" == info.manufacturer );
            ASSERT_TRUE( "WiiM_Pro_with_gc4a" == info.model );
            ASSERT_TRUE( "Linkplay.4.8.618780" == info.swVersion );
            ASSERT_TRUE( "wiim" == info.backendName );

            CMediaPlayerState state = WiimState();
            ASSERT_TRUE( MEDIAPLAYER_STATE_PAUSED == state.state );
            ASSERT_TRUE( state.hasVolume && fabs( state.volume - 0.39f ) < 0.001f );
            ASSERT_TRUE( state.hasMuted && !state.isMuted );
            ASSERT_TRUE( "Wi-Fi" == state.source );
            // the title from getMetaInfo, the album (which getMetaInfo does not know) decoded from the hex of the status
            ASSERT_TRUE( "Track 1" == state.mediaTitle );
            ASSERT_TRUE( "The Fakes" == state.mediaArtist );
            ASSERT_TRUE( "Test Album" == state.mediaAlbum );
            ASSERT_TRUE( 7 == state.sources.size() );
            ASSERT_TRUE( HasSource( state, "Wi-Fi" ) && HasSource( state, "Line In" ) && HasSource( state, "Bluetooth" ) && HasSource( state, "Optical" ) );
            ASSERT_FALSE( HasSource( state, "HDMI" ) );
            // presets: by name; numbered without one, or with the name of an input
            ASSERT_TRUE( HasSource( state, "Radio Paradise" ) && HasSource( state, "Preset 2" ) && HasSource( state, "Preset 3: Line In" ) );
            ASSERT_TRUE( state.supportedCommands.find( CMediaPlayerState::CommandSelectSource ) != state.supportedCommands.end() );
            ASSERT_TRUE( state.supportedCommands.find( CMediaPlayerState::CommandTurnOn ) == state.supportedCommands.end() );

            // the host that does not answer is no device; the backend serves the one that does and says which does not
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == WiimBackendStatus( "wiim" ) &&
                           0 <= global->GetBackend( "wiim" )->GetStatusDetail().HasSubstr( closedHost ), 5000 );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == WiimBackendStatus( "wiim" ) );
            ASSERT_TRUE( 0 <= global->GetBackend( "wiim" )->GetStatusDetail().HasSubstr( "1 of 2" ) );
            ASSERT_TRUE( 0 <= global->GetBackend( "wiim" )->GetStatusDetail().HasSubstr( closedHost ) );
            TDeviceVector devices;
            registry.GetDevices( devices );
            UInt32 wiimDevices = 0;
            for ( size_t i=0; i<devices.size(); ++i )
                if ( "wiim" == devices[ i ]->GetInfo().backendName )
                    ++wiimDevices;
            ASSERT_TRUE( 1 == wiimDevices );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( !running || !WiimAvailable() )
    {
        registry.RemoveListener( &recorder );
        global->RemoveBackend( "wiim" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "Wiim: commands go to the streamer and are confirmed by the state it shows next, with their caller" )
        try
        {
            recorder.Clear();
            CDeviceCommandHandlePtr volume = WiimCommand( "volume_set", Params( "volume_level", CORE::CVariant( 0.6 ) ), "test:alice" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == volume->Wait( 5000 ) );
            ASSERT_TRUE( "state" == volume->GetConfirmedBy() );
            ASSERT_TRUE( 60 == fake.GetVolume() );
            ASSERT_TRUE( fabs( WiimState().volume - 0.6f ) < 0.001f );
            DC_WAIT_UNTIL( recorder.SawChangeBy( WiimPlayer, "test:alice" ), 2000 );
            ASSERT_TRUE( recorder.SawChangeBy( WiimPlayer, "test:alice" ) );

            CDeviceCommandHandlePtr mute = WiimCommand( "volume_mute", Params( "is_volume_muted", true ), "test:alice" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == mute->Wait( 5000 ) );
            ASSERT_TRUE( fake.IsMuted() && WiimState().isMuted );

            CDeviceCommandHandlePtr play = WiimCommand( "media_play", Params( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == play->Wait( 5000 ) );
            ASSERT_TRUE( "play" == fake.GetStatus() && MEDIAPLAYER_STATE_PLAYING == WiimState().state );

            CDeviceCommandHandlePtr next = WiimCommand( "media_next_track", Params( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == next->Wait( 5000 ) );
            ASSERT_TRUE( 1 == fake.GetTrackSkips() );
            DC_WAIT_UNTIL( "Track 2" == WiimState().mediaTitle, 2000 );
            ASSERT_TRUE( "Track 2" == WiimState().mediaTitle );

            CDeviceCommandHandlePtr pause = WiimCommand( "media_pause", Params( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == pause->Wait( 5000 ) );
            ASSERT_TRUE( MEDIAPLAYER_STATE_PAUSED == WiimState().state );

            // an input: switchmode, shown by the mode of the device
            CDeviceCommandHandlePtr lineIn = WiimCommand( "select_source", Params( "source", "Line In" ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == lineIn->Wait( 5000 ) );
            ASSERT_TRUE( 40 == fake.GetMode() && "Line In" == WiimState().source );

            // a preset: played by its number, its name is the source while it plays
            CDeviceCommandHandlePtr preset = WiimCommand( "select_source", Params( "source", "Radio Paradise" ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == preset->Wait( 5000 ) );
            ASSERT_TRUE( 1 == fake.GetPresetPlayed() );
            ASSERT_TRUE( "Radio Paradise" == WiimState().source );
            CDeviceCommandHandlePtr numbered = WiimCommand( "select_source", Params( "source", "Preset 3: Line In" ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_CONFIRMED == numbered->Wait( 5000 ) );
            ASSERT_TRUE( 3 == fake.GetPresetPlayed() );

            // selecting an input on the device itself ends the preset
            fake.SetPlayback( "play", 43, 60 );
            DC_WAIT_UNTIL( "Optical" == WiimState().source, 3000 );
            ASSERT_TRUE( "Optical" == WiimState().source );

            // not a source of the device: refused before anything is sent
            CORE::CString logBefore = fake.GetCommandLog();
            CDeviceCommandHandlePtr unknown = WiimCommand( "select_source", Params( "source", "Turntable" ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == unknown->Wait( 1000 ) );
            ASSERT_TRUE( logBefore == fake.GetCommandLog() );
            CDeviceCommandHandlePtr off = WiimCommand( "turn_off", Params( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == off->Wait( 1000 ) );

            // the streamer refuses: the command fails with its answer
            fake.SetRefusing( true );
            CDeviceCommandHandlePtr refused = WiimCommand( "media_stop", Params( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == refused->Wait( 5000 ) );
            ASSERT_TRUE( 0 <= refused->GetError().HasSubstr( "Failed" ) );
            fake.SetRefusing( false );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wiim: a streamer that stops answering reads as unavailable, keeps its id and comes back" )
        try
        {
            fake.SetOffline( true );
            DC_WAIT_UNTIL( !WiimAvailable(), 3000 );
            ASSERT_FALSE( WiimAvailable() );
            ASSERT_FALSE( registry.GetDevice( WiimDevice ).IsNULL() );
            CDeviceCommandHandlePtr play = WiimCommand( "media_play", Params( GUCEF_NULL, CORE::CVariant() ), "test:bob" );
            ASSERT_TRUE( DEVICE_COMMAND_FAILED == play->Wait( 2000 ) );

            fake.SetName( "Den WiiM" );
            fake.SetOffline( false );
            DC_WAIT_UNTIL( WiimAvailable(), 3000 );
            ASSERT_TRUE( WiimAvailable() );
            // the name is read again with the information of the device
            DC_WAIT_UNTIL( "Den WiiM" == registry.GetDevice( WiimDevice )->GetInfo().name, 3000 );
            ASSERT_TRUE( "Den WiiM" == registry.GetDevice( WiimDevice )->GetInfo().name );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Wiim: a streamer also known to Home Assistant is one device when Home Assistant is told to leave it to this backend" )
        try
        {
            CFakeHomeAssistant home;
            home.SeedHome();
            ASSERT_TRUE( home.Start() );
            CORE::CString tokenFile = CORE::RelativePath( "$CURWORKDIR$" );
            CORE::AppendToPath( tokenFile, "gucefDEVICECONTROL_TestApp_haw_token.txt" );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( tokenFile, CORE::CString( CFakeHomeAssistant::Token ) + "\n" ) );
            CDeviceBackendSettings settings;
            settings.backendType = "homeassistant";
            settings.name = "haw";
            settings.settingsVersion = 1;
            settings.settings.SetAttribute( "url", home.GetUrl() );
            settings.settings.SetAttribute( "tokenFile", tokenFile );
            // the streamer of the fake is of the integration linkplay
            settings.settings.SetAttribute( "ignoreEntities", "linkplay, media_player.zone_2" );
            CORE::CString error;
            ASSERT_TRUE( global->AddBackend( settings, error ) );
            DC_WAIT_UNTIL( DEVICE_BACKEND_CONNECTED == WiimBackendStatus( "haw" ), 5000 );
            ASSERT_TRUE( DEVICE_BACKEND_CONNECTED == WiimBackendStatus( "haw" ) );
            ASSERT_TRUE( registry.GetDevice( "haw:dev-streamer" ).IsNULL() );
            ASSERT_TRUE( registry.GetDevice( "haw:entity_id:media_player.zone_2" ).IsNULL() );
            ASSERT_FALSE( registry.GetDevice( "haw:dev-plug" ).IsNULL() );
            ASSERT_FALSE( registry.GetDevice( "haw:entity_id:media_player.zone_1" ).IsNULL() );
            ASSERT_FALSE( registry.GetDevice( WiimDevice ).IsNULL() );
            global->RemoveBackend( "haw" );
            home.Stop();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    registry.RemoveListener( &recorder );
    global->RemoveBackend( "wiim" );
    fake.Stop();
}

/*-------------------------------------------------------------------------*/
