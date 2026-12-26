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
#include "TestMcpRevisions.h"

#include "gucefCOM_CComGlobal.h"
#include "gucefCOM_CMcpProtocolRevisionRegistry.h"
#include "gucefCOM_CMcpProtocolRevision_2026_07_28.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

namespace {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CString NextVersion = "2099-01-01";

/** A later revision as a plugin would add it: derived from an existing one, with a method of its own */
class CTestNextRevision : public COM::CMcpProtocolRevision_2026_07_28
{
    public:

    CTestNextRevision( bool onByDefault = true ) : COM::CMcpProtocolRevision_2026_07_28(), m_onByDefault( onByDefault ) {}

    virtual const CORE::CString& GetVersion( void ) const GUCEF_VIRTUAL_OVERRIDE { return NextVersion; }

    virtual bool IsEnabledByDefault( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_onByDefault; }

    virtual bool HandleMethod( COM::CIMcpRevisionCall& call, const CORE::CDataNode* params ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( call.GetMethod() != "test/hello" )
            return false;
        CORE::CDataNode result( GUCEF_DATATYPE_OBJECT );
        result.SetAttribute( "hello", CORE::CVariant( call.GetMeta().GetProtocolVersion() ) );
        call.SendResult( result );
        return true;
    }

    private:

    bool m_onByDefault;
};

/** Registers a revision for the duration of a test case */
class CRegisteredRevision
{
    public:

    CRegisteredRevision( COM::CIMcpProtocolRevision* revision )
    {
        COM::CComGlobal::Instance()->GetMcpProtocolRevisionRegistry().Register( COM::CIMcpProtocolRevisionPtr( revision ) );
    }

