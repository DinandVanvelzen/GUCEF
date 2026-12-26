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

#if defined( _WIN32 )
#include "gucef_test_unique.h"
#endif

#include <stdlib.h>
#include <errno.h>
#include <string.h>

#include <Ogre.h>
#include <OgreMeshSerializer.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef GUCEF_AUTH_CAUTHGLOBAL_H
#include "gucefAUTH_CAuthGlobal.h"
#define GUCEF_AUTH_CAUTHGLOBAL_H
#endif /* GUCEF_AUTH_CAUTHGLOBAL_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCLIENT_H
#include "gucefDRNUTILS_CDevicePairingClient.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCLIENT_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCLIENT_H ? */

#ifndef ASSETWORKBENCHLIB_CSTORECONNECTIONTASKCONSUMER_H
#include "AssetWorkbenchLib_CStoreConnectionTaskConsumer.h"
#define ASSETWORKBENCHLIB_CSTORECONNECTIONTASKCONSUMER_H
#endif /* ASSETWORKBENCHLIB_CSTORECONNECTIONTASKCONSUMER_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#include "gucefVFS_CVfsThreadPolicyScope.h"
#define GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H
#endif /* GUCEF_VFS_CVFSTHREADPOLICYSCOPE_H ? */

#ifndef GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H
#include "gucefASSETSTORE_CRemoteAssetShares.h"
#define GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H
#endif /* GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H ? */

#ifndef GUCEF_VFS_CVFSREMOTESTATISTICS_H
#include "gucefVFS_CVfsRemoteStatistics.h"
#define GUCEF_VFS_CVFSREMOTESTATISTICS_H
#endif /* GUCEF_VFS_CVFSREMOTESTATISTICS_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#include "gucefASSETSTORE_CLocalAssetStoreService.h"
#define GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CLOCALASSETSTORESERVICE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#include "gucefASSETSTORE_CAssetPackIndexLoader.h"
#define GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKINDEXLOADER_H ? */

#ifndef GUCEF_GUI_CLAYOUTLINT_H
#include "gucefGUI_CLayoutLint.h"
#define GUCEF_GUI_CLAYOUTLINT_H
#endif /* GUCEF_GUI_CLAYOUTLINT_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H
#include "gucefDRNUTILS_CRemoteServiceConnection.h"
#define GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICECONNECTION_H ? */

#ifndef GUCEF_ASSETSTORE_CREMOTEASSETSTORESERVICE_H
#include "gucefASSETSTORE_CRemoteAssetStoreService.h"
#define GUCEF_ASSETSTORE_CREMOTEASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CREMOTEASSETSTORESERVICE_H ? */

#include "gucefASSETSTORE_CAssetPipelineRequest.h"
#include "gucefASSETSTORE_CAssetPipelineOperations.h"

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchStageOGRE_COgreWorkbenchMaterials.h"
#include "AssetWorkbenchLib_CWorkbenchPackDecorator.h"
#include "AssetConverterLib.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetCacheEntry.h"
#include "AssetConverterLib_CConversionReport.h"
#include "AssetConverterLib_CContentHash.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestFakeSourceStore.h"
#include "TestWorkbenchRemoteWorld.h"
#include "TestWorkbenchLogWatch.h"
#include "TestAssetWorkbenchRemoteStore.h"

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
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The pack folder ("<site folder>/<pack name>") of a VFS path of the original area of a pack of the store */
CORE::CString
PackFolderOfVfs( const CORE::CString& vfsPath )
{
    const Int32 at = vfsPath.HasSubstr( "/original/", false );
    CORE::CString area, packFolder, rest;
    if ( at < 0 || !ASSETSTORE::CPackStorageLayout::SplitAreaPath( vfsPath.CutChars( (UInt32) at + 1, true ), area, packFolder, rest ) )
        return CORE::CString::Empty;
    return packFolder;
}

/** The code of a pairing that no server knows: valid characters, wrong value */
const char* const WrongCode = "AAAAAAAAAAAAAAAA";

/** Keeps the states of the connection in the order they came, and counts the other events */
class CConnectionRecorder : public CORE::CObserver
{
    public:

    GUCEF::vector< Int32 > states;
    UInt32 ready;
    UInt32 lost;
    UInt32 paired;
    UInt32 servicesChanged;
    bool serviceValidWhenLost;

    explicit CConnectionRecorder( CWorkbenchStoreConnection& connection )
        : CORE::CObserver(), states(), ready( 0 ), lost( 0 ), paired( 0 ), servicesChanged( 0 ), serviceValidWhenLost( false ), m_connection( connection )
    {
        SubscribeTo( &connection );
    }

    virtual ~CConnectionRecorder() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CWorkbenchStoreConnection::StateChangedEvent == id )
        {
            const CORE::TCloneableInt32* state = static_cast< const CORE::TCloneableInt32* >( eventData );
            if ( GUCEF_NULL != state && ( states.empty() || states.back() != state->GetData() ) )
                states.push_back( state->GetData() );
        }
        else
        if ( CWorkbenchStoreConnection::ServiceReadyEvent == id )
            ++ready;
        else
        if ( CWorkbenchStoreConnection::ServiceLostEvent == id )
        {
            ++lost;
            serviceValidWhenLost = !m_connection.GetService().IsNULL();
        }
        else
        if ( CWorkbenchStoreConnection::PairedEvent == id )
            ++paired;
        else
        if ( CWorkbenchStoreConnection::ServicesChangedEvent == id )
            ++servicesChanged;
    }

    bool Saw( CWorkbenchStoreConnection::TState state ) const
    {
        for ( size_t i=0; i<states.size(); ++i )
            if ( states[ i ] == (Int32) state )
                return true;
        return false;
    }

    private:

    CWorkbenchStoreConnection& m_connection;
};

/** Counts how often the sources page changed its service */
class CServiceChangedCounter : public CORE::CObserver
{
    public:

    UInt32 count;

    explicit CServiceChangedCounter( CAssetSourcesPane& pane ) : CORE::CObserver(), count( 0 ) { SubscribeTo( &pane, CAssetSourcesPane::ServiceChangedEvent ); }

    virtual ~CServiceChangedCounter() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( CAssetSourcesPane::ServiceChangedEvent == id )
            ++count;
    }
};

/** Pumps the pulse generator (the host, the connection and the events live on it) until the condition is true, at most the time given */
template < typename TCondition >
bool
PumpUntilTrue( WBREMOTETEST::CRemoteWorld& world, TCondition condition, UInt32 maxMs = 20000 )
{
    const UInt64 resolution = MT::PrecisionTimerResolution();
    const UInt64 start = MT::PrecisionTickCount();
    while ( ( MT::PrecisionTickCount() - start ) * 1000 / resolution < maxMs )
    {
        world.pulse->ForceDirectPulse();
        if ( condition() )
            return true;
        MT::PrecisionDelay( 3 );
    }
    return condition();
}

/** The workbench with its settings layer, its credential stores and its primary store (of this process), as the application makes it, and a window */
class CRemoteFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CWorkbenchShell* shell;
    CWorkbenchPreferences preferences;
    CWorkbenchSettingsLayer* layer;
    CWorkbenchCredentials* credentials;
    CAssetSourcesSettings sourcesSettings;
    CORE::CString dir;
    bool sourcesOpened;
    bool ready;

    CRemoteFixture( const CORE::CString& name, UInt64 remoteCacheBytes = 0 )
        : contextPtr(), context( GUCEF_NULL ), window( GUCEF_NULL ), mounter(), shell( GUCEF_NULL ), preferences(), layer( GUCEF_NULL ), credentials( GUCEF_NULL ),
          sourcesSettings(), dir(), sourcesOpened( false ), ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        if ( !shell->Initialize( *context, GUCEF_NULL, MakeCleanTestDir( name + "_cache" ) ) )
            return;
        // the credential stores of the workbench, in a folder of the test: the pairing is kept in the key file store of the sessions
        credentials = GUCEF_NEW CWorkbenchCredentials();
        credentials->Open( dir + "/auth" );
        credentials->GetKeyringStore().SetKeyringParameters( 64, 1, 1 );
        credentials->Install();
        shell->SetCredentials( credentials );
        shell->SetAuthManager( &AUTH::CAuthGlobal::Instance()->GetManager() );
        layer = GUCEF_NEW CWorkbenchSettingsLayer( *shell, preferences );
        if ( !layer->Create() )
            return;
        const CORE::CString storeDir = dir + "/store";
        CORE::CreateDirs( storeDir );
        const CORE::CString root = "avstore/" + name;
        sourcesSettings.primaryStore.locations[ 0 ].vfsRoot = root;
        sourcesSettings.primaryStore.locations[ 0 ].fileSystemPath = storeDir;
        sourcesSettings.primaryStore.database.database = root + "/catalogue";
        sourcesSettings.primaryStore.analysisConcurrency = 2;
        if ( remoteCacheBytes > 0 )
            sourcesSettings.remoteFiles.maxCacheBytes = remoteCacheBytes;
        sourcesOpened = shell->InitializeSources( sourcesSettings );
        layer->BindSources();
        ready = true;
    }

    ~CRemoteFixture()
    {
        GUCEF_DELETE layer;
        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        if ( GUCEF_NULL != credentials )
        {
            credentials->Shutdown();
            GUCEF_DELETE credentials;
        }
        contextPtr.Unlink();
        mounter.UnmountAll();
    }

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            CORE::CCoreGlobal::Instance()->GetPulseGenerator()->ForceDirectPulse();
            shell->Update( 5 );
            window->RenderFrame( &pixels );
            MT::PrecisionDelay( 2 );
        }
        return pixels;
    }

    template < typename TCondition >
    bool WaitFor( TCondition condition, UInt32 maxFrames = 4000 )
    {
        for ( UInt32 i=0; i<maxFrames; ++i )
        {
            if ( condition() )
                return true;
            Frames( 1 );
            MT::PrecisionDelay( 4 );
        }
        return condition();
    }

    CWorkbenchStoreConnection& Connection( void ) { return *shell->GetStoreConnection(); }
    CAssetSourcesPane& Pane( void ) { return *shell->GetSources(); }

    /** Pairs with the code through the connection and waits for it to end (connected, or the reason) */
    bool PairWithCode( WBREMOTETEST::CRemoteWorld& world, const CORE::CString& code )
    {
        AUTH::CSecretString secret( code );
        if ( !Connection().Pair( secret ) )
            return false;
        return WaitFor( [&]() { return !Connection().IsBusy() && CWorkbenchStoreConnection::STATE_CONNECTING != Connection().GetState() && CWorkbenchStoreConnection::STATE_PAIRING != Connection().GetState(); } );
    }
};

/** The output of the console */
CORE::CString
ConsoleText( CWorkbenchSettingsLayer& layer )
{
    GUI::CTextbox* output = layer.GetConsole()->GetWidgetAs< GUI::CTextbox >( "Output" );
    return GUCEF_NULL != output ? output->GetTextAsString() : CORE::CString::Empty;
}

