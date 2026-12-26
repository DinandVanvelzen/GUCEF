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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_COBSERVINGNOTIFIER_H
#include "CObservingNotifier.h"
#define GUCEF_CORE_COBSERVINGNOTIFIER_H
#endif /* GUCEF_CORE_COBSERVINGNOTIFIER_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#include "TestProductRig.h"
#define GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTPRODUCTRIG_H ? */

#include "TestProductState.h"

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
using namespace ProductTest;

typedef CProductStatus TStatus;

namespace {

/** Counts the events of the manager */
class CManagerEvents : public CORE::CObservingNotifier
{
    public:

    UInt32 m_statusChanges;
    UInt32 m_listChanges;
    UInt32 m_launched;
    UInt32 m_launchFailed;
    UInt32 m_refreshed;
    UInt32 m_refreshFailed;
    CORE::CString m_lastFailure;

    explicit CManagerEvents( CProductManager& manager )
        : CORE::CObservingNotifier(), m_statusChanges( 0 ), m_listChanges( 0 ), m_launched( 0 ), m_launchFailed( 0 ), m_refreshed( 0 ), m_refreshFailed( 0 ), m_lastFailure()
    {
        typedef CORE::CTEventHandlerFunctor< CManagerEvents > TCallback;
        TCallback onStatus( this, &CManagerEvents::OnStatus );
        SubscribeTo( &manager, CProductManager::ProductStatusChangedEvent, onStatus );
        TCallback onList( this, &CManagerEvents::OnList );
        SubscribeTo( &manager, CProductManager::ProductListChangedEvent, onList );
        TCallback onLaunched( this, &CManagerEvents::OnLaunched );
        SubscribeTo( &manager, CProductManager::ProductLaunchedEvent, onLaunched );
        TCallback onLaunchFailed( this, &CManagerEvents::OnLaunchFailed );
        SubscribeTo( &manager, CProductManager::ProductLaunchFailedEvent, onLaunchFailed );
        TCallback onRefreshed( this, &CManagerEvents::OnRefreshed );
        SubscribeTo( &manager, CProductManager::CatalogueRefreshedEvent, onRefreshed );
        TCallback onRefreshFailed( this, &CManagerEvents::OnRefreshFailed );
        SubscribeTo( &manager, CProductManager::CatalogueRefreshFailedEvent, onRefreshFailed );
    }

    virtual ~CManagerEvents()
    {
        UnsubscribeAllFromObserver();
    }

    virtual const CORE::CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE
    {
        static const CORE::CString name = "ManagerEvents";
        return name;
    }

    void OnStatus( CORE::CNotifier* n, const CORE::CEvent& e, CORE::CICloneable* d ) { ++m_statusChanges; }
    void OnList( CORE::CNotifier* n, const CORE::CEvent& e, CORE::CICloneable* d ) { ++m_listChanges; }
    void OnLaunched( CORE::CNotifier* n, const CORE::CEvent& e, CORE::CICloneable* d ) { ++m_launched; }
    void OnLaunchFailed( CORE::CNotifier* n, const CORE::CEvent& e, CORE::CICloneable* d ) { ++m_launchFailed; }
    void OnRefreshed( CORE::CNotifier* n, const CORE::CEvent& e, CORE::CICloneable* d ) { ++m_refreshed; }
    void OnRefreshFailed( CORE::CNotifier* n, const CORE::CEvent& e, CORE::CICloneable* d )
    {
        ++m_refreshFailed;
        const CORE::TCloneableString* reason = static_cast< const CORE::TCloneableString* >( d );
        if ( GUCEF_NULL != reason )
            m_lastFailure = reason->GetData();
    }
};

/*-------------------------------------------------------------------------*/

/** What a pump saw of a product on the way to a condition */
struct SSeen
{
    GUCEF::set< UInt32 > states;
    UInt64 maxBytesTotal;
    Float32 maxProgress;
    UInt32 maxRetryCount;
    bool sawRetryDelay;
    CORE::CString trace;            /**< state/total/done each time one of them changed, for the message of a failure */

