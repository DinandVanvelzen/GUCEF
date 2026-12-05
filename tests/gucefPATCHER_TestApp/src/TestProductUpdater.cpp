/*
 *  gucefPATCHER_TestApp: Application for testing gucefPATCHER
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#include "TestPatcherUtils.h"
#include "TestScratchInstall.h"
#include "TestReleaseSource.h"
#include "TestProductUpdater.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CReleasePlanner TP;
typedef CProductUpdater TU;
typedef CProductUpdaterEvents TE;

static const char* Channel = "stable";

/*-------------------------------------------------------------------------*/

static UInt64
NowMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

/** Records the stops and starts of the target, on which thread, and can refuse them */
class CTargetControlFake : public IUpdateTargetControl
{
    public:

    CORE::CString::StringVector calls;
    bool failStop;
    bool failStart;
    TThreadId thread;
    MT::CMutex lock;

    CTargetControlFake( void ) : calls(), failStop( false ), failStart( false ), thread( 0 ), lock() {}

    virtual bool StopTarget( CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex scope( lock );
        calls.push_back( "stop" );
        thread = MT::GetCurrentThreadID();
        if ( failStop )
            reason = "the fake refuses to stop";
        return !failStop;
    }

    virtual bool StartTarget( CORE::CString& reason ) GUCEF_VIRTUAL_OVERRIDE
    {
        MT::CScopeMutex scope( lock );
        calls.push_back( "start" );
        if ( failStart )
            reason = "the fake refuses to start";
        return !failStart;
    }

    CORE::CString Calls( void )
    {
        MT::CScopeMutex scope( lock );
        CORE::CString text;
        for ( size_t i=0; i<calls.size(); ++i )
            text += ( 0 == i ? "" : "," ) + calls[ i ];
        return text;
    }

    void Clear( void )
    {
        MT::CScopeMutex scope( lock );
        calls.clear();
    }
};

/*-------------------------------------------------------------------------*/

class CProbeFake : public IUpdateHealthProbe
{
    public:

    THealth health;
    UInt32 checks;

    CProbeFake( void ) : health( HEALTH_HEALTHY ), checks( 0 ) {}

    virtual THealth Check( UInt64 nowMs, CORE::CString& detail ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++checks;
        detail = "the fake says " + CORE::CString( HealthToString( health ) );
        return health;
    }
};

/*-------------------------------------------------------------------------*/

/** Records the events of an updater: their names in order, the terminal ones, and whether any came on another thread */
class CEventRecorder : public CORE::CObserver
{
    public:

    CORE::CString::StringVector names;
    UInt32 terminals;
    UInt32 wrongThread;
    TThreadId ownerThread;
    TE::SJobData lastJob;
    UInt32 checkVerdicts;

    CEventRecorder( void ) : CORE::CObserver(), names(), terminals( 0 ), wrongThread( 0 ), ownerThread( MT::GetCurrentThreadID() ), lastJob(), checkVerdicts( 0 ) {}

    virtual ~CEventRecorder() { UnsubscribeAllFromObserver(); }

    void Clear( void )
    {
        names.clear();
        terminals = 0;
        wrongThread = 0;
        checkVerdicts = 0;
    }

    static CORE::CString ShortName( const CORE::CEvent& eventId )
    {
        CORE::CString name = eventId.GetName();
        const CORE::CString prefix = "GUCEF::PATCHER::CProductUpdaterEvents::";
        if ( !name.StartsWith( prefix ) )
            return CORE::CString::Empty;
        name = name.CutChars( prefix.Length(), true );
        if ( name.EndsWith( "Event" ) )
            name = name.CutChars( 5, false );
        return name;
    }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        const CORE::CString name = ShortName( eventId );
        if ( name.IsNULLOrEmpty() )
            return;
        names.push_back( name );
        if ( MT::GetCurrentThreadID() != ownerThread )
            ++wrongThread;
        if ( TE::UpdateCompletedEvent == eventId || TE::UpdateFailedEvent == eventId || TE::UpdateCancelledEvent == eventId )
        {
            ++terminals;
            if ( GUCEF_NULL != eventData )
                lastJob = static_cast< TE::TJobData* >( eventData )->GetData();
        }
        if ( TE::CheckCompletedEvent == eventId )
            ++checkVerdicts;
    }

    bool Has( const CORE::CString& name ) const
    {
        for ( size_t i=0; i<names.size(); ++i )
            if ( names[ i ] == name )
                return true;
        return false;
    }

    UInt32 Count( const CORE::CString& name ) const
    {
        UInt32 count = 0;
        for ( size_t i=0; i<names.size(); ++i )
            if ( names[ i ] == name )
                ++count;
        return count;
    }

    /** One job: UpdateStarted first, the terminal event last and only once */
    bool IsOneJob( const CORE::CString& terminal ) const
    {
        return !names.empty() && "UpdateStarted" == names.front() && terminal == names.back() && 1 == terminals &&
               1 == Count( "UpdateStarted" );
    }
};

/*-------------------------------------------------------------------------*/

/** An install, its updater on a pulse generator of its own, the fakes and the release sources */
class CUpdaterRig
{
    public:

    CORE::PulseGeneratorPtr pulse;
    CORE::CString product;
    CScratchInstall install;
    CProductUpdater updater;
    CEventRecorder recorder;
    CTargetControlFake target;
    CProbeFake probe;
    GUCEF::vector< CTestReleaseSource* > sources;
    CProductUpdaterSettings settings;

