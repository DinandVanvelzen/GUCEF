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

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#include "gucefPATCHER_CTransferStage.h"
#define GUCEF_PATCHER_CTRANSFERSTAGE_H
#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */

#ifndef GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#include "gucefPRODMAN_CUpdateCoordinatorFleetHandler.h"
#define GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H
#endif /* GUCEF_PRODMAN_CUPDATECOORDINATORFLEETHANDLER_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#include "TestUpdateTargetFixture.h"
#include "TestFleetNodeHandler.h"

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

const char* Product = "gucef-lablink";
const char* RefusingProduct = "gucef-mcp-ci";
const char* Channel = "stable";

/*-------------------------------------------------------------------------*/

/** Sources of the targets as a script says they stand: there or not, and how often they went away */
class CScriptedSources : public CIUpdateSourceAvailability
{
    public:

    bool available;
    UInt64 losses;
    mutable UInt32 asks;

    CScriptedSources( void ) : CIUpdateSourceAvailability(), available( true ), losses( 0 ), asks( 0 ) {}

    virtual bool IsTargetSourceAvailable( const CORE::CString& targetId, CORE::CString& reason ) const GUCEF_VIRTUAL_OVERRIDE
    {
        ++asks;
        if ( !available )
            reason = "the scripted hub is away";
        return available;
    }

    virtual UInt64 GetTargetSourceLossCount( const CORE::CString& targetId ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return losses;
    }
};

/*-------------------------------------------------------------------------*/