CORE::CString
TextOf( GUI::CWidget* widget )
{
    return GUCEF_NULL != widget ? widget->GetProperty( GUI::EWidgetProperty_Text ) : CORE::CString( "no widget" );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestRemoteStorePreferences( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteStore: the settings of the remote store default to worker.lan:47400, pairing port 47401 and the look on the network, survive a settings tree, and addresses are cleaned" )
    try
    {
        CWorkbenchPreferences preferences;
        ASSERT_TRUE( "worker.lan:47400" == preferences.remoteEndpoint && 47401 == preferences.remotePairingPort && preferences.remoteLanDiscovery && !preferences.remoteConnectAtStart );
        preferences.remoteEndpoint = "10.0.0.7:47400";
        preferences.remotePairingPort = 47555;
        preferences.remoteLanDiscovery = false;
        preferences.remoteConnectAtStart = true;
        CORE::CDataNode section( "AssetWorkbench" );
        preferences.Save( section );
        CWorkbenchPreferences loaded;
        loaded.Load( section );
        ASSERT_TRUE( "10.0.0.7:47400" == loaded.remoteEndpoint && 47555 == loaded.remotePairingPort && !loaded.remoteLanDiscovery && loaded.remoteConnectAtStart );
        // settings of before the remote store keep the defaults
        CWorkbenchPreferences old;
        old.Load( CORE::CDataNode( "AssetWorkbench" ) );
        ASSERT_TRUE( "worker.lan:47400" == old.remoteEndpoint && old.remoteLanDiscovery );
        // no secret is among the settings
        ASSERT_TRUE( GUCEF_NULL == section.FindChild( "PairingCode" ) && !section.IsAttribute( "PairingCode" ) );

        ASSERT_TRUE( "worker.lan:47400" == CWorkbenchStoreConnection::NormaliseEndpoint( "  tcp://worker.lan:47400/ " ) );
        ASSERT_TRUE( "worker.lan" == CWorkbenchStoreConnection::GetHostOf( "tcp://worker.lan:47400" ) && "worker.lan" == CWorkbenchStoreConnection::GetHostOf( "worker.lan" ) );

        // the words of a refused pairing say what to do
        ASSERT_TRUE( CStoreConnectionTaskConsumer::DescribePairingFailure( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_WRONG_CODE, CORE::CString::Empty ).HasSubstr( "not accepted" ) >= 0 );
        ASSERT_TRUE( CStoreConnectionTaskConsumer::DescribePairingFailure( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_UNREACHABLE, CORE::CString::Empty ).HasSubstr( "Open pairing on the server" ) >= 0 );
        ASSERT_TRUE( CStoreConnectionTaskConsumer::DescribePairingFailure( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_SERVER_PROOF, CORE::CString::Empty ).HasSubstr( "not trusted" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStoreDiscovery( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: a store service that announces itself is found on the network (here the loopback interface) and offered, never trusted; choosing it makes its address the address and its pairing port the pairing port" )
    try
    {
        WBREMOTETEST::CRemoteWorld world( "discover", true );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        AUTH::CMemoryCredentialStore store;
        CWorkbenchStoreConnection connection;
        ASSERT_TRUE( connection.Initialize( &store ) );
        CConnectionRecorder recorder( connection );
        connection.SetSettings( world.MakeConnectionSettings( true ) );
        // the endpoint of the settings stays the primary path: it is cleared here so that the found service is the only address
        connection.SetEndpoint( CORE::CString::Empty );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() );

        ASSERT_TRUE( connection.Discover() && connection.IsBusy() );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCOVERING == connection.GetState() && connection.GetStateText().HasSubstr( "Looking" ) >= 0 );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return !connection.IsBusy(); }, 15000 ) );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() && 1 == recorder.servicesChanged );
        const CWorkbenchStoreConnection::TDiscoveredVector& found = connection.GetDiscoveredServices();
        ASSERT_TRUE( 1 == found.size() );
        if ( 1 == found.size() )
        {
            ASSERT_TRUE( "Workbench test store" == found[ 0 ].displayName );
            ASSERT_TRUE( world.GetEndpoint() == found[ 0 ].endpoint && "127.0.0.1" == found[ 0 ].host );
            ASSERT_TRUE( world.hostSettings.pairingPort == found[ 0 ].pairingPort );
            ASSERT_FALSE( found[ 0 ].keyFingerprint.IsNULLOrEmpty() );
            ASSERT_TRUE( CWorkbenchStoreConnection::DescribeService( found[ 0 ] ).HasSubstr( "Workbench test store" ) >= 0 );
            ASSERT_TRUE( connection.SelectService( 0 ) && world.GetEndpoint() == connection.GetEndpoint() );
            ASSERT_TRUE( "tcp://127.0.0.1:" + CORE::ToString( world.hostSettings.pairingPort ) == connection.GetPairingEndpoint() );
        }
        ASSERT_FALSE( connection.SelectService( 5 ) );
        // being found does not pair or connect anything
        ASSERT_FALSE( connection.IsPaired() || connection.IsConnected() );

        // the look can be switched off
        CWorkbenchStoreConnection::SSettings off = world.MakeConnectionSettings( false );
        connection.SetSettings( off );
        ASSERT_FALSE( connection.Discover() );
        connection.Shutdown();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStoreConnection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteStore: a wrong code is refused in plain words, the right code pairs and connects, the service describes itself, a dropped link goes offline and comes back by itself, the search goes through the service, disconnect and connect again with the kept pairing" )
    try
    {
        WBREMOTETEST::CRemoteWorld world( "connect" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        AUTH::CMemoryCredentialStore store;
        CWorkbenchStoreConnection connection;
        ASSERT_TRUE( connection.Initialize( &store ) );
        CConnectionRecorder recorder( connection );
        CORE::CString code;
        ASSERT_TRUE( world.OpenPairing( code, error ) );
        connection.SetSettings( world.MakeConnectionSettings() );

        // not paired yet: connecting says what to do, and nothing is tried
        ASSERT_FALSE( connection.IsPaired() );
        ASSERT_FALSE( connection.Connect() );
        ASSERT_TRUE( connection.GetErrorText().HasSubstr( "not paired" ) >= 0 && connection.GetErrorText().HasSubstr( "pairing" ) >= 0 );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() );

        // a wrong code
        AUTH::CSecretString wrong( ( CORE::CString( WrongCode ) ) );
        ASSERT_TRUE( connection.Pair( wrong ) );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_PAIRING == connection.GetState() && connection.IsBusy() );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return !connection.IsBusy() && CWorkbenchStoreConnection::STATE_PAIRING != connection.GetState(); } ) );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() && !connection.IsPaired() && recorder.Saw( CWorkbenchStoreConnection::STATE_PAIRING ) );
        ASSERT_TRUE( connection.GetErrorText().HasSubstr( "not accepted" ) >= 0 && connection.GetErrorText().HasSubstr( code ) < 0 );
        ASSERT_TRUE( 0 == recorder.paired && 0 == recorder.ready );

        // no code at all
        AUTH::CSecretString none;
        ASSERT_FALSE( connection.Pair( none ) );
        ASSERT_TRUE( connection.GetErrorText().HasSubstr( "code" ) >= 0 );

        // the right code: paired, and connected after it
        AUTH::CSecretString secret( code );
        ASSERT_TRUE( connection.Pair( secret ) );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        ASSERT_TRUE( connection.IsPaired() && connection.IsConnected() && connection.GetErrorText().IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == recorder.paired && 1 == recorder.ready && recorder.Saw( CWorkbenchStoreConnection::STATE_CONNECTING ) );
        ASSERT_TRUE( "gucef.assetstore.test" == connection.GetServerName() && !connection.GetServerVersion().IsNULLOrEmpty() );
        ASSERT_TRUE( connection.GetServiceInfo().HasCapability( "catalogue" ) && connection.GetServiceInfo().roles.count( "owner" ) > 0 );
        ASSERT_TRUE( connection.GetServerSummary().HasSubstr( "gucef.assetstore.test" ) >= 0 && connection.GetServerSummary().HasSubstr( "catalogue" ) >= 0 );
        ASSERT_TRUE( connection.GetStateText().HasSubstr( "Connected to 127.0.0.1" ) >= 0 && connection.GetStoreLabel().HasSubstr( "gucef.assetstore.test" ) >= 0 );
        // the code is nowhere in what the connection tells
        ASSERT_TRUE( connection.GetStateText().HasSubstr( code ) < 0 && connection.GetServerSummary().HasSubstr( code ) < 0 && connection.GetStoreLabel().HasSubstr( code ) < 0 );

        // the search goes to the service of the server: its pack is found
        ASSETSTORE::TAssetStoreServicePtr service = connection.GetService();
        ASSERT_TRUE( !service.IsNULL() && !service->IsInProcess() && "remote" == service->GetType() );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == service->Search( query, page ) && 2 == page.m_total );

        // the link drops: offline while it is down, then connected again by itself, with the same service
        DRNUTILS::CRemoteServiceConnection* link = static_cast< ASSETSTORE::CRemoteAssetStoreService* >( service.GetPointerAlways() )->GetConnection();
        ASSERT_TRUE( GUCEF_NULL != link );
        link->DropLink();
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return recorder.Saw( CWorkbenchStoreConnection::STATE_OFFLINE ); }, 8000 ) );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); }, 15000 ) );
        ASSERT_TRUE( service.GetPointerAlways() == connection.GetService().GetPointerAlways() && 1 == recorder.ready );
        ASSERT_TRUE( link->GetReconnectAttemptCount() >= 1 );
        page = ASSETSTORE::CAssetSearchResultPage();
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == service->Search( query, page ) && 2 == page.m_total );
        service.Unlink();

        // disconnect: the application is told while the service is still there, then it is gone; the pairing is kept
        connection.Disconnect();
        ASSERT_TRUE( 1 == recorder.lost && recorder.serviceValidWhenLost );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() && connection.GetService().IsNULL() && connection.IsPaired() );

        // connect again with what was kept: no code
        ASSERT_TRUE( connection.Connect() );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        ASSERT_TRUE( 2 == recorder.ready );

        // another connection object with the same store is paired already
        connection.Disconnect();
        CWorkbenchStoreConnection second;
        ASSERT_TRUE( second.Initialize( &store ) && second.IsPaired() );
        second.Shutdown();

        // forgetting the pairing: connect says so again
        ASSERT_TRUE( connection.ForgetPairing() && !connection.IsPaired() );
        ASSERT_FALSE( connection.Connect() );
        connection.Shutdown();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStoreUnreachable( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: a paired computer whose service is not there is told so in plain words and tries again with a backoff until the service is back or the person disconnects" )
    try
    {
        WBREMOTETEST::CRemoteWorld world( "unreachable" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        AUTH::CMemoryCredentialStore store;
        CWorkbenchStoreConnection connection;
        ASSERT_TRUE( connection.Initialize( &store ) );
        CConnectionRecorder recorder( connection );
        CORE::CString code;
        ASSERT_TRUE( world.OpenPairing( code, error ) );
        connection.SetSettings( world.MakeConnectionSettings() );
        AUTH::CSecretString secret( code );
        ASSERT_TRUE( connection.Pair( secret, false ) );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return !connection.IsBusy() && connection.IsPaired(); } ) );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() && 0 == recorder.ready );

        // the service goes away (its host stops)
        world.StopHost();
        CWorkbenchStoreConnection::SSettings settings = connection.GetSettings();
        settings.connectTimeoutMs = 2000;
        settings.retryFirstMaxMs = 0;                             // the delays are random up to their bound, none at all is one of them
        connection.SetSettings( settings );
        ASSERT_TRUE( connection.Connect() );
        // an attempt that failed is told as waiting for the next one, which starts on a later update even without a delay
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return connection.GetErrorText().HasSubstr( "cannot be reached" ) >= 0; }, 15000 ) );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_CONNECTING == connection.GetState() && connection.GetStateText().HasSubstr( "Trying again" ) >= 0 );
        ASSERT_TRUE( connection.GetStateText().HasSubstr( "Cannot reach" ) >= 0 );

        // the service comes back: the next attempt connects
        ASSERT_TRUE( world.StartHost( error ) );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); }, 30000 ) );
        ASSERT_TRUE( 1 == recorder.ready && connection.GetErrorText().IsNULLOrEmpty() );

        // a person who disconnects ends the attempts
        connection.Disconnect();
        world.StopHost();
        ASSERT_TRUE( connection.Connect() );
        ASSERT_TRUE( PumpUntilTrue( world, [&]() { return connection.GetStateText().HasSubstr( "Trying again" ) >= 0; }, 15000 ) );
        connection.Disconnect();
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() );
        world.Pump( 3000 );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() && 1 == recorder.ready );
        connection.Shutdown();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStoreWorkbench( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: connected, the Sources tab, the search, the details, the transfers and the bulk conversion work on the remote service and the tab says which store it is; a drop keeps the view and the service; disconnect falls back to the store of this computer" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "workbench" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbclient_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        CWorkbenchStoreConnection& connection = fixture.Connection();
        CConnectionRecorder recorder( connection );
        CServiceChangedCounter changed( pane );

        // before: the store of this computer, nothing to tell
        ASSETSTORE::CIAssetStoreService* local = pane.GetService();
        ASSERT_TRUE( GUCEF_NULL != local && local->IsInProcess() && !pane.IsUsingRemoteService() && pane.GetServiceLabel().IsNULLOrEmpty() );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        form->SetText( "sword" );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching(); } ) );
        ASSERT_TRUE( 0 == form->GetPage().total );
        ASSERT_TRUE( connection.GetSettings().endpoint.IsNULLOrEmpty() );

        // the pairing is kept in the key file store of the workbench credentials
        CORE::CString code;
        ASSERT_TRUE( world.OpenPairing( code, error ) );
        connection.SetSettings( world.MakeConnectionSettings() );
        ASSERT_TRUE( fixture.PairWithCode( world, code ) );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState() && connection.IsPaired() );
        ASSERT_TRUE( 1 == recorder.ready );

        // the page works on the remote service now
        ASSERT_TRUE( pane.IsUsingRemoteService() && pane.GetService() == connection.GetService().GetPointerAlways() && 1 == changed.count );
        ASSERT_TRUE( pane.GetServiceLabel().HasSubstr( world.GetEndpoint() ) >= 0 );
        fixture.Frames( 3 );
        ASSERT_TRUE( pane.GetServiceStateText().HasSubstr( "Remote store " + world.GetEndpoint() ) == 0 && pane.GetServiceStateText().HasSubstr( "connected" ) >= 0 );
        // the state of the connection is the line above the list of the stores
        GUI::CWidget* serviceLine = pane.GetControl( "ServiceState" );
        ASSERT_TRUE( GUCEF_NULL != serviceLine && serviceLine->GetBoolProperty( "Visible" ) && TextOf( serviceLine ).HasSubstr( world.GetEndpoint() ) >= 0 );
        ASSERT_TRUE( pane.GetStoreCount() >= 1 && "Primary store" == pane.GetStoreLine( 0 ) );

        // the search is the search of the server: its pack, which this computer does not have
        form->SetText( "sword" );
        form->Search();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching() && 2 == form->GetPage().total; } ) );
        CORE::CString modelKey;
        for ( UInt32 i=0; i<form->GetShownRowCount(); ++i )
            if ( "sword_model" == form->GetShownRow( i ).title )
                modelKey = form->GetShownRow( i ).key;
        ASSERT_TRUE( !modelKey.IsNULLOrEmpty() );

        // the details: the asset and its pack, asked of the service without the interface waiting
        ASSERT_TRUE( form->SelectResult( modelKey ) );
        const CORE::CDataNode& data = fixture.shell->GetInspector()->GetData();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return "sword_model" == data.GetAttributeValue( "Name" ).AsString( CORE::CString::Empty, true ); } ) );
        const CORE::CDataNode* packNode = data.FindChild( "Pack" );
        ASSERT_TRUE( GUCEF_NULL != packNode && "Sword Pack" == packNode->GetAttributeValue( "Title" ).AsString( CORE::CString::Empty, true ) );

        // the transfers and the jobs are the jobs of the service; the bulk conversion is a controller of it
        ASSERT_TRUE( GUCEF_NULL != pane.GetTransferModel() && GUCEF_NULL != fixture.shell->GetJobsForm() );
        ASSERT_TRUE( !pane.GetSelectedPackId().IsNULLOrEmpty() );
        ASSERT_TRUE( GUCEF_NULL != fixture.shell->GetBulkConversionForm() );

        // adding a pack of this computer to a remote store is not possible yet and says so, instead of ingesting into the wrong store
        ASSERT_FALSE( pane.AddDiskPack( world.WritePack( "Other" ) ) );
        ASSERT_TRUE( pane.GetStartedIngestCount() == 0 );

        // the link drops: the service stays in use, the view stays, the search works again when it is back
        DRNUTILS::CRemoteServiceConnection* link = static_cast< ASSETSTORE::CRemoteAssetStoreService* >( pane.GetService() )->GetConnection();
        ASSERT_TRUE( GUCEF_NULL != link );
        link->DropLink();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return recorder.Saw( CWorkbenchStoreConnection::STATE_OFFLINE ); } ) );
        ASSERT_TRUE( pane.IsUsingRemoteService() && 2 == form->GetPage().total );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); }, 6000 ) );
        ASSERT_TRUE( pane.IsUsingRemoteService() && 1 == recorder.ready && 1 == changed.count );
        form->SetText( "sword model" );
        form->Search();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching() && form->GetPage().total >= 1; } ) );

        // disconnect: the store of this computer again, with its own (empty) catalogue
        connection.Disconnect();
        ASSERT_TRUE( !pane.IsUsingRemoteService() && pane.GetService() == local && 2 == changed.count && pane.GetServiceLabel().IsNULLOrEmpty() );
        form->SetText( "sword" );
        form->Search();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching(); } ) );
        ASSERT_TRUE( 0 == form->GetPage().total && pane.GetServiceStateText().IsNULLOrEmpty() );
        fixture.Frames( 3 );

        // and the remote store again, with what was kept: no code
        ASSERT_TRUE( connection.Connect() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState() && pane.IsUsingRemoteService(); } ) );
        form->SetText( "sword" );
        form->Search();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching() && 2 == form->GetPage().total; } ) );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "remote_sources_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStorePage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: the settings page Remote store and the menu entry File, Connect to store: the address of the settings, the wrong code in words, the field emptied, pairing and connecting, the service shown, Disconnect, Apply keeps the address, and no layout lint findings" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "page" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        CRemoteFixture fixture( "wbclient_page" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CWorkbenchShell& shell = *fixture.shell;
        CWorkbenchSettingsLayer& layer = *fixture.layer;
        CWorkbenchRemoteStoreForm* page = layer.GetRemotePage();
        ASSERT_TRUE( GUCEF_NULL != page );
        CWorkbenchStoreConnection& connection = fixture.Connection();

        // the menu has the entry and it opens the settings at the page
        ASSERT_TRUE( shell.GetMenuBar()->GetProperty( GUI::EWidgetProperty_Items ).HasSubstr( "File/Connect to store..." ) >= 0 );
        ASSERT_TRUE( "File/Connect to store..." == shell.GetMenuPathOfAction( CWorkbenchShell::ActionConnectStore ) );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionConnectStore ) && layer.IsOpen() );
        fixture.Frames( 3 );
        ASSERT_TRUE( layer.GetForm()->GetWidget( "Pages" )->GetProperty( "Tabs" ).HasSubstr( "Remote store" ) >= 0 );
        ASSERT_TRUE( page->GetRootWidget()->GetBoolProperty( "Visible" ) );

        // the address of the settings is the default one, the look on the network is on, and nothing is connected
        ASSERT_TRUE( "worker.lan:47400" == page->GetEndpointText() && page->IsLanDiscoveryChecked() );
        ASSERT_TRUE( page->GetStateText().HasSubstr( "Not connected" ) >= 0 && page->GetErrorText().IsNULLOrEmpty() && page->GetServerInfoText().HasSubstr( "Not connected" ) >= 0 );

        // a service that is not there: the connect says that this computer is not paired
        ASSERT_TRUE( page->SetEndpointText( world.GetEndpoint() ) );
        ASSERT_FALSE( page->RequestConnect() );
        ASSERT_TRUE( page->GetErrorText().HasSubstr( "not paired" ) >= 0 );

        // a wrong code: refused in words, the field is empty afterwards
        CORE::CString code;
        ASSERT_TRUE( world.OpenPairing( code, error ) );
        CWorkbenchStoreConnection::SSettings settings = world.MakeConnectionSettings();
        connection.SetSettings( settings );
        ASSERT_TRUE( page->SetPairingCode( WrongCode ) && page->HasPairingCode() );
        ASSERT_TRUE( page->RequestPair() && !page->HasPairingCode() );
        ASSERT_TRUE( page->GetStateText().HasSubstr( "Pairing" ) >= 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return page->GetErrorText().HasSubstr( "not accepted" ) >= 0; } ) );
        ASSERT_TRUE( page->GetStateText().HasSubstr( "Not connected" ) >= 0 && TextOf( page->GetWidget( "StateText" ) ).HasSubstr( code ) < 0 );

        // the right code: paired and connected, the service shown
        ASSERT_TRUE( page->SetPairingCode( code ) && page->RequestPair() && !page->HasPairingCode() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( page->GetStateText().HasSubstr( "Connected to" ) >= 0 && page->GetErrorText().IsNULLOrEmpty() );
        ASSERT_TRUE( page->GetServerInfoText().HasSubstr( "gucef.assetstore.test" ) >= 0 && page->GetServerInfoText().HasSubstr( "catalogue" ) >= 0 );
        ASSERT_TRUE( page->GetWidget( "Disconnect" )->GetBoolProperty( "Enabled" ) && !page->GetWidget( "Connect" )->GetBoolProperty( "Enabled" ) );
        ASSERT_TRUE( fixture.Pane().IsUsingRemoteService() );
        // the code is in no widget of the page
        const CORE::CString allText = TextOf( page->GetWidget( "StateText" ) ) + TextOf( page->GetWidget( "ErrorText" ) ) + TextOf( page->GetWidget( "ServerInfo" ) ) + TextOf( page->GetWidget( "Endpoint" ) ) + TextOf( page->GetWidget( "PairingCode" ) ) + TextOf( page->GetWidget( "PairHint" ) );
        ASSERT_TRUE( allText.HasSubstr( code ) < 0 );

        // Apply keeps the address and the switch in the preferences
        ASSERT_TRUE( page->SetEndpointText( "tcp://127.0.0.1:" + CORE::ToString( world.hostSettings.sessionPort ) + "/" ) );
        ASSERT_TRUE( layer.GetForm()->Apply() );
        ASSERT_TRUE( world.GetEndpoint() == fixture.preferences.remoteEndpoint && fixture.preferences.remoteLanDiscovery );
        ASSERT_TRUE( world.GetEndpoint() == connection.GetEndpoint() );

        // Disconnect
        ASSERT_TRUE( page->RequestDisconnect() );
        fixture.Frames( 3 );
        ASSERT_TRUE( page->GetStateText().HasSubstr( "Not connected" ) >= 0 && !fixture.Pane().IsUsingRemoteService() );
        ASSERT_TRUE( page->GetWidget( "Connect" )->GetBoolProperty( "Enabled" ) && !page->GetWidget( "Disconnect" )->GetBoolProperty( "Enabled" ) );
        ASSERT_TRUE( page->RequestConnect() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        layer.GetForm()->Cancel();

        // the page has no layout lint findings of the severity warning and above, at the sizes of the other pages
        const Int32 widths[] = { 0, 1000 };
        const Int32 heights[] = { 0, 700 };
        for ( UInt32 size=0; size<2; ++size )
        {
            fixture.context->SetLogicalResolution( widths[ size ], heights[ size ] );
            ASSERT_TRUE( layer.Open( "Remote store" ) );
            fixture.Frames( 3 );
            GUI::CLayoutLintOptions options;
            options.root = page->GetRootWidget();
            GUI::TLayoutLintFindingVector findings;
            GUI::CLayoutLint lint;
            lint.Run( *fixture.context, options, findings );
            const UInt32 problems = GUI::CLayoutLint::CountAtLeast( findings, GUI::LAYOUTLINTSEVERITY_WARNING );
            if ( 0 != problems )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Remote store lint at " << widths[ size ] << "x" << heights[ size ] << ": " << GUI::CLayoutLint::Report( findings, 20 ) );
            ASSERT_TRUE( 0 == problems );
            if ( 0 == size )
                DumpPicture( fixture.Frames( 3 ), "remote_page_" + CORE::CString( GetTestRenderer() ) );
            layer.GetForm()->Cancel();
            fixture.context->SetLogicalResolution( 0, 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStoreConsole( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: the console commands remote, connect, pair and disconnect, and the command line options --store-endpoint and --store-pair-code" )
    try
    {
        // the command line
        {
            char program[] = "AssetWorkbench";
            char endpoint[] = "--store-endpoint";
            char endpointValue[] = "10.1.2.3:47400";
            char pairOption[] = "--store-pair-code";
            char pairValue[] = "ABCD-EFGH-JKMN-PQRS";
            char* argv[] = { program, endpoint, endpointValue, pairOption, pairValue };
            CWorkbenchApp app( 5, argv );
            ASSERT_TRUE( app.ParseCommandLine() );
            ASSERT_TRUE( "10.1.2.3:47400" == app.GetStoreEndpoint() && app.HasStorePairCode() );
            // the code does not stay in the argument list
            ASSERT_TRUE( CORE::CString( pairValue ).HasSubstr( "ABCD" ) < 0 );
            char missing[] = "--store-endpoint";
            char* wrong[] = { program, missing };
            CWorkbenchApp bad( 2, wrong );
            ASSERT_FALSE( bad.ParseCommandLine() );
        }

        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "console" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        CRemoteFixture fixture( "wbclient_console" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CWorkbenchSettingsLayer& layer = *fixture.layer;
        CWorkbenchConsoleCommands* commands = layer.GetCommands();
        CWorkbenchStoreConnection& connection = fixture.Connection();
        ASSERT_TRUE( GUCEF_NULL != commands );
        bool hasCommand[ 4 ] = { false, false, false, false };
        for ( UInt32 i=0; i<commands->GetCommandCount(); ++i )
        {
            const CORE::CString name = commands->GetCommandName( i );
            hasCommand[ 0 ] = hasCommand[ 0 ] || "connect" == name;
            hasCommand[ 1 ] = hasCommand[ 1 ] || "pair" == name;
            hasCommand[ 2 ] = hasCommand[ 2 ] || "disconnect" == name;
            hasCommand[ 3 ] = hasCommand[ 3 ] || "remote" == name;
        }
        ASSERT_TRUE( hasCommand[ 0 ] && hasCommand[ 1 ] && hasCommand[ 2 ] && hasCommand[ 3 ] );

        CORE::CString code;
        ASSERT_TRUE( world.OpenPairing( code, error ) );
        connection.SetSettings( world.MakeConnectionSettings() );

        ASSERT_TRUE( commands->Run( "remote" ) );
        ASSERT_TRUE( ConsoleText( layer ).HasSubstr( "State: disconnected" ) >= 0 && ConsoleText( layer ).HasSubstr( "not paired" ) >= 0 );
        // connect without pairing says what to do
        ASSERT_TRUE( commands->Run( "connect" ) );
        ASSERT_TRUE( ConsoleText( layer ).HasSubstr( "not paired" ) >= 0 && ConsoleText( layer ).HasSubstr( "Pair" ) >= 0 );
        ASSERT_TRUE( commands->Run( "pair" ) && ConsoleText( layer ).HasSubstr( "Usage: pair <code>" ) >= 0 );
        // a wrong code
        ASSERT_TRUE( commands->Run( CORE::CString( "pair " ) + WrongCode ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !connection.IsBusy() && CWorkbenchStoreConnection::STATE_PAIRING != connection.GetState(); } ) );
        ASSERT_TRUE( commands->Run( "remote" ) && ConsoleText( layer ).HasSubstr( "Problem: The pairing code was not accepted" ) >= 0 );
        // the right code
        ASSERT_TRUE( commands->Run( "pair " + code ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        ASSERT_TRUE( commands->Run( "remote" ) );
        ASSERT_TRUE( ConsoleText( layer ).HasSubstr( "State: connected" ) >= 0 && ConsoleText( layer ).HasSubstr( "Service: gucef.assetstore.test" ) >= 0 && ConsoleText( layer ).HasSubstr( "this computer is paired" ) >= 0 );
        ASSERT_TRUE( fixture.Pane().IsUsingRemoteService() );
        // disconnect, then connect to an address
        ASSERT_TRUE( commands->Run( "disconnect" ) && !fixture.Pane().IsUsingRemoteService() && ConsoleText( layer ).HasSubstr( "Disconnected" ) >= 0 );
        ASSERT_TRUE( commands->Run( "connect " + world.GetEndpoint() ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        ASSERT_TRUE( world.GetEndpoint() == connection.GetEndpoint() );
        ASSERT_TRUE( commands->Run( "disconnect" ) );
        // the help lists them
        ASSERT_TRUE( commands->Run( "help" ) && ConsoleText( layer ).HasSubstr( "connect [host:port]" ) >= 0 && ConsoleText( layer ).HasSubstr( "pair <code>" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}


/*-------------------------------------------------------------------------*/

namespace {

/** Paired and connected to a world, with the mounts of the remote files below a prefix of their own (the service is in this process too) */
bool
ConnectFixture( CRemoteFixture& fixture, WBREMOTETEST::CRemoteWorld& world )
{
    fixture.Pane().SetRemoteMountPrefix( "client" );
    fixture.Pane().SetRemoteCacheFolder( fixture.dir + "/remote_cache" );
    CORE::CString code;
    CORE::CString error;
    if ( !world.OpenPairing( code, error ) )
        return false;
    fixture.Connection().SetSettings( world.MakeConnectionSettings() );
    return fixture.PairWithCode( world, code ) && CWorkbenchStoreConnection::STATE_CONNECTED == fixture.Connection().GetState() && fixture.Pane().IsUsingRemoteService() &&
           GUCEF_NULL != fixture.Pane().GetRemoteFiles();
}

/** The keys of the rows of a search: the model and the picture of the sword pack */
bool
FindSwordKeys( CRemoteFixture& fixture, CORE::CString& modelKey, CORE::CString& textureKey )
{
    GUI::CAssetSearchForm* form = fixture.Pane().GetSearchForm();
    form->SetText( "sword" );
    form->Search();
    if ( !fixture.WaitFor( [&]() { return !form->IsSearching() && 2 == form->GetPage().total; } ) )
        return false;
    for ( UInt32 i=0; i<form->GetShownRowCount(); ++i )
    {
        if ( "sword_model" == form->GetShownRow( i ).title )
            modelKey = form->GetShownRow( i ).key;
        if ( "sword_d" == form->GetShownRow( i ).title )
            textureKey = form->GetShownRow( i ).key;
    }
    return !modelKey.IsNULLOrEmpty() && !textureKey.IsNULLOrEmpty();
}

/** Keeps the text that an event of a pane carries */
class CPathRecorder : public CORE::CObserver
{
    public:

    UInt32 count;
    CORE::CString last;

    CPathRecorder( CORE::CNotifier* notifier, const CORE::CEvent& eventId ) : CORE::CObserver(), count( 0 ), last()
    {
        SubscribeTo( notifier, eventId );
    }

    virtual ~CPathRecorder() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::TCloneableString* text = static_cast< const CORE::TCloneableString* >( eventData );
        if ( GUCEF_NULL != text )
        {
            ++count;
            last = text->GetData();
        }
    }
};

/** A file through the VFS in pieces; false when it cannot be opened */
bool
ReadThroughVfs( const CORE::CString& path, CORE::CDynamicBuffer& content )
{
    VFS::TBasicVfsResourcePtr file = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( path, "rb", false );
    if ( file.IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( access.IsNULL() )
        return false;
    content.Clear( false );
    UInt8 piece[ 16384 ];
    while ( true )
    {
        const UInt32 read = access->Read( piece, 1, sizeof( piece ) );
        if ( 0 == read )
            break;
        content.Append( piece, read );
    }
    return content.GetDataSize() > 0;
}

/** A quad of four vertices exported as a cooked mesh file of the disk (as the cooked output tests do) */
bool
WriteCookedQuadFile( COgreWorkbenchStage& stage, const CORE::CString& diskPath )
{
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* quad = sceneManager->createManualObject( "RemoteCookedQuadMaker" );
    quad->begin( COgreWorkbenchMaterials::VertexColoursMaterialName.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->colour( 0.9f, 0.2f, 0.1f, 1.0f );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( "RemoteCookedQuadForTheFile", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    sceneManager->destroyManualObject( quad );
    CORE::CreatePathDirectories( diskPath );
    bool written = false;
    try
    {
        FILE* handle = fopen( diskPath.C_String(), "wb" );
        if ( GUCEF_NULL != handle )
        {
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::FileHandleDataStream( diskPath.STL_String(), handle, Ogre::DataStream::WRITE ) );
            Ogre::MeshSerializer serializer;
            serializer.exportMesh( mesh.get(), stream );
            stream->close();
        }
        written = CORE::FileExists( diskPath );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestRemoteFiles: The cooked mesh cannot be written: " << e.getFullDescription() );
    }
    Ogre::MeshManager::getSingleton().remove( mesh );
    return written;
}

}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStoreReconnect( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: a session that ends connected is connected again at the next start (the address and the state kept in the preferences, an indicator while it connects), a service that is not there leaves the store of this computer in use with one message, the status and Retry now, the switch turns it off, and a disconnect by the person clears it" )
    try
    {
        // the preferences keep the switch, the state and the address
        {
            CWorkbenchPreferences preferences;
            ASSERT_TRUE( preferences.remoteReconnect && !preferences.remoteLastConnected && preferences.remoteLastEndpoint.IsNULLOrEmpty() && !preferences.ShouldReconnectAtStart() );
            preferences.remoteLastConnected = true;
            preferences.remoteLastEndpoint = "10.1.2.3:47400";
            preferences.remoteReconnect = false;
            CORE::CDataNode section( "AssetWorkbench", GUCEF_DATATYPE_OBJECT );
            preferences.Save( section );
            CWorkbenchPreferences loaded;
            loaded.Load( section );
            ASSERT_TRUE( loaded.remoteLastConnected && "10.1.2.3:47400" == loaded.remoteLastEndpoint && !loaded.remoteReconnect && !loaded.ShouldReconnectAtStart() );
            loaded.remoteReconnect = true;
            ASSERT_TRUE( loaded.ShouldReconnectAtStart() );
        }

        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "reconnect" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        CRemoteFixture fixture( "wbclient_reconnect" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CWorkbenchShell& shell = *fixture.shell;
        CWorkbenchPreferences& preferences = shell.GetPreferences();
        CWorkbenchStoreConnection& connection = fixture.Connection();
        CWorkbenchConsoleCommands* commands = fixture.layer->GetCommands();
        CWorkbenchRemoteStoreForm* page = fixture.layer->GetRemotePage();
        ASSERT_TRUE( GUCEF_NULL != commands && GUCEF_NULL != page );

        // nothing to connect to again before a connection was made
        ASSERT_FALSE( shell.ReconnectLastSession() );

        // a connection that is made is kept as the store of the last session
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ASSERT_TRUE( preferences.remoteLastConnected && world.GetEndpoint() == preferences.remoteLastEndpoint );
        ASSERT_TRUE( commands->Run( "remote" ) && ConsoleText( *fixture.layer ).HasSubstr( "the last session was connected to " + world.GetEndpoint() ) >= 0 );

        // the person disconnects: the next start uses the store of this computer
        ASSERT_TRUE( commands->Run( "disconnect" ) && !fixture.Pane().IsUsingRemoteService() );
        ASSERT_TRUE( !preferences.remoteLastConnected && !preferences.ShouldReconnectAtStart() );
        ASSERT_FALSE( shell.ReconnectLastSession() );

        // as the start after a session that ended connected: the address of the settings is another one, the store of the last session is the one connected to,
        // the connect is a task with an indicator and the workbench works on the store of this computer until it is there
        preferences.remoteLastConnected = true;
        CWorkbenchStoreConnection::SSettings settings = connection.GetSettings();
        settings.endpoint = "worker.lan:47400";
        connection.SetSettings( settings );
        ASSERT_TRUE( shell.ReconnectLastSession() );
        ASSERT_TRUE( CWorkbenchStoreConnection::STATE_CONNECTING == connection.GetState() && !fixture.Pane().IsUsingRemoteService() );
        ASSERT_TRUE( shell.GetActivityService().GetActiveCount() > 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        ASSERT_TRUE( world.GetEndpoint() == connection.GetActiveEndpoint() && fixture.Pane().IsUsingRemoteService() && preferences.remoteLastConnected );
        fixture.Frames( 2 );
        ASSERT_TRUE( 0 == shell.GetActivityService().GetActiveCount() );
        // the Catalog shows the remote store: the browser goes to its original area; the page and the status strip say where to and as what, Connect is done
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return shell.GetPendingStoreBrowsePath().IsNULLOrEmpty(); }, 1000 ) );
        ASSERT_TRUE( "/client/avstore/remote_reconnect/original" == browser->GetCurrentDirectory() );
        ASSERT_TRUE( !connection.GetDeviceId().IsNULLOrEmpty() && connection.GetStateText().HasSubstr( "Connected to " + world.GetEndpoint() ) >= 0 && connection.GetStateText().HasSubstr( "as device " + connection.GetDeviceId() ) >= 0 );
        shell.RefreshJobSummary();
        ASSERT_TRUE( shell.GetFrame()->GetStatusStrip()->GetCellText( CWorkbenchShell::StatusCellRemote ).HasSubstr( "Connected to " + world.GetEndpoint() ) >= 0 );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionConnectStore ) && fixture.layer->IsOpen() );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Connected" == TextOf( page->GetWidget( "Connect" ) ) && !page->GetWidget( "Connect" )->GetBoolProperty( "Enabled" ) && page->GetWidget( "Disconnect" )->GetBoolProperty( "Enabled" ) );
        ASSERT_TRUE( world.GetEndpoint() == page->GetEndpointText() && page->GetStateText().HasSubstr( "as device" ) >= 0 );
        // a browser that the person moved after the connect keeps its place; a disconnect takes a browser in the remote store back to the VFS of this computer
        connection.Disconnect();
        ASSERT_TRUE( CWorkbenchShell::VfsRootName == browser->GetCurrentRootName() && browser->GetCurrentDirectory().HasSubstr( "/client/" ) < 0 );
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::LocalFilesRootName, CORE::CString::Empty ) );
        preferences.remoteLastConnected = true;
        ASSERT_TRUE( shell.ReconnectLastSession() );
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchStoreConnection::STATE_CONNECTED == connection.GetState(); } ) );
        fixture.Frames( 20 );
        ASSERT_TRUE( shell.GetPendingStoreBrowsePath().IsNULLOrEmpty() && CWorkbenchShell::VfsRootName == browser->GetCurrentRootName() );
        fixture.Frames( 5 );

        // the service is not there at the start (its host stopped; the endpoints of the pairing are tried too): the store of this computer stays in use, one message
        // says so (not one per attempt), the status strip and the page follow the attempts, the page offers Retry now and the console has remote retry;
        // a disconnect ends the attempts (that a service that comes back is connected to by the next attempt is a test of the connection above)
        connection.Disconnect();
        preferences.remoteLastConnected = true;
        world.StopHost();
        const CORE::CString nobody = world.GetEndpoint();
        settings = connection.GetSettings();
        settings.connectTimeoutMs = 2000;
        settings.retryFirstMaxMs = 0;
        settings.retryBaseMs = 4000;
        settings.retryMaxMs = 30000;
        connection.SetSettings( settings );
        // the messages that say the store cannot be reached (a busy machine adds others of its own: the stalls of frames)
        GUI::CReportViewForm* report = shell.GetReport();
        auto unreachableMessages = [&]() { UInt32 count = 0; for ( UInt32 i=0; i<report->GetEntryCount(); ++i ) if ( report->GetEntry( i ).message.HasSubstr( "cannot be reached" ) >= 0 ) ++count; return count; };
        const UInt32 warningsBefore = unreachableMessages();
        ASSERT_TRUE( shell.ReconnectLastSession() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return connection.IsRetrying(); }, 6000 ) );
        // what holds between two attempts is looked at before the next pulse: the delay of the first new attempt is 0, so it
        // starts with the next update of the connection and the texts say "Connecting" from then on
        ASSERT_TRUE( !fixture.Pane().IsUsingRemoteService() && connection.GetStateText().HasSubstr( "Cannot reach " + nobody ) >= 0 );
        shell.RefreshJobSummary();
        ASSERT_TRUE( shell.GetFrame()->GetStatusStrip()->GetCellText( CWorkbenchShell::StatusCellRemote ).HasSubstr( "Cannot reach " + nobody ) >= 0 );
        fixture.Frames( 5 );
        ASSERT_TRUE( warningsBefore + 1 == unreachableMessages() );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionConnectStore ) && fixture.layer->IsOpen() );
        // (between two attempts: the page follows within a frame)
        ASSERT_TRUE( fixture.WaitFor( [&]() { return connection.IsRetrying() && "Retry now" == TextOf( page->GetWidget( "Connect" ) ); }, 6000 ) );
        ASSERT_TRUE( page->GetWidget( "Connect" )->GetBoolProperty( "Enabled" ) && page->IsReconnectChecked() );
        // Retry now and remote retry try at once; failed attempts after the first add no message
        ASSERT_TRUE( page->RequestConnect() && !connection.IsRetrying() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return connection.IsRetrying(); }, 6000 ) );
        ASSERT_TRUE( commands->Run( "remote retry" ) && !connection.IsRetrying() && ConsoleText( *fixture.layer ).HasSubstr( "Trying again" ) >= 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return connection.IsRetrying(); }, 6000 ) );
        fixture.Frames( 5 );
        ASSERT_TRUE( warningsBefore + 1 == unreachableMessages() );
        ASSERT_TRUE( page->RequestDisconnect() && CWorkbenchStoreConnection::STATE_DISCONNECTED == connection.GetState() && !preferences.remoteLastConnected );
        fixture.Frames( 3 );
        ASSERT_TRUE( "Connect" == TextOf( page->GetWidget( "Connect" ) ) );
        ASSERT_TRUE( commands->Run( "remote retry" ) && ConsoleText( *fixture.layer ).HasSubstr( "no connect that waits" ) >= 0 );

        // the switch: off on the page (Apply) or with the console, and the start does not connect
        preferences.remoteLastConnected = true;
        ASSERT_TRUE( page->SetReconnectChecked( false ) && page->ApplySettings() && !preferences.remoteReconnect );
        ASSERT_TRUE( preferences.remoteLastConnected && !preferences.ShouldReconnectAtStart() );
        ASSERT_FALSE( shell.ReconnectLastSession() );
        ASSERT_TRUE( commands->Run( "remote reconnect on" ) && preferences.remoteReconnect );
        ASSERT_TRUE( commands->Run( "remote reconnect off" ) && !preferences.remoteReconnect );
        ASSERT_FALSE( shell.ReconnectLastSession() );
        ASSERT_TRUE( commands->Run( "remote reconnect on" ) && preferences.ShouldReconnectAtStart() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesOpen( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteFiles: a result of the remote store opens in the 3D view and the texture view from the files of the service: the Fetching state, the block cache on this computer, no read of the interface thread waits, the files are not on the disk of this computer" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbfiles" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbfiles_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ASSETSTORE::CRemoteAssetShares* files = pane.GetRemoteFiles();
        ASSERT_TRUE( GUCEF_NULL != files && files->IsMounted( "avstore/remote_wbfiles" ) && GUCEF_NULL != pane.GetFetchJobs() );
        // the mounter adopted the location: the paths of the catalogue open (here below the prefix of the test)
        CAssetMounter::SMount mount;
        CORE::CString relative;
        ASSERT_TRUE( fixture.mounter.FindMount( "client/avstore/remote_wbfiles/original/x", mount, relative ) && mount.remote );

        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        ASSERT_TRUE( form->SelectResult( modelKey ) );

        // opening: the page says that it fetches, then the views open the file of the cache
        CPathRecorder opened( &pane, CAssetSourcesPane::AssetOpenRequestedEvent );
        ASSERT_TRUE( form->OpenResult( modelKey ) );
        ASSERT_TRUE( pane.IsRemoteOpenBusy() && pane.GetRemoteOpenText().HasSubstr( "Fetching sword_model" ) == 0 );
        ASSERT_TRUE( pane.GetStoreStatusText().HasSubstr( "Fetching sword_model" ) == 0 );
        // a change of the catalogue forgets the lists of the folders between the end of the transfer and the frame that takes it: they are read again first
        ASSETSTORE::TRemoteFileTransferPtr transfer;
        ASSERT_TRUE( fixture.WaitFor( [&]() { for ( UInt32 id=1; id<1000 && transfer.IsNULL(); ++id ) transfer = pane.GetFetchJobs()->GetTransfer( id ); return !transfer.IsNULL() || opened.count > 0; } ) );
        for ( UInt32 i=0; i<2000 && !transfer.IsNULL() && !transfer->IsEnded(); ++i )
            MT::PrecisionDelay( 5 );
        ASSERT_TRUE( !transfer.IsNULL() && transfer->IsEnded() && 0 == opened.count );
        files->ForgetMetadata();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == opened.count; } ) );
        ASSERT_TRUE( opened.last.HasSubstr( "client/avstore/remote_wbfiles/original/" ) == 0 && opened.last.HasSubstr( "sword_model.gltf" ) > 0 && !pane.IsRemoteOpenBusy() && pane.GetRemoteOpenText().IsNULLOrEmpty() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ASSETKIND_MODEL == fixture.shell->GetShownKind(); } ) );
        ASSERT_TRUE( CAssetMounter::NormalizePath( opened.last ) == fixture.shell->GetShownPath() );

        // what the cache holds: the file set of the asset; the disk of this computer has none of the files of the store
        VFS::CVfsRemoteStatistics statistics;
        ASSERT_TRUE( files->GetStatistics( statistics ) );
        ASSERT_TRUE( statistics.usedBytes > 0 && statistics.entries >= 1 );
        // (the store of this computer has the folders of its areas, and nothing in them)
        VFS::CVFS::TStringVector ownOriginals;
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( ownOriginals, fixture.sourcesSettings.primaryStore.locations[ 0 ].vfsRoot + "/original", true, true, CORE::CString::Empty );
        ASSERT_TRUE( ownOriginals.empty() );
        ASSERT_TRUE( statistics.bytesFetched > 0 && statistics.fetchCalls >= 1 );

        // a picture of the pack opens in the texture view
        ASSERT_TRUE( form->SelectResult( textureKey ) && form->OpenResult( textureKey ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ASSETKIND_IMAGE == fixture.shell->GetShownKind(); } ) );
        ASSERT_TRUE( 2 == pane.GetRemoteOpenCount() );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "remote_files_open_" + CORE::CString( GetTestRenderer() ) );

        // a pack: its folder is listed in the background and then shown in the content browser
        CPathRecorder folders( &pane, CAssetSourcesPane::FolderOpenRequestedEvent );
        CORE::CString packKey;
        for ( UInt32 i=0; i<form->GetShownRowCount(); ++i )
            if ( 0 == form->GetShownRow( i ).key.HasSubstr( "pack:" ) )
                packKey = form->GetShownRow( i ).key;
        form->SetText( "sword" );
        if ( !packKey.IsNULLOrEmpty() )
        {
            ASSERT_TRUE( form->OpenResult( packKey ) );
            ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == folders.count; } ) );
            ASSERT_TRUE( folders.last.HasSubstr( "client/avstore/remote_wbfiles/original/" ) == 0 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesReferenced( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteFiles: the picture that a model names is fetched with it although the catalogue does not relate it to the model, and the resource group of the pack finds it" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbreferenced" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbreferenced_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();

        // a picture that is in the folders of the pack on the server and that the model names (the model of the test names "checker.png"), but that no asset of the catalogue holds
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) );
        CORE::CString sourceVfs;
        for ( size_t i=0; i<page.m_hits.size(); ++i )
            if ( "sword_model" == page.m_hits[ i ].m_name )
                sourceVfs = page.m_hits[ i ].m_vfsPath;
        ASSERT_TRUE( !sourceVfs.IsNULLOrEmpty() );
        const Int32 at = sourceVfs.HasSubstr( "/original/", false );
        ASSERT_TRUE( at > 0 );
        const CORE::CString packFolder = PackFolderOfVfs( sourceVfs );
        ASSERT_TRUE( WriteTestPng( world.directory + "/store/original/" + packFolder + "/Textures/checker.png", 8, 8 ) );
        const CORE::CString pictureService = "avstore/remote_wbreferenced/original/" + packFolder + "/Textures/checker.png";

        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        ASSERT_TRUE( form->SelectResult( modelKey ) );
        ASSETSTORE::CRemoteAssetShares* files = pane.GetRemoteFiles();
        ASSERT_TRUE( GUCEF_NULL != files );
        CPathRecorder opened( &pane, CAssetSourcesPane::AssetOpenRequestedEvent );
        ASSERT_TRUE( form->OpenResult( modelKey ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == opened.count; } ) );

        // the picture is in the cache of the files, and the group of the pack has it as a resource
        ASSETSTORE::CIRemoteFileSource::SFileInfo info;
        ASSERT_TRUE( files->GetFileInfo( pictureService, info ) && info.exists && info.size > 0 );
        ASSERT_TRUE( files->IsFileCached( pictureService, info.size ) );
        CORE::CString relative;
        const CORE::CString group = fixture.mounter.GetResourceGroup( "client/avstore/remote_wbreferenced/original/" + packFolder + "/sword_model.gltf", relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() && Ogre::ResourceGroupManager::getSingleton().resourceExists( group.STL_String(), "checker.png" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesCooked( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteFiles: the cooked Ogre output of a model of the remote store (the layout of version 2: original, intermediate and gucef-ogre3d per pack) is found through the VFS of the remote files, fetched with the model and shown instead of the quick look" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbcooked" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbcooked_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();

        // the cooked output on the server: the cooked mesh in the cooked area of the pack and the cache entry of the converter in its intermediate area
        CORE::CString modelId;
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) );
        CORE::CString sourceVfs;
        for ( size_t i=0; i<page.m_hits.size(); ++i )
            if ( "sword_model" == page.m_hits[ i ].m_name )
                sourceVfs = page.m_hits[ i ].m_vfsPath;
        ASSERT_TRUE( !sourceVfs.IsNULLOrEmpty() );
        const CORE::CString root = "avstore/remote_wbcooked";
        const Int32 at = sourceVfs.HasSubstr( "/original/", false );
        ASSERT_TRUE( at > 0 );
        const CORE::CString packFolder = PackFolderOfVfs( sourceVfs );
        const CORE::CString cookedVfs = root + "/gucef-ogre3d/" + packFolder + "/desktop/" + packFolder + "/sword_model.mesh";
        ASSERT_TRUE( WriteCookedQuadFile( OgreStageOf( *fixture.shell ), world.directory + "/store/gucef-ogre3d/" + packFolder + "/desktop/" + packFolder + "/sword_model.mesh" ) );
        ASSETCONVERTER::CAssetCacheEntry entry;
        entry.m_assetPath = "sword_model.gltf";
        entry.m_sourceHash = ASSETCONVERTER::CContentHash::HashFile( sourceVfs );
        entry.m_settingsHash = "settings";
        // the converter of the server is of another version than the one of this process: the server judges its own output, the workbench does not call it stale
        entry.m_plugins[ "converter:AssetConverterLib" ] = ASSETCONVERTER::CAssetConverterGlobal::GetConverterVersion() - 1;
        ASSETCONVERTER::CConversionReportFile intermediate;
        intermediate.path = root + "/intermediate/" + packFolder + "/sword_model.glb";
        entry.m_files.push_back( intermediate );
        ASSETCONVERTER::CConversionReportFile cooked;
        cooked.path = cookedVfs;
        cooked.profile = "desktop";
        entry.m_files.push_back( cooked );
        entry.ComputeKey();
        ASSERT_TRUE( entry.Save( ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( root + "/intermediate/" + packFolder, "sword_model.gltf" ) ) );

        // connected: opening the result fetches the model and its cooked files (found through the VFS of the remote files) and the views show the cooked output
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        ASSERT_TRUE( form->SelectResult( modelKey ) );
        CPathRecorder opened( &pane, CAssetSourcesPane::AssetOpenRequestedEvent );
        ASSERT_TRUE( form->OpenResult( modelKey ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == opened.count; } ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ASSETKIND_MODEL == fixture.shell->GetShownKind() && !fixture.shell->IsOpening(); } ) );
        ASSERT_TRUE( CORE::CString( "cooked Ogre v1 output (gucef-ogre3d)" ) == fixture.shell->GetShownSourceDescription() );
        ASSERT_TRUE( 4 == fixture.shell->GetModelView().GetStatistics().vertexCount );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "remote_files_cooked_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesDownload( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteFiles: Download to folder and Keep offline: a job in the jobs list and the transfer queue with progress, the files digest checked in the folder, the console command download, and what is kept offline opens from the cache while the service is gone" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbdownload" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbdownload_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        ASSERT_TRUE( form->SelectResult( modelKey ) && !pane.GetSelectedPackId().IsNULLOrEmpty() );

        // the button of the page and the box above it
        GUI::CWidget* download = pane.GetControl( "Download" );
        GUI::CWidget* keep = pane.GetControl( "KeepOffline" );
        ASSERT_TRUE( GUCEF_NULL != download && download->GetBoolProperty( "Visible" ) && GUCEF_NULL != keep && keep->GetBoolProperty( "Visible" ) );
        GUI::CWidget* addDisk = pane.GetControl( "AddDisk" );
        ASSERT_TRUE( GUCEF_NULL != addDisk && !addDisk->GetBoolProperty( "Visible" ) );

        // the download of the selected result (an asset with its file set) through the page
        const CORE::CString target = fixture.dir + "/downloaded";
        CORE::DeleteDir( target, true );
        CORE::CString message;
        ASSERT_FALSE( pane.DownloadSelected( CORE::CString::Empty, message ) || message.IsNULLOrEmpty() );
        ASSERT_TRUE( pane.DownloadSelected( target, message ) );
        ASSERT_TRUE( 1 == pane.GetFetchJobs()->GetActiveCount() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status && "download" == pane.GetFetchJobs()->GetLastEnded().kind );
        // it is a job of the workbench: in the jobs list, finished, with its words
        ASSETSTORE::TAssetJobEntryVector jobs;
        fixture.shell->GetJobRegistry().GetJobs( jobs );
        bool listed = false;
        for ( size_t i=0; i<jobs.size(); ++i )
            if ( "download" == jobs[ i ].kind && ASSETSTORE::ASSETJOB_STATE_DONE == jobs[ i ].state )
                listed = true;
        ASSERT_TRUE( listed || pane.GetFetchJobs()->GetLastEnded().bytes < 1024 * 1024 );
        CORE::CDynamicBuffer downloaded;
        ASSERT_TRUE( CORE::FileExists( target + "/sword_model.gltf" ) && downloaded.LoadContentFromFile( target + "/sword_model.gltf" ) && downloaded.GetDataSize() > 100 );

        // the whole pack through the console: the same as the button
        const CORE::CString packId = pane.GetSelectedPackId();
        const CORE::CString packTarget = fixture.dir + "/downloaded_pack";
        ASSETSTORE::CAssetPackRecord pack0;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetService()->GetPack( packId, pack0 ) );
        CORE::DeleteDir( packTarget, true );
        ASSERT_TRUE( pane.DownloadPack( packId, packTarget, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status );
        ASSERT_TRUE( CORE::DirExists( packTarget ) && CORE::FileExists( packTarget + "/" + ASSETSTORE::CPackStorageLayout( pack0.m_rootPath ).GetPackFolder() + "/sword_model.gltf" ) );

        // keep offline of the selected result (an asset: its file set with its companion files), then of its whole pack, then the service goes:
        // the files of the pack are read from the cache, anything else says why not
        ASSERT_TRUE( pane.KeepSelectedOffline( true, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status && "offline" == pane.GetFetchJobs()->GetLastEnded().kind );
        VFS::CVfsRemoteStatistics statistics;
        ASSERT_TRUE( pane.GetRemoteFiles()->GetStatistics( statistics ) );
        ASSERT_TRUE( statistics.pinnedEntries >= 1 && statistics.pinnedBytes > 0 );
        ASSERT_TRUE( pane.KeepPackOffline( packId, true, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status && "offline" == pane.GetFetchJobs()->GetLastEnded().kind );
        ASSERT_TRUE( pane.GetRemoteFiles()->GetStatistics( statistics ) );
        ASSERT_TRUE( statistics.pinnedEntries >= 2 && statistics.pinnedBytes > 0 );
        ASSETSTORE::CAssetPackRecord pack;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetService()->GetPack( packId, pack ) );
        const CORE::CString original = "client/avstore/remote_wbdownload/original/" + ASSETSTORE::CPackStorageLayout( pack.m_rootPath ).GetPackFolder() + "/sword_model.gltf";
        world.StopServer();
        fixture.Frames( 10 );
        CORE::CDynamicBuffer offline;
        ASSERT_TRUE( ReadThroughVfs( original, offline ) && offline.GetDataSize() == downloaded.GetDataSize() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesCompanions( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteFiles: a single asset is downloaded and kept offline with its companion files from the relations of the catalogue (its texture); for an asset without relations the files its model names are found by name" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbcompanion" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) );
        CORE::CString modelId, packId, sourceVfs;
        for ( size_t i=0; i<page.m_hits.size(); ++i )
            if ( "sword_model" == page.m_hits[ i ].m_name )
            {
                modelId = page.m_hits[ i ].m_assetId;
                packId = page.m_hits[ i ].m_packId;
                sourceVfs = page.m_hits[ i ].m_vfsPath;
            }
        ASSERT_TRUE( !modelId.IsNULLOrEmpty() && !packId.IsNULLOrEmpty() );
        const Int32 at = sourceVfs.HasSubstr( "/original/", false );
        ASSERT_TRUE( at > 0 );
        const CORE::CString packFolder = PackFolderOfVfs( sourceVfs );
        // a picture that the model names (checker.png) but that no relation leads to: the fallback finds it, the relations do not need it
        ASSERT_TRUE( WriteTestPng( world.directory + "/store/original/" + packFolder + "/Textures/checker.png", 8, 8 ) );

        CRemoteFixture fixture( "wbcompanion_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );

        // without relations: the file set has the model only, the download finds the picture the model names
        ASSETSTORE::CAssetFileSet files;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetService()->GetAssetFileSet( modelId, files ) && 0 == files.relationCount && !files.companionsTruncated );
        CORE::CString message;
        const CORE::CString plain = fixture.dir + "/companion_plain";
        CORE::DeleteDir( plain, true );
        ASSERT_TRUE( pane.DownloadAsset( modelId, plain, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status );
        ASSERT_TRUE( CORE::FileExists( plain + "/sword_model.gltf" ) && CORE::FileExists( plain + "/Textures/checker.png" ) );
        ASSERT_FALSE( CORE::FileExists( plain + "/Textures/sword_d.png" ) );

        // the relation of the model to its texture, as the loader of a pack index writes it into the catalogue of the server
        ASSETSTORE::CLocalAssetStoreService* local = static_cast< ASSETSTORE::CLocalAssetStoreService* >( world.serverService.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != local && GUCEF_NULL != local->GetPrimaryStore() );
        ASSETSTORE::CAssetCatalogue::TRow relation;
        relation[ "from_asset" ] = CORE::CVariant( modelId );
        relation[ "kind" ] = CORE::CVariant( CORE::CString( "usesTexture" ) );
        relation[ "to_asset" ] = CORE::CVariant( ASSETSTORE::CAssetPackIndexLoader::MakeResourceId( packId, "Textures/sword_d.png" ) );
        relation[ "pack_id" ] = CORE::CVariant( packId );
        ASSETSTORE::CAssetCatalogue::TRowVector rows;
        rows.push_back( relation );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == local->GetPrimaryStore()->GetCatalogue().Write( "relations", rows ) );

        // with the relation: the file set of the service holds the texture, the download takes it and the name search is not asked
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetService()->GetAssetFileSet( modelId, files ) && 1 == files.relationCount );
        bool listed = false;
        for ( size_t f=0; f<files.files.size(); ++f )
            listed = listed || ( "referenced" == files.files[ f ].role && files.files[ f ].path.EndsWith( "/Textures/sword_d.png" ) && !files.files[ f ].digest.IsNULLOrEmpty() );
        ASSERT_TRUE( listed );
        const CORE::CString related = fixture.dir + "/companion_related";
        CORE::DeleteDir( related, true );
        ASSERT_TRUE( pane.DownloadAsset( modelId, related, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status );
        ASSERT_TRUE( CORE::FileExists( related + "/sword_model.gltf" ) && CORE::FileExists( related + "/Textures/sword_d.png" ) );
        ASSERT_FALSE( CORE::FileExists( related + "/Textures/checker.png" ) );
        CORE::CDynamicBuffer texture;
        ASSERT_TRUE( texture.LoadContentFromFile( related + "/Textures/sword_d.png" ) && texture.GetDataSize() > 0 );

        // keep offline of the selected asset: its file set with the texture is pinned in the cache
        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        ASSERT_TRUE( pane.GetSearchForm()->SelectResult( modelKey ) );
        ASSERT_TRUE( pane.KeepSelectedOffline( true, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == pane.GetFetchJobs()->GetLastEnded().status && "offline" == pane.GetFetchJobs()->GetLastEnded().kind );
        const CORE::CString textureService = "avstore/remote_wbcompanion/original/" + packFolder + "/Textures/sword_d.png";
        ASSETSTORE::CIRemoteFileSource::SFileInfo info;
        ASSERT_TRUE( pane.GetRemoteFiles()->GetFileInfo( textureService, info ) && info.exists && pane.GetRemoteFiles()->IsFileCached( textureService, info.size ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesThumbnails( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteFiles: the pictures of the results come from the service for the visible rows only, in one batch, and are kept on this computer; a render of the workbench is put on the service" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbthumbs" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbthumbs_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        ASSERT_TRUE( GUCEF_NULL != pane.GetRemoteThumbnails() );

        // the service stores the picture of one of the two assets (a picture of the texture)
        form->SetText( "sword" );
        form->Search();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching() && 2 == form->GetPage().total; } ) );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && 2 == page.m_hits.size() );
        CORE::CString textureId;
        for ( size_t i=0; i<page.m_hits.size(); ++i )
            if ( "sword_d" == page.m_hits[ i ].m_name )
                textureId = page.m_hits[ i ].m_assetId;
        ASSERT_TRUE( !textureId.IsNULLOrEmpty() );
        CORE::CDynamicBuffer png;
        {
            CORE::CString text;
            const CORE::CString file = fixture.dir + "/picture.png";
            WriteTestPng( file, 32, 32 );
            ASSERT_TRUE( png.LoadContentFromFile( file ) );
        }
        ASSETSTORE::CAssetThumbnail thumbnail;
        thumbnail.assetId = textureId;
        thumbnail.kind = "thumbnail";
        thumbnail.size = 128;
        thumbnail.key.size = 128;
        thumbnail.key.rendererId = "test";
        thumbnail.encoded = png;
        ASSETSTORE::CAssetServiceResult put;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->PutThumbnail( "wb-put-1", thumbnail, put ) );

        // the result list in the thumbnail view asks for the rows that are shown: one call for the two, the texture has a picture, the model none
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        CThumbnailProvider ownProvider( fixture.mounter, capture );
        CThumbnailProvider* provider = &ownProvider;
        provider->SetCacheFolder( fixture.dir + "/thumbs" );
        provider->SetRemoteSource( pane.GetRemoteThumbnails() );
        form->SetThumbnailProvider( provider );
        form->SetThumbnailSize( 128 );
        form->SetThumbnailView( true );
        CRemoteThumbnailSource* source = pane.GetRemoteThumbnails();
        const bool settled = fixture.WaitFor( [&]() { provider->Update( 8 ); return 1 == source->GetFetchedCount() && 1 == source->GetMissingCount(); } );
        if ( !settled )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "RemoteThumbnails: requested " << source->GetRequestedCount() << ", fetched " << source->GetFetchedCount() << ", missing " << source->GetMissingCount()
                             << ", batches " << source->GetBatchCount() << ", pending " << source->GetPendingCount() << ", provider queued " << provider->GetQueuedCount() << ", rows " << form->GetShownRowCount()
                             << ", thumbnail view " << ( form->IsThumbnailView() ? 1 : 0 ) );
        ASSERT_TRUE( settled );
        ASSERT_TRUE( source->GetBatchCount() >= 1 && source->GetRequestedCount() >= 2 && source->GetRequestedCount() <= form->GetShownRowCount() );
        ASSERT_TRUE( CORE::DirExists( source->GetCacheFolder() ) );
        ASSERT_TRUE( provider->GetRemoteHitCount() >= 1 );
        // the pictures came through the share (in this process the paths of the service open in the VFS of the test too, so the bytes that the share fetched are what shows it)
        VFS::CVfsRemoteStatistics pictureStatistics;
        ASSERT_TRUE( GUCEF_NULL != pane.GetRemoteFiles() && pane.GetRemoteFiles()->GetStatistics( pictureStatistics ) && pictureStatistics.bytesFetched > 0 );
        // what was fetched is not asked for again
        const UInt32 batches = source->GetBatchCount();
        form->SetThumbnailView( false );
        form->SetThumbnailView( true );
        for ( UInt32 i=0; i<20; ++i )
        {
            provider->Update( 8 );
            fixture.Frames( 1 );
        }
        ASSERT_TRUE( source->GetBatchCount() <= batches + 1 && 1 == source->GetFetchedCount() );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "remote_files_thumbnails_" + CORE::CString( GetTestRenderer() ) );
        // this computer is an owner device: it puts pictures; as another role it would not call the service at all
        ASSERT_TRUE( source->GetMayUpload() );
        source->NoteAsset( "wbthumbs/upload.png", textureId );
        const UInt32 uploads = source->GetUploadCount();
        source->SetMayUpload( false );
        ASSERT_TRUE( !source->Upload( "wbthumbs/upload.png", 32, png ) && uploads == source->GetUploadCount() );
        source->SetMayUpload( true );
        ASSERT_TRUE( source->Upload( "wbthumbs/upload.png", 32, png ) && uploads + 1 == source->GetUploadCount() );
        form->SetThumbnailProvider( GUCEF_NULL );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
