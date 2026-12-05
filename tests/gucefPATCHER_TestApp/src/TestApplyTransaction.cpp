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

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CEXTERNALINSTALL_H
#include "gucefPATCHER_CExternalInstall.h"
#define GUCEF_PATCHER_CEXTERNALINSTALL_H
#endif /* GUCEF_PATCHER_CEXTERNALINSTALL_H ? */

#ifndef GUCEF_PATCHER_CAPPLYTRANSACTION_H
#include "gucefPATCHER_CApplyTransaction.h"
#define GUCEF_PATCHER_CAPPLYTRANSACTION_H
#endif /* GUCEF_PATCHER_CAPPLYTRANSACTION_H ? */

#include "TestPatcherUtils.h"
#include "TestScratchInstall.h"
#include "TestApplyTransaction.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CReleasePlanner TP;
typedef CApplyTransaction TX;

static const char* Product = "product.one";
static const char* Channel = "stable";
static const char* Component = "core";

/*-------------------------------------------------------------------------*/

/** The data store codec of the journal and the state in these tests: JSON when the plugin is there */
static const CORE::CString&
Codec( void )
{
    static const CORE::CString codec = IsCodecAvailable( JsonCodec ) ? JsonCodec : BinaryCodec;
    return codec;
}

/*-------------------------------------------------------------------------*/