/** A node: a coordinator with an accepting and a refusing target, and the handler over it; no link */
class CHandlerRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CReleaseSourceDir source;
    CReleaseSourceDir refusingSource;
    CInstallDir install;
    CInstallDir refusingInstall;
    CFakeServiceControl services;
    CScriptedProbeFactory probes;
    TUpdateTargetSettingsVector settings;
    CUpdateCoordinator* coordinator;
    CUpdateCoordinatorFleetHandler* handler;

    explicit CHandlerRig( const CORE::CString& name )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() ), source( name ), refusingSource( name + "Ci" ), install( name ), refusingInstall( name + "Ci" )
        , services(), probes(), settings(), coordinator( GUCEF_NULL ), handler( GUCEF_NULL )
    {
        settings.push_back( MakeTarget( "lablink", Product, install, source ) );
        settings.back().forcePush = FLEETFORCEPUSH_ACCEPT;
        settings.back().healthType = CUpdateTargetSettings::HEALTHTYPE_EXTERNAL;
        settings.push_back( MakeTarget( "mcp-ci", RefusingProduct, refusingInstall, refusingSource, CUpdateTargetSettings::TARGETKIND_STDIO_CLIENT ) );
        services.SetRunning( "svc-lablink", true );
    }

    ~CHandlerRig()
    {
        Destroy();
    }

    void Destroy( void )
    {
        GUCEF_DELETE handler;
        handler = GUCEF_NULL;
        GUCEF_DELETE coordinator;
        coordinator = GUCEF_NULL;
    }

    /** New objects over the same installs, as a start of the service: recover, then the orders */
    bool Make( void )
    {
        Destroy();
        coordinator = GUCEF_NEW CUpdateCoordinator( pulse, &services, &probes );
        CORE::CString error;
        if ( !coordinator->SetTargets( settings, error ) )
            return false;
        coordinator->Recover();
        handler = GUCEF_NEW CUpdateCoordinatorFleetHandler( *coordinator );
        handler->SetProgressIntervalMs( 0 );
        return handler->LoadOrders();
    }

    void PumpOnce( void )
    {
        pulse->ForceDirectPulse();
        const UInt64 now = NowUtcMs();
        coordinator->Update( now );
        handler->Update( now );
    }

    TFleetNodeState OrderState( const CORE::CString& orderId )
    {
        CUpdateOrderRecord record;
        if ( !handler->GetOrder( orderId, record ) )
            return FLEETNODESTATE_COUNT;
        return record.state;
    }

    bool WaitOrder( const CORE::CString& orderId, TFleetNodeState state, UInt32 timeoutMs = 60000 )
    {
        const UInt64 end = NowUtcMs() + timeoutMs;
        while ( OrderState( orderId ) != state )
        {
            if ( NowUtcMs() > end )
            {
                CUpdateOrderRecord record;
                handler->GetOrder( orderId, record );
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandlerTest: the order " << orderId << " is " << FleetNodeStateToString( record.state ) <<
                    " (" << record.detail << ") instead of " << FleetNodeStateToString( state ) );
                return false;
            }
            PumpOnce();
            MT::PrecisionDelay( 2 );
        }
        return true;
    }

    bool WaitIdle( UInt32 timeoutMs = 60000 )
    {
        CCoordinatorIdle idle( *coordinator );
        const UInt64 end = NowUtcMs() + timeoutMs;
        while ( !idle.IsMet() )
        {
            if ( NowUtcMs() > end )
                return false;
            PumpOnce();
            MT::PrecisionDelay( 2 );
        }
        PumpOnce();
        return true;
    }

    bool InstallRelease( UInt64 sequence )
    {
        if ( !source.Publish( Product, Channel, sequence, MakeReleaseFiles( sequence ) ) ||
             !refusingSource.Publish( RefusingProduct, Channel, sequence, MakeReleaseFiles( sequence ) ) )
            return false;
        if ( !coordinator->RequestUpdate( "lablink", CORE::CString::Empty, true ) || !coordinator->RequestUpdate( "mcp-ci", CORE::CString::Empty, true ) )
            return false;
        return WaitIdle() && sequence == Installed();
    }

    UInt64 Installed( void )
    {
        return coordinator->FindTarget( "lablink" )->GetStatus().installedSequence;
    }

    bool HasRelease( UInt64 sequence, UInt32 extraFiles = 0, UInt32 extraFileSize = 0 )
    {
        CORE::CString difference;
        if ( install.HasRelease( MakeReleaseFiles( sequence, extraFiles, extraFileSize ), difference ) )
            return true;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "FleetNodeHandlerTest: " << difference );
        return false;
    }

    static CFleetCommand Command( TFleetCommandType type, const CORE::CString& orderId, UInt64 sequence, const CORE::CString& digest,
                                  const CORE::CString& product = Product )
    {
        return CFleetCommand( type, CORE::CString::Empty, orderId, product, Channel, sequence, digest );
    }
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
PerformDecisionTests( void )
{
    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: Unknown targets and targets that refuse force push are refused; installed ones are done; busy ones wait" )
    try
    {
        CHandlerRig rig( "HandlerDecisions" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        CORE::CString reason;

        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-unknown", 2, "", "caf\xC3\xA9" ), reason ) );
        ASSERT_TRUE( reason.HasSubstr( "no target" ) >= 0 );
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-ci", 2, "", RefusingProduct ), reason ) );
        ASSERT_TRUE( reason.HasSubstr( "does not accept force push" ) >= 0 );
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-old", 1, "" ), reason ) );
        ASSERT_TRUE( FLEETNODESTATE_SKIPPED == rig.OrderState( "o-old" ) );

        // a job of the target runs: busy
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 2, MakeReleaseFiles( 2, 20, 2048 ) ) );
        CSlowReadHook hook( 20 );
        CUpdateTarget& target = *rig.coordinator->FindTarget( "lablink" );
        target.GetUpdater().SetReadHook( &hook );
        ASSERT_TRUE( rig.coordinator->RequestPrepare( "lablink" ) );
        rig.PumpOnce();
        ASSERT_TRUE( target.IsBusy() );
        ASSERT_TRUE( FLEETDECISION_BUSY == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-busy", 2, "" ), reason ) );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == rig.OrderState( "o-busy" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        target.GetUpdater().SetReadHook( GUCEF_NULL );

        // the targets announced: the refusing one says so
        TFleetNodeOrderStatusVector orders;
        TFleetNodeTargetVector targets;
        rig.handler->GetStatus( orders, targets );
        ASSERT_TRUE( 2 == targets.size() );
        for ( size_t i=0; i<targets.size(); ++i )
            ASSERT_TRUE( ( targets[ i ].product == Product ) == ( FLEETFORCEPUSH_ACCEPT == targets[ i ].forcePush ) );
        ASSERT_TRUE( 1 == orders.size() && "o-old" == orders[ 0 ].orderId && FLEETNODESTATE_SKIPPED == orders[ 0 ].state );

        // an apply of an order that was never prepared here
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-never", 2, "" ), reason ) );
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnAbort( "o-never", reason ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: An accepted order prepares, is verified against its digest, applies on command and is done" )
    try
    {
        CHandlerRig rig( "HandlerFlow" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        CORE::CString digest;
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 2, MakeReleaseFiles( 2 ), &digest ) );
        rig.services.ClearCalls();

        CORE::CString reason;
        const CFleetCommand prepare = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-2", 2, digest );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( prepare, reason ) );
        ASSERT_TRUE( FLEETNODESTATE_PREPARING == rig.OrderState( "o-2" ) );
        ASSERT_TRUE( FLEETDECISION_BUSY == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-2", 2, digest ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-2", FLEETNODESTATE_PREPARED ) );
        ASSERT_TRUE( 1 == rig.Installed() && rig.services.StopsAndStarts().IsNULLOrEmpty() );
        CUpdateOrderRecord record;
        ASSERT_TRUE( rig.handler->GetOrder( "o-2", record ) && 2 == record.verifiedSequence && digest == record.manifestSha256 );

        // asked again: the same answer, no new work
        const UInt64 serial = rig.coordinator->GetLastJobEndSerial();
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( prepare, reason ) );
        ASSERT_FALSE( rig.coordinator->HasPendingRequest( "lablink" ) );

        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-2", 2, digest ), reason ) );
        ASSERT_TRUE( FLEETNODESTATE_APPLYING == rig.OrderState( "o-2" ) );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-2", 2, digest ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-2", FLEETNODESTATE_DONE ) );
        ASSERT_TRUE( 2 == rig.Installed() && rig.HasRelease( 2 ) );
        ASSERT_TRUE( "stop:svc-lablink,start:svc-lablink" == rig.services.StopsAndStarts() );
        ASSERT_TRUE( rig.coordinator->GetLastJobEndSerial() == serial + 1 );      // one apply, nothing else
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-2", 2, digest ), reason ) );
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnPrepare( prepare, reason ) );
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnAbort( "o-2", reason ) );

        // the record is kept with the install
        ASSERT_TRUE( rig.install.FileExists( ".patch/" + CUpdateCoordinatorFleetHandler::OrdersFileName ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: An order whose target has no source waits for one instead of failing; a prepare that loses its source is made again once a source is back" )
    try
    {
        CHandlerRig rig( "HandlerSources" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        CORE::CString digest;
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 2, MakeReleaseFiles( 2 ), &digest ) );
        CScriptedSources sources;
        sources.available = false;
        rig.handler->SetSourceAvailability( &sources );

        // no source: accepted, held back, nothing queued
        CORE::CString reason;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-src", 2, digest ), reason ) );
        const UInt64 serial = rig.coordinator->GetLastJobEndSerial();
        for ( UInt32 i=0; i<50; ++i )
        {
            rig.PumpOnce();
            MT::PrecisionDelay( 2 );
        }
        CUpdateOrderRecord record;
        ASSERT_TRUE( rig.handler->GetOrder( "o-src", record ) && FLEETNODESTATE_PREPARING == record.state );
        ASSERT_TRUE( record.detail.HasSubstr( "waiting for a source: the scripted hub is away" ) >= 0 );
        ASSERT_FALSE( rig.coordinator->HasPendingRequest( "lablink" ) );
        ASSERT_TRUE( serial == rig.coordinator->GetLastJobEndSerial() && sources.asks > 0 );
        ASSERT_TRUE( FLEETDECISION_BUSY == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-src", 2, digest ), reason ) );

        // a source comes, and goes again while the prepare runs: its manifest is gone and the prepare fails, which does not end the order
        const CORE::CString manifest = rig.source.Dir().DiskPath( CORE::CString( PATCHER::CProductUpdater::ReleaseDocumentDir ) + "/" + PATCHER::CProductUpdater::ManifestFileName );
        ASSERT_TRUE( CORE::MoveFile( manifest, manifest + ".away", true ) );
        sources.available = true;
        const UInt64 end = NowUtcMs() + 10000;
        while ( !rig.coordinator->HasPendingRequest( "lablink" ) && !rig.coordinator->FindTarget( "lablink" )->IsBusy() && NowUtcMs() < end )
            rig.PumpOnce();
        sources.losses = 1;
        sources.available = false;
        const UInt64 ended = NowUtcMs() + 30000;
        while ( rig.coordinator->GetLastJobEndSerial() == serial && NowUtcMs() < ended )
        {
            rig.PumpOnce();
            MT::PrecisionDelay( 2 );
        }
        rig.PumpOnce();
        ASSERT_TRUE( rig.handler->GetOrder( "o-src", record ) && FLEETNODESTATE_PREPARING == record.state );
        ASSERT_TRUE( record.detail.HasSubstr( "a source went away during the prepare" ) >= 0 );

        // back: prepared, applied, done
        ASSERT_TRUE( CORE::MoveFile( manifest + ".away", manifest, true ) );
        sources.available = true;
        ASSERT_TRUE( rig.WaitOrder( "o-src", FLEETNODESTATE_PREPARED ) );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-src", 2, digest ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-src", FLEETNODESTATE_DONE ) );
        ASSERT_TRUE( 2 == rig.Installed() && rig.HasRelease( 2 ) );

        // a prepare that fails while the sources are there and none went away ends the order, as without the availability
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 3, MakeReleaseFiles( 3 ), &digest ) );
        ASSERT_TRUE( CORE::MoveFile( manifest, manifest + ".away", true ) );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-gone", 3, digest ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-gone", FLEETNODESTATE_FAILED ) );
        ASSERT_TRUE( CORE::MoveFile( manifest + ".away", manifest, true ) );
        ASSERT_TRUE( 2 == rig.Installed() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: A release that is not the one the order names fails the order and nothing is applied" )
    try
    {
        CHandlerRig rig( "HandlerVerify" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        CORE::CString digest;
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 2, MakeReleaseFiles( 2 ), &digest ) );
        rig.services.ClearCalls();
        CORE::CString reason;

        // a digest that is not the one of the manifest the sources verified
        CORE::CString wrong = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
        ASSERT_TRUE( wrong != digest );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-wrong", 2, wrong ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-wrong", FLEETNODESTATE_FAILED ) );
        CUpdateOrderRecord record;
        ASSERT_TRUE( rig.handler->GetOrder( "o-wrong", record ) && record.detail.HasSubstr( "not the one the order names" ) >= 0 );
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-wrong", 2, wrong ), reason ) );

        // a sequence the sources do not hold yet
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-future", 7, "" ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-future", FLEETNODESTATE_FAILED ) );
        ASSERT_TRUE( rig.handler->GetOrder( "o-future", record ) && record.detail.HasSubstr( "sequence 2" ) >= 0 );

        PumpCoordinatorFor( rig.pulse, *rig.coordinator, 100 );
        ASSERT_TRUE( 1 == rig.Installed() && rig.HasRelease( 1 ) && rig.services.StopsAndStarts().IsNULLOrEmpty() );

        // without a digest the sequence is enough
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-any", 2, "" ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-any", FLEETNODESTATE_PREPARED ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: An abort stops a prepare without partial files; an apply under way is not aborted" )
    try
    {
        CHandlerRig rig( "HandlerAbort" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 2, MakeReleaseFiles( 2, 40, 4096 ) ) );
        CSlowReadHook hook( 30 );
        CUpdateTarget& target = *rig.coordinator->FindTarget( "lablink" );
        target.GetUpdater().SetReadHook( &hook );
        CORE::CString reason;

        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-abort", 2, "" ), reason ) );
        const UInt64 end = NowUtcMs() + 30000;
        while ( hook.GetReads() < 3 && NowUtcMs() < end )
        {
            rig.PumpOnce();
            MT::PrecisionDelay( 2 );
        }
        ASSERT_TRUE( target.IsBusy() );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnAbort( "o-abort", reason ) );
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == rig.OrderState( "o-abort" ) );
        ASSERT_TRUE( rig.WaitIdle() );
        ASSERT_FALSE( rig.install.HasFileWithSuffix( ".patch", PATCHER::CTransferStage::PartSuffix ) );
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == rig.OrderState( "o-abort" ) && 1 == rig.Installed() );
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnAbort( "o-abort", reason ) );
        target.GetUpdater().SetReadHook( GUCEF_NULL );

        // an order that is prepared and waits for its apply is dropped by an abort; the next order takes its place
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-wait", 2, "" ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-wait", FLEETNODESTATE_PREPARED ) );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnAbort( "o-wait", reason ) );
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == rig.OrderState( "o-wait" ) );

        // an apply that runs (the stops and starts take a while) is not aborted
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-apply", 2, "" ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-apply", FLEETNODESTATE_PREPARED ) );
        rig.services.SetCallDelayMs( 300 );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-apply", 2, "" ), reason ) );
        rig.PumpOnce();
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnAbort( "o-apply", reason ) );
        ASSERT_TRUE( reason.HasSubstr( "not stopped" ) >= 0 );
        ASSERT_TRUE( rig.WaitOrder( "o-apply", FLEETNODESTATE_DONE ) );
        rig.services.SetCallDelayMs( 0 );
        ASSERT_TRUE( 2 == rig.Installed() && rig.HasRelease( 2, 40, 4096 ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: A verify and a repair stage nothing: they check what the order names against the install, apply on command, and end DONE or FAILED with the files named" )
    try
    {
        CHandlerRig rig( "HandlerScans" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        const CORE::CString digest = rig.install.LoadState().manifestSha256;
        ASSERT_TRUE( !digest.IsNULLOrEmpty() );
        CORE::CString reason;
        TFleetNodeOrderStatusVector orders;
        TFleetNodeTargetVector targets;

        // what the order names has to be what is installed; the reason says which part is not
        CFleetCommand wrongSequence = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-seq", 2, digest );
        wrongSequence.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnPrepare( wrongSequence, reason ) && reason.HasSubstr( "not the sequence 2" ) >= 0 );
        CFleetCommand wrongDigest = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-digest", 1, "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef" );
        wrongDigest.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnPrepare( wrongDigest, reason ) && reason.HasSubstr( "not the one the order names" ) >= 0 );
        CFleetCommand refusingTarget = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-ci", 0, "", RefusingProduct );
        refusingTarget.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnPrepare( refusingTarget, reason ) && reason.HasSubstr( "does not accept force push" ) >= 0 );
        CFleetCommand unknownKind = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-kind", 1, digest );
        unknownKind.kind = FLEETORDERKIND_COUNT;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnPrepare( unknownKind, reason ) && reason.HasSubstr( "does not know the kind" ) >= 0 );
        unknownKind.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnApply( unknownKind, reason ) && reason.HasSubstr( "does not know the kind" ) >= 0 );
        ASSERT_TRUE( FLEETNODESTATE_COUNT == rig.OrderState( "o-seq" ) && FLEETNODESTATE_COUNT == rig.OrderState( "o-digest" ) && FLEETNODESTATE_COUNT == rig.OrderState( "o-kind" ) );

        // a verify of the release that is installed: prepared at once, nothing is fetched
        CFleetCommand verifyPrepare = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-verify", 1, digest );
        verifyPrepare.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( verifyPrepare, reason ) );
        ASSERT_TRUE( FLEETNODESTATE_PREPARED == rig.OrderState( "o-verify" ) );
        CUpdateOrderRecord record;
        ASSERT_TRUE( rig.handler->GetOrder( "o-verify", record ) && FLEETORDERKIND_VERIFY == record.kind && 1 == record.verifiedSequence );
        ASSERT_TRUE( rig.coordinator->FindTarget( "lablink" )->GetStatus().preparedSequence == 0 && !rig.coordinator->HasPendingRequest( "lablink" ) );
        rig.handler->GetStatus( orders, targets );
        ASSERT_TRUE( 1 == orders.size() && FLEETNODESTATE_PREPARED == orders[ 0 ].state );

        // asked again: the same answer; an apply of another kind than the order is refused
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( verifyPrepare, reason ) );
        CFleetCommand otherKind = verifyPrepare;
        otherKind.type = FLEETCOMMAND_APPLY;
        otherKind.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnApply( otherKind, reason ) && reason.HasSubstr( "is a verify here" ) >= 0 );

        // the verify of an install that is intact: DONE, nothing stopped
        rig.services.ClearCalls();
        CFleetCommand verifyApply = verifyPrepare;
        verifyApply.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( verifyApply, reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-verify", FLEETNODESTATE_DONE ) );
        ASSERT_TRUE( rig.handler->GetOrder( "o-verify", record ) && record.detail.HasSubstr( "intact" ) >= 0 );
        ASSERT_TRUE( rig.services.StopsAndStarts().IsNULLOrEmpty() );
        ASSERT_TRUE( FLEETDECISION_ALREADY_DONE == rig.handler->OnApply( verifyApply, reason ) );

        // a file damaged: the verify fails the order and names the file, the install is as it was
        ASSERT_TRUE( rig.install.WriteFile( "current/data/config.txt", "damaged" ) );
        CFleetCommand secondVerify = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-verify-2", 0, "" );
        secondVerify.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( secondVerify, reason ) );       // sequence 0: any installed release
        secondVerify.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( secondVerify, reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-verify-2", FLEETNODESTATE_FAILED ) );
        ASSERT_TRUE( rig.handler->GetOrder( "o-verify-2", record ) && record.detail.HasSubstr( "damaged: 1 files differ from the release: data/config.txt" ) >= 0 );
        CORE::CString content;
        ASSERT_TRUE( rig.install.ReadFile( "current/data/config.txt", content ) && "damaged" == content );

        // the repair of it: the target stops around the repair, the file is the release's again, the order is DONE with what it restored
        rig.services.ClearCalls();
        CFleetCommand repair = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-repair", 1, digest );
        repair.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( repair, reason ) );
        repair.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( repair, reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-repair", FLEETNODESTATE_DONE ) );
        ASSERT_TRUE( rig.handler->GetOrder( "o-repair", record ) && record.detail.HasSubstr( "repaired 1 files: data/config.txt" ) >= 0 );
        ASSERT_TRUE( "stop:svc-lablink,start:svc-lablink" == rig.services.StopsAndStarts() );
        ASSERT_TRUE( rig.HasRelease( 1 ) && 1 == rig.Installed() );

        // the repair of a target without a source waits for one: BUSY until a source is back
        CScriptedSources sources;
        rig.handler->SetSourceAvailability( &sources );
        sources.available = false;
        CFleetCommand waiting = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-wait", 1, digest );
        waiting.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( waiting, reason ) );
        waiting.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_BUSY == rig.handler->OnApply( waiting, reason ) && reason.HasSubstr( "waiting for a source" ) >= 0 );
        ASSERT_TRUE( FLEETNODESTATE_PREPARED == rig.OrderState( "o-wait" ) );
        sources.available = true;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( waiting, reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-wait", FLEETNODESTATE_DONE ) );
        rig.handler->SetSourceAvailability( GUCEF_NULL );

        // an order that waits for its apply is superseded by a newer one, as for an update; an abort drops it
        CFleetCommand first = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-first", 1, digest );
        first.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( first, reason ) );
        CFleetCommand second = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-second", 1, digest );
        second.kind = FLEETORDERKIND_VERIFY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( second, reason ) );
        ASSERT_TRUE( FLEETNODESTATE_ABORTED == rig.OrderState( "o-first" ) && FLEETNODESTATE_PREPARED == rig.OrderState( "o-second" ) );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnAbort( "o-second", reason ) && FLEETNODESTATE_ABORTED == rig.OrderState( "o-second" ) );
        second.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_REFUSED == rig.handler->OnApply( second, reason ) );

        // the records survive a restart as they were; what was prepared is prepared, the kind is kept
        CFleetCommand kept = CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-kept", 1, digest );
        kept.kind = FLEETORDERKIND_REPAIR;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( kept, reason ) );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.handler->GetOrder( "o-kept", record ) && FLEETORDERKIND_REPAIR == record.kind && FLEETNODESTATE_PREPARED == record.state );
        ASSERT_TRUE( rig.handler->GetOrder( "o-repair", record ) && FLEETORDERKIND_REPAIR == record.kind && FLEETNODESTATE_DONE == record.state );
        kept.type = FLEETCOMMAND_APPLY;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( kept, reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-kept", FLEETNODESTATE_DONE ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "FleetNodeHandler: A node that restarts in the middle of an order resumes it and reports the right state" )
    try
    {
        CHandlerRig rig( "HandlerRestart" );
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( rig.InstallRelease( 1 ) );
        CORE::CString digest;
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 2, MakeReleaseFiles( 2, 10, 1024 ), &digest ) );
        CORE::CString reason;
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-restart", 2, digest ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-restart", FLEETNODESTATE_PREPARED ) );

        // the node restarts: new coordinator and handler over the same installs
        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( FLEETNODESTATE_PREPARED == rig.OrderState( "o-restart" ) );
        TFleetNodeOrderStatusVector orders;
        TFleetNodeTargetVector targets;
        rig.handler->GetStatus( orders, targets );
        ASSERT_TRUE( 1 == orders.size() && FLEETNODESTATE_PREPARED == orders[ 0 ].state );

        // the release is verified again before it is applied; the stage was kept, so it is not fetched again
        ASSERT_TRUE( FLEETDECISION_BUSY == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-restart", 2, digest ), reason ) );
        ASSERT_TRUE( rig.WaitIdle() );
        CUpdateTarget::SJobEnd end;
        ASSERT_TRUE( rig.coordinator->FindTarget( "lablink" )->GetLastJobEnd( end ) && CUpdateTarget::TARGETJOB_PREPARE == end.job && end.success );
        CUpdateOrderRecord record;
        ASSERT_TRUE( rig.handler->GetOrder( "o-restart", record ) && record.detail.HasSubstr( "verified again" ) >= 0 );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-restart", 2, digest ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-restart", FLEETNODESTATE_DONE ) );
        ASSERT_TRUE( 2 == rig.Installed() && rig.HasRelease( 2, 10, 1024 ) );

        // the node dies in the middle of an apply: the recovery undoes it and the order is reported FAILED
        ASSERT_TRUE( rig.source.Publish( Product, Channel, 3, MakeReleaseFiles( 3 ) ) );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnPrepare( CHandlerRig::Command( FLEETCOMMAND_PREPARE, "o-crash", 3, "" ), reason ) );
        ASSERT_TRUE( rig.WaitOrder( "o-crash", FLEETNODESTATE_PREPARED ) );
        // the second change of the engine comes after its journal is stored (see the UpdateTarget tests)
        rig.coordinator->FindTarget( "lablink" )->GetUpdater().SetTestApplyCrashAfterSteps( 2 );
        ASSERT_TRUE( FLEETDECISION_ACCEPTED == rig.handler->OnApply( CHandlerRig::Command( FLEETCOMMAND_APPLY, "o-crash", 3, "" ), reason ) );
        CCoordinatorIdle idle( *rig.coordinator );
        ASSERT_TRUE( PumpCoordinatorUntil( rig.pulse, *rig.coordinator, idle ) );   // the handler does not see the end: the process died
        ASSERT_TRUE( FLEETNODESTATE_APPLYING == rig.OrderState( "o-crash" ) );
        ASSERT_TRUE( CUpdateTarget::TARGETSTATE_FAILED == rig.coordinator->FindTarget( "lablink" )->GetState() );

        ASSERT_TRUE( rig.Make() );
        ASSERT_TRUE( FLEETNODESTATE_FAILED == rig.OrderState( "o-crash" ) );
        ASSERT_TRUE( rig.handler->GetOrder( "o-crash", record ) && record.detail.HasSubstr( "restarted during the apply" ) >= 0 );
        ASSERT_TRUE( 2 == rig.Installed() && rig.HasRelease( 2, 10, 1024 ) );
        ASSERT_TRUE( FLEETNODESTATE_DONE == rig.OrderState( "o-restart" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformFleetNodeHandlerTests( void )
{
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Fleet Node Handler TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "FleetNodeHandler" );

    if ( !PrepareCodecs() )
        return;
    PerformDecisionTests();
}

/*-------------------------------------------------------------------------*/