/*-------------------------------------------------------------------------//
//                                                                         //
//      FUNCTIONS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** An online store of the tests in the registry of the process, so that the service of the server side offers it; removed again at the end */
class CRegisteredFakeStore
{
    public:

    SOURCESTEST::TFakeSourceFactory factory;
    SOURCESTEST::CFakeSourceProvider* fake;

    CRegisteredFakeStore( void ) : factory(), fake( GUCEF_NULL )
    {
        ASSETSTORE::TAssetStoreProviderPtr provider = factory.Create();
        fake = static_cast< SOURCESTEST::CFakeSourceProvider* >( provider.GetPointerAlways() );
        fake->SetSignedIn( true );
        typedef SOURCESTEST::CFakeSourceProvider TFake;
        GUCEF::vector< TFake::SFormatSpec > formats;
        TFake::SFormatSpec gltf;
        gltf.formatId = "gltf";
        gltf.name = "glTF";
        gltf.group = "3d-exchange";
        TFake::SFileSpec file;
        file.name = "sword_model.gltf";
        file.size = 2048;
        file.seed = 3;
        gltf.files.push_back( file );
        formats.push_back( gltf );
        fake->AddItem( "sword-1", "Sword Pack", "Forge Works", "3d-model", formats, "Store EULA" );
        fake->AddItem( "barrel-1", "Wooden Barrel", "Forge Works", "3d-model", formats );
        ASSETSTORE::CAssetStoreGlobal::Instance()->GetRegistry().AddProvider( provider );
    }

