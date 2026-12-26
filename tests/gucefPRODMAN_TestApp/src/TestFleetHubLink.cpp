/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#include <string.h>

#ifndef GUCEF_MT_CMUTEX_H
#include "gucefMT_CMutex.h"
#define GUCEF_MT_CMUTEX_H
#endif /* GUCEF_MT_CMUTEX_H ? */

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

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#include "gucefAUTH_CMemoryCredentialStore.h"
#define GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H
#endif /* GUCEF_AUTH_CMEMORYCREDENTIALSTORE_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#include "gucefDRNUTILS_CDevicePairingCrypto.h"
#define GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H
#endif /* GUCEF_DRNUTILS_CDEVICEPAIRINGCRYPTO_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#include "gucefPRODMAN_CFleetHubServiceHost.h"
#define GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CASYNC_H
#include "gucefCORE_CASync.h"
#define GUCEF_CORE_CASYNC_H
#endif /* GUCEF_CORE_CASYNC_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H
#include "gucefPRODMAN_CFleetHubShareMounts.h"
#define GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSHAREMOUNTS_H ? */

#ifndef GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H
#include "gucefPRODMAN_CReleaseShareProvider.h"
#define GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H
#endif /* GUCEF_PRODMAN_CRELEASESHAREPROVIDER_H ? */

#ifndef GUCEF_PRODMAN_CRELEASESHAREDECISION_H
#include "gucefPRODMAN_CReleaseShareDecision.h"
#define GUCEF_PRODMAN_CRELEASESHAREDECISION_H
#endif /* GUCEF_PRODMAN_CRELEASESHAREDECISION_H ? */

#ifndef GUCEF_VFSPLUGIN_DRN_CDRNBRIDGEGLOBAL_H
#include "vfspluginDRN_CDrnBridgeGlobal.h"
#define GUCEF_VFSPLUGIN_DRN_CDRNBRIDGEGLOBAL_H
#endif /* GUCEF_VFSPLUGIN_DRN_CDRNBRIDGEGLOBAL_H ? */

#include "TestFleetHelpers.h"
#include "TestUpdateTargetFixture.h"
#ifndef GUCEF_COMCORE_CUDPSOCKET_H
#include "CUDPSocket.h"
#define GUCEF_COMCORE_CUDPSOCKET_H
#endif /* GUCEF_COMCORE_CUDPSOCKET_H ? */

#ifndef GUCEF_COMCORE_CIPV4ADDRESS_H
#include "gucefCOMCORE_CIPv4Address.h"
#define GUCEF_COMCORE_CIPV4ADDRESS_H
#endif /* GUCEF_COMCORE_CIPV4ADDRESS_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestFleetHubLink.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** "café-node" in UTF-8: the name the node announces */
#define HUBLINKTEST_NODE_NAME "caf\xC3\xA9-node"

const char* const HubStaticKeyHex = "1a2b3c4d5e6f708192a3b4c5d6e7f8091a2b3c4d5e6f708192a3b4c5d6e7f809";
const char* const HubIssuerSeedHex = "8877665544332211ffeeddccbbaa99887766554433221100ffeeddccbbaa9988";

/*-------------------------------------------------------------------------*/

/** The machinery of the links of the node of a session */
CORE::CString
MachineryOfSession( DRN::CDRNSession& session )
{
    MT::CScopeMutex nodeLock( session.GetNode().GetLock() );
    return session.GetNode().GetLinkSettings().plan.machinery;
}

/*-------------------------------------------------------------------------*/

UInt64
NowMonotonicMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

/** Whether a broadcast can leave this host: there has to be a route for it */
bool
CanBroadcastHere( void )
{GUCEF_TRACE;

    COMCORE::CUDPSocket socket( false );
    socket.SetAllowBroadcast( true );
    if ( !socket.Open( (UInt16) 0 ) )
        return false;
    const char probe[] = "probe";
    const bool sent = socket.SendPacketTo( COMCORE::CIPv4Address( 0xFFFFFFFF, COMCORE::CIPv4Address::HostByteOrderToNetworkByteOrder( (UInt16) 9 ) ), probe, 5 ) == 5;
    socket.Close();
    return sent;
}

/*-------------------------------------------------------------------------*/

/**
 *  A port for the hub below the range of ephemeral ports (Linux 32768 and up): a node that keeps reconnecting to a hub
 *  that is away can, on the loopback interface, get its own ephemeral port as the port it connects to and so connect
 *  to itself, which keeps the port of a hub that is about to restart taken. GUCEF_TEST_PORT_BASE still decides when set
 */
UInt16
FindHubPort( void )
{
    if ( 0 != TESTFW::TestPortBase() )
        return TESTFW::FindFreeTcpAndUdpPort( 0 );
    static UInt32 next = 0;
    const UInt32 start = 21000 + (UInt32) ( ( CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs() / 7 ) % 8000 );
    for ( UInt32 i=0; i<2000; ++i )
    {
        const UInt16 candidate = (UInt16) ( start + ( ( next++ ) % 8000 ) );
        if ( candidate == TESTFW::TryBindTestPort( false, candidate ) && candidate == TESTFW::TryBindTestPort( true, candidate ) )
            return candidate;
    }
    return TESTFW::FindFreeTcpAndUdpPort( 0 );
}

/*-------------------------------------------------------------------------*/

/** Key agreement, signatures and the AEAD ciphers of codecspluginMONOCYPHER: the links to the hub are encrypted */
bool
EnsureCryptoCodecs( void )
{
    if ( DRN::CDRNCrypto::IsKeyAgreementAvailable() && DRN::CDRNCrypto::IsSignatureAvailable() )
        return true;
    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/codecspluginMONOCYPHER_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/codecspluginMONOCYPHER";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/codecspluginMONOCYPHER";
    CORE::CString secondPluginPath = "$MODULEDIR$/codecspluginMONOCYPHER_d";
    #endif
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
    return DRN::CDRNCrypto::IsKeyAgreementAvailable() && DRN::CDRNCrypto::IsSignatureAvailable();
}

/*-------------------------------------------------------------------------*/

/**
 *  A hub in this process: a remote service host on loopback tcp (its DRN node on a thread of its own, the rest on the
 *  global pulse generator the test thread drives), a fleet coordinator and the fleet served on the host
 */
class CHubWorld
{
    public:

    CORE::PulseGeneratorPtr pulse;
    DRNUTILS::CRemoteServiceHostSettings settings;
    TESTFW::CScopedTestDir stateDir;
    DRNUTILS::CRemoteServiceHost* host;
    CFleetCoordinator coordinator;
    MT::CMutex coordinatorLock;
    CFleetHubServiceHost* fleet;
    bool serveFleet;