    SSeen( void ) : states(), maxBytesTotal( 0 ), maxProgress( 0.0f ), maxRetryCount( 0 ), sawRetryDelay( false ), trace() {}
    bool Saw( TStatus::TProductState state ) const { return states.find( (UInt32) state ) != states.end(); }
};

bool
PumpRecording( CProductRig& rig, const CORE::CString& productId, CCondition& until, SSeen& seen, UInt32 timeoutMs = 30000 )
{
    const UInt64 end = MonotonicMs() + timeoutMs;
    for ( ;; )
    {
        rig.Pump();
        const TStatus status = rig.StatusOf( productId );
        seen.states.insert( (UInt32) status.GetState() );
        if ( seen.trace.Length() < 600 )
        {
            const CORE::CString line = CORE::CString( TStatus::StateToString( status.GetState() ) ) + "/" + CORE::ToString( status.GetBytesTotal() ) + "/" + CORE::ToString( status.GetBytesDone() ) + " ";
            if ( seen.trace.IsNULLOrEmpty() || seen.trace.HasSubstr( line, true ) < 0 )
                seen.trace += line;
        }
        if ( status.GetBytesTotal() > seen.maxBytesTotal )
            seen.maxBytesTotal = status.GetBytesTotal();
        if ( status.GetProgress() > seen.maxProgress )
            seen.maxProgress = status.GetProgress();
        if ( status.GetRetryCount() > seen.maxRetryCount )
            seen.maxRetryCount = status.GetRetryCount();
        if ( status.GetRetryInMs() > 0 )
            seen.sawRetryDelay = true;
        if ( until.IsMet() )
            return true;
        if ( MonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** The coordinator target of the product is in the state and idle */
class CTargetIsGone : public CCondition
{
    public:
    CTargetIsGone( CProductRig& rig, const CORE::CString& productId ) : m_rig( rig ), m_productId( productId ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE { return GUCEF_NULL == m_rig.coordinator->FindTarget( m_productId ); }
    private:
    CProductRig& m_rig;
    CORE::CString m_productId;
};

class CTargetIs : public CCondition
{
    public:
    CTargetIs( CProductRig& rig, const CORE::CString& productId, CUpdateTarget::TState state ) : m_rig( rig ), m_productId( productId ), m_state( state ) {}
    virtual bool IsMet( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        CUpdateTarget* target = m_rig.coordinator->FindTarget( m_productId );
        return GUCEF_NULL != target && !target->IsBusy() && m_state == target->GetState();
    }
    private:
    CProductRig& m_rig;
    CORE::CString m_productId;
    CUpdateTarget::TState m_state;
};

/*-------------------------------------------------------------------------*/

/** Whether the product has the actions, exactly */
bool
HasExactly( const TStatus& status, const char* actions )
{
    GUCEF::vector< TStatus::TProductAction > found;
    status.GetActions( found );
    CORE::CString text;
    for ( size_t i=0; i<found.size(); ++i )
        text += ( 0 == i ? "" : "," ) + CORE::CString( TStatus::ActionToString( found[ i ] ) );
    return CORE::CString( actions ).IsNULLOrEmpty() ? text.IsNULLOrEmpty() : text == actions;
}

/*-------------------------------------------------------------------------*/

CProductCatalogue
OneProduct( const CProductRig& rig, UInt64 sequence = 1 )
{
    PRODMAN::TProductDefinitionVector products;
    products.push_back( MakeProduct( rig, "mygame", "My Game" ) );
    return MakeCatalogue( products, sequence );
}

/*-------------------------------------------------------------------------*/

CORE::CString
FirstFilePath( UInt64 sequence )
{
    return MakeReleaseFiles( sequence )[ 0 ].path;
}

/*-------------------------------------------------------------------------*/

void
TestInstallAndUpdate( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A product goes from not installed through downloading to ready with progress, and its install is recorded" )
        try
        {
            CProductRig rig( "Install" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1, 4, 100000 ) ) );
            CManagerEvents events( *rig.manager );
            CORE::CString reason;
            ASSERT_FALSE( rig.manager->IsInitialized() );
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            ASSERT_TRUE( rig.manager->IsInitialized() && rig.manager->HasCatalogue() );
            CStateIs notInstalled( rig, "mygame", TStatus::PRODUCTSTATE_NOT_INSTALLED );
            ASSERT_TRUE( rig.PumpUntil( notInstalled ) );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( HasExactly( status, "install" ) );
            ASSERT_TRUE( "My Game" == status.GetName() && status.GetParentId().IsNULLOrEmpty() && !status.IsLaunchable() && !status.IsPaused() );
            ASSERT_TRUE( CIEntitlementProvider::ENTITLEMENT_OWNED == status.GetEntitlement() );
            CORE::CString::StringVector ids;
            rig.manager->GetRootProductIds( ids );
            ASSERT_TRUE( 1 == ids.size() && "mygame" == ids[ 0 ] );

            // a slow source, so the work can be seen
            CSlowReadHook slow( 80 );        // the transfer stage reports every 100 ms: a transfer that is slower than that is seen
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target );
            target->GetUpdater().SetReadHook( &slow );
            ASSERT_FALSE( rig.manager->Install( "mygame", "", "", reason ) );       // busy, or queued: not twice
            ASSERT_FALSE( reason.IsNULLOrEmpty() );

            SSeen seen;
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( PumpRecording( rig, "mygame", ready, seen ) );
            ASSERT_TRUE( seen.Saw( TStatus::PRODUCTSTATE_DOWNLOADING ) );
            if ( seen.maxBytesTotal == 0 || seen.maxProgress <= 0.0f )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Install: the states seen (state/bytes total/bytes done): " << seen.trace );
            ASSERT_TRUE( seen.maxBytesTotal > 0 && seen.maxProgress > 0.0f );
            target->GetUpdater().SetReadHook( GUCEF_NULL );

            status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == status.GetState() && 1 == status.GetInstalledSequence() && "1.0.1" == status.GetInstalledVersion() && "stable" == status.GetChannel() );
            ASSERT_TRUE( HasExactly( status, "repair" ) );
            ASSERT_TRUE( status.GetLastError().IsNULLOrEmpty() && 0 == status.GetRetryCount() && status.GetPhaseText().IsNULLOrEmpty() );
            CORE::CString content;
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 1" == content );
            ASSERT_TRUE( rig.installs.FileExists( "mygame/payload/file3.bin" ) );

            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) );
            ASSERT_TRUE( 1 == record.GetInstalledSequence() && "ready" == record.GetState() && "stable" == record.GetChannel() && record.GetNativePath().IsNULLOrEmpty() );
            ASSERT_TRUE( rig.installs.GetRoot() + "/mygame" == record.GetInstallRoot() && !record.GetStoreManaged() && "direct" == record.GetStoreId() );
            ASSERT_TRUE( rig.installs.FileExists( "mygame/.patch/state.json" ) );
            ASSERT_TRUE( rig.app.FileExists( "installed.json" ) );

