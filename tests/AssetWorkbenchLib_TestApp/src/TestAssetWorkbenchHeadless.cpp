/*
 *  AssetWorkbenchLib_TestApp: Test application for the asset workbench library (AssetWorkbenchLib)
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

#if defined( _WIN32 )
#include "gucef_test_unique.h"
#endif

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_MCP_RIG_H
#include "gucef_test_mcp_rig.h"
#define GUCEF_TEST_MCP_RIG_H
#endif /* GUCEF_TEST_MCP_RIG_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_CORE_CPROCESSPIPE_H
#include "gucefCORE_CProcessPipe.h"
#define GUCEF_CORE_CPROCESSPIPE_H
#endif /* GUCEF_CORE_CPROCESSPIPE_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef ASSETWORKBENCHLIB_H
#include "AssetWorkbenchLib.h"
#define ASSETWORKBENCHLIB_H
#endif /* ASSETWORKBENCHLIB_H ? */

#ifndef ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#include "AssetWorkbenchLib_CWorkbenchHeadlessHost.h"
#define ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHHEADLESSHOST_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */


#ifndef GUCEF_COMCORE_CCOMCOREGLOBAL_H
#include "gucefCOMCORE_CComCoreGlobal.h"
#define GUCEF_COMCORE_CCOMCOREGLOBAL_H
#endif /* GUCEF_COMCORE_CCOMCOREGLOBAL_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_TEST_TLS_SERVER_H
#include "gucef_test_tls_server.h"
#define GUCEF_TEST_TLS_SERVER_H
#endif /* GUCEF_TEST_TLS_SERVER_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "../../gucefASSETSTORE_TestApp/include/TestAssetPromptRecipe.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchHeadless.h"

/* near and far are macros of the Windows headers, undefine them so they can be used as identifiers */
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

typedef TESTFW::CTestMcpRig TRig;

/** The AssetWorkbench executable of the build: GUCEF_TEST_ASSETWORKBENCH_EXE, else next to the test program; empty when there is none */
CORE::CString
FindWorkbenchExecutable( void )
{
    CORE::CString path = TESTFW::GetEnvVar( "GUCEF_TEST_ASSETWORKBENCH_EXE" ).c_str();
    if ( path.IsNULLOrEmpty() )
        path = CORE::RelativePath( "$MODULEDIR$/AssetWorkbench" );
    return CORE::FileExists( path ) ? path : CORE::CString::Empty;
}

/** The workbench as a child process, MCP over its standard input and output; the output is read line by line */
class CHeadlessChild
{
    public:

    CORE::CProcess process;
    CORE::CString pending;
    UInt32 nextId;

    CHeadlessChild( void )
        : process()
        , pending()
        , nextId( 0 )
    {
    }

    ~CHeadlessChild()
    {
        Int32 exitCode = 0;
        if ( process.IsRunning() && !process.WaitForExit( 0, exitCode ) )
            process.Terminate( true, 5000 );
    }

    bool Send( const CORE::CString& line )
    {
        CORE::CProcessPipe* input = process.GetStdinPipe();
        if ( GUCEF_NULL == input )
            return false;
        const CORE::CString text = line + "\n";
        const UInt32 bytes = text.ByteSize() - 1;
        return bytes == input->Write( text.C_String(), 1, bytes );
    }

    /** The next line of the standard output; false when none came within the time or the output ended */
    bool ReadLine( CORE::CString& line, UInt64 deadlineMs )
    {
        CORE::CProcessPipe* output = process.GetStdoutPipe();
        if ( GUCEF_NULL == output )
            return false;
        for ( ;; )
        {
            const Int32 end = pending.HasChar( '\n' );
            if ( end >= 0 )
            {
                line = pending.SubstrToIndex( (UInt32) end, true );
                pending = pending.CutChars( (UInt32) end + 1, true );
                return true;
            }
            const UInt64 now = CWorkbenchToolRuntime::NowMs();
            if ( now >= deadlineMs )
                return false;
            const UInt64 left = deadlineMs - now;
            if ( !output->WaitForData( left > 200 ? 200 : (UInt32) left ) )
                continue;
            char buffer[ 4096 ];
            const UInt32 read = output->ReadSome( buffer, sizeof( buffer ) );
            if ( 0 == read )
                return false;
            pending.Append( buffer, read );
        }
    }