    explicit CHubWorld( const CORE::CString& name, bool withFleet = true, bool announceOnLan = false )
        : pulse( CORE::CCoreGlobal::Instance()->GetPulseGenerator() ), settings(), stateDir( "HubLink" + name ), host( GUCEF_NULL )
        , coordinator(), coordinatorLock(), fleet( GUCEF_NULL ), serveFleet( withFleet )
    {
        settings.serviceName = CUpdateServiceSettings::DefaultHubService;
        settings.drnSessionName = CUpdateServiceSettings::DefaultHubSession;
        settings.sessionPort = FindHubPort();
        settings.bindAddress = "127.0.0.1";
        settings.linkTimeoutMs = 1500;
        settings.echoIntervalMs = 250;
        settings.tickIntervalMs = 20;
        settings.drainSeconds = 1;
        settings.expectedBackSeconds = 1;
        settings.lanDiscovery = announceOnLan;
        if ( announceOnLan )
        {
            // the announcement of a hub as the cluster makes it: its type, the key fingerprint, the pairing port
            settings.lanDiscoveryAdvertiser.serviceType = CUpdateServiceSettings::DefaultHubDiscoveryServiceType;
            settings.pairingPort = FindHubPort();
            settings.bindAddress.Clear();       // the announcement names the address of the machine on the network, not the loopback
        }
        settings.staticPrivateKeyHex = HubStaticKeyHex;
        settings.issuerSeedHex = HubIssuerSeedHex;
        if ( announceOnLan )
        {
            // a hub that others on the network can hear has a key of its own: another run of the suite on the same network
            // (or another machine's) may announce at the same time, and a finder takes the service id for the service
            const CORE::CString seedText = CORE::CString( HubStaticKeyHex ) + CORE::ToString( (UInt64) NowUtcMs() ) + CORE::ToString( (UInt64) (size_t) this ) + name;      // the time, and the address of the object: another per run
            UInt8 digest[ 32 ];
            DRN::CDRNCrypto::Sha256( seedText.C_String(), seedText.ByteSize() > 0 ? seedText.ByteSize() - 1 : 0, digest );
            settings.staticPrivateKeyHex = CORE::ConvertBytesToLowerHexString( digest, 32 );
        }
        host = GUCEF_NEW DRNUTILS::CRemoteServiceHost( pulse, settings );
        host->SetStateDirectory( stateDir.GetPath() );
        if ( serveFleet )
        {
            fleet = GUCEF_NEW CFleetHubServiceHost( *host, coordinator, coordinatorLock );
            CFleetHubServiceHost::SDispatcherTimes times;
            times.busyRetryMs = 100;
            times.bindWaitMs = 1000;
            times.parkTimeoutMs = 3000;
            times.callTimeoutMs = 5000;
            fleet->SetDispatcherTimes( times );
            fleet->SetPollIntervalSecs( 0 );
            CORE::CString error;
            fleet->Attach( error );
        }
    }

    ~CHubWorld()
    {
        if ( GUCEF_NULL != host )
            host->Stop();
        PumpFor( 50 );
        GUCEF_DELETE fleet;
        GUCEF_DELETE host;
    }

