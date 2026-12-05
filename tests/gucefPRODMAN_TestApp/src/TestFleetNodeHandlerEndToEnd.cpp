/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_CORE_COBSERVER_H
#include "CObserver.h"
#define GUCEF_CORE_COBSERVER_H
#endif /* GUCEF_CORE_COBSERVER_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_COMCORE_CIRPCTRANSPORT_H
#include "gucefCOMCORE_CIRpcTransport.h"
#define GUCEF_COMCORE_CIRPCTRANSPORT_H
#endif /* GUCEF_COMCORE_CIRPCTRANSPORT_H ? */

#ifndef GUCEF_COMCORE_CRPCLOOPBACKTRANSPORT_H
#include "gucefCOMCORE_CRpcLoopbackTransport.h"
#define GUCEF_COMCORE_CRPCLOOPBACKTRANSPORT_H
#endif /* GUCEF_COMCORE_CRPCLOOPBACKTRANSPORT_H ? */

#ifndef GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H
#include "gucefCOMCORE_CRpcContractRegistry.h"
#define GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H
#endif /* GUCEF_COMCORE_CRPCCONTRACTREGISTRY_H ? */

#ifndef GUCEF_COMCORE_CRPCHOST_H
#include "gucefCOMCORE_CRpcHost.h"
#define GUCEF_COMCORE_CRPCHOST_H
#endif /* GUCEF_COMCORE_CRPCHOST_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PRODMAN_CFLEETCONTRACT_H
#include "gucefPRODMAN_CFleetContract.h"
#define GUCEF_PRODMAN_CFLEETCONTRACT_H
#endif /* GUCEF_PRODMAN_CFLEETCONTRACT_H ? */

#ifndef GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H
#include "gucefPRODMAN_CFleetDefaultAccessPolicy.h"
#define GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H
#endif /* GUCEF_PRODMAN_CFLEETDEFAULTACCESSPOLICY_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBSERVICE_H
#include "gucefPRODMAN_CFleetHubService.h"
#define GUCEF_PRODMAN_CFLEETHUBSERVICE_H
#endif /* GUCEF_PRODMAN_CFLEETHUBSERVICE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H
#include "gucefPRODMAN_CFleetHubDispatcher.h"
#define GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H
#endif /* GUCEF_PRODMAN_CFLEETHUBDISPATCHER_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODESERVICE_H
#include "gucefPRODMAN_CFleetNodeService.h"
#define GUCEF_PRODMAN_CFLEETNODESERVICE_H
#endif /* GUCEF_PRODMAN_CFLEETNODESERVICE_H ? */

#ifndef GUCEF_PRODMAN_CFLEETNODELINK_H
#include "gucefPRODMAN_CFleetNodeLink.h"
#define GUCEF_PRODMAN_CFLEETNODELINK_H
#endif /* GUCEF_PRODMAN_CFLEETNODELINK_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#include "gucefPRODMAN_CUpdateCoordinatorFleetHandler.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H ? */

#include "TestFleetHelpers.h"
#include "TestUpdateTargetFixture.h"
#include "TestFleetNodeHandlerEndToEnd.h"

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

using namespace GUCEF;
using namespace GUCEF::PRODMAN;
using namespace UpdateTest;

namespace {

/**
 *  A transport over another one that gives the principal of its peer as the test says: the hub side of a real session
 *  (drn) gives "drn:<machineId>" of the token the node connected with; the loopback transport gives every peer the
 *  same local principal. As in TestFleetRpc.cpp.
 */
class CPrincipalTransport : public COMCORE::CIRpcTransport
{
    public:

    static COMCORE::CIRpcTransportPtr Wrap( const COMCORE::CIRpcTransportPtr& inner, const COMCORE::CRpcPrincipal& principal )
    {
        CORE::CTSharedPtr< CPrincipalTransport, MT::CMutex > shared( GUCEF_NEW CPrincipalTransport( inner, principal ) );
        COMCORE::CIRpcTransportPtr result;
        result = shared;
        return result;
    }