            rig.pulse->ForceDirectPulse();
            ASSERT_TRUE( events.m_statusChanges >= 3 && events.m_listChanges >= 1 );
            ASSERT_TRUE( rig.manager->GetRevision() > 1 );
            ASSERT_FALSE( rig.manager->Install( "mygame", "", "", reason ) );      // installed already
            ASSERT_TRUE( reason.HasSubstr( "installed already", true ) >= 0 );
            ASSERT_FALSE( rig.manager->Install( "unknown", "", "", reason ) );
            ASSERT_FALSE( rig.manager->Install( "nosuchproduct", "nosuchchannel", "", reason ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A newer release is found by the check and applied by the policy: manual waits, automatic goes, download-only prepares" )
        try
        {
            CProductRig rig( "Update" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            rig.manager->SetCheckIntervalMs( 150 );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );

            // manual: the check finds it and the player decides
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 2, MakeReleaseFiles( 2 ) ) );
            CStateIs available( rig, "mygame", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( available ) );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( 2 == status.GetAvailableSequence() && 1 == status.GetInstalledSequence() && "1.0.2" == status.GetAvailableVersion() );
            ASSERT_TRUE( HasExactly( status, "update,repair" ) );
            rig.PumpFor( 400 );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == rig.StatusOf( "mygame" ).GetState() );
            CORE::CString content;
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 1" == content );
            ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
            CInstalledSequenceIs seq2( rig, "mygame", 2 );
            ASSERT_TRUE( rig.PumpUntil( seq2 ) );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 2" == content );