    /** A request (method and the members of its params as JSON text), and its response; false when none came in time */
    bool Request( const CORE::CString& method, const CORE::CString& params, CORE::CDataNode& response, UInt32 timeoutMs )
    {
        const CORE::CString idText = CORE::UInt32ToString( ++nextId );
        if ( !Send( TRig::MakeRequest( idText, method, params ) ) )
            return false;
        const UInt64 deadline = CWorkbenchToolRuntime::NowMs() + timeoutMs;
        CORE::CString line;
        while ( ReadLine( line, deadline ) )
        {
            CORE::CDataNode message;
            if ( !COM::CJsonRpcEndpoint::ParseJsonText( line, message ) )
                return false;
            if ( idText == message.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true ) )
            {
                response = message;
                return true;
            }
        }
        return false;
    }

    bool Call( const CORE::CString& tool, const CORE::CString& argumentsJson, CORE::CDataNode& response, UInt32 timeoutMs = 60000 )
    {
        return Request( "tools/call", "\"name\":\"" + tool + "\",\"arguments\":" + argumentsJson, response, timeoutMs );
    }

    /**
     *  Whether the prompts offered are exactly the expected ones (names in alphabetical order, separated by spaces) and
     *  every one of them names only listed tools with arguments their schemas take
     */
    bool CheckPrompts( const CORE::CString& expected, CORE::CString& problem )
    {
        CORE::CDataNode response;
        ASSETPROMPTTEST::TSchemaMap listedTools;
        if ( !Request( "tools/list", CORE::CString::Empty, response, 60000 ) || !ASSETPROMPTTEST::ReadToolList( response, listedTools ) )
        {
            problem = "no tool list";
            return false;
        }
        if ( !Request( "prompts/list", CORE::CString::Empty, response, 60000 ) )
        {
            problem = "no prompt list";
            return false;
        }
        const CORE::CString::StringSet prompts = ASSETPROMPTTEST::PromptNames( response );
        CORE::CString joined;
        for ( CORE::CString::StringSet::const_iterator p = prompts.begin(); p != prompts.end(); ++p )
            joined += ( joined.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( " " ) ) + *p;
        if ( joined != expected )
        {
            problem = "the prompts offered are: " + joined;
            return false;
        }
        CORE::CString::StringSet members;
        members.insert( "contentExposure" );
        members.insert( "unsavedRigEdits" );
        CORE::CString::StringMap samples;
        samples[ "\"<generator>\"" ] = "\"sway\"";
        samples[ "\"<length of the clip in seconds, a number>\"" ] = "1.5";
        for ( CORE::CString::StringSet::const_iterator p = prompts.begin(); p != prompts.end(); ++p )
        {
            const CORE::CString arguments = "check-and-fix-rig" == *p ? "{\"storeAssetId\":\"a1\"}" :
                                            "animate-model" == *p ? "{\"storeAssetId\":\"a1\",\"motion\":\"slither loop\"}" :
                                            "find-and-import" == *p ? "{\"need\":\"a keg\"}" : "{}";
            CORE::CString recipe, data;
            if ( !Request( "prompts/get", "\"name\":\"" + *p + "\",\"arguments\":" + arguments, response, 60000 ) || !ASSETPROMPTTEST::ReadPrompt( response, recipe, data ) )
            {
                problem = "no recipe of " + *p;
                return false;
            }
            if ( !ASSETPROMPTTEST::CheckRecipe( recipe, listedTools, members, samples, problem ) )
                return false;
        }
        return true;
    }
};

