/*
 *  GUPPatchingService_TestApp: Application for testing GUPPatchingService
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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_WEB_CHTTPSERVER_H
#include "gucefWEB_CHTTPServer.h"
#define GUCEF_WEB_CHTTPSERVER_H
#endif /* GUCEF_WEB_CHTTPSERVER_H ? */

#ifndef GUCEF_WEB_CHTTPCLIENT_H
#include "gucefWEB_CHTTPClient.h"
#define GUCEF_WEB_CHTTPCLIENT_H
#endif /* GUCEF_WEB_CHTTPCLIENT_H ? */

#ifndef GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#include "gucefDRNUTILS_CRemoteServiceHost.h"
#define GUCEF_DRNUTILS_CREMOTESERVICEHOST_H
#endif /* GUCEF_DRNUTILS_CREMOTESERVICEHOST_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#include "gucefPRODMAN_CFleetHubServiceHost.h"
#define GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICEHOST_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBLINK_H
#include "gucefPRODMAN_CFleetHubLink.h"
#define GUCEF_PRODMAN_CFLEETHUBLINK_H
#endif /* GUCEF_PRODMAN_CFLEETHUBLINK_H ? */

#ifndef GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#include "gucefPRODMAN_CUpdateServiceSettings.h"
#define GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H
#endif /* GUCEF_PRODMAN_CUPDATESERVICESETTINGS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "TestGupFixture.h"
#include "TestServiceHub.h"

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GupTest;

