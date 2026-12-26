/*
 *  gucefCOM_TestApp: GUCEF test application for the COM module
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

#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H

#include "TestMcpSupport.h"
#include "TestMcpTransportSetup.h"

#include "gucefCOM_CMcpTransportSetup.h"
#include "CDynamicBuffer.h"
#include "dvcppfileutils.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace {

CORE::CString
ValueOf( const CORE::CDataNode& node, const char* name )
{
    return node.GetAttributeValueOrChildValueByName( name ).AsString( CORE::CString::Empty, true );
}

void
TestTransportText( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A transport on the command line becomes its configuration entry, with lists" )
        try
        {
            CORE::CDataNode entry( GUCEF_DATATYPE_OBJECT );
            CORE::CString problem;
            ASSERT_TRUE( COM::CMcpTransportSetup::ParseTransport( "streamable-http,port=8790,bearerTokenFile=/a b/token,allowedHosts=one;two", entry, problem ) );
            ASSERT_TRUE( ValueOf( entry, "type" ) == "streamable-http" && ValueOf( entry, "port" ) == "8790" && ValueOf( entry, "bearerTokenFile" ) == "/a b/token" );
            CORE::CString::StringVector hosts;
            ASSERT_TRUE( entry.GetStringListByName( "allowedHosts", hosts ) && 2 == hosts.size() && hosts[ 0 ] == "one" && hosts[ 1 ] == "two" );
            // a value may hold '=', as a path or a token label can
            ASSERT_TRUE( COM::CMcpTransportSetup::ParseTransport( "tcp,tokenFile=/x=y", entry, problem ) && ValueOf( entry, "tokenFile" ) == "/x=y" );

            ASSERT_FALSE( COM::CMcpTransportSetup::ParseTransport( "", entry, problem ) );
            ASSERT_FALSE( COM::CMcpTransportSetup::ParseTransport( "port=1", entry, problem ) );
            ASSERT_FALSE( COM::CMcpTransportSetup::ParseTransport( "tcp,port", entry, problem ) );
            ASSERT_FALSE( COM::CMcpTransportSetup::ParseTransport( "tcp,port=1,port=2", entry, problem ) );
            ASSERT_FALSE( COM::CMcpTransportSetup::ParseTransport( "tcp,type=stdio", entry, problem ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestTransportsOfAServer( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A server gets and starts the transports of a configuration file and of the command line" )
        try
        {
            const CORE::CString file = "mcp_transport_setup.json";
            const CORE::CString json = "{\"McpServer\":{\"serverName\":\"from-file\",\"Transports\":[{\"type\":\"tcp\",\"port\":0,\"requireToken\":false}],"
                                       "\"ProtocolRevisions\":{\"2025-11-25\":false}}}";
            CORE::CDynamicBuffer buffer;
            buffer.CopyFrom( json.ByteSize()-1, json.C_String() );
            ASSERT_TRUE( buffer.WriteContentToFile( file, 0, true ) );

            COM::CMcpTransportSetup setup;
            CORE::CString problem;
            ASSERT_FALSE( setup.HasAny() );
            ASSERT_TRUE( COM::CMcpTransportSetup::IsOption( "--mcp-config" ) && COM::CMcpTransportSetup::IsOption( "--mcp-transport" ) );
            ASSERT_TRUE( setup.ConsumeArgument( "--mcp-config", file, problem ) );
            ASSERT_TRUE( setup.ConsumeArgument( "--mcp-transport", "tcp,port=0,requireToken=false", problem ) );
            ASSERT_FALSE( setup.ConsumeArgument( "--mcp-config", file, problem ) );
            ASSERT_FALSE( setup.ConsumeArgument( "--mcp-transport", "tcp,port", problem ) );

            CMcpTestRig rig;
            ASSERT_TRUE( setup.Apply( *rig.server, problem ) );
            COM::CMcpServerSettings settings = rig.server->GetSettings();
            ASSERT_TRUE( settings.m_serverName == "from-file" && !settings.m_protocolRevisions[ "2025-11-25" ] );
            ASSERT_TRUE( rig.server->Start() );
            rig.Pulse( 5 );
            CORE::CString::StringVector endpoints;
            rig.server->GetEndpointDescriptions( endpoints );
            ASSERT_TRUE( 2 == endpoints.size() && endpoints[ 0 ].HasSubstr( "tcp://127.0.0.1:" ) >= 0 && endpoints[ 1 ].HasSubstr( "tcp://127.0.0.1:" ) >= 0 );
            rig.server->Stop( false );
            CORE::DeleteFile( file );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A transport type nothing registered is refused with the types there are" )
        try
        {
            COM::CMcpTransportSetup setup;
            CORE::CString problem;
            ASSERT_TRUE( setup.ConsumeArgument( "--mcp-transport", "carrier-pigeon", problem ) );
            COM::CMcpServerSettings settings;
            ASSERT_FALSE( setup.ApplyToSettings( settings, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "carrier-pigeon" ) >= 0 && problem.HasSubstr( "stdio" ) >= 0 && problem.HasSubstr( "tcp" ) >= 0 );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
PerformMcpTransportSetupTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefCOM.McpTransportSetup" );

    TestTransportText();
    TestTransportsOfAServer();
}

/*-------------------------------------------------------------------------*/