CORE::CString
Member( const CORE::CDataNode& response, const CORE::CString& path )
{
    const CORE::CDataNode* node = TRig::GetStructuredContent( response );
    CORE::CString::StringVector parts = path.ParseElements( '/', false );
    for ( size_t i=0; i+1<parts.size() && GUCEF_NULL != node; ++i )
        node = node->FindChild( parts[ i ] );
    return GUCEF_NULL == node || parts.empty() ? CORE::CString::Empty : node->GetAttributeValueOrChildValueByName( parts.back() ).AsString( CORE::CString::Empty, true );
}

}

/*-------------------------------------------------------------------------*/

static void
TestHeadlessOptions( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Headless host: --mcp takes stdio, tcp and tcp:<port> only; --mcp-groups takes the groups of the tools or none (session, rig and anim by default); the idle pulse is 10 per second" )
    try
    {
        CORE::CString transport;
        UInt16 port = 1;
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseTransport( "stdio", transport, port ) && "stdio" == transport && 0 == port );
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseTransport( "tcp", transport, port ) && "tcp" == transport && 0 == port );
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseTransport( "tcp:47411", transport, port ) && "tcp" == transport && 47411 == port );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "tcp:", transport, port ) );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "tcp:70000", transport, port ) );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "tcp:12a", transport, port ) );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "http", transport, port ) );
        CORE::CString::StringSet groups;
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseGroups( "session, rig", groups ) && 2 == groups.size() );
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseGroups( "session,rig,anim", groups ) && 3 == groups.size() );
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseGroups( "session,rig,anim,publish", groups ) && 4 == groups.size() && groups.end() != groups.find( "publish" ) );
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseGroups( "none", groups ) && groups.empty() );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseGroups( "session,delete", groups ) );
        CWorkbenchHeadlessHost::SSettings settings;
        ASSERT_TRUE( 10 == settings.idlePulseHz && 3 == settings.groups.size() && settings.groups.end() == settings.groups.find( "publish" ) && "stdio" == settings.transport );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHeadlessProcess( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Headless host: the real AssetWorkbench --headless --mcp stdio as a child process, with no display: it lists the session tools, "
                           "session_info says host headless with the model of --open shown, rig_inspect reads its bones, and the process ends with 0 when "
                           "its standard input closes" )
    try
    {
        const CORE::CString executable = FindWorkbenchExecutable();
        if ( executable.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( "there is no AssetWorkbench executable next to the test program and GUCEF_TEST_ASSETWORKBENCH_EXE names none" );

        // a settings file of its own: the store, the credentials and the thumbnails of the run stay in the folder of the test
        const CORE::CString dir = MakeCleanTestDir( "headless_process" );
        ASSERT_TRUE( WriteTestFile( dir + "/model/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/model/checker.png", 8, 8 ) );
        ASSERT_TRUE( CORE::CreateDirs( dir + "/store" ) && CORE::CreateDirs( dir + "/auth" ) );
        const CORE::CString config =
            "{ \"AssetWorkbench\": { \"RemoteLanDiscovery\": false, \"RemoteConnectAtStart\": false, \"RemoteReconnect\": false },"
            "  \"AssetSources\": { \"credentialFolder\": \"" + dir + "/auth\", \"primaryStore\": { \"locations\": [ { \"locationId\": \"local\","
            " \"name\": \"Default\", \"vfsRoot\": \"local-assetstore/local\", \"fileSystemPath\": \"" + dir + "/store/\", \"writeable\": true } ] } } }";
        ASSERT_TRUE( WriteTestFile( dir + "/AssetWorkbench.json", config ) );

        CORE::CProcess::TStringVector args;
        args.push_back( "--headless" );
        args.push_back( "--mcp" );
        args.push_back( "stdio" );
        args.push_back( "--config" );
        args.push_back( dir + "/AssetWorkbench.json" );
        args.push_back( "--log" );
        args.push_back( dir + "/workbench.log" );
        args.push_back( "--thumbnail-cache" );
        args.push_back( dir + "/thumbnails" );
        args.push_back( "--state-dir" );
        args.push_back( dir + "/state" );
        args.push_back( "--mount" );
        args.push_back( "hltest=" + dir + "/model" );
        args.push_back( "--open" );
        args.push_back( "hltest/model.gltf" );
        args.push_back( "--mode" );
        args.push_back( "rigging" );
        // no display: nothing the child does can show a window
        CORE::CProcess::TStringMap environment;
        environment[ "DISPLAY" ] = "";
        environment[ "WAYLAND_DISPLAY" ] = "";
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
        CHeadlessChild child;
        ASSERT_TRUE( child.process.LaunchWithPipes( executable, args, true, true, false, dir, environment ) );

        CORE::CDataNode response;
        ASSERT_TRUE( child.Request( "tools/list", CORE::CString::Empty, response, 120000 ) && GUCEF_NULL != TRig::GetResult( response ) );
        CORE::CString::StringSet names;
        // the assertions go on after a failure: a request without a result has no tools
        const CORE::CDataNode* tools = GUCEF_NULL != TRig::GetResult( response ) ? TRig::GetResult( response )->FindChild( "tools" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != tools );
        if ( GUCEF_NULL != tools )
            for ( CORE::CDataNode::const_iterator i = tools->ConstBegin(); i != tools->ConstEnd(); ++i )
                names.insert( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() );
        ASSERT_TRUE( names.end() != names.find( "session_info" ) && names.end() != names.find( "rig_inspect" ) && names.end() != names.find( "rig_edit" ) );
        ASSERT_TRUE( names.end() != names.find( "clip_generate" ) && names.end() != names.find( "rig_mapping_set" ) );

        // the model of --open is shown once it loaded
        bool open = false;
        for ( UInt32 i=0; i<120 && !open; ++i )
        {
            ASSERT_TRUE( child.Call( "session_info", "{}", response ) && !TRig::IsToolError( response ) );
            ASSERT_TRUE( "headless" == Member( response, "host" ) );
            open = "true" == Member( response, "asset/open" ) && "false" == Member( response, "asset/busy" );
            if ( !open )
                MT::ThreadDelay( 250 );
        }
        ASSERT_TRUE( open );
        ASSERT_TRUE( 0 <= Member( response, "session/openAsset/assetPath" ).HasSubstr( "model.gltf", true ) );

        ASSERT_TRUE( child.Call( "rig_inspect", "{\"limit\":8}", response, 120000 ) && !TRig::IsToolError( response ) );
        ASSERT_TRUE( CORE::StringToUInt32( Member( response, "boneCount" ), 0 ) >= 2 );
        const CORE::CDataNode* content = TRig::GetStructuredContent( response );
        const CORE::CDataNode* bones = GUCEF_NULL == content ? GUCEF_NULL : content->FindChild( "bones" );
        bool hasBone1 = false;
        if ( GUCEF_NULL != bones )
            for ( CORE::CDataNode::const_iterator b = bones->ConstBegin(); b != bones->ConstEnd(); ++b )
                hasBone1 = hasBone1 || "Bone1" == (*b)->GetAttributeValueOrChildValueByName( "name" ).AsString();
        ASSERT_TRUE( hasBone1 );

        CORE::CString problem;
        const bool prompted = child.CheckPrompts( "animate-model check-and-fix-rig find-and-import", problem );
        if ( !prompted )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestHeadlessProcess: " << problem );
        }
        ASSERT_TRUE( prompted );

        // the end of the input ends the process
        child.process.CloseStdinPipe();
        Int32 exitCode = -1;
        ASSERT_TRUE( child.process.WaitForExit( 60000, exitCode ) );
        ASSERT_TRUE( 0 == exitCode );

        // --mcp-profile anim: the session tools of that profile only, a rig write tool is unknown with the profile that has it
        args.push_back( "--mcp-profile" );
        args.push_back( "anim" );
        CHeadlessChild profiled;
        ASSERT_TRUE( profiled.process.LaunchWithPipes( executable, args, true, true, false, dir, environment ) );
        ASSERT_TRUE( profiled.Request( "tools/list", CORE::CString::Empty, response, 120000 ) && GUCEF_NULL != TRig::GetResult( response ) );
        names.clear();
        tools = GUCEF_NULL != TRig::GetResult( response ) ? TRig::GetResult( response )->FindChild( "tools" ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != tools );
        if ( GUCEF_NULL != tools )
            for ( CORE::CDataNode::const_iterator i = tools->ConstBegin(); i != tools->ConstEnd(); ++i )
                names.insert( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() );
        ASSERT_TRUE( names.end() != names.find( "clip_edit" ) && names.end() != names.find( "rig_mapping_set" ) && names.end() == names.find( "rig_edit" ) );
        for ( CORE::CString::StringSet::const_iterator n = names.begin(); n != names.end(); ++n )
            ASSERT_TRUE( ASSETSTORE::CAssetToolsProfile::Contains( "anim", *n ) );
        ASSERT_TRUE( profiled.Call( "rig_edit", "{}", response ) && -32602 == TRig::GetErrorCode( response ) );
        const CORE::CDataNode* error = response.FindChild( "error" );
        ASSERT_TRUE( GUCEF_NULL != error && 0 <= error->GetAttributeValueOrChildValueByName( "message" ).AsString().HasSubstr( "it is in the profile rig" ) );
        const bool profiledPrompted = profiled.CheckPrompts( "animate-model", problem );
        if ( !profiledPrompted )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestHeadlessProcess: profile anim: " << problem );
        }
        ASSERT_TRUE( profiledPrompted );
        profiled.process.CloseStdinPipe();
        exitCode = -1;
        ASSERT_TRUE( profiled.process.WaitForExit( 60000, exitCode ) );
        ASSERT_TRUE( 0 == exitCode );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestHeadlessHttpsOptions( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Headless host over HTTPS: --mcp takes https and https:<port>; https has a certificate and a key, the TLS, address and host options "
                           "go with https only, another address than a loopback one needs host names" )
    try
    {
        CORE::CString transport;
        UInt16 port = 1;
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseTransport( "https", transport, port ) && "https" == transport && 0 == port );
        ASSERT_TRUE( CWorkbenchHeadlessHost::ParseTransport( "https:47412", transport, port ) && "https" == transport && 47412 == port );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "https:", transport, port ) );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "https:65536", transport, port ) );
        ASSERT_FALSE( CWorkbenchHeadlessHost::ParseTransport( "http:80", transport, port ) );

        CORE::CString problem;
        CWorkbenchHeadlessHost::SSettings plain;
        plain.transport = "tcp";
        ASSERT_TRUE( CWorkbenchHeadlessHost::CheckTransportSettings( plain, problem ) );
        // nothing of HTTPS goes with a transport without TLS, the address least of all
        plain.bindAddress = "0.0.0.0";
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( plain, problem ) );
        plain.transport = "stdio";
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( plain, problem ) );

        CWorkbenchHeadlessHost::SSettings https;
        https.transport = "https";
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );
        https.tlsCertificateFile = "server.crt";
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );
        ASSERT_TRUE( 0 <= problem.HasSubstr( "not served without TLS", true ) );
        https.tlsKeyFile = "server.key";
        ASSERT_TRUE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );
        https.bindAddress = "not-an-address";
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );
        https.bindAddress = "0.0.0.0";
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );
        ASSERT_TRUE( 0 <= problem.HasSubstr( "--mcp-allowed-host", true ) );
        https.allowedHosts.push_back( "workbench.lan:443" );
        ASSERT_FALSE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );
        https.allowedHosts[ 0 ] = "workbench.lan";
        ASSERT_TRUE( CWorkbenchHeadlessHost::CheckTransportSettings( https, problem ) );

    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** One JSON-RPC message to an MCP endpoint over HTTP(S); the status code, 0 without a response. 'message' is the answer */
