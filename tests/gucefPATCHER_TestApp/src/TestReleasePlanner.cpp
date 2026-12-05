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

#include <algorithm>

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPLANNER_H
#include "gucefPATCHER_CReleasePlanner.h"
#define GUCEF_PATCHER_CRELEASEPLANNER_H
#endif /* GUCEF_PATCHER_CRELEASEPLANNER_H ? */

#include "TestPatcherUtils.h"
#include "TestReleasePlanner.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

typedef CReleasePlanner TP;

/*-------------------------------------------------------------------------*/

/** The inputs of a plan and the plan */
struct SFixture
{
    CReleaseManifest target;
    CInstallState state;
    TDisk disk;
    TP::SPolicy policy;
    TP::TKnownDigestMap known;
    TP::TScanResultVector extraScans;   /**< scan results the disk does not give (unknown digests, missing files) */
    TP::SPlan plan;

    SFixture( void )
        : target( MakeManifest( "product.one", "stable", 2 ) )
        , state()
        , disk()
        , policy()
        , known()
        , extraScans()
        , plan()
    {
        state.product = "product.one";
        state.channel = "stable";
        state.sequence = 1;
        state.version = "1.0.1";
        state.manifestSha256 = Sha256Hex( "manifest 1" );
    }

    CReleaseComponent& Component( const CORE::CString& name, const CORE::CString& ownership = CReleaseComponent::OwnershipLauncher, bool optional = false )
    {
        for ( size_t c=0; c<target.components.size(); ++c )
            if ( target.components[ c ].name == name )
                return target.components[ c ];
        return AddComponent( target, name, ownership, optional );
    }

    /** A file of the target */
    void Want( const CORE::CString& component, const CORE::CString& path, const CORE::CString& content, bool executable = false )
    {
        Component( component ).files.push_back( MakeEntry( path, content, executable ) );
    }

    /** A file on the disk that the product installed */
    void Installed( const CORE::CString& component, const CORE::CString& path, const CORE::CString& content, bool executable = false )
    {
        disk[ path ] = Sha256Hex( content );
        state.SetFile( MakeRecord( path, Sha256Hex( content ), component, executable ) );
    }

    /** A file on the disk that is not the product's */
    void Unowned( const CORE::CString& path, const CORE::CString& content )
    {
        disk[ path ] = Sha256Hex( content );
    }

    TP::TScanResultVector Scans( void ) const
    {
        TP::TScanResultVector scans = ScanDisk( disk );
        for ( size_t i=0; i<extraScans.size(); ++i )
        {
            bool replaced = false;
            for ( size_t s=0; s<scans.size() && !replaced; ++s )
            {
                if ( scans[ s ].path == extraScans[ i ].path )
                {
                    scans[ s ] = extraScans[ i ];
                    replaced = true;
                }
            }
            if ( !replaced )
                scans.push_back( extraScans[ i ] );
        }
        return scans;
    }

    bool Plan( void )
    {
        return TP::Plan( target, state, Scans(), policy, known, plan );
    }

    /** Carries out the plan on the disk model; every rule holds and the result is the target */
    bool Simulate( CORE::CString& error ) const
    {
        TDisk after;
        if ( !SimulatePlan( plan, state, policy, known, disk, after, error ) )
            return false;
        if ( !DiskMatchesTarget( after, target, plan, policy, error ) )
            return false;

        // what is not the product's, and what is protected, is as it was
        TDisk::const_iterator d = disk.begin();
        while ( d != disk.end() )
        {
            const CInstallState::SFileRecord* record = state.FindFile( (*d).first );
            bool untouchable = GUCEF_NULL == record || policy.protectedComponents.count( record->component ) > 0;
            if ( untouchable && target.FindFile( (*d).first ) == GUCEF_NULL )
            {
                TDisk::const_iterator a = after.find( (*d).first );
                if ( a == after.end() || (*a).second != (*d).second )
                {
                    error = "a file that is not the product's to change changed: " + (*d).first;
                    return false;
                }
            }
            ++d;
        }
        return true;
    }
};

/*-------------------------------------------------------------------------*/

static bool
PlanAndSimulate( SFixture& fixture )
{
    if ( !fixture.Plan() )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePlanner: the plan failed" );
        return false;
    }
    CORE::CString error;
    if ( !fixture.Simulate( error ) )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePlanner: the plan breaks a rule: " << error );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static void
