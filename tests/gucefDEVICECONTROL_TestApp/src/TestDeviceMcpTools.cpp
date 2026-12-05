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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_COM_CMCPSERVER_H
#include "gucefCOM_CMcpServer.h"
#define GUCEF_COM_CMCPSERVER_H
#endif /* GUCEF_COM_CMCPSERVER_H ? */

#ifndef GUCEF_COM_CMCPCONFIGURABLEACCESSPOLICY_H
#include "gucefCOM_CMcpConfigurableAccessPolicy.h"
#define GUCEF_COM_CMCPCONFIGURABLEACCESSPOLICY_H
#endif /* GUCEF_COM_CMCPCONFIGURABLEACCESSPOLICY_H ? */

#ifndef GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#include "gucefDEVICECONTROL_CConfigurableDeviceAccessPolicy.h"
#define GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H
#endif /* GUCEF_DEVICECONTROL_CCONFIGURABLEDEVICEACCESSPOLICY_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#include "gucefDEVICECONTROL_CDeviceControlGlobal.h"
#define GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H
#endif /* GUCEF_DEVICECONTROL_CDEVICECONTROLGLOBAL_H ? */

#ifndef GUCEF_DEVICECONTROL_CDEVICEMCPTOOLS_H
#include "gucefDEVICECONTROL_CDeviceMcpTools.h"
#define GUCEF_DEVICECONTROL_CDEVICEMCPTOOLS_H
#endif /* GUCEF_DEVICECONTROL_CDEVICEMCPTOOLS_H ? */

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