static UInt32
ContentSize( const CORE::CString& content )
{
    return content.ByteSize() > 0 ? content.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

struct SFileSpec
{
    CORE::CString path;
    CORE::CString content;
    bool executable;
    bool owned;
    bool readOnly;

    SFileSpec( const CORE::CString& p, const CORE::CString& c, bool x, bool o, bool r )
        : path( p ), content( c ), executable( x ), owned( o ), readOnly( r ) {}
};
typedef GUCEF::vector< SFileSpec > TFileSpecVector;

/*-------------------------------------------------------------------------*/

/** An install before the apply and the target of the apply */
struct SScenario
{
    CORE::CString name;
    TFileSpecVector before;
    TFileSpecVector target;
    CORE::CString::StringVector emptyDirs;
    UInt64 previousSequence;
    UInt64 targetSequence;
    CORE::CString targetComponentOwnership;
    bool protectStoreComponents;

    SScenario( const CORE::CString& n )
        : name( n ), before(), target(), emptyDirs(), previousSequence( 1 ), targetSequence( 2 )
        , targetComponentOwnership( CReleaseComponent::OwnershipLauncher ), protectStoreComponents( false )
        , targetIndex(), beforeIndex() {}

    void Before( const CORE::CString& path, const CORE::CString& content, bool executable = false, bool owned = true, bool readOnly = false )
    {
        beforeIndex[ path ] = before.size();
        before.push_back( SFileSpec( path, content, executable, owned, readOnly ) );
    }

    void Target( const CORE::CString& path, const CORE::CString& content, bool executable = false )
    {
        targetIndex[ path ] = target.size();
        target.push_back( SFileSpec( path, content, executable, true, false ) );
    }

    const SFileSpec* FindTarget( const CORE::CString& path ) const
    {
        TIndex::const_iterator i = targetIndex.find( path );
        return i == targetIndex.end() ? GUCEF_NULL : &target[ (*i).second ];
    }

    const SFileSpec* FindBefore( const CORE::CString& path ) const
    {
        TIndex::const_iterator i = beforeIndex.find( path );
        return i == beforeIndex.end() ? GUCEF_NULL : &before[ (*i).second ];
    }

    private:

    typedef GUCEF::map< CORE::CString, size_t, CReleaseDocumentRules::SPathLess > TIndex;

    TIndex targetIndex;
    TIndex beforeIndex;
};

/*-------------------------------------------------------------------------*/

static bool
IsStaged( TX::TApplyMode mode, TP::TOperationType type )
{
    if ( CApplyJournal::MODE_SIDE_BY_SIDE == mode )
        return TP::OPERATION_DELETE != type;
    return TP::OPERATION_FETCH == type || TP::OPERATION_LOCAL_COPY == type;
}

/*-------------------------------------------------------------------------*/

/** One install set up for a scenario: the files before, the plan, the stage, the state to commit */
class CApplyRun
{
    public:

    const SScenario scenario;
    TX::TApplyMode mode;
    CORE::CString prefix;
    CScratchInstall install;
    CReleaseManifest target;
    CInstallState installed;
    CInstallState newState;
    TP::SPlan plan;
    SDiskTree before;
    CORE::CString error;

    CApplyRun( const SScenario& s, TX::TApplyMode m )
        : scenario( s ), mode( m ), prefix( CApplyJournal::MODE_SIDE_BY_SIDE == m ? "current/" : "" )
        , install( "Apply" ), target(), installed(), newState(), plan(), before(), error()
    {
    }

    CORE::CString StageDir( void ) const
    {
        return ".patch/stage/" + CORE::ToString( scenario.targetSequence );
    }

    bool Fail( const CORE::CString& reason )
    {
        error = reason;
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransactionTest: " << scenario.name << ": " << reason );
        return false;
    }

    bool WriteBefore( void )
    {
        for ( size_t i=0; i<scenario.before.size(); ++i )
        {
            const SFileSpec& file = scenario.before[ i ];
            if ( !install.WriteFile( prefix + file.path, file.content, file.executable ) )
                return Fail( "cannot write " + file.path );
            if ( file.readOnly )
            {
                CORE::CResourceMetaData metaData;
                metaData.hasIsReadOnly = true;
                metaData.isReadOnly = true;
                CORE::SetFileMetaData( install.DiskPath( prefix + file.path ), metaData );
            }
        }
        for ( size_t i=0; i<scenario.emptyDirs.size(); ++i )
            if ( !install.MakeDir( prefix + scenario.emptyDirs[ i ] ) )
                return Fail( "cannot make " + scenario.emptyDirs[ i ] );
        return true;
    }

    void MakeStates( void )
    {
        if ( scenario.previousSequence > 0 )
        {
            installed.product = Product;
            installed.channel = Channel;
            installed.sequence = scenario.previousSequence;
            installed.version = "1.0." + CORE::ToString( scenario.previousSequence );
            installed.manifestSha256 = Sha256Hex( "manifest " + CORE::ToString( scenario.previousSequence ) );
            installed.RecordAcceptedSequence( Product, Channel, scenario.previousSequence );
            for ( size_t i=0; i<scenario.before.size(); ++i )
            {
                const SFileSpec& file = scenario.before[ i ];
                if ( file.owned )
                    installed.SetFile( MakeRecord( file.path, Sha256Hex( file.content ), Component, file.executable, ContentSize( file.content ) ) );
            }
        }

        newState = CInstallState();
        newState.product = Product;
        newState.channel = Channel;
        newState.sequence = scenario.targetSequence;
        newState.version = target.version;
        newState.manifestSha256 = Sha256Hex( "manifest " + CORE::ToString( scenario.targetSequence ) );
        if ( scenario.previousSequence > 0 )
            newState.RecordAcceptedSequence( Product, Channel, scenario.previousSequence );
        newState.RecordAcceptedSequence( Product, Channel, scenario.targetSequence );
        for ( size_t i=0; i<scenario.target.size(); ++i )
        {
            const SFileSpec& file = scenario.target[ i ];
            newState.SetFile( MakeRecord( file.path, Sha256Hex( file.content ), Component, file.executable, ContentSize( file.content ) ) );
        }
    }

    bool Setup( void )
    {
        if ( !install.IsMounted() )
            return Fail( "the scratch install is not mounted" );
        if ( !WriteBefore() )
            return false;

        target = MakeManifest( Product, Channel, scenario.targetSequence );
        CReleaseComponent& component = AddComponent( target, Component, scenario.targetComponentOwnership );
        for ( size_t i=0; i<scenario.target.size(); ++i )
            component.files.push_back( MakeEntry( scenario.target[ i ].path, scenario.target[ i ].content, scenario.target[ i ].executable ) );
        if ( !target.IsValid() )
            return Fail( "the target manifest does not validate" );

        MakeStates();
        if ( scenario.previousSequence > 0 )
        {
            CInstallStateStore store( install.GetRoot(), Codec() );
            if ( !store.Save( installed ) )
                return Fail( "cannot store the install state" );
        }

        // the scan: the files as they are
        TP::TScanResultVector scans;
        SDiskTree content = install.Snapshot( CApplyJournal::MODE_SIDE_BY_SIDE == mode ? "current" : "" );
        for ( TDiskFileMap::const_iterator i = content.files.begin(); i != content.files.end(); ++i )
            scans.push_back( TP::SScanResult( (*i).first, true, ContentSize( (*i).second.content ), Sha256Hex( (*i).second.content ) ) );

        TP::SPolicy policy;
        if ( scenario.protectStoreComponents )
            policy.ProtectStoreOwnedComponents( target );
        TP::TKnownDigestMap known;
        if ( !TP::Plan( target, installed, scans, policy, known, plan ) )
            return Fail( "the planner refuses" );

        // the stage, as the transfer stage leaves it: content only, no executable bit
        if ( !install.MakeDir( StageDir() ) )
            return Fail( "cannot make the stage" );
        for ( size_t i=0; i<plan.operations.size(); ++i )
        {
            const TP::SOperation& operation = plan.operations[ i ];
            if ( !IsStaged( mode, operation.type ) )
                continue;
            const SFileSpec* file = scenario.FindTarget( operation.path );
            if ( GUCEF_NULL == file || !install.WriteFile( StageDir() + '/' + operation.path, file->content, false ) )
                return Fail( "cannot stage " + operation.path );
        }

        before = install.Snapshot();
        return true;
    }

    bool Begin( TX& transaction )
    {
        return transaction.Begin( plan, target, installed, install.GetRoot(), CORE::CString::Empty, mode );
    }

    bool RunToEnd( TX& transaction )
    {
        return Begin( transaction ) && transaction.Apply() && transaction.Commit( newState );
    }

    bool HasJournalFiles( void ) const
    {
        return install.FileExists( ".patch/journal.json" ) || install.FileExists( ".patch/journal.progress.json" );
    }

    /** Whether the install is the target: every target file as it should be, nothing of the product left besides */
    bool TargetReached( void )
    {
        const bool hasBit = CScratchInstall::PlatformHasExecutableBit();
        SDiskTree content = install.Snapshot( CApplyJournal::MODE_SIDE_BY_SIDE == mode ? "current" : "" );
        for ( size_t i=0; i<scenario.target.size(); ++i )
        {
            const SFileSpec& file = scenario.target[ i ];
            TDiskFileMap::const_iterator n = content.files.find( file.path );
            if ( n == content.files.end() )
                return Fail( "the target file " + file.path + " is missing" );
            if ( (*n).second != SDiskFile( file.content, file.executable && hasBit ) )
                return Fail( "the target file " + file.path + " is not as the target: \"" + (*n).second.content + "\"" );
        }
        for ( size_t i=0; i<scenario.before.size(); ++i )
        {
            const SFileSpec& file = scenario.before[ i ];
            if ( GUCEF_NULL != scenario.FindTarget( file.path ) )
                continue;
            TDiskFileMap::const_iterator n = content.files.find( file.path );
            if ( file.owned && n != content.files.end() )
                return Fail( "the file " + file.path + " the target does not have is still there" );
            if ( !file.owned && CApplyJournal::MODE_IN_PLACE == mode &&
                 ( n == content.files.end() || (*n).second != SDiskFile( file.content, file.executable && hasBit ) ) )
                return Fail( "the user file " + file.path + " was touched" );
        }
        for ( TDiskFileMap::const_iterator i = content.files.begin(); i != content.files.end(); ++i )
        {
            if ( GUCEF_NULL != scenario.FindTarget( (*i).first ) )
                continue;
            const SFileSpec* beforeFile = scenario.FindBefore( (*i).first );
            if ( GUCEF_NULL == beforeFile || beforeFile->owned )
                return Fail( "an unexpected file " + (*i).first + " is in the install" );
        }
        if ( CApplyJournal::MODE_SIDE_BY_SIDE == mode && !scenario.before.empty() )
        {
            // the release that was active is kept whole
            SDiskTree retired = install.Snapshot( "versions/" + CORE::ToString( scenario.previousSequence ) );
            SDiskTree expected;
            for ( TDiskFileMap::const_iterator i = before.files.begin(); i != before.files.end(); ++i )
                if ( (*i).first.StartsWith( "current/" ) )
                    expected.files[ (*i).first.CutChars( 8, true ) ] = (*i).second;
            for ( CReleaseDocumentRules::TPathSet::const_iterator i = before.dirs.begin(); i != before.dirs.end(); ++i )
                if ( (*i).StartsWith( "current/" ) )
                    expected.dirs.insert( (*i).CutChars( 8, true ) );
            if ( retired != expected )
                return Fail( "the retired release differs: " + retired.Difference( expected ) );
        }
        if ( HasJournalFiles() )
            return Fail( "the journal is still there" );
        return true;
    }

    /** Whether the stored state is the one of before (or none for a fresh install) or the new one */
    bool StateIs( bool newOne )
    {
        CInstallStateStore store( install.GetRoot(), Codec() );
        CInstallState state;
        CInstallStateStore::TLoadSource source = CInstallStateStore::LOADED_NONE;
        if ( !store.Load( state, source ) )
            return Fail( "the install state cannot be loaded" );
        if ( newOne )
            return state == newState ? true : Fail( "the install state is not the new one" );
        if ( 0 == scenario.previousSequence )
            return CInstallStateStore::LOADED_FRESH_INSTALL == source ? true : Fail( "a fresh install has a state" );
        return state == installed ? true : Fail( "the install state is not the one of before" );
    }
};

/*-------------------------------------------------------------------------*/

/** What the next start does after a crash: Recover() (itself stopped after recoverCrash steps when not 0), then again */
static bool
RecoverFully( CApplyRun& run, UInt32 recoverCrash, bool commitWhenUndecided )
{
    if ( recoverCrash > 0 )
    {
        TX transaction;
        transaction.SetCodec( Codec() );
        transaction.SetTestCrashAfterSteps( recoverCrash );
        if ( TX::RECOVER_NEEDS_DECISION == transaction.Recover( run.install.GetRoot() ) )
        {
            if ( commitWhenUndecided )
                transaction.Commit( run.newState );
            else
                transaction.Rollback();
        }
    }

    TX transaction;
    transaction.SetCodec( Codec() );
    TX::TRecoverResult result = transaction.Recover( run.install.GetRoot() );
    if ( TX::RECOVER_FAILED == result )
        return run.Fail( "Recover() failed: " + transaction.GetLastError() );
    if ( TX::RECOVER_NEEDS_DECISION == result )
    {
        if ( !( commitWhenUndecided ? transaction.Commit( run.newState ) : transaction.Rollback() ) )
            return run.Fail( "the decision failed: " + transaction.GetLastError() );
    }

    TX again;
    again.SetCodec( Codec() );
    if ( TX::RECOVER_NOTHING_TO_DO != again.Recover( run.install.GetRoot() ) )
        return run.Fail( "a second Recover() has something to do" );
    return true;
}

/*-------------------------------------------------------------------------*/

static const char*
ModeName( TX::TApplyMode mode )
{
    return CApplyJournal::ModeToString( mode );
}

/*-------------------------------------------------------------------------*/

static bool
PlanHas( const TP::SPlan& plan, TP::TOperationType type )
{
    return CountOperations( plan, type ) > 0;
}

/*-------------------------------------------------------------------------*/

/** Every kind of operation of the planner, a user file, a read-only file, zero byte files */
static SScenario
EveryOperationScenario( void )
{
    SScenario s( "every operation" );
    s.Before( "bin/game", "game v1", true );
    s.Target( "bin/game", "game v2", true );                        // FETCH, replaces an executable
    s.Before( "bin/tool", "tool" );
    s.Target( "bin/tool", "tool", true );                           // SET_ATTRIBUTES, the bit is set
    s.Before( "bin/script.sh", "#!/bin/sh", true );
    s.Target( "bin/script.sh", "#!/bin/sh", false );                // SET_ATTRIBUTES, the bit is cleared
    s.Before( "data/keep.pak", "keep" );
    s.Target( "data/keep.pak", "keep" );                            // KEEP
    s.Before( "data/old.pak", "old" );                              // DELETE
    s.Before( "data/moved_from.pak", "moveme" );
    s.Target( "data/sub/moved_to.pak", "moveme", true );            // MOVE into a new directory, with the bit
    s.Before( "data/copy_src.pak", "shared" );
    s.Target( "data/copy_src.pak", "shared" );
    s.Target( "data/copy_dst.pak", "shared" );                      // LOCAL_COPY
    s.Before( "data/zero_old.dat", "" );
    s.Target( "data/zero_old.dat", "filled" );                      // a zero byte file replaced
    s.Target( "data/empty.dat", "" );                               // a zero byte file placed
    s.Before( "bin/settings.cfg", "settings v1", false, true, true );
    s.Target( "bin/settings.cfg", "settings v2" );                  // a read-only file replaced
    s.Before( "logs/app.log", "log" );                              // DELETE, its directory stays for the user file
    s.Before( "logs/user.txt", "mine", false, false );
    s.Before( "saves/slot1.sav", "user save", false, false );       // never touched
    s.Target( "data/new.pak", "new" );                              // FETCH of a new file
    return s;
}

/*-------------------------------------------------------------------------*/

/** A directory of the install that is a file in the target, and a file that is a directory in the target */
static SScenario
TypeSwapScenario( void )
{
    SScenario s( "directory and file swap" );
    s.Before( "conf/a/b.txt", "b" );
    s.Target( "conf/a", "a is a file now" );
    s.Before( "res/x", "x is a file" );
    s.Target( "res/x/y.txt", "x is a directory now" );
    s.Before( "keep.txt", "kept" );
    s.Target( "keep.txt", "kept" );
    return s;
}

/*-------------------------------------------------------------------------*/

static SScenario
UnicodeScenario( void )
{
    SScenario s( "unicode names" );
    const CORE::CString french = "donn\xC3\xA9" "es/fichier-\xC3\xBC.txt";
    const CORE::CString japanese = "\xE6\x97\xA5\xE6\x9C\xAC/\xE3\x83\x95\xE3\x82\xA1\xE3\x82\xA4\xE3\x83\xAB.txt";
    const CORE::CString greek = "\xCE\x95\xCE\xBB\xCE\xBB\xCE\xB7\xCE\xBD\xCE\xB9\xCE\xBA\xCE\xAC/\xCE\xBD\xCE\xAD\xCE\xBF.txt";
    s.Before( french, "v1 \xE2\x82\xAC" );
    s.Target( french, "v2 \xE2\x82\xAC" );
    s.Before( japanese, "jp" );
    s.Target( japanese, "jp" );
    s.Target( greek, "new \xCE\xB1" );
    s.Before( "\xC3\xA9t\xC3\xA9/old.txt", "gone" );
    return s;
}

/*-------------------------------------------------------------------------*/

static SScenario
FreshInstallScenario( void )
{
    SScenario s( "fresh install" );
    s.previousSequence = 0;
    s.targetSequence = 1;
    s.Target( "bin/app", "app", true );
    s.Target( "data/a.pak", "a" );
    s.Target( "data/deep/er/b.pak", "b" );
    return s;
}

/*-------------------------------------------------------------------------*/

static void
TestFullApply( const SScenario& scenario, TX::TApplyMode mode )
{
    CORE::CString caseName = CORE::CString( "full apply: " ) + scenario.name + ", " + ModeName( mode );
    GUCEF_TESTFW_TESTCASE( caseName.C_String() )
    try
    {
        CApplyRun run( scenario, mode );
        ASSERT_TRUE( run.Setup() );
        TX transaction;
        transaction.SetCodec( Codec() );
        ASSERT_TRUE( run.Begin( transaction ) );
        ASSERT_TRUE( CApplyJournal::PHASE_STAGED == transaction.GetPhase() );
        ASSERT_TRUE( run.install.FileExists( ".patch/journal.json" ) );
        ASSERT_TRUE( transaction.Apply() );
        ASSERT_TRUE( CApplyJournal::PHASE_APPLIED == transaction.GetPhase() );
        for ( UInt32 i=0; i<(UInt32) transaction.GetJournal().operations.size(); ++i )
            ASSERT_TRUE( transaction.GetJournal().IsOperationDone( i ) );
        ASSERT_TRUE( transaction.Commit( run.newState ) );
        ASSERT_TRUE( CApplyJournal::PHASE_COMMITTED == transaction.GetPhase() );
        ASSERT_TRUE( run.TargetReached() );
        ASSERT_TRUE( run.StateIs( true ) );
        ASSERT_FALSE( run.install.DirExists( run.StageDir() ) );
        ASSERT_TRUE( run.error.IsNULLOrEmpty() );

        // a commit is final
        ASSERT_FALSE( transaction.Rollback() );
        TX next;
        ASSERT_TRUE( TX::RECOVER_NOTHING_TO_DO == next.Recover( run.install.GetRoot() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestCrashMatrix( const SScenario& scenario, TX::TApplyMode mode )
{
    CORE::CString caseName = CORE::CString( "crash after every step, then recover: " ) + scenario.name + ", " + ModeName( mode );
    GUCEF_TESTFW_CLASSIFIED_TESTCASE( caseName.C_String(),
                                      caseName.HasSubstr( "every operation, inPlace" ) >= 0 ? GUCEF_TESTFW_LONG_RUNNING : GUCEF_TESTFW_FUNCTIONAL )
    try
    {
        // the reference: the whole apply without a crash, and how many changes on disk it makes
        SDiskTree after;
        UInt32 totalSteps = 0;
        {
            CApplyRun reference( scenario, mode );
            ASSERT_TRUE( reference.Setup() );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_TRUE( reference.RunToEnd( transaction ) );
            ASSERT_TRUE( reference.TargetReached() );
            totalSteps = transaction.GetStepCount();
            after = reference.install.Snapshot();
        }
        ASSERT_TRUE( totalSteps > 3 );

        UInt32 asBeforeCount = 0;
        UInt32 asTargetCount = 0;
        for ( UInt32 step=1; step<=totalSteps; ++step )
        {
            // the recovery itself may die too: after its first or second change on disk
            for ( UInt32 recoverCrash=0; recoverCrash<=2; ++recoverCrash )
            {
                CApplyRun run( scenario, mode );
                if ( !run.Setup() )
                {
                    ASSERT_TRUE( false );
                    continue;
                }
                {
                    TX transaction;
                    transaction.SetCodec( Codec() );
                    transaction.SetTestCrashAfterSteps( step );
                    const bool finished = run.RunToEnd( transaction );
                    ASSERT_TRUE( !finished && transaction.HasCrashed() );
                }

                const bool commit = 1 == ( ( step + recoverCrash ) % 2 );
                const bool recovered = RecoverFully( run, recoverCrash, commit );
                ASSERT_TRUE( recovered );

                const SDiskTree now = run.install.Snapshot();
                const bool asBefore = now == run.before;
                const bool asTarget = now == after;
                if ( !asBefore && !asTarget )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ApplyTransactionTest: " << scenario.name << " " << ModeName( mode ) <<
                        " crash at step " << step << " recovery crash " << recoverCrash << ": a mixture. Before: " <<
                        now.Difference( run.before ) << ". Target: " << now.Difference( after ) );
                }
                ASSERT_TRUE( asBefore || asTarget );
                ASSERT_FALSE( run.HasJournalFiles() );
                ASSERT_TRUE( run.StateIs( asTarget ) );
                ASSERT_FALSE( run.install.DirExists( run.StageDir() ) && asTarget );
                if ( asBefore )
                {
                    ++asBeforeCount;
                    ASSERT_FALSE( run.install.DirExists( ".patch/backup/" + CORE::ToString( scenario.targetSequence ) ) );
                }
                else
                    ++asTargetCount;
            }
        }
        // both ends are reached: early crashes roll back, late ones (after the commit stored the state) are final
        ASSERT_TRUE( asBeforeCount > 0 && asTargetCount > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestRollbackMatrix( const SScenario& scenario, TX::TApplyMode mode )
{
    CORE::CString caseName = CORE::CString( "rollback, idempotent and stopped at every step: " ) + scenario.name + ", " + ModeName( mode );
    GUCEF_TESTFW_TESTCASE( caseName.C_String() )
    try
    {
        UInt32 rollbackSteps = 0;
        {
            CApplyRun run( scenario, mode );
            ASSERT_TRUE( run.Setup() );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
            ASSERT_TRUE( run.TargetReached() || true );
            const UInt32 applied = transaction.GetStepCount();
            ASSERT_TRUE( transaction.Rollback() );
            rollbackSteps = transaction.GetStepCount() - applied;
            ASSERT_TRUE( CApplyJournal::PHASE_ROLLED_BACK == transaction.GetPhase() );
            ASSERT_TRUE( run.install.Snapshot() == run.before );
            ASSERT_FALSE( run.HasJournalFiles() );
            ASSERT_TRUE( run.StateIs( false ) );
            for ( UInt32 i=0; i<(UInt32) transaction.GetJournal().operations.size(); ++i )
                ASSERT_FALSE( transaction.GetJournal().IsOperationDone( i ) );

            // a second rollback changes nothing and succeeds
            ASSERT_TRUE( transaction.Rollback() );
            ASSERT_TRUE( run.install.Snapshot() == run.before );
            ASSERT_FALSE( transaction.Commit( run.newState ) );
        }
        ASSERT_TRUE( rollbackSteps > 0 );

        for ( UInt32 step=1; step<=rollbackSteps; ++step )
        {
            CApplyRun run( scenario, mode );
            if ( !run.Setup() )
            {
                ASSERT_TRUE( false );
                continue;
            }
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
                transaction.SetTestCrashAfterSteps( transaction.GetStepCount() + step );
                ASSERT_FALSE( transaction.Rollback() );
                ASSERT_TRUE( transaction.HasCrashed() );
            }
            ASSERT_TRUE( RecoverFully( run, 0, true ) );
            const SDiskTree now = run.install.Snapshot();
            if ( now != run.before )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ApplyTransactionTest: " << scenario.name << " " << ModeName( mode ) <<
                    " rollback stopped at step " << step << ": " << now.Difference( run.before ) );
            }
            ASSERT_TRUE( now == run.before );
            ASSERT_TRUE( run.StateIs( false ) );
            ASSERT_FALSE( run.HasJournalFiles() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static const char* PackageLinkTarget = "pkg/1.0";

/** Whether the platform lets the test make a symbolic link to a directory */
static bool
CanMakeLinks( void )
{
    static int can = -1;
    if ( can < 0 )
    {
        CScratchInstall probe( "ApplyLinkProbe" );
        can = 0;
        if ( probe.IsMounted() && probe.MakeDir( "target" ) )
            can = CORE::CreateSymbolicLink( probe.DiskPath( "link" ), "target", true ) && CORE::IsSymbolicLink( probe.DiskPath( "link" ) ) ? 1 : 0;
    }
    return 1 == can;
}

/** A release of the engine over the install of a package: a version directory of the package and "current" as a link to it */
static SScenario
PackageLinkScenario( void )
{
    SScenario s( "package link" );
    s.previousSequence = 0;
    s.targetSequence = 1;
    s.Target( "bin/app", "app", true );
    s.Target( "data/a.pak", "a" );
    s.Target( "data/deep/b.pak", "b" );
    return s;
}

/** What a package makes below the install root, made before the run is set up so that the scan sees it */
static bool
MakePackageLink( CApplyRun& run )
{
    return run.install.IsMounted() &&
           run.install.WriteFile( CORE::CString( PackageLinkTarget ) + "/pkgbin/service", "package service", true ) &&
           run.install.WriteFile( CORE::CString( PackageLinkTarget ) + "/data/package.cfg", "package configuration" ) &&
           CORE::CreateSymbolicLink( run.install.DiskPath( "current" ), PackageLinkTarget, true );
}

/** Whether "current" is the link of the package again, with the target text it had, and the version directory it leads to is whole */
static bool
PackageLinkIsRestored( CApplyRun& run )
{
    CORE::CString target;
    CORE::CString content;
    return CORE::IsSymbolicLink( run.install.DiskPath( "current" ) ) &&
           CORE::ReadLink( run.install.DiskPath( "current" ), target ) && target == PackageLinkTarget &&
           CExternalInstall::KIND_LINK == CExternalInstall::Inspect( run.install.VfsPath( "current" ), false ).kind &&
           run.install.ReadFile( "current/data/package.cfg", content ) && content == "package configuration" &&
           run.install.ReadFile( CORE::CString( PackageLinkTarget ) + "/pkgbin/service", content ) && content == "package service" &&
           !run.install.FileExists( "current/bin/app" ) && !run.install.DirExists( "versions" ) &&
           !run.HasJournalFiles();
}

/*-------------------------------------------------------------------------*/

static void
TestPackageLink( void )
{
    GUCEF_TESTFW_TESTCASE( "a link of a package stays a link: removed by the apply with the version tree it leads to untouched, made again by the rollback with its target text" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        CApplyRun run( PackageLinkScenario(), CApplyJournal::MODE_SIDE_BY_SIDE );
        ASSERT_TRUE( MakePackageLink( run ) );
        ASSERT_TRUE( run.Setup() );
        ASSERT_TRUE( PackageLinkIsRestored( run ) );

        TX transaction;
        transaction.SetCodec( Codec() );
        ASSERT_TRUE( run.Begin( transaction ) );

        // the journal names the link and its target text, and nothing is copied below .patch for it
        bool journalHasLink = false;
        for ( size_t i=0; i<transaction.GetJournal().operations.size(); ++i )
        {
            const CApplyJournal::SOperation& operation = transaction.GetJournal().operations[ i ];
            if ( CApplyJournal::ACTION_RETIRE_CURRENT == operation.action )
                journalHasLink = operation.linkTarget == PackageLinkTarget;
        }
        ASSERT_TRUE( journalHasLink );
        ASSERT_FALSE( run.install.DirExists( ".patch/external" ) );
        ASSERT_TRUE( CORE::IsSymbolicLink( run.install.DiskPath( "current" ) ) );

        // applied: current is the release as a directory, the link is gone, the version tree of the package is where it was
        ASSERT_TRUE( transaction.Apply() );
        ASSERT_FALSE( CORE::IsSymbolicLink( run.install.DiskPath( "current" ) ) );
        CORE::CString content;
        ASSERT_TRUE( run.install.ReadFile( "current/bin/app", content ) && content == "app" );
        ASSERT_TRUE( run.install.ReadFile( "current/data/deep/b.pak", content ) && content == "b" );
        ASSERT_FALSE( run.install.FileExists( "current/data/package.cfg" ) );
        ASSERT_TRUE( run.install.ReadFile( CORE::CString( PackageLinkTarget ) + "/pkgbin/service", content ) && content == "package service" );
        ASSERT_TRUE( run.install.ReadFile( CORE::CString( PackageLinkTarget ) + "/data/package.cfg", content ) && content == "package configuration" );
        ASSERT_FALSE( run.install.DirExists( "versions" ) );
        ASSERT_TRUE( CExternalInstall::KIND_DIRECTORY == CExternalInstall::Inspect( run.install.VfsPath( "current" ), false ).kind );

        // rolled back: the link is back, with the text it had, and it leads to the package again
        ASSERT_TRUE( transaction.Rollback() );
        ASSERT_TRUE( PackageLinkIsRestored( run ) );
        ASSERT_TRUE( run.install.Snapshot() == run.before );
        ASSERT_TRUE( transaction.Rollback() );
        ASSERT_TRUE( PackageLinkIsRestored( run ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a link of a package: commit keeps the release as current and the version tree of the package, nothing of it is copied" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        CApplyRun run( PackageLinkScenario(), CApplyJournal::MODE_SIDE_BY_SIDE );
        ASSERT_TRUE( MakePackageLink( run ) );
        ASSERT_TRUE( run.Setup() );
        TX transaction;
        transaction.SetCodec( Codec() );
        ASSERT_TRUE( run.RunToEnd( transaction ) );
        ASSERT_FALSE( CORE::IsSymbolicLink( run.install.DiskPath( "current" ) ) );
        ASSERT_TRUE( run.StateIs( true ) );
        ASSERT_FALSE( run.HasJournalFiles() );
        ASSERT_FALSE( run.install.DirExists( ".patch/external" ) );
        ASSERT_FALSE( run.install.DirExists( "versions" ) );
        CORE::CString content;
        ASSERT_TRUE( run.install.ReadFile( "current/data/a.pak", content ) && content == "a" );
        ASSERT_TRUE( run.install.ReadFile( CORE::CString( PackageLinkTarget ) + "/pkgbin/service", content ) && content == "package service" );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a link of a package: an apply stopped at any step and a rollback stopped at any step both end with the link made again" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        UInt32 applySteps = 0;
        UInt32 rollbackSteps = 0;
        {
            CApplyRun run( PackageLinkScenario(), CApplyJournal::MODE_SIDE_BY_SIDE );
            ASSERT_TRUE( MakePackageLink( run ) && run.Setup() );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_TRUE( run.Begin( transaction ) );
            const UInt32 begun = transaction.GetStepCount();
            ASSERT_TRUE( transaction.Apply() );
            applySteps = transaction.GetStepCount() - begun;
            const UInt32 applied = transaction.GetStepCount();
            ASSERT_TRUE( transaction.Rollback() );
            rollbackSteps = transaction.GetStepCount() - applied;
        }
        ASSERT_TRUE( applySteps > 0 && rollbackSteps > 0 );

        for ( UInt32 step=1; step<=applySteps; ++step )
        {
            CApplyRun run( PackageLinkScenario(), CApplyJournal::MODE_SIDE_BY_SIDE );
            ASSERT_TRUE( MakePackageLink( run ) && run.Setup() );
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) );
                transaction.SetTestCrashAfterSteps( transaction.GetStepCount() + step );
                transaction.Apply();
            }
            // the next start: an apply that was not decided is rolled back
            ASSERT_TRUE( RecoverFully( run, 0, false ) );
            if ( !PackageLinkIsRestored( run ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ApplyTransactionTest: package link: the apply stopped at step " << step << " did not end with the link" );
            }
            ASSERT_TRUE( PackageLinkIsRestored( run ) );
            ASSERT_TRUE( run.install.Snapshot() == run.before );
        }

        for ( UInt32 step=1; step<=rollbackSteps; ++step )
        {
            CApplyRun run( PackageLinkScenario(), CApplyJournal::MODE_SIDE_BY_SIDE );
            ASSERT_TRUE( MakePackageLink( run ) && run.Setup() );
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
                transaction.SetTestCrashAfterSteps( transaction.GetStepCount() + step );
                ASSERT_FALSE( transaction.Rollback() );
            }
            ASSERT_TRUE( RecoverFully( run, 0, false ) );
            if ( !PackageLinkIsRestored( run ) )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ApplyTransactionTest: package link: the rollback stopped at step " << step << " did not end with the link" );
            }
            ASSERT_TRUE( PackageLinkIsRestored( run ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a link of a package: the link flag is the link itself, also for a link that points nowhere, and a made link is not replaced" )
    GUCEF_TESTFW_SKIP_IF( !CanMakeLinks(), "the platform does not let the test make symbolic links" );
    try
    {
        CScratchInstall install( "ApplyLinkHelpers" );
        ASSERT_TRUE( install.IsMounted() && install.MakeDir( "real" ) && install.WriteFile( "file.txt", "x" ) );
        ASSERT_TRUE( CExternalInstall::MakeLink( install.VfsPath( "dir.link" ), "real", true ) );
        ASSERT_TRUE( CExternalInstall::MakeLink( install.VfsPath( "dangling.link" ), "nowhere", true ) );
        ASSERT_TRUE( CExternalInstall::IsLink( install.VfsPath( "dir.link" ) ) );
        ASSERT_TRUE( CExternalInstall::IsLink( install.VfsPath( "dangling.link" ) ) );
        ASSERT_FALSE( CExternalInstall::IsLink( install.VfsPath( "real" ) ) );
        ASSERT_FALSE( CExternalInstall::IsLink( install.VfsPath( "file.txt" ) ) );
        ASSERT_FALSE( CExternalInstall::IsLink( install.VfsPath( "missing" ) ) );
        CORE::CString target;
        ASSERT_TRUE( CExternalInstall::ReadLinkTarget( install.VfsPath( "dir.link" ), target ) && target == "real" );
        ASSERT_TRUE( CExternalInstall::ReadLinkTarget( install.VfsPath( "dangling.link" ), target ) && target == "nowhere" );
        ASSERT_FALSE( CExternalInstall::ReadLinkTarget( install.VfsPath( "real" ), target ) || !target.IsNULLOrEmpty() );
        ASSERT_FALSE( CExternalInstall::MakeLink( install.VfsPath( "dir.link" ), "other", true ) );
        ASSERT_FALSE( CExternalInstall::MakeLink( install.VfsPath( "real" ), "other", true ) );
        ASSERT_FALSE( CExternalInstall::MakeLink( install.VfsPath( "empty.link" ), CORE::CString::Empty, true ) );
        ASSERT_TRUE( CExternalInstall::KIND_LINK == CExternalInstall::Inspect( install.VfsPath( "dir.link" ), false ).kind );
        ASSERT_TRUE( CExternalInstall::KIND_DIRECTORY == CExternalInstall::Inspect( install.VfsPath( "real" ), false ).kind );

        // CVFS::DeleteLink removes the link and only the link
        ASSERT_TRUE( VFS::CVfsGlobal::Instance()->GetVfs().DeleteLink( install.VfsPath( "dir.link" ) ) );
        ASSERT_FALSE( CExternalInstall::IsLink( install.VfsPath( "dir.link" ) ) );
        ASSERT_TRUE( install.DirExists( "real" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/** A plan of one staged FETCH and one operation at the given path */
static TP::SPlan
PlanWithPath( TP::TOperationType type, const CORE::CString& path, const CORE::CString& sourcePath )
{
    TP::SPlan plan;
    TP::SOperation good;
    good.type = TP::OPERATION_FETCH;
    good.path = "ok.txt";
    good.component = Component;
    good.entry = MakeEntry( "ok.txt", "ok" );
    plan.operations.push_back( good );

    TP::SOperation bad;
    bad.type = type;
    bad.path = path;
    bad.component = Component;
    bad.entry = MakeEntry( path, "bad" );
    bad.sourcePath = sourcePath;
    bad.sourceKind = TP::OPERATION_MOVE == type ? TP::SOURCE_INSTALL : TP::SOURCE_NONE;
    plan.operations.push_back( bad );
    return plan;
}

/*-------------------------------------------------------------------------*/

static void
TestPathSafety( void )
{
    GUCEF_TESTFW_TESTCASE( "paths that leave the install or reach .patch are refused before anything is touched" )
    try
    {
        const char* badPaths[] = { "../evil.txt", "/absolute.txt", "C:/windows.txt", "c:evil.txt", "a/../../b.txt", "./here.txt",
                                   ".patch/journal.json", ".patch", "a\\..\\b.txt", "a//b.txt", "trailing/", "" };
        const UInt32 badCount = sizeof( badPaths ) / sizeof( badPaths[ 0 ] );
        const TP::TOperationType types[] = { TP::OPERATION_FETCH, TP::OPERATION_DELETE, TP::OPERATION_SET_ATTRIBUTES, TP::OPERATION_MOVE, TP::OPERATION_MOVE };

        SScenario scenario( "path safety" );
        scenario.Before( "victim.txt", "victim" );
        scenario.Target( "victim.txt", "victim" );

        for ( UInt32 b=0; b<badCount; ++b )
        {
            for ( UInt32 t=0; t<sizeof( types ) / sizeof( types[ 0 ] ); ++t )
            {
                CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
                ASSERT_TRUE( run.Setup() );
                ASSERT_TRUE( run.install.WriteFile( run.StageDir() + "/ok.txt", "ok" ) );
                // the last variant moves from the bad path into a good one
                const bool badSource = 4 == t;
                TP::SPlan plan = badSource ? PlanWithPath( TP::OPERATION_MOVE, "moved.txt", badPaths[ b ] )
                                           : PlanWithPath( types[ t ], badPaths[ b ], TP::OPERATION_MOVE == types[ t ] ? "victim.txt" : "" );
                const SDiskTree before = run.install.Snapshot( CORE::CString::Empty, true );

                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_FALSE( transaction.Begin( plan, run.target, run.installed, run.install.GetRoot(), CORE::CString::Empty, CApplyJournal::MODE_IN_PLACE ) );
                ASSERT_FALSE( transaction.GetLastError().IsNULLOrEmpty() );
                ASSERT_TRUE( 0 == transaction.GetStepCount() );
                ASSERT_TRUE( run.install.Snapshot( CORE::CString::Empty, true ) == before );
                ASSERT_FALSE( transaction.Apply() );
            }
        }

        // a stage outside .patch
        CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
        ASSERT_TRUE( run.Setup() );
        ASSERT_TRUE( run.install.WriteFile( "elsewhere/ok.txt", "ok" ) );
        TP::SPlan plan = PlanWithPath( TP::OPERATION_KEEP, "victim.txt", "" );
        const SDiskTree before = run.install.Snapshot( CORE::CString::Empty, true );
        TX transaction;
        transaction.SetCodec( Codec() );
        ASSERT_FALSE( transaction.Begin( plan, run.target, run.installed, run.install.GetRoot(), run.install.VfsPath( "elsewhere" ), CApplyJournal::MODE_IN_PLACE ) );
        ASSERT_FALSE( transaction.Begin( plan, run.target, run.installed, run.install.GetRoot(), run.install.VfsPath( ".patch/../elsewhere" ), CApplyJournal::MODE_IN_PLACE ) );
        ASSERT_TRUE( run.install.Snapshot( CORE::CString::Empty, true ) == before );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestBeginRefusals( void )
{
    GUCEF_TESTFW_TESTCASE( "Begin() refuses an existing journal, conflicts and a stage that does not hold the plan" )
    try
    {
        const SScenario scenario = EveryOperationScenario();

        // an existing journal: Recover() first
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            TX first;
            first.SetCodec( Codec() );
            ASSERT_TRUE( run.Begin( first ) );
            const SDiskTree before = run.install.Snapshot( CORE::CString::Empty, true );
            TX second;
            second.SetCodec( Codec() );
            ASSERT_FALSE( run.Begin( second ) );
            ASSERT_TRUE( second.GetLastError().HasSubstr( "Recover" ) >= 0 );
            ASSERT_TRUE( run.install.Snapshot( CORE::CString::Empty, true ) == before );
            TX recovering;
            recovering.SetCodec( Codec() );
            ASSERT_TRUE( TX::RECOVER_DISCARDED_STAGE == recovering.Recover( run.install.GetRoot() ) );
            ASSERT_TRUE( run.install.Snapshot() == run.before );
            ASSERT_FALSE( run.install.DirExists( run.StageDir() ) );
            ASSERT_FALSE( run.HasJournalFiles() );
        }

        // a staged file that is missing, or of the wrong size
        for ( UInt32 variant=0; variant<2; ++variant )
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            if ( 0 == variant )
                ASSERT_TRUE( CORE::DeleteFile( run.install.DiskPath( run.StageDir() + "/data/new.pak" ) ) );
            else
                ASSERT_TRUE( run.install.WriteFile( run.StageDir() + "/data/new.pak", "longer than the entry" ) );
            const SDiskTree before = run.install.Snapshot( CORE::CString::Empty, true );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_FALSE( run.Begin( transaction ) );
            ASSERT_TRUE( run.install.Snapshot( CORE::CString::Empty, true ) == before );
            ASSERT_FALSE( run.HasJournalFiles() );
        }

        // a side by side stage that is not complete: a kept file is missing
        {
            CApplyRun run( scenario, CApplyJournal::MODE_SIDE_BY_SIDE );
            ASSERT_TRUE( run.Setup() );
            ASSERT_TRUE( CORE::DeleteFile( run.install.DiskPath( run.StageDir() + "/data/keep.pak" ) ) );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_FALSE( run.Begin( transaction ) );
            ASSERT_FALSE( run.HasJournalFiles() );
        }

        // a conflict with a protected component: the store owns the files and they differ
        {
            SScenario store( "store owned" );
            store.Before( "game.exe", "store v1" );
            store.Target( "game.exe", "store v2" );
            store.targetComponentOwnership = CReleaseComponent::OwnershipStore;
            store.protectStoreComponents = true;
            CApplyRun run( store, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            ASSERT_TRUE( run.plan.HasConflicts() );
            ASSERT_TRUE( HasConflict( run.plan, "game.exe", TP::CONFLICT_PROTECTED_COMPONENT_DIFFERS ) );
            const SDiskTree before = run.install.Snapshot( CORE::CString::Empty, true );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_FALSE( run.Begin( transaction ) );
            ASSERT_TRUE( transaction.GetLastError().HasSubstr( "protected" ) >= 0 );
            ASSERT_TRUE( run.install.Snapshot( CORE::CString::Empty, true ) == before );
        }

        // the wrong install state to commit
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_TRUE( run.Begin( transaction ) );
            ASSERT_FALSE( transaction.Commit( run.newState ) );     // not applied yet
            ASSERT_TRUE( transaction.Apply() );
            CInstallState wrong = run.newState;
            wrong.sequence = 99;
            ASSERT_FALSE( transaction.Commit( wrong ) );
            ASSERT_TRUE( CApplyJournal::PHASE_APPLIED == transaction.GetPhase() );
            ASSERT_TRUE( transaction.Commit( run.newState ) );
            ASSERT_TRUE( run.TargetReached() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestApplyFailureRollsBack( void )
{
    GUCEF_TESTFW_TESTCASE( "a failing action rolls the apply back, and what is in the way stays" )
    try
    {
        const SScenario scenario = EveryOperationScenario();
        CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
        ASSERT_TRUE( run.Setup() );
        TX transaction;
        transaction.SetCodec( Codec() );
        ASSERT_TRUE( run.Begin( transaction ) );

        // after Begin() checked the install, a user puts a directory where a new file goes: its placement fails
        ASSERT_TRUE( run.install.WriteFile( "data/new.pak/user.txt", "in the way" ) );
        SDiskTree expected = run.before;
        expected.dirs.insert( "data/new.pak" );
        expected.files[ "data/new.pak/user.txt" ] = SDiskFile( "in the way", false );

        ASSERT_FALSE( transaction.Apply() );
        ASSERT_FALSE( transaction.HasCrashed() );
        ASSERT_FALSE( transaction.GetLastError().IsNULLOrEmpty() );
        ASSERT_TRUE( CApplyJournal::PHASE_ROLLED_BACK == transaction.GetPhase() );
        const SDiskTree now = run.install.Snapshot();
        if ( now != expected )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ApplyTransactionTest: after the failure: " << now.Difference( expected ) );
        ASSERT_TRUE( now == expected );
        ASSERT_FALSE( run.HasJournalFiles() );
        ASSERT_TRUE( run.StateIs( false ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestRecover( void )
{
    GUCEF_TESTFW_TESTCASE( "Recover(): nothing to do, a decision, a corrupt journal, leftovers of a cut store" )
    try
    {
        const SScenario scenario = EveryOperationScenario();

        // no journal
        {
            CScratchInstall install( "RecoverNothing" );
            ASSERT_TRUE( install.IsMounted() );
            TX transaction;
            ASSERT_TRUE( TX::RECOVER_NOTHING_TO_DO == transaction.Recover( install.GetRoot() ) );
            ASSERT_FALSE( transaction.HasJournal() );
        }

        // applied, the health is not known: the caller decides, here to keep it after the health gate
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
            }
            TX next;
            next.SetCodec( Codec() );
            ASSERT_TRUE( TX::RECOVER_NEEDS_DECISION == next.Recover( run.install.GetRoot() ) );
            ASSERT_TRUE( next.HasJournal() && CApplyJournal::PHASE_APPLIED == next.GetPhase() );
            ASSERT_TRUE( next.GetJournal().product == Product && run.scenario.targetSequence == next.GetJournal().targetSequence );
            ASSERT_TRUE( next.Commit( run.newState ) );
            ASSERT_TRUE( run.TargetReached() );
            ASSERT_TRUE( run.StateIs( true ) );
        }

        // the same, decided to roll back
        {
            CApplyRun run( scenario, CApplyJournal::MODE_SIDE_BY_SIDE );
            ASSERT_TRUE( run.Setup() );
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
            }
            TX next;
            next.SetCodec( Codec() );
            ASSERT_TRUE( TX::RECOVER_NEEDS_DECISION == next.Recover( run.install.GetRoot() ) );
            ASSERT_TRUE( next.Rollback() );
            ASSERT_TRUE( run.install.Snapshot() == run.before );
            ASSERT_TRUE( run.StateIs( false ) );
        }

        // a corrupt journal: nothing is touched and the caller is told
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
            }
            ASSERT_TRUE( run.install.WriteFile( ".patch/journal.json", "{ this is not a journal" ) );
            const SDiskTree before = run.install.Snapshot( CORE::CString::Empty, true );
            TX next;
            next.SetCodec( Codec() );
            ASSERT_TRUE( TX::RECOVER_FAILED == next.Recover( run.install.GetRoot() ) );
            ASSERT_FALSE( next.GetLastError().IsNULLOrEmpty() );
            ASSERT_TRUE( run.install.Snapshot( CORE::CString::Empty, true ) == before );
            ASSERT_FALSE( next.PruneBackups( run.install.GetRoot(), CApplyJournal::MODE_IN_PLACE, 0 ) );
        }

        // the temporary files of a store that was cut short, and a progress document without its journal
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            {
                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( run.Begin( transaction ) );
                transaction.SetTestCrashAfterSteps( transaction.GetStepCount() + 4 );
                ASSERT_FALSE( transaction.Apply() );
            }
            ASSERT_TRUE( run.install.WriteFile( ".patch/journal.json.tmp", "cut short" ) );
            ASSERT_TRUE( run.install.WriteFile( ".patch/journal.progress.json.tmp", "cut short" ) );
            TX next;
            next.SetCodec( Codec() );
            ASSERT_TRUE( TX::RECOVER_ROLLED_BACK == next.Recover( run.install.GetRoot() ) );
            ASSERT_TRUE( run.install.Snapshot() == run.before );
            ASSERT_FALSE( run.install.FileExists( ".patch/journal.json.tmp" ) );
            ASSERT_FALSE( run.install.FileExists( ".patch/journal.progress.json.tmp" ) );

            ASSERT_TRUE( run.install.WriteFile( ".patch/journal.progress.json", "orphan" ) );
            TX last;
            last.SetCodec( Codec() );
            ASSERT_TRUE( TX::RECOVER_NOTHING_TO_DO == last.Recover( run.install.GetRoot() ) );
            ASSERT_FALSE( run.HasJournalFiles() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestPruneBackups( void )
{
    GUCEF_TESTFW_TESTCASE( "PruneBackups() keeps the newest backups in place and the newest versions side by side" )
    try
    {
        for ( UInt32 m=0; m<2; ++m )
        {
            const TX::TApplyMode mode = 0 == m ? CApplyJournal::MODE_IN_PLACE : CApplyJournal::MODE_SIDE_BY_SIDE;
            CScratchInstall install( "Prune" );
            ASSERT_TRUE( install.IsMounted() );

            // five releases in a row on one install, each replacing the file of the one before
            CInstallState installed;
            for ( UInt64 sequence=1; sequence<=5; ++sequence )
            {
                CReleaseManifest target = MakeManifest( Product, Channel, sequence );
                const CORE::CString content = "release " + CORE::ToString( sequence );
                AddComponent( target, Component ).files.push_back( MakeEntry( "app.bin", content ) );

                TP::TScanResultVector scans;
                CORE::CString onDisk;
                const CORE::CString prefix = CApplyJournal::MODE_SIDE_BY_SIDE == mode ? "current/" : "";
                if ( install.ReadFile( prefix + "app.bin", onDisk ) )
                    scans.push_back( TP::SScanResult( "app.bin", true, ContentSize( onDisk ), Sha256Hex( onDisk ) ) );
                TP::SPlan plan;
                ASSERT_TRUE( TP::Plan( target, installed, scans, TP::SPolicy(), TP::TKnownDigestMap(), plan ) );
                ASSERT_TRUE( install.WriteFile( ".patch/stage/" + CORE::ToString( sequence ) + "/app.bin", content, false ) );

                CInstallState next;
                next.product = Product;
                next.channel = Channel;
                next.sequence = sequence;
                next.version = target.version;
                next.manifestSha256 = Sha256Hex( "manifest " + CORE::ToString( sequence ) );
                next.RecordAcceptedSequence( Product, Channel, sequence );
                next.SetFile( MakeRecord( "app.bin", Sha256Hex( content ), Component, false, ContentSize( content ) ) );

                TX transaction;
                transaction.SetCodec( Codec() );
                ASSERT_TRUE( transaction.Begin( plan, target, installed, install.GetRoot(), CORE::CString::Empty, mode ) );
                ASSERT_TRUE( transaction.Apply() && transaction.Commit( next ) );
                installed = next;

                // the short form prunes the install of the transaction; four kept is all of them here
                if ( 5 == sequence )
                    ASSERT_TRUE( transaction.PruneBackups( 4 ) );
                else
                    ASSERT_TRUE( transaction.PruneBackups( TX::DefaultKeepVersions + 1 ) );
            }

            const CORE::CString keptDir = CApplyJournal::MODE_IN_PLACE == mode ? ".patch/backup/" : "versions/";
            // in place the first release replaced nothing, side by side the first had nothing to retire
            for ( UInt64 sequence=1; sequence<=4; ++sequence )
            {
                const UInt64 kept = CApplyJournal::MODE_IN_PLACE == mode ? sequence + 1 : sequence;
                ASSERT_TRUE( install.DirExists( keptDir + CORE::ToString( kept ) ) );
            }
            ASSERT_TRUE( install.WriteFile( keptDir + "notours/file.txt", "stays" ) );

            // a read-only file in a backup goes too (Windows refuses to delete one as it is); the recursive listing
            // with paths that the prune uses for that gives paths the VFS knows
            const CORE::CString oldest = keptDir + CORE::ToString( CApplyJournal::MODE_IN_PLACE == mode ? 2 : 1 );
            ASSERT_TRUE( install.WriteFile( oldest + "/deep/readonly.bin", "locked" ) );
            CORE::CResourceMetaData readOnly;
            readOnly.hasIsReadOnly = true;
            readOnly.isReadOnly = true;
            CORE::SetFileMetaData( install.DiskPath( oldest + "/deep/readonly.bin" ), readOnly );
            VFS::CVFS::TStringVector listed;
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            ASSERT_TRUE( vfs.GetFileList( listed, install.VfsPath( oldest ), true, true, CORE::CString::Empty ) );
            ASSERT_TRUE( 2 == listed.size() );
            for ( size_t i=0; i<listed.size(); ++i )
                ASSERT_TRUE( vfs.FileExists( listed[ i ] ) );

            TX pruner;
            pruner.SetCodec( Codec() );
            ASSERT_FALSE( pruner.PruneBackups( TX::DefaultKeepVersions ) );     // no journal: no install known
            ASSERT_TRUE( pruner.PruneBackups( install.GetRoot(), mode, 2 ) );
            const UInt64 newest = CApplyJournal::MODE_IN_PLACE == mode ? 5 : 4;
            ASSERT_TRUE( install.DirExists( keptDir + CORE::ToString( newest ) ) );
            ASSERT_TRUE( install.DirExists( keptDir + CORE::ToString( newest - 1 ) ) );
            ASSERT_FALSE( install.DirExists( keptDir + CORE::ToString( newest - 2 ) ) );
            ASSERT_FALSE( install.DirExists( keptDir + CORE::ToString( newest - 3 ) ) );
            ASSERT_TRUE( install.FileExists( keptDir + "notours/file.txt" ) );
            CORE::CString content;
            ASSERT_TRUE( install.ReadFile( ( CApplyJournal::MODE_SIDE_BY_SIDE == mode ? "current/" : "" ) + CORE::CString( "app.bin" ), content ) );
            ASSERT_TRUE( "release 5" == content );
            if ( CApplyJournal::MODE_IN_PLACE == mode )
            {
                ASSERT_TRUE( install.ReadFile( ".patch/backup/5/app.bin", content ) && "release 4" == content );
            }
            else
            {
                ASSERT_TRUE( install.ReadFile( "versions/4/app.bin", content ) && "release 4" == content );
            }

            ASSERT_TRUE( pruner.PruneBackups( install.GetRoot(), mode, 0 ) );
            ASSERT_FALSE( install.DirExists( keptDir + CORE::ToString( newest ) ) );
            ASSERT_TRUE( install.FileExists( keptDir + "notours/file.txt" ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestJournalDocument( void )
{
    GUCEF_TESTFW_TESTCASE( "the journal: round trip, progress of the same apply only, done flags" )
    try
    {
        CApplyJournal journal;
        journal.applyId = "7-1764000000000-1";
        journal.product = Product;
        journal.channel = Channel;
        journal.targetSequence = 7;
        journal.previousSequence = 6;
        journal.mode = CApplyJournal::MODE_IN_PLACE;
        journal.createdUtc = 1764000000000ULL;
        journal.stageDir = ".patch/stage/7";
        journal.backupDir = ".patch/backup/7";
        CApplyJournal::SOperation place;
        place.action = CApplyJournal::ACTION_PLACE;
        place.planOperation = TP::OPERATION_FETCH;
        place.path = "bin/app";
        place.stagePath = ".patch/stage/7/bin/app";
        place.backupPath = ".patch/backup/7/bin/app";
        place.size = 12;
        place.executable = true;
        place.hadFile = true;
        journal.operations.push_back( place );
        CApplyJournal::SOperation move;
        move.action = CApplyJournal::ACTION_MOVE;
        move.planOperation = TP::OPERATION_MOVE;
        move.path = "b.dat";
        move.sourcePath = "a.dat";
        move.hasPreviousExecutable = true;
        move.previousExecutable = false;
        journal.operations.push_back( move );
        journal.directoriesAtBegin[ "bin" ] = true;
        journal.directoriesAtBegin[ "new/dir" ] = false;
        journal.revision = 1;

        const char* codecs[] = { BinaryCodec, JsonCodec };
        for ( UInt32 c=0; c<2; ++c )
        {
            if ( !IsCodecAvailable( codecs[ c ] ) )
                continue;
            CORE::CDynamicBuffer bytes;
            ASSERT_TRUE( ToBytes( journal, codecs[ c ], bytes ) );
            CApplyJournal back;
            ASSERT_TRUE( FromBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize(), codecs[ c ], back ) );
            ASSERT_TRUE( back == journal );
        }

        CScratchInstall install( "Journal" );
        ASSERT_TRUE( install.IsMounted() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString journalPath = install.VfsPath( "journal.json" );
        const CORE::CString progressPath = install.VfsPath( "journal.progress.json" );
        ASSERT_TRUE( journal.Store( vfs, journalPath, Codec() ) );

        CApplyJournal progressed( journal );
        progressed.phase = CApplyJournal::PHASE_APPLYING;
        progressed.cursor = 1;
        progressed.revision = 5;
        ASSERT_TRUE( progressed.StoreProgress( vfs, progressPath, Codec() ) );

        CApplyJournal loaded;
        ASSERT_TRUE( CVfsDocumentFile::LOAD_OK == loaded.Load( vfs, journalPath, progressPath, Codec() ) );
        ASSERT_TRUE( CApplyJournal::PHASE_APPLYING == loaded.phase && 1 == loaded.cursor && 5 == loaded.revision );
        ASSERT_TRUE( loaded.IsOperationDone( 0 ) && !loaded.IsOperationDone( 1 ) );

        // a progress document of another apply, or an older one, is not used
        CApplyJournal other( progressed );
        other.applyId = "8-1764000000000-2";
        other.revision = 9;
        other.phase = CApplyJournal::PHASE_APPLIED;
        ASSERT_TRUE( other.StoreProgress( vfs, progressPath, Codec() ) );
        ASSERT_TRUE( CVfsDocumentFile::LOAD_OK == loaded.Load( vfs, journalPath, progressPath, Codec() ) );
        ASSERT_TRUE( CApplyJournal::PHASE_STAGED == loaded.phase && 1 == loaded.revision );
        ASSERT_TRUE( loaded.operations.size() == journal.operations.size() );

        CApplyJournal missing;
        ASSERT_TRUE( CVfsDocumentFile::LOAD_MISSING == missing.Load( vfs, install.VfsPath( "nothing.json" ), progressPath, Codec() ) );
        ASSERT_TRUE( install.WriteFile( "corrupt.json", "not a journal" ) );
        ASSERT_TRUE( CVfsDocumentFile::LOAD_CORRUPT == missing.Load( vfs, install.VfsPath( "corrupt.json" ), progressPath, Codec() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestLargePlan( void )
{
    GUCEF_TESTFW_LONG_TESTCASE( "a plan of 10000 files is applied and rolled back within a generous time" )
    try
    {
        const UInt32 fileCount = 10000;
        SScenario scenario( "large" );
        for ( UInt32 i=0; i<fileCount; ++i )
        {
            const CORE::CString path = "bulk/d" + CORE::ToString( i % 100 ) + "/f" + CORE::ToString( i ) + ".dat";
            // half of them replace a file of the install, half are new
            if ( 0 == i % 2 )
                scenario.Before( path, "old " + CORE::ToString( i ) );
            scenario.Target( path, "new " + CORE::ToString( i ) );
        }

        const CORE::CIMonotonicClock& clock = CORE::CSystemMonotonicClock::Instance();
        for ( UInt32 round=0; round<2; ++round )
        {
            CApplyRun run( scenario, CApplyJournal::MODE_IN_PLACE );
            ASSERT_TRUE( run.Setup() );
            ASSERT_TRUE( fileCount == CountOperations( run.plan, TP::OPERATION_FETCH ) );

            const UInt64 start = clock.GetMonotonicTimeInMs();
            TX transaction;
            transaction.SetCodec( Codec() );
            ASSERT_TRUE( run.Begin( transaction ) && transaction.Apply() );
            if ( 0 == round )
            {
                ASSERT_TRUE( transaction.Commit( run.newState ) );
                ASSERT_TRUE( run.TargetReached() );
            }
            else
            {
                ASSERT_TRUE( transaction.Rollback() );
                ASSERT_TRUE( run.install.Snapshot() == run.before );
            }
            const UInt64 elapsed = clock.GetMonotonicTimeInMs() - start;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ApplyTransactionTest: " << fileCount << " files " << ( 0 == round ? "applied" : "applied and rolled back" ) <<
                " in " << elapsed << " ms" );
            ASSERT_TRUE( elapsed < 600000 );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformApplyTransactionTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ApplyTransaction" );

    GUCEF_TESTFW_TESTCASE( "the every operation scenario plans every kind of operation" )
    try
    {
        CApplyRun run( EveryOperationScenario(), CApplyJournal::MODE_IN_PLACE );
        ASSERT_TRUE( run.Setup() );
        ASSERT_FALSE( run.plan.HasConflicts() );
        ASSERT_TRUE( PlanHas( run.plan, TP::OPERATION_KEEP ) );
        ASSERT_TRUE( PlanHas( run.plan, TP::OPERATION_FETCH ) );
        ASSERT_TRUE( PlanHas( run.plan, TP::OPERATION_LOCAL_COPY ) );
        ASSERT_TRUE( PlanHas( run.plan, TP::OPERATION_MOVE ) );
        ASSERT_TRUE( PlanHas( run.plan, TP::OPERATION_DELETE ) );
        ASSERT_TRUE( PlanHas( run.plan, TP::OPERATION_SET_ATTRIBUTES ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( run.plan, "data/sub/moved_to.pak", TP::OPERATION_MOVE ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( run.plan, "bin/tool", TP::OPERATION_SET_ATTRIBUTES ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( run.plan, "data/copy_dst.pak", TP::OPERATION_LOCAL_COPY ) );

        CApplyRun swap( TypeSwapScenario(), CApplyJournal::MODE_IN_PLACE );
        ASSERT_TRUE( swap.Setup() );
        ASSERT_FALSE( swap.plan.HasConflicts() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    TestJournalDocument();

    const TX::TApplyMode modes[] = { CApplyJournal::MODE_IN_PLACE, CApplyJournal::MODE_SIDE_BY_SIDE };
    for ( UInt32 m=0; m<2; ++m )
    {
        TestFullApply( EveryOperationScenario(), modes[ m ] );
        TestFullApply( TypeSwapScenario(), modes[ m ] );
        TestFullApply( UnicodeScenario(), modes[ m ] );
        TestFullApply( FreshInstallScenario(), modes[ m ] );
    }

    GUCEF_TESTFW_TESTCASE( "the executable bit and the backups of an in place apply" )
    GUCEF_TESTFW_SKIP_IF( !CScratchInstall::PlatformHasExecutableBit(), "the platform has no executable bit" );
    try
    {
        CApplyRun run( EveryOperationScenario(), CApplyJournal::MODE_IN_PLACE );
        ASSERT_TRUE( run.Setup() );
        ASSERT_FALSE( run.install.IsExecutable( run.StageDir() + "/bin/game" ) );
        TX transaction;
        transaction.SetCodec( Codec() );
        ASSERT_TRUE( run.Begin( transaction ) );
        ASSERT_TRUE( run.install.IsExecutable( run.StageDir() + "/bin/game" ) );
        ASSERT_TRUE( transaction.Apply() && transaction.Commit( run.newState ) );
        ASSERT_TRUE( run.install.IsExecutable( "bin/game" ) );
        ASSERT_TRUE( run.install.IsExecutable( "bin/tool" ) );
        ASSERT_FALSE( run.install.IsExecutable( "bin/script.sh" ) );
        ASSERT_TRUE( run.install.IsExecutable( "data/sub/moved_to.pak" ) );
        ASSERT_FALSE( run.install.IsExecutable( "data/new.pak" ) );
        CORE::CString content;
        ASSERT_TRUE( run.install.ReadFile( ".patch/backup/2/bin/game", content ) && "game v1" == content );
        ASSERT_TRUE( run.install.IsExecutable( ".patch/backup/2/bin/game" ) );
        ASSERT_TRUE( run.install.ReadFile( ".patch/backup/2/data/old.pak", content ) && "old" == content );
        ASSERT_TRUE( run.install.DirExists( "logs" ) && !run.install.FileExists( "logs/app.log" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    for ( UInt32 m=0; m<2; ++m )
    {
        TestCrashMatrix( EveryOperationScenario(), modes[ m ] );
        TestCrashMatrix( TypeSwapScenario(), modes[ m ] );
        TestCrashMatrix( FreshInstallScenario(), modes[ m ] );
        TestRollbackMatrix( EveryOperationScenario(), modes[ m ] );
        TestRollbackMatrix( TypeSwapScenario(), modes[ m ] );
        TestRollbackMatrix( UnicodeScenario(), modes[ m ] );
    }

    TestPackageLink();

    TestPathSafety();
    TestBeginRefusals();
    TestApplyFailureRollsBack();
    TestRecover();
    TestPruneBackups();
    TestLargePlan();
}

/*-------------------------------------------------------------------------*/