    bool Start( void )
    {
        CORE::CString error;
        if ( !host->Start( error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the hub does not start: " << error );
            return false;
        }
        return true;
    }

    void Stop( void )
    {
        host->Stop();
        PumpFor( 50 );
    }

    /** A pairing window for nodes; the code */
    CORE::CString OpenWindow( void )
    {
        CORE::CString windowId;
        CORE::CString code;
        UInt64 expires = 0;
        CORE::CString error;
        DRNUTILS::CPairingWindowRequest request;
        if ( GUCEF_NULL != fleet )
            request = fleet->MakePairingWindowRequest( 60 );
        else
        {
            request.deviceKind = CFleetHubServiceHost::NodeDeviceKind;
            request.roles.insert( CFleetHubLink::FleetNodeRole );
            request.hasRequireConfirmation = true;
            request.requireConfirmation = false;
        }
        if ( !host->OpenPairingWindow( request, DRNUTILS::CRemoteServiceHost::LocalAdmin, windowId, code, expires, error ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: no pairing window: " << error );
        return code;
    }

    CORE::CString PairingAddress( void ) const
    {
        return "127.0.0.1:" + CORE::ToString( host->GetPairingPort() );
    }

    void PumpOnce( void )
    {
        pulse->ForceDirectPulse();
        if ( GUCEF_NULL != fleet )
            fleet->Pump( NowUtcMs() );
    }

    void PumpFor( UInt32 milliseconds )
    {
        const UInt64 end = NowMonotonicMs() + milliseconds;
        do
        {
            PumpOnce();
            MT::PrecisionDelay( 1 );
        }
        while ( NowMonotonicMs() < end );
    }

    TFleetAddOrderResult AddOrder( const CFleetOrder& order )
    {
        MT::CScopeMutex lock( coordinatorLock );
        CORE::CString reason;
        TFleetAddOrderResult result = coordinator.AddOrder( order, NowUtcMs(), &reason );
        if ( FLEETADDORDER_ACCEPTED != result )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the order was refused: " << reason );
        return result;
    }

    TFleetOrderStatus OrderStatus( const CORE::CString& orderId )
    {
        MT::CScopeMutex lock( coordinatorLock );
        return GetFleetOrderStatus( coordinator, orderId );
    }

    TFleetNodeState NodeState( const CORE::CString& orderId, const CORE::CString& machineId )
    {
        MT::CScopeMutex lock( coordinatorLock );
        return GetFleetNodeState( coordinator, orderId, machineId );
    }

    bool NodeInfo( const CORE::CString& machineId, CFleetNodeInfo& info )
    {
        MT::CScopeMutex lock( coordinatorLock );
        return coordinator.GetNodeInfo( machineId, info );
    }
};

/*-------------------------------------------------------------------------*/

/** CFleetHubLink::Pair() as a job of a pool: the hub's pulse runs on the test thread and is pumped meanwhile */
struct SPairJob
{
    const CUpdateServiceSettings::SHub& settings;
    AUTH::ICredentialStore& store;
    CFleetHubLink::SPairRequest request;
    bool result;
    CORE::CString error;
    DRNUTILS::CDevicePairingClient::TPairingFailure failure;

    SPairJob( const CUpdateServiceSettings::SHub& s, AUTH::ICredentialStore& c, const CFleetHubLink::SPairRequest& r )
        : settings( s ), store( c ), request( r ), result( false ), error(), failure( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE ) {}
};

bool
RunPairJob( SPairJob* job )
{GUCEF_TRACE;

    DRNUTILS::CDeviceCredentials credentials;
    job->result = CFleetHubLink::Pair( job->settings, job->store, job->request, credentials, job->error, &job->failure );
    credentials.Wipe();
    return job->result;
}

/*-------------------------------------------------------------------------*/

/** A node: an install with one target of the fleet product, its coordinator, the fleet handler, a credential store and the link */
class CNodeWorld
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CReleaseSourceDir source;
    CInstallDir install;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    CUpdateTargetSettings target;
    CUpdateCoordinator coordinator;
    CUpdateCoordinatorFleetHandler handler;
    AUTH::CMemoryCredentialStore store;
    CUpdateServiceSettings::SHub hubSettings;
    CFleetHubLink* link;
    bool ok;

    CNodeWorld( const CORE::CString& name, TFleetForcePushPolicy forcePush = FLEETFORCEPUSH_ACCEPT )
        : pulse( CORE::CCoreGlobal::Instance()->GetPulseGenerator() ), source( "HubLinkSource" + name ), install( "HubLinkInstall" + name )
        , services(), probes(), target( MakeTarget( "lablink", FLEETTEST_PRODUCT, install, source ) )
        , coordinator( pulse, &services, &probes ), handler( coordinator ), store(), hubSettings(), link( GUCEF_NULL ), ok( false )
    {
        target.channel = FLEETTEST_CHANNEL;
        target.forcePush = forcePush;
        target.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        services.SetRunning( target.serviceName, true );
        CORE::CString error;
        ok = coordinator.SetTargets( TUpdateTargetSettingsVector( 1, target ), error );
        coordinator.Recover();
        handler.LoadOrders();
        handler.SetProgressIntervalMs( 0 );
        hubSettings.enabled = true;
        hubSettings.discovery = "explicit";
        hubSettings.name = HUBLINKTEST_NODE_NAME;
        hubSettings.reconnectBaseMs = 100;
        hubSettings.reconnectMaxMs = 1000;
        hubSettings.refusedRetryMs = 60000;
        hubSettings.unsupportedRetryMs = 60000;
        hubSettings.pollIntervalMs = 60000;
    }

    ~CNodeWorld()
    {
        DeleteLink();
    }

    bool Publish( UInt64 sequence, CORE::CString* digest = GUCEF_NULL )
    {
        return source.Publish( FLEETTEST_PRODUCT, FLEETTEST_CHANNEL, sequence, MakeReleaseFiles( sequence ), digest );
    }

    UInt64 Installed( void )
    {
        return coordinator.FindTarget( "lablink" )->GetStatus().installedSequence;
    }

    bool HasRelease( UInt64 sequence )
    {
        CORE::CString difference;
        if ( install.HasRelease( MakeReleaseFiles( sequence ), difference ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: " << difference );
        return false;
    }

    /** Installs what the source holds by the node's own coordinator, the hub plays no part */
    bool InstallLocally( CHubWorld& hub, UInt64 sequence )
    {
        if ( !coordinator.RequestUpdate( "lablink", CORE::CString::Empty, true ) )
            return false;
        const UInt64 end = NowMonotonicMs() + 60000;
        for ( ;; )
        {
            CCoordinatorIdle idle( coordinator );
            if ( idle.IsMet() && sequence == Installed() )
                return true;
            if ( NowMonotonicMs() > end )
                return false;
            PumpOnce( hub );
            MT::PrecisionDelay( 2 );
        }
    }

    bool Pair( CHubWorld& hub, CORE::CString* codeUsed = GUCEF_NULL )
    {
        // the session listener of the hub, as the settings of a node name it
        hubSettings.addresses.clear();
        hubSettings.addresses.push_back( "127.0.0.1:" + CORE::ToString( hub.settings.sessionPort ) );
        CFleetHubLink::SPairRequest request;
        request.code = hub.OpenWindow();
        request.hub = hub.PairingAddress();    // the pairing listener listens while a window is open
        if ( GUCEF_NULL != codeUsed )
            *codeUsed = request.code;
        CORE::CString error;
        if ( PairWith( hub, request, error ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the pairing failed: " << error );
        return false;
    }

    /** CFleetHubLink::Pair() on a thread of its own: the hub's pulse runs on this thread and is pumped meanwhile */
    bool PairWith( CHubWorld& hub, const CFleetHubLink::SPairRequest& request, CORE::CString& error,
                   DRNUTILS::CDevicePairingClient::TPairingFailure* failure = GUCEF_NULL )
    {
        SPairJob job( hubSettings, store, request );
        CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "prodman.test.blocking" );
        CORE::CASync async( pool );
        CORE::CFutureResult future = async.QueueCallback( &RunPairJob, &job );
        const UInt64 end = NowMonotonicMs() + 60000;
        while ( !future.IsReady() && NowMonotonicMs() < end )
        {
            hub.PumpOnce();
            MT::PrecisionDelay( 1 );
        }
        if ( !future.IsReady() )
        {
            future.RequestCancellation();
            error = "the pairing did not end";
            return false;
        }
        error = job.error;
        if ( GUCEF_NULL != failure )
            *failure = job.failure;
        return job.result;
    }

    CFleetHubLink& MakeLink( CHubWorld& hub )
    {
        DeleteLink();
        hubSettings.addresses.clear();
        hubSettings.addresses.push_back( "127.0.0.1:" + CORE::ToString( hub.settings.sessionPort ) );
        link = GUCEF_NEW CFleetHubLink( pulse, coordinator, handler );
        CORE::CString error;
        if ( !link->SetSettings( hubSettings, error ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the settings of the link are refused: " << error );
        link->SetCredentialStore( &store );
        link->SetAgentVersion( "HubLinkTest" );
        link->SetCredentialsCheckIntervalMs( 200 );
        link->GetNodeLink().SetRetryDelays( 50, 500 );
        link->GetNodeLink().SetBindTimeoutMs( 1500 );
        link->GetNodeLink().SetCallTimeoutMs( 5000 );
        return *link;
    }

    void DeleteLink( void )
    {
        if ( GUCEF_NULL != link )
        {
            link->Stop( 1000 );
            GUCEF_DELETE link;
            link = GUCEF_NULL;
        }
    }

    void PumpOnce( CHubWorld& hub )
    {
        hub.PumpOnce();
        const UInt64 nowUtc = NowUtcMs();
        coordinator.Update( nowUtc );
        handler.Update( nowUtc );
        if ( GUCEF_NULL != link )
            link->Update( NowMonotonicMs() );
    }

    void PumpFor( CHubWorld& hub, UInt32 milliseconds )
    {
        const UInt64 end = NowMonotonicMs() + milliseconds;
        do
        {
            PumpOnce( hub );
            MT::PrecisionDelay( 1 );
        }
        while ( NowMonotonicMs() < end );
    }

    bool PumpUntilState( CHubWorld& hub, CFleetHubLink::TLinkState state, UInt32 timeoutMs )
    {
        const UInt64 end = NowMonotonicMs() + timeoutMs;
        while ( GUCEF_NULL != link && state != link->GetState() )
        {
            if ( NowMonotonicMs() > end )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the link is " << CFleetHubLink::LinkStateToString( link->GetState() ) <<
                                 ", not " << CFleetHubLink::LinkStateToString( state ) << ": " << link->GetLastError() );
                return false;
            }
            PumpOnce( hub );
            MT::PrecisionDelay( 1 );
        }
        return GUCEF_NULL != link;
    }

    bool PumpUntilOrderClosed( CHubWorld& hub, const CORE::CString& orderId, UInt32 timeoutMs = 120000 )
    {
        const UInt64 end = NowMonotonicMs() + timeoutMs;
        while ( IsFleetOrderStatusOpen( hub.OrderStatus( orderId ) ) )
        {
            if ( NowMonotonicMs() > end )
                return false;
            PumpOnce( hub );
            MT::PrecisionDelay( 1 );
        }
        PumpFor( hub, 100 );
        return true;
    }

    /** The node as the hub knows it, at the sequence */
    bool PumpUntilHubKnows( CHubWorld& hub, UInt64 sequence, UInt32 timeoutMs = 15000 )
    {
        const UInt64 end = NowMonotonicMs() + timeoutMs;
        for ( ;; )
        {
            CFleetNodeInfo info;
            if ( GUCEF_NULL != link && hub.NodeInfo( link->GetDeviceId(), info ) && info.connected && 1 == info.targets.size() &&
                 sequence == info.targets[ 0 ].installedSequence )
                return true;
            if ( NowMonotonicMs() > end )
                return false;
            PumpOnce( hub );
            MT::PrecisionDelay( 1 );
        }
    }

};

/*-------------------------------------------------------------------------*/

CFleetOrder
MakeHubOrder( const CORE::CString& orderId, UInt64 sequence, const CORE::CString& digest )
{
    CFleetOrder order = MakeFleetOrder( orderId, sequence, NowUtcMs() );
    order.manifestSha256 = digest;
    return order;
}

/*-------------------------------------------------------------------------*/

/** A read of a file through the VFS on a thread of a pool: the share answers over the link the test thread pumps */
struct SVfsReadJob
{
    CORE::CString path;
    CORE::CDynamicBuffer content;
    bool result;

    SVfsReadJob( void ) : path(), content(), result( false ) {}
};

bool
RunVfsReadJob( SVfsReadJob* job )
{
    job->result = VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( job->content, job->path, "rb" );
    return job->result;
}

/*-------------------------------------------------------------------------*/

/** The file through the VFS, read on the pool while the hub and the node are pumped; empty when it cannot be read */
CORE::CString
ReadThroughVfs( CNodeWorld& node, CHubWorld& hub, const CORE::CString& path )
{
    SVfsReadJob job;
    job.path = path;
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( "prodman.test.blocking" );
    CORE::CASync async( pool );
    CORE::CFutureResult future = async.QueueCallback( &RunVfsReadJob, &job );
    while ( !future.IsReady() )
    {
        node.PumpOnce( hub );
        MT::PrecisionDelay( 1 );
    }
    if ( !job.result || 0 == job.content.GetDataSize() )
        return CORE::CString::Empty;
    return CORE::CString( static_cast< const char* >( job.content.GetConstBufferPtr() ), job.content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

bool
WriteTextFile( const CORE::CString& path, const CORE::CString& text )
{
    CORE::CreateDirs( CORE::StripFilename( path ) );
    return CORE::WriteFileAtomically( path, text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
PumpUntilShareState( CNodeWorld& node, CHubWorld& hub, CFleetHubShareMounts& shares, bool online, UInt32 timeoutMs )
{
    const UInt64 end = NowMonotonicMs() + timeoutMs;
    CORE::CString reason;
    while ( shares.IsShareOnline( CUpdateRepositorySettings::DefaultHubShare, reason ) != online )
    {
        if ( NowMonotonicMs() > end )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the share is not " << ( online ? "online" : "offline" ) << ": " << reason );
            return false;
        }
        node.PumpOnce( hub );
        MT::PrecisionDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Whether the log file of the test application holds the text */
bool
LogHolds( const CORE::CString& text )
{
    CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
    CORE::CString path = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( path, "gucefPRODMAN_TestApp_Log.txt" );
    // the bytes and a byte search: the log is large, and a code is plain ASCII
    CORE::CDynamicBuffer bytes;
    if ( text.ByteSize() <= 1 || !CORE::FileExists( path ) || !bytes.LoadContentFromFile( path ) )
        return false;
    const char terminator = '\0';
    bytes.Append( &terminator, 1 );
    return GUCEF_NULL != strstr( (const char*) bytes.GetConstBufferPtr(), text.C_String() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformHubSettingsTests( void )
{
    GUCEF_TESTFW_TESTCASE( "FleetHubLink: the section Hub has usable defaults, keeps every value through save and load, and refuses values out of range" )
    try
    {
        CUpdateServiceSettings::SHub hub;
        CORE::CString reason;
        ASSERT_TRUE( hub.IsValid( reason ) );
        ASSERT_TRUE( !hub.enabled && hub.discovery == "mdns" && hub.service == "gucef.patch" && hub.session == "gucef-lab" && hub.credentials == "hub" );
        ASSERT_TRUE( hub.discoveryServiceType == "_gucef-patch._tcp" && 60000 == hub.pollIntervalMs && 3600000 == hub.refusedRetryMs );

        CUpdateServiceSettings settings;
        settings.hub.enabled = true;
        settings.hub.discovery = "explicit";
        settings.hub.addresses.push_back( "hub.lab:47830" );
        settings.hub.key = HubStaticKeyHex;
        settings.hub.service = "gucef.lab.patch";
        settings.hub.credentials = "lab-hub";
        settings.hub.credentialDirectory = "/var/lib/gup/caf\xC3\xA9";
        settings.hub.name = HUBLINKTEST_NODE_NAME;
        settings.hub.pollIntervalMs = 5000;
        settings.hub.reconnectBaseMs = 250;
        settings.hub.reconnectMaxMs = 9000;
        settings.hub.refusedRetryMs = 120000;
        settings.hub.unsupportedRetryMs = 7200000;
        settings.hub.discoveryIntervalMs = 30000;
        settings.hub.plan.machinery = "latency";
        ASSERT_TRUE( settings.IsValid( reason ) );
        CORE::CDataNode config;
        ASSERT_TRUE( settings.SaveConfig( config ) );
        CUpdateServiceSettings loaded;
        ASSERT_TRUE( loaded.Load( config, reason ) );
        ASSERT_TRUE( loaded.hub.enabled && loaded.hub.discovery == "explicit" && loaded.hub.addresses == settings.hub.addresses );
        ASSERT_TRUE( loaded.hub.key == settings.hub.key && loaded.hub.service == "gucef.lab.patch" && loaded.hub.credentials == "lab-hub" );
        ASSERT_TRUE( loaded.hub.credentialDirectory == settings.hub.credentialDirectory && loaded.hub.name == HUBLINKTEST_NODE_NAME );
        ASSERT_TRUE( 5000 == loaded.hub.pollIntervalMs && 250 == loaded.hub.reconnectBaseMs && 9000 == loaded.hub.reconnectMaxMs );
        ASSERT_TRUE( 120000 == loaded.hub.refusedRetryMs && 7200000 == loaded.hub.unsupportedRetryMs && 30000 == loaded.hub.discoveryIntervalMs );
        ASSERT_TRUE( loaded.hub.plan.machinery == "latency" );

        // refusals, each on its own
        CUpdateServiceSettings::SHub bad = settings.hub;
        bad.service.Clear();
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings.hub;
        bad.plan.machinery = "warp";
        ASSERT_FALSE( bad.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "warp" ) >= 0 );
        bad = settings.hub;
        bad.credentials.Clear();
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings.hub;
        bad.reconnectMaxMs = 100;     // below the base
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings.hub;
        bad.pollIntervalMs = 10;
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings.hub;
        bad.refusedRetryMs = 0;
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings.hub;
        bad.discovery = "mdns";
        bad.discoveryServiceType.Clear();
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings.hub;
        bad.key = "caf\xC3\xA9";
        ASSERT_FALSE( bad.IsValid( reason ) );
        // the name counts characters: 64 two byte characters are fine, 65 are not
        bad = settings.hub;
        bad.name.Clear();
        for ( UInt32 i=0; i<64; ++i )
            bad.name += "\xC3\xA9";
        ASSERT_TRUE( bad.IsValid( reason ) );
        bad.name += "\xC3\xA9";
        ASSERT_FALSE( bad.IsValid( reason ) );
        // an unknown value of the section is refused when the settings are read
        CORE::CDataNode* hubNode = config.FindChild( "Hub" );
        ASSERT_TRUE( GUCEF_NULL != hubNode );
        if ( GUCEF_NULL != hubNode )
        {
            hubNode->SetAttribute( "pairingCode", "K7QM-3XRD-9HTV-W2PA" );
            ASSERT_FALSE( loaded.Load( config, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "pairingCode" ) >= 0 );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformHubLinkTests( void )
{
    GUCEF_TESTFW_TESTCASE( "FleetHubLink: pairing keeps the credentials of the device in the store and never logs the code; a wrong code and a hub of another key keep nothing" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        CHubWorld hub( "Pair" );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Pair" );
        CORE::CString code;
        ASSERT_TRUE( node.Pair( hub, &code ) );
        DRNUTILS::CDeviceCredentials credentials;
        CORE::CString error;
        ASSERT_TRUE( CFleetHubLink::LoadCredentials( node.hubSettings, node.store, credentials, error ) );
        ASSERT_TRUE( credentials.serverStaticKeyHex.Equals( hub.host->GetStaticPublicKeyHex(), false ) );
        DRNUTILS::CDeviceRecord record;
        ASSERT_TRUE( hub.host->GetDeviceRegistry().Find( credentials.deviceId, record ) && record.IsActive() && record.HasRole( CFleetHubLink::FleetNodeRole ) );
        ASSERT_TRUE( record.kind == CFleetHubServiceHost::NodeDeviceKind );
        ASSERT_FALSE( code.IsNULLOrEmpty() );
        ASSERT_FALSE( LogHolds( code ) );
        CORE::CString normalised;
        ASSERT_TRUE( DRNUTILS::CDevicePairingCrypto::NormaliseCode( code, normalised ) );
        ASSERT_FALSE( LogHolds( normalised ) );

        // a wrong code: nothing is kept
        CNodeWorld other( "PairWrong" );
        CFleetHubLink::SPairRequest request;
        hub.OpenWindow();
        request.hub = hub.PairingAddress();
        request.code = "ZZZZ-ZZZZ-ZZZZ-ZZZZ";
        DRNUTILS::CDevicePairingClient::TPairingFailure failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
        ASSERT_FALSE( other.PairWith( hub, request, error, &failure ) );
        ASSERT_TRUE( DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE != failure );
        ASSERT_FALSE( CFleetHubLink::LoadCredentials( other.hubSettings, other.store, credentials, error ) );

        // the settings pin another key than the hub has: the pairing is not kept
        CNodeWorld pinned( "PairPinned" );
        pinned.hubSettings.key = "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff";
        ASSERT_FALSE( pinned.Pair( hub ) );
        ASSERT_FALSE( CFleetHubLink::LoadCredentials( pinned.hubSettings, pinned.store, credentials, error ) );
        credentials.Wipe();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetHubLink: a paired node links, announces its device id and targets, and a pushed order of v2 is prepared, applied and done; only the pinned hub may push" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        CHubWorld hub( "Push" );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Push" );
        ASSERT_TRUE( node.ok && node.Publish( 1 ) && node.InstallLocally( hub, 1 ) );
        ASSERT_TRUE( node.Pair( hub ) );
        CFleetHubLink& link = node.MakeLink( hub );
        CORE::CString error;
        ASSERT_TRUE( link.Start( error ) );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_LINKED, 15000 ) );
        ASSERT_TRUE( node.PumpUntilHubKnows( hub, 1 ) );
        CFleetNodeInfo info;
        ASSERT_TRUE( hub.NodeInfo( link.GetDeviceId(), info ) && info.name == HUBLINKTEST_NODE_NAME && info.approved );

        // the platform and the architecture of the process are announced
        ASSERT_TRUE( !info.os.IsNULLOrEmpty() && info.os == CORE::GetPlatformName() );
        ASSERT_TRUE( !info.arch.IsNULLOrEmpty() && info.arch == CORE::GetArchitectureName() );

        // the push path: the hub's dispatcher has the node's session with the Node service bound
        const UInt64 end = NowMonotonicMs() + 10000;
        while ( !hub.fleet->GetDispatcher()->HasPushPath( link.GetDeviceId() ) && NowMonotonicMs() < end )
            node.PumpOnce( hub );
        ASSERT_TRUE( hub.fleet->GetDispatcher()->HasPushPath( link.GetDeviceId() ) );

        CORE::CString digest;
        ASSERT_TRUE( node.Publish( 2, &digest ) );
        node.services.ClearCalls();
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == hub.AddOrder( MakeHubOrder( "hub-v2", 2, digest ) ) );
        ASSERT_TRUE( node.PumpUntilOrderClosed( hub, "hub-v2" ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == hub.OrderStatus( "hub-v2" ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == hub.NodeState( "hub-v2", link.GetDeviceId() ) );
        ASSERT_TRUE( 2 == node.Installed() && node.HasRelease( 2 ) );
        ASSERT_TRUE( "stop:svc-lablink,start:svc-lablink" == node.services.StopsAndStarts() );
        ASSERT_TRUE( link.GetNodeService().GetCallCount() >= 1 );      // pushed, not only pulled
        ASSERT_TRUE( 0 == link.GetNodeService().GetRefusedCallCount() );
        ASSERT_TRUE( node.PumpUntilHubKnows( hub, 2 ) );

        // the hub verifier: the pinned key only
        COMCORE::CRpcPrincipal pinnedHub( "drn", "drn-node:hub", true );
        pinnedHub.attributes.Set( "drn.publicKey", CORE::CVariant( hub.host->GetStaticPublicKeyHex().Uppercase() ) );
        ASSERT_TRUE( link.IsExpectedHub( pinnedHub ) );
        COMCORE::CRpcPrincipal otherHub( "drn", "drn-node:other", true );
        otherHub.attributes.Set( "drn.publicKey", CORE::CVariant( CORE::CString( "ffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffffff" ) ) );
        ASSERT_FALSE( link.IsExpectedHub( otherHub ) );
        COMCORE::CRpcPrincipal unauthenticated( "drn", "drn-node:hub", false );
        unauthenticated.attributes = pinnedHub.attributes;
        ASSERT_FALSE( link.IsExpectedHub( unauthenticated ) );

        CORE::CDataNode status;
        link.GetStatus( status );
        ASSERT_TRUE( status.GetAttributeValueOrChildValueByName( "state" ).AsString() == "linked" );
        ASSERT_TRUE( status.GetAttributeValueOrChildValueByName( "deviceId" ).AsString() == link.GetDeviceId() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "FleetHubLink: a hub that is away at the start is reached once it comes; after a restart of the hub the node announces again by itself" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        CHubWorld hub( "Away" );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Away" );
        ASSERT_TRUE( node.ok && node.Pair( hub ) );
        hub.Stop();

        // away: the link retries, the node keeps updating by itself
        CFleetHubLink& link = node.MakeLink( hub );
        CORE::CString error;
        ASSERT_TRUE( link.Start( error ) );
        node.PumpFor( hub, 1500 );
        ASSERT_TRUE( CFleetHubLink::LINKSTATE_RECONNECTING == link.GetState() || CFleetHubLink::LINKSTATE_CONNECTING == link.GetState() );
        ASSERT_TRUE( 1 == link.GetConnectionStartCount() );
        ASSERT_TRUE( node.Publish( 1 ) && node.InstallLocally( hub, 1 ) );

        // it comes: linked without anyone's help
        ASSERT_TRUE( hub.Start() );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_LINKED, 20000 ) );
        ASSERT_TRUE( node.PumpUntilHubKnows( hub, 1 ) );
        const UInt64 announced = link.GetNodeLink().GetAnnouncementsAccepted();
        ASSERT_TRUE( announced >= 1 );

        // a restart: the node announces again
        hub.Stop();
        {
            MT::CScopeMutex lock( hub.coordinatorLock );
            hub.coordinator.OnNodeDisconnected( link.GetDeviceId(), NowUtcMs() );
        }
        ASSERT_TRUE( hub.Start() );
        const UInt64 end = NowMonotonicMs() + 20000;
        while ( link.GetNodeLink().GetAnnouncementsAccepted() <= announced && NowMonotonicMs() < end )
        {
            node.PumpOnce( hub );
            MT::PrecisionDelay( 1 );
        }
        ASSERT_TRUE( link.GetNodeLink().GetAnnouncementsAccepted() > announced );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_LINKED, 20000 ) );
        ASSERT_TRUE( node.PumpUntilHubKnows( hub, 1 ) );
        ASSERT_TRUE( 1 == link.GetConnectionStartCount() );     // the connection reconnected by itself
        ASSERT_TRUE( 0 == link.GetRefusalCount() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "FleetHubLink: discovery on the local network: pair --hub discover finds the hub and pairs; a link without an address of the hub finds it by its key and service id and links; another key is not taken" )
    try
    {
        GUCEF_TESTFW_SKIP_IF( !CanBroadcastHere(), "There is no route for a broadcast on this host" );
        ASSERT_TRUE( EnsureCryptoCodecs() );
        CHubWorld hub( "Discover", true, true );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Discover" );
        ASSERT_TRUE( node.ok );
        node.hubSettings.discovery = "mdns";
        node.hubSettings.discoveryIntervalMs = 1000;

        // no address given: the node asks the local network for a hub, and pairs with the one that answers with the code
        CFleetHubLink::SPairRequest request;
        request.code = hub.OpenWindow();
        request.hub = "discover";
        CORE::CString error;
        DRNUTILS::CDevicePairingClient::TPairingFailure failure = DRNUTILS::CDevicePairingClient::PAIRINGFAILURE_NONE;
        ASSERT_TRUE( !request.code.IsNULLOrEmpty() );
        const bool paired = node.PairWith( hub, request, error, &failure );
        if ( !paired )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: pair --hub discover: " << error );
        ASSERT_TRUE( paired );
        DRNUTILS::CDeviceCredentials credentials;
        ASSERT_TRUE( CFleetHubLink::LoadCredentials( node.hubSettings, node.store, credentials, error ) );
        ASSERT_TRUE( credentials.serverStaticKeyHex == hub.host->GetStaticPublicKeyHex() );

        // a node that pins another key does not take the hub the network offers, and the hub registers nothing of it
        {
            CNodeWorld other( "DiscoverOther" );
            other.hubSettings.discovery = "mdns";
            other.hubSettings.key = "2b3c4d5e6f708192a3b4c5d6e7f8091a2b3c4d5e6f708192a3b4c5d6e7f8091a";
            CFleetHubLink::SPairRequest otherRequest;
            otherRequest.code = hub.OpenWindow();
            otherRequest.hub = "discover";
            const UInt32 devices = hub.host->GetDeviceRegistry().GetCount();
            ASSERT_TRUE( !other.PairWith( hub, otherRequest, error, &failure ) );
            hub.PumpFor( 100 );
            ASSERT_TRUE( devices == hub.host->GetDeviceRegistry().GetCount() );
        }

        // the endpoint the pairing gave leads nowhere (the hub moved), and the settings have no address: the link looks on the network
        credentials.sessionEndpoints.clear();
        credentials.sessionEndpoints.push_back( "tcp://127.0.0.1:1" );
        ASSERT_TRUE( credentials.SaveToStore( node.store, node.hubSettings.credentials, error ) );
        credentials.Wipe();
        node.hubSettings.addresses.clear();
        CFleetHubLink* discovering = GUCEF_NEW CFleetHubLink( node.pulse, node.coordinator, node.handler );
        ASSERT_TRUE( discovering->SetSettings( node.hubSettings, error ) );
        discovering->SetCredentialStore( &node.store );
        discovering->SetAgentVersion( "HubLinkTest" );
        ASSERT_TRUE( discovering->Start( error ) );
        const UInt64 end = NowMonotonicMs() + 30000;
        while ( CFleetHubLink::LINKSTATE_LINKED != discovering->GetState() && NowMonotonicMs() < end )
        {
            hub.PumpOnce();
            discovering->Update( NowMonotonicMs() );
            MT::PrecisionDelay( 1 );
        }
        const bool linked = CFleetHubLink::LINKSTATE_LINKED == discovering->GetState();
        if ( !linked )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "HubLinkTest: the link is " << CFleetHubLink::LinkStateToString( discovering->GetState() ) << ": " << discovering->GetLastError() );
        discovering->Stop( 1000 );
        GUCEF_DELETE discovering;
        ASSERT_TRUE( linked );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "FleetHubLink: a revoked device is refused, the link ends and does not try again in a loop; an unpaired node waits for a pairing and links once it is there" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        CHubWorld hub( "Revoke" );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Revoke" );
        ASSERT_TRUE( node.ok );

        // not paired: the link says so and keeps looking in the store
        CFleetHubLink& link = node.MakeLink( hub );
        CORE::CString error;
        ASSERT_TRUE( link.Start( error ) );
        node.PumpFor( hub, 300 );
        ASSERT_TRUE( CFleetHubLink::LINKSTATE_UNPAIRED == link.GetState() && !link.IsPaired() );
        ASSERT_TRUE( 0 == link.GetConnectionStartCount() );
        ASSERT_TRUE( node.Pair( hub ) );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_LINKED, 15000 ) );

        // revoked on the hub: the link is closed and the device refused
        ASSERT_TRUE( hub.host->RevokeDevice( link.GetDeviceId(), "test", "test", error ) );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_REFUSED, 15000 ) );
        ASSERT_TRUE( 1 == link.GetRefusalCount() );
        const UInt32 starts = link.GetConnectionStartCount();
        node.PumpFor( hub, 2500 );
        ASSERT_TRUE( CFleetHubLink::LINKSTATE_REFUSED == link.GetState() );
        ASSERT_TRUE( starts == link.GetConnectionStartCount() && 1 == link.GetRefusalCount() );
        ASSERT_TRUE( GUCEF_NULL == link.GetConnection() );
        ASSERT_TRUE( 0 == hub.host->GetSessionCache().GetCount() );
        ASSERT_TRUE( link.GetLastError().HasSubstr( "refused" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "FleetHubLink: a hub without fleet support is linked to but not used: unsupported, nothing announced, no retry storm" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        CHubWorld hub( "Old", false );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Old" );
        ASSERT_TRUE( node.ok && node.Pair( hub ) );
        CFleetHubLink& link = node.MakeLink( hub );
        CORE::CString error;
        ASSERT_TRUE( link.Start( error ) );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_UNSUPPORTED, 15000 ) );
        ASSERT_TRUE( link.GetNodeLink().IsHubWithoutFleetSupport() );
        node.PumpFor( hub, 2000 );
        ASSERT_TRUE( CFleetHubLink::LINKSTATE_UNSUPPORTED == link.GetState() );
        ASSERT_TRUE( 0 == link.GetNodeLink().GetAnnouncementsAccepted() );
        ASSERT_TRUE( 1 == link.GetConnectionStartCount() && 0 == link.GetRefusalCount() );
        ASSERT_TRUE( DRNUTILS::REMOTECONNECTION_CONNECTED == link.GetConnection()->GetState() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
PerformHubShareTests( void )
{
    GUCEF_TESTFW_TESTCASE( "FleetHubLink: the release share tells the digests of the names of the repository layout, makes file URIs, and its decision allows every read and counts it" )
    try
    {
        const CORE::CString digest = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
        CORE::CString found;
        CORE::CString blobPath;
        ASSERT_TRUE( PATCHER::CRepositoryLayout::GetBlobPath( digest, "identity", blobPath ) );
        ASSERT_TRUE( CReleaseShareProvider::DigestOfName( blobPath, found ) && found == digest );
        ASSERT_TRUE( PATCHER::CRepositoryLayout::GetBlobPath( digest, "zlib", blobPath ) );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( blobPath, found ) );          // the digest of the decoded content, not of the file
        CORE::CString manifestName;
        CORE::CString manifestPath;
        ASSERT_TRUE( PATCHER::CRepositoryLayout::GetManifestName( 7, digest, manifestName ) &&
                     PATCHER::CRepositoryLayout::GetManifestPath( "lab-tool", manifestName, manifestPath ) );
        found.Clear();
        ASSERT_TRUE( CReleaseShareProvider::DigestOfName( manifestPath, found ) && found == digest );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( manifestPath + ".sig", found ) );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( "lab-tool/manifests/7-" + digest.CutChars( 1, false ) + ".json", found ) );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( "lab-tool/channels/stable.json", found ) );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( "x/manifests/0-" + digest + ".json", found ) );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( CORE::CString::Empty, found ) );
        ASSERT_FALSE( CReleaseShareProvider::DigestOfName( "x/manifests/-.json", found ) );

        ASSERT_TRUE( CReleaseShareProvider::FileUriOf( "/srv/caf\xC3\xA9" ) == "file:///srv/caf\xC3\xA9" );
        ASSERT_TRUE( CReleaseShareProvider::FileUriOf( "C:\\repo\\x" ) == "file:///C:/repo/x" );

        CReleaseShareDecision decision;
        DRNUTILS::CDeviceRecord device;
        CORE::CString refusal;
        ASSERT_TRUE( 0 == decision.GetReadCount() );
        ASSERT_TRUE( decision.MayRead( device, "releases", "a", refusal ) && decision.MayRead( device, "releases", "b", refusal ) );
        ASSERT_TRUE( 2 == decision.GetReadCount() && refusal.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetHubLink: the shares of the hub are mounted over the session of the link (one session of the device at the hub), online with it, offline while the hub is away and back by themselves, and gone when stopped" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        VFSPLUGIN::DRNBRIDGE::CDrnBridgeGlobal::Instance();
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        TESTFW::CScopedTestDir repository( "HubLinkShareRepository" );
        const CORE::CString text = "pri\xC3\xA8re caf\xC3\xA9";
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( repository.GetPath(), "lab-tool/caf\xC3\xA9.txt" ), text ) );
        // a blob of the layout, named by the digest of its bytes: the share tells that digest without reading it
        UInt8 sha[ 32 ];
        DRN::CDRNCrypto::Sha256( text.C_String(), text.ByteSize() > 0 ? text.ByteSize() - 1 : 0, sha );
        CORE::CString blobPath;
        ASSERT_TRUE( PATCHER::CRepositoryLayout::GetBlobPath( CORE::ConvertBytesToLowerHexString( sha, 32 ), "identity", blobPath ) );
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( repository.GetPath(), blobPath ), text ) );