    ~CRegisteredFakeStore()
    {
        ASSETSTORE::CAssetStoreGlobal::Instance()->GetRegistry().RemoveProvider( SOURCESTEST::CFakeSourceProvider::ProviderIdText );
    }
};

/** The overlaps (layout lint L01) of the widgets of the Sources tab that are about the list of the stores and the lines next to it */
UInt32
CountStoreListOverlaps( GUI::CGUIContext& context, CORE::CString& described )
{
    GUI::TLayoutLintFindingVector findings;
    GUI::CLayoutLint lint;
    lint.Run( context, GUI::CLayoutLintOptions(), findings );
    UInt32 count = 0;
    const char* const names[] = { "/Stores", "/OnlineHint", "/ServiceState", "/SourceStatus", "/SignInSettings", "/SignIn" };
    for ( size_t f=0; f<findings.size(); ++f )
    {
        if ( GUI::LAYOUTLINTRULE_OVERLAP != findings[ f ].rule )
            continue;
        bool about = false;
        for ( UInt32 n=0; n<6 && !about; ++n )
            about = findings[ f ].widgetPath.HasSubstr( names[ n ] ) >= 0 && findings[ f ].otherPath.HasSubstr( "/Stores" ) >= 0;
        for ( UInt32 n=0; n<6 && !about; ++n )
            about = findings[ f ].otherPath.HasSubstr( names[ n ] ) >= 0 && findings[ f ].widgetPath.HasSubstr( "/Stores" ) >= 0;
        if ( about )
        {
            ++count;
            described += findings[ f ].Describe() + "\n";
        }
    }
    return count;
}

}

/*-------------------------------------------------------------------------*/

static void
TestRemoteSourcesLayout( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteStore: the Sources tab connected to a remote store: the line of the connection has a row of its own above the list of the stores, nothing is drawn over the rows of the list, the stores show the names they report" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CRegisteredFakeStore store;
        WBREMOTETEST::CRemoteWorld world( "wblayout" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wblayout_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ShowWorkbenchPlace( *fixture.shell, WORKBENCHPLACE_SOURCES );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return pane.GetStoreCount() >= 2; } ) );
        ASSERT_TRUE( "Primary store" == pane.GetStoreLine( 0 ) );
        ASSERT_TRUE( "fakesrc" == pane.GetStoreId( 1 ) && "Fake Store - signed in" == pane.GetStoreLine( 1 ) );
        ASSERT_TRUE( pane.SelectStore( "fakesrc" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return GUCEF_NULL != pane.GetLibrary( "fakesrc" ) && !pane.GetLibrary( "fakesrc" )->IsLoading() && 2 == pane.GetLibrary( "fakesrc" )->GetItemCount(); } ) );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 4 );
        DumpPicture( pixels, "sources_remote_layout_" + CORE::CString( GetTestRenderer() ) );

        // the state of the connection is shown, in a line of its own that is not over the list
        ASSERT_TRUE( pane.GetServiceStateText().HasSubstr( world.GetEndpoint() ) >= 0 );
        CORE::CString overlaps;
        const UInt32 overlapCount = CountStoreListOverlaps( *fixture.context, overlaps );
        if ( 0 != overlapCount )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestRemoteSourcesLayout: over the list of the stores:\n" << overlaps );
        ASSERT_TRUE( 0 == overlapCount );
        // the sources are in Import and Conversion: the list of the sources has the remote service in a line of its own (the list of the
        // pane and its service line are not shown there)
        GUI::CWidget* serviceLine = pane.GetControl( "ServiceState" );
        const CORE::CString::StringVector& sourceLines = fixture.shell->GetImportWorkspace()->GetSourceLines();
        bool serviceListed = false;
        for ( size_t i=0; i<sourceLines.size(); ++i )
            serviceListed = serviceListed || ( 0 == sourceLines[ i ].HasSubstr( "Remote service: " ) && sourceLines[ i ].HasSubstr( world.GetEndpoint() ) > 0 );
        ASSERT_TRUE( serviceListed );
        GUI::CWidget* hint = pane.GetControl( "OnlineHint" );
        ASSERT_TRUE( GUCEF_NULL == hint || !hint->IsEffectivelyVisible() );

        // back to the store of this computer: no line of a connection, the list where it was
        fixture.Connection().Disconnect();
        fixture.Frames( 3 );
        ASSERT_TRUE( GUCEF_NULL == serviceLine || !serviceLine->IsEffectivelyVisible() );
        overlaps.Clear();
        ASSERT_TRUE( 0 == CountStoreListOverlaps( *fixture.context, overlaps ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** Adds a pack to the catalogue of the server as the item of the store of the tests became it (its source is the store, its source item the item) */
bool
AddStoreItemPack( WBREMOTETEST::CRemoteWorld& world, SOURCESTEST::CFakeSourceProvider& fake, const CORE::CString& itemId, const CORE::CString& packName )
{
    const CORE::CString native = world.WritePack( packName );
    const CORE::CString contentPath = "disk/item_" + ASSETSTORE::CAssetStoreSafeNames::MakeSafePart( itemId );
    if ( !world.mounter.Mount( contentPath, native ) )
        return false;
    ASSETSTORE::CAssetIngestRequest request;
    request.sourceId = SOURCESTEST::CFakeSourceProvider::ProviderIdText;
    request.itemId = itemId;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != fake.GetItem( itemId, request.item ) )
        return false;
    request.contentPath = contentPath;
    request.keep = ASSETSTORE::AssetKeepPolicyToString( ASSETSTORE::ASSETKEEP_BOTH );
    request.locationId = world.serverConfig.primaryStore.defaultLocationId;
    world.serverService->IngestAsync( CORE::CString::Empty, request );
    for ( UInt32 i=0; i<2000; ++i )
    {
        world.Pump( 10 );
        ASSETSTORE::CAssetSearchQuery query;
        query.m_resultKind = "packs";
        query.m_sources.insert( SOURCESTEST::CFakeSourceProvider::ProviderIdText );
        query.m_sourceItemIds.insert( itemId );
        ASSETSTORE::CAssetSearchResultPage page;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && page.m_total >= 1 )
            return true;
    }
    return false;
}

/** Whether the names hold the name */
bool
Contains( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

/** The index of the selected item of a browser, -1 when none is selected */
Int32
SelectedIndex( GUI::CContentBrowserForm& browser )
{
    const GUI::CContentBrowserForm::TInt32Vector selection = browser.GetSelection();
    return selection.empty() ? -1 : selection[ 0 ];
}

}

/*-------------------------------------------------------------------------*/

static void
TestRemoteOpenStoreItem( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStore: opening an item of an online store in the Sources tab (double click, Enter, the action Open): an item that is in the library opens its pack, the model shown from the files of the service; one that is not asks to download and convert it and queues the job; a failure is reported" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CRegisteredFakeStore store;
        WBREMOTETEST::CRemoteWorld world( "wbitemopen" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        ASSERT_TRUE( AddStoreItemPack( world, *store.fake, "sword-1", "Sword Pack" ) );
        CRemoteFixture fixture( "wbitemopen_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ShowWorkbenchPlace( *fixture.shell, WORKBENCHPLACE_SOURCES );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return pane.GetStoreCount() >= 2; } ) );
        ASSERT_TRUE( pane.SelectStore( "fakesrc" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return GUCEF_NULL != pane.GetLibrary( "fakesrc" ) && !pane.GetLibrary( "fakesrc" )->IsLoading() && 2 == pane.GetLibrary( "fakesrc" )->GetItemCount(); } ) );
        GUI::CContentBrowserForm* browser = pane.GetOnlineBrowser( "fakesrc" );
        ASSERT_TRUE( GUCEF_NULL != browser && 1 == browser->GetItemActions().size() && CAssetSourcesPane::OpenActionId == browser->GetItemActions()[ 0 ].id );
        if ( GUCEF_NULL == browser )
            return;

        // an item that is in the library: a double click on it (ActivateItem() is what a double click and Enter do)
        CPathRecorder opened( &pane, CAssetSourcesPane::AssetOpenRequestedEvent );
        CPathRecorder folders( &pane, CAssetSourcesPane::FolderOpenRequestedEvent );
        ASSERT_TRUE( pane.SelectItem( "fakesrc", "sword-1" ) && SelectedIndex( *browser ) >= 0 );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) SelectedIndex( *browser ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CStoreItemOpenLookup::STATE_FOUND == pane.GetItemOpenLookup().GetState(); } ) );
        ASSERT_TRUE( "sword-1" == pane.GetItemOpenLookup().GetPack().m_sourceItemId && "sword_model" == pane.GetItemOpenLookup().GetAsset().m_name );
        // the pack in the content browser, its model in the views: fetched from the service into the cache of this computer
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == folders.count; } ) );
        ASSERT_TRUE( folders.last.HasSubstr( "client/avstore/remote_wbitemopen/" ) == 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == opened.count; } ) );
        ASSERT_TRUE( opened.last.HasSubstr( "sword_model.gltf" ) > 0 && opened.last.HasSubstr( "client/avstore/remote_wbitemopen/" ) == 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ASSETKIND_MODEL == fixture.shell->GetShownKind() && !fixture.shell->IsOpening(); } ) );
        ASSERT_TRUE( fixture.shell->GetModelView().GetStatistics().vertexCount > 0 );
        ASSERT_TRUE( pane.GetOpenProblem().IsNULLOrEmpty() );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 4 );
        const GUI::CRect surface = fixture.shell->GetViewport()->GetSurfaceRect();
        ASSERT_TRUE( !pixels.IsNULL() && PixelsDiffer( pixels, surface.left + surface.width / 2, surface.top + surface.height / 2, surface.left + surface.width / 2, surface.top + 6, 20 ) );
        DumpPicture( pixels, "remote_item_open_" + CORE::CString( GetTestRenderer() ) );

        // an item that is not in the library, with the action Open of its context menu: the question, and yes queues the download with the ingest
        ASSERT_TRUE( pane.SelectItem( "fakesrc", "barrel-1" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return "barrel-1" == pane.GetSelectedItemId() && !pane.GetSelectedFormatId().IsNULLOrEmpty(); } ) );
        ASSERT_TRUE( browser->ChooseItemAction( CAssetSourcesPane::OpenActionId ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return GUCEF_NULL != pane.GetNotInLibraryQuestion() && pane.GetNotInLibraryQuestion()->IsOpen(); } ) );
        ASSERT_TRUE( CStoreItemOpenLookup::STATE_NOT_IN_LIBRARY == pane.GetItemOpenLookup().GetState() && pane.GetOpenProblem().HasSubstr( "not in the library yet" ) > 0 );
        IMAGE::TPixelMapPtr question = fixture.Frames( 3 );
        DumpPicture( question, "remote_item_not_in_library_" + CORE::CString( GetTestRenderer() ) );
        pane.GetNotInLibraryQuestion()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
        bool queued = false;
        ASSERT_TRUE( fixture.WaitFor( [&]()
        {
            ASSETSTORE::CAssetJobPage jobs;
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->ListJobs( CORE::CString::Empty, 100, jobs ) )
                for ( size_t j=0; j<jobs.entries.size(); ++j )
                    if ( "download" == jobs.entries[ j ].kind && "barrel-1" == jobs.entries[ j ].itemId )
                        queued = true;
            return queued;
        } ) );
        ASSERT_TRUE( pane.GetStoreStatusText().HasSubstr( "Jobs view" ) > 0 );

        // a pack that is not there: the failure is said, not ignored
        ASSERT_TRUE( pane.OpenPack( "pk_not_there", "Missing Pack" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CStoreItemOpenLookup::STATE_FAILED == pane.GetItemOpenLookup().GetState(); } ) );
        ASSERT_TRUE( pane.GetOpenProblem().HasSubstr( "Missing Pack" ) >= 0 && pane.GetStoreStatusText().HasSubstr( "Missing Pack" ) >= 0 );
        ASSERT_FALSE( pane.OpenStoreItem( "fakesrc", CORE::CString::Empty ) );
        ASSERT_FALSE( pane.OpenStoreItem( "no-such-store", "sword-1" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteOpenLibraryPack( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteStore: opening a pack of the library (a row of the search of the primary store) shows its folder in the content browser and its model in the views, fetched from the service" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbpackopen" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbpackopen_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        form->SetText( "sword" );
        form->Search();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !form->IsSearching() && form->GetPage().total >= 1; } ) );
        CORE::CString packKey;
        CORE::CString packId;
        CORE::CString assetId;
        for ( UInt32 i=0; i<form->GetShownRowCount(); ++i )
        {
            ASSETSTORE::CAssetSearchHit hit;
            if ( pane.GetSearchModel()->FindHit( form->GetShownRow( i ).key, hit ) && packId.IsNULLOrEmpty() )
                packId = hit.m_packId;
        }
        ASSERT_TRUE( !packId.IsNULLOrEmpty() );
        CPathRecorder opened( &pane, CAssetSourcesPane::AssetOpenRequestedEvent );
        CPathRecorder folders( &pane, CAssetSourcesPane::FolderOpenRequestedEvent );
        ASSERT_TRUE( pane.OpenPack( packId, "Sword Pack" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == folders.count && 1 == opened.count; } ) );
        ASSERT_TRUE( folders.last.HasSubstr( "client/avstore/remote_wbpackopen/original/" ) == 0 && opened.last.HasSubstr( "sword_model.gltf" ) > 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ASSETKIND_MODEL == fixture.shell->GetShownKind() && !fixture.shell->IsOpening(); } ) );
        ASSERT_TRUE( fixture.shell->GetModelView().GetStatistics().vertexCount > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteContentBrowserListing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteStore: connected, the storage locations of the service are mounted at their VFS roots and the content browser lists them in its VFS root: the folders of a location arrive in the background" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wblisting" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wblisting_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
        ASSERT_TRUE( GUCEF_NULL != browser );
        if ( GUCEF_NULL == browser )
            return;
        // connected, the browser goes to the original area of the location of the remote store by itself, once the VFS lists it
        ASSERT_TRUE( fixture.WaitFor( [&]() { return fixture.shell->GetPendingStoreBrowsePath().IsNULLOrEmpty(); }, 1000 ) );
        ASSERT_TRUE( CWorkbenchShell::VfsRootName == browser->GetCurrentRootName() && "/client/avstore/remote_wblisting/original" == browser->GetCurrentDirectory() );
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "client/" ); }, 400 ) );
        // the location: its areas are listed once the list of the folder arrived from the service
        const CORE::CString location = "/client/avstore/remote_wblisting";
        ASSERT_TRUE( fixture.WaitFor( [&]() { return browser->NavigateTo( CWorkbenchShell::VfsRootName, location ); }, 400 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "original/" ); }, 1000 ) );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        ShowWorkbenchPlace( *fixture.shell, WORKBENCHPLACE_CONTENT );
        pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "remote_content_listing_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Counts an event of a pane that has no data */
class CEventCounter : public CORE::CObserver
{
    public:

    UInt32 count;

    CEventCounter( CORE::CNotifier* notifier, const CORE::CEvent& eventId ) : CORE::CObserver(), count( 0 )
    {
        SubscribeTo( notifier, eventId );
    }

    virtual ~CEventCounter() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++count;
    }
};

