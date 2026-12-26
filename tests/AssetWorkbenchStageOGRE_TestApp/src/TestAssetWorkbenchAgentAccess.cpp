/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_MCP_RIG_H
#include "gucef_test_mcp_rig.h"
#define GUCEF_TEST_MCP_RIG_H
#endif /* GUCEF_TEST_MCP_RIG_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_COM_CJSONRPCENDPOINT_H
#include "gucefCOM_CJsonRpcEndpoint.h"
#define GUCEF_COM_CJSONRPCENDPOINT_H
#endif /* GUCEF_COM_CJSONRPCENDPOINT_H ? */

#ifndef GUCEF_COM_CMCPCLIENT_H
#include "gucefCOM_CMcpClient.h"
#define GUCEF_COM_CMCPCLIENT_H
#endif /* GUCEF_COM_CMCPCLIENT_H ? */

#ifndef GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#include "gucefWEB_CIMcpHttpAuthenticator.h"
#define GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H
#endif /* GUCEF_WEB_CIMCPHTTPAUTHENTICATOR_H ? */

#include "gucefGUI_CLayoutLint.h"
#include "gucefGUI_CSecretInput.h"
#include "gucefGUI_CStatusStripForm.h"

#include "AssetWorkbenchLib.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CIAssetCooker.h"
#include "AssetConverterLib_CAssetScene.h"
#include "gucefASSETSTORE_CAssetFileSet.h"
#include "gucefASSETSTORE_CAssetLicence.h"
#include "gucefASSETSTORE_CAssetRecord.h"
#include "gucefASSETSTORE_CAssetServiceDocument.h"
#include "gucefASSETSTORE_CAssetServiceInfo.h"
#include "gucefASSETSTORE_CAssetServiceOperations.h"

#include "AssetConverterLib_CCanonicalJson.h"
#include "AssetConverterLib_CPackProject.h"
#include "AssetWorkbenchLib_CPackProjectSession.h"
#include "AssetWorkbenchLib_CPackWorkspace.h"
#include "AssetWorkbenchLib_CWorkbenchAgentAccess.h"
#include "AssetWorkbenchLib_CWorkbenchAgentActivityForm.h"
#include "AssetWorkbenchLib_CWorkbenchAgentConfirmForm.h"
#include "AssetWorkbenchLib_CWorkbenchGeneralSettingsForm.h"
#include "AssetWorkbenchLib_CWorkbenchSettingsLayer.h"
#include "gucefGUI_CPathFieldForm.h"
#include "AssetWorkbenchLib_CWorkbenchPreferences.h"
#include "AssetWorkbenchLib_CWorkbenchTooltips.h"
#include "AssetWorkbenchLib_CAnimatorWorkspace.h"
#include "AssetWorkbenchLib_CWorkbenchAnimation.h"
#include "gucefGUI_CTimelineForm.h"

#include "../../gucefWEB_TestApp/include/TestHttpRawClient.h"
#include "../../gucefASSETSTORE_TestApp/include/TestAssetPromptRecipe.h"

#include "TestFakeAssetStoreService.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchAgentAccess.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

static const UInt32 g_agentSizes[][ 2 ] = { { 1280, 720 }, { 1600, 900 }, { 3440, 1440 } };
static const UInt32 g_agentSizeCount = 3;

static CORE::CString
AgentMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avagent";
}

static CORE::CString
AgentModelPath( void )
{
    return "/" + AgentMount() + "/model.gltf";
}

class CAgentTubeImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "agenttube"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& ) const { return 0 <= vfsPath.HasSubstr( "model.gltf", false ); }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& )
    {
        BuildTestTubeScene( out, true );
        return true;
    }
};

class CAgentRigCooker : public ASSETCONVERTER::CIAssetCooker
{
    public:

    UInt32 builds;

    CAgentRigCooker( void ) : builds( 0 ) {}
    virtual CORE::CString GetTargetName( void ) const { return "ogre"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool Cook( const CORE::CString&, const CORE::CString&, const ASSETCONVERTER::CCookSettings&, ASSETCONVERTER::CConversionReport& ) { return false; }
    virtual bool BuildInMemory( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built, ASSETCONVERTER::CConversionReport& )
    {
        ++builds;
        return BuildTestOgreModel( scene, "agenttest/" + options.GetAttributeValue( "name" ).AsString() + "/" + CORE::UInt32ToString( builds ), built );
    }
    virtual void ReleaseInMemory( const CORE::CDataNode& built )
    {
        ReleaseTestOgreModel( built );
    }
};

class CAgentPluginScope
{
    public:

    bool registered;

    CAgentPluginScope( void )
        : registered( false )
    {
        ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            return;
        registered = registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CAgentTubeImporter() ) ) &&
                     registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( GUCEF_NEW CAgentRigCooker() ) );
    }

    ~CAgentPluginScope()
    {
        if ( !registered )
            return;
        ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        registry.UnregisterImporter( "agenttube" );
        registry.UnregisterCooker( "ogre" );
    }

    private:

    CAgentPluginScope( const CAgentPluginScope& src );
    CAgentPluginScope& operator=( const CAgentPluginScope& src );
};

/** The workbench in the window of the tests with the test model and its agent access, pumped as the application pumps it */
class CAgentFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CWorkbenchAgentAccess* access;
    ASSETSTORETEST::CFakeAssetStoreService* fake;
    ASSETSTORE::TAssetStoreServicePtr service;
    IMAGE::TPixelMapPtr pixels;
    CORE::CString stateDir;
    bool ready;

    CAgentFixture( const CORE::CString& name, UInt32 inboxWaitMs = 2000, UInt32 confirmTimeoutMs = 240000 )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , access( GUCEF_NULL )
        , fake( GUCEF_NULL )
        , service()
        , pixels()
        , stateDir()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        const CORE::CString dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !mounter.Mount( AgentMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        if ( !shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) ) )
            return;
        stateDir = MakeCleanTestDir( name + "_state" );
        CWorkbenchAgentAccess::SOptions options;
        options.stateDir = stateDir;
        options.inboxWaitMs = inboxWaitMs;
        options.confirmTimeoutMs = confirmTimeoutMs;
        options.userActiveMs = 2000;
        access = GUCEF_NEW CWorkbenchAgentAccess( *shell, options );
        ready = true;
    }

    ~CAgentFixture()
    {
        if ( GUCEF_NULL != access )
        {
            access->Shutdown();
            GUCEF_DELETE access;
        }
        if ( GUCEF_NULL != shell )
        {
            if ( shell->GetRigEditSession().IsActive() )
                shell->StopJointEdit( false );
            shell->CloseAsset();
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        service.Unlink();
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    void Turn( void )
    {
        CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
        shell->Update( 5 );
        window->RenderFrame( &pixels );
        access->Update();
    }

    void Frames( UInt32 count )
    {
        for ( UInt32 i=0; i<count; ++i )
            Turn();
    }

    void Wait( UInt32 durationMs )
    {
        const UInt64 start = MT::PrecisionTickCount();
        while ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < durationMs )
        {
            Turn();
            MT::PrecisionDelay( 5 );
        }
    }

    bool WaitForQuestion( UInt32 timeoutMs = 20000 )
    {
        const UInt64 start = MT::PrecisionTickCount();
        while ( !access->GetConfirmForm()->IsOpen() )
        {
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > timeoutMs )
                return false;
            Turn();
        }
        Frames( 2 );
        return true;
    }

    bool WaitForHeld( UInt32 count, UInt32 timeoutMs = 10000 )
    {
        const UInt64 start = MT::PrecisionTickCount();
        while ( access->GetHeldCount() < count )
        {
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > timeoutMs )
                return false;
            Turn();
        }
        return true;
    }

    /** A click of the left button in the middle of a widget, as the person does it */
    bool Click( GUI::CWidget* widget )
    {
        if ( GUCEF_NULL == widget || !widget->IsEffectivelyVisible() || widget->GetRect().IsEmpty() )
            return false;
        const GUI::CRect rect = widget->GetRect();
        context->InjectMouseMove( rect.left + rect.width / 2, rect.top + rect.height / 2 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        context->InjectMouseMove( -100, -100 );
        Frames( 2 );
        return true;
    }

    bool Answer( bool allow )
    {
        return Click( access->GetConfirmForm()->GetWidget( allow ? "Allow" : "Deny" ) );
    }

    GUI::CStatusStripForm* Strip( void ) const
    {
        return shell->GetFrame()->GetStatusStrip();
    }

    CORE::CString CellText( void ) const
    {
        return Strip()->GetCellText( CWorkbenchShell::StatusCellAgent );
    }

    CORE::CString CellBadge( void ) const
    {
        return Strip()->GetCellBadge( CWorkbenchShell::StatusCellAgent );
    }

    bool SetMode( const CORE::CString& mode )
    {
        CWorkbenchAutomation automation( *shell );
        CORE::CString message;
        const bool ok = CWorkbenchAutomationResult::IsSuccess( automation.SetMode( mode, message ) );
        Frames( 3 );
        return ok;
    }

    /** The person opens the test model and goes to the rigging mode */
    bool OpenModelInRigging( void )
    {
        CRigEditSession::SPlace place;
        if ( !shell->GetRigEditPlace( AgentModelPath(), place ) )
            return false;
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );
        if ( !shell->OpenAsset( AgentModelPath() ) )
            return false;
        const UInt64 start = MT::PrecisionTickCount();
        while ( shell->IsBusy() && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 30000 )
            Turn();
        return SetMode( CRiggingWorkspace::WorkspaceId );
    }

    CWorkbenchAgentAccessSettings Settings( const CORE::CString& transport, const CORE::CString& confirmWrites ) const
    {
        CWorkbenchAgentAccessSettings settings;
        settings.enabled = true;
        settings.transport = transport;
        settings.confirmWrites = confirmWrites;
        return settings;
    }

    /** The token of the endpoint. It is compared and sent, never logged */
    CORE::CString ReadToken( void ) const
    {
        CORE::CDynamicBuffer content;
        CORE::CString problem;
        if ( !CORE::ReadOwnerOnlyFile( access->GetTokenFile(), content, problem ) )
            return CORE::CString::Empty;
        return WEB::CIMcpHttpAuthenticator::GetTokenOfFileContent( content );
    }

    /** A store service whose asset "a1" of the pack "pk1" is the model */
    void InjectService( void )
    {
        fake = GUCEF_NEW ASSETSTORETEST::CFakeAssetStoreService();
        fake->SetInProcess( true );
        service = ASSETSTORE::TAssetStoreServicePtr( CORE::CTSharedPtr< ASSETSTORE::CIAssetStoreService, MT::CMutex >( fake ) );

        ASSETSTORE::CAssetFileSet files;
        files.assetId = "a1";
        files.packId = "pk1";
        files.mainVfsPath = AgentModelPath();
        files.mainStatus = ASSETSTORE::ASSETSTORE_STATUS_OK;
        files.convertedStatus = ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND;
        fake->SetAnswer( ASSETSTORE::CAssetServiceOperations::GetAssetFileSet, ASSETSTORE::ASSETSTORE_STATUS_OK, &files );
        ASSETSTORE::CAssetRecord asset;
        asset.m_assetId = "a1";
        asset.m_packId = "pk1";
        fake->SetAnswer( ASSETSTORE::CAssetServiceOperations::GetAsset, ASSETSTORE::ASSETSTORE_STATUS_OK, &asset );
        ASSETSTORE::CAssetLicence licence;
        licence.m_licenceClass = "owned";
        fake->SetAnswer( ASSETSTORE::CAssetServiceOperations::GetLicence, ASSETSTORE::ASSETSTORE_STATUS_OK, &licence );
        ASSETSTORE::CAssetServiceInfo info;
        info.hasOperations = true;
        info.operations.insert( ASSETSTORE::CAssetServiceOperations::SetAssetTags );
        fake->SetAnswer( ASSETSTORE::CAssetServiceOperations::GetServiceInfo, ASSETSTORE::ASSETSTORE_STATUS_OK, &info );
        ASSETSTORE::CAssetServiceDocument tagged;
        fake->SetAnswer( ASSETSTORE::CAssetServiceOperations::SetAssetTags, ASSETSTORE::ASSETSTORE_STATUS_OK, &tagged );

        access->GetMcpHost()->SetService( service );
    }

    private:

    CAgentFixture( const CAgentFixture& src );
    CAgentFixture& operator=( const CAgentFixture& src );
};

