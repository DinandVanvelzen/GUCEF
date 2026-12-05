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

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSCANNER_H
#include "gucefPATCHER_CInstallScanner.h"
#define GUCEF_PATCHER_CINSTALLSCANNER_H
#endif /* GUCEF_PATCHER_CINSTALLSCANNER_H ? */

#ifndef GUCEF_PATCHER_CTRANSFERSTAGE_H
#include "gucefPATCHER_CTransferStage.h"
#define GUCEF_PATCHER_CTRANSFERSTAGE_H
#endif /* GUCEF_PATCHER_CTRANSFERSTAGE_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#include "TestPatcherUtils.h"
#include "TestScratchInstall.h"
#include "TestReleaseSource.h"
#include "TestTransferStage.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CReleasePlanner TP;

static const char* Product = "transfer.test";
static const char* Channel = "live";
static const UInt64 Sequence = 7;

/*-------------------------------------------------------------------------*/

static UInt64
NowMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

static TReleaseFileVector
MakeFiles( UInt32 count, const CORE::CString& tag, UInt32 extraBytes = 0 )
{
    TReleaseFileVector files;
    for ( UInt32 i=0; i<count; ++i )
    {
        const CORE::CString content = tag + " file " + CORE::ToString( i ) + MakePattern( extraBytes, i + 1 );
        files.push_back( SReleaseFile( "dir" + CORE::ToString( i % 3 ) + "/file" + CORE::ToString( i ) + ".dat", content ) );
    }
    return files;
}

/*-------------------------------------------------------------------------*/

/** The same paths with other bytes of the same size: a source that serves bad data */
static TReleaseFileVector
Corrupt( const TReleaseFileVector& files )
{
    TReleaseFileVector corrupt = files;
    for ( size_t i=0; i<corrupt.size(); ++i )
    {
        CORE::CString& content = corrupt[ i ].content;
        if ( content.ByteSize() > 1 )
            content = CORE::CString( content.C_String() + 1 ) + "#";
        else
            content = "#";
    }
    return corrupt;
}

/*-------------------------------------------------------------------------*/

/** An install, release sources and the plan from the install to the release */
class CTransferRig
{
    public:

    CScratchInstall install;
    GUCEF::vector< CTestReleaseSource* > sources;
    TReleaseFileVector files;
    CReleaseManifest manifest;
    CInstallState state;
    TP::SPlan plan;
    CApplyJournal::TMode mode;

    CTransferRig( const CORE::CString& name, const TReleaseFileVector& releaseFiles, CApplyJournal::TMode applyMode = CApplyJournal::MODE_IN_PLACE )
        : install( name ), sources(), files( releaseFiles ), manifest( MakeRelease( Product, Channel, Sequence, releaseFiles ) ), state(), plan(), mode( applyMode )
    {
    }

    ~CTransferRig()
    {
        for ( size_t i=0; i<sources.size(); ++i )
            GUCEF_DELETE sources[ i ];
    }

    /** A source of the release that serves the given bytes for its files */
    bool AddSource( const TReleaseFileVector& served )
    {
        CTestReleaseSource* source = GUCEF_NEW CTestReleaseSource( "T" + CORE::ToString( (UInt32) sources.size() ) );
        sources.push_back( source );
        return source->IsMounted() && source->Publish( manifest, served );
    }

    CORE::CString::StringVector Prefixes( void ) const
    {
        CORE::CString::StringVector prefixes;
        for ( size_t i=0; i<sources.size(); ++i )
            prefixes.push_back( sources[ i ]->GetPrefix() );
        return prefixes;
    }

    bool MakePlan( void )
    {
        CInstallScanner scanner;
        TP::TScanResultVector scan;
        if ( !scanner.Scan( CApplyTransaction::GetContentRoot( install.GetRoot(), mode ), state, scan ) )
            return false;
        TP::SPolicy policy;
        TP::TKnownDigestMap known;
        return TP::Plan( manifest, state, scan, policy, known, plan ) && !plan.HasConflicts();
    }