    CUpdaterRig( const CORE::CString& name, const CORE::CString& productName = "updater.test", CApplyJournal::TMode mode = CApplyJournal::MODE_IN_PLACE )
        : pulse( CORE::CPulseGenerator::CreateSharedObj() )
        , product( productName )
        , install( name )
        , updater( pulse )
        , recorder()
        , target()
        , probe()
        , sources()
        , settings()
    {
        settings.installRoot = install.GetRoot();
        settings.applyMode = mode;
        settings.cpuThreadPoolName = "patcher.test.cpu";
        settings.ioThreadPoolName = "patcher.test.io";
        settings.jobThreadPoolName = "patcher.test.job";
        settings.freeSpaceMarginBytes = 0;
        settings.retryPolicy.SetMaxAttempts( 2 );
        settings.retryPolicy.SetBackoffInitialMs( 2 );
        settings.retryPolicy.SetBackoffMaxMs( 5 );
        settings.healthTimeoutMs = 10000;
        settings.healthPollIntervalMs = 1;
        updater.SetSettings( settings );
        updater.SetTargetControl( &target );
        updater.SetHealthProbe( &probe );
        recorder.SubscribeTo( &updater );
    }

    ~CUpdaterRig()
    {
        recorder.UnsubscribeAllFromObserver();
        for ( size_t i=0; i<sources.size(); ++i )
            GUCEF_DELETE sources[ i ];
    }

    void Apply( void )
    {
        updater.SetSettings( settings );
    }

    /** A new source that holds the release, which becomes the only source */
    CTestReleaseSource& Publish( UInt64 sequence, const TReleaseFileVector& files )
    {
        CTestReleaseSource* source = GUCEF_NEW CTestReleaseSource( "U" + CORE::ToString( sequence ) );
        sources.push_back( source );
        source->Publish( MakeRelease( product, Channel, sequence, files ), files );
        settings.sources.clear();
        settings.sources.push_back( source->GetPrefix() );
        Apply();
        return *source;
    }

    void Drain( void )
    {
        for ( UInt32 i=0; i<100000 && updater.HasMail(); ++i )
            pulse->ForceDirectPulse();
    }

    bool Await( const CORE::CFutureResult& future, UInt64 timeoutMs = 300000 )
    {
        const UInt64 start = NowMs();
        while ( !future.IsReady() )
        {
            pulse->ForceDirectPulse();
            if ( NowMs() - start > timeoutMs )
                return false;
            MT::ThreadDelay( 2 );
        }
        // the future ends after the job ended
        while ( updater.IsBusy() && NowMs() - start < timeoutMs )
            MT::ThreadDelay( 1 );
        Drain();
        return true;
    }

    TU::SJobResult Update( void )
    {
        recorder.Clear();
        TU::SJobResult result;
        updater.Update( result );
        Drain();
        return result;
    }

    CORE::CString ContentDir( void ) const
    {
        return CApplyJournal::MODE_SIDE_BY_SIDE == settings.applyMode ? "current" : "";
    }

    bool InstallIs( const TReleaseFileVector& files, CORE::CString& error ) const
    {
        const SDiskTree tree = install.Snapshot( ContentDir() );
        const SDiskTree expected = ExpectedTree( files );
        if ( tree == expected )
            return true;
        error = tree.Difference( expected );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdaterTest: the install differs: " << error );
        return false;
    }

    CInstallState State( void ) const
    {
        CInstallStateStore store( install.GetRoot(), JsonCodec );
        CInstallState state;
        CInstallStateStore::TLoadSource source = CInstallStateStore::LOADED_NONE;
        store.Load( state, source );
        return state;
    }
};

/*-------------------------------------------------------------------------*/

static TReleaseFileVector
ReleaseOne( void )
{
    TReleaseFileVector files;
    files.push_back( SReleaseFile( "a.txt", "alpha" ) );
    files.push_back( SReleaseFile( "bin/app", "#!/bin/sh\necho app 1\n", true ) );
    files.push_back( SReleaseFile( "data/keep.pak", "kept as it is" ) );
    files.push_back( SReleaseFile( "data/change.pak", "version one of the data" ) );
    files.push_back( SReleaseFile( "data/remove.pak", "removed in two" ) );
    files.push_back( SReleaseFile( "data/move_src.pak", "this content moves" ) );
    files.push_back( SReleaseFile( "empty.dat", "" ) );
    files.push_back( SReleaseFile( "caf\xC3\xA9/men\xC3\xBC \xE2\x82\xAC.txt", "pri\xC3\xA8re \xE2\x82\xAC" ) );
    return files;
}

/*-------------------------------------------------------------------------*/

static TReleaseFileVector
ReleaseTwo( void )
{
    TReleaseFileVector files;
    files.push_back( SReleaseFile( "a.txt", "alpha" ) );
    files.push_back( SReleaseFile( "bin/app", "#!/bin/sh\necho app 1\n", true ) );
    files.push_back( SReleaseFile( "data/keep.pak", "kept as it is" ) );
    files.push_back( SReleaseFile( "data/change.pak", "version two of the data, longer" ) );
    files.push_back( SReleaseFile( "data/moved/dst.pak", "this content moves" ) );
    files.push_back( SReleaseFile( "new.txt", "added in two" ) );
    files.push_back( SReleaseFile( "empty.dat", "" ) );
    files.push_back( SReleaseFile( "caf\xC3\xA9/men\xC3\xBC \xE2\x82\xAC.txt", "pri\xC3\xA8re \xE2\x82\xAC" ) );
    return files;
}

/*-------------------------------------------------------------------------*/

static TReleaseFileVector
ReleaseThree( void )
{
    TReleaseFileVector files = ReleaseTwo();
    files[ 0 ].content = "alpha three";
    files.push_back( SReleaseFile( "three.txt", "added in three" ) );
    return files;
}

/*-------------------------------------------------------------------------*/

static bool
IsOutcome( const TU::SJobResult& result, TE::TOutcome outcome )
{
    if ( outcome == result.outcome )
        return true;
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdaterTest: the outcome is " << TE::OutcomeToString( result.outcome ) << " instead of " <<
        TE::OutcomeToString( outcome ) << " (" << result.error << ")" );
    return false;
}

/*-------------------------------------------------------------------------*/