static CORE::CString
Attr( const CORE::CDataNode& response, const CORE::CString& path )
{
    const CORE::CDataNode* node = TRig::GetStructuredContent( response );
    const CORE::CString::StringVector parts = path.ParseElements( '/', false );
    for ( size_t i=0; i+1<parts.size() && GUCEF_NULL != node; ++i )
        node = node->FindChild( parts[ i ] );
    return GUCEF_NULL == node || parts.empty() ? CORE::CString::Empty : node->GetAttributeValueOrChildValueByName( parts.back() ).AsString( CORE::CString::Empty, true );
}

static CORE::CString
ErrorCode( const CORE::CDataNode& response )
{
    return Attr( response, "error/code" );
}

static bool
ErrorSays( const CORE::CDataNode& response, const CORE::CString& words )
{
    return Attr( response, "error/message" ).HasSubstr( words, true ) >= 0;
}

static bool
Succeeded( const CORE::CDataNode& response )
{
    return GUCEF_NULL != TRig::GetResult( response ) && !TRig::IsToolError( response );
}

static void
GetToolNames( const CORE::CDataNode& response, CORE::CString::StringSet& names )
{
    names.clear();
    const CORE::CDataNode* result = TRig::GetResult( response );
    const CORE::CDataNode* list = GUCEF_NULL == result ? GUCEF_NULL : result->FindChild( "tools" );
    if ( GUCEF_NULL != list )
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i )
            names.insert( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() );
}

/** What a refused call says, for the reader of the log */
static void
Note( const CORE::CString& tool, const CORE::CDataNode& response )
{
    const CORE::CString code = ErrorCode( response );
    if ( !code.IsNULLOrEmpty() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestWorkbenchAgentAccess: " << tool << " answered " << code << ": " << Attr( response, "error/message" ) );
    }
    else
    if ( 0 != TRig::GetErrorCode( response ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestWorkbenchAgentAccess: " << tool << " answered the protocol error " << TRig::GetErrorCode( response ) << ": " << Attr( response, "error/message" ) );
    }
}

/** An agent on one TCP connection: JSON lines, the token in the _meta of every message */
class CAgentTcpClient
{
    public:

    CTestHttpRawClient socket;
    CORE::CString token;
    CORE::CString name;
    UInt32 nextId;

    CAgentTcpClient( void ) : socket(), token(), name(), nextId( 0 ) {}

    CORE::CString Meta( void ) const
    {
        return "\"_meta\":{\"com.vanvelzensoftware.gucef/authToken\":\"" + token + "\"}";
    }

    CORE::CString Send( const CORE::CString& method, const CORE::CString& params )
    {
        const CORE::CString id = CORE::UInt32ToString( ++nextId );
        socket.Send( "{\"jsonrpc\":\"2.0\",\"id\":" + id + ",\"method\":\"" + method + "\",\"params\":{" + params +
                     ( params.IsNULLOrEmpty() ? "" : "," ) + Meta() + "}}\n", 0 );
        return id;
    }

    CORE::CString SendCall( const CORE::CString& tool, const CORE::CString& arguments )
    {
        return Send( "tools/call", "\"name\":\"" + tool + "\",\"arguments\":" + arguments );
    }

    bool TryGet( const CORE::CString& id, CORE::CDataNode& response ) const
    {
        const CORE::CString& received = socket.GetReceived();
        const char* text = received.C_String();
        const UInt32 size = received.ByteSize() > 0 ? received.ByteSize() - 1 : 0;
        UInt32 lineStart = 0;
        for ( UInt32 i=0; i<size; ++i )
        {
            if ( '\n' != text[ i ] )
                continue;
            const CORE::CString line( text + lineStart, i - lineStart );
            lineStart = i + 1;
            CORE::CDataNode message;
            if ( !COM::CJsonRpcEndpoint::ParseJsonText( line, message ) || GUCEF_NULL != message.GetAttribute( "method" ) )
                continue;
            if ( id == message.GetAttributeValueOrChildValueByName( "id" ).AsString( CORE::CString::Empty, true ) )
            {
                response = message;
                return true;
            }
        }
        return false;
    }

    bool Await( CAgentFixture& fixture, const CORE::CString& id, CORE::CDataNode& response, UInt32 timeoutMs = 30000 ) const
    {
        const UInt64 start = MT::PrecisionTickCount();
        while ( !TryGet( id, response ) )
        {
            if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > timeoutMs )
                return false;
            fixture.Turn();
        }
        Note( "request " + id, response );
        return true;
    }

    bool Call( CAgentFixture& fixture, const CORE::CString& tool, const CORE::CString& arguments, CORE::CDataNode& response, UInt32 timeoutMs = 30000 )
    {
        const CORE::CString id = SendCall( tool, arguments );
        if ( !Await( fixture, id, response, timeoutMs ) )
            return false;
        Note( tool, response );
        return true;
    }

    bool Connect( CAgentFixture& fixture, const CORE::CString& clientName )
    {
        name = clientName;
        token = fixture.ReadToken();
        if ( token.IsNULLOrEmpty() || !socket.Connect( fixture.access->GetPort() ) )
            return false;
        CORE::CDataNode response;
        const CORE::CString id = Send( "initialize", "\"protocolVersion\":\"2025-11-25\",\"capabilities\":{},\"clientInfo\":{\"name\":\"" + clientName + "\",\"version\":\"1\"}" );
        if ( !Await( fixture, id, response ) || GUCEF_NULL == TRig::GetResult( response ) )
            return false;
        socket.Send( "{\"jsonrpc\":\"2.0\",\"method\":\"notifications/initialized\",\"params\":{" + Meta() + "}}\n", 0 );
        fixture.Frames( 2 );
        return true;
    }
};

/** One request of an agent over streamable HTTP: a POST on a connection of its own */
class CAgentHttpPost
{
    public:

    CTestHttpRawClient socket;
    CORE::CString id;

    CAgentHttpPost( void ) : socket(), id() {}

    bool Send( UInt16 port, const CORE::CString& token, const CORE::CString& body, bool versionHeader )
    {
        if ( !socket.Connect( port ) )
            return false;
        CORE::CString request = "POST /mcp HTTP/1.1\r\nHost: 127.0.0.1:" + CORE::UInt32ToString( port ) + "\r\nContent-Type: application/json\r\n"
                                "Accept: application/json, text/event-stream\r\nUser-Agent: claude-code/2.1\r\n";
        if ( !token.IsNULLOrEmpty() )
            request += "Authorization: Bearer " + token + "\r\n";
        if ( versionHeader )
            request += "MCP-Protocol-Version: 2025-11-25\r\n";
        request += "Content-Length: " + CORE::UInt32ToString( body.ByteSize() - 1 ) + "\r\n\r\n" + body;
        return socket.Send( request, 0 );
    }

    /** The HTTP status once the answer is in, with the message of it when it has one; 0 while it is not */
    Int32 TryGet( CORE::CDataNode& response ) const
    {
        TTestHttpResponseVector responses;
        socket.GetResponses( responses );
        if ( responses.empty() )
            return 0;
        const STestHttpResponse& answer = responses.back();
        if ( 0 == answer.Header( "Content-Type" ).HasSubstr( "text/event-stream", 0, true ) )
        {
            CORE::CString::StringVector events;
            TestHttpParseSseEvents( answer.body, events );
            for ( size_t i=0; i<events.size(); ++i )
            {
                CORE::CDataNode message;
                if ( COM::CJsonRpcEndpoint::ParseJsonText( events[ i ], message ) && GUCEF_NULL == message.GetAttribute( "method" ) )
                {
                    response = message;
                    return answer.status;
                }
            }
            return 0;
        }
        if ( !answer.complete )
            return 0;
        if ( !answer.body.IsNULLOrEmpty() )
            COM::CJsonRpcEndpoint::ParseJsonText( answer.body, response );
        return answer.status;
    }

    Int32 Await( CAgentFixture& fixture, CORE::CDataNode& response, UInt32 timeoutMs = 60000 ) const
    {
        const UInt64 start = MT::PrecisionTickCount();
        Int32 status = TryGet( response );
        while ( 0 == status && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) <= timeoutMs )
        {
            fixture.Turn();
            status = TryGet( response );
        }
        return status;
    }
};

/** An agent over streamable HTTP, of the protocol 2025-11-25 */
class CAgentHttpClient
{
    public:

    CORE::CString token;
    UInt32 nextId;

    CAgentHttpClient( void ) : token(), nextId( 0 ) {}

    CORE::CString MakeBody( const CORE::CString& method, const CORE::CString& params )
    {
        return "{\"jsonrpc\":\"2.0\",\"id\":" + CORE::UInt32ToString( ++nextId ) + ",\"method\":\"" + method + "\",\"params\":{" + params + "}}";
    }

    bool Request( CAgentFixture& fixture, const CORE::CString& method, const CORE::CString& params, CORE::CDataNode& response )
    {
        CAgentHttpPost post;
        response.Clear();
        return post.Send( fixture.access->GetPort(), token, MakeBody( method, params ), "initialize" != method ) &&
               200 == post.Await( fixture, response );
    }

    bool SendCall( CAgentFixture& fixture, CAgentHttpPost& post, const CORE::CString& tool, const CORE::CString& arguments )
    {
        return post.Send( fixture.access->GetPort(), token, MakeBody( "tools/call", "\"name\":\"" + tool + "\",\"arguments\":" + arguments ), true );
    }

    bool Call( CAgentFixture& fixture, const CORE::CString& tool, const CORE::CString& arguments, CORE::CDataNode& response )
    {
        if ( !Request( fixture, "tools/call", "\"name\":\"" + tool + "\",\"arguments\":" + arguments, response ) )
            return false;
        Note( tool, response );
        return true;
    }
};

static CORE::CString g_clipboard;

static bool
KeepClipboard( const char* text )
{
    g_clipboard = text;
    return true;
}

static const char* const AgentAddBone = "{\"operations\":[{\"op\":\"add_bone\",\"name\":\"Extra\",\"parent\":\"Bone2\",\"head\":[0,3,0],\"tail\":[0,3.5,0]}]}";

static CORE::CString
RenameArguments( const CORE::CString& from, const CORE::CString& to )
{
    return "{\"operations\":[{\"op\":\"rename_bone\",\"from\":\"" + from + "\",\"to\":\"" + to + "\"}]}";
}

static bool
HasBone( CAgentFixture& fixture, const CORE::CString& name )
{
    return fixture.shell->GetRigEditSession().GetScene().FindNode( name ) >= 0;
}

static UInt32
Lint( CAgentFixture& fixture, GUI::CWidget* root, const char* title )
{
    UInt32 problems = 0;
    for ( UInt32 s=0; s<g_agentSizeCount; ++s )
    {
        fixture.context->SetLogicalResolution( g_agentSizes[ s ][ 0 ], g_agentSizes[ s ][ 1 ] );
        fixture.Frames( 3 );
        GUI::CLayoutLintOptions options;
        options.root = root;
        GUI::TLayoutLintFindingVector findings;
        GUI::CLayoutLint lint;
        lint.Run( *fixture.context, options, findings );
        const UInt32 found = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
        if ( 0 != found )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Agent access lint " << title << " at " << g_agentSizes[ s ][ 0 ] << "x" << g_agentSizes[ s ][ 1 ] << ": " << GUI::CLayoutLint::Report( findings, 20 ) );
        problems += found;
    }
    fixture.context->SetLogicalResolution( 0, 0 );
    fixture.Frames( 2 );
    return problems;
}