/** The time that a call takes, in milliseconds */
UInt64
ElapsedMs( UInt64 startTicks )
{
    return MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks );
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesNeverWait( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteFiles: the thread of the interface never waits for the service: with a link that answers nothing the content browser, the lists of the VFS and the open of a pack come back at once, and what arrives later is shown without a call that waits" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbnowait" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        // a file of the pack that nothing of the workbench looks at: the paths of the store that were never looked at
        ASSETSTORE::CAssetSearchQuery query;
        query.m_text = "sword";
        ASSETSTORE::CAssetSearchResultPage page;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->Search( query, page ) && !page.m_hits.empty() );
        CORE::CString sourceVfs;
        for ( size_t i=0; i<page.m_hits.size(); ++i )
            if ( "sword_model" == page.m_hits[ i ].m_name )
                sourceVfs = page.m_hits[ i ].m_vfsPath;
        const Int32 at = sourceVfs.HasSubstr( "/original/", false );
        ASSERT_TRUE( at > 0 );
        const CORE::CString packFolderName = PackFolderOfVfs( sourceVfs );
        ASSERT_TRUE( WriteTestFile( world.directory + "/store/original/" + packFolderName + "/Extra/untouched.txt", "a file that nothing looks at" ) );
        const CORE::CString serviceFolder = "avstore/remote_wbnowait/original/" + packFolderName;

        CRemoteFixture fixture( "wbnowait_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ASSETSTORE::CRemoteAssetShares* files = pane.GetRemoteFiles();
        ASSERT_TRUE( GUCEF_NULL != files );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !files->IsOffline(); } ) );
        CORE::CString modelKey, textureKey, packKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        for ( UInt32 i=0; i<form->GetShownRowCount(); ++i )
            if ( 0 == form->GetShownRow( i ).key.HasSubstr( "pack:" ) )
                packKey = form->GetShownRow( i ).key;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
        ASSERT_TRUE( GUCEF_NULL != browser && browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" ) );
        const CORE::CString packFolder = files->ToClientPath( serviceFolder );
        const CORE::CString untouched = packFolder + "/Extra/untouched.txt";
        ASSERT_TRUE( files->Contains( untouched ) );

        // the service answers nothing while the thread of the interface works: the pulse generator is not driven here
        UInt64 worstMs = 0;
        CEventCounter changed( &pane, CAssetSourcesPane::RemoteContentChangedEvent );
        CPathRecorder folders( &pane, CAssetSourcesPane::FolderOpenRequestedEvent );
        for ( UInt32 round=0; round<5; ++round )
        {
            UInt64 started = MT::PrecisionTickCount();
            VFS::CVFS::TStringVector names;
            vfs.GetFileList( names, packFolder + "/Textures", false, false, CORE::CString::Empty );
            vfs.GetDirList( names, packFolder, false, false, CORE::CString::Empty );
            worstMs = ElapsedMs( started ) > worstMs ? ElapsedMs( started ) : worstMs;
            started = MT::PrecisionTickCount();
            vfs.FileExists( untouched );
            VFS::TBasicVfsResourcePtr file = vfs.GetFile( untouched, "rb", false );
            worstMs = ElapsedMs( started ) > worstMs ? ElapsedMs( started ) : worstMs;
            // nothing pumped yet in the first round: what is not known is not here (a later round may have a service call of the page in it that drives the link while it waits)
            ASSERT_TRUE( round > 0 || file.IsNULL() );
            started = MT::PrecisionTickCount();
            browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" + packFolder );
            browser->Refresh();
            worstMs = ElapsedMs( started ) > worstMs ? ElapsedMs( started ) : worstMs;
            started = MT::PrecisionTickCount();
            if ( !packKey.IsNULLOrEmpty() )
                form->OpenResult( packKey );
            worstMs = ElapsedMs( started ) > worstMs ? ElapsedMs( started ) : worstMs;
        }
        ASSERT_TRUE( worstMs < 150 );
        VFS::CVfsRemoteStatistics statistics;
        ASSERT_TRUE( files->GetStatistics( statistics ) && statistics.policyMisses >= 1 );

        // the link is driven again: the list arrives, the pack opens in the content browser, and the views are told that there is something new
        if ( !packKey.IsNULLOrEmpty() )
            ASSERT_TRUE( fixture.WaitFor( [&]() { return folders.count >= 1; } ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return changed.count >= 1; } ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); browser->NavigateTo( CWorkbenchShell::VfsRootName, "/" + packFolder + "/Extra" ); return Contains( browser->GetListedNames(), "untouched.txt" ); }, 1000 ) );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "remote_files_nowait_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesMigration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteFiles: settings and cache of the previous version: the settings load and are kept, the old cache folder is left alone and the cache of the new files is made beside it, the digests of the catalogue reach the hash of a picture, keeping offline that does not fit says so in words, and a lost link is told to the views" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        // the settings of a workbench of the previous version, as they were written: no name of the share, nothing about the kept files
        {
            CORE::CDataNode tree;
            CORE::CDataNode* section = tree.AddChild( CAssetSourcesSettings::SectionName );
            CORE::CDataNode* remote = section->AddChild( "remoteFiles" );
            remote->SetAttribute( "cacheFolder", "oldcache/remote" );
            remote->SetAttribute( "maxCacheBytes", (UInt64) 5000000 );
            remote->SetAttribute( "readAheadBlocks", (UInt32) 4 );
            CAssetSourcesSettings loaded;
            ASSERT_TRUE( loaded.Load( tree ) );
            ASSERT_TRUE( "assets" == loaded.remoteFiles.shareName && loaded.remoteFiles.refetchPinned );
            ASSERT_TRUE( "oldcache/remote" == loaded.remoteFiles.cacheFolder && 5000000 == loaded.remoteFiles.maxCacheBytes && 4 == loaded.remoteFiles.readAheadBlocks );
        }

        WBREMOTETEST::CRemoteWorld world( "wbmigrate" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbmigrate_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        // a cache folder of the previous version: its files are not read, not removed and not mistaken for entries of the new cache
        const CORE::CString oldFolder = fixture.dir + "/remote_cache/blocks";
        ASSERT_TRUE( CORE::CreateDirs( oldFolder ) && WriteTestFile( oldFolder + "/0123456789abcdef.dat", "the bytes of a file of the old cache" ) && WriteTestFile( oldFolder + "/0123456789abcdef.idx", "an index of the old cache" ) );
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ASSERT_TRUE( CORE::DirExists( fixture.dir + "/remote_cache/blockcache" ) );
        ASSERT_TRUE( CORE::FileExists( oldFolder + "/0123456789abcdef.dat" ) && CORE::FileExists( oldFolder + "/0123456789abcdef.idx" ) );
        ASSETSTORE::CRemoteAssetShares* files = pane.GetRemoteFiles();
        ASSERT_TRUE( GUCEF_NULL != files );
        ASSERT_TRUE( "assets" == files->GetSettings().shareName && 20ULL * 1024 * 1024 * 1024 == files->GetSettings().maxCacheBytes );

        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        ASSERT_TRUE( form->SelectResult( textureKey ) );
        CPathRecorder opened( &pane, CAssetSourcesPane::AssetOpenRequestedEvent );
        ASSERT_TRUE( form->OpenResult( textureKey ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 1 == opened.count; } ) );
        ASSERT_TRUE( CORE::FileExists( oldFolder + "/0123456789abcdef.dat" ) );

        // the hash of the content of a file of the store is the digest of the catalogue: no read of the picture is needed for it
        const CORE::CString clientPath = CAssetMounter::NormalizePath( opened.last );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadThroughVfs( clientPath, content ) );
        CORE::CString expected;
        {
            CORE::CSha256 sha;
            sha.Update( content.GetConstBufferPtr(), content.GetDataSize() );
            UInt8 digest[ CORE::CSha256::DigestSize ];
            sha.Final( digest );
            expected = CORE::ConvertBytesToHexString( digest, CORE::CSha256::DigestSize, false, false ).Lowercase();
        }
        ASSERT_TRUE( CThumbnailProvider::HashContent( clientPath ) == expected );
        CORE::CString servicePath;
        ASSERT_TRUE( files->ToServicePath( clientPath, servicePath ) );
        CORE::CString known;
        ASSERT_TRUE( files->GetKnownDigest( servicePath, known ) && known == expected && 64 == known.Length() );

        // the hash is the digest that the catalogue gave: a digest that is not the one of the bytes shows that nothing was read for it
        const Int32 texturesAt = clientPath.HasSubstr( "/Textures/" );
        ASSERT_TRUE( texturesAt > 0 );
        const CORE::CString packRoot = clientPath.SubstrFromRange( 0, (UInt32) texturesAt );
        CORE::CString packJsonService;
        ASSERT_TRUE( files->ToServicePath( packRoot + "/pack.json", packJsonService ) );
        const CORE::CString fakeDigest = "abababababababababababababababababababababababababababababababab";
        files->NoteDigest( packJsonService, fakeDigest );
        ASSERT_TRUE( CThumbnailProvider::HashContent( packRoot + "/pack.json" ) == fakeDigest );

        // a read of the views that misses (a file of the pack that the open did not fetch): the rest of it is fetched, and the views are asked to open again
        const UInt32 openedBefore = opened.count;
        {
            VFS::TBasicVfsResourcePtr file = VFS::CVfsGlobal::Instance()->GetVfs().GetFile( packRoot + "/sword_model.gltf", "rb", false );
            if ( !file.IsNULL() && !file->GetAccess().IsNULL() )
            {
                UInt8 first[ 8 ];
                file->GetAccess()->Read( first, 1, 8 );
            }
        }
        ASSERT_TRUE( fixture.WaitFor( [&]() { return opened.count > openedBefore; } ) );
        CORE::CDynamicBuffer model;
        ASSERT_TRUE( ReadThroughVfs( packRoot + "/sword_model.gltf", model ) && model.GetDataSize() > 100 );

        // the link is lost: the views are told to read again, and the files that were looked at are still read from the cache
        CEventCounter changed( &pane, CAssetSourcesPane::RemoteContentChangedEvent );
        world.StopHost();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return files->IsOffline(); } ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return changed.count >= 1; } ) );
        CORE::CDynamicBuffer again;
        ASSERT_TRUE( ReadThroughVfs( clientPath, again ) && again.GetDataSize() == content.GetDataSize() );

        // the page lets go of the files and the rule of its thread: what is not the interface waits again
        fixture.Connection().Disconnect();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return GUCEF_NULL == pane.GetRemoteFiles(); } ) );
        ASSERT_TRUE( VFS::MISSACTION_WAIT == VFS::CVfsGlobal::Instance()->GetThreadPolicyRegistry().GetCurrent().missAction );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteFilesKeepRefused( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "RemoteFiles: keeping a result offline with a cache that is too small for it is refused in plain words, as a job of the workbench that failed" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        WBREMOTETEST::CRemoteWorld world( "wbrefused" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        CRemoteFixture fixture( "wbrefused_wb", 100 );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ASSERT_TRUE( GUCEF_NULL != pane.GetRemoteFiles() && 100 == pane.GetRemoteFiles()->GetSettings().maxCacheBytes );
        CORE::CString modelKey, textureKey;
        ASSERT_TRUE( FindSwordKeys( fixture, modelKey, textureKey ) );
        GUI::CAssetSearchForm* form = pane.GetSearchForm();
        CORE::CString message;
        ASSERT_TRUE( form->SelectResult( modelKey ) && pane.KeepSelectedOffline( true, message ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == pane.GetFetchJobs()->GetActiveCount(); } ) );
        const CRemoteFetchJobs::SEnded& ended = pane.GetFetchJobs()->GetLastEnded();
        ASSERT_TRUE( "offline" == ended.kind && ASSETSTORE::ASSETSTORE_STATUS_NO_SPACE == ended.status && ended.message.HasSubstr( "cannot be kept offline" ) >= 0 );
        ASSETSTORE::TAssetJobEntryVector jobs;
        fixture.shell->GetJobRegistry().GetJobs( jobs );
        bool failedJob = false;
        for ( size_t i=0; i<jobs.size(); ++i )
            failedJob = failedJob || ( "offline" == jobs[ i ].kind && ASSETSTORE::ASSETJOB_STATE_FAILED == jobs[ i ].state && jobs[ i ].resultText.HasSubstr( "cannot be kept offline" ) >= 0 );
        ASSERT_TRUE( failedJob || ended.bytes < 1048576 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

namespace {

/** A zip of the given files of the disk; the names of the entries and the files they come from go in pairs */
bool
MakeZipFile( const CORE::CString& zipPath, const CORE::CString::StringVector& names, const CORE::CString::StringVector& sources )
{
    CORE::CreateDirs( zipPath.SubstrToChar( '/', false ) );
    CORE::CFileAccess output( zipPath, "wb" );
    VFS::CVFS::TArchiveWriterPtr writer = VFS::CVfsGlobal::Instance()->GetVfs().CreateArchiveWriter( "zip" );
    if ( writer.IsNULL() || !output.IsValid() || !writer->Open( output ) )
        return false;
    bool ok = names.size() == sources.size();
    VFS::CArchiveWriterEntrySettings settings;
    for ( size_t i=0; ok && i<names.size(); ++i )
        ok = writer->AddFileFromPath( names[ i ], sources[ i ], settings );
    return writer->Close() && ok;
}

/** The packs a store has for the tests of the packs: a zip with a model, a picture and a zip, the zip inside it, other zips, and one that is no zip */
bool
WritePackFiles( const CORE::CString& folder, const CORE::CString& scratch )
{
    bool ok = WriteTestFile( scratch + "/critter.gltf", BuildTestGltf() ) && WriteTestPng( scratch + "/critter_d.png", 8, 8 ) && WriteTestFile( scratch + "/inside.txt", "inside the zip in the zip\n" ) &&
              WriteTestFile( scratch + "/readme.txt", "a pack\n" );
    CORE::CString::StringVector names, sources;
    names.push_back( "inside.txt" ); sources.push_back( scratch + "/inside.txt" );
    ok = ok && MakeZipFile( scratch + "/inner.zip", names, sources );
    names.clear(); sources.clear();
    names.push_back( "Models/critter.gltf" ); sources.push_back( scratch + "/critter.gltf" );
    names.push_back( "Textures/critter_d.png" ); sources.push_back( scratch + "/critter_d.png" );
    names.push_back( "Nested/inner.zip" ); sources.push_back( scratch + "/inner.zip" );
    ok = ok && MakeZipFile( folder + "/Critter.zip", names, sources );
    names.clear(); sources.clear();
    names.push_back( "readme.txt" ); sources.push_back( scratch + "/readme.txt" );
    ok = ok && MakeZipFile( folder + "/Other.zip", names, sources ) && MakeZipFile( folder + "/Third.zip", names, sources ) && MakeZipFile( folder + "/Fourth.zip", names, sources );
    ok = ok && WriteTestFile( folder + "/Broken.zip", "this is not a zip file, it is text that is long enough to be looked at and refused by the archive plugins" );
    ok = ok && WriteTestFile( folder + "/notes.txt", "plain text\n" );
    return ok;
}

/** Paired and connected to a world, the files of its service below the VFS root of the remote store of the workbench */
bool
ConnectToRemoteRoot( CRemoteFixture& fixture, WBREMOTETEST::CRemoteWorld& world )
{
    fixture.Pane().SetRemoteMountPrefix( CAssetMounter::RemoteStoreRoot );
    fixture.Pane().SetRemoteCacheFolder( fixture.dir + "/remote_cache" );
    CORE::CString code;
    CORE::CString error;
    if ( !world.OpenPairing( code, error ) )
        return false;
    fixture.Connection().SetSettings( world.MakeConnectionSettings() );
    return fixture.PairWithCode( world, code ) && CWorkbenchStoreConnection::STATE_CONNECTED == fixture.Connection().GetState() && fixture.Pane().IsUsingRemoteService() &&
           GUCEF_NULL != fixture.Pane().GetRemoteFiles();
}

Int32
IndexOfRow( GUI::CContentBrowserForm& browser, const CORE::CString& name )
{
    for ( UInt32 i=0; i<browser.GetListedCount(); ++i )
        if ( browser.GetListedItem( i ).name == name )
            return (Int32) i;
    return -1;
}

UInt32
FlagsOfRow( GUI::CContentBrowserForm& browser, const CORE::CString& name )
{
    const Int32 index = IndexOfRow( browser, name );
    return index < 0 ? 0 : browser.GetListedItem( (UInt32) index ).flags;
}

CORE::CString
StatusOfRow( GUI::CContentBrowserForm& browser, const CORE::CString& name )
{
    const Int32 index = IndexOfRow( browser, name );
    return index < 0 ? CORE::CString::Empty : browser.GetListedItem( (UInt32) index ).statusText;
}

/** The label (badge text), the badge image and the flags of a row of the browser */
CORE::CString
BadgeTextOfRow( GUI::CContentBrowserForm& browser, const CORE::CString& name )
{
    const Int32 index = IndexOfRow( browser, name );
    return index < 0 ? CORE::CString::Empty : browser.GetListedItem( (UInt32) index ).badgeText;
}

CORE::CString
BadgeIconOfRow( GUI::CContentBrowserForm& browser, const CORE::CString& name )
{
    const Int32 index = IndexOfRow( browser, name );
    return index < 0 ? CORE::CString::Empty : browser.GetListedItem( (UInt32) index ).badgeIconName;
}

/** The part of the decoration of a row of the details (the chevron, the spinner, ...), NULL when there is none */
GUI::CWidget*
DetailsDecorOf( GUI::CContentBrowserForm& browser, const CORE::CString& name, const char* part )
{
    GUI::CGridView* grid = browser.GetWidgetAs< GUI::CGridView >( "Items" );
    const Int32 row = IndexOfRow( browser, name );
    if ( GUCEF_NULL == grid || row < 0 )
        return GUCEF_NULL;
    GUI::CWidget* container = grid->GetChildWidget( "RowDecor_" + CORE::Int32ToString( row - grid->GetFirstScrolledRow() ) );
    return GUCEF_NULL != container ? container->GetChildWidget( part ) : GUCEF_NULL;
}

/** The colour of the first command that a draw surface holds; transparent for a widget that is no surface or is empty */
GUI::CColour
FirstColourOf( GUI::CWidget* widget )
{
    if ( GUCEF_NULL == widget || !widget->IsRegisteredAs( "DrawSurface" ) )
        return GUI::CColour( 0, 0, 0, 0 );
    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( widget );
    return surface->GetCommands().empty() ? GUI::CColour( 0, 0, 0, 0 ) : surface->GetCommands()[ 0 ].colour;
}

bool
BrowserIsIn( GUI::CContentBrowserForm& browser, const CORE::CString& path )
{
    return CAssetMounter::NormalizePath( browser.GetCurrentDirectory() ) == CAssetMounter::NormalizePath( path );
}

/** How many owners hold a lease on the pack of the service in this process (the client of a remote store holds one as a peer of the service) */
UInt32
ServerLeaseCount( const CORE::CString& serverPath )
{
    return VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().GetLeaseCount( "/" + serverPath, CORE::CString::Empty );
}

/** Puts the packs of the VFS back to what the tests of others expect, whatever happened in the test */
class CPackHostGuard
{
    public:
    CPackHostGuard( void ) {}
    ~CPackHostGuard()
    {
        VFS::CVfsSubArchiveHost& host = VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost();
        host.SetEnabled( true );
        host.SetMaxOpenSubArchivesPerOwner( VFS::CVfsSubArchiveHost::DefaultMaxOpenSubArchivesPerOwner );
    }
};

/** A quad of four vertices, exported as the cooked mesh the converter of the tests hands out */
bool
WriteQuadMeshFile( COgreWorkbenchStage& stage, const CORE::CString& diskPath )
{
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* quad = sceneManager->createManualObject( "RemoteModelQuadMaker" );
    quad->begin( COgreWorkbenchMaterials::VertexColoursMaterialName.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->colour( 0.2f, 0.7f, 0.3f, 1.0f );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( "RemoteModelQuadForTheFile", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    sceneManager->destroyManualObject( quad );
    CORE::CreatePathDirectories( diskPath );
    bool written = false;
    FILE* handle = fopen( diskPath.C_String(), "wb" );
    if ( GUCEF_NULL != handle )
    {
        try
        {
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::FileHandleDataStream( diskPath.STL_String(), handle, Ogre::DataStream::WRITE ) );
            Ogre::MeshSerializer serializer;
            serializer.exportMesh( mesh.get(), stream );
            stream->close();
            written = CORE::FileExists( diskPath );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "TestRemoteModels: The mesh cannot be written: " << e.getFullDescription() );
        }
    }
    Ogre::MeshManager::getSingleton().remove( mesh );
    return written;
}

/** Makes the folders of a VFS file path */
void
EnsureVfsFolders( VFS::CVFS& vfs, const CORE::CString& filePath )
{
    CORE::CString folder = filePath.SubstrToChar( '/', false );
    CORE::CString::StringVector parts = folder.ParseElements( '/', false );
    CORE::CString current;
    for ( size_t i=0; i<parts.size(); ++i )
    {
        current = current.IsNULLOrEmpty() ? parts[ i ] : current + "/" + parts[ i ];
        if ( !vfs.DirExists( current ) )
            vfs.CreateDir( current );
    }
}

/**
 *  The converter of the service for the tests of models in packs: a conversion of the members that the request names writes what the converter of the
 *  pipeline writes for them (an intermediate file, a cooked mesh of the profile that is a file made before, and the entry of the cache with the digest of
 *  the bytes of the member as the VFS gives them), takes a while when asked to, and fails for the members whose name contains a word that was set
 */
class CModelConverterHook : public ASSETSTORE::CIAssetConverterHook
{
    public:

    explicit CModelConverterHook( const CORE::CString& meshFile ) : m_meshFile( meshFile ), m_failWord(), m_delayInMs( 0 ), m_calls( 0 ), m_converted(), m_outputs(), m_lock() {}
    virtual ~CModelConverterHook() {}

    void SetFailWord( const CORE::CString& word ) { MT::CScopeMutex lock( m_lock ); m_failWord = word; }
    void SetDelay( UInt32 delayInMs ) { MT::CScopeMutex lock( m_lock ); m_delayInMs = delayInMs; }
    UInt32 GetCallCount( void ) const { MT::CScopeMutex lock( m_lock ); return m_calls; }
    CORE::CString::StringVector GetConverted( void ) const { MT::CScopeMutex lock( m_lock ); return m_converted; }

    virtual CORE::CString GetName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "model converter of the tests"; }
    virtual CORE::CString GetProfileName( void ) const GUCEF_VIRTUAL_OVERRIDE { return "desktop"; }
    virtual bool CanConvert( const ASSETSTORE::CAssetRecord& asset ) const GUCEF_VIRTUAL_OVERRIDE { return "static-model" == asset.m_kind || "skeletal-model" == asset.m_kind; }
    virtual bool IsConversionStale( const ASSETSTORE::CAssetConversionRecord& recorded, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE { return false; }

    virtual ASSETSTORE::TAssetStoreStatus ConvertPack( const ASSETSTORE::CAssetConversionRequest& request, ASSETSTORE::TAssetRecordVector& assets, ASSETSTORE::CAssetConversionOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {
        CORE::CString failWord;
        UInt32 delayInMs = 0;
        {
            MT::CScopeMutex lock( m_lock );
            ++m_calls;
            failWord = m_failWord;
            delayInMs = m_delayInMs;
        }
        outcome.record.profile = GetProfileName();
        outcome.record.converters.insert( ASSETSTORE::CAssetConversionRecord::MakeConverterEntry( "importer:fake", 1 ) );
        if ( delayInMs > 0 )
            MT::PrecisionDelay( delayInMs );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        UInt32 done = 0;
        for ( size_t g=0; g<request.assetGlobs.size(); ++g )
        {
            const CORE::CString& relative = request.assetGlobs[ g ];
            if ( relative.HasChar( '*' ) >= 0 || relative.HasChar( '?' ) >= 0 )
                continue;
            if ( !failWord.IsNULLOrEmpty() && relative.HasSubstr( failWord ) >= 0 )
            {
                outcome.status = ASSETSTORE::ASSETSTORE_STATUS_FAILED;
                outcome.message = "the model converter of the tests failed on purpose for " + relative;
                outcome.problems.push_back( outcome.message );
                return outcome.status;
            }
            const CORE::CString source = request.sourceVfsPath + "/" + relative;
            const CORE::CString digest = ASSETCONVERTER::CContentHash::HashFile( source );
            if ( digest.IsNULLOrEmpty() )
            {
                outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
                outcome.message = "the source " + relative + " cannot be read";
                return outcome.status;
            }
            const Int32 dot = relative.HasChar( '.', false );
            const CORE::CString stem = dot > 0 ? relative.SubstrFromRange( 0, (UInt32) dot ) : relative;
            const CORE::CString intermediate = request.convertedVfsFolder + "/" + stem + ".gltf";
            const CORE::CString cooked = request.cookedVfsFolder + "/desktop/" + stem + ".mesh";
            CORE::CDynamicBuffer mesh;
            if ( !mesh.LoadContentFromFile( m_meshFile ) )
            {
                outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
                outcome.message = "the mesh of the tests cannot be read";
                return outcome.status;
            }
            CORE::CDynamicBuffer gltf;
            gltf.CopyFrom( "converted " + relative, 0, false );
            EnsureVfsFolders( vfs, intermediate );
            EnsureVfsFolders( vfs, cooked );
            if ( !vfs.StoreAsFile( intermediate, gltf, 0, true ) || !vfs.StoreAsFile( cooked, mesh, 0, true ) )
            {
                outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
                outcome.message = "the files of " + relative + " cannot be written";
                return outcome.status;
            }
            ASSETCONVERTER::CAssetCacheEntry entry;
            entry.m_assetPath = relative;
            entry.m_sourceHash = digest;
            entry.m_settingsHash = "settings";
            entry.m_plugins[ "converter:AssetConverterLib" ] = ASSETCONVERTER::CAssetConverterGlobal::GetConverterVersion();
            ASSETCONVERTER::CConversionReportFile intermediateFile;
            intermediateFile.path = intermediate;
            entry.m_files.push_back( intermediateFile );
            ASSETCONVERTER::CConversionReportFile cookedFile;
            cookedFile.path = cooked;
            cookedFile.profile = "desktop";
            entry.m_files.push_back( cookedFile );
            entry.ComputeKey();
            const CORE::CString entryPath = ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( request.convertedVfsFolder, relative );
            EnsureVfsFolders( vfs, entryPath );
            if ( !entry.Save( entryPath ) )
            {
                outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
                outcome.message = "the entry of the cache of " + relative + " cannot be written";
                return outcome.status;
            }
            {
                MT::CScopeMutex lock( m_lock );
                m_converted.push_back( relative );
                m_outputs[ relative ] = entry;
            }
            ++done;
        }

        // a reprocessing puts the outputs of the run in the place of those of the pack: what the pack held of the other models is carried over as it was
        GUCEF::map< CORE::CString, ASSETCONVERTER::CAssetCacheEntry > carried;
        {
            MT::CScopeMutex lock( m_lock );
            carried = m_outputs;
        }
        for ( GUCEF::map< CORE::CString, ASSETCONVERTER::CAssetCacheEntry >::const_iterator c = carried.begin(); c != carried.end(); ++c )
        {
            bool requested = false;
            for ( size_t g=0; g<request.assetGlobs.size(); ++g )
                requested = requested || request.assetGlobs[ g ] == (*c).first;
            if ( requested )
                continue;
            const CORE::CString& relative = (*c).first;
            const Int32 dot = relative.HasChar( '.', false );
            const CORE::CString stem = dot > 0 ? relative.SubstrFromRange( 0, (UInt32) dot ) : relative;
            const CORE::CString intermediate = request.convertedVfsFolder + "/" + stem + ".gltf";
            const CORE::CString cooked = request.cookedVfsFolder + "/desktop/" + stem + ".mesh";
            CORE::CDynamicBuffer mesh;
            CORE::CDynamicBuffer gltf;
            gltf.CopyFrom( "converted " + relative, 0, false );
            const CORE::CString entryPath = ASSETCONVERTER::CAssetCacheEntry::GetEntryPath( request.convertedVfsFolder, relative );
            EnsureVfsFolders( vfs, intermediate );
            EnsureVfsFolders( vfs, cooked );
            EnsureVfsFolders( vfs, entryPath );
            if ( !mesh.LoadContentFromFile( m_meshFile ) || !vfs.StoreAsFile( intermediate, gltf, 0, true ) || !vfs.StoreAsFile( cooked, mesh, 0, true ) || !(*c).second.Save( entryPath ) )
            {
                outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
                outcome.message = "the outputs of " + relative + " cannot be carried over";
                return outcome.status;
            }
        }
        outcome.record.convertedCount = done;
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
        outcome.message = CORE::ToString( done ) + " asset(s) converted";
        return outcome.status;
    }

    private:

    CORE::CString m_meshFile;
    CORE::CString m_failWord;
    UInt32 m_delayInMs;
    UInt32 m_calls;
    CORE::CString::StringVector m_converted;
    GUCEF::map< CORE::CString, ASSETCONVERTER::CAssetCacheEntry > m_outputs;
    mutable MT::CMutex m_lock;
};

/** Puts the converter in the service of the world while it is there, and takes it out again whatever happened */
class CHookGuard
{
    public:
    CHookGuard( WBREMOTETEST::CRemoteWorld& world, ASSETSTORE::CIAssetConverterHook* hook ) : m_world( world )
    {
        ASSETSTORE::CLocalAssetStoreService* service = static_cast< ASSETSTORE::CLocalAssetStoreService* >( world.serverService.GetPointer() );
        if ( GUCEF_NULL != service )
            service->SetConverterHook( hook );
    }
    ~CHookGuard()
    {
        ASSETSTORE::CLocalAssetStoreService* service = static_cast< ASSETSTORE::CLocalAssetStoreService* >( m_world.serverService.GetPointer() );
        if ( GUCEF_NULL != service )
            service->SetConverterHook( GUCEF_NULL );
    }
    private:
    WBREMOTETEST::CRemoteWorld& m_world;
};

/** Converts a model of a pack on the service of the world itself, as a job, and waits for it */
bool
ConvertOnServer( WBREMOTETEST::CRemoteWorld& world, const CORE::CString& serverPath )
{
    ASSETSTORE::CAssetPipelineRequest request;
    request.operation = ASSETSTORE::CAssetPipelineOperations::ConvertFile;
    request.sourcePath = serverPath;
    ASSETSTORE::CAssetServiceResult result;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != world.serverService->StartPipelineJob( "test-convert-" + CORE::UInt64ToString( MT::PrecisionTickCount() ), request, result ) )
        return false;
    for ( UInt32 i=0; i<2000; ++i )
    {
        world.Pump( 10 );
        ASSETSTORE::CAssetJobEntry job;
        if ( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->GetJob( result.id, job ) && job.IsEnded() )
            return ASSETSTORE::ASSETJOB_STATE_DONE == job.state;
    }
    return false;
}

/**
 *  Whether the errors and warnings that were logged are none, but for two things that are no part of what a test looks at: the stall of a frame on a machine that
 *  is busy is a remark on the machine, and the models of the tests name the material of the workbench itself, which the resource group of a pack does not see (Ogre
 *  says so when it reads the cooked mesh; the cooked meshes of a converter name materials of their own)
 */
bool
HappyPathIsClean( CLogProblemWatch& watch, const char* where )
{
    watch.Expect( "interface thread stalled" );
    watch.Expect( "Can't assign material to SubMesh" );
    return watch.ReportProblems( where );
}

/** The zip with the models of the test, with the bytes of the fern as given */
bool
WriteModelZip( const CORE::CString& zipPath, const CORE::CString& scratch, const CORE::CString& fernText )
{
    const char* const names[] = { "SM_Tree_01.fbx", "SM_Rock_01.fbx", "SM_Bush_01.fbx", "SM_Fern_01.fbx", "SM_Dead_01.fbx", "SM_Pine_01.fbx", "SM_Oak_01.fbx", "SM_Elm_01.fbx", "SM_Ash_01.fbx", "SM_Yew_01.fbx" };
    CORE::CString::StringVector entryNames, sources;
    bool ok = true;
    for ( UInt32 i=0; i<10; ++i )
    {
        const CORE::CString text = 3 == i ? fernText : "the model " + CORE::CString( names[ i ] ) + " inside the zip\n";
        ok = WriteTestFile( scratch + "/" + names[ i ], text ) && ok;
        entryNames.push_back( names[ i ] );
        sources.push_back( scratch + "/" + names[ i ] );
    }
    return MakeZipFile( zipPath, entryNames, sources ) && ok;
}

/** The findings of the layout lint at warning level and above that are about the breadcrumb, its notice and the decorations of the rows */
UInt32
CountPackFindings( CRemoteFixture& fixture, GUI::CWidget* root, const char* what )
{
    GUI::CLayoutLintOptions options;
    options.root = root;
    GUI::TLayoutLintFindingVector findings;
    GUI::CLayoutLint lint;
    lint.Run( *fixture.context, options, findings );
    UInt32 mine = 0;
    for ( size_t i=0; i<findings.size(); ++i )
    {
        if ( findings[ i ].severity < GUI::LAYOUTLINTSEVERITY_WARNING )
            continue;
        const CORE::CString& path = findings[ i ].widgetPath;
        if ( path.HasSubstr( "Breadcrumb" ) >= 0 || path.HasSubstr( "PackNotice" ) >= 0 || path.HasSubstr( "Decor" ) >= 0 )
        {
            ++mine;
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Pack lint (" << what << "): " << findings[ i ].Describe() );
        }
    }
    return mine;
}

/** The lint of the parts of the pack rows at the sizes of the window, in the two views of the browser */
bool
LintPackParts( CRemoteFixture& fixture, const char* state )
{
    GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
    GUI::CWidget* crumbs = GUCEF_NULL != fixture.shell->GetBreadcrumbBar() ? fixture.shell->GetBreadcrumbBar()->GetParentWidget() : GUCEF_NULL;
    const Int32 widths[] = { 0, 1000, 1600 };
    const Int32 heights[] = { 0, 700, 900 };
    const GUI::CContentBrowserForm::EViewMode viewModes[] = { GUI::CContentBrowserForm::VIEWMODE_DETAILS, GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS };
    UInt32 problems = 0;
    for ( UInt32 v=0; v<2; ++v )
    {
        browser->SetViewMode( viewModes[ v ] );
        for ( UInt32 size=0; size<3; ++size )
        {
            fixture.context->SetLogicalResolution( widths[ size ], heights[ size ] );
            fixture.Frames( 4 );
            problems += CountPackFindings( fixture, browser->GetRootWidget(), state );
            problems += CountPackFindings( fixture, crumbs, state );
        }
    }
    fixture.context->SetLogicalResolution( 0, 0 );
    browser->SetViewMode( GUI::CContentBrowserForm::VIEWMODE_DETAILS );
    fixture.Frames( 2 );
    return 0 == problems;
}

}

/*-------------------------------------------------------------------------*/

static void
TestRemotePackOpen( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemotePacks: a zip of the remote store shows as a pack that can be opened, opens on the server by a double click (busy, then open, the browser inside it, nothing of the zip transferred), the zip in it opens the same way, the breadcrumb marks the pack, a pack that opened while the browser was elsewhere is offered, Close on server ends the lease, and the console commands do the same" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackHostGuard guard;
        WBREMOTETEST::CRemoteWorld world( "wbpacks" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        const CORE::CString species = world.directory + "/store/original/Species";
        ASSERT_TRUE( WritePackFiles( species, world.directory + "/scratch" ) );
        CRemoteFixture fixture( "wbpacks_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        ASSERT_TRUE( ConnectToRemoteRoot( fixture, world ) );
        GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
        CWorkbenchPackDecorator* packs = fixture.shell->GetPackDecorator();
        ASSERT_TRUE( GUCEF_NULL != browser && GUCEF_NULL != packs && GUCEF_NULL != fixture.shell->GetBreadcrumbBar() );
        if ( GUCEF_NULL == browser || GUCEF_NULL == packs )
            return;
        const CORE::CString folder = "/" + CAssetMounter::RemoteStoreRoot + "/avstore/remote_wbpacks/original/Species";
        const CORE::CString packPath = folder + "/Critter.zip";
        const CORE::CString serverPack = "avstore/remote_wbpacks/original/Species/Critter.zip";

        ASSERT_TRUE( fixture.WaitFor( [&]() { return browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ); }, 600 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "Critter.zip" ); }, 1500 ) );

        // the rows: a zip is a pack that can be opened, one row for it (its twin folder is not a second row), a text file is a plain file
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != ( FlagsOfRow( *browser, "Critter.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ); }, 1500 ) );
        ASSERT_TRUE( GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE == FlagsOfRow( *browser, "Critter.zip" ) );
        const GUI::CContentBrowserForm::TItem& row = browser->GetListedItem( (UInt32) IndexOfRow( *browser, "Critter.zip" ) );
        ASSERT_TRUE( "ZIP pack" == row.typeName && row.badgeText.IsNULLOrEmpty() && "Pack: double-click to open it on the server and browse" == row.statusText && !row.isDirectory );
        ASSERT_TRUE( !Contains( browser->GetListedNames(), "Critter.zip/" ) && 0 == FlagsOfRow( *browser, "notes.txt" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != FlagsOfRow( *browser, "Broken.zip" ); }, 600 ) );

        // the listing of the folder, as its summary takes it, by a thread that may wait: the zips of the remote store stay files, their
        // content is the server's to open; this computer neither reads nor mounts them
        {
            VFS::CVfsThreadPolicyScope mayWait( ( VFS::CVfsThreadPolicy( VFS::MISSACTION_WAIT ) ) );
            ASSETCONVERTER::CAssetPackListing listing;
            ASSERT_TRUE( listing.LoadFromVfs( folder, 1000 ) && listing.HasFile( "Critter.zip" ) );
            ASSERT_TRUE( !listing.HasArchivesToLookInto() );
            bool member = false;
            for ( size_t i=0; i<listing.GetFiles().size(); ++i )
                member = member || listing.GetFiles()[ i ].HasSubstr( ".zip/", true ) >= 0;
            ASSERT_TRUE( !member && 0 == ServerLeaseCount( serverPack ) );
        }

        // the double click: the row is busy, the pack opens on the server, the browser enters it; the zip itself is not read by this computer
        VFS::CVfsRemoteStatistics before;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().GetRemoteStatistics( packPath, before ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Critter.zip" ) ) );
        CWorkbenchPackDecorator::TPackInfo info;
        ASSERT_TRUE( packs->GetPackInfo( packPath, info ) && CWorkbenchPackDecorator::PACKSTATE_OPENING == info.state && packs->IsBusy( packPath ) );
        bool busySeen = false;
        ASSERT_TRUE( fixture.WaitFor( [&]() { busySeen = busySeen || 0 != ( FlagsOfRow( *browser, "Critter.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BUSY ); return BrowserIsIn( *browser, packPath ); }, 2000 ) );
        ASSERT_TRUE( busySeen );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "Models/" ) && Contains( browser->GetListedNames(), "Textures/" ) && Contains( browser->GetListedNames(), "Nested/" ); }, 1500 ) );
        ASSERT_TRUE( packs->GetPackInfo( packPath, info ) && CWorkbenchPackDecorator::PACKSTATE_OPEN == info.state );
        ASSERT_TRUE( 1 == ServerLeaseCount( serverPack ) );
        VFS::CVfsRemoteStatistics after;
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().GetRemoteStatistics( packPath, after ) );
        ASSERT_TRUE( before.bytesFetched == after.bytesFetched );

        // the breadcrumb: the segments of the path, the pack with the archive glyph
        GUI::CBreadcrumbBar* crumbs = fixture.shell->GetBreadcrumbBar();
        bool glyph = false;
        for ( UInt32 i=0; i<crumbs->GetItemCount(); ++i )
            if ( "Critter.zip" == crumbs->GetItem( i ).text )
                glyph = CWorkbenchPackDecorator::PackGlyphName == crumbs->GetItem( i ).iconName;
        ASSERT_TRUE( glyph && crumbs->GetItemCount() >= 4 );
        ASSERT_TRUE( crumbs->GetItem( crumbs->GetItemCount() - 2 ).text == "original" || crumbs->GetItem( crumbs->GetItemCount() - 2 ).text == "Species" );

        // the zip in the zip, on the server, the same way
        const CORE::CString nested = packPath + "/Nested";
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, nested ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != ( FlagsOfRow( *browser, "inner.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ); }, 1500 ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "inner.zip" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, nested + "/inner.zip" ); }, 2000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "inside.txt" ); }, 1500 ) );
        ASSERT_TRUE( 1 == ServerLeaseCount( serverPack + "/Nested/inner.zip" ) );

        // a pack that opens while the browser is somewhere else: the row changes, a notice offers to browse it
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != ( FlagsOfRow( *browser, "Other.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ); }, 1500 ) );
        const CORE::CString otherPath = folder + "/Other.zip";
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Other.zip" ) ) && packs->IsBusy( otherPath ) );
        const CORE::CString elsewhere = "/" + CAssetMounter::RemoteStoreRoot + "/avstore/remote_wbpacks/original";
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, elsewhere ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return fixture.shell->IsPackNoticeShown(); }, 2000 ) );
        ASSERT_TRUE( BrowserIsIn( *browser, elsewhere ) && "Other.zip is open on the server" == fixture.shell->GetPackNoticeText() );
        ASSERT_TRUE( CAssetMounter::NormalizePath( otherPath ) == fixture.shell->GetPackNoticePath() );
        ASSERT_TRUE( fixture.shell->AcceptPackNotice() && !fixture.shell->IsPackNoticeShown() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, otherPath ); }, 2000 ) );

        // Close on server: the context menu of an open pack offers it, and the lease of this computer is gone on the server afterwards
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != ( FlagsOfRow( *browser, "Critter.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ACCENT ); }, 1500 ) );
        ASSERT_TRUE( "Open on the server" == StatusOfRow( *browser, "Critter.zip" ) );

        // the state in words: nothing for a pack that can be opened, "open" for one that is, and the chevrons differ: thin and in the colour of the text, thick and in the accent colour
        ASSERT_TRUE( "open" == BadgeTextOfRow( *browser, "Critter.zip" ) && BadgeTextOfRow( *browser, "Fourth.zip" ).IsNULLOrEmpty() );
        browser->SetViewMode( GUI::CContentBrowserForm::VIEWMODE_DETAILS );
        ASSERT_TRUE( fixture.WaitFor( [&]() { fixture.Frames( 1 ); return GUCEF_NULL != DetailsDecorOf( *browser, "Critter.zip", "Chevron" ) && GUCEF_NULL != DetailsDecorOf( *browser, "Fourth.zip", "Chevron" ) &&
                                                  FirstColourOf( DetailsDecorOf( *browser, "Critter.zip", "Chevron" ) ).a > 0 && FirstColourOf( DetailsDecorOf( *browser, "Fourth.zip", "Chevron" ) ).a > 0; }, 200 ) );
        const GUI::CColour openColour = FirstColourOf( DetailsDecorOf( *browser, "Critter.zip", "Chevron" ) );
        const GUI::CColour canOpenColour = FirstColourOf( DetailsDecorOf( *browser, "Fourth.zip", "Chevron" ) );
        ASSERT_TRUE( openColour.b > openColour.r + 100 && canOpenColour != openColour && canOpenColour.r > 150 && canOpenColour.g > 150 && abs( (Int32) canOpenColour.b - (Int32) canOpenColour.r ) < 40 );

        CORE::CString::StringVector names;
        names.push_back( "Critter.zip" );
        ASSERT_TRUE( browser->SelectNames( names ) );
        const GUI::TContextMenuItemVector& actions = browser->GetItemActions();
        ASSERT_TRUE( actions.size() >= 3 && "Browse" == actions[ 0 ].text && "Close on server" == actions[ 1 ].text && actions[ 1 ].enabled );
        ASSERT_TRUE( browser->ChooseItemAction( CWorkbenchShell::ActionPackClose ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !packs->IsBusy( packPath ); }, 2000 ) );
        ASSERT_TRUE( packs->WasLastCloseSuccessful() && fixture.WaitFor( [&]() { return 0 == ServerLeaseCount( serverPack ); }, 300 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 == ( FlagsOfRow( *browser, "Critter.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ACCENT ) || 0 != ( FlagsOfRow( *browser, "Critter.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ); }, 600 ) );

        // the console commands: open, then the answer when it is done, then close
        CWorkbenchConsoleCommands* commands = fixture.layer->GetCommands();
        ASSERT_TRUE( GUCEF_NULL != commands );
        ASSERT_TRUE( commands->Run( "remote open-pack " + CORE::CString( "/" ) + CAssetMounter::RemoteStoreRoot + "/avstore/remote_wbpacks/original/Species/Third.zip" ) );
        ASSERT_TRUE( ConsoleText( *fixture.layer ).HasSubstr( "Opening /remote-assetstore/avstore/remote_wbpacks/original/Species/Third.zip on the server" ) >= 0 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ConsoleText( *fixture.layer ).HasSubstr( "Third.zip is open on the server" ) >= 0; }, 2000 ) );
        ASSERT_TRUE( 1 == ServerLeaseCount( "avstore/remote_wbpacks/original/Species/Third.zip" ) );
        ASSERT_TRUE( commands->Run( "remote close-pack " + folder + "/Third.zip" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ConsoleText( *fixture.layer ).HasSubstr( "Third.zip is closed" ) >= 0; }, 2000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 == ServerLeaseCount( "avstore/remote_wbpacks/original/Species/Third.zip" ); }, 300 ) );
        ASSERT_TRUE( commands->Run( "remote open-pack" ) && ConsoleText( *fixture.layer ).HasSubstr( "Usage: remote open-pack" ) >= 0 );
        ASSERT_TRUE( commands->Run( "remote open-pack " + folder + "/notes.txt" ) && ConsoleText( *fixture.layer ).HasSubstr( "notes.txt is not a pack that can be opened" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemotePackFailures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemotePacks: a damaged zip, a server that is at its limit and a server that cannot open packs each say so on the row and in the tooltip, Retry opens the zip that was replaced, and the rows and the breadcrumb pass the layout lint in both views" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackHostGuard guard;
        WBREMOTETEST::CRemoteWorld world( "wbpackfail" );
        world.serverConfig.maxOpenSubArchivesPerOwner = 1;     // the service sets it on the VFS when it opens; the store of the workbench in this process opens one after it
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) && world.AddPack( "Sword Pack" ) );
        const CORE::CString species = world.directory + "/store/original/Species";
        ASSERT_TRUE( WritePackFiles( species, world.directory + "/scratch" ) );
        CRemoteFixture fixture( "wbpackfail_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        ASSERT_TRUE( ConnectToRemoteRoot( fixture, world ) );
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetMaxOpenSubArchivesPerOwner( 1 );
        GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
        CWorkbenchPackDecorator* packs = fixture.shell->GetPackDecorator();
        ASSERT_TRUE( GUCEF_NULL != browser && GUCEF_NULL != packs );
        if ( GUCEF_NULL == browser || GUCEF_NULL == packs )
            return;
        const CORE::CString folder = "/" + CAssetMounter::RemoteStoreRoot + "/avstore/remote_wbpackfail/original/Species";
        const GUI::CContentBrowserForm::EViewMode details = GUI::CContentBrowserForm::VIEWMODE_DETAILS;
        browser->SetViewMode( details );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ); }, 600 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != FlagsOfRow( *browser, "Broken.zip" ) && 0 != FlagsOfRow( *browser, "Other.zip" ) && 0 != FlagsOfRow( *browser, "Fourth.zip" ) && 0 != FlagsOfRow( *browser, "Third.zip" ); }, 2000 ) );

        // damaged: the row fails with the words, a Retry is offered
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Broken.zip" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != ( FlagsOfRow( *browser, "Broken.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ERROR ); }, 2000 ) );
        ASSERT_TRUE( StatusOfRow( *browser, "Broken.zip" ).HasSubstr( "the archive is damaged" ) == 0 && BrowserIsIn( *browser, folder ) );
        CORE::CString::StringVector names;
        names.push_back( "Broken.zip" );
        ASSERT_TRUE( browser->SelectNames( names ) && !browser->GetItemActions().empty() && "Retry" == browser->GetItemActions()[ 0 ].text );

        // the file is replaced by a zip: Retry opens it (the pack changed on the server since it was listed: the open is repeated by itself)
        {
            CORE::CString::StringVector zipNames, zipSources;
            zipNames.push_back( "readme.txt" );
            zipSources.push_back( world.directory + "/scratch/readme.txt" );
            ASSERT_TRUE( MakeZipFile( species + "/Broken.zip", zipNames, zipSources ) );
        }
        ASSERT_TRUE( browser->ChooseItemAction( CWorkbenchShell::ActionPackOpen ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, folder + "/Broken.zip" ); }, 3000 ) );
        ASSERT_TRUE( 1 == ServerLeaseCount( "avstore/remote_wbpackfail/original/Species/Broken.zip" ) );

        // the limit: one pack per owner is open, so the next one is refused with the words for it; closing the first lets the second open
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != FlagsOfRow( *browser, "Other.zip" ); }, 1500 ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Other.zip" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != ( FlagsOfRow( *browser, "Other.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ERROR ); }, 2000 ) );
        ASSERT_TRUE( "the server has too many packs open; close one or try again later" == StatusOfRow( *browser, "Other.zip" ) );
        ASSERT_TRUE( fixture.shell->ClosePack( folder + "/Broken.zip" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !packs->IsBusy( folder + "/Broken.zip" ); }, 2000 ) );
        ASSERT_TRUE( packs->WasLastCloseSuccessful() && fixture.WaitFor( [&]() { return 0 == ServerLeaseCount( "avstore/remote_wbpackfail/original/Species/Broken.zip" ); }, 300 ) );
        names.clear();
        names.push_back( "Other.zip" );
        ASSERT_TRUE( browser->SelectNames( names ) && browser->ChooseItemAction( CWorkbenchShell::ActionPackOpen ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, folder + "/Other.zip" ); }, 3000 ) );

        // a server that cannot open packs: the row says to update it
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != FlagsOfRow( *browser, "Third.zip" ); }, 1500 ) );
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetEnabled( false );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Third.zip" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != ( FlagsOfRow( *browser, "Third.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ERROR ); }, 2000 ) );
        ASSERT_TRUE( "the server cannot open packs; update the server" == StatusOfRow( *browser, "Third.zip" ) );
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetEnabled( true );

        // the picture of the rows: one that can be opened (Fourth), one that is open (Other), one that fails (Third) and one that is opening (Critter, which the limit refuses
        // once the server answers)
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != ( FlagsOfRow( *browser, "Other.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ACCENT ); }, 1500 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != ( FlagsOfRow( *browser, "Third.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ERROR ); }, 600 ) );
        VFS::CVfsGlobal::Instance()->GetVfs().GetSubArchiveHost().SetMaxOpenSubArchivesPerOwner( 8 );
        ShowWorkbenchPlace( *fixture.shell, WORKBENCHPLACE_CONTENT );
        fixture.Frames( 2 );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Critter.zip" ) ) );
        IMAGE::TPixelMapPtr pixels;
        // the interface is held up for longer than the least time an open is shown busy before its first frame: the row is busy in it all the same
        MT::PrecisionDelay( CWorkbenchPackDecorator::MinBusyShownInMs + 150 );
        // frames of the interface without the pulse of the connection, until the picture is that of the row that is busy: how long that takes
        // depends on how fast the interface is drawn, the row is busy for at least the time of MinBusyShownInMs from the first of them
        bool busyShot = false;
        for ( UInt32 i=0; i<500 && !busyShot; ++i )
        {
            fixture.shell->Update( 5 );
            fixture.window->RenderFrame( &pixels );
            busyShot = 0 != ( FlagsOfRow( *browser, "Critter.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BUSY ) && 0 != ( FlagsOfRow( *browser, "Fourth.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_BROWSABLE ) &&
                       0 != ( FlagsOfRow( *browser, "Third.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ERROR ) && 0 != ( FlagsOfRow( *browser, "Other.zip" ) & GUI::CIContentItemDecorator::ITEMFLAG_ACCENT ) && browser->IsSpinnerAnimating();
            if ( !busyShot )
                MT::PrecisionDelay( 20 );
        }
        ASSERT_TRUE( busyShot );
        ASSERT_TRUE( "opening..." == BadgeTextOfRow( *browser, "Critter.zip" ) && "open" == BadgeTextOfRow( *browser, "Other.zip" ) && "failed" == BadgeTextOfRow( *browser, "Third.zip" ) && BadgeTextOfRow( *browser, "Fourth.zip" ).IsNULLOrEmpty() );
        ASSERT_TRUE( "ZIP pack" == browser->GetListedItem( (UInt32) IndexOfRow( *browser, "Fourth.zip" ) ).typeName && "ZIP pack" == browser->GetListedItem( (UInt32) IndexOfRow( *browser, "Third.zip" ) ).typeName );
        // the pictures of the rows are those of a browser that is 450 pixels wide
        fixture.shell->GetCatalogWorkspace()->GetSplitter()->SetFirstPaneExtent( 450 );
        pixels = fixture.Frames( 4 );
        DumpPicture( pixels, "final_packs" );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !packs->IsBusy( folder + "/Critter.zip" ); }, 3000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, folder + "/Critter.zip" ); }, 3000 ) );
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != FlagsOfRow( *browser, "Critter.zip" ) && 0 != FlagsOfRow( *browser, "Third.zip" ) && 0 != FlagsOfRow( *browser, "Fourth.zip" ); }, 1500 ) );

        // the layout lint of the parts, rows with every state
        ASSERT_TRUE( LintPackParts( fixture, "rows" ) );
        ASSERT_TRUE( fixture.shell->GetBrowser()->GetListedCount() > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteModels( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteModels: the models in a zip of a pack of the remote store carry a badge per state (not converted, Ogre, Ogre cached, outdated with its reason, failed); a double click converts what is not converted or outdated first as a job of the service (the view says so, the outdated version is never shown) and shows the cooked output, fetches the cooked files of what is current, a failure says why with a Retry, and a model outside a pack is a quick look" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackHostGuard guard;
        // the errors and warnings that are logged: the steps that go well log none, a step that fails on purpose logs what it should and is taken away after it
        CLogProblemWatch watch;
        WBREMOTETEST::CRemoteWorld world( "wbmodels" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        // the pack of the server: a folder with a zip of models, ingested; a model that is in no pack lies beside the packs
        const CORE::CString scratch = world.directory + "/scratch";
        const CORE::CString content = world.directory + "/packs/Zoo";
        ASSERT_TRUE( WriteModelZip( content + "/Species/Critter.zip", scratch, "the fern as it was converted\n" ) && WriteTestFile( content + "/readme.txt", "a pack\n" ) &&
                     WriteTestFile( content + "/SM_Plain_01.fbx", "a model next to the zip\n" ) );
        ASSERT_TRUE( WriteTestFile( world.directory + "/store/original/Loose/Loose.gltf", BuildTestGltf() ) );
        // a folder of the original area that is two levels deep as a pack folder is, and that is no pack of the catalogue
        ASSERT_TRUE( WriteTestFile( world.directory + "/store/original/disk/notapack/Plain.gltf", BuildTestGltf() ) );
        ASSERT_TRUE( world.mounter.Mount( "disk/zoo", content ) );
        ASSETSTORE::CAssetIngestRequest ingest;
        ingest.sourceId = ASSETSTORE::CPrimaryAssetStoreSettings::DiskSourceId;
        ingest.contentPath = "disk/zoo";
        ingest.keep = ASSETSTORE::AssetKeepPolicyToString( ASSETSTORE::ASSETKEEP_BOTH );
        ingest.locationId = world.serverConfig.primaryStore.defaultLocationId;
        CORE::CFutureResult ingesting = world.serverService->IngestAsync( CORE::CString::Empty, ingest );
        ASSERT_TRUE( ingesting.HasAFuture() );
        for ( UInt32 i=0; i<3000 && !ingesting.IsReady(); ++i )
            world.Pump( 10 );
        ASSETSTORE::CAssetIngestResult ingested;
        ASSERT_TRUE( ASSETSTORE::CIAssetStoreService::TryGetFutureResult( ingesting, ingested ) && !ingested.packId.IsNULLOrEmpty() );
        ASSETSTORE::CAssetPackRecord pack;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->GetPack( ingested.packId, pack ) );
        const CORE::CString packFolder = ASSETSTORE::CPackStorageLayout( pack.m_rootPath ).GetPackFolder();
        const CORE::CString serverOriginal = "avstore/remote_wbmodels/original/" + packFolder;
        ASSERT_TRUE( !packFolder.IsNULLOrEmpty() && CORE::FileExists( world.directory + "/store/original/" + packFolder + "/Species/Critter.zip" ) );

        CRemoteFixture fixture( "wbmodels_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
        CWorkbenchPackDecorator* packs = fixture.shell->GetPackDecorator();
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( GUCEF_NULL != browser && GUCEF_NULL != packs );
        if ( GUCEF_NULL == browser || GUCEF_NULL == packs )
            return;
        browser->SetViewMode( GUI::CContentBrowserForm::VIEWMODE_DETAILS );
        // what is known of a model is asked again after its lifetime, whatever else happens: the steps of this test take as long as the machine takes, so the lifetime
        // is longer than the test, and the asking again after it is a step of its own below
        packs->SetModelStateLifetime( 3600000 );

        // the converter of the service, and the mesh it hands out as the cooked output
        const CORE::CString meshFile = world.directory + "/quad.mesh";
        ASSERT_TRUE( WriteQuadMeshFile( OgreStageOf( shell ), meshFile ) );
        CModelConverterHook hook( meshFile );
        CHookGuard hookGuard( world, &hook );

        // before this computer has seen the zip: the fern is converted on the server, and then the zip is replaced by one with another fern, so the original is not what was converted
        ASSERT_TRUE( ConvertOnServer( world, serverOriginal + "/Species/Critter.zip/SM_Fern_01.fbx" ) );
        ASSERT_TRUE( ConvertOnServer( world, serverOriginal + "/Species/Critter.zip/SM_Pine_01.fbx" ) );
        ASSERT_TRUE( ConvertOnServer( world, serverOriginal + "/Species/Critter.zip/SM_Rock_01.fbx" ) );
        const UInt32 serverCalls = hook.GetCallCount();
        const UInt32 serverConverted = (UInt32) hook.GetConverted().size();
        ASSERT_TRUE( serverCalls >= 3 && 3 == serverConverted );
        ASSERT_TRUE( WriteModelZip( world.directory + "/store/original/" + packFolder + "/Species/Critter.zip", scratch, "the fern after somebody edited it in the original, longer than before\n" ) );
        ASSERT_TRUE( ConnectToRemoteRoot( fixture, world ) );

        const CORE::CString folder = "/" + CAssetMounter::RemoteStoreRoot + "/" + serverOriginal + "/Species";
        const CORE::CString zipPath = folder + "/Critter.zip";
        const CORE::CString treePath = zipPath + "/SM_Tree_01.fbx";
        const CORE::CString rockPath = zipPath + "/SM_Rock_01.fbx";
        const CORE::CString fernPath = zipPath + "/SM_Fern_01.fbx";
        const CORE::CString deadPath = zipPath + "/SM_Dead_01.fbx";
        const CORE::CString pinePath = zipPath + "/SM_Pine_01.fbx";
        // a folder of the original area that has the depth of a pack folder and is no pack of the catalogue: no badge, whatever the folders around it hold
        const CORE::CString notAPack = "/" + CAssetMounter::RemoteStoreRoot + "/avstore/remote_wbmodels/original/disk/notapack";
        ASSERT_TRUE( fixture.WaitFor( [&]() { return browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, notAPack ); }, 1500 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "Plain.gltf" ); }, 1500 ) );
        fixture.Frames( 60 );
        ASSERT_TRUE( BadgeTextOfRow( *browser, "Plain.gltf" ).IsNULLOrEmpty() && 0 == FlagsOfRow( *browser, "Plain.gltf" ) && StatusOfRow( *browser, "Plain.gltf" ).IsNULLOrEmpty() );
        ASSERT_TRUE( 1 == packs->GetPackQueryCount() );
        const UInt32 queriesBeforeZip = packs->GetPackQueryCount();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ); }, 600 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != FlagsOfRow( *browser, "Critter.zip" ); }, 1500 ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Critter.zip" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, zipPath ); }, 3000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "SM_Tree_01.fbx" ) && Contains( browser->GetListedNames(), "SM_Dead_01.fbx" ); }, 1500 ) );

        // nothing was converted but the fern (of which the original changed since): every other model says so, with the hollow circle; the rows ask for what they show only, and the answer is not worked out again
        const char* const names[] = { "SM_Tree_01.fbx", "SM_Rock_01.fbx", "SM_Bush_01.fbx", "SM_Fern_01.fbx", "SM_Dead_01.fbx" };
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Not converted" == BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ) && "Not converted" == BadgeTextOfRow( *browser, "SM_Dead_01.fbx" ); }, 3000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Outdated: original changed" == BadgeTextOfRow( *browser, "SM_Fern_01.fbx" ) && "Ogre" == BadgeTextOfRow( *browser, "SM_Pine_01.fbx" ) && "Ogre" == BadgeTextOfRow( *browser, "SM_Rock_01.fbx" ); }, 3000 ) );
        for ( UInt32 i=0; i<5; ++i )
            if ( 3 != i && 1 != i )
                ASSERT_TRUE( "Not converted" == BadgeTextOfRow( *browser, names[ i ] ) && GUI::CIContentItemDecorator::BadgeCircle == BadgeIconOfRow( *browser, names[ i ] ) && 0 == FlagsOfRow( *browser, names[ i ] ) );
        ASSERT_TRUE( StatusOfRow( *browser, "SM_Tree_01.fbx" ).HasSubstr( "double-click to convert it on the server" ) >= 0 );
        // the catalogue was asked once which pack the folder of these models is in, and its answer is kept for all the files of the folder
        const UInt32 jobsAfterFirstAsk = packs->GetModelJobCount();
        ASSERT_TRUE( jobsAfterFirstAsk >= 10 && jobsAfterFirstAsk <= 12 );
        ASSERT_TRUE( queriesBeforeZip + 1 == packs->GetPackQueryCount() );
        ASSERT_TRUE( "Outdated: original changed" == BadgeTextOfRow( *browser, "SM_Fern_01.fbx" ) );
        fixture.Frames( 40 );
        ASSERT_TRUE( jobsAfterFirstAsk == packs->GetModelJobCount() && queriesBeforeZip + 1 == packs->GetPackQueryCount() );
        // an answer that is older than the lifetime is asked again, for the rows that are shown: with a lifetime that is over at once every row asks again
        packs->SetModelStateLifetime( 1 );
        MT::PrecisionDelay( 5 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return packs->GetModelJobCount() > jobsAfterFirstAsk; }, 3000 ) );
        packs->SetModelStateLifetime( 3600000 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Not converted" == BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ) && "Outdated: original changed" == BadgeTextOfRow( *browser, "SM_Fern_01.fbx" ); }, 3000 ) );
        // the jobs that were asked for are done before the count is taken again
        ASSERT_TRUE( fixture.WaitFor( [&]() { const UInt32 count = packs->GetModelJobCount(); fixture.Frames( 5 ); return count == packs->GetModelJobCount(); }, 5000 ) );
        const UInt32 jobsAfterExpiry = packs->GetModelJobCount();
        fixture.Frames( 40 );
        ASSERT_TRUE( jobsAfterExpiry == packs->GetModelJobCount() );
        ASSERT_TRUE( HappyPathIsClean( watch, "the models of the zip are asked for" ) );

        // the double click on a model that is not converted: the view is empty and says what happens, the row is busy, the job of the service is on the jobs page, nothing is shown meanwhile
        CORE::CString::StringVector selected;
        selected.push_back( "SM_Tree_01.fbx" );
        hook.SetDelay( 700 );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Tree_01.fbx" ) ) );
        CWorkbenchModelConversion* conversion = shell.GetModelConversion();
        ASSETSTORE::CIAssetStoreService* service = fixture.Pane().GetService();
        ASSERT_TRUE( GUCEF_NULL != conversion && GUCEF_NULL != service && conversion->IsBusy( treePath ) && 1 == conversion->GetStartCount() );
        ASSERT_TRUE( "Converting for Ogre on the server..." == shell.GetViewMessage() && !shell.GetModelView().IsLoaded() );
        bool busySeen = false, jobSeen = false, activitySeen = false;
        ASSERT_TRUE( fixture.WaitFor( [&]() {
            busySeen = busySeen || 0 != ( FlagsOfRow( *browser, "SM_Tree_01.fbx" ) & GUI::CIContentItemDecorator::ITEMFLAG_BUSY );
            activitySeen = activitySeen || shell.GetActivityService().GetActiveCount() > 0;
            ASSETSTORE::CAssetJobPage jobs;
            if ( !jobSeen && ASSETSTORE::ASSETSTORE_STATUS_OK == service->ListJobs( CORE::CString::Empty, 50, jobs ) )
                for ( size_t j=0; j<jobs.entries.size(); ++j )
                    jobSeen = jobSeen || ( "reprocess" == jobs.entries[ j ].kind && jobs.entries[ j ].scope.HasSubstr( "SM_Tree_01" ) >= 0 );
            if ( !conversion->IsBusy( treePath ) || shell.GetModelView().IsLoaded() )
                return true;
            return false; }, 1500 ) );
        ASSERT_TRUE( busySeen && jobSeen && activitySeen );
        ASSERT_TRUE( serverCalls + 1 == hook.GetCallCount() && serverConverted + 1 == hook.GetConverted().size() && "Species/Critter.zip/SM_Tree_01.fbx" == hook.GetConverted()[ serverConverted ] );

        // then the cooked output is fetched and shown: what is shown is the cooked mesh of the member (a quad of four vertices), labelled as the cooked output
        CModelView& model = shell.GetModelView();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && CAssetMounter::NormalizePath( treePath ) == shell.GetShownPath() && !shell.IsOpening(); }, 4000 ) );
        ASSERT_TRUE( shell.GetViewMessage().IsNULLOrEmpty() && 4 == model.GetStatistics().vertexCount && model.GetGroupName().HasSubstr( "gucef-ogre3d" ) >= 0 && model.GetMeshName().HasSubstr( "SM_Tree_01.mesh" ) >= 0 );
        ASSERT_TRUE( CORE::CString( "cooked Ogre v1 output (gucef-ogre3d)" ) == shell.GetShownSourceDescription() && shell.GetShownCookedOutput().IsCurrent() );
        ASSERT_TRUE( CAssetMounter::NormalizePath( treePath ) == shell.GetShownPath() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ); }, 1500 ) );
        ASSERT_TRUE( GUI::CIContentItemDecorator::BadgeCheck == BadgeIconOfRow( *browser, "SM_Tree_01.fbx" ) && StatusOfRow( *browser, "SM_Tree_01.fbx" ).HasSubstr( "converted 20" ) >= 0 );

        // a model that is current on the server and not in the cache of this computer: no conversion, its cooked files are fetched, then it is shown
        const UInt32 callsBeforePine = hook.GetCallCount();
        ASSERT_TRUE( GUI::CIContentItemDecorator::BadgeCheck == BadgeIconOfRow( *browser, "SM_Pine_01.fbx" ) && StatusOfRow( *browser, "SM_Pine_01.fbx" ).HasSubstr( "current on the server" ) >= 0 );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Pine_01.fbx" ) ) );
        CModelView& pineModel = shell.GetModelView();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return pineModel.IsLoaded() && CAssetMounter::NormalizePath( pinePath ) == shell.GetShownPath() && !shell.IsOpening(); }, 4000 ) );
        ASSERT_TRUE( callsBeforePine == hook.GetCallCount() && pineModel.GetMeshName().HasSubstr( "SM_Pine_01.mesh" ) >= 0 && shell.GetShownCookedOutput().IsCurrent() && 4 == pineModel.GetStatistics().vertexCount );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Pine_01.fbx" ); }, 1500 ) );

        ASSERT_TRUE( HappyPathIsClean( watch, "a model converted and shown, a current one fetched and shown" ) );

        // a model whose converter fails: the row is an error with the words of the job, the view says so too, and Retry is offered
        hook.SetFailWord( "Dead" );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Dead_01.fbx" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return 0 != ( FlagsOfRow( *browser, "SM_Dead_01.fbx" ) & GUI::CIContentItemDecorator::ITEMFLAG_ERROR ); }, 3000 ) );
        ASSERT_TRUE( "Failed" == BadgeTextOfRow( *browser, "SM_Dead_01.fbx" ) && StatusOfRow( *browser, "SM_Dead_01.fbx" ).HasSubstr( "failed on purpose" ) >= 0 );
        ASSERT_TRUE( shell.GetViewMessage().HasSubstr( "failed on purpose" ) >= 0 && !model.IsLoaded() );
        selected.clear();
        selected.push_back( "SM_Dead_01.fbx" );
        ASSERT_TRUE( browser->SelectNames( selected ) && !browser->GetItemActions().empty() && "Retry" == browser->GetItemActions()[ 0 ].text );
        // what the step that failed on purpose logs: the failure of the conversion, as a warning
        ASSERT_TRUE( watch.Expect( "failed on purpose" ) >= 1 );
        ASSERT_TRUE( HappyPathIsClean( watch, "the failed conversion" ) );

        // the fern is outdated: the original changed (the bytes of the member are not what the entry of the converter holds)
        ASSERT_TRUE( "Outdated: original changed" == BadgeTextOfRow( *browser, "SM_Fern_01.fbx" ) );
        CWorkbenchPackDecorator::TModelInfo fernInfo;
        ASSERT_TRUE( packs->GetModelInfo( fernPath, fernInfo ) && CWorkbenchPackDecorator::MODELSTATE_OUTDATED == fernInfo.state && CCookedOutputResolver::STALEREASON_ORIGINAL_CHANGED == fernInfo.reason );
        ASSERT_TRUE( StatusOfRow( *browser, "SM_Fern_01.fbx" ).HasSubstr( "double-click to convert it again before it is shown" ) >= 0 && GUI::CIContentItemDecorator::BadgeCircle == BadgeIconOfRow( *browser, "SM_Fern_01.fbx" ) );
        ASSERT_TRUE( 0 != ( FlagsOfRow( *browser, "SM_Fern_01.fbx" ) & GUI::CIContentItemDecorator::ITEMFLAG_ACCENT ) );
        ASSERT_TRUE( "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ) && "Ogre" == BadgeTextOfRow( *browser, "SM_Rock_01.fbx" ) && "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Pine_01.fbx" ) && "Not converted" == BadgeTextOfRow( *browser, "SM_Bush_01.fbx" ) && "Failed" == BadgeTextOfRow( *browser, "SM_Dead_01.fbx" ) );

        // the picture of the rows in each state, and the lint of the rows in both views
        // the pictures of the rows are those of a browser that is 450 pixels wide
        shell.GetCatalogWorkspace()->GetSplitter()->SetFirstPaneExtent( 450 );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 6 );
        DumpPicture( pixels, "final_models" );
        ASSERT_TRUE( LintPackParts( fixture, "models" ) );

        // the double click on the outdated model: it is converted again first, the outdated version is never shown (the cooked mesh of the tree, which is shown now, is gone with
        // the views), the view says so; then the new output is fetched and shown
        hook.SetDelay( 500 );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Fern_01.fbx" ) ) && conversion->IsBusy( fernPath ) );
        bool neverShown = true;
        bool messageSeen = false;
        UInt32 converting = 0;
        ASSERT_TRUE( fixture.WaitFor( [&]() {
            if ( conversion->IsBusy( fernPath ) )
            {
                ++converting;
                neverShown = neverShown && !model.IsLoaded();
                messageSeen = messageSeen || "Converting for Ogre on the server..." == shell.GetViewMessage();
            }
            return converting > 0 && !conversion->IsBusy( fernPath ); }, 2000 ) );
        ASSERT_TRUE( neverShown && messageSeen && converting >= 3 );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && !shell.IsOpening(); }, 4000 ) );
        ASSERT_TRUE( CAssetMounter::NormalizePath( fernPath ) == shell.GetShownPath() && model.GetMeshName().HasSubstr( "SM_Fern_01.mesh" ) >= 0 && shell.GetShownCookedOutput().IsCurrent() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Fern_01.fbx" ); }, 1500 ) );
        ASSERT_TRUE( serverCalls + 3 == hook.GetCallCount() );      // the tree, the failed dead one, and the fern again

        // the converter works again: Retry converts the failed model and fetches its files
        hook.SetFailWord( CORE::CString::Empty );
        selected.clear();
        selected.push_back( "SM_Dead_01.fbx" );
        ASSERT_TRUE( browser->SelectNames( selected ) && browser->ChooseItemAction( CWorkbenchShell::ActionModelRetry ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !conversion->IsBusy( deadPath ) && serverCalls + 4 == hook.GetCallCount(); }, 3000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Dead_01.fbx" ) && 0 == FlagsOfRow( *browser, "SM_Dead_01.fbx" ); }, 3000 ) );
        // and it is shown: Ogre finds the cooked file that was written after the folders of the pack were listed for the models that were shown before it
        ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && !shell.IsOpening() && CAssetMounter::NormalizePath( deadPath ) == shell.GetShownPath(); }, 4000 ) );
        ASSERT_TRUE( model.GetMeshName().HasSubstr( "SM_Dead_01.mesh" ) >= 0 && 4 == model.GetStatistics().vertexCount && shell.GetViewMessage().IsNULLOrEmpty() );

        // a model converted and shown, then another of the same folder: the cooked files of the second are new to the folders that Ogre listed for the first
        const char* const sequence[] = { "SM_Oak_01.fbx", "SM_Elm_01.fbx" };
        hook.SetDelay( 100 );
        for ( UInt32 i=0; i<2; ++i )
        {
            const CORE::CString name = sequence[ i ];
            const CORE::CString path = zipPath + "/" + name;
            ASSERT_TRUE( "Not converted" == BadgeTextOfRow( *browser, name ) );
            ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, name ) ) );
            ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && !shell.IsOpening() && CAssetMounter::NormalizePath( path ) == shell.GetShownPath() && !conversion->IsBusy( path ); }, 8000 ) );
            ASSERT_TRUE( model.GetMeshName().HasSubstr( name.SubstrToChar( '.', true ) + ".mesh" ) >= 0 && 4 == model.GetStatistics().vertexCount && shell.GetViewMessage().IsNULLOrEmpty() );
            ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre, cached" == BadgeTextOfRow( *browser, name ); }, 1500 ) );
        }

        // two models double clicked one right after the other: both conversions start at once, the service lets the second wait for the pack of the first (its jobs page says so),
        // and the model of the second double click is the one that is shown when they are done; the first is converted and shows at its own double click
        hook.SetDelay( 700 );
        const CORE::CString ashPath = zipPath + "/SM_Ash_01.fbx";
        const CORE::CString yewPath = zipPath + "/SM_Yew_01.fbx";
        const UInt32 startsBefore = conversion->GetStartCount();
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Ash_01.fbx" ) ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Yew_01.fbx" ) ) );
        ASSERT_TRUE( conversion->IsBusy( ashPath ) && conversion->IsBusy( yewPath ) && startsBefore + 2 == conversion->GetStartCount() );
        bool waitingSeen = false;
        ASSERT_TRUE( fixture.WaitFor( [&]() {
            ASSETSTORE::CAssetJobPage jobs;
            if ( !waitingSeen && ASSETSTORE::ASSETSTORE_STATUS_OK == service->ListJobs( CORE::CString::Empty, 50, jobs ) )
                for ( size_t j=0; j<jobs.entries.size(); ++j )
                    waitingSeen = waitingSeen || "waiting for pack" == jobs.entries[ j ].stateText;
            return waitingSeen; }, 3000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return !conversion->IsBusy( ashPath ) && !conversion->IsBusy( yewPath ) && model.IsLoaded() && !shell.IsOpening(); }, 10000 ) );
        ASSERT_TRUE( CAssetMounter::NormalizePath( yewPath ) == shell.GetShownPath() && model.GetMeshName().HasSubstr( "SM_Yew_01.mesh" ) >= 0 );
        // the resource group of the cooked files is dropped while the model of it is shown (the next model of the folder is fetched): the views read nothing of what Ogre unloaded with it
        ASSERT_TRUE( fixture.mounter.InvalidateResourceGroup( shell.GetShownCookedOutput().mainFile ) );
        fixture.Frames( 10 );
        ASSERT_TRUE( CWorkbenchModelConversion::PHASE_DONE == conversion->GetOutcome( ashPath ).phase && CWorkbenchModelConversion::PHASE_DONE == conversion->GetOutcome( yewPath ).phase );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre" == BadgeTextOfRow( *browser, "SM_Ash_01.fbx" ); }, 3000 ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Ash_01.fbx" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && !shell.IsOpening() && CAssetMounter::NormalizePath( ashPath ) == shell.GetShownPath(); }, 6000 ) );
        ASSERT_TRUE( model.GetMeshName().HasSubstr( "SM_Ash_01.mesh" ) >= 0 && 4 == model.GetStatistics().vertexCount );
        ASSERT_TRUE( HappyPathIsClean( watch, "the retry, a model after another and two at once" ) );


        // a model that is in no pack: no badge (in the remote store as well as here)
        const CORE::CString loose = "/" + CAssetMounter::RemoteStoreRoot + "/avstore/remote_wbmodels/original/Loose";
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, loose ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "Loose.gltf" ); }, 1500 ) );
        fixture.Frames( 60 );
        ASSERT_TRUE( BadgeTextOfRow( *browser, "Loose.gltf" ).IsNULLOrEmpty() && 0 == FlagsOfRow( *browser, "Loose.gltf" ) && StatusOfRow( *browser, "Loose.gltf" ).IsNULLOrEmpty() );
        // the same model in a folder of this computer (no pack of a store): a quick look that says it is not converted, and no conversion is started
        ASSERT_TRUE( WriteTestFile( world.directory + "/loose/Loose.gltf", BuildTestGltf() ) && fixture.mounter.Mount( "loosemodels", world.directory + "/loose" ) );
        const UInt32 starts = conversion->GetStartCount();
        ASSERT_TRUE( browser->NavigateTo( CWorkbenchShell::VfsRootName, "/loosemodels" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "Loose.gltf" ); }, 1500 ) );
        fixture.Frames( 30 );
        ASSERT_TRUE( BadgeTextOfRow( *browser, "Loose.gltf" ).IsNULLOrEmpty() && 0 == FlagsOfRow( *browser, "Loose.gltf" ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "Loose.gltf" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && !shell.IsOpening() && shell.GetShownPath().HasSubstr( "Loose.gltf" ) >= 0; }, 4000 ) );
        ASSERT_TRUE( starts == conversion->GetStartCount() && shell.GetShownSourceDescription().HasSubstr( "Quick look (not converted)" ) >= 0 && shell.GetViewMessage().IsNULLOrEmpty() );
        // the model of the test names a picture that is not in the folder: the quick look says so, and Ogre says that it cannot find it while the material is made
        ASSERT_TRUE( watch.Expect( "checker.png" ) >= 1 );
        ASSERT_TRUE( HappyPathIsClean( watch, "a model that is in no pack" ) );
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