Int32
PostMcp( const CORE::CString& url, const CORE::CString& caFile, const CORE::CString& token, const CORE::CString& body, CORE::CDataNode& message )
{
    WEB::CHttpRequestData request;
    if ( !request.SetUrl( url ) )
        return 0;
    request.requestType = "POST";
    request.contentRepresentation = "application/json";
    request.resourceRepresentations.push_back( "application/json" );
    request.resourceRepresentations.push_back( "text/event-stream" );
    if ( !token.IsNULLOrEmpty() )
        request.otherHeaders[ "Authorization" ] = "Bearer " + token;
    request.otherHeaders[ "MCP-Protocol-Version" ] = "2025-11-25";
    request.content.CopyFrom( body.ByteSize() - 1, body.C_String() );

    WEB::CHttpClientRequestOptions options;
    options.caBundlePath = caFile;
    options.connectTimeoutInMs = 10000;
    options.totalTimeoutInMs = 60000;
    WEB::CHTTPClient client;
    WEB::CHttpResponseData response;
    if ( !client.Execute( request, options, response ) )
        return 0;
    if ( response.content.GetDataSize() > 0 )
    {
        CORE::CString text( static_cast< const char* >( response.content.GetConstBufferPtr() ), response.content.GetDataSize() );
        const Int32 data = text.HasSubstr( "data:", true );
        if ( data >= 0 && 0 != text.HasSubstr( "{", true ) )
        {
            text = text.CutChars( (UInt32) data + 5, true );
            const Int32 end = text.HasChar( '\n' );
            if ( end >= 0 )
                text = text.SubstrToIndex( (UInt32) end, true );
        }
        COM::CJsonRpcEndpoint::ParseJsonText( text, message );
    }
    return response.statusCode;
}