static void
Picture( CAgentFixture& fixture, const CORE::CString& name )
{
    fixture.context->InjectMouseMove( -100, -100 );
    fixture.Frames( 4 );
    if ( !fixture.pixels.IsNULL() )
        DumpPicture( fixture.pixels, "agent_" + name + "_" + CORE::UInt32ToString( fixture.pixels->GetWidthInPixels() ) + "x" + CORE::UInt32ToString( fixture.pixels->GetHeightInPixels() ) );
}

static GUI::CWidget*
FindEditbox( GUI::CWidget* root )
{
    if ( GUCEF_NULL == root || !root->IsEffectivelyVisible() )
        return GUCEF_NULL;
    if ( "Editbox" == root->GetType() && !CORE::StringToBool( root->GetPropertyRef( GUI::EWidgetProperty_ReadOnly ), false ) && !root->GetRect().IsEmpty() )
        return root;
    const GUI::CWidget::TWidgetVector& children = root->GetChildren();
    for ( size_t i=0; i<children.size(); ++i )
    {
        GUI::CWidget* found = FindEditbox( children[ i ] );
        if ( GUCEF_NULL != found )
            return found;
    }
    return GUCEF_NULL;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

#define AGENT_TEST_NEEDS_WINDOW                                                         \
    if ( GetMainTestWindow().IsNULL() )                                                 \
        GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() )

#define AGENT_TEST_NEEDS_PLUGINS( plugins )                                             \
    if ( !plugins.registered )                                                          \
        GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" )

#define AGENT_TEST_END                                                                  \
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )                                  \
    {                                                                                   \
        throw;                                                                          \
    }                                                                                   \
    catch ( ... )                                                                       \
    {                                                                                   \
        ERRORHERE;                                                                      \
    }                                                                                   \
    GUCEF_TESTFW_TESTCASE_END