namespace {

/** Every file below a VFS folder with its size, its modification time and the digest of its content */
void
CollectFileFacts( const CORE::CString& folder, const CORE::CString& relative, GUCEF::map< CORE::CString, CORE::CString >& facts )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector files;
    vfs.GetFileList( files, folder, false, false, CORE::CString::Empty );
    for ( size_t f=0; f<files.size(); ++f )
    {
        const CORE::CString name = CORE::ExtractFilename( files[ f ] );
        const CORE::CString path = folder + "/" + name;
        facts[ relative + name ] = CORE::UInt64ToString( vfs.GetFileSize( path ) ) + ":" +
            CORE::UInt64ToString( vfs.GetFileModificationTime( path ).ToUnixEpochBasedTicksInMillisecs() ) + ":" + ASSETCONVERTER::CContentHash::HashFile( path );
    }
    VFS::CVFS::TStringVector folders;
    vfs.GetDirList( folders, folder, false, false, CORE::CString::Empty );
    for ( size_t d=0; d<folders.size(); ++d )
    {
        CORE::CString name = folders[ d ].ReplaceChar( '\\', '/' );
        while ( !name.IsNULLOrEmpty() && '/' == name.C_String()[ name.ByteSize() - 2 ] )
            name = name.CutChars( 1, false );
        name = CORE::ExtractFilename( name );
        facts[ relative + name + "/" ] = "folder";
        CollectFileFacts( folder + "/" + name, relative + name + "/", facts );
    }
}

}

