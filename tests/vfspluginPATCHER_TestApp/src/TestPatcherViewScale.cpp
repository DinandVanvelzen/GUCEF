/*
 *  vfspluginPATCHER_TestApp: tests of the release view VFS plugin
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

#include <stdio.h>

#include "TestPatcherViewUtils.h"
#include "TestPatcherViewScale.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace PatcherViewTest;

namespace {

const UInt32 DirCount = 100;
const UInt32 SubDirCount = 10;
const UInt32 FilesPerSubDir = 100;
const UInt32 FileCount = DirCount * SubDirCount * FilesPerSubDir;   /**< 100,000 */
const UInt32 DistinctContents = 16;

/*-------------------------------------------------------------------------*/

CORE::CString
ScalePath( UInt32 dir, UInt32 subDir, UInt32 file )
{GUCEF_TRACE;

    char path[ 64 ];
    ::sprintf( path, "d%03u/s%02u/file_%05u.bin", (unsigned) dir, (unsigned) subDir, (unsigned) file );
    return path;
}

/*-------------------------------------------------------------------------*/

double
MsSince( UInt64 start )
{GUCEF_TRACE;

    return MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
}

/*-------------------------------------------------------------------------*/

void
TestLargeManifest( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_LONG_TESTCASE( "Scale: a manifest of 100,000 files mounts, stats and lists within a bound of time, with an index of bounded memory" )
    try
    {
        CTestRepository repository( "patcherview_scale" );
        ASSERT_TRUE( repository.IsUsable() );

        // the files share a few contents: the blobs are written once per content
        CORE::CDynamicBuffer contents[ DistinctContents ];
        for ( UInt32 c=0; c<DistinctContents; ++c )
        {
            contents[ c ] = MakeContent( 1000 + c, 32 + c );
            ASSERT_TRUE( WriteFileBytes( repository.GetBlobFilePath( Sha256Hex( contents[ c ] ), false ), contents[ c ] ) );
        }
        UInt32 n = 0;
        for ( UInt32 d=0; d<DirCount; ++d )
            for ( UInt32 s=0; s<SubDirCount; ++s )
                for ( UInt32 f=0; f<FilesPerSubDir; ++f, ++n )
                    repository.AddFile( ScalePath( d, s, f ), contents[ n % DistinctContents ], 0 == n % 1000 );

        CTestRepository::SPublishOptions options;
        options.writeBlobs = false;
        UInt64 start = MT::PrecisionTickCount();
        ASSERT_TRUE( repository.Publish( 1, options ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: published " << FileCount << " files in " << MsSince( start ) << " ms, manifest of " << repository.GetLastManifestBytes().GetDataSize() << " bytes" );

        TViewArchive archive;
        start = MT::PrecisionTickCount();
        ASSERT_TRUE( archive.LoadArchive( repository.MakePointerSettings(), "patcher-scale" ) );
        const double mountMs = MsSince( start );
        ASSERT_TRUE( !archive.GetRelease().IsNULL() );
        if ( archive.GetRelease().IsNULL() )
            return;
        const UInt64 indexBytes = archive.GetRelease()->index.GetMemoryBytes();
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: mounted " << FileCount << " files in " << mountMs << " ms, index of " << indexBytes << " bytes (" <<
            ( indexBytes / FileCount ) << " bytes per file)" );
        ASSERT_TRUE( FileCount == archive.GetRelease()->fileCount );
        // a generous bound for a debug build on a loaded machine
        ASSERT_TRUE( mountMs < 300000.0 );
        // a record of 64 bytes and the path: well below 128 bytes per file for these paths
        ASSERT_TRUE( indexBytes < (UInt64) FileCount * 128 );

        start = MT::PrecisionTickCount();
        for ( UInt32 i=0; i<FileCount; i += 97 )
        {
            const UInt32 d = i / ( SubDirCount * FilesPerSubDir );
            const UInt32 s = ( i / FilesPerSubDir ) % SubDirCount;
            const UInt32 f = i % FilesPerSubDir;
            if ( !archive.FileExists( ScalePath( d, s, f ) ) )
            {
                ASSERT_TRUE( false );
                break;
            }
        }
        ASSERT_FALSE( archive.FileExists( "d000/s00/file_99999.bin" ) );
        ASSERT_TRUE( archive.DirExists( "d099/s09" ) );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: " << ( FileCount / 97 + 1 ) << " stats in " << MsSince( start ) << " ms" );

        start = MT::PrecisionTickCount();
        CORE::CString::StringVector dirs;
        archive.GetDirList( dirs, CORE::CString::Empty, CORE::CString::Empty, false, false );
        ASSERT_TRUE( DirCount == dirs.size() );
        CORE::CString::StringVector files;
        archive.GetFileList( files, CORE::CString::Empty, "d042/s07", false, false );
        ASSERT_TRUE( FilesPerSubDir == files.size() );
        CORE::CString::StringVector all;
        archive.GetFileList( all, CORE::CString::Empty, CORE::CString::Empty, true, true );
        const double listMs = MsSince( start );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: listed " << all.size() << " files of " << ( DirCount * SubDirCount + DirCount ) << " directories in " << listMs << " ms" );
        ASSERT_TRUE( FileCount == all.size() );
        ASSERT_TRUE( listMs < 300000.0 );

        // a few files read, the executable bit of a file of the large manifest
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( ReadArchiveFile( archive, ScalePath( 0, 0, 0 ), content ) && SameBytes( content, contents[ 0 ] ) );
        ASSERT_TRUE( ReadArchiveFile( archive, ScalePath( 99, 9, 99 ), content ) && SameBytes( content, contents[ ( FileCount - 1 ) % DistinctContents ] ) );
        CORE::CResourceMetaData metaData;
        ASSERT_TRUE( archive.GetFileMetaData( ScalePath( 10, 0, 0 ), metaData ) && metaData.hasIsExecutable && metaData.isExecutable );
        metaData.Clear();
        ASSERT_TRUE( archive.GetFileMetaData( ScalePath( 10, 0, 1 ), metaData ) && metaData.hasIsExecutable && !metaData.isExecutable );

        // a stricter limit of files than the manifest has is refused
        TViewSettings strict = repository.MakePointerSettings();
        strict.maxFiles = FileCount - 1;
        ASSERT_TRUE( ExpectLoadFailure( strict, TLoadResult::LOADRESULT_INVALID_DOCUMENT, "more files than maxFiles" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}; /* anonymous namespace */

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPatcherViewScaleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "vfspluginPATCHER.Scale" );

    TestLargeManifest();
}

/*-------------------------------------------------------------------------*/