static void
TestAgentOffByDefault( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Agent access: off by default, with the settings HTTP, a free port, the profile full, every change confirmed and the groups session, rig and anim; "
                           "the settings survive saving; off, nothing listens, no token or endpoint file is made and the status strip has no cell; an endpoint that cannot start is shown as failed" )
    try
    {
        CWorkbenchAgentAccessSettings defaults;
        ASSERT_TRUE( !defaults.enabled && CWorkbenchAgentAccessSettings::TransportHttp == defaults.transport && 0 == defaults.port && "full" == defaults.profile );
        ASSERT_TRUE( !defaults.followMode && CWorkbenchAgentAccessSettings::ConfirmEachWrite == defaults.confirmWrites );
        ASSERT_TRUE( 3 == defaults.groups.size() && defaults.HasGroup( "session" ) && defaults.HasGroup( "rig" ) && defaults.HasGroup( "anim" ) && !defaults.HasGroup( "publish" ) );
        CWorkbenchPreferences preferences;
        ASSERT_TRUE( defaults == preferences.agentAccess );

        CWorkbenchAgentAccessSettings changed;
        changed.enabled = true;
        changed.transport = CWorkbenchAgentAccessSettings::TransportTcp;
        changed.port = 4711;
        changed.profile = "rig";
        changed.followMode = true;
        changed.confirmWrites = CWorkbenchAgentAccessSettings::ConfirmPublishOnly;
        changed.SetGroup( "catalog", true );
        changed.SetGroup( "anim", false );
        ASSERT_TRUE( changed != defaults && changed.NeedsRestart( defaults ) );
        CORE::CDataNode section( "Workbench", GUCEF_DATATYPE_OBJECT );
        changed.Save( section );
        CWorkbenchAgentAccessSettings loaded;
        loaded.Load( section );
        ASSERT_TRUE( loaded == changed );
        CWorkbenchAgentAccessSettings broken( changed );
        broken.transport = "pigeon";
        broken.port = 70000;
        broken.confirmWrites = "never";
        broken.profile = "everything";
        broken.Normalise();
        ASSERT_TRUE( CWorkbenchAgentAccessSettings::TransportHttp == broken.transport && broken.port < 65536 &&
                     CWorkbenchAgentAccessSettings::ConfirmEachWrite == broken.confirmWrites && "full" == broken.profile );

        // upload folders: each with a licence class the person chose, none of them twice, kept with the settings
        CWorkbenchAgentAccessSettings uploading( changed );
        CORE::CString why;
        ASSERT_FALSE( uploading.AddUploadRoot( "/assets/meshy", CORE::CString::Empty, why ) );
        ASSERT_FALSE( uploading.AddUploadRoot( "/assets/meshy", "free-for-all", why ) );
        ASSERT_FALSE( uploading.AddUploadRoot( CORE::CString::Empty, "owned", why ) );
        ASSERT_TRUE( uploading.AddUploadRoot( "/assets/meshy", "owned", why ) );
        ASSERT_FALSE( uploading.AddUploadRoot( "/assets/meshy", "unknown", why ) );
        ASSERT_TRUE( uploading.AddUploadRoot( "/assets/downloads", "unknown", why ) );
        ASSERT_TRUE( 2 == uploading.uploadRoots.size() && "uploads" == uploading.uploadRoots[ 0 ].id && "uploads-2" == uploading.uploadRoots[ 1 ].id );
        ASSERT_TRUE( uploading != changed && !uploading.HasSameUploadRoots( changed ) && !uploading.NeedsRestart( changed ) );
        CORE::CDataNode uploadSection( "Workbench", GUCEF_DATATYPE_OBJECT );
        uploading.Save( uploadSection );
        CWorkbenchAgentAccessSettings uploadLoaded;
        uploadLoaded.Load( uploadSection );
        ASSERT_TRUE( uploadLoaded == uploading );
        ASSERT_TRUE( 2 == uploadLoaded.uploadRoots.size() && "owned" == uploadLoaded.uploadRoots[ 0 ].licenceClass && "/assets/downloads" == uploadLoaded.uploadRoots[ 1 ].diskPath );
        ASSERT_TRUE( uploadLoaded.RemoveUploadRoot( "uploads" ) && !uploadLoaded.RemoveUploadRoot( "uploads" ) && 1 == uploadLoaded.uploadRoots.size() );

        AGENT_TEST_NEEDS_WINDOW;
        CAgentFixture fixture( "agent_off" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        ASSERT_TRUE( access.ApplySettings( defaults ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CWorkbenchAgentAccess::STATE_OFF == access.GetState() && !access.IsRunning() && GUCEF_NULL == access.GetMcpHost() );
        ASSERT_TRUE( 0 == access.GetPort() && access.GetEndpoint().IsNULLOrEmpty() && access.GetEndpointFile().IsNULLOrEmpty() );
        ASSERT_FALSE( CORE::FileExists( access.GetTokenFile() ) );
        ASSERT_TRUE( fixture.CellText().IsNULLOrEmpty() && !fixture.Strip()->IsCellShown( CWorkbenchShell::StatusCellAgent ) );
        CORE::CString command;
        CORE::CString problem;
        ASSERT_FALSE( access.MakeConnectionCommand( command, problem ) );
        ASSERT_FALSE( access.RotateToken( problem ) );
        ASSERT_TRUE( fixture.shell->ShowDrawer( CWorkbenchFrame::DRAWERPAGE_AGENT ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( 0 == access.GetActivityForm()->GetRowCount() && access.GetActivityForm()->GetStatusText().HasSubstr( "off", false ) >= 0 );
        ASSERT_TRUE( 0 == Lint( fixture, access.GetActivityForm()->GetRootWidget(), "page off" ) );
        Picture( fixture, "page_off" );

        // a port that is taken: the access says that it failed
        ASSERT_TRUE( access.ApplySettings( fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmEachWrite ) ) );
        ASSERT_TRUE( access.IsRunning() && access.GetPort() > 0 && CORE::FileExists( access.GetTokenFile() ) && CORE::FileExists( access.GetEndpointFile() ) );
        CWorkbenchAgentAccess::SOptions options;
        options.stateDir = MakeCleanTestDir( "agent_off_second" );
        // the second access has a page of its own in the same drawer, which stays closed
        ASSERT_TRUE( fixture.shell->GetFrame()->CloseDrawer() );
        CWorkbenchAgentAccess second( *fixture.shell, options );
        CWorkbenchAgentAccessSettings taken = fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmEachWrite );
        taken.port = access.GetPort();
        ASSERT_FALSE( second.ApplySettings( taken ) );
        ASSERT_TRUE( CWorkbenchAgentAccess::STATE_FAILED == second.GetState() && !second.GetProblem().IsNULLOrEmpty() && second.GetEndpointFile().IsNULLOrEmpty() );
        ASSERT_TRUE( "Agent: failed" == fixture.CellText() );
        ASSERT_TRUE( second.DescribeState().HasSubstr( "failed", false ) >= 0 );
        Picture( fixture, "strip_failed" );
        second.Shutdown();
        ASSERT_TRUE( access.IsRunning() );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentTcpConversation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Agent access over TCP against the running workbench: initialize, tools/list without the publication tools, session_info of the host gui; "
                           "rig_edit asks the person, whose click on Allow makes the change as a step of the agent; the person undoes it with Ctrl+Z; the agent redoes its own step "
                           "after a question and cannot undo a change of the person (without a question); a wrong token is refused and three close the connection; "
                           "New token drops the agent and only the new token works; the token is in no log, audit or endpoint file" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentPluginScope plugins;
        AGENT_TEST_NEEDS_PLUGINS( plugins );
        CAgentFixture fixture( "agent_tcp" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        TESTFW::CLogTextCapture logged;
        ASSERT_TRUE( access.ApplySettings( fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmEachWrite ) ) );
        ASSERT_TRUE( CWorkbenchAgentAccess::STATE_LISTENING == access.GetState() );
        ASSERT_TRUE( "Agent: listening" == fixture.CellText() && "Pause" == fixture.Strip()->GetCellActionText( CWorkbenchShell::StatusCellAgent ) );
        ASSERT_TRUE( 0 == access.GetEndpoint().HasSubstr( "127.0.0.1:" ) );
        Picture( fixture, "strip_listening" );
        ASSERT_TRUE( fixture.OpenModelInRigging() );

        const CORE::CString token = fixture.ReadToken();
        ASSERT_TRUE( token.Length() >= 32 );
        CORE::CString endpointText;
        ASSERT_TRUE( CORE::LoadTextFileAsString( access.GetEndpointFile(), endpointText ) );
        ASSERT_TRUE( endpointText.HasSubstr( "tcp", true ) >= 0 && endpointText.HasSubstr( token, true ) < 0 );

        CAgentTcpClient agent;
        ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
        CORE::CDataNode response;
        CORE::CString id = agent.Send( "tools/list", CORE::CString::Empty );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        CORE::CString::StringSet names;
        GetToolNames( response, names );
        ASSERT_TRUE( 1 == names.count( "session_info" ) && 1 == names.count( "rig_edit" ) && 1 == names.count( "rig_inspect" ) && 1 == names.count( "clip_generate" ) );
        ASSERT_TRUE( 0 == names.count( "revision_publish" ) && 0 == names.count( "changes_discard" ) );

        // the prompts of the running workbench: those of its groups, naming only listed tools
        ASSETPROMPTTEST::TSchemaMap listedTools;
        ASSERT_TRUE( ASSETPROMPTTEST::ReadToolList( response, listedTools ) );
        id = agent.Send( "prompts/list", CORE::CString::Empty );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        const CORE::CString::StringSet prompts = ASSETPROMPTTEST::PromptNames( response );
        ASSERT_TRUE( 2 == prompts.size() && 1 == prompts.count( "check-and-fix-rig" ) && 1 == prompts.count( "animate-model" ) );
        CORE::CString::StringSet members;
        members.insert( "contentExposure" );
        members.insert( "unsavedRigEdits" );
        CORE::CString::StringMap samples;
        samples[ "\"<generator>\"" ] = "\"sway\"";
        samples[ "\"<length of the clip in seconds, a number>\"" ] = "1.5";
        for ( CORE::CString::StringSet::const_iterator p = prompts.begin(); p != prompts.end(); ++p )
        {
            const CORE::CString arguments = "animate-model" == *p ? "{\"storeAssetId\":\"a1\",\"motion\":\"slither loop\"}" : "{\"storeAssetId\":\"a1\"}";
            id = agent.Send( "prompts/get", "\"name\":\"" + *p + "\",\"arguments\":" + arguments );
            CORE::CString recipe, data, problem;
            ASSERT_TRUE( agent.Await( fixture, id, response ) && ASSETPROMPTTEST::ReadPrompt( response, recipe, data ) );
            const bool followable = ASSETPROMPTTEST::CheckRecipe( recipe, listedTools, members, samples, problem );
            if ( !followable )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestAssetWorkbenchAgentAccess: " << *p << ": " << problem );
            }
            ASSERT_TRUE( followable );
        }

        ASSERT_TRUE( agent.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) );
        ASSERT_TRUE( "gui" == Attr( response, "host" ) );
        ASSERT_TRUE( "rigging" == Attr( response, "user/mode" ) && "each-write" == Attr( response, "agentAccess/confirmWrites" ) && "false" == Attr( response, "agentAccess/paused" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CWorkbenchAgentAccess::STATE_CONNECTED == access.GetState() && "test-tcp-agent" == access.GetClientName() );
        ASSERT_TRUE( "Agent: test-tcp-agent" == fixture.CellText() );
        Picture( fixture, "strip_connected" );

        ASSERT_TRUE( agent.Call( fixture, "rig_inspect", "{}", response, 60000 ) && Succeeded( response ) );
        ASSERT_TRUE( !HasBone( fixture, "Extra" ) && !access.GetConfirmForm()->IsOpen() );
        CRigEditSession& session = fixture.shell->GetRigEditSession();

        // the write waits for the person
        id = agent.SendCall( "rig_edit", AgentAddBone );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_FALSE( agent.TryGet( id, response ) );
        ASSERT_TRUE( !HasBone( fixture, "Extra" ) && 1 == access.GetPendingConfirmationCount() );
        ASSERT_TRUE( access.GetConfirmForm()->GetHeading().HasSubstr( "test-tcp-agent asks to change", true ) >= 0 );
        ASSERT_TRUE( access.GetConfirmForm()->GetChange().HasSubstr( "Extra", true ) >= 0 && access.GetConfirmForm()->GetChange().HasSubstr( "rig_edit", true ) >= 0 );
        ASSERT_TRUE( "asks" == fixture.CellBadge() );
        CWorkbenchTooltips tooltips;
        CORE::CString::StringVector missing;
        ASSERT_TRUE( 0 == tooltips.FindMissing( *access.GetConfirmForm()->GetRootWidget(), missing ) );
        ASSERT_TRUE( 0 == Lint( fixture, access.GetConfirmForm()->GetRootWidget(), "confirmation" ) );
        Picture( fixture, "confirm_dialog" );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( agent.Await( fixture, id, response, 60000 ) );
        ASSERT_TRUE( Succeeded( response ) );
        ASSERT_TRUE( HasBone( fixture, "Extra" ) && !access.GetConfirmForm()->IsOpen() );
        ASSERT_TRUE( "agent:test-tcp-agent" == session.GetUndoAuthor() );

        // the person undoes the change of the agent as any other
        ASSERT_TRUE( fixture.shell->HandleKey( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( !HasBone( fixture, "Extra" ) && "agent:test-tcp-agent" == session.GetRedoAuthor() );

        id = agent.SendCall( "rig_redo", "{}" );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "Extra" ) );

        // a step of the person on top: not the agent's to undo, and nothing to ask about
        CWorkbenchAutomation user( *fixture.shell );
        CORE::CString message;
        ASSERT_TRUE( CWorkbenchAutomationResult::IsSuccess( user.RenameBone( "Extra", "Mine", message ) ) );
        ASSERT_TRUE( agent.Call( fixture, "rig_undo", "{}", response ) );
        ASSERT_TRUE( "not-own-change" == ErrorCode( response ) && HasBone( fixture, "Mine" ) && !access.GetConfirmForm()->IsOpen() );
        ASSERT_TRUE( agent.Call( fixture, "rig_undo", "{\"steps\":5}", response ) );
        ASSERT_TRUE( "not-own-change" == ErrorCode( response ) && HasBone( fixture, "Mine" ) );

        // a wrong token
        CAgentTcpClient stranger;
        stranger.token = "not-the-token-of-this-endpoint-000000000";
        ASSERT_TRUE( stranger.socket.Connect( access.GetPort() ) );
        for ( UInt32 i=0; i<3; ++i )
        {
            id = stranger.Send( "initialize", "\"protocolVersion\":\"2025-11-25\",\"capabilities\":{},\"clientInfo\":{\"name\":\"stranger\",\"version\":\"1\"}" );
            ASSERT_TRUE( stranger.Await( fixture, id, response ) );
            Note( "initialize with a wrong token", response );
            ASSERT_TRUE( -31003 == TRig::GetErrorCode( response ) && GUCEF_NULL == TRig::GetResult( response ) );
        }
        ASSERT_TRUE( stranger.socket.WaitForClose() );

        // New token: whoever is connected goes, the old token is worth nothing
        const UInt16 oldPort = access.GetPort();
        CORE::CString rotation;
        ASSERT_TRUE( access.RotateToken( rotation ) );
        fixture.Frames( 3 );
        const CORE::CString newToken = fixture.ReadToken();
        ASSERT_TRUE( !newToken.IsNULLOrEmpty() && newToken != token && rotation.HasSubstr( newToken, true ) < 0 );
        ASSERT_TRUE( agent.socket.WaitForClose() );
        ASSERT_TRUE( access.IsRunning() && CORE::FileExists( access.GetEndpointFile() ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestWorkbenchAgentAccess: the port was " << oldPort << " and is " << access.GetPort() << " after the new token" );

        CAgentTcpClient old;
        old.token = token;
        ASSERT_TRUE( old.socket.Connect( access.GetPort() ) );
        id = old.Send( "initialize", "\"protocolVersion\":\"2025-11-25\",\"capabilities\":{},\"clientInfo\":{\"name\":\"old\",\"version\":\"1\"}" );
        ASSERT_TRUE( old.Await( fixture, id, response ) );
        ASSERT_TRUE( -31003 == TRig::GetErrorCode( response ) );
        old.socket.Close();

        CAgentTcpClient again;
        ASSERT_TRUE( again.Connect( fixture, "test-tcp-agent" ) );
        ASSERT_TRUE( again.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) );

        // the connection command of TCP names the token file, not the token
        CORE::CString command;
        CORE::CString problem;
        ASSERT_TRUE( access.MakeConnectionCommand( command, problem ) );
        ASSERT_TRUE( command.HasSubstr( "tokenFile", true ) >= 0 && command.HasSubstr( newToken, true ) < 0 );

        again.socket.Close();
        CWorkbenchAgentAccessSettings off;
        ASSERT_TRUE( access.ApplySettings( off ) );
        fixture.Frames( 3 );

        CORE::CString audit;
        ASSERT_TRUE( CORE::LoadTextFileAsString( fixture.stateDir + "/audit/mcp/audit.jsonl", audit ) );
        ASSERT_TRUE( audit.HasSubstr( "rig_edit", true ) >= 0 && audit.HasSubstr( "accepted", true ) >= 0 );
        ASSERT_TRUE( audit.HasSubstr( token, true ) < 0 && audit.HasSubstr( newToken, true ) < 0 );
        ASSERT_TRUE( logged.Contains( "WorkbenchAgentAccess: Listening on" ) );
        ASSERT_FALSE( logged.Contains( token ) );
        ASSERT_FALSE( logged.Contains( newToken ) );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentHttpConversation( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Agent access over streamable HTTP: initialize, tools/list, session_info, asset_open of a store asset, rig_inspect, a confirmed rig_edit; "
                           "the page Agent lists the calls of claude-code, Show selects the new bone and Undo to here takes the change back; the client of gucefCOM talks to it too; "
                           "no token and a wrong token get 401, New token makes the old one worthless; the connection command is copied to the clipboard and the token is in no log" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentPluginScope plugins;
        AGENT_TEST_NEEDS_PLUGINS( plugins );
        CAgentFixture fixture( "agent_http" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        TESTFW::CLogTextCapture logged;
        ASSERT_TRUE( access.ApplySettings( fixture.Settings( CWorkbenchAgentAccessSettings::TransportHttp, CWorkbenchAgentAccessSettings::ConfirmEachWrite ) ) );
        ASSERT_TRUE( access.IsRunning() && 0 == access.GetEndpoint().HasSubstr( "http://127.0.0.1:" ) );
        fixture.InjectService();

        ASSERT_TRUE( fixture.shell->ShowDrawer( CWorkbenchFrame::DRAWERPAGE_AGENT ) );
        fixture.Frames( 3 );
        CWorkbenchAgentActivityForm& page = *access.GetActivityForm();
        ASSERT_TRUE( 0 == page.GetRowCount() && page.GetStatusText().HasSubstr( "Listening", true ) >= 0 );
        ASSERT_FALSE( page.IsActionEnabled( "Show" ) );
        ASSERT_FALSE( page.IsActionEnabled( "UndoTo" ) );
        ASSERT_FALSE( page.IsActionEnabled( "ReleaseSeat" ) );
        ASSERT_TRUE( 0 == Lint( fixture, page.GetRootWidget(), "page empty" ) );
        Picture( fixture, "page_empty" );

        const CORE::CString token = fixture.ReadToken();
        ASSERT_TRUE( token.Length() >= 32 );
        CAgentHttpClient agent;
        agent.token = token;
        CORE::CDataNode response;
        ASSERT_TRUE( agent.Request( fixture, "initialize", "\"protocolVersion\":\"2025-11-25\",\"capabilities\":{},\"clientInfo\":{\"name\":\"claude-code\",\"version\":\"2.1\"}", response ) );
        ASSERT_TRUE( GUCEF_NULL != TRig::GetResult( response ) );
        {
            CAgentHttpPost initialized;
            CORE::CDataNode nothing;
            ASSERT_TRUE( initialized.Send( access.GetPort(), token, "{\"jsonrpc\":\"2.0\",\"method\":\"notifications/initialized\"}", true ) );
            ASSERT_TRUE( 202 == initialized.Await( fixture, nothing ) );
        }
        ASSERT_TRUE( agent.Request( fixture, "tools/list", CORE::CString::Empty, response ) );
        CORE::CString::StringSet names;
        GetToolNames( response, names );
        ASSERT_TRUE( 1 == names.count( "session_info" ) && 1 == names.count( "asset_open" ) && 1 == names.count( "rig_edit" ) && 0 == names.count( "revision_publish" ) );

        ASSERT_TRUE( agent.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) && "gui" == Attr( response, "host" ) );
        {
            // while a call runs the cell says busy
            CAgentHttpPost open;
            ASSERT_TRUE( agent.SendCall( fixture, open, "asset_open", "{\"storeAssetId\":\"a1\",\"mode\":\"rigging\"}" ) );
            const UInt64 start = MT::PrecisionTickCount();
            CWorkbenchAgentActivityLog& log = access.GetActivity();
            while ( ( "busy" != fixture.CellBadge() || "asset_open" != log.GetAt( 0 ).tool ) && 0 == open.TryGet( response ) &&
                    MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 30000 )
                fixture.Turn();
            // the line of the call that runs says what it is
            ASSERT_TRUE( "busy" == fixture.CellBadge() && "asset_open" == log.GetAt( 0 ).tool && "claude-code" == log.GetAt( 0 ).clientName );
            // frames without a pulse: the call stays under way while the window is laid out and drawn
            for ( UInt32 i=0; i<3; ++i )
            {
                fixture.shell->Update( 5 );
                fixture.window->RenderFrame( &fixture.pixels );
            }
            if ( !fixture.pixels.IsNULL() )
                DumpPicture( fixture.pixels, "agent_strip_busy_" + CORE::UInt32ToString( fixture.pixels->GetWidthInPixels() ) + "x" + CORE::UInt32ToString( fixture.pixels->GetHeightInPixels() ) );
            ASSERT_TRUE( 200 == open.Await( fixture, response ) );
        }
        ASSERT_TRUE( Succeeded( response ) && "a1" == Attr( response, "session/openAsset/storeAssetId" ) );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == fixture.shell->GetFrame()->GetWorkspaces().GetActiveId() );
        ASSERT_TRUE( agent.Call( fixture, "rig_inspect", "{}", response ) && Succeeded( response ) );

        CAgentHttpPost edit;
        ASSERT_TRUE( agent.SendCall( fixture, edit, "rig_edit", AgentAddBone ) );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( access.GetConfirmForm()->GetHeading().HasSubstr( "claude-code asks to change", true ) >= 0 );
        ASSERT_FALSE( HasBone( fixture, "Extra" ) );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( 200 == edit.Await( fixture, response ) );
        ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "Extra" ) );
        ASSERT_TRUE( "claude-code" == access.GetClientName() );
        fixture.Frames( 3 );

        // the page
        ASSERT_TRUE( page.GetRowCount() >= 4 );
        UInt32 editRow = page.GetRowCount();
        for ( UInt32 row=0; row<page.GetRowCount(); ++row )
            if ( "rig_edit" == page.GetCellText( row, CWorkbenchAgentActivityForm::COLUMN_TOOL ) )
                editRow = row;
        ASSERT_TRUE( editRow < page.GetRowCount() );
        ASSERT_TRUE( "claude-code" == page.GetCellText( editRow, CWorkbenchAgentActivityForm::COLUMN_CLIENT ) );
        ASSERT_TRUE( "ok" == page.GetCellText( editRow, CWorkbenchAgentActivityForm::COLUMN_OUTCOME ) );
        ASSERT_TRUE( !page.GetCellText( editRow, CWorkbenchAgentActivityForm::COLUMN_TIME ).IsNULLOrEmpty() );
        ASSERT_TRUE( page.GetCellText( editRow, CWorkbenchAgentActivityForm::COLUMN_ARGUMENTS ).HasSubstr( "operations", true ) >= 0 );
        ASSERT_TRUE( page.SelectRow( editRow ) );
        ASSERT_TRUE( page.GetDetailsText().HasSubstr( "Extra", true ) >= 0 );
        ASSERT_TRUE( page.IsActionEnabled( "Show" ) && page.IsActionEnabled( "UndoTo" ) && page.IsActionEnabled( "ReleaseSeat" ) );
        CWorkbenchTooltips tooltips;
        CORE::CString::StringVector missing;
        tooltips.FindMissing( *page.GetRootWidget(), missing );
        for ( size_t i=0; i<missing.size(); ++i )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Agent page: no tooltip for " << missing[ i ] );
        ASSERT_TRUE( missing.empty() );
        ASSERT_TRUE( 0 == Lint( fixture, page.GetRootWidget(), "page with calls" ) );
        Picture( fixture, "page_calls" );

        ASSERT_TRUE( fixture.SetMode( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( page.Press( "Show" ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == fixture.shell->GetFrame()->GetWorkspaces().GetActiveId() );
        CWorkbenchAutomation user( *fixture.shell );
        CORE::CString::StringVector selected;
        CORE::CString selectionProblem;
        user.GetSelection( selected, selectionProblem );
        ASSERT_TRUE( 1 == selected.size() && "Extra" == selected[ 0 ] );

        ASSERT_TRUE( page.Press( "UndoTo" ) );
        fixture.Frames( 3 );
        ASSERT_FALSE( HasBone( fixture, "Extra" ) );
        ASSERT_TRUE( fixture.shell->GetRigEditSession().CanRedo() );
        ASSERT_FALSE( page.IsActionEnabled( "UndoTo" ) );
        Picture( fixture, "page_undone" );

        // the client of gucefCOM, of the stateless protocol, reads the token file itself
        {
            COM::CMcpClientPtr client = COM::CMcpClient::Create();
            COM::CMcpClientSettings settings;
            settings.url = access.GetEndpoint();
            settings.tokenFile = access.GetTokenFile();
            settings.clientName = "gucef-test-client";
            ASSERT_TRUE( client->SetSettings( settings ) );
            CORE::CDataNode arguments( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
            const CORE::CFutureResult future = client->CallToolAsync( "session_info", arguments );
            ASSERT_FALSE( future.HasNoFuture() );
            const UInt64 start = MT::PrecisionTickCount();
            while ( !future.IsReady() && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 30000 )
                fixture.Turn();
            COM::CMcpClientToolResult result;
            ASSERT_TRUE( future.IsReady() && COM::CMcpClient::TryGetAsyncResult( future, result ) );
            ASSERT_TRUE( !result.isError && "gui" == result.structuredContent.GetAttributeValueOrChildValueByName( "host" ).AsString() );
        }

        // without the token, or with another one
        {
            CAgentHttpPost bare;
            ASSERT_TRUE( bare.Send( access.GetPort(), CORE::CString::Empty, agent.MakeBody( "tools/list", CORE::CString::Empty ), true ) );
            ASSERT_TRUE( 401 == bare.Await( fixture, response ) );
            CAgentHttpPost wrong;
            ASSERT_TRUE( wrong.Send( access.GetPort(), "not-the-token-of-this-endpoint-000000000", agent.MakeBody( "tools/list", CORE::CString::Empty ), true ) );
            ASSERT_TRUE( 401 == wrong.Await( fixture, response ) );
        }

        // the command that connects an agent holds the token, nothing else shows it
        g_clipboard.Clear();
        GUI::CSecretInput::SetClipboardWriter( &KeepClipboard );
        CORE::CString message;
        const bool copied = access.CopyConnectionCommand( message );
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
        ASSERT_TRUE( copied );
        ASSERT_TRUE( 0 == g_clipboard.HasSubstr( "claude mcp add --transport http gucef-workbench http://127.0.0.1:" ) );
        ASSERT_TRUE( g_clipboard.HasSubstr( "Authorization: Bearer " + token, true ) >= 0 );
        ASSERT_TRUE( message.HasSubstr( token, true ) < 0 && access.DescribeState().HasSubstr( token, true ) < 0 );
        g_clipboard.Clear();

        ASSERT_TRUE( access.RotateToken( message ) );
        fixture.Frames( 3 );
        fixture.InjectService();
        const CORE::CString newToken = fixture.ReadToken();
        ASSERT_TRUE( !newToken.IsNULLOrEmpty() && newToken != token );
        {
            CAgentHttpPost old;
            ASSERT_TRUE( old.Send( access.GetPort(), token, agent.MakeBody( "tools/list", CORE::CString::Empty ), true ) );
            ASSERT_TRUE( 401 == old.Await( fixture, response ) );
        }
        agent.token = newToken;
        ASSERT_TRUE( agent.Request( fixture, "tools/list", CORE::CString::Empty, response ) );

        ASSERT_TRUE( access.ApplySettings( CWorkbenchAgentAccessSettings() ) );
        fixture.Frames( 3 );
        CORE::CString audit;
        ASSERT_TRUE( CORE::LoadTextFileAsString( fixture.stateDir + "/audit/mcp/audit.jsonl", audit ) );
        ASSERT_TRUE( audit.HasSubstr( "asset_open", true ) >= 0 && audit.HasSubstr( token, true ) < 0 && audit.HasSubstr( newToken, true ) < 0 );
        ASSERT_TRUE( audit.HasSubstr( "\"host\":\"gui\"", true ) >= 0 && audit.HasSubstr( "\"authorClient\":\"claude-code\"", true ) >= 0 );
        ASSERT_FALSE( logged.Contains( token ) );
        ASSERT_FALSE( logged.Contains( newToken ) );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentDenied( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Agent access, a question that is not allowed: Deny, Escape and no answer in time are not-confirmed and change nothing; a question about an asset "
                           "that is not shown any more when allowed is a change-conflict" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentPluginScope plugins;
        AGENT_TEST_NEEDS_PLUGINS( plugins );
        CAgentFixture fixture( "agent_deny", 2000, 3000 );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        ASSERT_TRUE( access.ApplySettings( fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmEachWrite ) ) );
        ASSERT_TRUE( fixture.OpenModelInRigging() );
        CAgentTcpClient agent;
        ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
        CORE::CDataNode response;
        ASSERT_TRUE( agent.Call( fixture, "rig_inspect", "{}", response, 60000 ) && Succeeded( response ) );
        const UInt32 revision = fixture.shell->GetRigEditSession().GetRevision();

        CORE::CString id = agent.SendCall( "rig_edit", AgentAddBone );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( fixture.Answer( false ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( "not-confirmed" == ErrorCode( response ) && ErrorSays( response, "denied" ) );
        ASSERT_TRUE( !HasBone( fixture, "Extra" ) && revision == fixture.shell->GetRigEditSession().GetRevision() && !access.GetConfirmForm()->IsOpen() );
        ASSERT_TRUE( access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "not-confirmed", true ) >= 0 );

        id = agent.SendCall( "rig_edit", AgentAddBone );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        fixture.context->InjectKey( INPUT::KEYCODE_ESCAPE, true, 0 );
        fixture.context->InjectKey( INPUT::KEYCODE_ESCAPE, false, 0 );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( "not-confirmed" == ErrorCode( response ) && !HasBone( fixture, "Extra" ) && !access.GetConfirmForm()->IsOpen() );

        id = agent.SendCall( "rig_edit", AgentAddBone );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( "not-confirmed" == ErrorCode( response ) && ErrorSays( response, "did not answer" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !HasBone( fixture, "Extra" ) && !access.GetConfirmForm()->IsOpen() && 0 == access.GetPendingConfirmationCount() );
        ASSERT_TRUE( GUCEF_NULL == fixture.context->GetModalRoot() );

        id = agent.SendCall( "rig_edit", AgentAddBone );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        fixture.shell->StopJointEdit( false );
        fixture.shell->CloseAsset();
        fixture.Frames( 3 );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( "change-conflict" == ErrorCode( response ) );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentTurnRules( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Agent access, the turn rules: paused, a dialog of the person, a bone tool, a text field being edited, a gizmo drag and a weight stroke hold a change, which runs when the person is done "
                           "or answers busy after the wait; reads and dry runs go on; a stale expectedRevision is change-conflict; mode_set is user-active while the person works unless "
                           "they let the agent switch modes; one agent has the seat until the person releases it" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentPluginScope plugins;
        AGENT_TEST_NEEDS_PLUGINS( plugins );
        CAgentFixture fixture( "agent_turns", 8000 );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        ASSERT_TRUE( access.ApplySettings( fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmPublishOnly ) ) );
        ASSERT_TRUE( fixture.OpenModelInRigging() );
        CAgentTcpClient agent;
        ASSERT_TRUE( agent.Connect( fixture, "first-agent" ) );
        CORE::CDataNode response;
        ASSERT_TRUE( agent.Call( fixture, "rig_inspect", "{}", response, 60000 ) && Succeeded( response ) );
        CRigEditSession& session = fixture.shell->GetRigEditSession();
        ASSERT_TRUE( fixture.shell->ShowDrawer( CWorkbenchFrame::DRAWERPAGE_AGENT ) );
        fixture.Frames( 3 );

        // publish-only: a session edit runs without a question
        ASSERT_TRUE( agent.Call( fixture, "rig_edit", RenameArguments( "Bone2", "Tip" ), response ) && Succeeded( response ) );
        ASSERT_TRUE( HasBone( fixture, "Tip" ) && !access.GetConfirmForm()->IsOpen() );

        // paused, with the button of the status strip
        ASSERT_TRUE( fixture.Strip()->ClickCellAction( CWorkbenchShell::StatusCellAgent ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( access.IsPaused() && "Agent paused" == fixture.CellText() && "Resume" == fixture.Strip()->GetCellActionText( CWorkbenchShell::StatusCellAgent ) );
        Picture( fixture, "strip_paused" );
        CORE::CString id = agent.SendCall( "rig_edit", RenameArguments( "Tip", "Held" ) );
        ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( "held" == fixture.CellBadge() );
        // the line of a call that is held says whose it is and what it is
        ASSERT_TRUE( "rig_edit" == access.GetActivity().GetAt( 0 ).tool && "first-agent" == access.GetActivity().GetAt( 0 ).clientName &&
                     access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "held: paused", true ) >= 0 );
        Picture( fixture, "strip_held" );
        ASSERT_TRUE( agent.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) && "true" == Attr( response, "agentAccess/paused" ) );
        ASSERT_TRUE( agent.Call( fixture, "rig_edit", "{\"dryRun\":true,\"operations\":[{\"op\":\"rename_bone\",\"from\":\"Tip\",\"to\":\"Dry\"}]}", response ) && Succeeded( response ) );
        ASSERT_TRUE( HasBone( fixture, "Tip" ) && !agent.TryGet( id, response ) );

        // the calls that wait are bounded, and reads go on however many wait
        CORE::CString::StringVector more;
        for ( UInt32 i=1; i<CWorkbenchAgentAccess::MaxWaitingCalls; ++i )
            more.push_back( agent.SendCall( "selection_set", "{\"joints\":[]}" ) );
        ASSERT_TRUE( fixture.WaitForHeld( CWorkbenchAgentAccess::MaxWaitingCalls ) );
        ASSERT_TRUE( agent.Call( fixture, "selection_set", "{\"joints\":[]}", response ) );
        ASSERT_TRUE( "busy" == ErrorCode( response ) && ErrorSays( response, "Too many" ) );
        ASSERT_TRUE( agent.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) );
        ASSERT_TRUE( CWorkbenchAgentAccess::MaxWaitingCalls == access.GetHeldCount() );
        ASSERT_TRUE( fixture.Click( fixture.Strip()->GetWidget( "CellAction_" + CWorkbenchShell::StatusCellAgent ) ) );
        ASSERT_FALSE( access.IsPaused() );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "Held" ) );
        for ( size_t i=0; i<more.size(); ++i )
        {
            ASSERT_TRUE( agent.Await( fixture, more[ i ], response ) );
            ASSERT_TRUE( Succeeded( response ) );
        }

        access.SetPaused( true );
        ASSERT_TRUE( agent.Call( fixture, "rig_edit", RenameArguments( "Held", "Never" ), response ) );
        ASSERT_TRUE( "busy" == ErrorCode( response ) && ErrorSays( response, "paused" ) && HasBone( fixture, "Held" ) );
        access.SetPaused( false );
        fixture.Frames( 2 );

        // a dialog the person has open
        fixture.shell->ShowOpenFileDialog();
        fixture.Frames( 3 );
        ASSERT_TRUE( GUCEF_NULL != fixture.context->GetModalRoot() );
        id = agent.SendCall( "rig_edit", RenameArguments( "Held", "AfterDialog" ) );
        ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
        ASSERT_TRUE( access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "modal-dialog", true ) >= 0 );
        ASSERT_TRUE( HasBone( fixture, "Held" ) );
        fixture.shell->GetFileDialog()->Cancel();
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "AfterDialog" ) );

        // the person has a bone tool in hand
        ASSERT_TRUE( fixture.shell->StartBoneTool( CWorkbenchShell::BONETOOL_ADD_BONE ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( agent.Call( fixture, "session_info", "{}", response ) && "true" == Attr( response, "user/gestureActive" ) );
        ASSERT_TRUE( agent.Call( fixture, "rig_edit", RenameArguments( "AfterDialog", "Never" ), response ) );
        ASSERT_TRUE( "busy" == ErrorCode( response ) && ErrorSays( response, "user-editing" ) && HasBone( fixture, "AfterDialog" ) );
        id = agent.SendCall( "rig_edit", RenameArguments( "AfterDialog", "AfterTool" ) );
        ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
        fixture.shell->CancelBoneTool();
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "AfterTool" ) );

        // the person types in a field of the rig
        ASSERT_TRUE( agent.Call( fixture, "selection_set", "{\"joints\":[\"AfterTool\"]}", response ) && Succeeded( response ) );
        fixture.Frames( 3 );
        GUI::CWidget* field = FindEditbox( fixture.shell->GetRiggingWorkspace()->GetRoot() );
        ASSERT_TRUE( GUCEF_NULL != field );
        if ( GUCEF_NULL != field )
        {
            ASSERT_TRUE( fixture.context->SetFocus( field ) );
            fixture.Frames( 2 );
            id = agent.SendCall( "rig_edit", RenameArguments( "AfterTool", "AfterTyping" ) );
            ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
            ASSERT_TRUE( access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "user-editing", true ) >= 0 && HasBone( fixture, "AfterTool" ) );
            fixture.context->SetFocus( GUCEF_NULL );
            ASSERT_TRUE( agent.Await( fixture, id, response ) );
            ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "AfterTyping" ) );
        }

        // the person drags the gizmo of a joint
        {
            ASSERT_TRUE( agent.Call( fixture, "selection_set", "{\"joints\":[\"AfterTyping\"]}", response ) && Succeeded( response ) );
            CJointEditTool& edit = fixture.shell->GetJointEditTool();
            edit.GetGizmo().SetMode( GUI::CTransformGizmoController::TGizmo::GIZMOMODE_TRANSLATE );
            fixture.Frames( 3 );
            Int32 px = 0;
            Int32 py = 0;
            ASSERT_TRUE( edit.GetGizmoSurfacePoint( px, py ) );
            edit.OnPointerMove( px, py, 0, 0 );
            edit.OnPointerButton( px, py, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
            ASSERT_TRUE( edit.GetGizmo().IsDragging() );
            id = agent.SendCall( "rig_edit", RenameArguments( "AfterTyping", "AfterDrag" ) );
            ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
            ASSERT_TRUE( access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "user-editing", true ) >= 0 && HasBone( fixture, "AfterTyping" ) );
            edit.GetGizmo().CancelDrag();
            edit.OnPointerButton( px, py, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
            ASSERT_TRUE( agent.Await( fixture, id, response ) );
            ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "AfterDrag" ) );
        }

        // the person changed the rig since the agent looked
        const UInt32 revision = session.GetRevision();
        CWorkbenchAutomation user( *fixture.shell );
        CORE::CString message;
        ASSERT_TRUE( CWorkbenchAutomationResult::IsSuccess( user.RenameBone( "Bone1", "Middle", message ) ) );
        ASSERT_TRUE( agent.Call( fixture, "rig_edit", "{\"expectedRevision\":" + CORE::UInt32ToString( revision ) +
                                                     ",\"operations\":[{\"op\":\"rename_bone\",\"from\":\"Bone0\",\"to\":\"Never\"}]}", response ) );
        ASSERT_TRUE( "change-conflict" == ErrorCode( response ) && HasBone( fixture, "Bone0" ) );

        // the person works in this mode: the agent does not take the view away
        fixture.context->InjectKey( INPUT::KEYCODE_LSHIFT, true, 0 );
        fixture.context->InjectKey( INPUT::KEYCODE_LSHIFT, false, 0 );
        fixture.Frames( 2 );
        ASSERT_TRUE( agent.Call( fixture, "mode_set", "{\"mode\":\"catalog\"}", response ) );
        ASSERT_TRUE( "user-active" == ErrorCode( response ) && CRiggingWorkspace::WorkspaceId == fixture.shell->GetFrame()->GetWorkspaces().GetActiveId() );
        ASSERT_TRUE( agent.Call( fixture, "mode_set", "{\"mode\":\"rigging\"}", response ) && Succeeded( response ) );
        access.SetDriveView( true );
        ASSERT_TRUE( agent.Call( fixture, "mode_set", "{\"mode\":\"catalog\"}", response ) && Succeeded( response ) );
        ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == fixture.shell->GetFrame()->GetWorkspaces().GetActiveId() );
        access.SetDriveView( false );
        fixture.Wait( 2200 );
        ASSERT_TRUE( agent.Call( fixture, "mode_set", "{\"mode\":\"rigging\"}", response ) && Succeeded( response ) );

        // one agent at a time changes the session
        ASSERT_TRUE( "first-agent" == access.GetSeatHolder() );
        CAgentTcpClient other;
        ASSERT_TRUE( other.Connect( fixture, "second-agent" ) );
        ASSERT_TRUE( other.Call( fixture, "selection_set", "{\"joints\":[]}", response ) );
        ASSERT_TRUE( "busy" == ErrorCode( response ) && ErrorSays( response, "seat-taken" ) && ErrorSays( response, "first-agent" ) );
        ASSERT_TRUE( other.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) && "first-agent" == Attr( response, "seat/holder" ) );
        fixture.Frames( 3 );
        CWorkbenchAgentActivityForm& page = *access.GetActivityForm();
        ASSERT_TRUE( page.IsActionEnabled( "ReleaseSeat" ) );
        ASSERT_TRUE( page.Press( "ReleaseSeat" ) );
        ASSERT_TRUE( access.GetSeatHolder().IsNULLOrEmpty() );
        ASSERT_TRUE( other.Call( fixture, "selection_set", "{\"joints\":[]}", response ) && Succeeded( response ) );
        ASSERT_TRUE( "second-agent" == access.GetSeatHolder() );
        Picture( fixture, "page_turns" );

        // the person paints weights: a stroke under way
        {
            ASSERT_TRUE( fixture.shell->StartWeightPaint() );
            CWeightPaintTool& paint = fixture.shell->GetWeightPaint()->GetTool();
            const UInt64 start = MT::PrecisionTickCount();
            while ( !paint.IsReady() && MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) < 30000 )
                fixture.Turn();
            CORE::CString paintProblem;
            ASSERT_TRUE( paint.IsReady() && paint.SetBone( "Bone0", paintProblem ) );
            fixture.shell->GetModelView().FrameInController( fixture.shell->GetController() );
            fixture.shell->GetStage().ApplyController( fixture.shell->GetController() );
            fixture.Frames( 3 );
            Int32 px = 0;
            Int32 py = 0;
            ASSERT_TRUE( paint.GetSurfacePoint( CWeightPaintTool::TPoint( 0.0f, 0.5f, 0.0f ), px, py ) );
            ASSERT_TRUE( paint.BeginStrokeAt( px, py, 0 ) && paint.IsStroking() );
            id = other.SendCall( "rig_edit", RenameArguments( "Middle", "AfterStroke" ) );
            ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
            ASSERT_TRUE( access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "user-editing", true ) >= 0 && HasBone( fixture, "Middle" ) );
            paint.CancelStroke();
            ASSERT_TRUE( other.Await( fixture, id, response ) );
            ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "AfterStroke" ) );
            fixture.shell->StopWeightPaint();
            fixture.Frames( 3 );
        }

        // the person drags keys on the time line
        {
            ASSERT_TRUE( fixture.SetMode( CAnimatorWorkspace::WorkspaceId ) );
            CWorkbenchAnimation* animation = fixture.shell->GetAnimation();
            GUI::CTimelineForm* timeline = fixture.shell->GetTimeline();
            ASSERT_TRUE( GUCEF_NULL != animation && GUCEF_NULL != timeline );
            CORE::CString problem;
            ASSERT_TRUE( animation->NewClip( "held", 1.0f, problem ) );
            fixture.Frames( 2 );
            ASSERT_TRUE( animation->KeyPose( true, CORE::CString::StringVector(), problem ) );
            fixture.Frames( 3 );

            // nothing else holds a write here: without the drag the call runs at once
            ASSERT_TRUE( other.Call( fixture, "selection_set", "{\"joints\":[]}", response ) && Succeeded( response ) );
            Int32 px = 0;
            Int32 py = 0;
            ASSERT_TRUE( timeline->GetKeyPoint( 0, 0, px, py ) );
            fixture.context->InjectMouseMove( px, py );
            fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
            fixture.context->InjectMouseMove( px + 40, py );
            fixture.Frames( 2 );
            ASSERT_TRUE( timeline->IsDraggingKeys() );
            ASSERT_TRUE( other.Call( fixture, "session_info", "{}", response ) && Succeeded( response ) && "true" == Attr( response, "user/gestureActive" ) );
            id = other.SendCall( "selection_set", "{\"joints\":[]}" );
            ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
            ASSERT_TRUE( access.GetActivity().GetAt( 0 ).outcome.HasSubstr( "user-editing", true ) >= 0 && timeline->IsDraggingKeys() );
            ASSERT_FALSE( other.TryGet( id, response ) );
            fixture.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
            fixture.Frames( 2 );
            ASSERT_FALSE( timeline->IsDraggingKeys() );
            ASSERT_TRUE( other.Await( fixture, id, response ) );
            ASSERT_TRUE( Succeeded( response ) );
            animation->CloseClip();
            fixture.Frames( 2 );
        }
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentTurnedOff( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Agent access turned off while a call waits for an answer, and while one is held: the dialog goes, nothing is changed, the connection closes, "
                           "the endpoint file and the status cell go; turned on again it works" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentPluginScope plugins;
        AGENT_TEST_NEEDS_PLUGINS( plugins );
        CAgentFixture fixture( "agent_turnoff", 20000 );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        const CWorkbenchAgentAccessSettings on = fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmEachWrite );
        ASSERT_TRUE( access.ApplySettings( on ) );
        ASSERT_TRUE( fixture.OpenModelInRigging() );
        CORE::CDataNode response;
        {
            CAgentTcpClient agent;
            ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
            ASSERT_TRUE( agent.Call( fixture, "rig_inspect", "{}", response, 60000 ) && Succeeded( response ) );
            agent.SendCall( "rig_edit", AgentAddBone );
            ASSERT_TRUE( fixture.WaitForQuestion() );
            const CORE::CString endpointFile = access.GetEndpointFile();
            ASSERT_TRUE( access.ApplySettings( CWorkbenchAgentAccessSettings() ) );
            fixture.Frames( 5 );
            ASSERT_TRUE( CWorkbenchAgentAccess::STATE_OFF == access.GetState() && !access.GetConfirmForm()->IsOpen() && GUCEF_NULL == fixture.context->GetModalRoot() );
            ASSERT_TRUE( 0 == access.GetPendingConfirmationCount() && 0 == access.GetHeldCount() );
            ASSERT_TRUE( agent.socket.WaitForClose() );
            ASSERT_TRUE( !HasBone( fixture, "Extra" ) && !CORE::FileExists( endpointFile ) && fixture.CellText().IsNULLOrEmpty() );
        }

        ASSERT_TRUE( access.ApplySettings( on ) );
        ASSERT_TRUE( access.IsRunning() );
        {
            CAgentTcpClient agent;
            ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
            access.SetPaused( true );
            agent.SendCall( "rig_edit", AgentAddBone );
            ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
            ASSERT_TRUE( access.ApplySettings( CWorkbenchAgentAccessSettings() ) );
            access.SetPaused( false );
            fixture.Wait( 500 );
            ASSERT_TRUE( 0 == access.GetHeldCount() && agent.socket.WaitForClose() && !HasBone( fixture, "Extra" ) );
        }

        ASSERT_TRUE( access.ApplySettings( on ) );
        {
            CAgentTcpClient agent;
            ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
            const CORE::CString id = agent.SendCall( "rig_edit", AgentAddBone );
            ASSERT_TRUE( fixture.WaitForQuestion() );
            ASSERT_TRUE( fixture.Answer( true ) );
            ASSERT_TRUE( agent.Await( fixture, id, response, 60000 ) );
            ASSERT_TRUE( Succeeded( response ) && HasBone( fixture, "Extra" ) );

            // the workbench closes while a question is open
            agent.SendCall( "rig_edit", RenameArguments( "Extra", "Never" ) );
            ASSERT_TRUE( fixture.WaitForQuestion() );
        }
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentCatalogWrites( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Agent access with the group catalog: the preview of asset_tags_set asks nothing; apply asks in the dialog of the workbench, Deny writes nothing and "
                           "Allow writes once; while paused the apply is held and answers busy, or is asked once the person resumes" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentFixture fixture( "agent_catalog", 8000 );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        CWorkbenchAgentAccessSettings settings = fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmPublishOnly );
        settings.SetGroup( "catalog", true );
        ASSERT_TRUE( access.ApplySettings( settings ) );
        fixture.InjectService();
        CAgentTcpClient agent;
        ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
        CORE::CDataNode response;
        const CORE::CString change = "\"storeAssetId\":\"a1\",\"add\":[\"creature\"]";
        const CORE::CString& setTags = ASSETSTORE::CAssetServiceOperations::SetAssetTags;

        ASSERT_TRUE( agent.Call( fixture, "asset_tags_set", "{" + change + "}", response ) && Succeeded( response ) );
        CORE::CString changeToken = Attr( response, "changeToken" );
        ASSERT_TRUE( !changeToken.IsNULLOrEmpty() && !access.GetConfirmForm()->IsOpen() && 0 == fixture.fake->CountCalls( setTags ) );

        CORE::CString id = agent.SendCall( "asset_tags_set", "{" + change + ",\"apply\":true,\"changeToken\":\"" + changeToken + "\"}" );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( access.GetConfirmForm()->GetChange().HasSubstr( "a1", true ) >= 0 && 0 == fixture.fake->CountCalls( setTags ) );
        // a call that is about no shown asset: the heading is a whole sentence all the same
        ASSERT_TRUE( access.GetConfirmForm()->GetHeading().HasSubstr( " asks to make this change:", true ) >= 0 );
        Picture( fixture, "confirm_catalog" );
        ASSERT_TRUE( fixture.Answer( false ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        Note( "asset_tags_set", response );
        ASSERT_TRUE( "not-confirmed" == ErrorCode( response ) && 0 == fixture.fake->CountCalls( setTags ) );

        id = agent.SendCall( "asset_tags_set", "{" + change + ",\"apply\":true,\"changeToken\":\"" + changeToken + "\"}" );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        Note( "asset_tags_set", response );
        ASSERT_TRUE( Succeeded( response ) && 1 == fixture.fake->CountCalls( setTags ) );

        ASSERT_TRUE( agent.Call( fixture, "asset_tags_set", "{" + change + "}", response ) && Succeeded( response ) );
        changeToken = Attr( response, "changeToken" );
        access.SetPaused( true );
        ASSERT_TRUE( agent.Call( fixture, "asset_tags_set", "{" + change + ",\"apply\":true,\"changeToken\":\"" + changeToken + "\"}", response ) );
        ASSERT_TRUE( "busy" == ErrorCode( response ) && ErrorSays( response, "paused" ) && 1 == fixture.fake->CountCalls( setTags ) );
        ASSERT_FALSE( access.GetConfirmForm()->IsOpen() );
        // a preview changes nothing and is not held
        ASSERT_TRUE( agent.Call( fixture, "asset_tags_set", "{" + change + "}", response ) && Succeeded( response ) );
        changeToken = Attr( response, "changeToken" );
        id = agent.SendCall( "asset_tags_set", "{" + change + ",\"apply\":true,\"changeToken\":\"" + changeToken + "\"}" );
        ASSERT_TRUE( fixture.WaitForHeld( 1 ) );
        access.SetPaused( false );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        ASSERT_TRUE( Succeeded( response ) && 2 == fixture.fake->CountCalls( setTags ) );

        // turned off while the apply of the pool waits for the answer
        ASSERT_TRUE( agent.Call( fixture, "asset_tags_set", "{" + change + "}", response ) && Succeeded( response ) );
        changeToken = Attr( response, "changeToken" );
        agent.SendCall( "asset_tags_set", "{" + change + ",\"apply\":true,\"changeToken\":\"" + changeToken + "\"}" );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        ASSERT_TRUE( access.ApplySettings( CWorkbenchAgentAccessSettings() ) );
        fixture.Wait( 500 );
        ASSERT_TRUE( !access.GetConfirmForm()->IsOpen() && agent.socket.WaitForClose() && 2 == fixture.fake->CountCalls( setTags ) );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentPackProject( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Agent access with a pack project that is open: an agent adds an item, the person sees who did it and undoes it, a change based on an older revision is refused, "
                           "and the file is written by a save of the person only" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentFixture fixture( "agent_packproject" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        // the store of this process, as the application opens it
        CAssetSourcesSettings store;
        store.primaryStore.locations[ 0 ].vfsRoot = "avagent/packproject";
        store.primaryStore.locations[ 0 ].fileSystemPath = MakeCleanTestDir( "agent_packproject_store" );
        store.primaryStore.database.database = "avagent/packproject/catalogue";
        ASSERT_TRUE( fixture.shell->InitializeSources( store ) );
        const CORE::CString projectFile = MakeCleanTestDir( "agent_packproject_files" ) + "/sample.packproject.json";
        ASSERT_TRUE( fixture.shell->GetPackWorkspace()->CreateProject( projectFile ) );
        CPackProjectSession& session = *fixture.shell->GetPackProjectSession();
        ASSERT_TRUE( session.IsOpen() );
        CORE::CString fileBefore;
        ASSERT_TRUE( CORE::LoadTextFileAsString( projectFile, fileBefore ) );

        CWorkbenchAgentAccessSettings settings = fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmPublishOnly );
        settings.SetGroup( "catalog", true );
        settings.SetGroup( "author", true );
        ASSERT_TRUE( fixture.access->ApplySettings( settings ) );
        fixture.Frames( 3 );
        CAgentTcpClient agent;
        ASSERT_TRUE( agent.Connect( fixture, "test-pack-agent" ) );
        CORE::CDataNode response;
        const CORE::CString project = "\"project\":\"" + CPackProjectSession::ToolRootId + ":sample.packproject.json\"";
        ASSERT_TRUE( agent.Call( fixture, "packproject_get", "{" + project + "}", response ) && Succeeded( response ) );
        const CORE::CString revision = Attr( response, "revision" );
        ASSERT_TRUE( !revision.IsNULLOrEmpty() );

        const CORE::CString change = "{" + project + ",\"revision\":\"" + revision + "\",\"operations\":[{\"action\":\"add\",\"item\":{\"id\":\"made-by-tool\",\"type\":\"image\"}}]";
        ASSERT_TRUE( agent.Call( fixture, "packproject_items_edit", change + "}", response ) && Succeeded( response ) );
        const CORE::CString changeToken = Attr( response, "changeToken" );
        ASSERT_TRUE( GUCEF_NULL == session.GetProject().FindItem( "made-by-tool" ) && !session.CanUndo() );

        const CORE::CString id = agent.SendCall( "packproject_items_edit", change + ",\"apply\":true" + ( changeToken.IsNULLOrEmpty() ? CORE::CString() : ",\"changeToken\":\"" + changeToken + "\"" ) + "}" );
        ASSERT_TRUE( fixture.WaitForQuestion() );
        const CORE::CString question = fixture.access->GetConfirmForm()->GetHeading() + " / " + fixture.access->GetConfirmForm()->GetChange();
        ASSERT_TRUE( question.HasSubstr( "test-pack-agent", true ) >= 0 && question.HasSubstr( "sample.packproject.json", true ) >= 0 );
        ASSERT_TRUE( fixture.Answer( true ) );
        ASSERT_TRUE( agent.Await( fixture, id, response ) && Succeeded( response ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( GUCEF_NULL != session.GetProject().FindItem( "made-by-tool" ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TestWorkbenchAgentAccess: the history says: " << session.GetUndoText() << " and the question was: " << question );
        ASSERT_TRUE( session.CanUndo() && session.GetUndoText().HasSubstr( "test-pack-agent" ) >= 0 );
        ASSERT_TRUE( session.IsModified() );

        // the revision the agent has is older
        ASSERT_TRUE( agent.Call( fixture, "packproject_items_edit", change + "}", response ) );
        ASSERT_TRUE( "change-conflict" == ErrorCode( response ) );

        ASSERT_TRUE( fixture.SetMode( CPackWorkspace::WorkspaceId ) );
        Picture( fixture, "packproject_edited" );
        ASSERT_TRUE( session.Undo() );
        fixture.Frames( 3 );
        ASSERT_TRUE( GUCEF_NULL == session.GetProject().FindItem( "made-by-tool" ) );
        ASSERT_TRUE( agent.Call( fixture, "packproject_items", "{" + project + "}", response ) && Succeeded( response ) );
        ASSERT_TRUE( ASSETCONVERTER::CCanonicalJson::ToJson( response ).HasSubstr( "made-by-tool" ) < 0 );
        CORE::CString fileAfter;
        ASSERT_TRUE( CORE::LoadTextFileAsString( projectFile, fileAfter ) && fileBefore == fileAfter );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

static void
TestAgentFollowModeAndSettings( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Agent access, follow mode and the settings: with follow mode the tool list is that of the mode shown; the group Agent access of the general settings "
                           "shows the state and writes the preferences; its layout is clean at 1280 x 720 to 3440 x 1440" )
    try
    {
        AGENT_TEST_NEEDS_WINDOW;
        CAgentFixture fixture( "agent_follow" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchAgentAccess& access = *fixture.access;
        CWorkbenchAgentAccessSettings settings = fixture.Settings( CWorkbenchAgentAccessSettings::TransportTcp, CWorkbenchAgentAccessSettings::ConfirmEachWrite );
        settings.followMode = true;
        ASSERT_TRUE( access.ApplySettings( settings ) );
        ASSERT_TRUE( fixture.SetMode( CRiggingWorkspace::WorkspaceId ) );
        CAgentTcpClient agent;
        ASSERT_TRUE( agent.Connect( fixture, "test-tcp-agent" ) );
        CORE::CDataNode response;
        CORE::CString::StringSet names;

        CORE::CString id = agent.Send( "tools/list", CORE::CString::Empty );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        GetToolNames( response, names );
        ASSERT_TRUE( 1 == names.count( "rig_edit" ) && 0 == names.count( "clip_generate" ) );
        ASSERT_TRUE( fixture.SetMode( CAnimatorWorkspace::WorkspaceId ) );
        id = agent.Send( "tools/list", CORE::CString::Empty );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        GetToolNames( response, names );
        ASSERT_TRUE( 1 == names.count( "clip_generate" ) && 0 == names.count( "rig_edit" ) );
        ASSERT_TRUE( fixture.SetMode( CCatalogWorkspace::WorkspaceId ) );
        id = agent.Send( "tools/list", CORE::CString::Empty );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        GetToolNames( response, names );
        ASSERT_TRUE( 0 == names.count( "clip_generate" ) && 0 == names.count( "rig_edit" ) && 1 == names.count( "session_info" ) );

        // without follow mode, the chosen profile
        settings.followMode = false;
        ASSERT_TRUE( access.ApplySettings( settings ) );
        ASSERT_TRUE( access.IsRunning() );
        id = agent.Send( "tools/list", CORE::CString::Empty );
        ASSERT_TRUE( agent.Await( fixture, id, response ) );
        GetToolNames( response, names );
        ASSERT_TRUE( 1 == names.count( "clip_generate" ) && 1 == names.count( "rig_edit" ) );

        // the settings
        CWorkbenchPreferences preferences;
        preferences.agentAccess = settings;
        CWorkbenchSettingsLayer layer( *fixture.shell, preferences );
        ASSERT_TRUE( layer.Create() );
        layer.GetGeneralPage()->SetAgentAccess( &access );
        ASSERT_TRUE( layer.Open() );
        fixture.Frames( 3 );
        CWorkbenchGeneralSettingsForm& general = *layer.GetGeneralPage();
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( access.GetEndpoint(), true ) >= 0 );
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( fixture.ReadToken(), true ) < 0 );
        ASSERT_TRUE( 0 == Lint( fixture, layer.GetForm()->GetRootWidget(), "general settings" ) );
        Picture( fixture, "settings" );

        g_clipboard.Clear();
        GUI::CSecretInput::SetClipboardWriter( &KeepClipboard );
        const bool clicked = fixture.Click( general.GetWidget( "AgentCopyCommand" ) );
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
        ASSERT_TRUE( clicked && g_clipboard.HasSubstr( "tokenFile", true ) >= 0 );
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( "Copied", true ) >= 0 );
        const CORE::CString before = fixture.ReadToken();
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentNewToken" ) ) );
        ASSERT_TRUE( before != fixture.ReadToken() && general.GetAgentStatusText().HasSubstr( "replaced", true ) >= 0 );

        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentFollowMode" ) ) );
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentGroup_publish" ) ) );
        ASSERT_TRUE( fixture.Click( layer.GetForm()->GetWidget( "Ok" ) ) );
        ASSERT_TRUE( preferences.agentAccess.enabled && preferences.agentAccess.followMode && preferences.agentAccess.HasGroup( "publish" ) );
        ASSERT_TRUE( CWorkbenchAgentAccessSettings::TransportTcp == preferences.agentAccess.transport );

        // the group while access is off
        ASSERT_TRUE( access.ApplySettings( CWorkbenchAgentAccessSettings() ) );
        preferences.agentAccess = CWorkbenchAgentAccessSettings();
        ASSERT_TRUE( layer.Open() );
        fixture.Frames( 3 );
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( "off", false ) >= 0 );
        ASSERT_TRUE( 0 == Lint( fixture, layer.GetForm()->GetRootWidget(), "general settings off" ) );
        Picture( fixture, "settings_off" );
        // access that starts while the page is open is shown on it
        CWorkbenchAgentAccessSettings started = settings;
        ASSERT_TRUE( access.ApplySettings( started ) );
        general.ShowAgentState();
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( access.GetEndpoint(), true ) >= 0 );
        ASSERT_TRUE( access.ApplySettings( CWorkbenchAgentAccessSettings() ) );
        general.ShowAgentState();
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( "off", false ) >= 0 );
        layer.GetForm()->Cancel();
        fixture.Frames( 2 );

        // upload folders on the page: a folder needs a licence chosen; Apply keeps what the list shows
        const CORE::CString uploads = MakeCleanTestDir( "agent_follow_uploads" );
        CORE::CreateDirs( uploads + "/models bought for the next release of the game" );
        CORE::CreateDirs( uploads + "/found" );
        preferences.agentAccess = settings;
        preferences.agentAccess.SetGroup( "store", true );
        ASSERT_TRUE( access.ApplySettings( preferences.agentAccess ) );
        ASSERT_TRUE( layer.Open() );
        fixture.Frames( 3 );
        ASSERT_TRUE( GUCEF_NULL != general.GetUploadPathField() );
        GUI::CCombobox* licence = general.GetWidgetAs< GUI::CCombobox >( "AgentUploadLicence" );
        ASSERT_TRUE( GUCEF_NULL != licence && 0 == licence->GetSelectedIndex() );
        general.GetUploadPathField()->SetPath( uploads + "/models bought for the next release of the game" );
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentUploadAdd" ) ) );
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( "licence", false ) >= 0 );
        CORE::CString::StringVector classes;
        CWorkbenchAgentAccessSettings::GetLicenceClasses( classes );
        Int32 owned = -1;
        Int32 unknown = -1;
        for ( size_t c=0; c<classes.size(); ++c )
        {
            if ( "owned" == classes[ c ] )
                owned = (Int32) c + 1;
            if ( "unknown" == classes[ c ] )
                unknown = (Int32) c + 1;
        }
        ASSERT_TRUE( owned > 0 && unknown > 0 );
        licence->SetSelectedIndex( owned );
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentUploadAdd" ) ) );
        general.GetUploadPathField()->SetPath( uploads + "/found" );
        licence->SetSelectedIndex( unknown );
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentUploadAdd" ) ) );
        general.GetUploadPathField()->SetPath( uploads + "/nothere" );
        licence->SetSelectedIndex( owned );
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentUploadAdd" ) ) );
        ASSERT_TRUE( general.GetAgentStatusText().HasSubstr( "no folder", false ) >= 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( 0 == Lint( fixture, layer.GetForm()->GetRootWidget(), "general settings with upload folders" ) );
        for ( UInt32 size=0; size<g_agentSizeCount; ++size )
        {
            fixture.context->SetLogicalResolution( g_agentSizes[ size ][ 0 ], g_agentSizes[ size ][ 1 ] );
            Picture( fixture, "settings_uploads_" + CORE::UInt32ToString( g_agentSizes[ size ][ 0 ] ) );
        }
        fixture.context->SetLogicalResolution( 0, 0 );
        fixture.Frames( 2 );
        ASSERT_TRUE( preferences.agentAccess.uploadRoots.empty() );
        ASSERT_TRUE( fixture.Click( layer.GetForm()->GetWidget( "Ok" ) ) );
        ASSERT_TRUE( 2 == preferences.agentAccess.uploadRoots.size() && "owned" == preferences.agentAccess.uploadRoots[ 0 ].licenceClass &&
                     "unknown" == preferences.agentAccess.uploadRoots[ 1 ].licenceClass );

        // the running access serves them: the tool is offered, the folders are not told to the agent
        ASSERT_TRUE( access.ApplySettings( preferences.agentAccess ) );
        ASSERT_TRUE( access.IsRunning() );
        fixture.InjectService();
        CAgentTcpClient uploader;
        ASSERT_TRUE( uploader.Connect( fixture, "test-upload-agent" ) );
        id = uploader.Send( "tools/list", CORE::CString::Empty );
        ASSERT_TRUE( uploader.Await( fixture, id, response ) );
        GetToolNames( response, names );
        ASSERT_TRUE( 1 == names.count( "local_upload" ) );
        id = uploader.Send( "resources/read", "\"uri\":\"assettools://server/status\"" );
        ASSERT_TRUE( uploader.Await( fixture, id, response ) );
        CORE::CString statusText;
        ASSERT_TRUE( COM::CJsonRpcEndpoint::ToJsonText( response, statusText ) );
        ASSERT_TRUE( statusText.HasSubstr( "uploads-2", true ) >= 0 && statusText.HasSubstr( "agent_follow_uploads", true ) < 0 );
        ASSERT_TRUE( access.DescribeState().HasSubstr( "left out", false ) < 0 );

        // a folder that holds what the workbench keeps is not served, and the person is told
        CWorkbenchAgentAccessSettings holding( preferences.agentAccess );
        CORE::CString why;
        ASSERT_TRUE( holding.AddUploadRoot( fixture.stateDir, "owned", why ) );
        ASSERT_TRUE( access.ApplySettings( holding ) );
        ASSERT_TRUE( access.IsRunning() && access.DescribeState().HasSubstr( "left out", false ) >= 0 );

        ASSERT_TRUE( layer.Open() );
        fixture.Frames( 3 );
        ASSERT_TRUE( fixture.Click( general.GetWidget( "AgentUploadRemove" ) ) );
        ASSERT_TRUE( fixture.Click( layer.GetForm()->GetWidget( "Ok" ) ) );
        ASSERT_TRUE( 1 == preferences.agentAccess.uploadRoots.size() );
        layer.GetGeneralPage()->SetAgentAccess( GUCEF_NULL );
    }
    AGENT_TEST_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchAgentAccessTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.AgentAccess" );

    TestAgentOffByDefault();
    TestAgentTcpConversation();
    TestAgentHttpConversation();
    TestAgentDenied();
    TestAgentTurnRules();
    TestAgentTurnedOff();
    TestAgentCatalogWrites();
    TestAgentPackProject();
    TestAgentFollowModeAndSettings();
}
