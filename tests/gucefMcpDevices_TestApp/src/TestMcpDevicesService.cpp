/*
 *  gucefMcpDevices_TestApp: tests of gucefMcpDevices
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

#include <exception>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_MT_CACTIVEOBJECT_H
#include "gucefMT_CActiveObject.h"
#define GUCEF_MT_CACTIVEOBJECT_H
#endif /* GUCEF_MT_CACTIVEOBJECT_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_WEB_CWEBGLOBAL_H
#include "gucefWEB_CWebGlobal.h"
#define GUCEF_WEB_CWEBGLOBAL_H
#endif /* GUCEF_WEB_CWEBGLOBAL_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_AGENTIC_CMCPTOOLPROVIDER_H
#include "gucefAGENTIC_CMcpToolProvider.h"
#define GUCEF_AGENTIC_CMCPTOOLPROVIDER_H
#endif /* GUCEF_AGENTIC_CMCPTOOLPROVIDER_H ? */

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H
#include "TestFakeHomeAssistant.h"
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H
#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKEHOMEASSISTANT_H ? */

#ifndef GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H
#include "TestFakeRussound.h"
#define GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H
#endif /* GUCEF_DEVICECONTROL_TESTAPP_TESTFAKERUSSOUND_H ? */

#include "gucefMcpDevices_CDevicesService.h"
#include "TestMcpDevices.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEFMcpDevices;

namespace {

const char* ClientToken = "test-devices-token";

/*-------------------------------------------------------------------------*/

UInt64
NowInMs( void )
{
    return (UInt64) ( MT::PrecisionTickCount() / ( MT::PrecisionTimerResolution() / 1000.0 ) );
}

/*-------------------------------------------------------------------------*/

#define WAIT_UNTIL( condition, timeoutInMs )                                        \
    {                                                                               \
        UInt64 waitEnd_ = NowInMs() + (timeoutInMs);                               \
        while ( !( condition ) && NowInMs() < waitEnd_ )                            \
            MT::PrecisionDelay( 5 );                                                \
    }

/*-------------------------------------------------------------------------*/

/** A file in the working directory with the text, readable by its owner only */
CORE::CString
WriteSecretFile( const CORE::CString& name, const CORE::CString& text )
{
    CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, "gucefMcpDevices_TestApp_" + name );
    CORE::WriteStringAsTextFile( path, text + "\n" );
    CORE::SetOwnerOnlyAccess( path );
    return path;
}

/*-------------------------------------------------------------------------*/

/** The service on 127.0.0.1, pulsed on a thread of its own as the application loop does it in the program */
class CRunningService : public MT::CActiveObject
{
    public:

    CRunningService( void ) : m_pulseGenerator( CORE::CPulseGenerator::CreateSharedObj() ), m_service( GUCEF_NULL ), m_running( false ) {}

    virtual ~CRunningService()
    {
        Stop();
    }

    bool Start( const SDevicesServiceSettings& settings, CORE::CString& problem )
    {
        m_service = GUCEF_NEW CDevicesService( m_pulseGenerator );
        if ( !m_service->Start( settings, problem ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices_TestApp: The service did not start: " + problem );
            return false;
        }
        m_running = true;
        return Activate( GUCEF_NULL, 1, 1 );
    }

    void Stop( void )
    {
        if ( m_running )
            Deactivate( false, true );
        m_running = false;
        if ( GUCEF_NULL != m_service )
        {
            m_service->Stop();
            GUCEF_DELETE m_service;
            m_service = GUCEF_NULL;
        }
    }

    /** A tool provider as the chat hub makes one, with the token given */
    AGENTIC::CIAgentToolProviderPtr CreateProvider( const CORE::CString& token, bool allowChanges ) const
    {
        COM::CMcpClientSettings settings;
        settings.url = "http://127.0.0.1:" + CORE::UInt16ToString( m_service->GetBoundPort() ) + "/mcp";
        settings.tokenFile = WriteSecretFile( "client.token", token );
        settings.requestTimeoutMs = 20000;
        settings.clientName = "gucefMcpDevices_TestApp";
        COM::CMcpClientPtr client = COM::CMcpClient::Create();
        client->SetSettings( settings );
        return AGENTIC::CIAgentToolProviderPtr( GUCEF_NEW AGENTIC::CMcpToolProvider( client, allowChanges ) );
    }

    virtual const MT::CILockable* AsLockable( void ) const GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL; }

    protected:

    virtual bool OnThreadStart( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual bool OnThreadCycle( void* taskdata ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_pulseGenerator->ForceDirectPulse();
        MT::PrecisionDelay( 1 );
        return false;
    }

    private:

    CORE::PulseGeneratorPtr m_pulseGenerator;
    CDevicesService* m_service;
    bool m_running;
};

/*-------------------------------------------------------------------------*/

SDevicesServiceSettings
SettingsFor( const CFakeHomeAssistant& fake )
{
    SDevicesServiceSettings settings;
    settings.listen = "127.0.0.1:0";
    settings.tokenFile = WriteSecretFile( "server.token", ClientToken );
    settings.homeAssistantUrl = fake.GetUrl();
    settings.homeAssistantTokenFile = WriteSecretFile( "ha.token", CFakeHomeAssistant::Token );
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
HasDevice( const char* deviceId )
{
    return !DEVICECONTROL::CDeviceControlGlobal::Instance()->GetDeviceRegistry().GetDevice( deviceId ).IsNULL();
}

/*-------------------------------------------------------------------------*/

bool
Offers( const AGENTIC::TChatToolVector& tools, const char* name )
{
    for ( size_t i=0; i<tools.size(); ++i )
        if ( tools[ i ].name == name )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
Call( AGENTIC::CIAgentToolProviderPtr provider, const char* tool, const char* arguments, CORE::CString& output )
{
    AGENTIC::CToolCall call;
    call.id = "c1";
    call.name = tool;
    call.arguments = arguments;
    return provider->CallTool( call, GUCEF_NULL, output );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMcpDevicesServiceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "McpDevicesService" );

    WEB::CWebGlobal::Instance();
    CFakeHomeAssistant fake;
    bool fakeRuns = false;

    GUCEF_TESTFW_TESTCASE( "Test: settings that cannot work are refused before anything starts" )
        try
        {
            CORE::CString problem;
            ASSERT_TRUE( CDevicesService::LoadPlugins( problem ) );
            fake.SeedHome();
            fakeRuns = fake.Start();
            ASSERT_TRUE( fakeRuns );

            SDevicesServiceSettings settings = SettingsFor( fake );
            ASSERT_TRUE( settings.IsUsable( problem ) );
            ASSERT_TRUE( 3 == settings.commandTypes.size() );

            SDevicesServiceSettings noToken = settings;
            noToken.tokenFile.Clear();
            ASSERT_FALSE( noToken.IsUsable( problem ) );
            SDevicesServiceSettings httpUrl = settings;
            httpUrl.homeAssistantUrl = "http://127.0.0.1:8123";
            ASSERT_FALSE( httpUrl.IsUsable( problem ) );
            SDevicesServiceSettings noHaToken = settings;
            noHaToken.homeAssistantTokenFile.Clear();
            ASSERT_FALSE( noHaToken.IsUsable( problem ) );
            // WiiM streamers without Home Assistant; HTTPS to them needs their certificate or the choice not to verify it
            SDevicesServiceSettings wiimOnly = settings;
            wiimOnly.homeAssistantUrl.Clear();
            wiimOnly.homeAssistantTokenFile.Clear();
            ASSERT_FALSE( wiimOnly.IsUsable( problem ) );
            wiimOnly.wiimHosts = "192.0.2.10,192.0.2.11";
            ASSERT_FALSE( wiimOnly.IsUsable( problem ) );
            wiimOnly.wiimAllowUnverifiedTls = true;
            ASSERT_TRUE( wiimOnly.IsUsable( problem ) );
            wiimOnly.wiimScheme = "ftp";
            ASSERT_FALSE( wiimOnly.IsUsable( problem ) );
            // a Russound controller needs the port of its bridge, and counts the bus and the controller can have
            SDevicesServiceSettings russoundOnly = settings;
            russoundOnly.homeAssistantUrl.Clear();
            russoundOnly.homeAssistantTokenFile.Clear();
            russoundOnly.russoundHost = "192.0.2.30";
            ASSERT_FALSE( russoundOnly.IsUsable( problem ) );
            russoundOnly.russoundPort = 4999;
            ASSERT_TRUE( russoundOnly.IsUsable( problem ) );
            russoundOnly.russoundControllers = 7;
            ASSERT_FALSE( russoundOnly.IsUsable( problem ) );
            russoundOnly.russoundControllers = 1;
            russoundOnly.russoundZonesPerController = 9;
            ASSERT_FALSE( russoundOnly.IsUsable( problem ) );
            ASSERT_FALSE( settings.SetCommandTypes( " , " ) );
            ASSERT_TRUE( 3 == settings.commandTypes.size() );

            CDevicesService service;
            ASSERT_FALSE( service.Start( httpUrl, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_TRUE( 0 == service.GetBoundPort() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( !fakeRuns )
        return;

    GUCEF_TESTFW_TESTCASE( "Test: the service mirrors the home and serves the tools to a client with the token only" )
        try
        {
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( SettingsFor( fake ), problem ) );
            WAIT_UNTIL( HasDevice( "ha:dev-plug" ) && HasDevice( "ha:dev-streamer" ), 5000 );
            ASSERT_TRUE( HasDevice( "ha:dev-plug" ) );

            // another token, and none, get nothing
            AGENTIC::TChatToolVector tools;
            CORE::CString error;
            ASSERT_FALSE( service.CreateProvider( "not-the-token", true )->ListTools( tools, error ) );
            ASSERT_TRUE( tools.empty() );
            ASSERT_FALSE( service.CreateProvider( "", true )->ListTools( tools, error ) );
            CORE::CString output;
            ASSERT_FALSE( Call( service.CreateProvider( "not-the-token", true ), "device_command", "{\"target_id\":\"ha:dev-plug\",\"command\":\"turn_on\"}", output ) );
            ASSERT_TRUE( "off" == fake.GetStateText( "switch.coffee_machine" ) );

            // a client that takes only tools that change nothing does not see device_command
            ASSERT_TRUE( service.CreateProvider( ClientToken, false )->ListTools( tools, error ) );
            ASSERT_TRUE( Offers( tools, "devices_list" ) && Offers( tools, "device_get" ) );
            ASSERT_FALSE( Offers( tools, "device_command" ) );

            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, true );
            tools.clear();
            ASSERT_TRUE( provider->ListTools( tools, error ) );
            ASSERT_TRUE( 3 == tools.size() && Offers( tools, "device_command" ) );

            ASSERT_TRUE( Call( provider, "devices_list", "{\"location\":\"kitchen\"}", output ) );
            ASSERT_TRUE( output.HasSubstr( "ha:dev-plug" ) >= 0 );
            ASSERT_TRUE( output.HasSubstr( "ha:dev-streamer" ) < 0 );
            ASSERT_TRUE( Call( provider, "devices_list", "{}", output ) );
            ASSERT_TRUE( output.HasSubstr( "ha:entity_id:sensor.outside_temperature" ) >= 0 );

            // a command is a service call of Home Assistant, confirmed by the state it makes
            ASSERT_TRUE( Call( provider, "device_command", "{\"target_id\":\"ha:dev-plug\",\"command\":\"turn_on\",\"wait_ms\":5000}", output ) );
            ASSERT_TRUE( output.HasSubstr( "confirmed" ) >= 0 );
            ASSERT_TRUE( "on" == fake.GetStateText( "switch.coffee_machine" ) );
            ASSERT_TRUE( Call( provider, "device_command", "{\"target_id\":\"ha:entity:hue:hue-0001\",\"command\":\"turn_on\",\"params\":{\"brightness_pct\":40}}", output ) );
            ASSERT_TRUE( "on" == fake.GetStateText( "light.kitchen_ceiling" ) );
            ASSERT_TRUE( Call( provider, "device_command", "{\"target_id\":\"ha:entity_id:media_player.zone_1\",\"command\":\"volume_set\",\"params\":{\"volume_level\":0.4}}", output ) );
            ASSERT_TRUE( output.HasSubstr( "confirmed" ) >= 0 );

            // a sensor takes no commands
            const UInt32 calls = fake.GetServiceCallCount();
            Call( provider, "device_command", "{\"target_id\":\"ha:entity_id:sensor.outside_temperature\",\"command\":\"turn_on\"}", output );
            ASSERT_TRUE( calls == fake.GetServiceCallCount() );

            service.Stop();
            ASSERT_FALSE( HasDevice( "ha:dev-plug" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: only the capability types of --command-types take commands; the others can be looked at" )
        try
        {
            SDevicesServiceSettings settings = SettingsFor( fake );
            ASSERT_TRUE( settings.SetCommandTypes( "light" ) );
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( settings, problem ) );
            WAIT_UNTIL( HasDevice( "ha:dev-plug" ), 5000 );
            ASSERT_TRUE( HasDevice( "ha:dev-plug" ) );
            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, true );

            const CORE::CString before = fake.GetStateText( "switch.coffee_machine" );
            const UInt32 calls = fake.GetServiceCallCount();
            CORE::CString output;
            Call( provider, "device_command", "{\"target_id\":\"ha:dev-plug\",\"command\":\"toggle\"}", output );
            ASSERT_TRUE( calls == fake.GetServiceCallCount() );
            ASSERT_TRUE( before == fake.GetStateText( "switch.coffee_machine" ) );

            ASSERT_TRUE( Call( provider, "device_get", "{\"device_id\":\"ha:dev-plug\"}", output ) );
            ASSERT_TRUE( output.HasSubstr( "switch" ) >= 0 );

            ASSERT_TRUE( Call( provider, "device_command", "{\"target_id\":\"ha:entity:hue:hue-0001\",\"command\":\"turn_off\"}", output ) );
            ASSERT_TRUE( "off" == fake.GetStateText( "light.kitchen_ceiling" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: the service starts while Home Assistant cannot be reached, and mirrors it once it can" )
        try
        {
            SDevicesServiceSettings settings = SettingsFor( fake );
            fake.Stop();
            CRunningService service;
            CORE::CString problem;
            ASSERT_TRUE( service.Start( settings, problem ) );
            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, true );
            CORE::CString output;
            ASSERT_TRUE( Call( provider, "devices_list", "{}", output ) );
            ASSERT_TRUE( output.HasSubstr( "ha:dev-plug" ) < 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    fake.Stop();

    GUCEF_TESTFW_TESTCASE( "Test: the zones of a Russound controller are devices, and a command reaches the controller" )
        try
        {
            CFakeRussound russound;
            ASSERT_TRUE( russound.Start() );
            russound.SetZonesAnswering( 3 );
            russound.SetZone( 0, 1, true, 1, 30 );

            SDevicesServiceSettings settings;
            settings.listen = "127.0.0.1:0";
            settings.tokenFile = WriteSecretFile( "server.token", ClientToken );
            settings.russoundHost = "127.0.0.1";
            settings.russoundPort = russound.GetPort();
            settings.russoundZoneNames = "Kitchen, Living Room, Bedroom";
            settings.russoundSourceNames = "Streamer, Tuner, TV, Aux";
            CORE::CString problem;
            ASSERT_TRUE( settings.IsUsable( problem ) );

            CRunningService service;
            ASSERT_TRUE( service.Start( settings, problem ) );
            WAIT_UNTIL( HasDevice( "russound:c1z3" ), 5000 );
            ASSERT_TRUE( HasDevice( "russound:c1z1" ) && HasDevice( "russound:c1z2" ) && HasDevice( "russound:c1z3" ) );
            ASSERT_FALSE( HasDevice( "russound:c1z4" ) );

            AGENTIC::CIAgentToolProviderPtr provider = service.CreateProvider( ClientToken, true );
            CORE::CString output;
            ASSERT_TRUE( Call( provider, "devices_list", "{}", output ) );
            ASSERT_TRUE( output.HasSubstr( "russound:c1z2" ) >= 0 );
            ASSERT_TRUE( Call( provider, "device_get", "{\"device_id\":\"russound:c1z1\"}", output ) );
            ASSERT_TRUE( output.HasSubstr( "Kitchen" ) >= 0 );

            ASSERT_TRUE( Call( provider, "device_command", "{\"target_id\":\"russound:c1z2\",\"command\":\"turn_on\",\"wait_ms\":5000}", output ) );
            ASSERT_TRUE( output.HasSubstr( "confirmed" ) >= 0 );
            ASSERT_TRUE( russound.GetPower( 0, 1 ) );
            ASSERT_TRUE( Call( provider, "device_command", "{\"target_id\":\"russound:c1z2\",\"command\":\"volume_set\",\"params\":{\"volume_level\":0.5},\"wait_ms\":5000}", output ) );
            ASSERT_TRUE( output.HasSubstr( "confirmed" ) >= 0 );
            ASSERT_TRUE( 25 == russound.GetVolume( 0, 1 ) );

            service.Stop();
            ASSERT_FALSE( HasDevice( "russound:c1z2" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
ServeFakeHomeAssistant( unsigned int seconds )
{GUCEF_TRACE;

    WEB::CWebGlobal::Instance();
    CORE::CString problem;
    if ( !CDevicesService::LoadPlugins( problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices_TestApp: " + problem );
        return;
    }
    CFakeHomeAssistant fake;
    fake.SeedHome();
    if ( !fake.Start() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "gucefMcpDevices_TestApp: The fake Home Assistant did not start" );
        return;
    }
    CORE::CString urlFile = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( urlFile, "gucefMcpDevices_TestApp_FakeHa.url" );
    CORE::WriteStringAsTextFile( urlFile, fake.GetUrl() + "\n" );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpDevices_TestApp: A fake Home Assistant serves " + fake.GetUrl() + " for " +
                      CORE::UInt32ToString( seconds ) + " seconds" );
    MT::PrecisionDelay( seconds * 1000 );
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "gucefMcpDevices_TestApp: The fake Home Assistant had " + CORE::UInt32ToString( fake.GetServiceCallCount() ) +
                      " service calls; switch.coffee_machine is " + fake.GetStateText( "switch.coffee_machine" ) );
    fake.Stop();
}

/*-------------------------------------------------------------------------*/