namespace {

COM::CMcpPrincipal
Principal( const char* subject, const char* scope )
{
    COM::CMcpPrincipal principal( COM::CMcpPrincipal::InProcessTransportName, subject, true );
    if ( GUCEF_NULL != scope )
        principal.scopes.push_back( scope );
    return principal;
}

/*-------------------------------------------------------------------------*/

/** Calls the tool and gives the MCP form of the result: "isError" and "structuredContent" */
bool
Call( COM::CMcpServer& server, const char* tool, const CORE::CDataNode& arguments, const COM::CMcpPrincipal& principal, CORE::CDataNode& output )
{
    COM::CMcpToolResult result;
    CORE::CString error;
    output.Clear();
    if ( !server.CallTool( tool, arguments, principal, result, error ) )
    {
        output.SetAttribute( "callError", error );
        return false;
    }
    return result.ToDataNode( output );
}

/*-------------------------------------------------------------------------*/

bool
IsError( const CORE::CDataNode& output )
{
    return output.GetAttributeValue( "isError" ).AsBool( false );
}

/*-------------------------------------------------------------------------*/

UInt32
CountDevices( const CORE::CDataNode& output, const CORE::CString& deviceId, UInt32& total )
{
    total = 0;
    UInt32 found = 0;
    const CORE::CDataNode* content = output.FindChild( "structuredContent" );
    const CORE::CDataNode* devices = GUCEF_NULL != content ? content->FindChild( "devices" ) : GUCEF_NULL;
    if ( GUCEF_NULL == devices )
        return 0;
    const CORE::CDataNode* device = devices->GetFirstChild();
    while ( GUCEF_NULL != device )
    {
        ++total;
        if ( device->GetAttributeValue( "deviceId" ).AsString() == deviceId )
            ++found;
        device = device->GetNext();
    }
    return found;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformDeviceMcpToolsTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefDEVICECONTROL.McpTools" );

    CDeviceControlGlobal* global = CDeviceControlGlobal::Instance();
    CFakeHomeAssistant fake;
    CORE::PulseGeneratorPtr pulseGenerator = CORE::CPulseGenerator::CreateSharedObj();
    pulseGenerator->SetPulseDriverThreadId( MT::GetCurrentThreadID() );
    COM::CMcpServer server( pulseGenerator );
    bool ready = false;

    GUCEF_TESTFW_TESTCASE( "McpTools: the device tools register on an MCP server over a mirrored home" )
        try
        {
            ASSERT_TRUE( DcTestEnsurePlugins() );
            fake.SeedHome();
            ASSERT_TRUE( fake.Start() );
            CORE::CString error;
            ASSERT_TRUE( DcTestAddHomeAssistantBackend( fake, "ha", CFakeHomeAssistant::Token, error ) );
            DC_WAIT_UNTIL( !global->GetDeviceRegistry().GetDevice( "ha:dev-plug" ).IsNULL(), 5000 );
            ASSERT_FALSE( global->GetDeviceRegistry().GetDevice( "ha:dev-plug" ).IsNULL() );

            CORE::CDataNode policyConfig( "DeviceAccessPolicy", GUCEF_DATATYPE_OBJECT );
            CORE::CDataNode* rule = policyConfig.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "roles", "adult" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "allow" );
            rule = policyConfig.AddChild( "Rule", GUCEF_DATATYPE_OBJECT );
            rule->SetAttribute( "roles", "child" );
            rule->SetAttribute( "query", "allow" );
            rule->SetAttribute( "command", "deny" );
            CConfigurableDeviceAccessPolicy* policy = GUCEF_NEW CConfigurableDeviceAccessPolicy();
            ASSERT_TRUE( policy->LoadConfig( policyConfig ) );
            global->GetDeviceAccess().SetPolicy( CIDeviceAccessPolicyPtr( policy ) );

            // device_command changes the world: the MCP policy switches it on explicitly
            COM::CMcpConfigurableAccessPolicy* mcpPolicy = GUCEF_NEW COM::CMcpConfigurableAccessPolicy();
            mcpPolicy->GetDefaultRules().AddAllowTool( CDeviceMcpTools::CommandToolName );
            server.SetAccessPolicy( COM::CIMcpAccessPolicyPtr( mcpPolicy ) );

            ASSERT_TRUE( CDeviceMcpTools::Register( server.GetToolRegistry(), global->GetDeviceAccess(), CIDeviceCallerResolverPtr(), error ) );
            ready = true;
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    if ( ready )
    {
        GUCEF_TESTFW_TESTCASE( "McpTools: devices_list shows what the caller may see, filtered by place and type" )
            try
            {
                CORE::CDataNode arguments( GUCEF_DATATYPE_OBJECT );
                CORE::CDataNode output;
                UInt32 total = 0;
                ASSERT_TRUE( Call( server, "devices_list", arguments, Principal( "test:parent", "adult" ), output ) );
                ASSERT_FALSE( IsError( output ) );
                ASSERT_TRUE( 1 == CountDevices( output, "ha:entity_id:media_player.zone_1", total ) );
                ASSERT_TRUE( 1 == CountDevices( output, "ha:dev-plug", total ) );
                ASSERT_TRUE( total >= 8 );

                arguments.SetAttribute( "location", "kitchen" );
                ASSERT_TRUE( Call( server, "devices_list", arguments, Principal( "test:parent", "adult" ), output ) );
                ASSERT_TRUE( 1 == CountDevices( output, "ha:dev-plug", total ) );
                ASSERT_TRUE( 0 == CountDevices( output, "ha:dev-streamer", total ) );
                ASSERT_TRUE( 2 == total );

                arguments.Clear();
                arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
                arguments.SetAttribute( "capability_type", "media_player" );
                ASSERT_TRUE( Call( server, "devices_list", arguments, Principal( "test:parent", "adult" ), output ) );
                ASSERT_TRUE( 3 == CountDevices( output, "ha:dev-streamer", total ) + CountDevices( output, "ha:entity_id:media_player.zone_1", total ) + CountDevices( output, "ha:entity_id:media_player.zone_2", total ) );
                ASSERT_TRUE( 3 == total );

                arguments.Clear();
                arguments.SetNodeType( GUCEF_DATATYPE_OBJECT );
                ASSERT_TRUE( Call( server, "devices_list", arguments, Principal( "test:visitor", GUCEF_NULL ), output ) );
                ASSERT_TRUE( 0 == CountDevices( output, "ha:dev-plug", total ) );
                ASSERT_TRUE( 0 == total );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END

        GUCEF_TESTFW_TESTCASE( "McpTools: device_command waits for the confirmation; the policy refuses commands it does not allow" )
            try
            {
                CORE::CDataNode arguments( GUCEF_DATATYPE_OBJECT );
                arguments.SetAttribute( "target_id", "ha:entity_id:media_player.zone_1" );
                arguments.SetAttribute( "command", "volume_set" );
                arguments.AddChild( "params", GUCEF_DATATYPE_OBJECT )->SetAttribute( "volume_level", 0.7f );
                arguments.SetAttribute( "wait_ms", (UInt32) 5000 );
                CORE::CDataNode output;
                ASSERT_TRUE( Call( server, "device_command", arguments, Principal( "test:parent", "adult" ), output ) );
                ASSERT_FALSE( IsError( output ) );
                const CORE::CDataNode* content = output.FindChild( "structuredContent" );
                ASSERT_TRUE( GUCEF_NULL != content && "confirmed" == content->GetAttributeValue( "status" ).AsString() );
                const CORE::CDataNode* state = GUCEF_NULL != content ? content->FindChild( "state" ) : GUCEF_NULL;
                ASSERT_TRUE( GUCEF_NULL != state && fabs( state->GetAttributeValue( "volume_level" ).AsFloat64( 0.0 ) - 0.7 ) < 0.001 );

                // a device id takes the capability that takes the command
                arguments.SetAttribute( "target_id", "ha:dev-plug" );
                arguments.SetAttribute( "command", "turn_on" );
                arguments.DelChild( "params" );
                ASSERT_TRUE( Call( server, "device_command", arguments, Principal( "test:parent", "adult" ), output ) );
                ASSERT_FALSE( IsError( output ) );
                ASSERT_TRUE( "on" == fake.GetStateText( "switch.coffee_machine" ) );

                UInt32 calls = fake.GetServiceCallCount();
                arguments.SetAttribute( "command", "turn_off" );
                ASSERT_TRUE( Call( server, "device_command", arguments, Principal( "test:kid", "child" ), output ) );
                ASSERT_TRUE( IsError( output ) );
                ASSERT_TRUE( Call( server, "device_command", arguments, Principal( "test:visitor", GUCEF_NULL ), output ) );
                ASSERT_TRUE( IsError( output ) );
                ASSERT_TRUE( calls == fake.GetServiceCallCount() );
                ASSERT_TRUE( "on" == fake.GetStateText( "switch.coffee_machine" ) );

                // not confirmed within wait_ms: pending, and no error
                fake.SetSilent( "switch.coffee_machine", true );
                arguments.SetAttribute( "wait_ms", (UInt32) 200 );
                ASSERT_TRUE( Call( server, "device_command", arguments, Principal( "test:parent", "adult" ), output ) );
                ASSERT_FALSE( IsError( output ) );
                content = output.FindChild( "structuredContent" );
                ASSERT_TRUE( GUCEF_NULL != content && "pending" == content->GetAttributeValue( "status" ).AsString() );
                fake.SetSilent( "switch.coffee_machine", false );

                CORE::CDataNode getArguments( GUCEF_DATATYPE_OBJECT );
                getArguments.SetAttribute( "device_id", "ha:dev-streamer" );
                ASSERT_TRUE( Call( server, "device_get", getArguments, Principal( "test:kid", "child" ), output ) );
                ASSERT_FALSE( IsError( output ) );
                ASSERT_TRUE( Call( server, "device_get", getArguments, Principal( "test:visitor", GUCEF_NULL ), output ) );
                ASSERT_TRUE( IsError( output ) );
            }
            catch ( ... )
            {
                ERRORHERE;
            }
        GUCEF_TESTFW_TESTCASE_END
    }

    CDeviceMcpTools::Unregister( server.GetToolRegistry() );
    global->GetDeviceAccess().SetPolicy( CIDeviceAccessPolicyPtr() );
    global->RemoveBackend( "ha" );
    fake.Stop();
}

/*-------------------------------------------------------------------------*/