    CPrincipalTransport( const COMCORE::CIRpcTransportPtr& inner, const COMCORE::CRpcPrincipal& principal )
        : COMCORE::CIRpcTransport(), m_inner( inner ), m_principal( principal ), m_notifierLock(), m_observer()
    {
        typedef CORE::CTEventHandlerFunctor< CPrincipalTransport > TEventCallback;
        COMCORE::CIRpcTransport* innerPtr = m_inner.GetPointerAlways();
        TEventCallback connected( this, &CPrincipalTransport::OnInnerConnected );
        TEventCallback disconnected( this, &CPrincipalTransport::OnInnerDisconnected );
        TEventCallback frame( this, &CPrincipalTransport::OnInnerFrame );
        TEventCallback writable( this, &CPrincipalTransport::OnInnerWritable );
        m_observer.SubscribeTo( innerPtr, ConnectedEvent, connected );
        m_observer.SubscribeTo( innerPtr, DisconnectedEvent, disconnected );
        m_observer.SubscribeTo( innerPtr, FrameReceivedEvent, frame );
        m_observer.SubscribeTo( innerPtr, WritableEvent, writable );
    }

    virtual ~CPrincipalTransport()
    {
        m_observer.UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetTransportType( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->GetTransportType(); }
    virtual bool Connect( const CORE::CUri& remote ) GUCEF_VIRTUAL_OVERRIDE { return m_inner->Connect( remote ); }
    virtual void Close( void ) GUCEF_VIRTUAL_OVERRIDE { m_inner->Close(); }
    virtual bool IsConnected( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->IsConnected(); }
    virtual bool SendFrame( const void* frame, UInt32 size, COMCORE::TRpcProtectionClass protection ) GUCEF_VIRTUAL_OVERRIDE { return m_inner->SendFrame( frame, size, protection ); }
    virtual const COMCORE::CRpcTransportProperties& GetProperties( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->GetProperties(); }
    virtual const COMCORE::CRpcPrincipal& GetPeerPrincipal( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_principal; }
    virtual CORE::PulseGeneratorPtr GetPulseGenerator( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->GetPulseGenerator(); }
    virtual CORE::CUri GetRemoteUri( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_inner->GetRemoteUri(); }
    virtual bool SetPulseGenerator( const CORE::PulseGeneratorPtr& pulseGenerator ) GUCEF_VIRTUAL_OVERRIDE { return m_inner->SetPulseGenerator( pulseGenerator ); }

    virtual void OnProtectionDowngradeRefused( COMCORE::TRpcProtectionClass required, COMCORE::TRpcProtectionClass arrivedWith ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_inner->OnProtectionDowngradeRefused( required, arrivedWith );
    }

    virtual MT::TLockStatus Lock( UInt32 lockWaitTimeoutInMs = GUCEF_MT_DEFAULT_LOCK_TIMEOUT_IN_MS ) const GUCEF_VIRTUAL_OVERRIDE { return m_notifierLock.Lock( lockWaitTimeoutInMs ); }
    virtual MT::TLockStatus Unlock( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_notifierLock.Unlock(); }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString classTypeName = "CPrincipalTransport";
        return classTypeName;
    }

    private:

    void OnInnerConnected( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* eventData ) { NotifyObservers( ConnectedEvent, eventData ); }
    void OnInnerDisconnected( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* eventData ) { NotifyObservers( DisconnectedEvent, eventData ); }
    void OnInnerWritable( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* eventData ) { NotifyObservers( WritableEvent, eventData ); }
    void OnInnerFrame( CORE::CNotifier*, const CORE::CEvent&, CORE::CICloneable* eventData ) { NotifyObservers( FrameReceivedEvent, eventData ); }

    COMCORE::CIRpcTransportPtr m_inner;
    COMCORE::CRpcPrincipal m_principal;
    mutable MT::CMutex m_notifierLock;
    CORE::CObserver m_observer;
};

/*-------------------------------------------------------------------------*/

/** A node: its install, an update coordinator with one target for the fleet product, the handler, the service and the link */
class CNode
{
    public:

    CORE::CString machineId;
    CORE::CString name;
    CInstallDir install;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    CUpdateTargetSettings settings;
    CUpdateCoordinator coordinator;
    CUpdateCoordinatorFleetHandler handler;
    CFleetNodeService service;
    CFleetNodeLink link;
    COMCORE::CRpcEndpointPtr endpoint;
    bool ok;
    bool announceKinds;                 /**< false: announces as a node of contract 1.0 does, no kinds of order */

