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

#ifndef GUCEF_PATCHER_CINSTALLSCANNER_H
#include "gucefPATCHER_CInstallScanner.h"
#define GUCEF_PATCHER_CINSTALLSCANNER_H
#endif /* GUCEF_PATCHER_CINSTALLSCANNER_H ? */

#include "TestPatcherUtils.h"
#include "TestScratchInstall.h"
#include "TestReleaseSource.h"
#include "TestInstallScanner.h"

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

static const TP::SScanResult*
FindScan( const TP::TScanResultVector& results, const CORE::CString& path )
{
    for ( size_t i=0; i<results.size(); ++i )
        if ( results[ i ].path == path )
            return &results[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The install state a verified scan gives: one record per hashed file, with its stamp */
static CInstallState
StateFromScan( const TP::TScanResultVector& results )
{
    CInstallState state;
    for ( size_t i=0; i<results.size(); ++i )
    {
        const TP::SScanResult& scan = results[ i ];
        if ( !scan.exists || TP::UnknownDigest == scan.sha256 )
            continue;
        state.SetFile( MakeRecord( scan.path, scan.sha256, "main", false, scan.size, scan.modifiedUtc ) );
    }
    return state;
}

/*-------------------------------------------------------------------------*/

static CInstallScanner::SSettings
ScannerSettings( const CORE::CString& poolName, UInt32 threads, UInt32 inFlight, bool verifyMode )
{
    CInstallScanner::SSettings settings;
    settings.threadPoolName = poolName;
    settings.threads = threads;
    settings.maxFilesInFlight = inFlight;
    settings.verifyMode = verifyMode;
    return settings;
}

/*-------------------------------------------------------------------------*/

static bool
SetModifiedTime( CScratchInstall& install, const CORE::CString& path, UInt64 modifiedUtc )
{
    CORE::CResourceMetaData metaData;
    metaData.hasModifiedDateTime = true;
    metaData.modifiedDateTime.FromUnixEpochBasedTicksInMillisecs( modifiedUtc );
    return CORE::SetFileMetaData( install.DiskPath( path ), metaData );
}

/*-------------------------------------------------------------------------*/

/** A listener that acts at the first progress tick (after the listing, before any file is hashed) and counts events */
class CScanListener : public IUpdateStageListener
{
    public:

    CInstallScanner* scanner;
    CScratchInstall* install;
    CORE::CString deleteAtStart;
    bool cancelAtStart;
    UInt32 cancelAfterHashed;
    UInt32 ticks;
    UInt32 hashed;
    UInt32 vanished;
    UInt32 trusted;

    CScanListener( void ) : scanner( GUCEF_NULL ), install( GUCEF_NULL ), deleteAtStart(), cancelAtStart( false ), cancelAfterHashed( 0 ),
                            ticks( 0 ), hashed( 0 ), vanished( 0 ), trusted( 0 ) {}

    virtual void OnStageFileEvent( const SFileEvent& fileEvent ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( FILE_SCAN_HASHED == fileEvent.kind )
        {
            ++hashed;
            if ( cancelAfterHashed > 0 && hashed == cancelAfterHashed )
                scanner->RequestCancellation();
        }
        else
        if ( FILE_SCAN_VANISHED == fileEvent.kind )
            ++vanished;
        else
        if ( FILE_SCAN_TRUSTED == fileEvent.kind )
            ++trusted;
    }

    virtual void OnStageProgress( void ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( 0 == ticks++ )
        {
            if ( !deleteAtStart.IsNULLOrEmpty() )
                CORE::DeleteFile( install->DiskPath( deleteAtStart ) );
            if ( cancelAtStart )
                scanner->RequestCancellation();
        }
    }
};

/*-------------------------------------------------------------------------*/

void
PerformInstallScannerTests( void )
{
    GUCEF_TESTFW_SUITE_SCOPE( "InstallScanner" );

    GUCEF_TESTFW_TESTCASE( "a scan hashes every file, gives size, time and SHA-256, and leaves .patch out" )
    try
    {
        CScratchInstall install( "Scan" );
        ASSERT_TRUE( install.IsMounted() );
        ASSERT_TRUE( install.WriteFile( "a.txt", "alpha" ) );
        ASSERT_TRUE( install.WriteFile( "dir/sub/b.bin", "bravo bravo" ) );
        ASSERT_TRUE( install.WriteFile( "empty.dat", "" ) );
        ASSERT_TRUE( install.WriteFile( "caf\xC3\xA9/na\xC3\xAFve \xE2\x82\xAC.txt", "pri\xC3\xA8re \xE2\x82\xAC" ) );
        ASSERT_TRUE( install.WriteFile( ".patch/state.json", "{}" ) );
        ASSERT_TRUE( install.WriteFile( ".patch/stage/2/a.txt", "staged" ) );

        CInstallScanner scanner;
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, false ) );
        TP::TScanResultVector results;
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), CInstallState(), results ) );
        ASSERT_TRUE( 4 == results.size() );
        const TP::SScanResult* unicode = FindScan( results, "caf\xC3\xA9/na\xC3\xAFve \xE2\x82\xAC.txt" );
        ASSERT_TRUE( GUCEF_NULL != unicode && 11 == unicode->size && Sha256Hex( "pri\xC3\xA8re \xE2\x82\xAC" ) == unicode->sha256 );
        const TP::SScanResult* a = FindScan( results, "a.txt" );
        const TP::SScanResult* b = FindScan( results, "dir/sub/b.bin" );
        const TP::SScanResult* e = FindScan( results, "empty.dat" );
        ASSERT_TRUE( GUCEF_NULL != a && GUCEF_NULL != b && GUCEF_NULL != e );
        ASSERT_TRUE( a->exists && 5 == a->size && Sha256Hex( "alpha" ) == a->sha256 && 0 != a->modifiedUtc );
        ASSERT_TRUE( b->exists && 11 == b->size && Sha256Hex( "bravo bravo" ) == b->sha256 );
        ASSERT_TRUE( e->exists && 0 == e->size && Sha256Hex( "" ) == e->sha256 );
        ASSERT_TRUE( 4 == scanner.GetProgress().filesHashed );
        ASSERT_TRUE( 4 == scanner.GetProgress().filesListed );
        ASSERT_TRUE( scanner.GetIssues().empty() );

        // a recorded file that is not there is given as not existing
        CInstallState state = StateFromScan( results );
        state.SetFile( MakeRecord( "gone.txt", Sha256Hex( "gone" ), "main", false, 4, 1 ) );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), state, results ) );
        const TP::SScanResult* gone = FindScan( results, "gone.txt" );
        ASSERT_TRUE( GUCEF_NULL != gone && !gone->exists );
        ASSERT_TRUE( 1 == scanner.GetProgress().filesMissing );

        // a root that is not there is an install without files
        ASSERT_TRUE( scanner.Scan( install.VfsPath( "nothing/here" ), CInstallState(), results ) );
        ASSERT_TRUE( results.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "stamps that match the record skip the rehash, other files and verify mode hash" )
    try
    {
        CScratchInstall install( "ScanStamps" );
        ASSERT_TRUE( install.IsMounted() );
        for ( UInt32 i=0; i<20; ++i )
            ASSERT_TRUE( install.WriteFile( "f" + CORE::ToString( i ) + ".txt", "content " + CORE::ToString( i ) ) );

        CInstallScanner scanner;
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, false ) );
        TP::TScanResultVector first;
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), CInstallState(), first ) );
        ASSERT_TRUE( 20 == scanner.GetProgress().filesHashed );

        const CInstallState state = StateFromScan( first );
        TP::TScanResultVector second;
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), state, second ) );
        ASSERT_TRUE( 0 == scanner.GetProgress().filesHashed );
        ASSERT_TRUE( 20 == scanner.GetProgress().filesTrusted );
        ASSERT_TRUE( 0 == scanner.GetProgress().bytesHashed );
        ASSERT_TRUE( 20 == second.size() );
        for ( size_t i=0; i<first.size(); ++i )
            ASSERT_TRUE( first[ i ].sha256 == second[ i ].sha256 && first[ i ].path == second[ i ].path );

        // a record without a digest, a record of another size and an unrecorded file are hashed
        CInstallState partial = state;
        CInstallState::SFileRecord noDigest = *state.FindFile( "f1.txt" );
        noDigest.sha256.Clear();
        partial.SetFile( noDigest );
        CInstallState::SFileRecord otherSize = *state.FindFile( "f2.txt" );
        otherSize.size += 1;
        partial.SetFile( otherSize );
        partial.RemoveFile( "f3.txt" );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), partial, second ) );
        ASSERT_TRUE( 3 == scanner.GetProgress().filesHashed );

        // verify mode hashes everything
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, true ) );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), state, second ) );
        ASSERT_TRUE( 20 == scanner.GetProgress().filesHashed );
        ASSERT_TRUE( 0 == scanner.GetProgress().filesTrusted );

        // files that are neither recorded nor of interest are not read
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, false ) );
        CReleaseDocumentRules::TPathSet interest;
        interest.insert( "f5.txt" );
        scanner.SetPathsOfInterest( interest );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), CInstallState(), second ) );
        ASSERT_TRUE( 1 == scanner.GetProgress().filesHashed );
        ASSERT_TRUE( 19 == scanner.GetProgress().filesNotOfInterest );
        const TP::SScanResult* other = FindScan( second, "f6.txt" );
        ASSERT_TRUE( GUCEF_NULL != other && other->exists && TP::UnknownDigest == other->sha256 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "changed content of the same size is found only in verify mode or by its modification time" )
    try
    {
        CScratchInstall install( "ScanChanged" );
        ASSERT_TRUE( install.IsMounted() );
        ASSERT_TRUE( install.WriteFile( "data.pak", "original content" ) );
        ASSERT_TRUE( install.WriteFile( "other.pak", "other" ) );

        CInstallScanner scanner;
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, false ) );
        TP::TScanResultVector results;
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), CInstallState(), results ) );
        const CInstallState state = StateFromScan( results );
        const UInt64 stamp = state.FindFile( "data.pak" )->modifiedUtc;

        // the same size, other bytes, the time put back: the stamp matches, the recorded digest stands
        ASSERT_TRUE( install.WriteFile( "data.pak", "tampered content" ) );
        ASSERT_TRUE( SetModifiedTime( install, "data.pak", stamp ) );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), state, results ) );
        ASSERT_TRUE( Sha256Hex( "original content" ) == FindScan( results, "data.pak" )->sha256 );
        ASSERT_TRUE( 0 == scanner.GetProgress().filesHashed );

        // verify mode finds it
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, true ) );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), state, results ) );
        ASSERT_TRUE( Sha256Hex( "tampered content" ) == FindScan( results, "data.pak" )->sha256 );

        // so does another modification time
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 8, false ) );
        ASSERT_TRUE( SetModifiedTime( install, "data.pak", stamp + 5000 ) );
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), state, results ) );
        ASSERT_TRUE( Sha256Hex( "tampered content" ) == FindScan( results, "data.pak" )->sha256 );
        ASSERT_TRUE( 1 == scanner.GetProgress().filesHashed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a file that vanishes while the scan runs is reported and the scan goes on" )
    try
    {
        CScratchInstall install( "ScanVanish" );
        ASSERT_TRUE( install.IsMounted() );
        for ( UInt32 i=0; i<10; ++i )
            ASSERT_TRUE( install.WriteFile( "f" + CORE::ToString( i ) + ".txt", "content " + CORE::ToString( i ) ) );

        CInstallScanner scanner;
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 1, false ) );
        CScanListener listener;
        listener.scanner = &scanner;
        listener.install = &install;
        listener.deleteAtStart = "f4.txt";
        scanner.SetListener( &listener );
        TP::TScanResultVector results;
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), CInstallState(), results ) );
        const TP::SScanResult* gone = FindScan( results, "f4.txt" );
        ASSERT_TRUE( GUCEF_NULL != gone && !gone->exists );
        ASSERT_TRUE( 1 == scanner.GetIssues().size() );
        ASSERT_TRUE( CInstallScanner::ISSUE_VANISHED == scanner.GetIssues()[ 0 ].kind );
        ASSERT_TRUE( 1 == listener.vanished );
        ASSERT_TRUE( 9 == listener.hashed );
        ASSERT_TRUE( 10 == results.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a cancelled scan stops, before the hashing and in the middle of it" )
    try
    {
        CScratchInstall install( "ScanCancel" );
        ASSERT_TRUE( install.IsMounted() );
        for ( UInt32 i=0; i<60; ++i )
            ASSERT_TRUE( install.WriteFile( "f" + CORE::ToString( i ) + ".txt", "content " + CORE::ToString( i ) ) );

        CInstallScanner scanner;
        scanner.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 2, false ) );
        TP::TScanResultVector results;
        {
            CScanListener listener;
            listener.scanner = &scanner;
            listener.cancelAtStart = true;
            scanner.SetListener( &listener );
            ASSERT_FALSE( scanner.Scan( install.GetRoot(), CInstallState(), results ) );
            ASSERT_TRUE( scanner.GetProgress().cancelled );
            ASSERT_TRUE( results.empty() );
            ASSERT_TRUE( 0 == listener.hashed );
        }
        {
            CInstallScanner again;
            again.SetSettings( ScannerSettings( "patcher.test.cpu", 2, 2, false ) );
            CScanListener listener;
            listener.scanner = &again;
            listener.cancelAfterHashed = 5;
            again.SetListener( &listener );
            ASSERT_FALSE( again.Scan( install.GetRoot(), CInstallState(), results ) );
            ASSERT_TRUE( again.GetProgress().cancelled );
            ASSERT_TRUE( again.GetProgress().filesHashed < 60 );
            ASSERT_FALSE( again.GetProgress().running );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_TESTCASE( "a large file is hashed in chunks: the buffer stays at the chunk size" )
    try
    {
        CScratchInstall install( "ScanLarge" );
        ASSERT_TRUE( install.IsMounted() );
        CORE::CString sha256;
        const UInt64 size = 48 * 1024 * 1024 + 12345;
        ASSERT_TRUE( WritePatternFile( install.DiskPath( "big/huge.bin" ), size, 7, sha256 ) );

        CInstallScanner scanner;
        CInstallScanner::SSettings settings = ScannerSettings( "patcher.test.cpu", 2, 4, false );
        settings.chunkSize = 256 * 1024;
        scanner.SetSettings( settings );
        TP::TScanResultVector results;
        ASSERT_TRUE( scanner.Scan( install.GetRoot(), CInstallState(), results ) );
        ASSERT_TRUE( 1 == results.size() );
        ASSERT_TRUE( size == results[ 0 ].size && sha256 == results[ 0 ].sha256 );
        ASSERT_TRUE( scanner.GetProgress().peakChunkBufferBytes <= settings.chunkSize );
        ASSERT_TRUE( size == scanner.GetProgress().bytesHashed );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;

    GUCEF_TESTFW_LONG_TESTCASE( "a scan on a pool of one thread gives what a scan on a pool of eight gives" )
    try
    {
        CScratchInstall install( "ScanParallel" );
        ASSERT_TRUE( install.IsMounted() );
        CTestRandom random( 99 );
        for ( UInt32 i=0; i<300; ++i )
        {
            const CORE::CString content = MakePattern( random.Below( 3000 ), i + 1 );
            ASSERT_TRUE( install.WriteFile( "d" + CORE::ToString( i % 7 ) + "/f" + CORE::ToString( i ) + ".dat", content ) );
        }
        CORE::CString sha256;
        ASSERT_TRUE( WritePatternFile( install.DiskPath( "big.bin" ), 3 * 1024 * 1024 + 7, 3, sha256 ) );

        CInstallScanner serial;
        CInstallScanner::SSettings serialSettings = ScannerSettings( "patcher.test.cpu1", 1, 1, false );
        serialSettings.chunkSize = 64 * 1024;
        serial.SetSettings( serialSettings );
        TP::TScanResultVector one;
        ASSERT_TRUE( serial.Scan( install.GetRoot(), CInstallState(), one ) );

        CInstallScanner parallel;
        CInstallScanner::SSettings parallelSettings = ScannerSettings( "patcher.test.cpu8", 8, 16, false );
        parallelSettings.chunkSize = 64 * 1024;
        parallel.SetSettings( parallelSettings );
        TP::TScanResultVector eight;
        ASSERT_TRUE( parallel.Scan( install.GetRoot(), CInstallState(), eight ) );

        ASSERT_TRUE( 301 == one.size() && one.size() == eight.size() );
        for ( size_t i=0; i<one.size(); ++i )
        {
            ASSERT_TRUE( one[ i ].path == eight[ i ].path );
            ASSERT_TRUE( one[ i ].exists == eight[ i ].exists );
            ASSERT_TRUE( one[ i ].size == eight[ i ].size );
            ASSERT_TRUE( one[ i ].sha256 == eight[ i ].sha256 );
            ASSERT_TRUE( one[ i ].modifiedUtc == eight[ i ].modifiedUtc );
        }
        ASSERT_TRUE( sha256 == FindScan( eight, "big.bin" )->sha256 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END;
}

/*-------------------------------------------------------------------------*/