/** The names of the tools of a tools/list answer */
CORE::CString::StringSet
ToolNamesOf( const CORE::CDataNode& message )
{
    CORE::CString::StringSet names;
    const CORE::CDataNode* result = message.FindChild( "result" );
    const CORE::CDataNode* tools = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "tools" );
    if ( GUCEF_NULL != tools )
        for ( CORE::CDataNode::const_iterator i = tools->ConstBegin(); i != tools->ConstEnd(); ++i )
            names.insert( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() );
    return names;
}

CORE::CString
ReadWholeText( const CORE::CString& path )
{
    CORE::CDynamicBuffer content;
    if ( !content.LoadContentFromFile( path ) || 0 == content.GetDataSize() )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( content.GetConstBufferPtr() ), content.GetDataSize() );
}

}

/*-------------------------------------------------------------------------*/

static void
TestHeadlessHttpsProcess( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Headless host over HTTPS: the real AssetWorkbench --headless --mcp https writes an endpoint file and an owner-only token and "
                           "serves MCP to a client that trusts its authority and gives the token, on 127.0.0.1; without or with a wrong token, an untrusted "
                           "authority or plain HTTP there is nothing; the token is in no log; options that would serve without TLS end with exit code 2" )
    try
    {
        const CORE::CString executable = FindWorkbenchExecutable();
        if ( executable.IsNULLOrEmpty() )
            GUCEF_TESTFW_SKIP( "there is no AssetWorkbench executable next to the test program and GUCEF_TEST_ASSETWORKBENCH_EXE names none" );
        GUCEF_TESTFW_SKIP_IF( !TESTFW::CTlsTestCerts::IsToolAvailable(), "the openssl command line tool is not available" );
        CORE::CString whyNoTls;
        GUCEF_TESTFW_SKIP_IF( !COMCORE::CComCoreGlobal::Instance()->GetTlsProviderRegistry().IsAnyAvailable( whyNoTls ), "this system has no TLS provider" );
        TESTFW::CTlsTestCerts certs;
        GUCEF_TESTFW_SKIP_IF( !certs.IsReady(), "the test certificates could not be made" );

        const CORE::CString dir = MakeCleanTestDir( "headless_https" );
        ASSERT_TRUE( CORE::CreateDirs( dir + "/store" ) && CORE::CreateDirs( dir + "/auth" ) );
        const CORE::CString config =
            "{ \"AssetWorkbench\": { \"RemoteLanDiscovery\": false, \"RemoteConnectAtStart\": false, \"RemoteReconnect\": false },"
            "  \"AssetSources\": { \"credentialFolder\": \"" + dir + "/auth\", \"primaryStore\": { \"locations\": [ { \"locationId\": \"local\","
            " \"name\": \"Default\", \"vfsRoot\": \"local-assetstore/local\", \"fileSystemPath\": \"" + dir + "/store/\", \"writeable\": true } ] } } }";
        ASSERT_TRUE( WriteTestFile( dir + "/AssetWorkbench.json", config ) );
        CORE::CProcess::TStringMap environment;
        environment[ "DISPLAY" ] = "";
        environment[ "WAYLAND_DISPLAY" ] = "";
        environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";

        CORE::CProcess::TStringVector common;
        common.push_back( "--headless" );
        common.push_back( "--config" );
        common.push_back( dir + "/AssetWorkbench.json" );
        common.push_back( "--thumbnail-cache" );
        common.push_back( dir + "/thumbnails" );
        common.push_back( "--state-dir" );
        common.push_back( dir + "/state" );

        // refused before anything is served: https without a certificate, tcp beyond loopback, https beyond loopback without a host name
        const char* const refused[][ 7 ] =
        {
            { "--mcp", "https", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL, GUCEF_NULL },
            { "--mcp", "tcp", "--mcp-bind", "0.0.0.0", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL },
            { "--mcp", "https", "--mcp-bind", "0.0.0.0", GUCEF_NULL, GUCEF_NULL, GUCEF_NULL }
        };
        for ( UInt32 r=0; r<3; ++r )
        {
            CORE::CProcess::TStringVector args = common;
            for ( UInt32 a=0; a<7 && GUCEF_NULL != refused[ r ][ a ]; ++a )
                args.push_back( refused[ r ][ a ] );
            if ( 2 == r )
            {
                args.push_back( "--mcp-tls-cert" );
                args.push_back( certs.GetPath( "good.crt" ) );
                args.push_back( "--mcp-tls-key" );
                args.push_back( certs.GetPath( "good.key" ) );
            }
            CHeadlessChild child;
            ASSERT_TRUE( child.process.LaunchWithPipes( executable, args, true, true, false, dir, environment ) );
            Int32 exitCode = -1;
            ASSERT_TRUE( child.process.WaitForExit( 60000, exitCode ) );
            ASSERT_TRUE( 2 == exitCode );
        }

        CORE::CProcess::TStringVector args = common;
        args.push_back( "--mcp" );
        args.push_back( "https" );
        args.push_back( "--mcp-tls-cert" );
        args.push_back( certs.GetPath( "good.crt" ) );
        args.push_back( "--mcp-tls-key" );
        args.push_back( certs.GetPath( "good.key" ) );
        args.push_back( "--mcp-tls-ca" );
        args.push_back( certs.GetPath( "ca.crt" ) );
        args.push_back( "--mcp-profile" );
        args.push_back( "rig" );
        args.push_back( "--mcp-groups" );
        args.push_back( "session" );
        args.push_back( "--log" );
        args.push_back( dir + "/workbench.log" );
        CHeadlessChild child;
        ASSERT_TRUE( child.process.LaunchWithPipes( executable, args, true, true, false, dir, environment ) );

        const CORE::CString endpointFile = dir + "/state/mcp-endpoint.json";
        CORE::CDataNode endpoint;
        for ( UInt32 i=0; i<600 && !( CORE::FileExists( endpointFile ) && COM::CJsonRpcEndpoint::ParseJsonText( ReadWholeText( endpointFile ), endpoint ) ); ++i )
            MT::ThreadDelay( 200 );
        ASSERT_TRUE( "https" == endpoint.GetAttributeValueOrChildValueByName( "transport" ).AsString() );
        const CORE::CString url = endpoint.GetAttributeValueOrChildValueByName( "url" ).AsString();
        ASSERT_TRUE( 0 == url.HasSubstr( "https://127.0.0.1:", true ) && 0 <= url.HasSubstr( "/mcp", true ) );

        // read only when the file is the user's own and nobody else can access it
        CORE::CDynamicBuffer tokenContent;
        CORE::CString tokenProblem;
        ASSERT_TRUE( CORE::ReadOwnerOnlyFile( dir + "/state/mcp-token", tokenContent, tokenProblem ) );
        const CORE::CString token = CORE::CString( static_cast< const char* >( tokenContent.GetConstBufferPtr() ), tokenContent.GetDataSize() ).Trim( true ).Trim( false );
        ASSERT_TRUE( token.Length() >= 32 );

        const CORE::CString initialize = "{\"jsonrpc\":\"2.0\",\"id\":1,\"method\":\"initialize\",\"params\":{\"protocolVersion\":\"2025-11-25\","
                                         "\"capabilities\":{},\"clientInfo\":{\"name\":\"test\",\"version\":\"1\"}}}";
        const CORE::CString ca = certs.GetPath( "ca.crt" );
        CORE::CDataNode message;
        ASSERT_TRUE( 200 == PostMcp( url, ca, token, initialize, message ) && GUCEF_NULL != message.FindChild( "result" ) );
        ASSERT_TRUE( 200 == PostMcp( url, ca, token, "{\"jsonrpc\":\"2.0\",\"id\":2,\"method\":\"tools/list\",\"params\":{}}", message ) );
        const CORE::CString::StringSet names = ToolNamesOf( message );
        // the group session only: the read tools of the profile and asset_open, no rig write
        ASSERT_TRUE( names.end() != names.find( "rig_check" ) && names.end() != names.find( "asset_open" ) && names.end() == names.find( "rig_edit" ) );

        CORE::CDataNode nothing;
        ASSERT_TRUE( 401 == PostMcp( url, ca, CORE::CString::Empty, initialize, nothing ) );
        ASSERT_TRUE( 401 == PostMcp( url, ca, "not-the-token-of-this-server", initialize, nothing ) );
        ASSERT_TRUE( 200 != PostMcp( url, certs.GetPath( "other_ca.crt" ), token, initialize, nothing ) );
        ASSERT_TRUE( 200 != PostMcp( "http://" + url.CutChars( 8, true ), CORE::CString::Empty, token, initialize, nothing ) );

        ASSERT_TRUE( child.process.Terminate( true, 60000 ) );
        Int32 exitCode = -1;
        ASSERT_TRUE( child.process.WaitForExit( 60000, exitCode ) );
        #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )
        ASSERT_TRUE( 0 == exitCode );
        ASSERT_FALSE( CORE::FileExists( dir + "/state/mcp-endpoint.json" ) );
        #endif
        const CORE::CString log = ReadWholeText( dir + "/workbench.log" );
        ASSERT_TRUE( 0 <= log.HasSubstr( "Serving MCP over https", true ) );
        ASSERT_TRUE( 0 > log.HasSubstr( token, true ) );
        ASSERT_TRUE( 0 > ReadWholeText( dir + "/state/audit/mcp/audit.jsonl" ).HasSubstr( token, true ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchHeadlessTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Headless" );

    TestHeadlessOptions();
    TestHeadlessProcess();
    TestHeadlessHttpsOptions();
    TestHeadlessHttpsProcess();
}

/*-------------------------------------------------------------------------*/