    ~CRegisteredRevision()
    {
        COM::CComGlobal::Instance()->GetMcpProtocolRevisionRegistry().Unregister( NextVersion );
    }
};

CORE::CString
RequestOfVersion( const CORE::CString& id, const CORE::CString& method, const CORE::CString& version )
{
    return "{\"jsonrpc\":\"2.0\",\"id\":" + id + ",\"method\":\"" + method + "\",\"params\":{\"_meta\":{\"io.modelcontextprotocol/protocolVersion\":\"" +
           version + "\",\"io.modelcontextprotocol/clientCapabilities\":{}}}}";
}

const char* const Initialize2025 = "\"protocolVersion\":\"2025-11-25\",\"capabilities\":{},\"clientInfo\":{\"name\":\"c\",\"version\":\"1\"}";

CORE::UInt32
SupportedCount( const CORE::CDataNode& response )
{
    const CORE::CDataNode* data = McpTestErrorData( response );
    return GUCEF_NULL == data ? 0 : McpTestChildCount( data->FindChild( "supported" ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
TestRevisionRegistry( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: The built in protocol revisions are registered, newest first" )
        try
        {
            COM::CMcpProtocolRevisionRegistry::TRevisionVector revisions;
            COM::CComGlobal::Instance()->GetMcpProtocolRevisionRegistry().GetAll( revisions );
            ASSERT_TRUE( 2 == revisions.size() );
            ASSERT_TRUE( 2 == revisions.size() && "2026-07-28" == revisions[ 0 ]->GetVersion() && "2025-11-25" == revisions[ 1 ]->GetVersion() );
            ASSERT_TRUE( COM::CMcpProtocolVersions::IsModernVersion( "2026-07-28" ) && COM::CMcpProtocolVersions::IsLegacyVersion( "2025-11-25" ) );
            ASSERT_FALSE( COM::CMcpProtocolVersions::IsModernVersion( "2025-11-25" ) );
            ASSERT_FALSE( COM::CComGlobal::Instance()->GetMcpProtocolRevisionRegistry().Register( COM::CIMcpProtocolRevisionPtr() ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The ProtocolRevisions settings are saved and loaded" )
        try
        {
            COM::CMcpServerSettings settings;
            settings.m_protocolRevisions[ "2025-11-25" ] = false;
            settings.m_protocolRevisions[ NextVersion ] = true;
            CORE::CDataNode config( "McpServer", GUCEF_DATATYPE_OBJECT );
            ASSERT_TRUE( settings.SaveConfig( config ) );
            COM::CMcpServerSettings loaded;
            ASSERT_TRUE( loaded.LoadConfig( config ) );
            ASSERT_TRUE( 2 == loaded.m_protocolRevisions.size() && !loaded.m_protocolRevisions[ "2025-11-25" ] && loaded.m_protocolRevisions[ NextVersion ] );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestRevisionSwitches( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A revision with a handshake switched off by its version refuses initialize with the versions that are served" )
        try
        {
            CMcpTestRig rig;
            CORE::CDataNode response;
            COM::CMcpServerSettings settings = rig.server->GetSettings();
            settings.m_protocolRevisions[ "2025-11-25" ] = false;
            rig.SetSettings( settings );
            ASSERT_TRUE( rig.Call( "1", McpTestLegacyRequest( "1", "initialize", Initialize2025 ), response ) && -32022 == McpTestErrorCode( response ) );
            ASSERT_TRUE( 1 == SupportedCount( response ) );
            ASSERT_TRUE( GUCEF_NULL == rig.channel->GetLegacySession() );
            ASSERT_TRUE( rig.Call( "2", McpTestRequest( "2", "server/discover" ), response ) && McpTestResultAttr( response, "resultType" ) == "complete" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A server can serve the revision with a handshake only" )
        try
        {
            CMcpTestRig rig;
            CORE::CDataNode response;
            COM::CMcpServerSettings settings = rig.server->GetSettings();
            settings.m_protocolRevisions[ "2026-07-28" ] = false;
            rig.SetSettings( settings );
            ASSERT_TRUE( rig.Call( "1", McpTestRequest( "1", "server/discover" ), response ) && -32022 == McpTestErrorCode( response ) );
            ASSERT_TRUE( 1 == SupportedCount( response ) );
            ASSERT_TRUE( rig.Call( "2", McpTestLegacyRequest( "2", "initialize", Initialize2025 ), response ) && McpTestResultAttr( response, "protocolVersion" ) == "2025-11-25" );
            ASSERT_TRUE( rig.Call( "3", McpTestLegacyRequest( "3", "ping" ), response ) && McpTestResultAttr( response, "resultType" ) == "<none>" );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

void
TestRegisteredRevision( void )
{
    GUCEF_TESTFW_TESTCASE( "Test: A registered revision is served beside the built in ones by a server that does nothing for it" )
        try
        {
            CRegisteredRevision registered( GUCEF_NEW CTestNextRevision() );
            CMcpTestRig rig;
            CORE::CDataNode response;

            // its own method, under its own version; the older revision does not have it
            ASSERT_TRUE( rig.Call( "1", RequestOfVersion( "1", "test/hello", NextVersion ), response ) && McpTestResultAttr( response, "hello" ) == NextVersion );
            ASSERT_TRUE( rig.Call( "2", RequestOfVersion( "2", "test/hello", "2026-07-28" ), response ) && -32601 == McpTestErrorCode( response ) );
            // what it inherits works under its version, and the older versions go on as they were
            ASSERT_TRUE( rig.Call( "3", RequestOfVersion( "3", "server/discover", NextVersion ), response ) && McpTestResultAttr( response, "resultType" ) == "complete" );
            ASSERT_TRUE( rig.Call( "4", McpTestRequest( "4", "server/discover" ), response ) && McpTestResultAttr( response, "resultType" ) == "complete" );
            ASSERT_TRUE( rig.Call( "5", RequestOfVersion( "5", "server/discover", "2050-01-01" ), response ) && -32022 == McpTestErrorCode( response ) );
            ASSERT_TRUE( 3 == SupportedCount( response ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A revision that is off by default is served only when the settings switch it on" )
        try
        {
            CRegisteredRevision registered( GUCEF_NEW CTestNextRevision( false ) );
            CMcpTestRig rig;
            CORE::CDataNode response;
            ASSERT_TRUE( rig.Call( "1", RequestOfVersion( "1", "test/hello", NextVersion ), response ) && -32022 == McpTestErrorCode( response ) );

            COM::CMcpServerSettings settings = rig.server->GetSettings();
            settings.m_protocolRevisions[ NextVersion ] = true;
            rig.SetSettings( settings );
            ASSERT_TRUE( rig.Call( "2", RequestOfVersion( "2", "test/hello", NextVersion ), response ) && McpTestResultAttr( response, "hello" ) == NextVersion );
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
PerformMcpRevisionTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "gucefCOM.McpRevisions" );

    TestRevisionRegistry();
    TestRevisionSwitches();
    TestRegisteredRevision();
}

/*-------------------------------------------------------------------------*/