    CNode( UInt32 index, const CReleaseSourceDir& source, TFleetForcePushPolicy forcePush, CORE::PulseGeneratorPtr pulse )
        : machineId( FleetMachineId( index ) ), name( FleetNodeName( index ) ), install( "EndToEnd" + CORE::ToString( index ) ), services(), probes()
        , settings( MakeTarget( "lablink", FLEETTEST_PRODUCT, install, source ) )
        , coordinator( pulse, &services, &probes ), handler( coordinator ), service( handler ), link( handler ), endpoint(), ok( false ), announceKinds( true )
    {
        settings.channel = FLEETTEST_CHANNEL;
        settings.forcePush = forcePush;
        settings.healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        services.SetRunning( settings.serviceName, true );
        CORE::CString error;
        ok = coordinator.SetTargets( TUpdateTargetSettingsVector( 1, settings ), error );
        coordinator.Recover();
        handler.LoadOrders();
        handler.SetProgressIntervalMs( 0 );
        handler.SetLink( &link );
        link.SetRetryDelays( 50, 500 );
        link.SetBindTimeoutMs( 1000 );
        link.SetCallTimeoutMs( 5000 );
        link.PollPendingOrders( 60000 );
    }

    ~CNode()
    {
        handler.SetLink( GUCEF_NULL );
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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetEndToEndTest: " << name << ": " << difference );
        return false;
    }

    void Pump( UInt64 nowMs )
    {
        coordinator.Update( nowMs );
        handler.Update( nowMs );
        link.Update( nowMs );
    }
};

/*-------------------------------------------------------------------------*/

/** A hub (coordinator, hub service, dispatcher) and its nodes in this process, over loopback transports on the global pulse */
class CFleetEndToEnd
{
    public:

    CORE::PulseGeneratorPtr pulse;
    TThreadId previousDriver;
    CReleaseSourceDir source;
    COMCORE::CRpcContractPtr contract;
    COMCORE::CRpcContractRegistry hubRegistry;
    COMCORE::CRpcContractRegistry nodeRegistry;
    CFleetCoordinator coordinator;
    MT::CMutex coordinatorLock;
    CFleetDefaultAccessPolicy policy;
    COMCORE::CRpcHost* host;
    CFleetHubService* hubService;
    CFleetHubDispatcher* dispatcher;
    GUCEF::vector< CNode* > nodes;

    explicit CFleetEndToEnd( const CORE::CString& name )
        : pulse(), previousDriver( 0 ), source( name ), contract(), hubRegistry(), nodeRegistry(), coordinator(), coordinatorLock(), policy()
        , host( GUCEF_NULL ), hubService( GUCEF_NULL ), dispatcher( GUCEF_NULL ), nodes()
    {
        pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
        previousDriver = pulse->GetPulseDriverThreadId();
        pulse->SetPulseDriverThreadId( MT::GetCurrentThreadID() );
        hubRegistry.SetCacheDirectory( CORE::CString::Empty );
        nodeRegistry.SetCacheDirectory( CORE::CString::Empty );

        CORE::CString error;
        contract = CFleetContract::BuildFleetContract( error );
        nodeRegistry.Register( contract, COMCORE::CRpcContractRegistry::CONTRACTSOURCE_FILE );
        hubRegistry.Register( contract, COMCORE::CRpcContractRegistry::CONTRACTSOURCE_FILE );

        COMCORE::CRpcHostSettings hostSettings;
        hostSettings.endpointSettings.nodeName = "hub";
        hostSettings.endpointSettings.contractRegistry = &hubRegistry;
        host = GUCEF_NEW COMCORE::CRpcHost( pulse, hostSettings );
        hubService = GUCEF_NEW CFleetHubService( coordinator, coordinatorLock, policy );
        hubService->SetPollIntervalSecs( 0 );
        hubService->RegisterWith( *host, contract );
        host->Start();
        dispatcher = GUCEF_NEW CFleetHubDispatcher( *host, coordinator, coordinatorLock, policy );
        dispatcher->SetBusyRetryMs( 100 );
        dispatcher->SetBindWaitMs( 300 );
        dispatcher->SetParkTimeoutMs( 3000 );
        dispatcher->SetCallTimeoutMs( 5000 );
    }