            // automatic: nobody presses anything
            ASSERT_TRUE( rig.manager->SetUpdatePolicy( "mygame", "automatic", reason ) );
            ASSERT_FALSE( rig.manager->SetUpdatePolicy( "mygame", "sometimes", reason ) );
            ASSERT_FALSE( rig.manager->SetUpdatePolicy( "nothing", "manual", reason ) );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 3, MakeReleaseFiles( 3 ) ) );
            CInstalledSequenceIs seq3( rig, "mygame", 3 );
            ASSERT_TRUE( rig.PumpUntil( seq3 ) );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 3" == content );

            // download-only: the release is staged and waits for the player
            ASSERT_TRUE( rig.manager->SetUpdatePolicy( "mygame", "download-only", reason ) );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 4, MakeReleaseFiles( 4 ) ) );
            CTargetIs prepared( rig, "mygame", CUpdateTarget::TARGETSTATE_PREPARED );
            ASSERT_TRUE( rig.PumpUntil( prepared ) );
            rig.PumpFor( 300 );
            status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == status.GetState() && 3 == status.GetInstalledSequence() );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 3" == content );
            ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
            CInstalledSequenceIs seq4( rig, "mygame", 4 );
            ASSERT_TRUE( rig.PumpUntil( seq4 ) );

            // the checks left a time in the registry
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && record.GetLastCheckUtc() > 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A release is applied only while the product does not run, the staged release waits for the process to end" )
        try
        {
            CProductRig rig( "Running" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            rig.manager->SetCheckIntervalMs( 100 );
            rig.manager->SetDefaultUpdatePolicy( "automatic" );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );

            rig.running.SetRunning( "mygame", true );
            CStateIs running( rig, "mygame", TStatus::PRODUCTSTATE_RUNNING );
            ASSERT_TRUE( rig.PumpUntil( running ) );
            ASSERT_TRUE( HasExactly( rig.StatusOf( "mygame" ), "" ) );        // no action while it plays
            ASSERT_FALSE( rig.manager->Repair( "mygame", reason ) );

            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 2, MakeReleaseFiles( 2 ) ) );
            CTargetIs prepared( rig, "mygame", CUpdateTarget::TARGETSTATE_PREPARED );
            ASSERT_TRUE( rig.PumpUntil( prepared ) );
            rig.PumpFor( 400 );
            CORE::CString content;
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 1" == content );     // staged, not applied
            ASSERT_TRUE( TStatus::PRODUCTSTATE_RUNNING == rig.StatusOf( "mygame" ).GetState() );

            rig.running.SetRunning( "mygame", false );
            CInstalledSequenceIs seq2( rig, "mygame", 2 );
            ASSERT_TRUE( rig.PumpUntil( seq2 ) );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/data/config.txt", content ) && "configuration of release 2" == content );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPauseAndRestart( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A pause stops the work and is remembered across a restart, a resume takes it up again" )
        try
        {
            CProductRig rig( "Pause" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1, 6, 100000 ) ) );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            CSlowReadHook slow( 40 );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            rig.coordinator->FindTarget( "mygame" )->GetUpdater().SetReadHook( &slow );
            CStateIs downloading( rig, "mygame", TStatus::PRODUCTSTATE_DOWNLOADING );
            ASSERT_TRUE( rig.PumpUntil( downloading ) );
            ASSERT_TRUE( HasExactly( rig.StatusOf( "mygame" ), "pause" ) );

            ASSERT_TRUE( rig.manager->Pause( "mygame", reason ) );
            CStateIs stopped( rig, "mygame", TStatus::PRODUCTSTATE_NOT_INSTALLED );
            ASSERT_TRUE( rig.PumpUntil( stopped ) );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( status.IsPaused() && HasExactly( status, "resume" ) );
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && record.GetPaused() );
            rig.PumpFor( 300 );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_NOT_INSTALLED == rig.StatusOf( "mygame" ).GetState() );      // nothing goes on by itself
            ASSERT_FALSE( rig.manager->Resume( "unknown", reason ) );
            ASSERT_FALSE( rig.manager->Pause( "unknown", reason ) );

            // the program restarts: the pause holds
            rig.Restart();
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            rig.PumpFor( 300 );
            status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetState() && status.IsPaused() && HasExactly( status, "resume" ) );
            ASSERT_TRUE( rig.manager->Resume( "mygame", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            ASSERT_FALSE( rig.StatusOf( "mygame" ).IsPaused() );
            ASSERT_FALSE( rig.manager->Resume( "mygame", reason ) );       // not paused
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A restart finds the installs again, an install that was cut short goes on by itself, and a lost registry is rebuilt" )
        try
        {
            CProductRig rig( "Restart" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );

            // an install that was made is READY again at once, without fetching anything
            rig.Restart();
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            ASSERT_TRUE( 1 == rig.StatusOf( "mygame" ).GetInstalledSequence() );

            // the registry is gone: the install root says what was installed
            rig.Teardown();
            VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( rig.registryPath, true );
            VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( rig.registryPath + ".bak", true );
            ASSERT_FALSE( rig.app.FileExists( "installed.json" ) );
            rig.Restart();
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            ASSERT_TRUE( 1 == rig.StatusOf( "mygame" ).GetInstalledSequence() && "stable" == rig.StatusOf( "mygame" ).GetChannel() );
            ASSERT_TRUE( rig.app.FileExists( "installed.json" ) );        // and stored again

            // an install of a product that is not installed yet, left by a crash: it resumes
            CProductRig crashed( "Crashed" );
            ASSERT_TRUE( crashed.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CInstalledProduct record;
            record.SetProductId( "mygame" );
            record.SetInstallRoot( crashed.installs.GetRoot() + "/mygame" );
            record.SetChannel( "stable" );
            record.SetUpdatePolicy( "manual" );
            ASSERT_TRUE( crashed.installed->Set( record ) );
            crashed.Restart();
            ASSERT_TRUE( crashed.Start( OneProduct( crashed ), reason ) );
            CInstalledSequenceIs crashedSeq( crashed, "mygame", 1 );
            ASSERT_TRUE( crashed.PumpUntil( crashedSeq ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestFailures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A source that is not there is a failure that heals by itself: unavailable with a retry that backs off, then ready once the source is back" )
        try
        {
            CProductRig rig( "Heal" );
            // no release is published: the source holds nothing
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig ), reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );

            SSeen seen;
            CRetryCountAtLeast twice( rig, "mygame", 2 );
            ASSERT_TRUE( PumpRecording( rig, "mygame", twice, seen ) );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_UNAVAILABLE == status.GetState() || TStatus::PRODUCTSTATE_QUEUED == status.GetState() || status.IsBusy() );
            ASSERT_TRUE( seen.Saw( TStatus::PRODUCTSTATE_UNAVAILABLE ) && seen.sawRetryDelay );
            ASSERT_TRUE( !status.GetLastError().IsNULLOrEmpty() );

            // wait for the state where it sits waiting, then look at what the player is offered
            CStateIs unavailable( rig, "mygame", TStatus::PRODUCTSTATE_UNAVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( unavailable ) );
            status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_NOT_INSTALLED == status.GetLastKnownState() && HasExactly( status, "retry" ) );
            ASSERT_TRUE( CORE::CString( "waiting for a source" ) == status.GetPhaseText() );

            // the source comes back: nobody presses anything
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( 0 == status.GetRetryCount() && status.GetLastError().IsNULLOrEmpty() && 0 == status.GetRetryInMs() );

            // the same for an installed product that loses its source: the check fails, it stays what it was, and is checked again
            rig.manager->SetCheckIntervalMs( 100 );
            rig.source.Withdraw();
            CRetryCountAtLeast again( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( again ) );
            CStateIs lost( rig, "mygame", TStatus::PRODUCTSTATE_UNAVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( lost ) );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == rig.StatusOf( "mygame" ).GetLastKnownState() );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CStateIs back( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( back ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A condition that does not pass makes the product failed and nothing is retried: the platform it is not for, the manual retry" )
        try
        {
            CProductRig rig( "Perm" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CProductDefinition product = MakeProduct( rig, "mygame", "My Game" );
            CProductRequirements requirements;
            CORE::CString::StringVector platforms;
            platforms.push_back( "plan9" );
            requirements.SetPlatforms( platforms );
            product.SetRequires( requirements );
            PRODMAN::TProductDefinitionVector products;
            products.push_back( product );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );
            CStateIs failed( rig, "mygame", TStatus::PRODUCTSTATE_FAILED );
            ASSERT_TRUE( rig.PumpUntil( failed ) );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( status.GetLastError().HasSubstr( "not available for", true ) >= 0 && HasExactly( status, "retry" ) );
            ASSERT_FALSE( rig.manager->Install( "mygame", "", "", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "not available for", true ) >= 0 );
            rig.PumpFor( 200 );
            ASSERT_TRUE( 0 == rig.StatusOf( "mygame" ).GetRetryCount() && TStatus::PRODUCTSTATE_FAILED == rig.StatusOf( "mygame" ).GetState() );

            // a program that is too old for the product
            CProductRig old( "Old" );
            ASSERT_TRUE( old.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CProductDefinition needsNewer = MakeProduct( old, "mygame", "My Game" );
            CProductRequirements newer;
            newer.SetMinimumLauncherVersion( "2.0" );
            needsNewer.SetRequires( newer );
            products.clear();
            products.push_back( needsNewer );
            old.manager->SetProgramVersions( "1.5", "" );
            ASSERT_TRUE( old.Start( MakeCatalogue( products ), reason ) );
            CStateIs oldFailed( old, "mygame", TStatus::PRODUCTSTATE_FAILED );
            ASSERT_TRUE( old.PumpUntil( oldFailed ) );
            ASSERT_TRUE( old.StatusOf( "mygame" ).GetLastError().HasSubstr( "needs a launcher of version 2.0", true ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The errors that do not pass, the ones that may pass and the one of a rolled back apply are told apart" )
        try
        {
            ASSERT_TRUE( CProductState::IsPermanentError( "the signature does not verify" ) );
            ASSERT_TRUE( CProductState::IsPermanentError( "not enough free space on the volume" ) );
            ASSERT_TRUE( CProductState::IsPermanentError( "the plan has 3 conflicts, the first is a protected component" ) );
            ASSERT_TRUE( CProductState::IsPermanentError( "the product is not available for plan9-x64" ) );
            ASSERT_FALSE( CProductState::IsPermanentError( "no source holds a sound release: \"repo\" has no readable manifest" ) );
            ASSERT_FALSE( CProductState::IsPermanentError( "the target cannot be stopped for the apply: timed out" ) );
            ASSERT_FALSE( CProductState::IsPermanentError( "" ) );
            ASSERT_TRUE( CProductState::IsRolledBackError( "the release is not healthy, the apply was rolled back: x" ) );
            ASSERT_FALSE( CProductState::IsRolledBackError( "no source holds a sound release" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestChildren( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: An expansion needs its parent, is shown under it, and the parent aggregates what its children do" )
        try
        {
            CProductRig rig( "Child" );
            CReleaseSourceDir dlcSource( "ChildDlc" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            ASSERT_TRUE( dlcSource.Publish( "mygame-dlc", "stable", 1, MakeReleaseFiles( 1, 4, 100000 ) ) );

            PRODMAN::TProductDefinitionVector products;
            products.push_back( MakeProduct( rig, "mygame", "My Game" ) );
            CProductDefinition dlc = MakeProduct( rig, "mygame-dlc", "My Game DLC", "mygame" );
            CProductRepositoryRef repository;
            repository.SetId( "dlc" );
            repository.SetSource( dlcSource.GetPrefix() );
            dlc.SetRepositories( CProductDefinition::TRepositoryRefVector() );
            dlc.AddRepository( repository );
            products.push_back( dlc );
            products.push_back( MakeProduct( rig, "other", "Other" ) );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );

            CStateIs notInstalled( rig, "mygame-dlc", TStatus::PRODUCTSTATE_NOT_INSTALLED );
            ASSERT_TRUE( rig.PumpUntil( notInstalled ) );
            CORE::CString::StringVector ids;
            rig.manager->GetRootProductIds( ids );
            ASSERT_TRUE( 2 == ids.size() && "mygame" == ids[ 0 ] && "other" == ids[ 1 ] );
            rig.manager->GetChildProductIds( "mygame", ids );
            ASSERT_TRUE( 1 == ids.size() && "mygame-dlc" == ids[ 0 ] );
            rig.manager->GetProductIds( ids );
            ASSERT_TRUE( 3 == ids.size() );
            TStatus status = rig.StatusOf( "mygame-dlc" );
            ASSERT_TRUE( "mygame" == status.GetParentId() );
            ASSERT_TRUE( HasExactly( status, "" ) );            // no install until the parent is there
            ASSERT_FALSE( rig.manager->Install( "mygame-dlc", "", "", reason ) );
            ASSERT_TRUE( reason.HasSubstr( "is not installed", true ) >= 0 );

            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs parentReady( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( parentReady ) );
            CHasAction canInstall( rig, "mygame-dlc", TStatus::PRODUCTACTION_INSTALL );
            ASSERT_TRUE( rig.PumpUntil( canInstall ) );
            ASSERT_TRUE( 1 == rig.StatusOf( "mygame" ).GetChildCount() );

            // the expansion downloads: the parent shows it
            CSlowReadHook slow( 80 );        // the transfer stage reports every 100 ms: a transfer that is slower than that is seen
            ASSERT_TRUE( rig.manager->Install( "mygame-dlc", "", "", reason ) );
            rig.coordinator->FindTarget( "mygame-dlc" )->GetUpdater().SetReadHook( &slow );
            SSeen seen;
            UInt32 aggregateBusy = 0;
            UInt64 aggregateTotal = 0;
            CORE::CString trace;
            CInstalledSequenceIs dlcReady( rig, "mygame-dlc", 1 );
            const UInt64 end = MonotonicMs() + 30000;
            while ( !dlcReady.IsMet() && MonotonicMs() < end )
            {
                rig.Pump();
                const TStatus parent = rig.StatusOf( "mygame" );
                const TStatus child = rig.StatusOf( "mygame-dlc" );
                const CORE::CString line = CORE::CString( TStatus::StateToString( child.GetState() ) ) + "/" + TStatus::StateToString( parent.GetAggregateState() ) + "/" + CORE::ToString( parent.GetChildrenBusy() ) + " ";
                if ( trace.IsNULLOrEmpty() || trace.HasSubstr( line, true ) < 0 )
                    trace += line;
                if ( TStatus::PRODUCTSTATE_DOWNLOADING == parent.GetAggregateState() && 1 == parent.GetChildrenBusy() )
                {
                    ++aggregateBusy;
                    aggregateTotal = parent.GetAggregateBytesTotal() > aggregateTotal ? parent.GetAggregateBytesTotal() : aggregateTotal;
                    ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == parent.GetState() );       // the game itself is fine
                }
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( dlcReady.IsMet() );
            if ( 0 == aggregateBusy || 0 == aggregateTotal )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Children: the states seen (child/aggregate/children busy): " << trace );
            ASSERT_TRUE( aggregateBusy > 0 && aggregateTotal > 0 );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == rig.StatusOf( "mygame" ).GetAggregateState() && 0 == rig.StatusOf( "mygame" ).GetChildrenBusy() );

            // a newer release of the expansion: the parent badge says an update is there
            ASSERT_TRUE( dlcSource.Publish( "mygame-dlc", "stable", 2, MakeReleaseFiles( 2 ) ) );
            rig.manager->SetCheckIntervalMs( 100 );
            CStateIs dlcAvailable( rig, "mygame-dlc", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( dlcAvailable ) );
            status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( 1 == status.GetChildrenWithUpdate() && TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == status.GetAggregateState() && TStatus::PRODUCTSTATE_READY == status.GetState() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPlay( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    GUCEF_TESTFW_TESTCASE( "Test: Play starts the product through its launch plan, a child through the plan of its parent, and the product is running while its process is" )
        try
        {
            CProductRig rig( "Play" );
            TReleaseFileVector files;
            files.push_back( SReleaseFile( "run.sh", "#!/bin/sh\necho ran > \"$(dirname \"$0\")/ran.txt\"\n", true ) );
            files.push_back( SReleaseFile( "data/a.txt", "a" ) );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, files ) );
            CReleaseSourceDir dlcSource( "PlayDlc" );
            ASSERT_TRUE( dlcSource.Publish( "mygame-dlc", "stable", 1, MakeReleaseFiles( 1 ) ) );

            PRODMAN::TProductDefinitionVector products;
            CProductDefinition game = MakeProduct( rig, "mygame", "My Game" );
            CLaunchDescriptor launch;
            launch.executable = "run.sh";
            game.SetLaunch( launch );
            products.push_back( game );
            CProductDefinition dlc = MakeProduct( rig, "mygame-dlc", "My Game DLC", "mygame" );
            CProductRepositoryRef repository;
            repository.SetId( "dlc" );
            repository.SetSource( dlcSource.GetPrefix() );
            dlc.SetRepositories( CProductDefinition::TRepositoryRefVector() );
            dlc.AddRepository( repository );
            products.push_back( dlc );
            CORE::CString reason;
            CManagerEvents events( *rig.manager );
            ASSERT_TRUE( rig.Start( MakeCatalogue( products ), reason ) );

            CStoreLaunchPlan plan;
            ASSERT_FALSE( rig.manager->Play( "mygame", plan, reason ) );        // not installed
            ASSERT_TRUE( reason.HasSubstr( "not installed", true ) >= 0 );
            ASSERT_FALSE( rig.manager->Play( "unknown", plan, reason ) );

            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            ASSERT_TRUE( HasExactly( rig.StatusOf( "mygame" ), "play,repair" ) );
            ASSERT_TRUE( rig.StatusOf( "mygame" ).IsLaunchable() );

            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsDirect() );
            const UInt64 end = MonotonicMs() + 20000;
            while ( ( !rig.installs.FileExists( "mygame/ran.txt" ) || 0 == events.m_launched ) && MonotonicMs() < end )
            {
                rig.Pump();
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( rig.installs.FileExists( "mygame/ran.txt" ) );
            ASSERT_TRUE( 1 == events.m_launched && 0 == events.m_launchFailed );

            // it counts as running now: no second start
            ASSERT_TRUE( TStatus::PRODUCTSTATE_RUNNING == rig.StatusOf( "mygame" ).GetState() );
            ASSERT_FALSE( rig.manager->Play( "mygame", plan, reason ) );
            // the process was seen, then it ended: ready again
            rig.running.SetRunning( "mygame", true );
            rig.PumpFor( 60 );
            rig.running.SetRunning( "mygame", false );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );

            // the expansion has no plan of its own: the plan of the game starts
            ASSERT_TRUE( rig.manager->Install( "mygame-dlc", "", "", reason ) );
            CInstalledSequenceIs dlcSeq( rig, "mygame-dlc", 1 );
            ASSERT_TRUE( rig.PumpUntil( dlcSeq ) );
            ASSERT_TRUE( rig.StatusOf( "mygame-dlc" ).IsLaunchable() );
            ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteFile( rig.installs.GetRoot() + "/mygame/ran.txt", true ) );
            ASSERT_TRUE( rig.manager->Play( "mygame-dlc", plan, reason ) );
            const UInt64 end2 = MonotonicMs() + 20000;
            while ( !rig.installs.FileExists( "mygame/ran.txt" ) && MonotonicMs() < end2 )
            {
                rig.Pump();
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( rig.installs.FileExists( "mygame/ran.txt" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif
}

/*-------------------------------------------------------------------------*/

void
TestCoordinatorTargets( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: Targets are added and removed while others run their jobs, with the checks of a whole set" )
        try
        {
            CProductRig rig( "Targets" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1, 4, 100000 ) ) );
            CInstallDir installA( "TargetsA" );
            CInstallDir installB( "TargetsB" );
            CUpdateCoordinator coordinator( rig.pulse, GUCEF_NULL, &rig.probes );
            CORE::CString error;

            CUpdateTargetSettings a = MakeTarget( "a", "mygame", installA, rig.source, CUpdateTargetSettings::TARGETKIND_NONE );
            ASSERT_TRUE( coordinator.AddTarget( a, error ) );
            ASSERT_TRUE( 1 == coordinator.GetTargetCount() );
            CUpdateTarget* first = coordinator.FindTarget( "a" );
            ASSERT_TRUE( GUCEF_NULL != first );
            ASSERT_FALSE( coordinator.AddTarget( a, error ) );                    // the id is there
            CUpdateTargetSettings dependent = MakeTarget( "dep", "mygame", installB, rig.source, CUpdateTargetSettings::TARGETKIND_NONE );
            dependent.dependsOn.push_back( "a" );
            ASSERT_FALSE( coordinator.AddTarget( dependent, error ) );            // dependencies are for SetTargets()
            ASSERT_TRUE( error.HasSubstr( "dependencies", true ) >= 0 );
            CUpdateTargetSettings invalid = MakeTarget( "bad id", "mygame", installB, rig.source, CUpdateTargetSettings::TARGETKIND_NONE );
            ASSERT_FALSE( coordinator.AddTarget( invalid, error ) );

            // a job runs on the first target while a second target comes in
            CSlowReadHook slow( 20 );
            first->GetUpdater().SetReadHook( &slow );
            ASSERT_TRUE( coordinator.RequestUpdate( "a", "t", true ) );
            const UInt64 end = MonotonicMs() + 20000;
            while ( !first->IsBusy() && MonotonicMs() < end )
                coordinator.Update( NowUtcMs() ), rig.pulse->ForceDirectPulse();
            ASSERT_TRUE( first->IsBusy() );
            ASSERT_FALSE( coordinator.RemoveTarget( "a", error ) );                // it runs
            CUpdateTargetSettings b = MakeTarget( "b", "mygame", installB, rig.source, CUpdateTargetSettings::TARGETKIND_NONE );
            ASSERT_TRUE( coordinator.AddTarget( b, error ) );
            ASSERT_TRUE( 2 == coordinator.GetTargetCount() && first == coordinator.FindTarget( "a" ) && first->IsBusy() );     // the object and its job stay
            ASSERT_TRUE( 2 == coordinator.GetStartOrder().size() && 2 == coordinator.GetStopOrder().size() );
            ASSERT_TRUE( "a" == coordinator.GetStartOrder()[ 0 ] && "b" == coordinator.GetStartOrder()[ 1 ] );
            ASSERT_TRUE( coordinator.GetTarget( 0 ) == first );

            CCoordinatorIdle idle( coordinator );
            ASSERT_TRUE( PumpCoordinatorUntil( rig.pulse, coordinator, idle ) );
            first->GetUpdater().SetReadHook( GUCEF_NULL );
            ASSERT_TRUE( coordinator.RemoveTarget( "b", error ) );
            ASSERT_FALSE( coordinator.RemoveTarget( "b", error ) );
            ASSERT_TRUE( 1 == coordinator.GetTargetCount() && GUCEF_NULL == coordinator.FindTarget( "b" ) && 1 == coordinator.GetStartOrder().size() );

            // a request for a target that waits keeps it from being removed
            ASSERT_TRUE( coordinator.RequestCheck( "a", "t" ) );
            ASSERT_FALSE( coordinator.RemoveTarget( "a", error ) );
            ASSERT_TRUE( PumpCoordinatorUntil( rig.pulse, coordinator, idle ) );
            ASSERT_TRUE( coordinator.RemoveTarget( "a", error ) );
            ASSERT_TRUE( 0 == coordinator.GetTargetCount() );
            coordinator.Shutdown( 1000 );
            ASSERT_FALSE( coordinator.AddTarget( a, error ) );                       // after the shutdown
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestCatalogueHandling( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A catalogue is taken only when it validates and is not older than one accepted before, and products that leave the catalogue leave the model" )
        try
        {
            CProductRig rig( "CatSeq" );
            ASSERT_TRUE( rig.source.Publish( "mygame", "stable", 1, MakeReleaseFiles( 1 ) ) );
            CManagerEvents events( *rig.manager );
            CORE::CString reason;
            ASSERT_TRUE( rig.Start( OneProduct( rig, 5 ), reason ) );
            ASSERT_TRUE( 5 == rig.installed->GetCatalogueSequence() );

            ASSERT_FALSE( rig.manager->SetCatalogue( OneProduct( rig, 4 ), reason ) );
            ASSERT_TRUE( reason.HasSubstr( "below the 5", true ) >= 0 );
            ASSERT_TRUE( rig.manager->SetCatalogue( OneProduct( rig, 5 ), reason ) );     // the same sequence is the same catalogue
            CProductCatalogue broken = OneProduct( rig, 9 );
            broken.SetCreatedUtc( 0 );
            ASSERT_FALSE( rig.manager->SetCatalogue( broken, reason ) );
            ASSERT_TRUE( reason.HasSubstr( "not valid", true ) >= 0 );
            ASSERT_TRUE( 5 == rig.installed->GetCatalogueSequence() );
            CProductCatalogue current;
            ASSERT_TRUE( rig.manager->GetCatalogue( current ) && 5 == current.GetSequence() );

            // the sequence is remembered by the registry across a restart
            rig.Restart();
            ASSERT_FALSE( rig.Start( OneProduct( rig, 3 ), reason ) );
            ASSERT_TRUE( rig.manager->IsInitialized() && !rig.manager->HasCatalogue() );

            // a new product appears, an installed one that leaves the catalogue leaves the model
            ASSERT_TRUE( rig.manager->SetCatalogue( OneProduct( rig, 6 ), reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            PRODMAN::TProductDefinitionVector others;
            others.push_back( MakeProduct( rig, "newcomer", "New" ) );
            ASSERT_TRUE( rig.manager->SetCatalogue( MakeCatalogue( others, 7 ), reason ) );
            CORE::CString::StringVector ids;
            rig.manager->GetProductIds( ids );
            ASSERT_TRUE( 1 == ids.size() && "newcomer" == ids[ 0 ] );
            CProductStatus status;
            ASSERT_FALSE( rig.manager->GetStatus( "mygame", status ) );
            CTargetIsGone targetGone( rig, "mygame" );
            ASSERT_TRUE( rig.PumpUntil( targetGone ) );                                  // a job that was running is let go first
            ASSERT_TRUE( rig.installs.FileExists( "mygame/data/config.txt" ) );        // the install stays on disk
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) );
            ASSERT_TRUE( rig.manager->SetCatalogue( OneProduct( rig, 8 ), reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );                                       // and is found again when the product returns
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The catalogue is fetched on a pool, verified with the trusted keys and accepted by the pump, and a bad one leaves the one in use" )
        try
        {
            CProductRig rig( "CatFetch" );
            CScratchDir publisher( "CatFetchPub" );
            ASSERT_TRUE( publisher.IsMounted() );
            CTestKey key( 111 );
            CManagerEvents events( *rig.manager );
            CORE::CString reason;
            ASSERT_TRUE( rig.manager->Initialize( reason ) );
            ASSERT_FALSE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );     // no source yet
            rig.manager->SetCatalogueSource( "signed", publisher.GetRoot() + "/catalogue.json" );
            rig.manager->SetTrustedKeys( key.MakeKeySet() );

            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            const UInt64 end = MonotonicMs() + 20000;
            while ( ( rig.manager->IsCatalogueRefreshRunning() || 0 == events.m_refreshFailed ) && MonotonicMs() < end )
                rig.Pump();
            rig.PumpFor( 20 );
            ASSERT_TRUE( !rig.manager->HasCatalogue() && events.m_refreshFailed >= 1 );     // nothing was published
            ASSERT_TRUE( CProductDocumentLoader::LOAD_NOT_FOUND == rig.manager->GetCatalogueRefreshStatus() );

            ASSERT_TRUE( WriteSignedDocument( publisher.GetRoot() + "/catalogue.json", OneProduct( rig, 2 ), PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, &key ) );
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            CORE::CString detail;
            while ( ( rig.manager->IsCatalogueRefreshRunning() || !rig.manager->HasCatalogue() ) && MonotonicMs() < end )
                rig.Pump();
            rig.PumpFor( 20 );
            ASSERT_TRUE( rig.manager->HasCatalogue() && events.m_refreshed >= 1 && CProductDocumentLoader::LOAD_OK == rig.manager->GetCatalogueRefreshStatus( &detail ) );
            ASSERT_TRUE( 2 == rig.installed->GetCatalogueSequence() );
            CStateIs notInstalled( rig, "mygame", TStatus::PRODUCTSTATE_NOT_INSTALLED );
            ASSERT_TRUE( rig.PumpUntil( notInstalled ) );

            // an older catalogue, signed by the same key: refused by the sequence
            ASSERT_TRUE( WriteSignedDocument( publisher.GetRoot() + "/catalogue.json", OneProduct( rig, 1 ), PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, &key ) );
            const UInt32 failuresBefore = events.m_refreshFailed;
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            while ( events.m_refreshFailed == failuresBefore && MonotonicMs() < end )
            {
                rig.Pump();
                MT::ThreadDelay( 1 );
            }
            rig.PumpFor( 20 );
            ASSERT_TRUE( events.m_refreshFailed > failuresBefore && events.m_lastFailure.HasSubstr( "below the 2", true ) >= 0 );
            CProductCatalogue current;
            ASSERT_TRUE( rig.manager->GetCatalogue( current ) && 2 == current.GetSequence() );

            // signed by a key that is not trusted: refused, the one in use stays
            CTestKey stranger( 112 );
            ASSERT_TRUE( WriteSignedDocument( publisher.GetRoot() + "/catalogue.json", OneProduct( rig, 9 ), PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, &stranger ) );
            const UInt32 failures = events.m_refreshFailed;
            ASSERT_TRUE( rig.manager->RefreshCatalogueAsync( NowUtcMs(), &reason ) );
            while ( events.m_refreshFailed == failures && MonotonicMs() < end )
            {
                rig.Pump();
                MT::ThreadDelay( 1 );
            }
            ASSERT_TRUE( events.m_refreshFailed > failures );
            ASSERT_TRUE( rig.manager->GetCatalogue( current ) && 2 == current.GetSequence() );
            ASSERT_TRUE( CProductDocumentLoader::LOAD_NOT_VERIFIED == rig.manager->GetCatalogueRefreshStatus() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformProductStateTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Product State TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "ProductState" );

    if ( !PrepareProductCodecs() )
        return;
    TestInstallAndUpdate();
    TestPauseAndRestart();
    TestFailures();
    TestChildren();
    TestPlay();
    TestCoordinatorTargets();
    TestCatalogueHandling();
}

/*-------------------------------------------------------------------------*/