void
PerformProductUpdaterTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ProductUpdater" );

    if ( !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ProductUpdaterTest: there is no JSON codec, the updater tests are skipped" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "the bad sequences of the install state: rules and round trip" )
    try
    {
        CInstallState state;
        state.product = "p";
        state.channel = "c";
        state.sequence = 3;
        state.version = "3";
        state.manifestSha256 = Sha256Hex( "m3" );
        ASSERT_FALSE( state.RecordBadSequence( "p", "c", 3 ) );
        ASSERT_FALSE( state.RecordBadSequence( "p", "c", 2 ) );
        ASSERT_TRUE( state.RecordBadSequence( "p", "c", 5 ) );
        ASSERT_TRUE( state.RecordBadSequence( "p", "c", 7 ) );
        ASSERT_TRUE( state.RecordBadSequence( "q", "c", 9 ) );
        ASSERT_TRUE( state.IsSequenceBad( 5 ) && state.IsSequenceBad( "p", "c", 7 ) && !state.IsSequenceBad( 6 ) );
        ASSERT_TRUE( state.IsSequenceBad( "q", "c", 9 ) && !state.IsSequenceBad( "p", "c", 9 ) );
        ASSERT_TRUE( state.IsValid() );

        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( ToBytes( state, JsonCodec, bytes ) );
        CInstallState back;
        ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), JsonCodec, back ) );
        ASSERT_TRUE( back == state );
        ASSERT_TRUE( back.IsSequenceBad( 7 ) );

        // a sequence at least as high as a bad one is accepted: the bad ones below it are forgotten
        ASSERT_TRUE( state.RecordAcceptedSequence( "p", "c", 5 ) );
        ASSERT_FALSE( state.IsSequenceBad( 5 ) );
        ASSERT_TRUE( state.IsSequenceBad( 7 ) );
        ASSERT_TRUE( state.ClearBadSequence( "p", "c", 7 ) );
        ASSERT_FALSE( state.ClearBadSequence( "p", "c", 7 ) );
        ASSERT_TRUE( 1 == state.GetBadSequences().size() );

        // a state without bad sequences is written as before
        CInstallState plain;
        CORE::CDataNode root;
        CORE::CDataNodeSerializableSettings serializeSettings;
        ASSERT_TRUE( plain.Serialize( root, serializeSettings ) );
        ASSERT_TRUE( GUCEF_NULL == root.FindChild( "badSequences" ) );

        // a bad sequence of 0 or twice is refused when read
        CORE::CDataNode badRoot;
        ASSERT_TRUE( state.Serialize( badRoot, serializeSettings ) );
        CORE::CDataNode* list = badRoot.FindChild( "badSequences" );
        ASSERT_TRUE( GUCEF_NULL != list && list->GetNrOfDirectChildNodes() > 0 );
        CORE::CDataNode twice( badRoot );
        CORE::CDataNode* twiceList = twice.FindChild( "badSequences" );
        twiceList->AddChild( *( *twiceList->ConstBegin() ) );
        ASSERT_FALSE( back.Deserialize( twice, serializeSettings ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the settings are written and read back as configuration" )
    try
    {
        CProductUpdaterSettings settings;
        settings.product = "prod";
        settings.channel = "beta";
        settings.installRoot = "install/prod";
        settings.sources.push_back( "release/prod" );
        settings.sources.push_back( "mirror/prod" );
        settings.applyMode = CApplyJournal::MODE_SIDE_BY_SIDE;
        settings.keepVersions = 5;
        settings.maxParallelFiles = 9;
        settings.chunkSize = 65536;
        settings.bandwidthLimitBytesPerSecond = 123456789;
        settings.retryPolicy.SetMaxAttempts( 7 );
        settings.retryPolicy.SetJitterPercent( 33 );
        settings.healthTimeoutMs = 4321;
        settings.manualHealthDecision = true;
        settings.deselectedOptionalComponents.insert( "hd-textures" );
        settings.excludeStoreOwnedComponents = true;
        settings.excludedComponents.insert( "engine" );
        settings.excludedComponents.insert( "movies" );
        CORE::CDataNode config;
        ASSERT_TRUE( settings.SaveConfig( config ) );
        CProductUpdaterSettings back;
        ASSERT_TRUE( back.LoadConfig( config ) );
        ASSERT_TRUE( "prod" == back.product && "beta" == back.channel && "install/prod" == back.installRoot );
        ASSERT_TRUE( 2 == back.sources.size() && "mirror/prod" == back.sources[ 1 ] );
        ASSERT_TRUE( CApplyJournal::MODE_SIDE_BY_SIDE == back.applyMode );
        ASSERT_TRUE( 5 == back.keepVersions && 9 == back.maxParallelFiles && 65536 == back.chunkSize );
        ASSERT_TRUE( 123456789 == back.bandwidthLimitBytesPerSecond );
        ASSERT_TRUE( settings.retryPolicy == back.retryPolicy );
        ASSERT_TRUE( 4321 == back.healthTimeoutMs && back.manualHealthDecision );
        ASSERT_TRUE( 1 == back.deselectedOptionalComponents.size() );
        ASSERT_TRUE( back.excludeStoreOwnedComponents && 2 == back.excludedComponents.size() && back.excludedComponents.count( "movies" ) > 0 );
        ASSERT_FALSE( CProductUpdaterSettings().excludeStoreOwnedComponents || !CProductUpdaterSettings().excludedComponents.empty() );
        CORE::CDataNode wrong;
        wrong.SetAttribute( "applyMode", "sideways" );
        ASSERT_FALSE( back.LoadConfig( wrong ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a fresh install, an update with added, changed, removed and moved files, then up to date" )
    try
    {
        CUpdaterRig rig( "UpdFresh" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );

        TU::SJobResult result = rig.Update();
        ASSERT_TRUE( result.success );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
        ASSERT_TRUE( 1 == rig.State().sequence && 8 == rig.State().GetFiles().size() );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) );
        ASSERT_TRUE( rig.recorder.Has( "CheckStarted" ) && rig.recorder.Has( "CheckCompleted" ) && rig.recorder.Has( "PlanReady" ) );
        ASSERT_TRUE( 8 == rig.recorder.Count( "BlobVerified" ) && 8 == rig.recorder.Count( "BlobStarted" ) );
        ASSERT_TRUE( 8 == rig.recorder.Count( "LocalFileNotFound" ) );
        ASSERT_TRUE( rig.recorder.Has( "ApplyStarted" ) && rig.recorder.Has( "ApplyCompleted" ) && rig.recorder.Has( "UpdateProgress" ) );
        ASSERT_TRUE( 8 == rig.recorder.Count( "FileReplaced" ) );
        ASSERT_TRUE( "stop,start" == rig.target.Calls() );
        ASSERT_TRUE( rig.install.FileExists( ".patch/" + TU::InstalledManifestFileName ) );
        ASSERT_FALSE( rig.install.FileExists( ".patch/" + TU::TargetManifestFileName ) );
        ASSERT_TRUE( 0 == rig.recorder.wrongThread );

        rig.target.Clear();
        rig.Publish( 2, ReleaseTwo() );
        result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        ASSERT_TRUE( 1 == CountOperations( result.plan, TP::OPERATION_MOVE ) );
        ASSERT_TRUE( 1 == CountOperations( result.plan, TP::OPERATION_DELETE ) );
        ASSERT_TRUE( 2 == CountOperations( result.plan, TP::OPERATION_FETCH ) );
        ASSERT_TRUE( 2 == result.transfer.filesFetched );
        ASSERT_TRUE( 1 == result.installedSequence && 2 == result.targetSequence );
        ASSERT_TRUE( 2 == rig.State().sequence );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) );
        ASSERT_TRUE( rig.recorder.Has( "LocalFileIsOk" ) );
        ASSERT_TRUE( "stop,start" == rig.target.Calls() );
        // the stamps of the commit are trusted: nothing is rehashed by the next check
        rig.target.Clear();
        result = rig.Update();
        ASSERT_TRUE( result.success );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_UP_TO_DATE ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) );
        ASSERT_TRUE( rig.target.Calls().IsNULLOrEmpty() );

        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Check( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_UP_TO_DATE ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) && 1 == rig.recorder.checkVerdicts );

        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Plan( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_UP_TO_DATE ) );
        TU::SJobResult recovered;
        ASSERT_TRUE( rig.updater.Recover( recovered ) );
        ASSERT_TRUE( IsOutcome( recovered, TE::OUTCOME_NOTHING_TO_RECOVER ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "verify finds the damage, repair brings back only what differs" )
    try
    {
        CUpdaterRig rig( "UpdRepair" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );
        ASSERT_TRUE( rig.Update().success );

        TU::SJobResult result;
        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Verify( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_VERIFIED_INTACT ) );
        ASSERT_TRUE( result.damagedFiles.empty() );
        ASSERT_TRUE( 8 == result.scan.filesHashed );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) && 8 == rig.recorder.Count( "LocalFileIsOk" ) );

        // other bytes of the same size, and a file that is gone
        ASSERT_TRUE( rig.install.WriteFile( "data/change.pak", "VERSION ONE OF THE DATA" ) );
        ASSERT_TRUE( CORE::DeleteFile( rig.install.DiskPath( "a.txt" ) ) );
        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Verify( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_VERIFIED_DAMAGED ) );
        ASSERT_TRUE( 2 == result.damagedFiles.size() );
        ASSERT_TRUE( 1 == rig.recorder.Count( "LocalFileHashMismatch" ) && 1 == rig.recorder.Count( "LocalFileNotFound" ) );
        ASSERT_FALSE( rig.install.FileExists( "a.txt" ) );

        rig.target.Clear();
        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Repair( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_REPAIRED ) );
        ASSERT_TRUE( 2 == result.transfer.filesFetched );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
        ASSERT_TRUE( "stop,start" == rig.target.Calls() );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) );
        ASSERT_TRUE( rig.updater.Verify( result ) );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_VERIFIED_INTACT ) );

        // repair works from the kept manifest when the source is gone
        rig.settings.sources.clear();
        rig.Apply();
        ASSERT_TRUE( rig.updater.Verify( result ) );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_VERIFIED_INTACT ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an unhealthy release is rolled back with the target restarted and is not tried again until a higher one" )
    try
    {
        CUpdaterRig rig( "UpdHealth" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );
        ASSERT_TRUE( rig.Update().success );

        rig.target.Clear();
        rig.probe.health = IUpdateHealthProbe::HEALTH_UNHEALTHY;
        rig.Publish( 2, ReleaseTwo() );
        TU::SJobResult result = rig.Update();
        ASSERT_FALSE( result.success );
        ASSERT_FALSE( result.cancelled );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_ROLLED_BACK ) );
        ASSERT_TRUE( "stop,start,stop,start" == rig.target.Calls() );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
        ASSERT_TRUE( 1 == rig.State().sequence );
        ASSERT_TRUE( rig.State().IsSequenceBad( 2 ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) && rig.recorder.Has( "RolledBack" ) );
        ASSERT_TRUE( TE::OUTCOME_ROLLED_BACK == rig.recorder.lastJob.outcome );

        // the same sequence again: not tried
        rig.target.Clear();
        rig.probe.health = IUpdateHealthProbe::HEALTH_HEALTHY;
        result = rig.Update();
        ASSERT_TRUE( result.success );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_SEQUENCE_KNOWN_BAD ) );
        ASSERT_TRUE( rig.target.Calls().IsNULLOrEmpty() );
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );

        // a higher one is
        rig.Publish( 3, ReleaseThree() );
        result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( rig.InstallIs( ReleaseThree(), error ) );
        ASSERT_FALSE( rig.State().IsSequenceBad( 2 ) );
        ASSERT_TRUE( 3 == rig.State().sequence );

        // a target that does not start after the apply is a failed release too
        rig.Publish( 4, ReleaseTwo() );
        rig.target.Clear();
        rig.target.failStart = true;
        result = rig.Update();
        ASSERT_FALSE( result.success );
        ASSERT_TRUE( rig.InstallIs( ReleaseThree(), error ) );
        ASSERT_TRUE( rig.State().IsSequenceBad( 4 ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an apply that crashes at any step is finished or undone by Recover() of a new updater" )
    try
    {
        UInt32 crashes = 0;
        for ( UInt32 steps=1; steps<60; ++steps )
        {
            CUpdaterRig rig( "UpdCrash" );
            ASSERT_TRUE( rig.install.IsMounted() );
            rig.Publish( 1, ReleaseOne() );
            ASSERT_TRUE( rig.Update().success );
            rig.Publish( 2, ReleaseTwo() );
            rig.updater.SetTestApplyCrashAfterSteps( steps );
            TU::SJobResult crashed = rig.Update();
            ASSERT_TRUE( 1 == rig.recorder.terminals );
            if ( crashed.success )
            {
                // the apply is shorter than this many steps: every step was covered
                CORE::CString error;
                ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
                break;
            }
            ++crashes;

            // what a refused job says while a journal is there
            CProductUpdater blocked( rig.pulse );
            blocked.SetSettings( rig.settings );
            TU::SJobResult refused;
            if ( rig.install.FileExists( ".patch/journal.json" ) )
            {
                ASSERT_FALSE( blocked.Prepare( refused ) );
            }

            CProductUpdater restarted( rig.pulse );
            restarted.SetSettings( rig.settings );
            restarted.SetTargetControl( &rig.target );
            restarted.SetHealthProbe( &rig.probe );
            TU::SJobResult recovered;
            ASSERT_TRUE( restarted.Recover( recovered ) );
            CORE::CString error;
            const bool isTwo = rig.InstallIs( ReleaseTwo(), error );
            const bool isOne = !isTwo && rig.InstallIs( ReleaseOne(), error );
            ASSERT_TRUE( isOne || isTwo );
            ASSERT_TRUE( ( isTwo ? 2 : 1 ) == rig.State().sequence );
            ASSERT_FALSE( rig.install.FileExists( ".patch/journal.json" ) );

            TU::SJobResult finished;
            ASSERT_TRUE( restarted.Update( finished ) );
            ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
            ASSERT_TRUE( 2 == rig.State().sequence );
            while ( restarted.HasMail() || blocked.HasMail() )
                rig.pulse->ForceDirectPulse();
        }
        ASSERT_TRUE( crashes >= 5 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a store-owned component that is left out of the install is never planned, written or counted as a conflict" )
    try
    {
        CUpdaterRig rig( "UpdLeftOut" );
        ASSERT_TRUE( rig.install.IsMounted() );
        TReleaseFileVector files = ReleaseOne();
        CReleaseManifest manifest = MakeRelease( rig.product, Channel, 1, files );
        CReleaseComponent& store = AddComponent( manifest, "storeowned", CReleaseComponent::OwnershipStore );
        store.files.push_back( MakeEntry( "store/game.bin", "the store's bytes" ) );
        files.push_back( SReleaseFile( "store/game.bin", "the store's bytes" ) );
        CTestReleaseSource source( "LeftOut" );
        ASSERT_TRUE( source.Publish( manifest, files ) );

        // the store has its own bytes there: they differ from the release and must stay as they are
        ASSERT_TRUE( rig.install.WriteFile( "store/game.bin", "other bytes of a store" ) );
        rig.settings.sources.push_back( source.GetPrefix() );
        rig.settings.excludeStoreOwnedComponents = true;
        rig.Apply();
        TU::SJobResult result = rig.Update();
        ASSERT_TRUE( result.success );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_FALSE( result.plan.HasConflicts() );
        for ( size_t i=0; i<result.plan.operations.size(); ++i )
            ASSERT_FALSE( result.plan.operations[ i ].path.StartsWith( "store/" ) );
        CORE::CString content;
        ASSERT_TRUE( rig.install.ReadFile( "store/game.bin", content ) && "other bytes of a store" == content );
        const CInstallState installed = rig.State();
        ASSERT_TRUE( 1 == installed.sequence && rig.install.FileExists( "bin/app" ) );
        ASSERT_TRUE( GUCEF_NULL == installed.FindFile( "store/game.bin" ) );

        // the same by name, for the components that a store reports as its own
        CUpdaterRig named( "UpdLeftOutName" );
        ASSERT_TRUE( named.install.IsMounted() );
        CReleaseManifest manifestTwo = MakeRelease( named.product, Channel, 1, ReleaseOne() );
        CReleaseComponent& other = AddComponent( manifestTwo, "launcher-extra", CReleaseComponent::OwnershipLauncher );
        other.files.push_back( MakeEntry( "extra/a.txt", "extra" ) );
        TReleaseFileVector served = ReleaseOne();
        served.push_back( SReleaseFile( "extra/a.txt", "extra" ) );
        CTestReleaseSource sourceTwo( "LeftOutName" );
        ASSERT_TRUE( sourceTwo.Publish( manifestTwo, served ) );
        named.settings.sources.push_back( sourceTwo.GetPrefix() );
        named.settings.excludedComponents.insert( "launcher-extra" );
        named.Apply();
        result = named.Update();
        ASSERT_TRUE( result.success );
        ASSERT_FALSE( named.install.FileExists( "extra/a.txt" ) );
        ASSERT_TRUE( named.install.FileExists( "bin/app" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "every job ends in exactly one terminal event, whichever phase fails" )
    try
    {
        // check: no source, and a source without a manifest
        {
            CUpdaterRig rig( "UpdFailCheck" );
            ASSERT_TRUE( rig.install.IsMounted() );
            TU::SJobResult result = rig.Update();
            ASSERT_FALSE( result.success );
            ASSERT_TRUE( TE::PHASE_CHECK == result.phase );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) && rig.recorder.Has( "CheckFailed" ) );
            CTestReleaseSource empty( "Empty" );
            rig.settings.sources.push_back( empty.GetPrefix() );
            rig.Apply();
            result = rig.Update();
            ASSERT_FALSE( result.success );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) && rig.recorder.Has( "CheckFailed" ) );
        }
        // plan: a store-owned file of a store-managed install differs
        {
            CUpdaterRig rig( "UpdFailPlan" );
            ASSERT_TRUE( rig.install.IsMounted() );
            TReleaseFileVector files = ReleaseOne();
            CReleaseManifest manifest = MakeRelease( rig.product, Channel, 1, files );
            CReleaseComponent& store = AddComponent( manifest, "storeowned", CReleaseComponent::OwnershipStore );
            store.files.push_back( MakeEntry( "store/game.bin", "the store's bytes" ) );
            CTestReleaseSource source( "Store" );
            files.push_back( SReleaseFile( "store/game.bin", "the store's bytes" ) );
            ASSERT_TRUE( source.Publish( manifest, files ) );
            ASSERT_TRUE( rig.install.WriteFile( "store/game.bin", "other bytes of a store" ) );
            rig.settings.sources.push_back( source.GetPrefix() );
            rig.settings.protectStoreOwnedComponents = true;
            rig.Apply();
            TU::SJobResult result = rig.Update();
            ASSERT_FALSE( result.success );
            ASSERT_TRUE( TE::PHASE_PLAN == result.phase );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) && rig.recorder.Has( "PlanReady" ) );
            ASSERT_TRUE( rig.target.Calls().IsNULLOrEmpty() );
        }
        // transfer: the source serves bad bytes
        {
            CUpdaterRig rig( "UpdFailTransfer" );
            ASSERT_TRUE( rig.install.IsMounted() );
            TReleaseFileVector files = ReleaseOne();
            CTestReleaseSource source( "Bad" );
            TReleaseFileVector served = files;
            served[ 3 ].content = "VERSION ONE OF THE DATA";
            ASSERT_TRUE( source.Publish( MakeRelease( rig.product, Channel, 1, files ), served ) );
            rig.settings.sources.push_back( source.GetPrefix() );
            rig.Apply();
            TU::SJobResult result = rig.Update();
            ASSERT_FALSE( result.success );
            ASSERT_TRUE( TE::PHASE_TRANSFER == result.phase );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) && rig.recorder.Has( "BlobFailed" ) && rig.recorder.Has( "SourceDemoted" ) );
            ASSERT_TRUE( 0 == CountFiles( rig.install.DiskPath( "" ) ) - CountFiles( rig.install.DiskPath( ".patch" ) ) );
            ASSERT_FALSE( rig.updater.GetSourceHealth().empty() );
            ASSERT_TRUE( rig.updater.GetSourceHealth()[ 0 ].verificationFailures > 0 );
        }
        // apply: the target does not stop
        {
            CUpdaterRig rig( "UpdFailApply" );
            ASSERT_TRUE( rig.install.IsMounted() );
            rig.Publish( 1, ReleaseOne() );
            ASSERT_TRUE( rig.Update().success );
            rig.Publish( 2, ReleaseTwo() );
            rig.target.Clear();
            rig.target.failStop = true;
            TU::SJobResult result = rig.Update();
            ASSERT_FALSE( result.success );
            ASSERT_TRUE( TE::PHASE_APPLY == result.phase );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) );
            ASSERT_TRUE( "stop" == rig.target.Calls() );
            CORE::CString error;
            ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
            ASSERT_FALSE( rig.State().IsSequenceBad( 2 ) );
            // the stage stays: the next try converges on it
            rig.target.failStop = false;
            result = rig.Update();
            ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
            ASSERT_TRUE( 0 == result.transfer.filesFetched && 2 == result.transfer.filesAlreadyStaged );
        }
        // a second job while one runs is refused without events
        {
            CUpdaterRig rig( "UpdBusy" );
            ASSERT_TRUE( rig.install.IsMounted() );
            rig.Publish( 1, ReleaseOne() );
            rig.probe.health = IUpdateHealthProbe::HEALTH_PENDING;
            rig.settings.healthTimeoutMs = 300;
            rig.Apply();
            rig.recorder.Clear();
            CORE::CFutureResult future = rig.updater.UpdateAsync();
            const UInt64 start = NowMs();
            while ( !rig.updater.IsBusy() && NowMs() - start < 1000 )
                MT::ThreadDelay( 1 );
            TU::SJobResult refused;
            if ( rig.updater.IsBusy() )
            {
                ASSERT_FALSE( rig.updater.Check( refused ) );
                CORE::CFutureResult second = rig.updater.CheckAsync();
                ASSERT_TRUE( second.IsReady() && second.HasNoFuture() );
            }
            ASSERT_TRUE( rig.Await( future ) );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateFailed" ) );
            ASSERT_TRUE( TE::OUTCOME_ROLLED_BACK == rig.updater.GetLastResult().outcome );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a job cancelled in any phase ends in one UpdateCancelled and leaves the install as it was" )
    try
    {
        const TE::TPhase phases[] = { TE::PHASE_CHECK, TE::PHASE_SCAN, TE::PHASE_PLAN, TE::PHASE_TRANSFER, TE::PHASE_APPLY, TE::PHASE_HEALTH };
        for ( UInt32 p=0; p<sizeof( phases ) / sizeof( phases[ 0 ] ); ++p )
        {
            CUpdaterRig rig( "UpdCancel" );
            ASSERT_TRUE( rig.install.IsMounted() );
            rig.Publish( 1, ReleaseOne() );
            ASSERT_TRUE( rig.Update().success );
            rig.Publish( 2, ReleaseTwo() );
            if ( TE::PHASE_HEALTH == phases[ p ] )
                rig.probe.health = IUpdateHealthProbe::HEALTH_PENDING;
            rig.updater.SetTestCancelAtPhase( phases[ p ] );
            TU::SJobResult result = rig.Update();
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdaterTest: cancelled at " << TE::PhaseToString( phases[ p ] ) << ": " << TE::OutcomeToString( result.outcome ) );
            ASSERT_FALSE( result.success );
            ASSERT_TRUE( result.cancelled );
            ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_CANCELLED ) );
            ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCancelled" ) );
            ASSERT_TRUE( 0 == rig.recorder.Count( "UpdateFailed" ) + rig.recorder.Count( "UpdateCompleted" ) );
            CORE::CString error;
            ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
            ASSERT_TRUE( 1 == rig.State().sequence );
            ASSERT_FALSE( rig.State().IsSequenceBad( 2 ) );
            ASSERT_FALSE( rig.install.FileExists( ".patch/journal.json" ) );

            rig.updater.SetTestCancelAtPhase( TE::PHASE_IDLE );
            rig.probe.health = IUpdateHealthProbe::HEALTH_HEALTHY;
            result = rig.Update();
            ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
            ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        }

        // a cancellation requested on the future of an async job
        CUpdaterRig rig( "UpdCancelFuture" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );
        rig.probe.health = IUpdateHealthProbe::HEALTH_PENDING;
        rig.settings.healthTimeoutMs = 0;
        rig.Apply();
        rig.recorder.Clear();
        CORE::CFutureResult future = rig.updater.UpdateAsync();
        const UInt64 start = NowMs();
        while ( rig.updater.GetProgress().phase != TE::PHASE_HEALTH && NowMs() - start < 60000 )
        {
            rig.pulse->ForceDirectPulse();
            MT::ThreadDelay( 1 );
        }
        ASSERT_TRUE( future.RequestCancellation() || future.IsReady() );
        ASSERT_TRUE( rig.Await( future ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCancelled" ) );
        ASSERT_TRUE( rig.updater.GetLastResult().cancelled );
        ASSERT_TRUE( 0 == rig.State().sequence );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "events reach observers on the pulse thread while the async job runs on a pool thread" )
    try
    {
        CUpdaterRig rig( "UpdThreads" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );
        rig.recorder.Clear();
        CORE::CFutureResult future = rig.updater.UpdateAsync();
        ASSERT_TRUE( future.HasAFuture() );
        ASSERT_TRUE( rig.Await( future ) );
        ASSERT_TRUE( rig.updater.GetLastResult().success );
        ASSERT_TRUE( IsOutcome( rig.updater.GetLastResult(), TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) );
        ASSERT_TRUE( rig.recorder.names.size() > 20 );
        ASSERT_TRUE( 0 == rig.recorder.wrongThread );
        ASSERT_TRUE( rig.target.thread != MT::GetCurrentThreadID() );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the sync and the async form of a job give the same result" )
    try
    {
        CUpdaterRig sync( "UpdSync" );
        CUpdaterRig async( "UpdAsync" );
        ASSERT_TRUE( sync.install.IsMounted() && async.install.IsMounted() );
        sync.Publish( 1, ReleaseOne() );
        async.Publish( 1, ReleaseOne() );
        ASSERT_TRUE( sync.Update().success );
        ASSERT_TRUE( async.Await( async.updater.UpdateAsync() ) );
        sync.Publish( 2, ReleaseTwo() );
        async.Publish( 2, ReleaseTwo() );

        const TU::SJobResult a = sync.Update();
        async.recorder.Clear();
        ASSERT_TRUE( async.Await( async.updater.UpdateAsync() ) );
        const TU::SJobResult b = async.updater.GetLastResult();
        ASSERT_TRUE( a.success && b.success && a.outcome == b.outcome );
        ASSERT_TRUE( a.plan.totals == b.plan.totals );
        ASSERT_TRUE( a.transfer.filesFetched == b.transfer.filesFetched );
        ASSERT_TRUE( sync.install.Snapshot() == async.install.Snapshot() );
        const CInstallState sa = sync.State();
        const CInstallState sb = async.State();
        ASSERT_TRUE( sa.sequence == sb.sequence && sa.manifestSha256 == sb.manifestSha256 && sa.GetFiles().size() == sb.GetFiles().size() );
        for ( CInstallState::TFileRecordMap::const_iterator i = sa.GetFiles().begin(); i != sa.GetFiles().end(); ++i )
            ASSERT_TRUE( GUCEF_NULL != sb.FindFile( (*i).first ) && sb.FindFile( (*i).first )->sha256 == (*i).second.sha256 );
        ASSERT_TRUE( sync.recorder.names.size() > 0 && async.recorder.IsOneJob( "UpdateCompleted" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "two updaters on two products run at once and share nothing" )
    try
    {
        CUpdaterRig first( "UpdTwoA", "product.alpha" );
        CUpdaterRig second( "UpdTwoB", "product.beta" );
        ASSERT_TRUE( first.install.IsMounted() && second.install.IsMounted() );
        TReleaseFileVector alpha = ReleaseOne();
        TReleaseFileVector beta = ReleaseTwo();
        for ( UInt32 i=0; i<200; ++i )
        {
            alpha.push_back( SReleaseFile( "many/a" + CORE::ToString( i ) + ".dat", MakePattern( 500 + i, i + 3 ) ) );
            beta.push_back( SReleaseFile( "many/b" + CORE::ToString( i ) + ".dat", MakePattern( 700 + i, i + 9 ) ) );
        }
        first.Publish( 1, alpha );
        second.Publish( 1, beta );
        CORE::CFutureResult a = first.updater.UpdateAsync();
        CORE::CFutureResult b = second.updater.UpdateAsync();
        const UInt64 start = NowMs();
        while ( ( !a.IsReady() || !b.IsReady() ) && NowMs() - start < 300000 )
        {
            first.pulse->ForceDirectPulse();
            second.pulse->ForceDirectPulse();
            MT::ThreadDelay( 2 );
        }
        ASSERT_TRUE( first.Await( a ) && second.Await( b ) );
        ASSERT_TRUE( IsOutcome( first.updater.GetLastResult(), TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( IsOutcome( second.updater.GetLastResult(), TE::OUTCOME_COMMITTED ) );
        CORE::CString error;
        ASSERT_TRUE( first.InstallIs( alpha, error ) && second.InstallIs( beta, error ) );
        ASSERT_TRUE( "product.alpha" == first.State().product && "product.beta" == second.State().product );
        ASSERT_TRUE( first.recorder.IsOneJob( "UpdateCompleted" ) && second.recorder.IsOneJob( "UpdateCompleted" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "prepare while the target runs, apply later: on the same updater and on a new one" )
    try
    {
        CUpdaterRig rig( "UpdPhases" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );
        ASSERT_TRUE( rig.Update().success );

        rig.Publish( 2, ReleaseTwo() );
        rig.target.Clear();
        TU::SJobResult result;
        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Prepare( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_PREPARED ) );
        ASSERT_TRUE( rig.recorder.IsOneJob( "UpdateCompleted" ) );
        ASSERT_TRUE( rig.target.Calls().IsNULLOrEmpty() );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
        ASSERT_TRUE( rig.install.DirExists( ".patch/stage/2" ) );
        UInt64 prepared = 0;
        ASSERT_TRUE( rig.updater.HasPreparedRelease( &prepared ) && 2 == prepared );

        rig.recorder.Clear();
        ASSERT_TRUE( rig.updater.Apply( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( "stop,start" == rig.target.Calls() );
        ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        ASSERT_FALSE( rig.updater.HasPreparedRelease() );
        ASSERT_FALSE( rig.recorder.Has( "PlanReady" ) );

        // prepared by one updater, applied by another: the stage converges, nothing is fetched twice
        rig.Publish( 3, ReleaseThree() );
        ASSERT_TRUE( rig.updater.Prepare( result ) );
        const UInt32 fetched = result.transfer.filesFetched;
        ASSERT_TRUE( fetched > 0 );
        CProductUpdater other( rig.pulse );
        other.SetSettings( rig.settings );
        other.SetTargetControl( &rig.target );
        ASSERT_TRUE( other.Apply( result ) );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( 0 == result.transfer.filesFetched && fetched == result.transfer.filesAlreadyStaged );
        ASSERT_TRUE( rig.InstallIs( ReleaseThree(), error ) );
        while ( other.HasMail() )
            rig.pulse->ForceDirectPulse();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "with a manual health decision the caller commits or rolls back" )
    try
    {
        CUpdaterRig rig( "UpdManual" );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.settings.manualHealthDecision = true;
        rig.Publish( 1, ReleaseOne() );
        TU::SJobResult result = rig.Update();
        ASSERT_TRUE( result.success );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_AWAITING_DECISION ) );
        ASSERT_TRUE( rig.install.FileExists( ".patch/journal.json" ) );
        ASSERT_FALSE( rig.updater.Update( result ) );       // an apply awaits a decision
        rig.Drain();
        ASSERT_TRUE( rig.updater.Commit( result ) );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( 1 == rig.State().sequence );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
        ASSERT_FALSE( rig.updater.Commit( result ) );       // nothing awaits a decision

        rig.Publish( 2, ReleaseTwo() );
        result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_AWAITING_DECISION ) );
        ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        rig.target.Clear();
        ASSERT_TRUE( rig.updater.Rollback( result ) );
        rig.Drain();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_ROLLED_BACK ) );
        ASSERT_TRUE( "stop,start" == rig.target.Calls() );
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );
        ASSERT_TRUE( rig.State().IsSequenceBad( 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "side by side: install, update, and an unhealthy release rolled back" )
    try
    {
        CUpdaterRig rig( "UpdSideBySide", "updater.sbs", CApplyJournal::MODE_SIDE_BY_SIDE );
        ASSERT_TRUE( rig.install.IsMounted() );
        rig.Publish( 1, ReleaseOne() );
        TU::SJobResult result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( ReleaseOne(), error ) );

        rig.Publish( 2, ReleaseTwo() );
        result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        ASSERT_TRUE( rig.install.DirExists( "versions/1" ) );

        rig.probe.health = IUpdateHealthProbe::HEALTH_UNHEALTHY;
        rig.Publish( 3, ReleaseThree() );
        rig.target.Clear();
        result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_ROLLED_BACK ) );
        ASSERT_TRUE( "stop,start,stop,start" == rig.target.Calls() );
        ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        ASSERT_TRUE( rig.State().IsSequenceBad( 3 ) );

        // a repair side by side
        rig.probe.health = IUpdateHealthProbe::HEALTH_HEALTHY;
        ASSERT_TRUE( rig.install.WriteFile( "current/new.txt", "ADDED IN TWO" ) );
        ASSERT_TRUE( rig.updater.Repair( result ) );
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_REPAIRED ) );
        ASSERT_TRUE( rig.InstallIs( ReleaseTwo(), error ) );
        ASSERT_FALSE( rig.install.DirExists( "versions/2" ) );
        rig.Drain();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "an update of 5,000 files runs end to end within a generous time" )
    try
    {
        CUpdaterRig rig( "UpdScale" );
        ASSERT_TRUE( rig.install.IsMounted() );
        TReleaseFileVector one;
        for ( UInt32 i=0; i<5000; ++i )
            one.push_back( SReleaseFile( "d" + CORE::ToString( i % 50 ) + "/f" + CORE::ToString( i ) + ".dat", "scale " + CORE::ToString( i ) + MakePattern( i % 300, i + 1 ) ) );
        TReleaseFileVector two;
        for ( UInt32 i=100; i<5000; ++i )
        {
            SReleaseFile file = one[ i ];
            if ( 0 == i % 10 )
                file.content = file.content + " changed";
            two.push_back( file );
        }
        for ( UInt32 i=0; i<100; ++i )
            two.push_back( SReleaseFile( "added/n" + CORE::ToString( i ) + ".dat", "added " + CORE::ToString( i ) ) );

        const UInt64 start = NowMs();
        rig.Publish( 1, one );
        TU::SJobResult result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        rig.Publish( 2, two );
        result = rig.Update();
        ASSERT_TRUE( IsOutcome( result, TE::OUTCOME_COMMITTED ) );
        const UInt64 elapsed = NowMs() - start;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ProductUpdaterTest: 5,000 files installed and updated in " << elapsed << " ms" );
        ASSERT_TRUE( elapsed < 300000 );
        ASSERT_TRUE( 100 == CountOperations( result.plan, TP::OPERATION_DELETE ) );
        ASSERT_TRUE( 590 == CountOperations( result.plan, TP::OPERATION_FETCH ) );
        ASSERT_TRUE( 0 == result.scan.filesHashed );
        CORE::CString error;
        ASSERT_TRUE( rig.InstallIs( two, error ) );
        ASSERT_TRUE( 5000 == rig.State().GetFiles().size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
