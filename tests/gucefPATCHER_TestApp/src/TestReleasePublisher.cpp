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

#include <string.h>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#if ( ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_ANDROID ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS ) )
  #include <sys/stat.h>
  #define PATCHER_TEST_POSIX
#endif

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_PATCHER_CRELEASEBLOBIO_H
#include "gucefPATCHER_CReleaseBlobIO.h"
#define GUCEF_PATCHER_CRELEASEBLOBIO_H
#endif /* GUCEF_PATCHER_CRELEASEBLOBIO_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "TestPatcherUtils.h"
#include "TestPublisherFixture.h"
#include "TestReleasePublisher.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

namespace {

const UInt64 BigFileSize = 3 * 1024 * 1024 + 123;

/*-------------------------------------------------------------------------*/

CORE::CString
Repeat( const CORE::CString& text, UInt32 times )
{GUCEF_TRACE;
    CORE::CString result;
    for ( UInt32 i=0; i<times; ++i )
        result += text;
    return result;
}

/*-------------------------------------------------------------------------*/

/**
 *  The tree of the end to end tests: directories several levels deep, a file of no bytes, two files with one content,
 *  an executable, a file of a few MiB, names that are not ASCII, a compressed type, and the reserved directory
 */
bool
WriteStandardTree( const CPublisherFixture& fixture )
{GUCEF_TRACE;
    const CORE::CString same = Repeat( "the same content in two places\n", 50 );
    bool ok = fixture.WriteSourceFile( "readme.txt", Repeat( "hello release, this text compresses well\n", 200 ) ) &&
              fixture.WriteSourceFile( "bin/tool.sh", "#!/bin/sh\necho tool\n" ) &&
              fixture.WriteSourceFile( "data/empty.dat", "" ) &&
              fixture.WriteSourceFile( "data/dup_a.txt", same ) &&
              fixture.WriteSourceFile( "data/deep/er/dup_b.txt", same ) &&
              fixture.WritePseudoRandomFile( "data/big.bin", BigFileSize, 7 ) &&
              fixture.WritePseudoRandomFile( "media/picture.png", 10 * 1024, 11 ) &&
              fixture.WriteSourceFile( "\xC3\xBCn\xC3\xAF" "c\xC3\xB6" "d\xC3\xA9/\xD1\x84\xD0\xB0\xD0\xB9\xD0\xBB.txt", "unicode names\n" ) &&
              fixture.WriteSourceFile( "\xE6\x97\xA5\xE6\x9C\xAC/\xE3\x83\x87\xE3\x83\xBC\xE3\x82\xBF.bin", "12345" ) &&
              fixture.WriteSourceFile( ".patch/state.json", "{}" );
    #ifdef PATCHER_TEST_POSIX
    ok = ok && fixture.SetExecutable( "bin/tool.sh" );
    #endif
    return ok;
}

const UInt32 StandardTreeFiles = 9;         /**< .patch not counted */
const UInt32 StandardTreeBlobs = 8;         /**< the two files with one content share a blob */

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings
StandardSettings( const CPublisherFixture& fixture, UInt64 sequence )
{GUCEF_TRACE;
    CReleasePublisherSettings settings = fixture.MakeSettings( "game.one", "live", sequence );
    settings.zlibBelowBytes = 1024 * 1024;
    settings.treeSidecarFromBytes = 1024 * 1024;
    settings.leavesPerTask = 8;
    settings.platforms.push_back( CReleaseManifest::SPlatform( "linux", "x86_64" ) );
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
HasErrorWith( const CReleasePublishResult& result, const char* text )
{GUCEF_TRACE;
    for ( size_t i=0; i<result.errors.size(); ++i )
        if ( result.errors[ i ].HasSubstr( text ) >= 0 )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
WaitFor( const CORE::CFutureResult& future, UInt32 timeoutInMs )
{GUCEF_TRACE;
    const UInt64 start = MT::PrecisionTickCount();
    while ( !future.IsReady() )
    {
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > timeoutInMs )
            return false;
        MT::ThreadDelay( 2 );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

/** Waits until the publish hashes; false when it ended or the time ran out first */
bool
WaitUntilHashing( const CReleasePublisher& publisher, UInt32 timeoutInMs )
{GUCEF_TRACE;
    const UInt64 start = MT::PrecisionTickCount();
    for ( ;; )
    {
        CReleasePublishProgress::SCounters counters = publisher.GetProgress();
        if ( CReleasePublishProgress::PHASE_HASHING == counters.phase && counters.bytesHashed > 0 )
            return true;
        if ( CReleasePublishProgress::PHASE_DONE == counters.phase || !publisher.IsBusy() )
            return false;
        if ( MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start ) > timeoutInMs )
            return false;
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

/** Whether every blob of the manifest is in the repository and holds the content of the manifest */
bool
AllBlobsHoldTheirContent( const CPublisherFixture& fixture, const CReleaseManifest& manifest )
{GUCEF_TRACE;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    for ( size_t c=0; c<manifest.components.size(); ++c )
    {
        for ( size_t f=0; f<manifest.components[ c ].files.size(); ++f )
        {
            const CReleaseFileEntry& entry = manifest.components[ c ].files[ f ];
            CORE::CString blobPath;
            if ( !CRepositoryLayout::GetBlobPath( entry.blob, entry.encoding, blobPath ) )
                return false;
            UInt8 sha[ 32 ];
            UInt64 contentSize = 0;
            CORE::CDynamicBuffer leaves;
            CORE::CString error;
            CORE::CString root;
            if ( !CReleaseBlobIO::HashBlob( vfs, fixture.GetRepository().GetVfsPath( blobPath ), entry.encoding, 1024 * 1024, sha, contentSize, &leaves, GUCEF_NULL, error ) ||
                 contentSize != entry.size || CORE::ConvertBytesToLowerHexString( sha, 32 ) != entry.sha256 ||
                 !CReleaseBlobIO::ComputeMerkleRoot( contentSize, static_cast< const UInt8* >( leaves.GetConstBufferPtr() ), root ) || root != entry.merkleRoot )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "the blob of " << entry.path << " does not hold its content: " << error );
                return false;
            }
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{GUCEF_TRACE;
    return a.GetDataSize() == b.GetDataSize() && 0 == ::memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() );
}

}

/*-------------------------------------------------------------------------*/

void
PerformReleasePublisherTests( void )
{GUCEF_TRACE;
    GUCEF_TESTFW_SUITE_SCOPE( "ReleasePublisher" );

    if ( !IsSignatureCodecAvailable() || !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ReleasePublisher tests: the ed25519 or the json codec is not there, the tests are not run" );
        return;
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    GUCEF_TESTFW_TESTCASE( "a published tree: every blob holds its content, the manifest and pointer verify and agree, and republishing writes nothing new" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_e2e" );
        ASSERT_TRUE( fixture.IsReady() );
        ASSERT_TRUE( WriteStandardTree( fixture ) );

        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( StandardSettings( fixture, 1 ), result ) );
        ASSERT_TRUE( result.success && !result.cancelled && result.errors.empty() );
        ASSERT_TRUE( 1 == result.sequence && 0 == result.previousSequence );
        ASSERT_TRUE( StandardTreeFiles == result.counters.filesTotal && StandardTreeFiles == result.counters.filesDone );
        ASSERT_TRUE( StandardTreeBlobs == result.counters.blobsWritten );
        ASSERT_TRUE( 1 == result.counters.blobsReused );                   // the second file of one content
        ASSERT_TRUE( 1 == result.counters.treesWritten );                  // the big file only
        ASSERT_TRUE( StandardTreeBlobs == fixture.CountBlobs() );
        ASSERT_TRUE( 1 == fixture.CountTreeFiles() );
        ASSERT_TRUE( 0 == fixture.CountTemporaryFiles() );

        CReleaseManifest manifest;
        CORE::CDynamicBuffer manifestBytes;
        CChannelPointer pointer;
        ASSERT_TRUE( ReadPublishedManifest( fixture, "game.one", "live", manifest, manifestBytes, pointer ) );
        ASSERT_TRUE( SameBytes( manifestBytes, result.manifestBytes ) );
        ASSERT_TRUE( pointer.IsValid() && pointer.IsConsistentWith( manifest, CReleaseRepository::Sha256Hex( manifestBytes ) ) );
        ASSERT_TRUE( pointer.manifestName == result.manifestName && 1 == pointer.sequence );
        ASSERT_TRUE( manifest.IsValid() && 1 == manifest.sequence && manifest.createdUtc == 1764000000001ULL );
        ASSERT_TRUE( StandardTreeFiles == manifest.GetFileCount() );
        ASSERT_TRUE( manifest.SupportsPlatform( "linux", "x86_64" ) && !manifest.SupportsPlatform( "mswin", "x86_64" ) );
        ASSERT_TRUE( 1 == manifest.components.size() && "base" == manifest.components[ 0 ].name && !manifest.components[ 0 ].IsStoreOwned() );
        ASSERT_TRUE( GUCEF_NULL == manifest.FindFile( ".patch/state.json" ) );

        // every entry against the file it came from, hashed here without the publisher
        for ( size_t f=0; f<manifest.components[ 0 ].files.size(); ++f )
        {
            const CReleaseFileEntry& entry = manifest.components[ 0 ].files[ f ];
            const CORE::CString sourcePath = fixture.SourceFile( entry.path );
            ASSERT_TRUE( entry.size == CORE::FileSize( sourcePath ) );
            ASSERT_TRUE( entry.sha256 == Sha256OfFile( sourcePath ) );
            ASSERT_TRUE( entry.merkleRoot == MerkleRootOfFile( sourcePath ) );
            ASSERT_TRUE( entry.blob == entry.sha256 );
        }
        ASSERT_TRUE( AllBlobsHoldTheirContent( fixture, manifest ) );

        const CReleaseFileEntry* empty = manifest.FindFile( "data/empty.dat" );
        const CReleaseFileEntry* dupA = manifest.FindFile( "data/dup_a.txt" );
        const CReleaseFileEntry* dupB = manifest.FindFile( "data/deep/er/dup_b.txt" );
        const CReleaseFileEntry* big = manifest.FindFile( "data/big.bin" );
        const CReleaseFileEntry* readme = manifest.FindFile( "readme.txt" );
        const CReleaseFileEntry* picture = manifest.FindFile( "media/picture.png" );
        const CReleaseFileEntry* tool = manifest.FindFile( "bin/tool.sh" );
        const CReleaseFileEntry* unicode = manifest.FindFile( "\xC3\xBCn\xC3\xAF" "c\xC3\xB6" "d\xC3\xA9/\xD1\x84\xD0\xB0\xD0\xB9\xD0\xBB.txt" );
        ASSERT_TRUE( GUCEF_NULL != empty && GUCEF_NULL != dupA && GUCEF_NULL != dupB && GUCEF_NULL != big && GUCEF_NULL != readme &&
                     GUCEF_NULL != picture && GUCEF_NULL != tool && GUCEF_NULL != unicode );
        if ( GUCEF_NULL != empty && GUCEF_NULL != dupA && GUCEF_NULL != dupB && GUCEF_NULL != big && GUCEF_NULL != readme &&
             GUCEF_NULL != picture && GUCEF_NULL != tool && GUCEF_NULL != unicode )
        {
            ASSERT_TRUE( 0 == empty->size && CReleaseDocumentRules::EmptySha256Hex == empty->sha256 && "identity" == empty->encoding );
            ASSERT_TRUE( dupA->blob == dupB->blob && dupA->encoding == dupB->encoding && dupA->storedSize == dupB->storedSize );
            ASSERT_TRUE( "identity" == big->encoding && BigFileSize == big->storedSize );
            ASSERT_TRUE( "zlib" == readme->encoding && readme->storedSize < readme->size );
            ASSERT_TRUE( "identity" == picture->encoding );
            #ifdef PATCHER_TEST_POSIX
            ASSERT_TRUE( tool->executable );
            #endif
            ASSERT_FALSE( readme->executable );

            CORE::CString treePath;
            UInt64 treeSize = 0;
            ASSERT_TRUE( CRepositoryLayout::GetBlobTreePath( big->blob, treePath ) && fixture.GetRepository().GetFileSize( treePath, treeSize ) );
            ASSERT_TRUE( treeSize == CReleaseBlobIO::GetLeafCount( BigFileSize ) * 32 );
        }

        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( 1 == report.pointersChecked && 1 == report.manifestsChecked && StandardTreeBlobs == report.blobsChecked );

        // republished unchanged: no new blob, the next sequence
        CReleasePublishResult again;
        ASSERT_TRUE( fixture.Publish( StandardSettings( fixture, 0 ), again ) );
        ASSERT_TRUE( 2 == again.sequence && 1 == again.previousSequence );
        ASSERT_TRUE( 0 == again.counters.blobsWritten && 0 == again.counters.treesWritten );
        ASSERT_TRUE( StandardTreeFiles == again.counters.blobsReused );
        ASSERT_TRUE( StandardTreeBlobs == fixture.CountBlobs() );

        // one file changed: one new blob
        ASSERT_TRUE( fixture.WriteSourceFile( "readme.txt", Repeat( "the second release of the text\n", 100 ) ) );
        CReleasePublishResult changed;
        ASSERT_TRUE( fixture.Publish( StandardSettings( fixture, 7 ), changed ) );
        ASSERT_TRUE( 7 == changed.sequence && 2 == changed.previousSequence );
        ASSERT_TRUE( 1 == changed.counters.blobsWritten );
        ASSERT_TRUE( StandardTreeBlobs + 1 == fixture.CountBlobs() );
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( 3 == report.manifestsChecked );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "zlib blobs decode back to the content of their files" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_zlib" );
        ASSERT_TRUE( fixture.IsReady() && WriteStandardTree( fixture ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "more/text.txt", Repeat( "zlib makes this smaller ", 1000 ) ) );
        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( StandardSettings( fixture, 1 ), result ) );

        UInt32 zlibBlobs = 0;
        for ( size_t f=0; f<result.manifest.components[ 0 ].files.size(); ++f )
        {
            const CReleaseFileEntry& entry = result.manifest.components[ 0 ].files[ f ];
            if ( "zlib" != entry.encoding )
                continue;
            ++zlibBlobs;
            CORE::CString blobPath;
            CORE::CString error;
            CRepositoryLayout::GetBlobPath( entry.blob, entry.encoding, blobPath );
            ASSERT_TRUE( blobPath.EndsWith( ".z" ) );
            const CORE::CString decodedVfsPath = fixture.GetRepository().GetVfsPath( "decoded.bin" );
            ASSERT_TRUE( CReleaseBlobIO::ZlibDecodeFile( vfs, fixture.GetRepository().GetVfsPath( blobPath ), decodedVfsPath, 64 * 1024, error ) );
            CORE::CDynamicBuffer decoded;
            CORE::CDynamicBuffer original;
            ASSERT_TRUE( fixture.ReadRepositoryFile( "decoded.bin", decoded ) );
            ASSERT_TRUE( original.LoadContentFromFile( fixture.SourceFile( entry.path ) ) );
            ASSERT_TRUE( SameBytes( decoded, original ) );
            fixture.DeleteRepositoryFile( "decoded.bin" );
        }
        ASSERT_TRUE( zlibBlobs >= 4 );          // the larger text files; tiny files that zlib does not make smaller are stored as identity
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the same input, creation time and key give byte identical manifests and signatures" )
    try
    {
        CPublisherFixture first( "patcher_publish_det_a" );
        CPublisherFixture second( "patcher_publish_det_b" );
        ASSERT_TRUE( first.IsReady() && second.IsReady() && WriteStandardTree( first ) && WriteStandardTree( second ) );
        CReleasePublishResult a;
        CReleasePublishResult b;
        ASSERT_TRUE( first.Publish( StandardSettings( first, 3 ), a ) );
        CReleasePublisher publisher( vfs );
        ASSERT_TRUE( publisher.Publish( StandardSettings( second, 3 ), first.GetSeed(), b ) );
        ASSERT_TRUE( SameBytes( a.manifestBytes, b.manifestBytes ) && a.manifestBytes.GetDataSize() > 0 );
        ASSERT_TRUE( a.manifestName == b.manifestName );
        ASSERT_TRUE( SameBytes( a.pointerBytes, b.pointerBytes ) );
        CORE::CString manifestPath;
        CRepositoryLayout::GetManifestPath( "game.one", a.manifestName, manifestPath );
        CORE::CDynamicBuffer signatureA;
        CORE::CDynamicBuffer signatureB;
        ASSERT_TRUE( first.ReadRepositoryFile( manifestPath + ".sig", signatureA ) && second.ReadRepositoryFile( manifestPath + ".sig", signatureB ) );
        ASSERT_TRUE( SameBytes( signatureA, signatureB ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a pool of one thread and a pool of eight give the same release" )
    try
    {
        CPublisherFixture serial( "patcher_publish_serial" );
        CPublisherFixture parallel( "patcher_publish_parallel" );
        ASSERT_TRUE( serial.IsReady() && parallel.IsReady() && WriteStandardTree( serial ) && WriteStandardTree( parallel ) );
        for ( UInt32 i=0; i<40; ++i )
        {
            const CORE::CString name = "many/file" + CORE::ToString( i ) + ".txt";
            ASSERT_TRUE( serial.WriteSourceFile( name, Repeat( CORE::ToString( i ), i + 1 ) ) && parallel.WriteSourceFile( name, Repeat( CORE::ToString( i ), i + 1 ) ) );
        }

        CReleasePublisherSettings oneThread = StandardSettings( serial, 1 );
        oneThread.cpuThreadPoolName = "patcher.cpu.test1";
        oneThread.cpuThreads = 1;
        oneThread.maxFilesInFlight = 1;
        oneThread.leavesPerTask = 256;
        CReleasePublisherSettings eightThreads = StandardSettings( parallel, 1 );
        eightThreads.cpuThreadPoolName = "patcher.cpu.test8";
        eightThreads.cpuThreads = 8;
        eightThreads.maxFilesInFlight = 32;
        eightThreads.leavesPerTask = 2;
        eightThreads.readChunkBytes = 64 * 1024;

        CReleasePublishResult a;
        CReleasePublishResult b;
        CReleasePublisher publisher( vfs );
        ASSERT_TRUE( publisher.Publish( oneThread, serial.GetSeed(), a ) );
        ASSERT_TRUE( publisher.Publish( eightThreads, serial.GetSeed(), b ) );
        ASSERT_TRUE( SameBytes( a.manifestBytes, b.manifestBytes ) && a.manifestBytes.GetDataSize() > 0 );
        ASSERT_TRUE( a.counters.blobsWritten == b.counters.blobsWritten );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a file of 64 MiB is read in chunks: no buffer of the publish is larger than the chunk size" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_memory" );
        ASSERT_TRUE( fixture.IsReady() );
        const UInt64 hugeSize = 64 * 1024 * 1024;
        ASSERT_TRUE( fixture.WriteSparseFile( "huge.bin", hugeSize ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "small.txt", "small" ) );
        CReleasePublisherSettings settings = fixture.MakeSettings( "game.memory", "live", 1 );
        settings.readChunkBytes = 1024 * 1024;
        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( settings, result ) );
        ASSERT_TRUE( result.counters.peakChunkBufferBytes > 0 );
        ASSERT_TRUE( result.counters.peakChunkBufferBytes <= settings.readChunkBytes + 64 * 1024 );
        ASSERT_TRUE( result.counters.bytesHashed >= 2 * hugeSize );          // hashed, then copied and hashed again
        const CReleaseFileEntry* huge = result.manifest.FindFile( "huge.bin" );
        ASSERT_TRUE( GUCEF_NULL != huge && hugeSize == huge->size && "identity" == huge->encoding );
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( 1 == fixture.CountTreeFiles() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a sequence that is not higher than the one of the pointer is refused and the pointer stays" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_sequence" );
        ASSERT_TRUE( fixture.IsReady() && fixture.WriteSourceFile( "a.txt", "a" ) );
        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 5 ), result ) );
        CORE::CDynamicBuffer pointerBefore;
        ASSERT_TRUE( fixture.ReadRepositoryFile( "game.seq/channels/live.json", pointerBefore ) );

        ASSERT_TRUE( fixture.WriteSourceFile( "a.txt", "b" ) );
        CReleasePublishResult same;
        ASSERT_FALSE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 5 ), same ) );
        ASSERT_TRUE( HasErrorWith( same, "not higher" ) && !same.cancelled );
        CReleasePublishResult lower;
        ASSERT_FALSE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 4 ), lower ) );
        ASSERT_TRUE( HasErrorWith( lower, "not higher" ) );
        CORE::CDynamicBuffer pointerAfter;
        ASSERT_TRUE( fixture.ReadRepositoryFile( "game.seq/channels/live.json", pointerAfter ) && SameBytes( pointerBefore, pointerAfter ) );

        // another channel of the product has a sequence of its own, also one the other channel used
        CReleasePublishResult beta;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.seq", "beta", 5 ), beta ) );

        // a publish that wrote its manifest but not its pointer: its sequence is not used for other content,
        // the same release again completes it
        CORE::CDynamicBuffer signatureBefore;
        ASSERT_TRUE( fixture.ReadRepositoryFile( "game.seq/channels/live.json.sig", signatureBefore ) );
        CReleasePublishResult interrupted;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 6 ), interrupted ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( "game.seq/channels/live.json", pointerBefore ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( "game.seq/channels/live.json.sig", signatureBefore ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "a.txt", "other content" ) );
        CReleasePublishResult reused;
        ASSERT_FALSE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 6 ), reused ) );
        ASSERT_TRUE( HasErrorWith( reused, "another manifest of the sequence 6" ) );
        CReleasePublishResult automatic;
        ASSERT_FALSE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 0 ), automatic ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "a.txt", "b" ) );
        CReleasePublishResult completed;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 6 ), completed ) );
        ASSERT_TRUE( completed.manifestName == interrupted.manifestName && 0 == completed.counters.blobsWritten );
        CReleasePublishResult next;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.seq", "live", 0 ), next ) );
        ASSERT_TRUE( 7 == next.sequence );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a cancelled publish changes no pointer and leaves no partial blob" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_cancel" );
        ASSERT_TRUE( fixture.IsReady() && fixture.WriteSourceFile( "first.txt", "first release" ) );
        CReleasePublishResult first;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.cancel", "live", 1 ), first ) );
        CORE::CDynamicBuffer pointerBefore;
        ASSERT_TRUE( fixture.ReadRepositoryFile( "game.cancel/channels/live.json", pointerBefore ) );

        const UInt64 bigSize = 16 * 1024 * 1024;
        for ( UInt32 i=0; i<4; ++i )
            ASSERT_TRUE( fixture.WritePseudoRandomFile( "big" + CORE::ToString( i ) + ".bin", bigSize, 100 + i ) );
        CReleasePublisherSettings settings = fixture.MakeSettings( "game.cancel", "live", 2 );
        settings.cpuThreadPoolName = "patcher.cpu.test1";
        settings.cpuThreads = 1;
        settings.maxFilesInFlight = 1;
        settings.readChunkBytes = 64 * 1024;

        CReleasePublisher publisher( vfs );
        CORE::CFutureResult future = publisher.PublishAsync( settings, fixture.GetSeed() );
        ASSERT_TRUE( future.HasAFuture() );
        ASSERT_TRUE( WaitUntilHashing( publisher, 30000 ) );
        ASSERT_TRUE( future.RequestCancellation() );
        ASSERT_TRUE( WaitFor( future, 60000 ) );

        CReleasePublishResult result;
        ASSERT_TRUE( publisher.GetResult( result ) );
        ASSERT_TRUE( result.cancelled && !result.success );
        ASSERT_FALSE( publisher.IsBusy() );
        CORE::CDynamicBuffer pointerAfter;
        ASSERT_TRUE( fixture.ReadRepositoryFile( "game.cancel/channels/live.json", pointerAfter ) && SameBytes( pointerBefore, pointerAfter ) );
        ASSERT_TRUE( 0 == fixture.CountTemporaryFiles() );
        CORE::CString::StringVector manifests;
        fixture.GetRepository().ListManifestNames( "game.cancel", manifests );
        ASSERT_TRUE( 1 == manifests.size() );

        // a blob of a big file under its final name is a complete one
        for ( UInt32 i=0; i<4; ++i )
        {
            CORE::CString blobPath;
            UInt64 size = 0;
            CRepositoryLayout::GetBlobPath( Sha256OfFile( fixture.SourceFile( "big" + CORE::ToString( i ) + ".bin" ) ), "identity", blobPath );
            if ( fixture.GetRepository().GetFileSize( blobPath, size ) )
                ASSERT_TRUE( bigSize == size );
        }
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( false, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a source file that changes or goes during the publish fails it and the repository stays as it was" )
    try
    {
        for ( int variant=0; variant<2; ++variant )
        {
            CPublisherFixture fixture( 0 == variant ? "patcher_publish_changes" : "patcher_publish_goes" );
            ASSERT_TRUE( fixture.IsReady() && fixture.WriteSourceFile( "z_last.txt", "the last file" ) );
            CReleasePublishResult first;
            ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.change", "live", 1 ), first ) );
            CORE::CDynamicBuffer pointerBefore;
            ASSERT_TRUE( fixture.ReadRepositoryFile( "game.change/channels/live.json", pointerBefore ) );
            const UInt32 blobsBefore = fixture.CountBlobs();

            ASSERT_TRUE( fixture.WritePseudoRandomFile( "a_big.bin", 32 * 1024 * 1024, 5 ) );
            ASSERT_TRUE( fixture.WriteSourceFile( "z_last.txt", "the last file, second release" ) );
            CReleasePublisherSettings settings = fixture.MakeSettings( "game.change", "live", 2 );
            settings.cpuThreadPoolName = "patcher.cpu.test1";
            settings.cpuThreads = 1;
            settings.maxFilesInFlight = 1;
            settings.readChunkBytes = 64 * 1024;

            CReleasePublisher publisher( vfs );
            CORE::CFutureResult future = publisher.PublishAsync( settings, fixture.GetSeed() );
            ASSERT_TRUE( WaitUntilHashing( publisher, 30000 ) );
            if ( 0 == variant )
                ASSERT_TRUE( fixture.WriteSourceFile( "z_last.txt", "the last file, changed while the release was published" ) );
            else
                ASSERT_TRUE( fixture.DeleteSourceFile( "z_last.txt" ) );
            ASSERT_TRUE( WaitFor( future, 60000 ) );

            CReleasePublishResult result;
            ASSERT_TRUE( publisher.GetResult( result ) );
            ASSERT_TRUE( !result.success && !result.cancelled );
            ASSERT_TRUE( HasErrorWith( result, "z_last.txt" ) );
            CORE::CDynamicBuffer pointerAfter;
            ASSERT_TRUE( fixture.ReadRepositoryFile( "game.change/channels/live.json", pointerAfter ) && SameBytes( pointerBefore, pointerAfter ) );
            ASSERT_TRUE( 0 == fixture.CountTemporaryFiles() );
            ASSERT_TRUE( fixture.CountBlobs() <= blobsBefore + 1 );            // at most the big file, complete
            CRepositoryVerifier::SReport report;
            ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "components take the files of their rules; include and exclude rules select; a file no component takes fails" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_rules" );
        ASSERT_TRUE( fixture.IsReady() && WriteStandardTree( fixture ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "debug/symbols.pdb", "symbols" ) );

        CReleasePublisherSettings settings = StandardSettings( fixture, 1 );
        settings.excludes.push_back( "**/*.pdb" );
        CReleasePublisherSettings::SComponentRule binaries( "binaries", CReleaseComponent::OwnershipStore, false );
        binaries.includes.push_back( "bin/**" );
        CReleasePublisherSettings::SComponentRule media( "media", CReleaseComponent::OwnershipLauncher, true );
        media.includes.push_back( "media/*.PNG" );          // rules ignore case unless asked
        CReleasePublisherSettings::SComponentRule rest( "rest", CReleaseComponent::OwnershipLauncher, false );
        settings.components.push_back( binaries );
        settings.components.push_back( media );
        settings.components.push_back( rest );
        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( settings, result ) );
        const CReleaseComponent* binComponent = result.manifest.FindComponent( "binaries" );
        const CReleaseComponent* mediaComponent = result.manifest.FindComponent( "media" );
        const CReleaseComponent* restComponent = result.manifest.FindComponent( "rest" );
        ASSERT_TRUE( GUCEF_NULL != binComponent && GUCEF_NULL != mediaComponent && GUCEF_NULL != restComponent );
        if ( GUCEF_NULL != binComponent && GUCEF_NULL != mediaComponent && GUCEF_NULL != restComponent )
        {
            ASSERT_TRUE( 1 == binComponent->files.size() && binComponent->IsStoreOwned() );
            ASSERT_TRUE( 1 == mediaComponent->files.size() && mediaComponent->optional );
            ASSERT_TRUE( StandardTreeFiles - 2 == restComponent->files.size() );
        }
        ASSERT_TRUE( GUCEF_NULL == result.manifest.FindFile( "debug/symbols.pdb" ) );

        // only what the include rules take
        CReleasePublisherSettings textOnly = StandardSettings( fixture, 2 );
        textOnly.includes.push_back( "**.txt" );
        CReleasePublishResult texts;
        ASSERT_TRUE( fixture.Publish( textOnly, texts ) );
        ASSERT_TRUE( 4 == texts.manifest.GetFileCount() );

        // a file that no component takes
        CReleasePublisherSettings noHome = StandardSettings( fixture, 3 );
        noHome.components.push_back( binaries );
        CReleasePublishResult failed;
        ASSERT_FALSE( fixture.Publish( noHome, failed ) );
        ASSERT_TRUE( HasErrorWith( failed, "no component" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a file whose path cannot be in a release fails the publish, as do bad settings" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_badpath" );
        ASSERT_TRUE( fixture.IsReady() && fixture.WriteSourceFile( "good.txt", "good" ) );
        #ifdef PATCHER_TEST_POSIX
        ASSERT_TRUE( fixture.WriteSourceFile( "bad:name.txt", "a colon is a drive or a stream on Windows" ) );
        CReleasePublishResult result;
        ASSERT_FALSE( fixture.Publish( fixture.MakeSettings( "game.bad", "live", 1 ), result ) );
        ASSERT_TRUE( HasErrorWith( result, "bad:name.txt" ) );
        ASSERT_TRUE( 0 == fixture.CountBlobs() );
        ASSERT_FALSE( fixture.GetRepository().FileExists( "game.bad/channels/live.json" ) );
        ASSERT_TRUE( fixture.DeleteSourceFile( "bad:name.txt" ) );
        #endif

        CReleasePublishResult badProduct;
        ASSERT_FALSE( fixture.Publish( fixture.MakeSettings( "game/one", "live", 1 ), badProduct ) );
        CReleasePublisherSettings samePools = fixture.MakeSettings( "game.bad", "live", 1 );
        samePools.jobThreadPoolName = samePools.cpuThreadPoolName;
        CReleasePublishResult poolResult;
        ASSERT_FALSE( fixture.Publish( samePools, poolResult ) );
        CReleasePublisher publisher( vfs );
        CReleasePublishResult noKey;
        ASSERT_FALSE( publisher.Publish( fixture.MakeSettings( "game.bad", "live", 1 ), GUCEF_NULL, noKey ) );
        ASSERT_TRUE( HasErrorWith( noKey, "private key" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the settings are written and read back through JSON" )
    try
    {
        CReleasePublisherSettings settings;
        settings.product = "game.one";
        settings.channel = "beta";
        settings.sequence = 12;
        settings.version = "2.4.1";
        settings.createdUtc = 1764000000123ULL;
        settings.expiresUtc = 1864000000123ULL;
        settings.platforms.push_back( CReleaseManifest::SPlatform( "linux", "x86_64" ) );
        settings.platforms.push_back( CReleaseManifest::SPlatform( "mswin", "" ) );
        settings.includes.push_back( "**" );
        settings.excludes.push_back( "**/*.pdb" );
        settings.excludes.push_back( "tmp/**" );
        CReleasePublisherSettings::SComponentRule rule( "core", CReleaseComponent::OwnershipStore, true );
        rule.includes.push_back( "bin/**" );
        settings.components.push_back( rule );
        settings.zlibBelowBytes = 12345;
        settings.zlibDenyExtensions.clear();
        settings.zlibDenyExtensions.insert( "zip" );
        settings.treeSidecarFromBytes = CReleasePublisherSettings::NeverBytes;
        settings.readChunkBytes = 128 * 1024;
        settings.maxFilesInFlight = 3;
        settings.cpuThreads = 2;

        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( CReleaseRepository::DocumentToBytes( settings, JsonCodec, bytes ) );
        CReleasePublisherSettings read;
        ASSERT_TRUE( CReleaseRepository::DocumentFromBytes( bytes, JsonCodec, read ) );
        ASSERT_TRUE( read.product == settings.product && read.channel == settings.channel && 12 == read.sequence && read.version == settings.version );
        ASSERT_TRUE( read.createdUtc == settings.createdUtc && read.expiresUtc == settings.expiresUtc );
        ASSERT_TRUE( 2 == read.platforms.size() && read.platforms[ 0 ] == settings.platforms[ 0 ] && read.platforms[ 1 ] == settings.platforms[ 1 ] );
        ASSERT_TRUE( read.includes == settings.includes && read.excludes == settings.excludes );
        ASSERT_TRUE( 1 == read.components.size() && "core" == read.components[ 0 ].name && read.components[ 0 ].optional &&
                     read.components[ 0 ].ownership == CReleaseComponent::OwnershipStore && read.components[ 0 ].includes == rule.includes );
        ASSERT_TRUE( 12345 == read.zlibBelowBytes && 1 == read.zlibDenyExtensions.size() );
        ASSERT_TRUE( CReleasePublisherSettings::NeverBytes == read.treeSidecarFromBytes );
        ASSERT_TRUE( 128 * 1024 == read.readChunkBytes && 3 == read.maxFilesInFlight && 2 == read.cpuThreads );
        CORE::CString problem;
        read.sourcePath = "src";
        read.repositoryPath = "repo";
        ASSERT_TRUE( read.IsValid( problem ) );
        read.readChunkBytes = 1000;
        ASSERT_FALSE( read.IsValid( problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "key pairs and key files: the private key file is for the owner only and is never overwritten" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_keys" );
        ASSERT_TRUE( fixture.IsReady() );
        CORE::CString seedHex;
        CORE::CString publicKeyHex;
        ASSERT_TRUE( CReleasePublisher::GenerateKeyPair( seedHex, publicKeyHex ) );
        ASSERT_TRUE( CORE::IsLowerHexDigest( seedHex, 64 ) && CORE::IsLowerHexDigest( publicKeyHex, 64 ) );
        CORE::CString again;
        ASSERT_TRUE( CReleaseSigningKey::GetPublicKey( seedHex, again ) && again == publicKeyHex );

        const CORE::CString keyFile = CORE::CombinePath( fixture.GetRootDir(), "signing.key" );
        CORE::CString error;
        ASSERT_TRUE( CReleaseSigningKey::WritePrivateKeyFile( keyFile, seedHex, error ) );
        ASSERT_FALSE( CReleaseSigningKey::WritePrivateKeyFile( keyFile, seedHex, error ) );
        #ifdef PATCHER_TEST_POSIX
        struct stat info;
        ASSERT_TRUE( 0 == ::stat( keyFile.C_String(), &info ) && 0600 == ( info.st_mode & 0777 ) );
        #endif

        UInt8 seed[ 32 ];
        CORE::CString readPublicKey;
        ASSERT_TRUE( CReleaseSigningKey::ReadPrivateKeyFile( keyFile, seed, readPublicKey, error ) );
        ASSERT_TRUE( readPublicKey == publicKeyHex && CORE::ConvertBytesToLowerHexString( seed, 32 ) == seedHex );

        #ifdef PATCHER_TEST_POSIX
        // a key file others may read is refused
        const CORE::CString openKeyFile = CORE::CombinePath( fixture.GetRootDir(), "open.key" );
        CORE::CString text = CORE::CString( CReleaseSigningKey::PrivateKeyFileHeader ) + "\nseed " + seedHex + "\n";
        CORE::CDynamicBuffer textBytes;
        textBytes.Append( text.C_String(), text.ByteSize() - 1 );
        ASSERT_TRUE( textBytes.WriteContentToFile( openKeyFile, 0, true ) );
        ::chmod( openKeyFile.C_String(), 0644 );
        ASSERT_FALSE( CReleaseSigningKey::ReadPrivateKeyFile( openKeyFile, seed, readPublicKey, error ) );
        #endif

        // the public key file goes through the VFS
        const CORE::CString publicVfsPath = fixture.GetRepository().GetVfsPath( "keys/signing.pub" );
        ASSERT_TRUE( CReleaseSigningKey::WritePublicKeyFile( vfs, publicVfsPath, publicKeyHex, error ) );
        CTrustedKeySet keys;
        ASSERT_TRUE( CReleaseSigningKey::ReadPublicKeyFile( vfs, publicVfsPath, keys, error ) && 1 == keys.GetKeyCount() );

        const CORE::CString list = "# the keys of the release\n\npublic " + publicKeyHex + "\r\n" + fixture.GetPublicKeyHex().Uppercase() + "\n";
        CORE::CString::StringVector parsed;
        ASSERT_TRUE( CReleaseSigningKey::ParsePublicKeyFile( list.C_String(), list.ByteSize() - 1, parsed ) );
        ASSERT_TRUE( 2 == parsed.size() && parsed[ 0 ] == publicKeyHex && parsed[ 1 ] == fixture.GetPublicKeyHex() );
        const CORE::CString garbage = "not a key\n";
        ASSERT_FALSE( CReleaseSigningKey::ParsePublicKeyFile( garbage.C_String(), garbage.ByteSize() - 1, parsed ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "20,000 files are published within a generous time" )
    try
    {
        CPublisherFixture fixture( "patcher_publish_scale" );
        ASSERT_TRUE( fixture.IsReady() );
        bool written = true;
        for ( UInt32 i=0; i<20000 && written; ++i )
            written = fixture.WriteSourceFile( "d" + CORE::ToString( i / 100 ) + "/f" + CORE::ToString( i ) + ".txt", "file " + CORE::ToString( i ) + "\n" );
        ASSERT_TRUE( written );

        const UInt64 start = MT::PrecisionTickCount();
        CReleasePublishResult result;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.scale", "live", 1 ), result ) );
        const UInt64 elapsedMs = MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - start );
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "ReleasePublisher test: 20,000 files published in " << elapsedMs << " ms" );
        ASSERT_TRUE( 20000 == result.counters.filesTotal && 20000 == result.manifest.GetFileCount() );
        ASSERT_TRUE( 20000 == result.counters.blobsWritten );
        ASSERT_TRUE( elapsedMs < 300000 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