/*-------------------------------------------------------------------------*/

static void
TestRemoteStorageScan( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "RemoteStorageScan: content placed by hand on the storage of the server, with nothing of the vendor in the other areas, is registered as a pack by \"remote scan-storage\" without anything below original changing; the models inside its zip then carry their badge in the folder that was shown already, and a double click converts one and shows it" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CPackHostGuard guard;
        CLogProblemWatch watch;
        WBREMOTETEST::CRemoteWorld world( "wbscan" );

        // the shape of a store that was filled by hand: the original area holds <vendor>/<package>/ with plain folders and zips, no other area exists
        const CORE::CString scratch = world.directory + "/scratch";
        const CORE::CString storeDisk = world.directory + "/store";
        const CORE::CString packDisk = storeDisk + "/original/VanvelzenSoftware/OwnContent";
        ASSERT_TRUE( WriteTestFile( packDisk + "/Resources/readme.txt", "made by the owner\n" ) && WriteTestPng( packDisk + "/Resources/panel.png", 8, 8 ) &&
                     WriteTestFile( packDisk + "/Spaceships/SM_Hull_01.fbx", "a hull\n" ) &&
                     WriteModelZip( packDisk + "/Species/First.zip", scratch, "the fern of the first zip\n" ) &&
                     WriteModelZip( packDisk + "/Species/Second.zip", scratch, "the fern of the second zip\n" ) );
        ASSERT_TRUE( !CORE::DirExists( storeDisk + "/intermediate" ) && !CORE::DirExists( storeDisk + "/gucef-ogre3d" ) );

        // scans are asked for by this test only
        world.serverConfig.scan.atStart = false;
        world.serverConfig.scan.schedule = CORE::CString::Empty;
        world.serverConfig.scan.settleSeconds = 0;
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        const CORE::CString serverOriginal = "avstore/remote_wbscan/original";
        const CORE::CString serverZip = serverOriginal + "/VanvelzenSoftware/OwnContent/Species/First.zip";
        GUCEF::map< CORE::CString, CORE::CString > before;
        CollectFileFacts( serverOriginal, CORE::CString::Empty, before );
        ASSERT_TRUE( before.size() >= 9 );
        ASSETSTORE::CAssetPackRecord pack;
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND == world.serverService->FindPackOfPath( serverZip + "/SM_Tree_01.fbx", pack ) );

        CRemoteFixture fixture( "wbscan_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        GUI::CContentBrowserForm* browser = fixture.shell->GetBrowser();
        CWorkbenchPackDecorator* packs = fixture.shell->GetPackDecorator();
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( GUCEF_NULL != browser && GUCEF_NULL != packs );
        if ( GUCEF_NULL == browser || GUCEF_NULL == packs )
            return;
        browser->SetViewMode( GUI::CContentBrowserForm::VIEWMODE_DETAILS );
        // longer than the test: a badge that appears does so because the answers were thrown away, not because they got old
        packs->SetModelStateLifetime( 3600000 );
        const CORE::CString meshFile = world.directory + "/quad.mesh";
        ASSERT_TRUE( WriteQuadMeshFile( OgreStageOf( shell ), meshFile ) );
        CModelConverterHook hook( meshFile );
        CHookGuard hookGuard( world, &hook );
        ASSERT_TRUE( ConnectToRemoteRoot( fixture, world ) );

        const CORE::CString folder = "/" + CAssetMounter::RemoteStoreRoot + "/" + serverOriginal + "/VanvelzenSoftware/OwnContent/Species";
        const CORE::CString zipPath = folder + "/First.zip";
        const CORE::CString treePath = zipPath + "/SM_Tree_01.fbx";
        ASSERT_TRUE( fixture.WaitFor( [&]() { return browser->NavigateTo( CWorkbenchShell::RemoteVfsRootName, folder ); }, 1500 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return 0 != FlagsOfRow( *browser, "First.zip" ); }, 1500 ) );
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "First.zip" ) ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return BrowserIsIn( *browser, zipPath ); }, 3000 ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return Contains( browser->GetListedNames(), "SM_Tree_01.fbx" ); }, 1500 ) );
        // what is no pack of the catalogue carries no badge, and that is the answer the workbench keeps
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return packs->GetPackQueryCount() >= 1; }, 1500 ) );
        fixture.Frames( 60 );
        browser->Refresh();
        ASSERT_TRUE( BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ).IsNULLOrEmpty() );

        CWorkbenchConsoleCommands* commands = fixture.layer->GetCommands();
        ASSERT_TRUE( GUCEF_NULL != commands && commands->Run( "remote scan-storage" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ConsoleText( *fixture.layer ).HasSubstr( "The storage scan is job " ) >= 0; }, 3000 ) );
        ASSETSTORE::CIAssetStoreService* service = fixture.Pane().GetService();
        ASSERT_TRUE( GUCEF_NULL != service );
        ASSETSTORE::CAssetJobEntry scanJob;
        ASSERT_TRUE( fixture.WaitFor( [&]() {
            ASSETSTORE::CAssetJobPage jobs;
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK != world.serverService->ListJobs( CORE::CString::Empty, 50, jobs ) )
                return false;
            for ( size_t j=0; j<jobs.entries.size(); ++j )
                if ( "scan" == jobs.entries[ j ].subKind && jobs.entries[ j ].IsEnded() )
                {
                    scanJob = jobs.entries[ j ];
                    return true;
                }
            return false; }, 3000 ) );
        ASSERT_TRUE( ASSETSTORE::ASSETJOB_STATE_DONE == scanJob.state );

        // registered in place: nothing below original differs, nothing was converted by the scan
        ASSERT_TRUE( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->FindPackOfPath( serverZip + "/SM_Tree_01.fbx", pack ) );
        ASSERT_TRUE( CORE::CString( "VanvelzenSoftware/OwnContent" ) == ASSETSTORE::CPackStorageLayout( pack.m_rootPath ).GetPackFolder() );
        ASSERT_TRUE( CORE::CString( "owned" ) == pack.m_licence.m_licenceClass );
        GUCEF::map< CORE::CString, CORE::CString > after;
        CollectFileFacts( serverOriginal, CORE::CString::Empty, after );
        ASSERT_TRUE( before == after );
        ASSERT_TRUE( 0 == hook.GetCallCount() );

        // the badges appear in the zip that is shown, without the folder being left
        ASSERT_TRUE( BrowserIsIn( *browser, zipPath ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Not converted" == BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ) && "Not converted" == BadgeTextOfRow( *browser, "SM_Rock_01.fbx" ); }, 3000 ) );

        // a double click on a model inside the zip converts it on the server and shows the cooked output
        ASSERT_TRUE( browser->ActivateItem( (UInt32) IndexOfRow( *browser, "SM_Tree_01.fbx" ) ) );
        CModelView& model = shell.GetModelView();
        ASSERT_TRUE( fixture.WaitFor( [&]() { return model.IsLoaded() && CAssetMounter::NormalizePath( treePath ) == shell.GetShownPath() && !shell.IsOpening(); }, 4000 ) );
        ASSERT_TRUE( 1 == hook.GetCallCount() && 1 == hook.GetConverted().size() && "Species/First.zip/SM_Tree_01.fbx" == hook.GetConverted()[ 0 ] );
        ASSERT_TRUE( 4 == model.GetStatistics().vertexCount && model.GetGroupName().HasSubstr( "gucef-ogre3d" ) >= 0 && model.GetMeshName().HasSubstr( "SM_Tree_01.mesh" ) >= 0 );
        ASSERT_TRUE( shell.GetShownCookedOutput().IsCurrent() && shell.GetViewMessage().IsNULLOrEmpty() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { browser->Refresh(); return "Ogre, cached" == BadgeTextOfRow( *browser, "SM_Tree_01.fbx" ); }, 1500 ) );
        ASSERT_TRUE( CORE::DirExists( storeDisk + "/intermediate/VanvelzenSoftware/OwnContent" ) && CORE::DirExists( storeDisk + "/gucef-ogre3d/VanvelzenSoftware/OwnContent" ) );
        after.clear();
        CollectFileFacts( serverOriginal, CORE::CString::Empty, after );
        ASSERT_TRUE( before == after );
        ASSERT_TRUE( HappyPathIsClean( watch, "a store filled by hand is scanned and a model of it converted" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestRemoteHandoffStoreItem( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Handoff: an item of an online store handed to a mode: one in the library opens in the mode; one that is not asks to import it and continue, "
                           "Open in Import and Conversion selects it there, Cancel does nothing, Import and continue queues the import, shows the mode and its progress and opens the model in the mode once it is imported" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CRegisteredFakeStore store;
        WBREMOTETEST::CRemoteWorld world( "wbhandoff" );
        CORE::CString error;
        ASSERT_TRUE( world.StartServer( error ) );
        ASSERT_TRUE( AddStoreItemPack( world, *store.fake, "sword-1", "Sword Pack" ) );
        CRemoteFixture fixture( "wbhandoff_wb" );
        ASSERT_TRUE( fixture.ready && fixture.sourcesOpened );
        CAssetSourcesPane& pane = fixture.Pane();
        ASSERT_TRUE( ConnectFixture( fixture, world ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return pane.GetStoreCount() >= 2; } ) );
        ASSERT_TRUE( pane.SelectStore( "fakesrc" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return GUCEF_NULL != pane.GetLibrary( "fakesrc" ) && !pane.GetLibrary( "fakesrc" )->IsLoading() && 2 == pane.GetLibrary( "fakesrc" )->GetItemCount(); } ) );
        CWorkbenchHandoff* handoff = fixture.shell->GetHandoff();
        ASSERT_TRUE( GUCEF_NULL != handoff );
        if ( GUCEF_NULL == handoff )
            return;
        GUI::CWorkspaceManager& workspaces = fixture.shell->GetFrame()->GetWorkspaces();

        // in the library: no question, the model opens in the Animator
        ASSERT_TRUE( handoff->HandOffStoreItem( CAnimatorWorkspace::WorkspaceId, "fakesrc", "sword-1", "Sword Pack" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchHandoff::WAIT_NONE == handoff->GetWait(); } ) );
        ASSERT_TRUE( CWorkbenchHandoff::QUESTION_NONE == handoff->GetQuestion() && handoff->GetProblem().IsNULLOrEmpty() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() && ASSETKIND_MODEL == fixture.shell->GetShownKind() && !fixture.shell->IsOpening(); } ) );

        // not in the library: the question, with three buttons that say what they do
        ASSERT_TRUE( handoff->HandOffStoreItem( CRiggingWorkspace::WorkspaceId, "fakesrc", "barrel-1", "Wooden Barrel" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchHandoff::QUESTION_NOT_IMPORTED == handoff->GetQuestion(); } ) );
        ASSERT_TRUE( handoff->GetQuestionText().HasSubstr( "Wooden Barrel is not in the primary store" ) == 0 && handoff->GetQuestionText().HasSubstr( "continue in Rigging" ) > 0 );
        ASSERT_TRUE( GUCEF_NULL != handoff->GetDialog() && handoff->GetDialog()->IsOpen() );
        GUI::CWidget* first = handoff->GetDialog()->GetWidget( "Button1" );
        ASSERT_TRUE( GUCEF_NULL != first && "Import and continue" == first->GetProperty( GUI::EWidgetProperty_Text ) );
        IMAGE::TPixelMapPtr question = fixture.Frames( 3 );
        DumpPicture( question, "handoff_not_imported_" + CORE::CString( GetTestRenderer() ) );

        // Open in Import and Conversion: the mode with the item selected
        ASSERT_TRUE( handoff->Answer( CWorkbenchHandoff::ANSWER_SHOW_IMPORT ) );
        ASSERT_TRUE( !handoff->GetDialog()->IsOpen() && CImportWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return "barrel-1" == pane.GetSelectedItemId(); } ) );

        // Cancel: nothing is queued, nothing waits
        ASSERT_TRUE( handoff->HandOffStoreItem( CRiggingWorkspace::WorkspaceId, "fakesrc", "barrel-1", "Wooden Barrel" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchHandoff::QUESTION_NOT_IMPORTED == handoff->GetQuestion(); } ) );
        handoff->GetDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_CANCEL );
        ASSERT_TRUE( CWorkbenchHandoff::QUESTION_NONE == handoff->GetQuestion() && CWorkbenchHandoff::WAIT_NONE == handoff->GetWait() );
        ASSERT_TRUE( CImportWorkspace::WorkspaceId == workspaces.GetActiveId() );

        // Import and continue (the first button of the dialog): the import is queued, the mode is shown at once, the progress is an activity
        ASSERT_TRUE( handoff->HandOffStoreItem( CRiggingWorkspace::WorkspaceId, "fakesrc", "barrel-1", "Wooden Barrel" ) );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchHandoff::QUESTION_NOT_IMPORTED == handoff->GetQuestion(); } ) );
        handoff->GetDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() );
        ASSERT_TRUE( CWorkbenchHandoff::WAIT_NONE != handoff->GetWait() && handoff->GetProgressText().HasSubstr( "Importing Wooden Barrel" ) == 0 );
        bool queued = false;
        ASSERT_TRUE( fixture.WaitFor( [&]()
        {
            ASSETSTORE::CAssetJobPage jobs;
            if ( ASSETSTORE::ASSETSTORE_STATUS_OK == world.serverService->ListJobs( CORE::CString::Empty, 100, jobs ) )
                for ( size_t j=0; j<jobs.entries.size(); ++j )
                    if ( "barrel-1" == jobs.entries[ j ].itemId )
                        queued = true;
            return queued;
        } ) );

        // the final step: once the import is done and the library has the pack, the model opens in Rigging, the wait ends without a problem
        ASSERT_TRUE( fixture.WaitFor( [&]() { return CWorkbenchHandoff::WAIT_NONE == handoff->GetWait(); }, 8000 ) );
        ASSERT_TRUE( handoff->GetProblem().IsNULLOrEmpty() && CWorkbenchHandoff::QUESTION_NONE == handoff->GetQuestion() );
        ASSERT_TRUE( fixture.WaitFor( [&]() { return ASSETKIND_MODEL == fixture.shell->GetShownKind() && !fixture.shell->IsOpening(); } ) );
        ASSERT_TRUE( CRiggingWorkspace::WorkspaceId == workspaces.GetActiveId() && fixture.shell->GetShownPath().HasSubstr( "sword_model.gltf" ) >= 0 );
        DumpPicture( fixture.Frames( 3 ), "handoff_imported_open_" + CORE::CString( GetTestRenderer() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchRemoteOpenTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.RemoteStore" );

    TestRemoteSourcesLayout();
    TestRemoteOpenStoreItem();
    TestRemoteHandoffStoreItem();
    TestRemoteOpenLibraryPack();
    TestRemoteContentBrowserListing();
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchRemoteStoreTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.RemoteStore" );

    TestRemoteStorePreferences();
    TestRemoteStoreDiscovery();
    TestRemoteStoreConnection();
    TestRemoteStoreUnreachable();
    TestRemoteStoreWorkbench();
    TestRemoteStorePage();
    TestRemoteStoreConsole();
    TestRemoteStoreReconnect();
    TestRemoteFilesOpen();
    TestRemoteFilesCooked();
    TestRemoteFilesReferenced();
    TestRemoteFilesDownload();
    TestRemoteFilesCompanions();
    TestRemoteFilesThumbnails();
    TestRemoteSourcesLayout();
    TestRemoteOpenStoreItem();
    TestRemoteHandoffStoreItem();
    TestRemoteOpenLibraryPack();
    TestRemoteContentBrowserListing();
    TestRemoteFilesNeverWait();
    TestRemoteFilesMigration();
    TestRemoteFilesKeepRefused();
    TestRemotePackOpen();
    TestRemotePackFailures();
    TestRemoteModels();
    TestRemoteStorageScan();
}

void
PerformAssetWorkbenchRemotePackTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.RemoteStore" );

    TestRemotePackOpen();
    TestRemotePackFailures();
    TestRemoteModels();
    TestRemoteStorageScan();
}

void
PerformAssetWorkbenchRemoteMigrationTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.RemoteStore" );

    TestRemoteFilesNeverWait();
    TestRemoteFilesMigration();
    TestRemoteFilesKeepRefused();
}

void
PerformAssetWorkbenchRemoteThumbnailTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.RemoteStore" );

    TestRemoteFilesThumbnails();
}

/*-------------------------------------------------------------------------*/