    ~CFleetEndToEnd()
    {
        for ( size_t i=0; i<nodes.size(); ++i )
            if ( !nodes[ i ]->endpoint.IsNULL() )
                nodes[ i ]->endpoint->Close( true );
        PumpFor( 100 );
        for ( size_t i=0; i<nodes.size(); ++i )
        {
            nodes[ i ]->link.SetEndpoint( COMCORE::CRpcEndpointPtr() );
            nodes[ i ]->endpoint.Unlink();
        }
        GUCEF_DELETE dispatcher;
        dispatcher = GUCEF_NULL;
        host->Stop();
        PumpFor( 50 );
        GUCEF_DELETE host;
        host = GUCEF_NULL;
        PumpFor( 10 );
        GUCEF_DELETE hubService;
        for ( size_t i=0; i<nodes.size(); ++i )
            GUCEF_DELETE nodes[ i ];
        nodes.clear();
        pulse->SetPulseDriverThreadId( previousDriver );
    }

    /** A node with v1 installed, before it connects */
    CNode* AddNode( UInt32 index, TFleetForcePushPolicy forcePush = FLEETFORCEPUSH_ACCEPT, bool announceKinds = true )
    {
        CNode* node = GUCEF_NEW CNode( index, source, forcePush, pulse );
        node->announceKinds = announceKinds;
        nodes.push_back( node );
        return node;
    }

    /** Installs what the source holds on every node, by the node's own coordinator */
    bool InstallEverywhere( UInt64 sequence )
    {
        for ( size_t i=0; i<nodes.size(); ++i )
            if ( !nodes[ i ]->ok || !nodes[ i ]->coordinator.RequestUpdate( "lablink", CORE::CString::Empty, true ) )
                return false;
        const UInt64 end = NowUtcMs() + 60000;
        for ( ;; )
        {
            bool all = true;
            for ( size_t i=0; i<nodes.size(); ++i )
            {
                CCoordinatorIdle idle( nodes[ i ]->coordinator );
                if ( !idle.IsMet() || sequence != nodes[ i ]->Installed() )
                    all = false;
            }
            if ( all )
                return true;
            if ( NowUtcMs() > end )
                return false;
            PumpOnce();
            MT::PrecisionDelay( 2 );
        }
    }

    bool Connect( CNode& node )
    {
        COMCORE::CIRpcTransportPtr nodeSide;
        COMCORE::CIRpcTransportPtr hubSide;
        if ( !COMCORE::CRpcLoopbackTransport::CreatePair( pulse, pulse, nodeSide, hubSide ) )
            return false;
        COMCORE::CRpcPrincipal principal( "drn", "drn:" + node.machineId, true );
        principal.roles.insert( "approved" );
        hubSide = CPrincipalTransport::Wrap( hubSide, principal );
        if ( !host->AcceptTransport( hubSide ) )
            return false;

        COMCORE::CRpcEndpointSettings settings;
        settings.nodeName = node.name;
        settings.contractRegistry = &nodeRegistry;
        node.endpoint = COMCORE::CRpcEndpoint::Create( pulse, settings );
        if ( !node.service.RegisterWith( *node.endpoint, contract ) )
            return false;
        CFleetNodeInfo info = MakeFleetNode( node.machineId, node.name, node.Installed(), node.settings.forcePush );
        info.orderKindMask = node.announceKinds ? GetAllFleetOrderKindsMask() : 0;
        node.coordinator.GetFleetTargets( info.targets );
        node.link.SetNodeInfo( info, "GUPPatchingService test" );
        node.link.SetEndpoint( node.endpoint );
        return node.endpoint->Start( nodeSide, true );
    }

    bool ConnectAll( void )
    {
        for ( size_t i=0; i<nodes.size(); ++i )
            if ( !Connect( *nodes[ i ] ) )
                return false;
        const UInt64 end = NowUtcMs() + 10000;
        for ( ;; )
        {
            bool all = true;
            for ( size_t i=0; i<nodes.size(); ++i )
                if ( CFleetNodeLink::STATE_LINKED != nodes[ i ]->link.GetState() || !dispatcher->HasPushPath( nodes[ i ]->machineId ) )
                    all = false;
            if ( all )
                return true;
            if ( NowUtcMs() > end )
                return false;
            PumpOnce();
            MT::PrecisionDelay( 1 );
        }
    }