    CORE::CString StageRelative( void ) const
    {
        return ".patch/stage/" + CORE::ToString( Sequence );
    }

    CTransferStage::SSettings Settings( UInt32 parallel = 4 ) const
    {
        CTransferStage::SSettings settings;
        settings.threadPoolName = "patcher.test.io";
        settings.threads = 4;
        settings.maxParallelFiles = parallel;
        settings.retryPolicy.SetMaxAttempts( 3 );
        settings.retryPolicy.SetBackoffInitialMs( 5 );
        settings.retryPolicy.SetBackoffMaxMs( 20 );
        settings.freeSpaceMarginBytes = 0;
        return settings;
    }

    void Setup( CTransferStage& stage, UInt32 parallel = 4 ) const
    {
        stage.SetSettings( Settings( parallel ) );
        stage.SetSources( Prefixes() );
    }

    bool Run( CTransferStage& stage )
    {
        return stage.Run( plan, install.GetRoot(), Sequence, mode );
    }

    /** Whether the stage holds exactly the given files with the given bytes */
    bool StageHolds( const TReleaseFileVector& expected, CORE::CString& error ) const
    {
        for ( size_t i=0; i<expected.size(); ++i )
        {
            CORE::CString content;
            if ( !install.ReadFile( StageRelative() + '/' + expected[ i ].path, content ) )
            {
                error = "the stage has no " + expected[ i ].path;
                return false;
            }
            if ( content != expected[ i ].content )
            {
                error = "the staged " + expected[ i ].path + " has other bytes";
                return false;
            }
        }
        const UInt32 count = CountFiles( install.DiskPath( StageRelative() ) );
        if ( count != expected.size() )
        {
            error = "the stage has " + CORE::ToString( count ) + " files instead of " + CORE::ToString( (UInt32) expected.size() );
            return false;
        }
        return true;
    }

    bool HasPartFiles( void ) const
    {
        return HasFileWithSuffix( install.DiskPath( ".patch" ), CTransferStage::PartSuffix );
    }
};

/*-------------------------------------------------------------------------*/

/** Records what a transfer tells and acts on it */
class CTransferListener : public IUpdateStageListener
{
    public:

    CTransferStage* stage;
    UInt32 cancelAfterVerified;
    UInt32 pauseAfterVerified;
    UInt32 resumeAfterTicks;
    UInt32 verified;
    UInt32 started;
    UInt32 failed;
    UInt32 demoted;
    UInt32 retries;
    UInt32 ticksWhilePaused;
    UInt32 startedWhilePaused;
    bool paused;

    CTransferListener( void ) : stage( GUCEF_NULL ), cancelAfterVerified( 0 ), pauseAfterVerified( 0 ), resumeAfterTicks( 0 ), verified( 0 ),
                                started( 0 ), failed( 0 ), demoted( 0 ), retries( 0 ), ticksWhilePaused( 0 ), startedWhilePaused( 0 ), paused( false ) {}

    virtual void OnStageFileEvent( const SFileEvent& fileEvent ) GUCEF_VIRTUAL_OVERRIDE
    {
        switch ( fileEvent.kind )
        {
            case FILE_TRANSFER_STARTED:
            {
                ++started;
                if ( paused )
                    ++startedWhilePaused;
                break;
            }
            case FILE_TRANSFER_VERIFIED:
            case FILE_TRANSFER_ALREADY_STAGED:
            {
                ++verified;
                if ( cancelAfterVerified > 0 && verified == cancelAfterVerified )
                    stage->RequestCancellation();
                if ( pauseAfterVerified > 0 && verified == pauseAfterVerified )
                {
                    stage->Pause();
                    paused = true;
                }
                break;
            }
            case FILE_TRANSFER_FAILED:      { ++failed; break; }
            case SOURCE_DEMOTED:            { ++demoted; break; }
            case FILE_TRANSFER_RETRY:       { ++retries; break; }
            default:                        { break; }
        }
    }