namespace {

const char* Product = "gup-hub";
const char* RefusingProduct = "gup-ref";
const char* Channel = "stable";
/** "café-node": the name the node announces, what the canary of an order names */
const char* NodeName = "caf\xC3\xA9-node";
const char* HubStaticKeyHex = "2b3c4d5e6f708192a3b4c5d6e7f8091a2b3c4d5e6f708192a3b4c5d6e7f8091a";
const char* HubIssuerSeedHex = "99887766554433221100ffeeddccbbaa99887766554433221100ffeeddccbbaa";

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

UInt64
NowMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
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

/** A JSON string of the text (the paths of the tests hold no quotes or backslashes but may hold spaces and UTF-8) */
CORE::CString
JsonString( const CORE::CString& text )
{
    return "\"" + text.ReplaceSubstr( "\\", "\\\\" ).ReplaceSubstr( "\"", "\\\"" ) + "\"";
}

/*-------------------------------------------------------------------------*/

/** Ends a child that is still running when the test leaves its scope */
class CChildGuard
{
    public:
    explicit CChildGuard( CORE::CProcess& child ) : m_child( child ) {}
    ~CChildGuard() { if ( m_child.IsRunning() ) m_child.Terminate( false ); }
    private:
    CChildGuard( const CChildGuard& );
    CChildGuard& operator=( const CChildGuard& );
    CORE::CProcess& m_child;
};

/*-------------------------------------------------------------------------*/

/** A port of the loopback interface that was free a moment ago */
UInt16
FindFreeHttpPort( void )
{
    WEB::CHttpServerSettings settings;
    settings.bindAddress = "127.0.0.1";
    WEB::CHTTPServer server( CORE::CCoreGlobal::Instance()->GetPulseGenerator(), GUCEF_NULL, &settings );
    if ( !server.ListenOnPort( 0 ) )
        return 0;
    const UInt16 port = server.GetBoundPort();
    server.Close();
    return port;
}

/*-------------------------------------------------------------------------*/

/** The body of a GET of the URL; false without an answer */
bool
HttpGet( const CORE::CString& url, CORE::CString& body )
{
    WEB::CHTTPClient client;
    WEB::CHttpRequestData request;
    if ( !request.SetUrl( url ) )
        return false;
    request.requestType = "GET";
    WEB::CHttpClientRequestOptions options = client.GetDefaultOptions();
    options.connectTimeoutInMs = 2000;
    options.totalTimeoutInMs = 3000;
    WEB::CHttpResponseData response;
    if ( !client.Execute( request, options, response ) )
        return false;
    body.Set( (const char*) response.content.GetConstBufferPtr(), response.content.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

/** The status and detail of a check in the body of a health endpoint; false when it is not there */
bool
FindHealthCheck( const CORE::CString& body, const CORE::CString& name, CORE::CString& status, CORE::CString& detail )
{
    CORE::CDataNode root;
    if ( !ParseJsonOutput( body, root ) )
        return false;
    const CORE::CDataNode* checks = root.FindChild( "checks" );
    if ( GUCEF_NULL == checks )
        return false;
    for ( CORE::CDataNode::const_iterator i = checks->ConstBegin(); i != checks->ConstEnd(); ++i )
    {
        if ( (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString() == name )
        {
            status = (*i)->GetAttributeValueOrChildValueByName( "status" ).AsString();
            detail = (*i)->GetAttributeValueOrChildValueByName( "detail" ).AsString();
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/**
 *  The hub in this process: a remote service host on a loopback port with fixed keys (a restarted hub is the same hub
 *  to its nodes) and a state directory (its device registry), a fleet coordinator, and the fleet served on the host.
 *  Kill() ends all of it as an ended process would, keeping only what a hub persists (the registry, the coordinator's
 *  state); Revive() starts it again from that.
 */
class CHub : public CIToolWaitPump
{
    public:

    CORE::PulseGeneratorPtr pulse;
    DRNUTILS::CRemoteServiceHostSettings settings;
    CORE::CString stateDir;
    DRNUTILS::CRemoteServiceHost* host;
    PRODMAN::CFleetCoordinator* coordinator;
    MT::CMutex coordinatorLock;
    PRODMAN::CFleetHubServiceHost* fleet;
    CORE::CDataNode savedCoordinator;
    bool hasSaved;

    explicit CHub( const CORE::CString& stateDirectory )
        : CIToolWaitPump(), pulse( CORE::CCoreGlobal::Instance()->GetPulseGenerator() ), settings(), stateDir( stateDirectory )
        , host( GUCEF_NULL ), coordinator( GUCEF_NULL ), coordinatorLock(), fleet( GUCEF_NULL ), savedCoordinator(), hasSaved( false )
    {
        settings.serviceName = PRODMAN::CUpdateServiceSettings::DefaultHubService;
        settings.drnSessionName = PRODMAN::CUpdateServiceSettings::DefaultHubSession;
        settings.sessionPort = FindHubPort();
        settings.bindAddress = "127.0.0.1";
        settings.linkTimeoutMs = 1500;
        settings.echoIntervalMs = 250;
        settings.tickIntervalMs = 20;
        settings.drainSeconds = 1;
        settings.expectedBackSeconds = 1;
        settings.lanDiscovery = false;
        settings.staticPrivateKeyHex = HubStaticKeyHex;
        settings.issuerSeedHex = HubIssuerSeedHex;
    }

    virtual ~CHub()
    {
        Kill();
    }

    UInt16 GetSessionPort( void ) const { return settings.sessionPort; }

    /**
     *  Starts the hub; tried again for a while when the port is not free yet (the node thread of the hub that went may
     *  still be letting go of its listener)
     */
    bool Start( void )
    {
        const UInt64 end = NowMs() + 15000;
        for ( ;; )
        {
            if ( StartOnce() )
                return true;
            if ( NowMs() > end )
                return false;
            Kill();
            PumpFor( 250 );
        }
    }

    bool StartOnce( void )
    {
        Kill();
        coordinator = GUCEF_NEW PRODMAN::CFleetCoordinator();
        coordinator->SetCommandRetryIntervalMs( 2000 );
        if ( hasSaved )
            coordinator->Deserialize( savedCoordinator, CORE::CDataNodeSerializableSettings() );
        host = GUCEF_NEW DRNUTILS::CRemoteServiceHost( pulse, settings );
        host->SetStateDirectory( stateDir );
        fleet = GUCEF_NEW PRODMAN::CFleetHubServiceHost( *host, *coordinator, coordinatorLock );
        PRODMAN::CFleetHubServiceHost::SDispatcherTimes times;
        times.busyRetryMs = 200;
        times.bindWaitMs = 2000;
        times.parkTimeoutMs = 3000;
        times.callTimeoutMs = 10000;
        fleet->SetDispatcherTimes( times );
        fleet->SetPollIntervalSecs( 0 );
        CORE::CString error;
        if ( !fleet->Attach( error ) || !host->Start( error ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: the hub does not start: " << error );
            return false;
        }
        return fleet->IsServing();
    }

    /** Everything goes; what a hub persists stays */
    void Kill( void )
    {
        if ( GUCEF_NULL != coordinator )
        {
            MT::CScopeMutex lock( coordinatorLock );
            savedCoordinator.Clear();
            hasSaved = coordinator->Serialize( savedCoordinator, CORE::CDataNodeSerializableSettings() );
        }
        if ( GUCEF_NULL != host )
            host->Stop();
        GUCEF_DELETE fleet;
        fleet = GUCEF_NULL;
        GUCEF_DELETE host;
        host = GUCEF_NULL;
        GUCEF_DELETE coordinator;
        coordinator = GUCEF_NULL;
        for ( UInt32 i=0; i<20; ++i )
        {
            pulse->ForceDirectPulse();
            MT::PrecisionDelay( 1 );
        }
    }

    virtual void Pump( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        pulse->ForceDirectPulse();
        if ( GUCEF_NULL != fleet )
            fleet->Pump( NowUtcMs() );
    }

    void PumpFor( UInt32 milliseconds )
    {
        const UInt64 end = NowMs() + milliseconds;
        do
        {
            Pump();
            MT::PrecisionDelay( 1 );
        }
        while ( NowMs() < end );
    }

    CORE::CString OpenWindow( void )
    {
        CORE::CString windowId;
        CORE::CString code;
        UInt64 expires = 0;
        CORE::CString error;
        if ( !host->OpenPairingWindow( fleet->MakePairingWindowRequest( 120 ), DRNUTILS::CRemoteServiceHost::LocalAdmin, windowId, code, expires, error ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: no pairing window: " << error );
        return code;
    }

    CORE::CString PairingAddress( void ) const
    {
        return "127.0.0.1:" + CORE::ToString( host->GetPairingPort() );
    }

    PRODMAN::TFleetAddOrderResult AddOrder( const PRODMAN::CFleetOrder& order )
    {
        MT::CScopeMutex lock( coordinatorLock );
        CORE::CString reason;
        PRODMAN::TFleetAddOrderResult result = coordinator->AddOrder( order, NowUtcMs(), &reason );
        if ( PRODMAN::FLEETADDORDER_ACCEPTED != result )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: the order was refused: " << reason );
        return result;
    }

    bool OrderState( const CORE::CString& orderId, PRODMAN::CFleetOrderState& state )
    {
        MT::CScopeMutex lock( coordinatorLock );
        return GUCEF_NULL != coordinator && coordinator->GetOrderState( orderId, state );
    }

    PRODMAN::TFleetNodeState NodeState( const CORE::CString& orderId, const CORE::CString& machineId )
    {
        PRODMAN::CFleetOrderState state;
        if ( !OrderState( orderId, state ) )
            return PRODMAN::FLEETNODESTATE_COUNT;
        const PRODMAN::CFleetNodeOrderState* node = state.FindNode( machineId );
        return GUCEF_NULL != node ? node->state : PRODMAN::FLEETNODESTATE_COUNT;
    }

    /** The installed sequence of the product the node announced; 0 when the hub does not know it connected */
    UInt64 AnnouncedSequence( const CORE::CString& machineId, const CORE::CString& product )
    {
        MT::CScopeMutex lock( coordinatorLock );
        PRODMAN::CFleetNodeInfo node;
        if ( GUCEF_NULL == coordinator || !coordinator->GetNodeInfo( machineId, node ) || !node.connected )
            return 0;
        const PRODMAN::CFleetNodeTarget* target = node.FindTarget( product );
        return GUCEF_NULL != target ? target->installedSequence : 0;
    }
};

/*-------------------------------------------------------------------------*/

/** Pumps the hub until the node announced the product at the sequence; false at the time out or when the child ended */
bool
PumpUntilAnnounced( CHub& hub, CORE::CProcess& child, const CORE::CString& machineId, const CORE::CString& product, UInt64 sequence, UInt32 timeoutMs )
{
    const UInt64 end = NowMs() + timeoutMs;
    while ( hub.AnnouncedSequence( machineId, product ) != sequence )
    {
        if ( NowMs() > end || !child.IsRunning() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: the node announced " << product << " at " << hub.AnnouncedSequence( machineId, product ) << ", not " << sequence );
            return false;
        }
        hub.Pump();
        MT::PrecisionDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Pumps the hub until the node is in the state in the order */
bool
PumpUntilNodeState( CHub& hub, CORE::CProcess& child, const CORE::CString& orderId, const CORE::CString& machineId, PRODMAN::TFleetNodeState state, UInt32 timeoutMs )
{
    const UInt64 end = NowMs() + timeoutMs;
    while ( hub.NodeState( orderId, machineId ) != state )
    {
        if ( NowMs() > end || !child.IsRunning() )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: the node is " << PRODMAN::FleetNodeStateToString( hub.NodeState( orderId, machineId ) ) <<
                             " in " << orderId << ", not " << PRODMAN::FleetNodeStateToString( state ) );
            return false;
        }
        hub.Pump();
        MT::PrecisionDelay( 1 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Pumps the hub until the order is no longer open; its status */
PRODMAN::TFleetOrderStatus
PumpUntilOrderClosed( CHub& hub, CORE::CProcess& child, const CORE::CString& orderId, UInt32 timeoutMs )
{
    const UInt64 end = NowMs() + timeoutMs;
    PRODMAN::CFleetOrderState state;
    for ( ;; )
    {
        if ( hub.OrderState( orderId, state ) && !PRODMAN::IsFleetOrderStatusOpen( state.status ) )
            return state.status;
        if ( NowMs() > end || !child.IsRunning() )
            return PRODMAN::FLEETORDERSTATUS_ACTIVE;
        hub.Pump();
        MT::PrecisionDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Pumps the hub until the check of the health endpoint has the status and its detail holds the text */
bool
PumpUntilHealth( CHub* hub, const CORE::CString& url, const CORE::CString& check, const CORE::CString& status, const CORE::CString& detailText, UInt32 timeoutMs )
{
    const UInt64 end = NowMs() + timeoutMs;
    UInt64 nextGetMs = 0;
    CORE::CString lastStatus;
    CORE::CString lastDetail;
    for ( ;; )
    {
        if ( NowMs() >= nextGetMs )
        {
            CORE::CString body;
            if ( HttpGet( url, body ) && FindHealthCheck( body, check, lastStatus, lastDetail ) &&
                 lastStatus == status && lastDetail.HasSubstr( detailText ) >= 0 )
                return true;
            nextGetMs = NowMs() + 100;
        }
        if ( NowMs() > end )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: the check " << check << " is " << lastStatus << " (" << lastDetail << "), not " << status << " with \"" << detailText << "\"" );
            return false;
        }
        if ( GUCEF_NULL != hub )
            hub->Pump();
        MT::PrecisionDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Waits until the fake systemctl got exactly these stops and starts, pumping the hub */
bool
PumpUntilControlCalls( CHub& hub, CServiceWorld& world, const CORE::CString& expected, UInt32 timeoutMs )
{
    const UInt64 end = NowMs() + timeoutMs;
    while ( world.GetControlCalls() != expected )
    {
        if ( NowMs() > end )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: the calls of the fake systemctl are \"" << world.GetControlCalls() << "\", not \"" << expected << "\"" );
            return false;
        }
        hub.Pump();
        MT::PrecisionDelay( 2 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** An order of the release for the product: prepare and apply in waves, the canary first */
PRODMAN::CFleetOrder
MakeOrder( const CORE::CString& orderId, const CORE::CString& product, UInt64 sequence, const CORE::CString& digest )
{
    PRODMAN::CFleetOrder order;
    order.orderId = orderId;
    order.createdUtcMs = NowUtcMs();
    order.product = product;
    order.channel = Channel;
    order.sequence = sequence;
    order.manifestSha256 = digest;
    order.selector.namePatterns.push_back( "*" );
    order.mode = PRODMAN::FLEETORDERMODE_PREPARE_AND_APPLY;
    order.strategy = PRODMAN::FLEETORDERSTRATEGY_WAVES;
    order.canaryNames.push_back( NodeName );
    order.waveSizeCount = 1;
    order.pauseBetweenWavesMs = 50;
    return order;
}

/*-------------------------------------------------------------------------*/

/** The value of the option "logFile=" in the arguments of a run */
CORE::CString
LogFileOf( const CORE::CProcess::TStringVector& arguments )
{
    for ( size_t i=0; i<arguments.size(); ++i )
        if ( arguments[ i ].StartsWith( "logFile=" ) )
            return arguments[ i ].CutChars( 8, true );
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** The section Hub of the settings: explicit address of the hub, short times, the credential store of the world */
CORE::CString
HubSection( CServiceWorld& world, UInt16 hubPort )
{
    return "{ \"enabled\": true, \"discovery\": \"explicit\", \"addresses\": [ \"127.0.0.1:" + CORE::ToString( (UInt32) hubPort ) + "\" ]" +
           ", \"credentialDirectory\": " + JsonString( CORE::CombinePath( world.GetRoot(), "credenti" GUPTEST_CAFE "ls" ) ) +
           ", \"name\": " + JsonString( NodeName ) +
           ", \"reconnectBaseMs\": 100, \"reconnectMaxMs\": 1000, \"refusedRetryMs\": 600000, \"unsupportedRetryMs\": 600000, \"pollIntervalMs\": 2000 }";
}

/*-------------------------------------------------------------------------*/

/** Runs the verb pair against the hub with a code of a window it opens; the exit code, the output in 'run', the code used in 'code' */
Int32
RunPair( CServiceWorld& world, CHub& hub, SToolRun& run, CORE::CString& code, CORE::CString& logFile, const CORE::CString& codeOverride = CORE::CString::Empty )
{
    code = hub.OpenWindow();
    CORE::CProcess::TStringVector arguments = world.Arguments( "pair" );
    logFile = LogFileOf( arguments );
    arguments.push_back( "--hub" );
    arguments.push_back( hub.PairingAddress() );
    arguments.push_back( "--code" );
    arguments.push_back( codeOverride.IsNULLOrEmpty() ? code : codeOverride );
    arguments.push_back( "--name" );
    arguments.push_back( "caf\xC3\xA9 node" );
    if ( !RunTool( arguments, run, 120000, &hub ) )
        return -1000;
    return run.exitCode;
}

/*-------------------------------------------------------------------------*/

/** The device id the status verb reports for the hub section; empty when it reports none */
CORE::CString
PairedDeviceId( CServiceWorld& world )
{
    SToolRun run;
    CORE::CDataNode status;
    if ( 0 != world.Run( "status", CORE::CString::Empty, run ) || !ParseJsonOutput( run.output, status ) )
        return CORE::CString::Empty;
    const CORE::CDataNode* hub = status.FindChild( "hub" );
    if ( GUCEF_NULL == hub || !hub->GetAttributeValueOrChildValueByName( "paired" ).AsBool( false, true ) )
        return CORE::CString::Empty;
    return hub->GetAttributeValueOrChildValueByName( "deviceId" ).AsString();
}

/*-------------------------------------------------------------------------*/

/** Starts the resident tool, quiet (its log goes to its file) */
bool
LaunchResident( CServiceWorld& world, CORE::CProcess& child, CORE::CString& logFile )
{
    CORE::CProcess::TStringMap environment;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
    TESTFW::KeepChildExitCodeUnderSanitizers( environment );
    CORE::CProcess::TStringVector arguments = world.Arguments( "" );
    logFile = LogFileOf( arguments );
    arguments.push_back( "--console" );
    return child.Launch( FindTool(), arguments, CORE::CString(), environment );
}

/*-------------------------------------------------------------------------*/

/** SIGTERM and the exit code; -1000 when it did not end */
Int32
StopResident( CHub* hub, CORE::CProcess& child )
{
    if ( !CORE::RequestProcessGracefulStop( (CORE::TProcessId) child.GetProcessId() ) )
        return -1000;
    const UInt64 end = NowMs() + 60000;
    while ( child.IsRunning() && NowMs() < end )
    {
        if ( GUCEF_NULL != hub )
            hub->Pump();
        MT::PrecisionDelay( 2 );
    }
    Int32 exitCode = -1000;
    if ( !child.WaitForExit( 5000, exitCode ) )
        return -1000;
    return exitCode;
}

/*-------------------------------------------------------------------------*/

/** How many times the text is in the file; a byte search, the logs are large */
UInt32
CountInFile( const CORE::CString& path, const CORE::CString& text )
{
    const CORE::CString content = ReadTextFile( path );
    if ( 0 == content.ByteSize() || text.ByteSize() <= 1 )
        return 0;
    const UInt32 textBytes = text.ByteSize() - 1;
    UInt32 count = 0;
    const char* at = strstr( content.C_String(), text.C_String() );
    while ( GUCEF_NULL != at )
    {
        ++count;
        at = strstr( at + textBytes, text.C_String() );
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/**
 *  The file the resident service wrote its log to: it logs through a rolling file, which puts the index of the file in
 *  its name ("run 3 service.0.log" or the like for "run 3 service.log")
 */
CORE::CString
RolledLogFile( const CORE::CString& logFile )
{
    if ( CORE::FileExists( logFile ) )
        return logFile;
    const CORE::CString base = logFile.CutChars( 4, false );     // ".log", plain ASCII
    const char* forms[] = { ".0.log", ".0log", ".1.log", ".1log" };
    for ( UInt32 i=0; i<4; ++i )
        if ( CORE::FileExists( base + forms[ i ] ) )
            return base + forms[ i ];
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupHubTest: no log file for \"" << logFile << "\"" );
    return logFile;
}

/*-------------------------------------------------------------------------*/

/** Whether the file holds the text */
bool
FileHolds( const CORE::CString& path, const CORE::CString& text )
{
    return CountInFile( path, text ) > 0;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformServiceHubTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING GUPPatchingService hub TESTS" );
    GUCEF_TESTFW_SUITE_SCOPE( "ServiceHub" );

    #if ( GUCEF_PLATFORM != GUCEF_PLATFORM_MSWIN )

    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    const TThreadId previousDriver = pulse->GetPulseDriverThreadId();
    pulse->SetPulseDriverThreadId( MT::GetCurrentThreadID() );

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: paired with a hub, the resident service carries out a force push of v2 (prepare, stop, swap, start, done), refuses for a refusing target, refuses a wrong digest, converges after a restart of the hub, and is refused once revoked" )
    try
    {
        CServiceWorld world( "Hub" );
        CHub hub( CORE::CombinePath( world.GetRoot(), "hub st" GUPTEST_CAFE "te" ) );
        ASSERT_TRUE( world.IsReady() && hub.Start() );

        SConfigSpec spec;
        STargetSpec target;
        target.id = "svc";
        target.product = Product;
        target.serviceName = "gup-hub";
        target.policy = "manual";
        target.forcePush = "accept";
        spec.targets.push_back( target );
        STargetSpec refusing;
        refusing.id = "ref";
        refusing.product = RefusingProduct;
        refusing.serviceName = "gup-ref";
        refusing.policy = "manual";
        refusing.forcePush = "refuse";
        spec.targets.push_back( refusing );
        spec.refreshIntervalMs = 300;
        spec.healthHttp = true;
        spec.healthPort = FindFreeHttpPort();
        spec.hubSection = HubSection( world, hub.GetSessionPort() );
        ASSERT_TRUE( 0 != spec.healthPort );

        // v1 of both installed by the verb update, the hub plays no part in it
        SToolRun run;
        ASSERT_TRUE( world.AddService( "gup-hub", false ) && world.AddService( "gup-ref", false ) );
        ASSERT_TRUE( world.Publish( Product, 1 ) && world.Publish( RefusingProduct, 1 ) && world.WriteConfig( spec ) );
        ASSERT_TRUE( 0 == world.Run( "update", CORE::CString::Empty, run ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) && world.HasInstalledRelease( "ref", RefusingProduct, 1 ) );
        ASSERT_TRUE( PairedDeviceId( world ).IsNULLOrEmpty() );

        // a wrong code is refused: exit code 1, nothing kept
        CORE::CString code;
        CORE::CString pairLog;
        ASSERT_TRUE( 1 == RunPair( world, hub, run, code, pairLog, "ZZZZ-ZZZZ-ZZZZ-ZZZZ" ) );
        ASSERT_TRUE( run.Has( "pair: failed" ) );
        ASSERT_TRUE( PairedDeviceId( world ).IsNULLOrEmpty() );
        hub.host->ClosePairingWindow( "test" );

        // pair: exit code 0, the credentials kept, the code in neither the output nor the log of the run
        ASSERT_TRUE( 0 == RunPair( world, hub, run, code, pairLog ) );
        ASSERT_TRUE( run.Has( "pair: paired with the hub" ) );
        ASSERT_FALSE( code.IsNULLOrEmpty() );
        ASSERT_FALSE( run.Has( code ) );
        ASSERT_TRUE( CORE::FileExists( pairLog ) );
        ASSERT_FALSE( FileHolds( pairLog, code ) );
        const CORE::CString deviceId = PairedDeviceId( world );
        ASSERT_FALSE( deviceId.IsNULLOrEmpty() );
        DRNUTILS::CDeviceRecord record;
        ASSERT_TRUE( hub.host->GetDeviceRegistry().Find( deviceId, record ) && record.IsActive() && record.HasRole( PRODMAN::CFleetHubLink::FleetNodeRole ) );
        // a verb without its options is a usage error
        CORE::CProcess::TStringVector usage = world.Arguments( "pair" );
        ASSERT_TRUE( RunTool( usage, run ) && 2 == run.exitCode );

        // resident: it links and announces both targets at v1. The hub is down while the child is launched: a child
        // process inherits the open sockets of this process, and an inherited copy of the hub's listener would keep its
        // port taken when the hub restarts below
        world.ClearControlCalls();
        hub.Kill();
        CORE::CProcess child;
        CORE::CString residentLog;
        ASSERT_TRUE( LaunchResident( world, child, residentLog ) );
        CChildGuard guard( child );
        ASSERT_TRUE( hub.Start() );
        ASSERT_TRUE( PumpUntilAnnounced( hub, child, deviceId, Product, 1, 30000 ) );
        ASSERT_TRUE( 1 == hub.AnnouncedSequence( deviceId, RefusingProduct ) );
        const CORE::CString ready = "http://127.0.0.1:" + CORE::ToString( (UInt32) spec.healthPort ) + "/health/ready";
        ASSERT_TRUE( PumpUntilHealth( &hub, ready, "hub", "pass", deviceId, 15000 ) );

        // a force push of v2: waves with the node as the canary; prepared while it runs, then stopped, swapped, started
        CORE::CString digest2;
        ASSERT_TRUE( world.Publish( Product, 2, &digest2 ) );
        ASSERT_TRUE( PumpUntilHealth( &hub, ready, "target:svc", "pass", "updateAvailable", 15000 ) );
        ASSERT_TRUE( PRODMAN::FLEETADDORDER_ACCEPTED == hub.AddOrder( MakeOrder( "push-v2", Product, 2, digest2 ) ) );
        ASSERT_TRUE( PRODMAN::FLEETORDERSTATUS_COMPLETED == PumpUntilOrderClosed( hub, child, "push-v2", 90000 ) );
        ASSERT_TRUE( PRODMAN::FLEETNODESTATE_DONE == hub.NodeState( "push-v2", deviceId ) );
        ASSERT_TRUE( PumpUntilControlCalls( hub, world, "stop:gup-hub,start:gup-hub", 10000 ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 2 ) );
        ASSERT_TRUE( PumpUntilAnnounced( hub, child, deviceId, Product, 2, 15000 ) );

        // a target that refuses force push is left alone and reported REFUSED
        world.ClearControlCalls();
        CORE::CString digestRef;
        ASSERT_TRUE( world.Publish( RefusingProduct, 2, &digestRef ) );
        ASSERT_TRUE( PRODMAN::FLEETADDORDER_ACCEPTED == hub.AddOrder( MakeOrder( "push-ref", RefusingProduct, 2, digestRef ) ) );
        ASSERT_TRUE( PumpUntilNodeState( hub, child, "push-ref", deviceId, PRODMAN::FLEETNODESTATE_REFUSED, 30000 ) );
        hub.PumpFor( 1000 );
        ASSERT_TRUE( world.HasInstalledRelease( "ref", RefusingProduct, 1 ) );
        ASSERT_TRUE( world.GetControlCalls().IsNULLOrEmpty() );

        // an order whose digest is not the one of the published manifest: refused, nothing applied
        CORE::CString digest3;
        ASSERT_TRUE( world.Publish( Product, 3, &digest3 ) );
        ASSERT_TRUE( PumpUntilHealth( &hub, ready, "target:svc", "pass", "updateAvailable", 15000 ) );
        const CORE::CString wrongDigest = "00000000000000000000000000000000000000000000000000000000000000aa";
        ASSERT_TRUE( wrongDigest != digest3 );
        ASSERT_TRUE( PRODMAN::FLEETADDORDER_ACCEPTED == hub.AddOrder( MakeOrder( "push-bad", Product, 3, wrongDigest ) ) );
        ASSERT_TRUE( PumpUntilNodeState( hub, child, "push-bad", deviceId, PRODMAN::FLEETNODESTATE_FAILED, 60000 ) );
        hub.PumpFor( 1000 );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 2 ) );
        ASSERT_TRUE( world.GetControlCalls().IsNULLOrEmpty() );

        // the hub goes away in the middle of an order and comes back: the node reconnects, announces, pulls, and it converges
        CORE::CString digest4;
        ASSERT_TRUE( world.Publish( Product, 4, &digest4 ) );
        hub.PumpFor( 2500 );     // the refresh of the repository (every 300 ms) sees v4; the health of the target cannot tell v3 from v4
        ASSERT_TRUE( PRODMAN::FLEETADDORDER_ACCEPTED == hub.AddOrder( MakeOrder( "push-v4", Product, 4, digest4 ) ) );
        const UInt64 untilStarted = NowMs() + 15000;
        while ( PRODMAN::FLEETNODESTATE_PENDING == hub.NodeState( "push-v4", deviceId ) && NowMs() < untilStarted )
        {
            hub.Pump();
            MT::PrecisionDelay( 1 );
        }
        hub.Kill();
        ASSERT_TRUE( PumpUntilHealth( GUCEF_NULL, ready, "hub", "warn", "not reached", 15000 ) );
        ASSERT_TRUE( hub.Start() );
        ASSERT_TRUE( PRODMAN::FLEETORDERSTATUS_COMPLETED == PumpUntilOrderClosed( hub, child, "push-v4", 90000 ) );
        ASSERT_TRUE( PRODMAN::FLEETNODESTATE_DONE == hub.NodeState( "push-v4", deviceId ) );
        ASSERT_TRUE( PumpUntilControlCalls( hub, world, "stop:gup-hub,start:gup-hub", 10000 ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 4 ) );
        ASSERT_TRUE( PumpUntilAnnounced( hub, child, deviceId, Product, 4, 15000 ) );

        // revoked: the link ends, the device is refused, and the service keeps running and ready without a retry storm
        CORE::CString error;
        ASSERT_TRUE( hub.host->RevokeDevice( deviceId, "test", "test", error ) );
        ASSERT_TRUE( PumpUntilHealth( &hub, ready, "hub", "warn", "refused", 15000 ) );
        hub.PumpFor( 3000 );
        ASSERT_TRUE( PumpUntilHealth( &hub, ready, "hub", "warn", "refused", 2000 ) );
        ASSERT_TRUE( 0 == hub.host->GetSessionCache().GetCount() );
        ASSERT_TRUE( child.IsRunning() );

        ASSERT_TRUE( 0 == StopResident( &hub, child ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 4 ) );
        // one refusal, no attempts in a loop after it: the warning of a refusal (with its retry time) is logged once
        const CORE::CString residentLogFile = RolledLogFile( residentLog );
        ASSERT_TRUE( FileHolds( residentLogFile, "FleetHubLink: " ) );
        ASSERT_TRUE( 1 == CountInFile( residentLogFile, "seconds, the targets follow their own policies meanwhile" ) );
        ASSERT_TRUE( 1 == CountInFile( residentLogFile, "-> refused" ) );
        ASSERT_FALSE( FileHolds( residentLogFile, code ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: a hub that is away at the start does not stop the service: it updates by its policy, the link retries, and once the hub comes the node is linked and announces what it runs" )
    try
    {
        CServiceWorld world( "HubAway" );
        CHub hub( CORE::CombinePath( world.GetRoot(), "hub state" ) );
        ASSERT_TRUE( world.IsReady() && hub.Start() );
        SConfigSpec spec;
        STargetSpec target;
        target.id = "svc";
        target.product = Product;
        target.serviceName = "gup-hub";
        target.forcePush = "accept";
        target.updateOnStart = true;
        spec.targets.push_back( target );
        spec.refreshIntervalMs = 300;
        spec.healthHttp = true;
        spec.healthPort = FindFreeHttpPort();
        spec.hubSection = HubSection( world, hub.GetSessionPort() );
        ASSERT_TRUE( 0 != spec.healthPort );
        ASSERT_TRUE( world.AddService( "gup-hub", false ) && world.Publish( Product, 1 ) && world.WriteConfig( spec ) );

        SToolRun run;
        CORE::CString code;
        CORE::CString pairLog;
        ASSERT_TRUE( 0 == RunPair( world, hub, run, code, pairLog ) );
        const CORE::CString deviceId = PairedDeviceId( world );
        ASSERT_FALSE( deviceId.IsNULLOrEmpty() );
        hub.Kill();

        // the hub is away: the service starts, is ready, installs by its policy, and says the hub is not reached
        CORE::CProcess child;
        CORE::CString residentLog;
        ASSERT_TRUE( LaunchResident( world, child, residentLog ) );
        CChildGuard guard( child );
        const CORE::CString ready = "http://127.0.0.1:" + CORE::ToString( (UInt32) spec.healthPort ) + "/health/ready";
        ASSERT_TRUE( PumpUntilHealth( GUCEF_NULL, ready, "hub", "warn", "not reached", 30000 ) );
        ASSERT_TRUE( PumpUntilHealth( GUCEF_NULL, ready, "target:svc", "pass", "ready", 60000 ) );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) );
        ASSERT_TRUE( world.Publish( Product, 2 ) );
        const UInt64 end = NowMs() + 60000;
        while ( !world.HasInstalledRelease( "svc", Product, 2 ) && NowMs() < end && child.IsRunning() )
            MT::PrecisionDelay( 50 );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 2 ) );

        // the hub comes: linked by itself, and the hub learns the node runs v2
        ASSERT_TRUE( hub.Start() );
        ASSERT_TRUE( PumpUntilAnnounced( hub, child, deviceId, Product, 2, 30000 ) );
        ASSERT_TRUE( PumpUntilHealth( &hub, ready, "hub", "pass", deviceId, 15000 ) );
        ASSERT_TRUE( 0 == StopResident( &hub, child ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: with the section Hub enabled and no pairing the service runs, is ready and updates; the hub check warns that it is not paired" )
    try
    {
        CServiceWorld world( "HubUnpaired" );
        SConfigSpec spec;
        STargetSpec target;
        target.id = "svc";
        target.product = Product;
        target.serviceName = "gup-hub";
        target.updateOnStart = true;
        spec.targets.push_back( target );
        spec.healthHttp = true;
        spec.healthPort = FindFreeHttpPort();
        spec.hubSection = HubSection( world, TESTFW::FindFreeTcpPort( 0 ) );
        ASSERT_TRUE( 0 != spec.healthPort );
        ASSERT_TRUE( world.IsReady() && world.AddService( "gup-hub", false ) && world.Publish( Product, 1 ) && world.WriteConfig( spec ) );
        SToolRun run;
        ASSERT_TRUE( 0 == world.Run( "validate", CORE::CString::Empty, run ) && run.Has( "the hub link is enabled" ) );
        CORE::CDataNode status;
        ASSERT_TRUE( 0 == world.Run( "status", CORE::CString::Empty, run ) && ParseJsonOutput( run.output, status ) );
        const CORE::CDataNode* hubStatus = status.FindChild( "hub" );
        ASSERT_TRUE( GUCEF_NULL != hubStatus && hubStatus->GetAttributeValueOrChildValueByName( "state" ).AsString() == "unpaired" );

        CORE::CProcess child;
        CORE::CString residentLog;
        ASSERT_TRUE( LaunchResident( world, child, residentLog ) );
        CChildGuard guard( child );
        const CORE::CString ready = "http://127.0.0.1:" + CORE::ToString( (UInt32) spec.healthPort ) + "/health/ready";
        ASSERT_TRUE( PumpUntilHealth( GUCEF_NULL, ready, "hub", "warn", "not paired", 30000 ) );
        const UInt64 end = NowMs() + 60000;
        while ( !world.HasInstalledRelease( "svc", Product, 1 ) && NowMs() < end && child.IsRunning() )
            MT::PrecisionDelay( 50 );
        ASSERT_TRUE( world.HasInstalledRelease( "svc", Product, 1 ) );
        CORE::CString body;
        ASSERT_TRUE( HttpGet( ready, body ) && body.HasSubstr( "\"status\":\"warn\"" ) >= 0 );
        ASSERT_TRUE( 0 == StopResident( GUCEF_NULL, child ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    pulse->SetPulseDriverThreadId( previousDriver );

    #endif
}

/*-------------------------------------------------------------------------*/