    void PumpOnce( void )
    {
        pulse->ForceDirectPulse();
        const UInt64 now = NowUtcMs();
        if ( GUCEF_NULL != dispatcher )
            dispatcher->Pump( now );
        for ( size_t i=0; i<nodes.size(); ++i )
            nodes[ i ]->Pump( now );
    }

    void PumpFor( UInt32 milliseconds )
    {
        const UInt64 end = NowUtcMs() + milliseconds;
        do
        {
            PumpOnce();
            MT::PrecisionDelay( 1 );
        }
        while ( NowUtcMs() < end );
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

    bool PumpUntilOrderClosed( const CORE::CString& orderId, UInt32 timeoutMs = 120000 )
    {
        const UInt64 end = NowUtcMs() + timeoutMs;
        while ( IsFleetOrderStatusOpen( OrderStatus( orderId ) ) )
        {
            if ( NowUtcMs() > end )
                return false;
            PumpOnce();
            MT::PrecisionDelay( 1 );
        }
        PumpFor( 100 );
        return true;
    }

    TFleetAddOrderResult AddOrder( const CFleetOrder& order )
    {
        MT::CScopeMutex lock( coordinatorLock );
        CORE::CString reason;
        TFleetAddOrderResult result = coordinator.AddOrder( order, NowUtcMs(), &reason );
        if ( FLEETADDORDER_ACCEPTED != result )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetEndToEndTest: the order was refused: " << reason );
        return result;
    }

    CFleetOrder MakeOrder( const CORE::CString& orderId, UInt64 sequence, const CORE::CString& digest )
    {
        CFleetOrder order = MakeFleetOrder( orderId, sequence, NowUtcMs() );
        order.manifestSha256 = digest;
        order.strategy = FLEETORDERSTRATEGY_WAVES;
        order.canaryNames.push_back( FleetNodeName( 0 ) );
        order.waveSizeCount = 1;
        order.pauseBetweenWavesMs = 50;
        return order;
    }

    bool Publish( UInt64 sequence, CORE::CString* digest = GUCEF_NULL )
    {
        return source.Publish( FLEETTEST_PRODUCT, FLEETTEST_CHANNEL, sequence, MakeReleaseFiles( sequence ), digest );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformEndToEndTests( void )
{
    GUCEF_TESTFW_TESTCASE( "FleetEndToEnd: A force push of v2 prepares every node, applies a canary and then the waves, and every node is done with the new files" )
    try
    {
        CFleetEndToEnd f( "EndToEndWaves" );
        const UInt32 nodeCount = 4;
        for ( UInt32 i=0; i<nodeCount; ++i )
            f.AddNode( i );
        ASSERT_TRUE( f.Publish( 1 ) );
        ASSERT_TRUE( f.InstallEverywhere( 1 ) );
        ASSERT_TRUE( f.ConnectAll() );

        CORE::CString digest;
        ASSERT_TRUE( f.Publish( 2, &digest ) );
        for ( UInt32 i=0; i<nodeCount; ++i )
            f.nodes[ i ]->services.ClearCalls();
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( f.MakeOrder( "push-v2", 2, digest ) ) );
        ASSERT_TRUE( f.PumpUntilOrderClosed( "push-v2" ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == f.OrderStatus( "push-v2" ) );

        for ( UInt32 i=0; i<nodeCount; ++i )
        {
            CNode& node = *f.nodes[ i ];
            ASSERT_TRUE( FLEETNODESTATE_DONE == f.NodeState( "push-v2", node.machineId ) );
            ASSERT_TRUE( 2 == node.Installed() && node.HasRelease( 2 ) );
            ASSERT_TRUE( digest == node.install.LoadState().manifestSha256 );     // exactly the release the order named
            ASSERT_TRUE( "stop:svc-lablink,start:svc-lablink" == node.services.StopsAndStarts() );
            CUpdateOrderRecord record;
            ASSERT_TRUE( node.handler.GetOrder( "push-v2", record ) && FLEETNODESTATE_DONE == record.state && 2 == record.verifiedSequence );

            // the hub knows what the node runs now
            CFleetNodeInfo info;
            {
                MT::CScopeMutex lock( f.coordinatorLock );
                ASSERT_TRUE( f.coordinator.GetNodeInfo( node.machineId, info ) );
            }
            ASSERT_TRUE( 1 == info.targets.size() && 2 == info.targets[ 0 ].installedSequence );
        }

        // the canary switched before the others: its apply ended before the first apply of the next wave began
        CUpdateCoordinator::TJobEndVector canaryEnds;
        f.nodes[ 0 ]->coordinator.GetJobEndsSince( 0, canaryEnds );
        ASSERT_TRUE( !canaryEnds.empty() && CUpdateTarget::TARGETJOB_APPLY == canaryEnds.back().job && "push-v2" == canaryEnds.back().tag );
        {
            MT::CScopeMutex lock( f.coordinatorLock );
            ASSERT_TRUE( 0 == f.coordinator.GetIgnoredReportCount() );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetEndToEnd: A verify order finds the damaged files of the nodes, a repair order restores them with the target stopped and started around it; a node that does not know the kind is refused and untouched" )
    try
    {
        CFleetEndToEnd f( "EndToEndRepair" );
        CNode* intact = f.AddNode( 0 );
        CNode* damaged = f.AddNode( 1 );
        CNode* alsoDamaged = f.AddNode( 2 );
        CNode* old = f.AddNode( 3, FLEETFORCEPUSH_ACCEPT, false );
        ASSERT_TRUE( f.Publish( 1 ) );
        ASSERT_TRUE( f.InstallEverywhere( 1 ) );
        ASSERT_TRUE( f.ConnectAll() );
        const CORE::CString digest = intact->install.LoadState().manifestSha256;
        ASSERT_TRUE( !digest.IsNULLOrEmpty() && digest == damaged->install.LoadState().manifestSha256 );

        // two nodes and the old one lose a file's content
        ASSERT_TRUE( damaged->install.WriteFile( "current/data/config.txt", "damaged one" ) );
        ASSERT_TRUE( alsoDamaged->install.WriteFile( "current/bin/service", "damaged two" ) );
        ASSERT_TRUE( old->install.WriteFile( "current/data/config.txt", "damaged old" ) );
        for ( size_t i=0; i<f.nodes.size(); ++i )
            f.nodes[ i ]->services.ClearCalls();

        // the verify: the damaged nodes fail it, with the file named, and nothing is changed or stopped
        CFleetOrder verify = MakeFleetOrder( "verify-1", 1, NowUtcMs() );
        verify.kind = FLEETORDERKIND_VERIFY;
        verify.manifestSha256 = digest;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( verify ) );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == f.NodeState( "verify-1", old->machineId ) );
        ASSERT_TRUE( f.PumpUntilOrderClosed( "verify-1" ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == f.OrderStatus( "verify-1" ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == f.NodeState( "verify-1", intact->machineId ) );
        ASSERT_TRUE( FLEETNODESTATE_FAILED == f.NodeState( "verify-1", damaged->machineId ) && FLEETNODESTATE_FAILED == f.NodeState( "verify-1", alsoDamaged->machineId ) );
        {
            MT::CScopeMutex lock( f.coordinatorLock );
            CFleetOrderState state;
            ASSERT_TRUE( f.coordinator.GetOrderState( "verify-1", state ) );
            ASSERT_TRUE( state.FindNode( damaged->machineId )->detail.HasSubstr( "data/config.txt" ) >= 0 );
            ASSERT_TRUE( state.FindNode( alsoDamaged->machineId )->detail.HasSubstr( "bin/service" ) >= 0 );
            ASSERT_TRUE( state.FindNode( intact->machineId )->detail.HasSubstr( "intact" ) >= 0 );
            ASSERT_TRUE( state.FindNode( old->machineId )->detail.HasSubstr( "does not know the order kind verify" ) >= 0 );
        }
        CORE::CString content;
        ASSERT_TRUE( damaged->install.ReadFile( "current/data/config.txt", content ) && "damaged one" == content );
        for ( size_t i=0; i<f.nodes.size(); ++i )
            ASSERT_TRUE( f.nodes[ i ]->services.StopsAndStarts().IsNULLOrEmpty() );

        // the repair, in waves with a canary: the damaged nodes are restored, the intact one needs nothing and is not stopped
        CFleetOrder repair = MakeFleetOrder( "repair-1", 1, NowUtcMs() );
        repair.kind = FLEETORDERKIND_REPAIR;
        repair.manifestSha256 = digest;
        repair.strategy = FLEETORDERSTRATEGY_WAVES;
        repair.canaryNames.push_back( FleetNodeName( 1 ) );
        repair.waveSizeCount = 1;
        repair.pauseBetweenWavesMs = 20;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( repair ) );
        ASSERT_TRUE( f.PumpUntilOrderClosed( "repair-1" ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == f.OrderStatus( "repair-1" ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == f.NodeState( "repair-1", intact->machineId ) && FLEETNODESTATE_DONE == f.NodeState( "repair-1", damaged->machineId ) &&
                     FLEETNODESTATE_DONE == f.NodeState( "repair-1", alsoDamaged->machineId ) && FLEETNODESTATE_REFUSED == f.NodeState( "repair-1", old->machineId ) );
        ASSERT_TRUE( damaged->HasRelease( 1 ) && alsoDamaged->HasRelease( 1 ) && intact->HasRelease( 1 ) );
        ASSERT_TRUE( damaged->install.ReadFile( "current/data/config.txt", content ) && "configuration of release 1" == content );
        ASSERT_TRUE( "stop:svc-lablink,start:svc-lablink" == damaged->services.StopsAndStarts() && "stop:svc-lablink,start:svc-lablink" == alsoDamaged->services.StopsAndStarts() );
        ASSERT_TRUE( intact->services.StopsAndStarts().IsNULLOrEmpty() );
        {
            MT::CScopeMutex lock( f.coordinatorLock );
            CFleetOrderState state;
            ASSERT_TRUE( f.coordinator.GetOrderState( "repair-1", state ) );
            ASSERT_TRUE( state.FindNode( damaged->machineId )->detail.HasSubstr( "repaired 1 files: data/config.txt" ) >= 0 );
            ASSERT_TRUE( state.FindNode( intact->machineId )->detail.HasSubstr( "intact" ) >= 0 );
            ASSERT_TRUE( 0 == f.coordinator.GetIgnoredReportCount() );
        }

        // the node that does not know the kind was never told anything and is as it was; the verify finds the repaired nodes intact now
        ASSERT_TRUE( old->install.ReadFile( "current/data/config.txt", content ) && "damaged old" == content && old->services.StopsAndStarts().IsNULLOrEmpty() );
        TUpdateOrderRecordVector oldRecords;
        old->handler.GetOrders( oldRecords );
        ASSERT_TRUE( oldRecords.empty() );
        CFleetOrder again = MakeFleetOrder( "verify-2", 0, NowUtcMs() );
        again.kind = FLEETORDERKIND_VERIFY;
        again.manifestSha256.Clear();
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( again ) );
        ASSERT_TRUE( f.PumpUntilOrderClosed( "verify-2" ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == f.NodeState( "verify-2", damaged->machineId ) && FLEETNODESTATE_DONE == f.NodeState( "verify-2", alsoDamaged->machineId ) );

        // an order for another release than the nodes have skips them all, and ends at once
        CFleetOrder elsewhere = MakeFleetOrder( "verify-other", 9, NowUtcMs() );
        elsewhere.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( elsewhere ) );
        ASSERT_TRUE( FLEETORDERSTATUS_COMPLETED == f.OrderStatus( "verify-other" ) && FLEETNODESTATE_SKIPPED == f.NodeState( "verify-other", damaged->machineId ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetEndToEnd: A refusing node is left alone; an unhealthy canary rolls back and the order halts by its failure threshold" )
    try
    {
        CFleetEndToEnd f( "EndToEndHalt" );
        CNode* canary = f.AddNode( 0 );
        CNode* refusing = f.AddNode( 1, FLEETFORCEPUSH_REFUSE );
        CNode* waiting = f.AddNode( 2 );
        ASSERT_TRUE( f.Publish( 1 ) );
        ASSERT_TRUE( f.InstallEverywhere( 1 ) );
        ASSERT_TRUE( f.ConnectAll() );
        canary->probes.SetUnhealthy( "lablink", true );     // v2 will not be healthy on the canary

        CORE::CString digest;
        ASSERT_TRUE( f.Publish( 2, &digest ) );
        for ( size_t i=0; i<f.nodes.size(); ++i )
            f.nodes[ i ]->services.ClearCalls();
        CFleetOrder order = f.MakeOrder( "push-halt", 2, digest );
        order.abortFailureCount = 1;
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( order ) );
        ASSERT_TRUE( FLEETNODESTATE_REFUSED == f.NodeState( "push-halt", refusing->machineId ) );
        ASSERT_TRUE( f.PumpUntilOrderClosed( "push-halt" ) );
        ASSERT_TRUE( FLEETORDERSTATUS_HALTED_BY_THRESHOLD == f.OrderStatus( "push-halt" ) );

        // the canary applied, was not healthy, went back to v1 and recorded v2 bad
        ASSERT_TRUE( FLEETNODESTATE_ROLLED_BACK == f.NodeState( "push-halt", canary->machineId ) );
        ASSERT_TRUE( 1 == canary->Installed() && canary->HasRelease( 1 ) );
        ASSERT_TRUE( canary->install.LoadState().IsSequenceBad( 2 ) );
        ASSERT_TRUE( "stop:svc-lablink,start:svc-lablink,stop:svc-lablink,start:svc-lablink" == canary->services.StopsAndStarts() );

        // the refusing node was never told anything and did nothing
        ASSERT_TRUE( 1 == refusing->Installed() && refusing->HasRelease( 1 ) && refusing->services.StopsAndStarts().IsNULLOrEmpty() );
        TUpdateOrderRecordVector records;
        refusing->handler.GetOrders( records );
        ASSERT_TRUE( records.empty() );
        CORE::CString reason;
        ASSERT_TRUE( FLEETDECISION_REFUSED == refusing->handler.OnPrepare( CFleetCommand( FLEETCOMMAND_PREPARE, CORE::CString::Empty, "push-halt",
                                                                                          FLEETTEST_PRODUCT, FLEETTEST_CHANNEL, 2, digest ), reason ) );

        // the node of the next wave prepared, was aborted and never switched
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == f.NodeState( "push-halt", waiting->machineId ) );
        ASSERT_TRUE( 1 == waiting->Installed() && waiting->HasRelease( 1 ) && waiting->services.StopsAndStarts().IsNULLOrEmpty() );
        CUpdateOrderRecord record;
        ASSERT_TRUE( waiting->handler.GetOrder( "push-halt", record ) && FLEETNODESTATE_ABORTED == record.state );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetEndToEnd: An order whose digest is not the one of the published manifest fails on every node and nothing is applied" )
    try
    {
        CFleetEndToEnd f( "EndToEndDigest" );
        f.AddNode( 0 );
        f.AddNode( 1 );
        ASSERT_TRUE( f.Publish( 1 ) );
        ASSERT_TRUE( f.InstallEverywhere( 1 ) );
        ASSERT_TRUE( f.ConnectAll() );
        ASSERT_TRUE( f.Publish( 2 ) );
        for ( size_t i=0; i<f.nodes.size(); ++i )
            f.nodes[ i ]->services.ClearCalls();

        // a hub that names a manifest the nodes' sources do not hold: a trigger, never a payload
        ASSERT_TRUE( FLEETADDORDER_ACCEPTED == f.AddOrder( f.MakeOrder( "push-bad", 2, FLEETTEST_DIGEST ) ) );
        ASSERT_TRUE( f.PumpUntilOrderClosed( "push-bad" ) );
        ASSERT_FALSE( IsFleetOrderStatusOpen( f.OrderStatus( "push-bad" ) ) );
        for ( size_t i=0; i<f.nodes.size(); ++i )
        {
            CNode& node = *f.nodes[ i ];
            const TFleetNodeState state = f.NodeState( "push-bad", node.machineId );
            ASSERT_TRUE( FLEETNODESTATE_FAILED == state || FLEETNODESTATE_ABORTED == state );
            ASSERT_TRUE( 1 == node.Installed() && node.HasRelease( 1 ) && node.services.StopsAndStarts().IsNULLOrEmpty() );
        }
        ASSERT_TRUE( FLEETNODESTATE_FAILED == f.NodeState( "push-bad", f.nodes[ 0 ]->machineId ) );
        CUpdateOrderRecord record;
        ASSERT_TRUE( f.nodes[ 0 ]->handler.GetOrder( "push-bad", record ) && record.detail.HasSubstr( "not the one the order names" ) >= 0 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFleetNodeHandlerEndToEndTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Fleet End To End TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FleetEndToEnd" );

    if ( !PrepareCodecs() )
        return;
    PerformEndToEndTests();
}

/*-------------------------------------------------------------------------*/