        CReleaseShareDecision decision;     // before the hub: the share of the host refers to it until the host goes
        CHubWorld hub( "Share" );
        VFS::CVFS& shareVfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( shareVfs.AddRoot( repository.GetPath(), "HubLinkShareMount0", false, false, "share-test-a" ) );
        CReleaseShareProvider* provider = GUCEF_NEW CReleaseShareProvider( "share-test-a" );
        DRN::CIDRNResourceProviderPtr providerPtr( provider );
        CORE::CString::StringSet roles;
        roles.insert( CFleetHubLink::FleetNodeRole );
        CORE::CString error;
        ASSERT_TRUE( hub.host->RegisterShare( CUpdateRepositorySettings::DefaultHubShare, providerPtr, roles, &decision, error ) );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "Share" );
        ASSERT_TRUE( node.ok && node.Pair( hub ) );

        // the shares follow the link from before its first connection
        CFleetHubLink& link = node.MakeLink( hub );
        CFleetHubShareMounts shares( link );
        CORE::CString::StringVector names;
        names.push_back( "a/b" );
        ASSERT_FALSE( shares.SetShares( names, error ) );
        names[ 0 ] = CUpdateRepositorySettings::DefaultHubShare;
        ASSERT_TRUE( shares.SetShares( names, error ) && shares.Start( error ) );
        ASSERT_FALSE( shares.SetShares( names, error ) );
        CORE::CString reason;
        ASSERT_FALSE( shares.IsShareOnline( CUpdateRepositorySettings::DefaultHubShare, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "no connection" ) >= 0 );
        ASSERT_FALSE( shares.IsShareOnline( "other", reason ) );
        ASSERT_TRUE( link.Start( error ) );
        ASSERT_TRUE( 1 == shares.GetBindCount() );
        ASSERT_TRUE( PumpUntilShareState( node, hub, shares, true, 20000 ) );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_LINKED, 20000 ) );
        ASSERT_TRUE( DRNUTILS::REMOTESHARE_ONLINE == shares.GetShareState( CUpdateRepositorySettings::DefaultHubShare ) );

        // read through the share: the bytes, of a name of more bytes than characters, and the digest told from a blob name
        const CORE::CString mount = CFleetHubShareMounts::GetMountPath( CUpdateRepositorySettings::DefaultHubShare );
        ASSERT_TRUE( mount == "hub-shares/releases" );
        ASSERT_TRUE( ReadThroughVfs( node, hub, mount + "/lab-tool/caf\xC3\xA9.txt" ) == text );
        ASSERT_TRUE( ReadThroughVfs( node, hub, mount + "/" + blobPath ) == text );
        ASSERT_TRUE( decision.GetReadCount() > 0 && provider->GetKnownDigestCount() > 0 );
        // one session of the device at the hub: the share rides on the link's
        ASSERT_TRUE( 1 == hub.host->GetSessionCache().GetCount() );
        // which carries the files of the share, so it runs on the machinery for them
        ASSERT_TRUE( GUCEF_NULL != link.GetConnection() && GUCEF_NULL != link.GetConnection()->GetDrnSession( 0 ) &&
                     MachineryOfSession( *link.GetConnection()->GetDrnSession( 0 ) ) == "throughput" );

        // the hub is away: offline with the reason, the link reconnects, the share is back by itself on the same connection
        hub.Stop();
        ASSERT_TRUE( PumpUntilShareState( node, hub, shares, false, 20000 ) );
        ASSERT_FALSE( shares.IsShareOnline( CUpdateRepositorySettings::DefaultHubShare, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "the link to the hub is" ) >= 0 );
        ASSERT_TRUE( hub.Start() );
        ASSERT_TRUE( PumpUntilShareState( node, hub, shares, true, 30000 ) );
        ASSERT_TRUE( ReadThroughVfs( node, hub, mount + "/lab-tool/caf\xC3\xA9.txt" ) == text );
        ASSERT_TRUE( 1 == shares.GetBindCount() && 1 == link.GetConnectionStartCount() );

        // the link ends its connection (stopped): the share goes with it, and comes with the next connection
        link.Stop( 1000 );
        ASSERT_TRUE( DRNUTILS::REMOTESHARE_IDLE == shares.GetShareState( CUpdateRepositorySettings::DefaultHubShare ) );
        ASSERT_FALSE( vfs.FileExists( mount + "/lab-tool/caf\xC3\xA9.txt" ) );
        ASSERT_TRUE( link.Start( error ) );
        ASSERT_TRUE( 2 == shares.GetBindCount() );
        ASSERT_TRUE( PumpUntilShareState( node, hub, shares, true, 30000 ) );

        // stopped: unmounted, and no longer following the link
        shares.Stop();
        ASSERT_FALSE( shares.IsShareOnline( CUpdateRepositorySettings::DefaultHubShare, reason ) );
        ASSERT_TRUE( DRNUTILS::REMOTESHARE_IDLE == shares.GetShareState( CUpdateRepositorySettings::DefaultHubShare ) );
        link.Stop( 1000 );
        ASSERT_TRUE( link.Start( error ) );
        ASSERT_TRUE( 2 == shares.GetBindCount() );
        node.DeleteLink();
        hub.host->UnregisterShare( CUpdateRepositorySettings::DefaultHubShare );
        shareVfs.UnmountArchiveByName( "HubLinkShareMount0" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetHubLink: a link that only carries the shares (a verb of the updater) connects, offers no node service, announces and reports nothing, and carries the share" )
    try
    {
        ASSERT_TRUE( EnsureCryptoCodecs() );
        VFSPLUGIN::DRNBRIDGE::CDrnBridgeGlobal::Instance();
        TESTFW::CScopedTestDir repository( "HubLinkShareOnlyRepository" );
        const CORE::CString text = "pri\xC3\xA8re caf\xC3\xA9";
        ASSERT_TRUE( WriteTextFile( CORE::CombinePath( repository.GetPath(), "lab-tool/caf\xC3\xA9.txt" ), text ) );

        CReleaseShareDecision decision;
        CHubWorld hub( "ShareOnly" );
        VFS::CVFS& shareVfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( shareVfs.AddRoot( repository.GetPath(), "HubLinkShareMount1", false, false, "share-test-b" ) );
        CReleaseShareProvider* provider = GUCEF_NEW CReleaseShareProvider( "share-test-b" );
        DRN::CIDRNResourceProviderPtr providerPtr( provider );
        CORE::CString::StringSet roles;
        roles.insert( CFleetHubLink::FleetNodeRole );
        CORE::CString error;
        ASSERT_TRUE( hub.host->RegisterShare( CUpdateRepositorySettings::DefaultHubShare, providerPtr, roles, &decision, error ) );
        ASSERT_TRUE( hub.Start() );
        CNodeWorld node( "ShareOnly" );
        ASSERT_TRUE( node.ok && node.Pair( hub ) );

        node.hubSettings.plan.machinery = "latency";
        CFleetHubLink& link = node.MakeLink( hub );
        link.SetShareOnly( true );
        ASSERT_TRUE( link.IsShareOnly() );
        CFleetHubShareMounts shares( link );
        CORE::CString::StringVector names;
        names.push_back( CUpdateRepositorySettings::DefaultHubShare );
        ASSERT_TRUE( shares.SetShares( names, error ) && shares.Start( error ) );
        ASSERT_TRUE( link.Start( error ) );
        ASSERT_TRUE( PumpUntilShareState( node, hub, shares, true, 20000 ) );
        ASSERT_TRUE( node.PumpUntilState( hub, CFleetHubLink::LINKSTATE_LINKED, 20000 ) );
        ASSERT_TRUE( GUCEF_NULL != link.GetConnection() && GUCEF_NULL != link.GetConnection()->GetDrnSession( 0 ) &&
                     MachineryOfSession( *link.GetConnection()->GetDrnSession( 0 ) ) == "latency" );
        node.PumpFor( hub, 500 );

        // the share is read over the link, and the hub knows nothing of a node: nothing announced, no push path, nothing reported
        const CORE::CString mount = CFleetHubShareMounts::GetMountPath( CUpdateRepositorySettings::DefaultHubShare );
        ASSERT_TRUE( ReadThroughVfs( node, hub, mount + "/lab-tool/caf\xC3\xA9.txt" ) == text );
        CFleetNodeInfo info;
        ASSERT_FALSE( hub.NodeInfo( link.GetDeviceId(), info ) );
        ASSERT_FALSE( hub.fleet->GetDispatcher()->HasPushPath( link.GetDeviceId() ) );
        ASSERT_TRUE( 0 == link.GetNodeLink().GetAnnouncementsAccepted() && 0 == link.GetNodeLink().GetPollsAnswered() );
        ASSERT_TRUE( 0 == link.GetNodeService().GetCallCount() );
        ASSERT_TRUE( 1 == hub.host->GetSessionCache().GetCount() );

        shares.Stop();
        node.DeleteLink();
        hub.host->UnregisterShare( CUpdateRepositorySettings::DefaultHubShare );
        shareVfs.UnmountArchiveByName( "HubLinkShareMount1" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFleetHubLinkTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING FleetHubLink TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "FleetHubLink" );
    if ( !PrepareCodecs() )
        return;
    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    const TThreadId previousDriver = pulse->GetPulseDriverThreadId();
    pulse->SetPulseDriverThreadId( MT::GetCurrentThreadID() );
    PerformHubSettingsTests();
    PerformHubLinkTests();
    PerformHubShareTests();
    pulse->SetPulseDriverThreadId( previousDriver );
}

/*-------------------------------------------------------------------------*/