    virtual void OnStageProgress( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( paused && ++ticksWhilePaused >= resumeAfterTicks )
        {
            paused = false;
            stage->Resume();
        }
    }
};

/*-------------------------------------------------------------------------*/

class CStageCancel : public CCancellingReadHook::ICancel
{
    public:
    CTransferStage* stage;
    CStageCancel( void ) : stage( GUCEF_NULL ) {}
    virtual void Cancel( void ) GUCEF_VIRTUAL_OVERRIDE { stage->RequestCancellation(); }
};

/*-------------------------------------------------------------------------*/

void
PerformTransferStageTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "TransferStage" );

    GUCEF_TESTFW_TESTCASE( "the files of a plan are staged verified, with nothing partial left" )
    try
    {
        TReleaseFileVector files = MakeFiles( 12, "happy", 100 );
        files.push_back( SReleaseFile( "empty.txt", "" ) );
        files.push_back( SReleaseFile( "bin/tool", "#!/bin/sh\necho tool\n", true ) );
        files.push_back( SReleaseFile( "caf\xC3\xA9/\xE2\x82\xAC na\xC3\xAFve.dat", "pri\xC3\xA8re \xE2\x82\xAC" ) );
        CTransferRig rig( "TransferHappy", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );
        ASSERT_TRUE( 15 == CountOperations( rig.plan, TP::OPERATION_FETCH ) );

        CTransferStage stage;
        rig.Setup( stage );
        CTransferListener listener;
        listener.stage = &stage;
        stage.SetListener( &listener );
        ASSERT_TRUE( rig.Run( stage ) );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_FALSE( rig.HasPartFiles() );
        const CTransferStage::SProgress progress = stage.GetProgress();
        ASSERT_TRUE( 15 == progress.filesFetched && 15 == progress.filesDone && 0 == progress.filesFailed );
        ASSERT_TRUE( progress.bytesTotal == progress.bytesDone );
        ASSERT_TRUE( progress.freeSpaceKnown );
        ASSERT_TRUE( 15 == listener.started && 15 == listener.verified );
        ASSERT_TRUE( 15 == stage.GetSourceHealth()[ 0 ].filesServed );

        // the stage is what the apply transaction takes
        CApplyTransaction transaction;
        ASSERT_TRUE( transaction.Begin( rig.plan, rig.manifest, rig.state, rig.install.GetRoot(), CORE::CString::Empty ) );
        ASSERT_TRUE( transaction.Rollback() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an interrupted transfer resumes: what was verified in the stage is not fetched again" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 20, "resume", 2000 );
        CTransferRig rig( "TransferResume", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        UInt32 firstRun = 0;
        {
            CTransferStage stage;
            rig.Setup( stage, 1 );
            CTransferListener listener;
            listener.stage = &stage;
            listener.cancelAfterVerified = 8;
            stage.SetListener( &listener );
            ASSERT_FALSE( rig.Run( stage ) );
            ASSERT_TRUE( CTransferStage::FAILURE_CANCELLED == stage.GetFailure() );
            firstRun = stage.GetProgress().filesFetched;
            ASSERT_TRUE( firstRun >= 8 && firstRun < 20 );
            ASSERT_FALSE( rig.HasPartFiles() );
        }

        // what a crash leaves: a partial file and a file of another plan
        ASSERT_TRUE( rig.install.WriteFile( rig.StageRelative() + "/" + files[ 15 ].path + CTransferStage::PartSuffix, "half" ) );
        ASSERT_TRUE( rig.install.WriteFile( rig.StageRelative() + "/stale/other.dat", "stale" ) );

        CTransferStage stage;
        rig.Setup( stage );
        CFailingReadHook counter( 0, CORE::CString::Empty );
        stage.SetReadHook( &counter );
        ASSERT_TRUE( rig.Run( stage ) );
        const CTransferStage::SProgress progress = stage.GetProgress();
        ASSERT_TRUE( firstRun == progress.filesAlreadyStaged );
        ASSERT_TRUE( 20 - firstRun == progress.filesFetched );
        ASSERT_TRUE( 20 - firstRun == counter.GetDistinctPaths() );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_FALSE( rig.HasPartFiles() );

        // a staged file whose bytes were changed is staged anew
        ASSERT_TRUE( rig.install.WriteFile( rig.StageRelative() + "/" + files[ 3 ].path, Corrupt( files )[ 3 ].content ) );
        CTransferStage third;
        rig.Setup( third );
        ASSERT_TRUE( rig.Run( third ) );
        ASSERT_TRUE( 1 == third.GetProgress().filesFetched && 19 == third.GetProgress().filesAlreadyStaged );
        ASSERT_TRUE( rig.StageHolds( files, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a source that serves bad bytes is demoted and the next source serves the file" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 10, "failover", 50 );
        CTransferRig rig( "TransferFailover", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( Corrupt( files ) ) );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        rig.Setup( stage, 1 );
        CTransferListener listener;
        listener.stage = &stage;
        stage.SetListener( &listener );
        ASSERT_TRUE( rig.Run( stage ) );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_FALSE( rig.HasPartFiles() );

        const CTransferStage::TSourceHealthVector health = stage.GetSourceHealth();
        ASSERT_TRUE( 2 == health.size() );
        // one file at a time: once demoted the bad source is asked last, so it fails once
        ASSERT_TRUE( 1 == health[ 0 ].verificationFailures );
        ASSERT_TRUE( health[ 0 ].IsDemoted( NowMs() ) );
        ASSERT_TRUE( 0 == health[ 0 ].filesServed );
        ASSERT_TRUE( 10 == health[ 1 ].filesServed );
        ASSERT_FALSE( health[ 1 ].IsDemoted( NowMs() ) );
        ASSERT_TRUE( 1 == listener.demoted );
        ASSERT_TRUE( 1 == stage.GetProgress().verificationFailures );

        // the health is kept: a new run with the known health asks the good source first
        CTransferStage next;
        rig.Setup( next, 1 );
        next.SetSourceHealth( health );
        ASSERT_TRUE( CORE::DeleteFile( rig.install.DiskPath( rig.StageRelative() + "/" + files[ 0 ].path ) ) );
        ASSERT_TRUE( rig.Run( next ) );
        ASSERT_TRUE( 1 == next.GetSourceHealth()[ 0 ].verificationFailures );
        ASSERT_TRUE( 11 == next.GetSourceHealth()[ 1 ].filesServed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "when every source is bad the transfer fails cleanly: nothing unverified in the stage" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 6, "allbad", 300 );
        CTransferRig rig( "TransferAllBad", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        TReleaseFileVector served = files;
        served[ 2 ] = Corrupt( files )[ 2 ];
        ASSERT_TRUE( rig.AddSource( served ) );
        ASSERT_TRUE( rig.AddSource( served ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        rig.Setup( stage, 1 );
        CTransferListener listener;
        listener.stage = &stage;
        stage.SetListener( &listener );
        ASSERT_FALSE( rig.Run( stage ) );
        ASSERT_TRUE( CTransferStage::FAILURE_FILES_FAILED == stage.GetFailure() );
        ASSERT_TRUE( 1 == stage.GetFailedFiles().size() );
        ASSERT_TRUE( files[ 2 ].path == stage.GetFailedFiles()[ 0 ].path );
        ASSERT_TRUE( 1 == listener.failed );
        ASSERT_FALSE( rig.HasPartFiles() );
        ASSERT_FALSE( rig.install.FileExists( rig.StageRelative() + "/" + files[ 2 ].path ) );
        // three rounds over two sources
        ASSERT_TRUE( 6 == stage.GetProgress().verificationFailures );
        ASSERT_TRUE( 2 == listener.retries );

        // what was staged is verified content only
        for ( size_t i=0; i<files.size(); ++i )
        {
            CORE::CString content;
            if ( rig.install.ReadFile( rig.StageRelative() + "/" + files[ i ].path, content ) )
                ASSERT_TRUE( content == files[ i ].content );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "read errors are retried with backoff until the source serves the file" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 3, "transient", 5000 );
        CTransferRig rig( "TransferRetry", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        CTransferStage::SSettings settings = rig.Settings( 1 );
        settings.retryPolicy.SetMaxAttempts( 5 );
        stage.SetSettings( settings );
        stage.SetSources( rig.Prefixes() );
        CFailingReadHook hook( 3, rig.sources[ 0 ]->GetPrefix() );
        stage.SetReadHook( &hook );
        ASSERT_TRUE( rig.Run( stage ) );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_TRUE( 3 == hook.GetFailed() );
        ASSERT_TRUE( 3 == stage.GetProgress().transientFailures );
        ASSERT_TRUE( 3 == stage.GetProgress().retries );
        ASSERT_TRUE( 3 == stage.GetSourceHealth()[ 0 ].transientFailures );
        ASSERT_TRUE( 0 == stage.GetSourceHealth()[ 0 ].consecutiveFailures );

        // more errors than rounds: the file fails
        CTransferRig other( "TransferRetryFail", files );
        ASSERT_TRUE( other.AddSource( files ) );
        ASSERT_TRUE( other.MakePlan() );
        CTransferStage failing;
        settings.retryPolicy.SetMaxAttempts( 2 );
        failing.SetSettings( settings );
        failing.SetSources( other.Prefixes() );
        CFailingReadHook always( 1000, CORE::CString::Empty );
        failing.SetReadHook( &always );
        ASSERT_FALSE( other.Run( failing ) );
        ASSERT_TRUE( CTransferStage::FAILURE_FILES_FAILED == failing.GetFailure() );
        ASSERT_FALSE( other.HasPartFiles() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the wait between the rounds is the backoff of the retry policy: doubled, capped, without jitter exact" )
    try
    {
        // the policy is the one formula: 60, 120, then capped at 120
        CORE::CJobRetryPolicy policy;
        policy.SetBackoffInitialMs( 60 );
        policy.SetBackoffMaxMs( 120 );
        policy.SetJitterPercent( 0 );
        ASSERT_TRUE( 60 == policy.GetBackoffMs( 1 ) && 120 == policy.GetBackoffMs( 2 ) && 120 == policy.GetBackoffMs( 3 ) );

        const TReleaseFileVector files = MakeFiles( 1, "backoff", 3000 );
        CTransferRig rig( "TransferBackoff", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        CTransferStage::SSettings settings = rig.Settings( 1 );
        settings.retryPolicy = policy;
        settings.retryPolicy.SetMaxAttempts( 5 );
        stage.SetSettings( settings );
        stage.SetSources( rig.Prefixes() );
        CFailingReadHook hook( 3, rig.sources[ 0 ]->GetPrefix() );
        stage.SetReadHook( &hook );
        const UInt64 begin = NowMs();
        ASSERT_TRUE( rig.Run( stage ) );
        const UInt64 elapsed = NowMs() - begin;
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_TRUE( 3 == hook.GetFailed() && 3 == stage.GetProgress().retries );
        // three waits of 60, 120 and 120 milliseconds: nothing shorter, and nowhere near a doubling without the cap
        ASSERT_TRUE( elapsed >= 295 );
        ASSERT_TRUE( elapsed < 5000 );

        // with jitter the waits stay within the spread of the policy
        CORE::CJobRetryPolicy jittered = policy;
        jittered.SetJitterPercent( 50 );
        for ( UInt32 attempt=1; attempt<=4; ++attempt )
        {
            const UInt64 value = policy.GetBackoffMs( attempt );
            const UInt64 spread = jittered.GetBackoffMs( attempt );
            ASSERT_TRUE( spread >= value / 2 && spread <= value + value / 2 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a cancellation at any point leaves no partial file" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 24, "cancel", 20000 );
        CTransferRig rig( "TransferCancel", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTestRandom random( 4242 );
        for ( UInt32 round=0; round<8; ++round )
        {
            CORE::DeleteDir( rig.install.DiskPath( ".patch" ), true );
            CTransferStage stage;
            CTransferStage::SSettings settings = rig.Settings( 4 );
            settings.chunkSize = 4096;
            stage.SetSettings( settings );
            stage.SetSources( rig.Prefixes() );
            CStageCancel cancel;
            cancel.stage = &stage;
            CCancellingReadHook hook( 1 + random.Below( 100 ), &cancel );
            stage.SetReadHook( &hook );
            ASSERT_FALSE( rig.Run( stage ) );
            ASSERT_TRUE( CTransferStage::FAILURE_CANCELLED == stage.GetFailure() );
            ASSERT_TRUE( stage.GetProgress().cancelled );
            ASSERT_FALSE( rig.HasPartFiles() );
            // whatever is in the stage is verified
            for ( size_t i=0; i<files.size(); ++i )
            {
                CORE::CString content;
                if ( rig.install.ReadFile( rig.StageRelative() + "/" + files[ i ].path, content ) )
                    ASSERT_TRUE( content == files[ i ].content );
            }
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "content several paths need is fetched once; content the install has is copied locally" )
    try
    {
        TReleaseFileVector files;
        for ( UInt32 i=0; i<5; ++i )
            files.push_back( SReleaseFile( "same/copy" + CORE::ToString( i ) + ".dat", "the same bytes in five places" ) );
        files.push_back( SReleaseFile( "unique.dat", "only once" ) );
        files.push_back( SReleaseFile( "moved/local.dat", "the install has these bytes" ) );
        CTransferRig rig( "TransferDedupe", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.install.WriteFile( "old/local.dat", "the install has these bytes" ) );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );
        ASSERT_TRUE( 2 == CountOperations( rig.plan, TP::OPERATION_FETCH ) );
        ASSERT_TRUE( 5 == CountOperations( rig.plan, TP::OPERATION_LOCAL_COPY ) );

        CTransferStage stage;
        rig.Setup( stage );
        CFailingReadHook counter( 0, CORE::CString::Empty );
        stage.SetReadHook( &counter );
        ASSERT_TRUE( rig.Run( stage ) );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_TRUE( 2 == stage.GetProgress().filesFetched );
        ASSERT_TRUE( 5 == stage.GetProgress().filesCopiedLocally );
        ASSERT_TRUE( 2 == counter.GetDistinctPaths() );

        // a local copy whose source changed is fetched instead
        ASSERT_TRUE( rig.install.WriteFile( "old/local.dat", "the install has other bytes" ) );
        CORE::DeleteDir( rig.install.DiskPath( ".patch" ), true );
        CTransferStage again;
        rig.Setup( again );
        ASSERT_TRUE( rig.Run( again ) );
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_TRUE( 3 == again.GetProgress().filesFetched );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the bandwidth cap holds the transfer to its rate" )
    try
    {
        TReleaseFileVector files;
        const CORE::CString megabyte = MakePattern( 1024 * 1024, 5 );
        for ( UInt32 i=0; i<3; ++i )
            files.push_back( SReleaseFile( "big" + CORE::ToString( i ) + ".bin", CORE::ToString( i ) + megabyte ) );
        CTransferRig rig( "TransferBandwidth", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        CTransferStage::SSettings settings = rig.Settings( 3 );
        settings.chunkSize = 64 * 1024;
        settings.bandwidthLimitBytesPerSecond = 2 * 1024 * 1024;
        stage.SetSettings( settings );
        stage.SetSources( rig.Prefixes() );
        const UInt64 start = NowMs();
        ASSERT_TRUE( rig.Run( stage ) );
        const UInt64 elapsed = NowMs() - start;
        // 3 MiB at 2 MiB/s less the first burst of one chunk: about 1.5 s
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransferStageTest: 3 MiB at 2 MiB/s took " << elapsed << " ms" );
        ASSERT_TRUE( elapsed >= 1250 );
        ASSERT_TRUE( elapsed <= 8000 );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "too little free space is refused before anything is written" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 4, "space", 10 );
        CTransferRig rig( "TransferSpace", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        CTransferStage::SSettings settings = rig.Settings();
        settings.freeSpaceMarginBytes = ( (UInt64) 1 ) << 62;
        stage.SetSettings( settings );
        stage.SetSources( rig.Prefixes() );
        ASSERT_FALSE( rig.Run( stage ) );
        ASSERT_TRUE( CTransferStage::FAILURE_NO_SPACE == stage.GetFailure() );
        ASSERT_TRUE( stage.GetProgress().freeSpaceKnown );
        ASSERT_TRUE( stage.GetProgress().requiredBytes > 0 );
        ASSERT_TRUE( 0 == CountFiles( rig.install.DiskPath( ".patch" ) ) );

        // the free space is what the VFS says for the stage of the install, which is not there yet: no probe file is made for it
        UInt64 freeAccordingToVfs = 0;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.GetFreeStorageSpace( rig.install.VfsPath( ".patch/stage" ), freeAccordingToVfs, true ) );
        const UInt64 freeAccordingToStage = stage.GetProgress().freeSpaceBytes;
        ASSERT_TRUE( freeAccordingToStage > 0 );
        const UInt64 difference = freeAccordingToStage > freeAccordingToVfs ? freeAccordingToStage - freeAccordingToVfs : freeAccordingToVfs - freeAccordingToStage;
        ASSERT_TRUE( difference < ( ( (UInt64) 256 ) << 20 ) );
        ASSERT_FALSE( rig.install.FileExists( ".patch/stage/.free-space-probe" ) );

        // room enough: the same transfer is accepted, and the stage holds the files only
        CTransferRig roomy( "TransferSpaceRoom", files );
        ASSERT_TRUE( roomy.AddSource( files ) );
        ASSERT_TRUE( roomy.MakePlan() );
        CTransferStage accepted;
        CTransferStage::SSettings roomySettings = roomy.Settings();
        roomySettings.freeSpaceMarginBytes = 1024;
        accepted.SetSettings( roomySettings );
        accepted.SetSources( roomy.Prefixes() );
        ASSERT_TRUE( roomy.Run( accepted ) );
        ASSERT_TRUE( accepted.GetProgress().freeSpaceKnown && accepted.GetProgress().freeSpaceBytes > 0 );
        CORE::CString roomyError;
        ASSERT_TRUE( roomy.StageHolds( files, roomyError ) );
        ASSERT_FALSE( roomy.install.FileExists( ".patch/stage/.free-space-probe" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "pause stops the admission of new files until resume" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 8, "pause", 10 );
        CTransferRig rig( "TransferPause", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        rig.Setup( stage, 1 );
        CTransferListener listener;
        listener.stage = &stage;
        listener.pauseAfterVerified = 3;
        listener.resumeAfterTicks = 3;
        stage.SetListener( &listener );
        ASSERT_TRUE( rig.Run( stage ) );
        ASSERT_TRUE( 0 == listener.startedWhilePaused );
        ASSERT_TRUE( listener.ticksWhilePaused >= 3 );
        ASSERT_TRUE( 8 == listener.verified );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "side by side the stage is the whole target tree" )
    try
    {
        TReleaseFileVector files = MakeFiles( 6, "sbs", 10 );
        CTransferRig rig( "TransferSideBySide", files, CApplyJournal::MODE_SIDE_BY_SIDE );
        ASSERT_TRUE( rig.install.IsMounted() );
        // the installed release has some of the files already
        for ( size_t i=0; i<3; ++i )
        {
            ASSERT_TRUE( rig.install.WriteFile( "current/" + files[ i ].path, files[ i ].content ) );
            rig.state.SetFile( MakeRecord( files[ i ].path, Sha256Hex( files[ i ].content ), "main", false, files[ i ].content.ByteSize() - 1 ) );
        }
        rig.state.product = Product;
        rig.state.channel = Channel;
        rig.state.sequence = 6;
        rig.state.manifestSha256 = Sha256Hex( "manifest 6" );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );
        ASSERT_TRUE( 3 == CountOperations( rig.plan, TP::OPERATION_KEEP ) );

        CTransferStage stage;
        rig.Setup( stage );
        CFailingReadHook counter( 0, CORE::CString::Empty );
        stage.SetReadHook( &counter );
        ASSERT_TRUE( rig.Run( stage ) );
        CORE::CString error;
        ASSERT_TRUE( rig.StageHolds( files, error ) );
        ASSERT_TRUE( 3 == stage.GetProgress().filesCopiedLocally && 3 == stage.GetProgress().filesFetched );
        ASSERT_TRUE( 3 == counter.GetDistinctPaths() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "a file of 64 MiB is staged with a buffer of the chunk size" )
    try
    {
        CTransferRig rig( "TransferLarge", TReleaseFileVector() );
        ASSERT_TRUE( rig.install.IsMounted() );
        CTestReleaseSource* source = GUCEF_NEW CTestReleaseSource( "Large" );
        rig.sources.push_back( source );
        ASSERT_TRUE( source->IsMounted() );
        const UInt64 size = 64 * 1024 * 1024;
        CORE::CString sha256;
        ASSERT_TRUE( WritePatternFile( source->Dir().DiskPath( "data/huge.pak" ), size, 11, sha256 ) );
        rig.manifest = MakeRelease( Product, Channel, Sequence, TReleaseFileVector() );
        CReleaseFileEntry entry = MakeEntry( "data/huge.pak", "x" );
        entry.size = size;
        entry.storedSize = size;
        entry.sha256 = sha256;
        entry.blob = sha256;
        rig.manifest.components[ 0 ].files.push_back( entry );
        ASSERT_TRUE( source->WriteDocuments( rig.manifest ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        rig.Setup( stage );
        ASSERT_TRUE( rig.Run( stage ) );
        ASSERT_TRUE( 1 == stage.GetProgress().filesFetched );
        ASSERT_TRUE( stage.GetProgress().peakChunkBufferBytes <= CTransferStage::DefaultChunkSize );
        ASSERT_TRUE( size == stage.GetProgress().bytesFromSources );
        ASSERT_TRUE( size == CORE::FileSize( rig.install.DiskPath( rig.StageRelative() + "/data/huge.pak" ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "20,000 small files are staged within a generous time" )
    try
    {
        const TReleaseFileVector files = MakeFiles( 20000, "scale" );
        CTransferRig rig( "TransferScale", files );
        ASSERT_TRUE( rig.install.IsMounted() );
        ASSERT_TRUE( rig.AddSource( files ) );
        ASSERT_TRUE( rig.MakePlan() );

        CTransferStage stage;
        rig.Setup( stage, 8 );
        const UInt64 start = NowMs();
        ASSERT_TRUE( rig.Run( stage ) );
        const UInt64 elapsed = NowMs() - start;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "TransferStageTest: 20,000 files staged in " << elapsed << " ms" );
        ASSERT_TRUE( elapsed < 180000 );
        ASSERT_TRUE( 20000 == stage.GetProgress().filesFetched );
        ASSERT_TRUE( 20000 == CountFiles( rig.install.DiskPath( rig.StageRelative() ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