TestBasicOperations( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "BasicOperations" );

    GUCEF_TESTFW_TESTCASE( "fresh install fetches everything" )
    try
    {
        SFixture f;
        f.state = CInstallState();
        f.Want( "core", "bin/game", "game", true );
        f.Want( "core", "data/a.pak", "a" );
        f.Want( "core", "empty.txt", "" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( 3 == f.plan.totals.fetchCount && 3 == f.plan.operations.size() );
        ASSERT_TRUE( f.plan.totals.fetchStoredBytes == 4 + 1 + 0 );
        ASSERT_TRUE( f.plan.totals.fetchContentBytes == 5 );
        ASSERT_FALSE( f.plan.HasConflicts() );
        const TP::SOperation* game = FindOperation( f.plan, "bin/game", TP::OPERATION_FETCH );
        ASSERT_TRUE( GUCEF_NULL != game && game->entry.executable && "core" == game->component && TP::SOURCE_NONE == game->sourceKind );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an install that is up to date is kept" )
    try
    {
        SFixture f;
        f.Want( "core", "bin/game", "game", true );
        f.Want( "core", "data/a.pak", "a" );
        f.Installed( "core", "bin/game", "game", true );
        f.Installed( "core", "data/a.pak", "a" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( 2 == f.plan.totals.keepCount && 2 == f.plan.operations.size() );
        ASSERT_TRUE( 0 == f.plan.totals.fetchStoredBytes );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "changed, new and removed files" )
    try
    {
        SFixture f;
        f.Want( "core", "changed.pak", "new content" );
        f.Want( "core", "new.pak", "brand new" );
        f.Installed( "core", "changed.pak", "old content" );
        f.Installed( "core", "removed.pak", "gone" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "changed.pak", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "new.pak", TP::OPERATION_FETCH ) );
        const TP::SOperation* removed = FindOperation( f.plan, "removed.pak", TP::OPERATION_DELETE );
        ASSERT_TRUE( GUCEF_NULL != removed && "core" == removed->component && Sha256Hex( "gone" ) == removed->entry.sha256 );
        ASSERT_TRUE( 3 == f.plan.operations.size() );
        ASSERT_TRUE( TP::OPERATION_DELETE == f.plan.operations[ 0 ].type );     // deletes before placements
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "attributes only" )
    try
    {
        SFixture f;
        f.Want( "core", "bin/tool", "tool", true );                // was not executable
        f.Installed( "core", "bin/tool", "tool", false );
        CReleaseFileEntry withAttribute = MakeEntry( "data/hidden.dat", "hidden" );
        withAttribute.attributes[ "hidden" ] = "true";
        f.Component( "core" ).files.push_back( withAttribute );
        f.Installed( "core", "data/hidden.dat", "hidden" );
        f.Want( "core", "bin/same", "same", true );
        f.Installed( "core", "bin/same", "same", true );
        f.Unowned( "adopted/exec", "adopted" );                     // the content is there, its bits are not known
        f.Want( "core", "adopted/exec", "adopted", true );
        f.Unowned( "adopted/plain", "plain" );
        f.Want( "core", "adopted/plain", "plain" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "bin/tool", TP::OPERATION_SET_ATTRIBUTES ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "data/hidden.dat", TP::OPERATION_SET_ATTRIBUTES ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "bin/same", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "adopted/exec", TP::OPERATION_SET_ATTRIBUTES ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "adopted/plain", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( 3 == f.plan.totals.setAttributesCount && 0 == f.plan.totals.fetchCount );
        const TP::SOperation* tool = FindOperation( f.plan, "bin/tool", TP::OPERATION_SET_ATTRIBUTES );
        ASSERT_TRUE( GUCEF_NULL != tool && tool->entry.executable );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "empty manifest removes what the product owns, and only that" )
    try
    {
        SFixture f;
        f.Installed( "core", "a.pak", "a" );
        f.Installed( "core", "dir/b.pak", "b" );
        f.Unowned( "saves/slot1.sav", "my save" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( 2 == f.plan.totals.deleteCount && 2 == f.plan.operations.size() );
        ASSERT_TRUE( GUCEF_NULL == FindOperation( f.plan, "saves/slot1.sav", TP::OPERATION_DELETE ) );

        SFixture nothing;
        nothing.state = CInstallState();
        ASSERT_TRUE( PlanAndSimulate( nothing ) );
        ASSERT_TRUE( nothing.plan.operations.empty() && nothing.plan.conflicts.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "zero byte files" )
    try
    {
        SFixture f;
        f.Want( "core", "empty1", "" );
        f.Want( "core", "empty2", "" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( 1 == f.plan.totals.fetchCount && 1 == f.plan.totals.localCopyCount );
        ASSERT_TRUE( 0 == f.plan.totals.fetchStoredBytes && 0 == f.plan.totals.localCopyBytes );
        const TP::SOperation* copy = FindOperation( f.plan, "empty2", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != copy && TP::SOURCE_STAGED_FETCH == copy->sourceKind && "empty1" == copy->sourcePath );

        SFixture g;
        g.Installed( "core", "empty1", "" );
        g.Want( "core", "empty1", "" );
        g.Want( "core", "empty2", "" );
        ASSERT_TRUE( PlanAndSimulate( g ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( g.plan, "empty1", TP::OPERATION_KEEP ) );
        copy = FindOperation( g.plan, "empty2", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != copy && TP::SOURCE_INSTALL == copy->sourceKind && "empty1" == copy->sourcePath );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestSources( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "Sources" );

    GUCEF_TESTFW_TESTCASE( "move: the same content at another path" )
    try
    {
        SFixture f;
        f.Installed( "core", "old/a.pak", "content a" );
        f.Want( "core", "new/a.pak", "content a" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        const TP::SOperation* move = FindOperation( f.plan, "new/a.pak", TP::OPERATION_MOVE );
        ASSERT_TRUE( GUCEF_NULL != move && "old/a.pak" == move->sourcePath && TP::SOURCE_INSTALL == move->sourceKind );
        ASSERT_TRUE( 1 == f.plan.operations.size() );                       // no delete of the source, no fetch
        ASSERT_TRUE( 1 == f.plan.totals.moveCount && 9 == f.plan.totals.moveBytes );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "move out of a path that gets other content, and swaps" )
    try
    {
        SFixture f;
        f.Installed( "core", "a", "X" );
        f.Want( "core", "a", "Y" );
        f.Want( "core", "b", "X" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "b", TP::OPERATION_MOVE ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "a", TP::OPERATION_FETCH ) );

        // a swap: a move into a path that is itself moved away is never planned
        SFixture s;
        s.Installed( "core", "a", "X" );
        s.Installed( "core", "b", "Y" );
        s.Want( "core", "a", "Y" );
        s.Want( "core", "b", "X" );
        ASSERT_TRUE( PlanAndSimulate( s ) );
        ASSERT_TRUE( 1 == s.plan.totals.moveCount && 1 == s.plan.totals.localCopyCount && 0 == s.plan.totals.fetchCount );

        // a ring of three
        SFixture r;
        r.Installed( "core", "a", "X" );
        r.Installed( "core", "b", "Y" );
        r.Installed( "core", "c", "Z" );
        r.Want( "core", "a", "Y" );
        r.Want( "core", "b", "Z" );
        r.Want( "core", "c", "X" );
        ASSERT_TRUE( PlanAndSimulate( r ) );
        ASSERT_TRUE( 0 == r.plan.totals.fetchCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "local copies: install, unowned, known and staged" )
    try
    {
        SFixture f;
        f.Installed( "core", "keep.pak", "shared" );
        f.Want( "core", "keep.pak", "shared" );
        f.Want( "core", "copy.pak", "shared" );
        f.Unowned( "user/notes.txt", "notes" );
        f.Want( "core", "doc/notes.txt", "notes" );
        f.known[ Sha256Hex( "cached" ) ] = "cache/blobs/cached";
        f.Want( "core", "from/cache", "cached" );
        f.Want( "core", "q1", "dedup" );
        f.Want( "core", "q2", "dedup" );
        f.Want( "core", "q3", "dedup" );
        ASSERT_TRUE( PlanAndSimulate( f ) );

        const TP::SOperation* op = FindOperation( f.plan, "copy.pak", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != op && TP::SOURCE_INSTALL == op->sourceKind && "keep.pak" == op->sourcePath );
        op = FindOperation( f.plan, "doc/notes.txt", TP::OPERATION_LOCAL_COPY );       // copied, never moved: the user's file stays
        ASSERT_TRUE( GUCEF_NULL != op && TP::SOURCE_INSTALL == op->sourceKind && "user/notes.txt" == op->sourcePath );
        ASSERT_TRUE( GUCEF_NULL == FindOperation( f.plan, "doc/notes.txt", TP::OPERATION_MOVE ) );
        op = FindOperation( f.plan, "from/cache", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != op && TP::SOURCE_KNOWN_LOCAL == op->sourceKind && "cache/blobs/cached" == op->sourcePath );

        // one fetch per content, the other files copy what it staged
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "q1", TP::OPERATION_FETCH ) );
        op = FindOperation( f.plan, "q2", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != op && TP::SOURCE_STAGED_FETCH == op->sourceKind && "q1" == op->sourcePath );
        op = FindOperation( f.plan, "q3", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != op && TP::SOURCE_STAGED_FETCH == op->sourceKind && "q1" == op->sourcePath );
        ASSERT_TRUE( 1 == f.plan.totals.fetchCount && 5 == f.plan.totals.fetchStoredBytes );
        ASSERT_TRUE( 5 == f.plan.totals.localCopyCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "unknown digests" )
    try
    {
        SFixture f;
        f.Want( "core", "trusted.pak", "t" );
        f.Want( "core", "stale.pak", "s" );
        f.Want( "core", "needs.pak", "u" );
        f.state.SetFile( MakeRecord( "trusted.pak", Sha256Hex( "t" ), "core", false, 1, 500 ) );
        f.state.SetFile( MakeRecord( "stale.pak", Sha256Hex( "s" ), "core", false, 1, 500 ) );
        f.disk[ "trusted.pak" ] = Sha256Hex( "t" );
        f.disk[ "stale.pak" ] = Sha256Hex( "s" );
        f.disk[ "unhashed.dat" ] = Sha256Hex( "u" );
        f.extraScans.push_back( TP::SScanResult( "trusted.pak", true, 1, TP::UnknownDigest, 500 ) );   // size and time match the record
        f.extraScans.push_back( TP::SScanResult( "stale.pak", true, 1, TP::UnknownDigest, 501 ) );     // the time does not
        f.extraScans.push_back( TP::SScanResult( "unhashed.dat", true, 1, CORE::CString::Empty, 0 ) );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "trusted.pak", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "stale.pak", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "needs.pak", TP::OPERATION_FETCH ) );         // a file of unknown content is no source

        // a size that differs from the record does not trust it either
        SFixture g;
        g.Want( "core", "a.pak", "a" );
        g.state.SetFile( MakeRecord( "a.pak", Sha256Hex( "a" ), "core", false, 1, 500 ) );
        g.disk[ "a.pak" ] = Sha256Hex( "a" );
        g.extraScans.push_back( TP::SScanResult( "a.pak", true, 2, TP::UnknownDigest, 500 ) );
        ASSERT_TRUE( g.Plan() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( g.plan, "a.pak", TP::OPERATION_FETCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "records without a scan, and files the scan did not find" )
    try
    {
        SFixture f;
        f.Want( "core", "wanted.pak", "w" );
        f.state.SetFile( MakeRecord( "wanted.pak", Sha256Hex( "w" ), "core" ) );        // not scanned: content unknown
        f.state.SetFile( MakeRecord( "unscanned.old", Sha256Hex( "o" ), "core" ) );     // not scanned, not wanted
        f.state.SetFile( MakeRecord( "gone.old", Sha256Hex( "g" ), "core" ) );
        f.extraScans.push_back( TP::SScanResult( "gone.old", false, 0, CORE::CString::Empty ) );
        ASSERT_TRUE( f.Plan() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "wanted.pak", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "unscanned.old", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( GUCEF_NULL == FindOperation( f.plan, "gone.old", TP::OPERATION_DELETE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestOwnership( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "Ownership" );

    GUCEF_TESTFW_TESTCASE( "protected components are never touched" )
    try
    {
        SFixture f;
        f.Component( "store.base", CReleaseComponent::OwnershipStore );
        f.Want( "store.base", "store/same.dll", "same" );
        f.Want( "store.base", "store/differs.dll", "new" );
        f.Want( "store.base", "store/missing.dll", "missing" );
        f.Want( "store.base", "store/unverified.dll", "unverified" );
        f.Want( "core", "mods/m.pak", "mod" );
        f.Installed( "store.base", "store/same.dll", "same" );
        f.Installed( "store.base", "store/differs.dll", "old" );
        f.Installed( "store.base", "store/stale.dll", "no longer in the release" );
        f.Installed( "store.base", "store/unverified.dll", "unverified" );
        f.extraScans.push_back( TP::SScanResult( "store/unverified.dll", true, 1, TP::UnknownDigest ) );
        f.Installed( "core", "mods/m.pak", "old mod" );
        f.policy.ProtectStoreOwnedComponents( f.target );
        ASSERT_TRUE( 1 == f.policy.protectedComponents.size() && f.policy.protectedComponents.count( "store.base" ) > 0 );

        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "store/same.dll", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( HasConflict( f.plan, "store/differs.dll", TP::CONFLICT_PROTECTED_COMPONENT_DIFFERS ) );
        ASSERT_TRUE( HasConflict( f.plan, "store/missing.dll", TP::CONFLICT_PROTECTED_COMPONENT_DIFFERS ) );
        ASSERT_TRUE( HasConflict( f.plan, "store/unverified.dll", TP::CONFLICT_PROTECTED_COMPONENT_UNVERIFIED ) );
        ASSERT_TRUE( 3 == f.plan.conflicts.size() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "mods/m.pak", TP::OPERATION_FETCH ) );    // what the store does not own is patched
        for ( size_t i=0; i<f.plan.operations.size(); ++i )
        {
            const TP::SOperation& op = f.plan.operations[ i ];
            ASSERT_TRUE( TP::OPERATION_KEEP == op.type || "store.base" != op.component );
            ASSERT_FALSE( op.path.StartsWith( "store/" ) && TP::OPERATION_KEEP != op.type );
        }

        // the same install without the policy patches the store files
        f.policy = TP::SPolicy();
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( f.plan.conflicts.empty() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "store/stale.dll", TP::OPERATION_DELETE ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "components that are left out of the install are neither planned nor protected, whoever owns them" )
    try
    {
        // a content root next to a store-managed install: the store's component is no part of it, the launcher's component is
        SFixture f;
        f.Component( "store.base", CReleaseComponent::OwnershipStore );
        f.Want( "store.base", "store/game.dll", "the stores bytes" );
        f.Want( "core", "mods/m.pak", "mod" );
        f.Installed( "core", "mods/m.pak", "old mod" );
        f.policy.ExcludeStoreOwnedComponents( f.target );
        ASSERT_TRUE( 1 == f.policy.excludedComponents.size() && f.policy.excludedComponents.count( "store.base" ) > 0 && f.policy.protectedComponents.empty() );
        ASSERT_TRUE( f.policy.IsComponentLeftOut( f.target.components[ 0 ] ) && !f.policy.IsComponentLeftOut( f.target.components[ 1 ] ) );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_FALSE( f.plan.HasConflicts() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "mods/m.pak", TP::OPERATION_FETCH ) );
        for ( size_t i=0; i<f.plan.operations.size(); ++i )
            ASSERT_FALSE( f.plan.operations[ i ].path.StartsWith( "store/" ) );

        // by name, for the components a store reports as its own
        f.policy = TP::SPolicy();
        f.policy.excludedComponents.insert( "core" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "store/game.dll", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( GUCEF_NULL == FindOperation( f.plan, "mods/m.pak", TP::OPERATION_FETCH ) );

        // a component that is both optional and deselected, and one that is not optional and excluded
        f.policy = TP::SPolicy();
        ASSERT_FALSE( f.policy.IsComponentLeftOut( f.target.components[ 0 ] ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a protected file is not a move source and not a path to write" )
    try
    {
        SFixture f;
        f.Installed( "store.base", "store/payload.bin", "payload" );     // not in the target any more
        f.Want( "core", "game/payload.bin", "payload" );
        f.Installed( "store.base", "shared/config.ini", "store config" );
        f.Want( "core", "shared/config.ini", "launcher config" );        // moved to another component, other content
        f.policy.protectedComponents.insert( "store.base" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        const TP::SOperation* op = FindOperation( f.plan, "game/payload.bin", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != op && "store/payload.bin" == op->sourcePath );
        ASSERT_TRUE( GUCEF_NULL == FindOperation( f.plan, "store/payload.bin", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( HasConflict( f.plan, "shared/config.ini", TP::CONFLICT_PATH_OWNED_BY_PROTECTED ) );
        ASSERT_TRUE( 0 == f.plan.totals.moveCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "deletion never touches files no installed manifest owns" )
    try
    {
        SFixture f;
        f.Unowned( "saves/slot1.sav", "save" );
        f.Unowned( "config/user.ini", "user settings" );
        f.Unowned( "old.dll", "a file of the same name the user made" );
        f.Installed( "core", "stale.dll", "stale" );
        f.Want( "core", "game.exe", "game" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( 1 == f.plan.totals.deleteCount );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "stale.dll", TP::OPERATION_DELETE ) );
        for ( size_t i=0; i<f.plan.operations.size(); ++i )
        {
            const TP::SOperation& op = f.plan.operations[ i ];
            if ( TP::OPERATION_DELETE == op.type || TP::OPERATION_MOVE == op.type )
                ASSERT_TRUE( GUCEF_NULL != f.state.FindFile( TP::OPERATION_MOVE == op.type ? op.sourcePath : op.path ) );
        }

        // an unowned file with content the target wants elsewhere is copied, not moved
        SFixture g;
        g.Unowned( "downloads/patch.pak", "patch" );
        g.Want( "core", "data/patch.pak", "patch" );
        ASSERT_TRUE( PlanAndSimulate( g ) );
        ASSERT_TRUE( 0 == g.plan.totals.moveCount && 1 == g.plan.totals.localCopyCount && 0 == g.plan.totals.deleteCount );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "deselected optional components" )
    try
    {
        SFixture f;
        f.Component( "dlc.one", CReleaseComponent::OwnershipLauncher, true );
        f.Want( "dlc.one", "dlc/one.pak", "one" );
        f.Want( "dlc.one", "dlc/two.pak", "two" );
        f.Want( "core", "core.pak", "core" );
        f.Installed( "dlc.one", "dlc/one.pak", "one" );
        f.policy.deselectedOptionalComponents.insert( "dlc.one" );
        f.policy.deselectedOptionalComponents.insert( "core" );          // not optional: cannot be deselected
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "dlc/one.pak", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( GUCEF_NULL == FindOperation( f.plan, "dlc/two.pak", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "core.pak", TP::OPERATION_FETCH ) );

        f.policy.deselectedOptionalComponents.clear();
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "dlc/one.pak", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "dlc/two.pak", TP::OPERATION_FETCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestFilesAndDirectories( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "FilesAndDirectories" );

    GUCEF_TESTFW_TESTCASE( "a file becomes a directory and a directory becomes a file" )
    try
    {
        SFixture f;
        f.Installed( "core", "data", "data was a file" );
        f.Want( "core", "data/x.pak", "x" );
        f.Installed( "core", "cfg/a.ini", "a" );
        f.Installed( "core", "cfg/sub/b.ini", "b" );
        f.Want( "core", "cfg", "cfg is a file now" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( 3 == f.plan.totals.deleteCount && 2 == f.plan.totals.fetchCount );
        // the simulation checked that every delete comes before the placements it clears
        ASSERT_TRUE( TP::OPERATION_DELETE == f.plan.operations[ 0 ].type && TP::OPERATION_DELETE == f.plan.operations[ 2 ].type );
        ASSERT_TRUE( TP::OPERATION_FETCH == f.plan.operations[ 3 ].type );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "no move into a path that is in the way, the content is copied" )
    try
    {
        SFixture f;
        f.Installed( "core", "a", "same content" );
        f.Want( "core", "a/b", "same content" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        const TP::SOperation* op = FindOperation( f.plan, "a/b", TP::OPERATION_LOCAL_COPY );
        ASSERT_TRUE( GUCEF_NULL != op && "a" == op->sourcePath );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "a", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( 0 == f.plan.totals.moveCount );

        // a blocker that is itself moved away elsewhere
        SFixture g;
        g.Installed( "core", "a", "moved" );
        g.Want( "core", "a/b", "new" );
        g.Want( "core", "c", "moved" );
        ASSERT_TRUE( PlanAndSimulate( g ) );
        op = FindOperation( g.plan, "c", TP::OPERATION_MOVE );
        ASSERT_TRUE( GUCEF_NULL != op && "a" == op->sourcePath );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( g.plan, "a/b", TP::OPERATION_FETCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "in the way of a target file: unowned and protected files" )
    try
    {
        SFixture f;
        f.Unowned( "mods/my.txt", "mine" );
        f.Want( "core", "mods", "mods is a file now" );
        f.Unowned( "notes", "a file of the user" );
        f.Want( "core", "notes/readme.txt", "readme" );
        f.Installed( "store.base", "store", "store file" );
        f.Want( "core", "store/x", "x" );
        f.policy.protectedComponents.insert( "store.base" );
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( HasConflict( f.plan, "mods", TP::CONFLICT_PATH_BLOCKED_BY_UNOWNED ) );
        ASSERT_TRUE( HasConflict( f.plan, "notes/readme.txt", TP::CONFLICT_PATH_BLOCKED_BY_UNOWNED ) );
        ASSERT_TRUE( HasConflict( f.plan, "store/x", TP::CONFLICT_PATH_BLOCKED_BY_PROTECTED ) );
        ASSERT_TRUE( f.plan.operations.empty() );
        ASSERT_TRUE( "mods/my.txt" == f.plan.conflicts[ 0 ].otherPath );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestCaseInsensitiveTargets( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "CaseInsensitiveTargets" );

    GUCEF_TESTFW_TESTCASE( "target paths that are one file on the target" )
    try
    {
        SFixture f;
        f.Want( "core", "Data/A.pak", "upper" );
        f.Want( "core", "data/a.pak", "lower" );
        f.Want( "core", "Readme", "readme file" );
        f.Want( "core", "readme/more.txt", "more" );
        f.Want( "core", "other.pak", "other" );
        ASSERT_TRUE( f.Plan() );                    // a case sensitive target holds them all
        ASSERT_TRUE( f.plan.conflicts.empty() && 5 == f.plan.totals.fetchCount );

        f.policy.caseInsensitiveTarget = true;
        ASSERT_TRUE( f.Plan() );
        ASSERT_TRUE( HasConflict( f.plan, "Data/A.pak", TP::CONFLICT_CASE_COLLISION_IN_MANIFEST ) );
        ASSERT_TRUE( HasConflict( f.plan, "data/a.pak", TP::CONFLICT_CASE_COLLISION_IN_MANIFEST ) );
        ASSERT_TRUE( HasConflict( f.plan, "Readme", TP::CONFLICT_CASE_COLLISION_IN_MANIFEST ) );
        ASSERT_TRUE( HasConflict( f.plan, "readme/more.txt", TP::CONFLICT_CASE_COLLISION_IN_MANIFEST ) );
        ASSERT_TRUE( 1 == f.plan.operations.size() && GUCEF_NULL != FindOperation( f.plan, "other.pak", TP::OPERATION_FETCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "an existing file that differs only in case" )
    try
    {
        // the same content: kept, and the file under its old name is not deleted (it is the same file)
        SFixture f;
        f.policy.caseInsensitiveTarget = true;
        f.Installed( "core", "DATA/b.pak", "b" );
        f.Want( "core", "data/b.pak", "b" );
        ASSERT_TRUE( f.Plan() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "data/b.pak", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( 0 == f.plan.totals.deleteCount );
        ASSERT_TRUE( 1 == f.plan.notices.size() && TP::NOTICE_CASE_COLLISION_WITH_EXISTING == f.plan.notices[ 0 ].kind );
        ASSERT_TRUE( "data/b.pak" == f.plan.notices[ 0 ].path && "DATA/b.pak" == f.plan.notices[ 0 ].otherPath );

        // other content: replaced under the target name, still no delete of the old name
        SFixture g;
        g.policy.caseInsensitiveTarget = true;
        g.Installed( "core", "DATA/b.pak", "old b" );
        g.Want( "core", "data/b.pak", "new b" );
        ASSERT_TRUE( g.Plan() );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( g.plan, "data/b.pak", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( 0 == g.plan.totals.deleteCount );

        // the case sensitive plan of the same install deletes the old name: there they are two files
        g.policy.caseInsensitiveTarget = false;
        ASSERT_TRUE( PlanAndSimulate( g ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( g.plan, "DATA/b.pak", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( g.plan.notices.empty() );

        // in the way, in another case
        SFixture h;
        h.policy.caseInsensitiveTarget = true;
        h.Unowned( "Mods/x.txt", "x" );
        h.Want( "core", "mods", "mods file" );
        ASSERT_TRUE( h.Plan() );
        ASSERT_TRUE( HasConflict( h.plan, "mods", TP::CONFLICT_PATH_BLOCKED_BY_UNOWNED ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

static void
TestRefusals( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "Refusals" );

    GUCEF_TESTFW_TESTCASE( "invalid inputs" )
    try
    {
        SFixture f;
        f.Want( "core", "../escape", "x" );
        CReleaseValidationReport report;
        ASSERT_FALSE( TP::Plan( f.target, f.state, f.Scans(), f.policy, f.known, f.plan, &report ) );
        ASSERT_TRUE( report.HasError( CReleaseValidationReport::ISSUE_PATH_DOT_SEGMENT ) );
        ASSERT_TRUE( f.plan.operations.empty() );

        SFixture g;
        g.Want( "core", "a", "a" );
        TP::TScanResultVector scans;
        scans.push_back( TP::SScanResult( "a", true, 1, Sha256Hex( "a" ) ) );
        scans.push_back( TP::SScanResult( "a", true, 1, Sha256Hex( "b" ) ) );
        report.Clear();
        ASSERT_FALSE( TP::Plan( g.target, g.state, scans, g.policy, g.known, g.plan, &report ) );
        ASSERT_TRUE( report.HasError( CReleaseValidationReport::ISSUE_DUPLICATE_PATH ) );
        ASSERT_TRUE( g.plan.operations.empty() );

        // scan results and records of paths that are not valid are left alone
        scans.clear();
        scans.push_back( TP::SScanResult( "../outside", true, 1, Sha256Hex( "a" ) ) );
        scans.push_back( TP::SScanResult( "/etc/passwd", true, 1, Sha256Hex( "a" ) ) );
        g.state.SetFile( MakeRecord( "C:/Windows/system.dll", Sha256Hex( "w" ), "core" ) );
        ASSERT_TRUE( TP::Plan( g.target, g.state, scans, g.policy, g.known, g.plan ) );
        ASSERT_TRUE( 1 == g.plan.operations.size() && GUCEF_NULL != FindOperation( g.plan, "a", TP::OPERATION_FETCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

/** An install with every kind of operation, conflict and notice */
static SFixture
EverythingFixture( void )
{
    SFixture f;
    f.Component( "store.base", CReleaseComponent::OwnershipStore );
    f.Want( "store.base", "store/api.dll", "api" );
    f.Want( "store.base", "store/new.dll", "new api" );
    f.Installed( "store.base", "store/api.dll", "api" );
    f.Want( "core", "keep.pak", "keep" );
    f.Installed( "core", "keep.pak", "keep" );
    f.Want( "core", "bin/tool", "tool", true );
    f.Installed( "core", "bin/tool", "tool" );
    f.Want( "core", "moved/here.pak", "moved" );
    f.Installed( "core", "moved/from.pak", "moved" );
    f.Want( "core", "copy/of-keep.pak", "keep" );
    f.Want( "core", "fetch/a", "fetched twice" );
    f.Want( "core", "fetch/b", "fetched twice" );
    f.Installed( "core", "delete/me.pak", "old" );
    f.Unowned( "saves/one.sav", "save" );
    f.Installed( "core", "was/file", "file" );
    f.Want( "core", "was/file/now/dir.pak", "deep" );
    f.Unowned( "blocked/user.txt", "user" );
    f.Want( "core", "blocked", "wants to be a file" );
    f.known[ Sha256Hex( "from cache" ) ] = "cache/x";
    f.Want( "core", "cached.pak", "from cache" );
    f.policy.protectedComponents.insert( "store.base" );
    return f;
}

/*-------------------------------------------------------------------------*/

static void
TestCombinationsAndDeterminism( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "CombinationsAndDeterminism" );

    GUCEF_TESTFW_TESTCASE( "every operation in one plan" )
    try
    {
        SFixture f = EverythingFixture();
        ASSERT_TRUE( PlanAndSimulate( f ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "store/api.dll", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( HasConflict( f.plan, "store/new.dll", TP::CONFLICT_PROTECTED_COMPONENT_DIFFERS ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "keep.pak", TP::OPERATION_KEEP ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "bin/tool", TP::OPERATION_SET_ATTRIBUTES ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "moved/here.pak", TP::OPERATION_MOVE ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "copy/of-keep.pak", TP::OPERATION_LOCAL_COPY ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "fetch/a", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "fetch/b", TP::OPERATION_LOCAL_COPY ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "delete/me.pak", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "was/file", TP::OPERATION_DELETE ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "was/file/now/dir.pak", TP::OPERATION_FETCH ) );
        ASSERT_TRUE( HasConflict( f.plan, "blocked", TP::CONFLICT_PATH_BLOCKED_BY_UNOWNED ) );
        ASSERT_TRUE( GUCEF_NULL != FindOperation( f.plan, "cached.pak", TP::OPERATION_LOCAL_COPY ) );
        ASSERT_TRUE( 2 == f.plan.conflicts.size() );
        ASSERT_TRUE( 2 == f.plan.totals.keepCount && 1 == f.plan.totals.setAttributesCount && 1 == f.plan.totals.moveCount );
        ASSERT_TRUE( 2 == f.plan.totals.deleteCount && 2 == f.plan.totals.fetchCount && 3 == f.plan.totals.localCopyCount );
        ASSERT_TRUE( f.plan.totals.fetchStoredBytes == CORE::CString( "fetched twice" ).Length() + CORE::CString( "deep" ).Length() );

        CORE::CString text = TP::OperationTypeToString( TP::OPERATION_MOVE );
        ASSERT_TRUE( "move" == text );
        text = TP::SourceKindToString( TP::SOURCE_STAGED_FETCH );
        ASSERT_TRUE( "staged fetch" == text );
        text = TP::IssueKindToString( TP::CONFLICT_PATH_BLOCKED_BY_UNOWNED );
        ASSERT_FALSE( text.IsNULLOrEmpty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "the same input gives the same plan, in any order" )
    try
    {
        SFixture f = EverythingFixture();
        ASSERT_TRUE( f.Plan() );
        TP::SPlan first = f.plan;
        ASSERT_TRUE( f.Plan() );
        ASSERT_TRUE( first == f.plan );

        CTestRandom random( 1234 );
        for ( UInt32 round=0; round<20; ++round )
        {
            SFixture shuffled = EverythingFixture();
            for ( size_t c=0; c<shuffled.target.components.size(); ++c )
            {
                TReleaseFileEntryVector& files = shuffled.target.components[ c ].files;
                for ( size_t i=files.size(); i>1; --i )
                    std::swap( files[ i-1 ], files[ random.Below( (UInt32) i ) ] );
            }
            if ( shuffled.target.components.size() > 1 )
                std::swap( shuffled.target.components[ 0 ], shuffled.target.components[ random.Below( (UInt32) shuffled.target.components.size() ) ] );
            TP::TScanResultVector scans = shuffled.Scans();
            for ( size_t i=scans.size(); i>1; --i )
                std::swap( scans[ i-1 ], scans[ random.Below( (UInt32) i ) ] );
            TP::SPlan plan;
            ASSERT_TRUE( TP::Plan( shuffled.target, shuffled.state, scans, shuffled.policy, shuffled.known, plan ) );
            ASSERT_TRUE( first == plan );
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
TestLargeManifest( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "LargeManifest" );

    GUCEF_TESTFW_LONG_TESTCASE( "50000 files are planned in a sane time" )
    try
    {
        const UInt32 fileCount = 50000;
        SFixture f;
        f.target = MakeManifest( "big.product", "stable", 100 );
        for ( UInt32 c=0; c<5; ++c )
            AddComponent( f.target, "component" + CORE::ToString( c ) );
        for ( UInt32 i=0; i<fileCount; ++i )
        {
            CORE::CString path = "c" + CORE::ToString( i % 5 ) + "/dir" + CORE::ToString( i % 97 ) + "/file" + CORE::ToString( i ) + ".dat";
            CORE::CString content = "content " + CORE::ToString( i % 45000 );      // some content shared
            UInt32 kind = i % 10;
            CReleaseFileEntry entry = MakeEntry( path, 0 == kind ? "changed " + content : content );
            f.target.components[ i % 5 ].files.push_back( entry );
            if ( kind < 9 )            // a tenth is new
            {
                f.disk[ path ] = Sha256Hex( content );
                f.state.SetFile( MakeRecord( path, Sha256Hex( content ), "component" + CORE::ToString( i % 5 ) ) );
            }
        }
        for ( UInt32 i=0; i<2000; ++i )          // files the release no longer has
        {
            CORE::CString path = "old/file" + CORE::ToString( i ) + ".dat";
            f.disk[ path ] = Sha256Hex( "old " + CORE::ToString( i ) );
            f.state.SetFile( MakeRecord( path, f.disk[ path ], "component0" ) );
        }
        TP::TScanResultVector scans = f.Scans();

        UInt64 validateStart = MT::PrecisionTickCount();
        ASSERT_TRUE( f.target.IsValid() );
        Float64 validateMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - validateStart );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePlanner: " << fileCount << " files validated in " << validateMs << " ms" );

        UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( TP::Plan( f.target, f.state, scans, f.policy, f.known, f.plan ) );
        Float64 elapsedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePlanner: " << fileCount << " files planned in " << elapsedMs << " ms: keep " << f.plan.totals.keepCount <<
                   ", fetch " << f.plan.totals.fetchCount << ", local copy " << f.plan.totals.localCopyCount << ", move " << f.plan.totals.moveCount <<
                   ", delete " << f.plan.totals.deleteCount );
        ASSERT_TRUE( elapsedMs < 5000.0 );
        ASSERT_TRUE( f.plan.conflicts.empty() );
        ASSERT_TRUE( f.plan.operations.size() >= fileCount );
        ASSERT_TRUE( 2000 == f.plan.totals.deleteCount );

        CORE::CString error;
        ASSERT_TRUE( f.Simulate( error ) );
        if ( !error.IsNULLOrEmpty() )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePlanner: large plan: " << error );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/

void
PerformReleasePlannerTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "ReleasePlanner" );

    TestBasicOperations();
    TestSources();
    TestOwnership();
    TestFilesAndDirectories();
    TestCaseInsensitiveTargets();
    TestRefusals();
    TestCombinationsAndDeterminism();
    TestLargeManifest();
}

/*-------------------------------------------------------------------------*/
