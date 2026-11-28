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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CPROCESS_H
#include "gucefCORE_CProcess.h"
#define GUCEF_CORE_CPROCESS_H
#endif /* GUCEF_CORE_CPROCESS_H ? */

#ifndef GUCEF_TEST_CHILD_PROCESS_H
#include "gucef_test_child_process.h"
#define GUCEF_TEST_CHILD_PROCESS_H
#endif /* GUCEF_TEST_CHILD_PROCESS_H ? */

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
#include "TestPublisherVerify.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

namespace {

/*-------------------------------------------------------------------------*/

/** Two releases of a small tree on channel live: a text that changes, a binary with leaf hashes, a file in a directory */
bool
PublishTwoReleases( const CPublisherFixture& fixture, CReleasePublishResult& second )
{GUCEF_TRACE;
    CORE::CString text;
    for ( int i=0; i<100; ++i )
        text += "a text that zlib makes smaller\n";
    CReleasePublishResult first;
    CReleasePublisherSettings settings = fixture.MakeSettings( "game.one", "live", 1 );
    settings.treeSidecarFromBytes = 64 * 1024;
    bool ok = fixture.WriteSourceFile( "a.txt", text ) &&
              fixture.WritePseudoRandomFile( "b.bin", 200 * 1024, 3 ) &&
              fixture.WriteSourceFile( "c/d.txt", "d" ) &&
              fixture.Publish( settings, first );
    settings.sequence = 2;
    return ok && fixture.WriteSourceFile( "a.txt", text + "second\n" ) && fixture.Publish( settings, second );
}

/*-------------------------------------------------------------------------*/

CORE::CString
BlobPathOf( const CReleasePublishResult& result, const CORE::CString& filePath )
{GUCEF_TRACE;
    const CReleaseFileEntry* entry = result.manifest.FindFile( filePath );
    CORE::CString blobPath;
    if ( GUCEF_NULL != entry )
        CRepositoryLayout::GetBlobPath( entry->blob, entry->encoding, blobPath );
    return blobPath;
}

/*-------------------------------------------------------------------------*/

bool
FlipByte( const CPublisherFixture& fixture, const CORE::CString& path, UInt32 offset )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    if ( !fixture.ReadRepositoryFile( path, bytes ) || offset >= bytes.GetDataSize() )
        return false;
    static_cast< UInt8* >( bytes.GetBufferPtr() )[ offset ] ^= 0x01;
    return fixture.WriteRepositoryFile( path, bytes );
}

/*-------------------------------------------------------------------------*/

bool
Truncate( const CPublisherFixture& fixture, const CORE::CString& path )
{GUCEF_TRACE;
    CORE::CDynamicBuffer bytes;
    if ( !fixture.ReadRepositoryFile( path, bytes ) || bytes.GetDataSize() < 2 )
        return false;
    bytes.SetDataSize( bytes.GetDataSize() / 2 );
    return fixture.DeleteRepositoryFile( path ) && fixture.WriteRepositoryFile( path, bytes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ManifestPathOf( const CReleasePublishResult& result )
{GUCEF_TRACE;
    CORE::CString path;
    CRepositoryLayout::GetManifestPath( result.manifest.product, result.manifestName, path );
    return path;
}

/*-------------------------------------------------------------------------*/

CORE::CString
FindTool( void )
{GUCEF_TRACE;
    const CORE::CString dir = CORE::RelativePath( "$MODULEDIR$" );
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    const char* names[] = { "PatchSetGenerator_d.exe", "PatchSetGenerator.exe" };
    #else
    const char* names[] = { "PatchSetGenerator_d", "PatchSetGenerator" };
    #endif
    for ( int i=0; i<2; ++i )
    {
        const CORE::CString candidate = CORE::CombinePath( dir, names[ i ] );
        if ( CORE::FileExists( candidate ) )
            return candidate;
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

/** Runs the tool with the arguments; its exit code, -1000 when it could not be started or did not end in time */
Int32
RunTool( const CORE::CString& tool, const CORE::CString& workingDir, const char* const* arguments, UInt32 count )
{GUCEF_TRACE;
    CORE::CProcess::TStringVector args;
    for ( UInt32 i=0; i<count; ++i )
        args.push_back( arguments[ i ] );
    CORE::CProcess::TStringMap environment;
    environment[ "GUCEF_CONSOLE_LOGGER" ] = "none";
    TESTFW::KeepChildExitCodeUnderSanitizers( environment );

    CORE::CProcess child;
    if ( !child.Launch( tool, args, workingDir, environment ) )
        return -1000;
    Int32 exitCode = -1000;
    if ( !child.WaitForExit( 180000, exitCode ) )
    {
        child.Terminate( false );
        return -1000;
    }
    return exitCode;
}

}

/*-------------------------------------------------------------------------*/

void
PerformPublisherVerifyTests( void )
{GUCEF_TRACE;
    GUCEF_TESTFW_SUITE_SCOPE( "PublisherVerify" );

    if ( !IsSignatureCodecAvailable() || !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PublisherVerify tests: the ed25519 or the json codec is not there, the tests are not run" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "an intact repository verifies, shallow and deep" )
    try
    {
        CPublisherFixture fixture( "patcher_verify_intact" );
        CReleasePublishResult second;
        ASSERT_TRUE( fixture.IsReady() && PublishTwoReleases( fixture, second ) );
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( false, report ) && report.IsOk() );
        ASSERT_TRUE( 1 == report.products && 1 == report.pointersChecked && 2 == report.manifestsChecked && 4 == report.blobsChecked );
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) && report.IsOk() );
        ASSERT_TRUE( report.bytesHashed > 200 * 1024 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a missing blob, a truncated blob and a blob of other content are found" )
    try
    {
        CPublisherFixture fixture( "patcher_verify_blobs" );
        CReleasePublishResult second;
        ASSERT_TRUE( fixture.IsReady() && PublishTwoReleases( fixture, second ) );
        CRepositoryVerifier::SReport report;

        const CORE::CString textBlob = BlobPathOf( second, "a.txt" );
        CORE::CDynamicBuffer saved;
        ASSERT_TRUE( fixture.ReadRepositoryFile( textBlob, saved ) && fixture.DeleteRepositoryFile( textBlob ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( 1 == report.Count( CRepositoryVerifier::ISSUE_BLOB_MISSING ) && 1 == report.issues.size() );
        ASSERT_TRUE( fixture.WriteRepositoryFile( textBlob, saved ) && fixture.VerifyRepository( true, report ) );

        const CORE::CString binaryBlob = BlobPathOf( second, "b.bin" );
        ASSERT_TRUE( fixture.ReadRepositoryFile( binaryBlob, saved ) );
        ASSERT_TRUE( Truncate( fixture, binaryBlob ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_BLOB_SIZE_MISMATCH ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( binaryBlob, saved ) );

        // the same size, other content: only the deep check reads it
        ASSERT_TRUE( FlipByte( fixture, binaryBlob, 1000 ) );
        ASSERT_TRUE( fixture.VerifyRepository( false, report ) );
        ASSERT_FALSE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_BLOB_CONTENT_MISMATCH ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( binaryBlob, saved ) );

        // a zlib blob that does not decode
        ASSERT_TRUE( fixture.ReadRepositoryFile( textBlob, saved ) && textBlob.EndsWith( ".z" ) );
        ASSERT_TRUE( FlipByte( fixture, textBlob, 10 ) );
        ASSERT_FALSE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_BLOB_CONTENT_MISMATCH ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( textBlob, saved ) );

        // leaf hashes of the wrong size, or of another tree
        CORE::CString treePath;
        const CReleaseFileEntry* binary = second.manifest.FindFile( "b.bin" );
        ASSERT_TRUE( GUCEF_NULL != binary && CRepositoryLayout::GetBlobTreePath( binary->blob, treePath ) );
        ASSERT_TRUE( fixture.ReadRepositoryFile( treePath, saved ) );
        ASSERT_TRUE( FlipByte( fixture, treePath, 5 ) );
        ASSERT_TRUE( fixture.VerifyRepository( false, report ) );
        ASSERT_FALSE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_TREE_INVALID ) );
        ASSERT_TRUE( Truncate( fixture, treePath ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_TREE_INVALID ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( treePath, saved ) && fixture.VerifyRepository( true, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a tampered manifest, a tampered pointer, a missing signature and a renamed manifest are found" )
    try
    {
        CPublisherFixture fixture( "patcher_verify_documents" );
        CReleasePublishResult second;
        ASSERT_TRUE( fixture.IsReady() && PublishTwoReleases( fixture, second ) );
        CRepositoryVerifier::SReport report;
        const CORE::CString manifestPath = ManifestPathOf( second );
        const CORE::CString pointerPath = "game.one/channels/live.json";
        CORE::CDynamicBuffer saved;

        ASSERT_TRUE( fixture.ReadRepositoryFile( manifestPath, saved ) && FlipByte( fixture, manifestPath, 20 ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_SIGNATURE_INVALID ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_POINTER_MISMATCH ) );          // it names a manifest that did not verify
        ASSERT_TRUE( fixture.WriteRepositoryFile( manifestPath, saved ) && fixture.VerifyRepository( false, report ) );

        ASSERT_TRUE( fixture.ReadRepositoryFile( pointerPath, saved ) && FlipByte( fixture, pointerPath, 15 ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( 1 == report.Count( CRepositoryVerifier::ISSUE_SIGNATURE_INVALID ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( pointerPath, saved ) && fixture.VerifyRepository( false, report ) );

        ASSERT_TRUE( fixture.ReadRepositoryFile( manifestPath + ".sig", saved ) && fixture.DeleteRepositoryFile( manifestPath + ".sig" ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_SIGNATURE_MISSING ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( manifestPath + ".sig", saved ) );
        ASSERT_TRUE( fixture.ReadRepositoryFile( pointerPath + ".sig", saved ) && fixture.DeleteRepositoryFile( pointerPath + ".sig" ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( 1 == report.Count( CRepositoryVerifier::ISSUE_SIGNATURE_MISSING ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( pointerPath + ".sig", saved ) && fixture.VerifyRepository( false, report ) );

        // a validly signed manifest under a name that is not its digest
        CORE::CDynamicBuffer manifestBytes;
        CORE::CDynamicBuffer signatureBytes;
        ASSERT_TRUE( fixture.ReadRepositoryFile( manifestPath, manifestBytes ) && fixture.ReadRepositoryFile( manifestPath + ".sig", signatureBytes ) );
        const CORE::CString renamed = "game.one/manifests/9-" + Sha256Hex( "another" ) + ".json";
        ASSERT_TRUE( fixture.WriteRepositoryFile( renamed, manifestBytes ) && fixture.WriteRepositoryFile( renamed + ".sig", signatureBytes ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( 1 == report.Count( CRepositoryVerifier::ISSUE_MANIFEST_NAME_MISMATCH ) );
        ASSERT_TRUE( fixture.DeleteRepositoryFile( renamed ) && fixture.DeleteRepositoryFile( renamed + ".sig" ) );

        // a pointer that names a manifest that is not there
        ASSERT_TRUE( fixture.ReadRepositoryFile( manifestPath, saved ) && fixture.DeleteRepositoryFile( manifestPath ) );
        ASSERT_FALSE( fixture.VerifyRepository( false, report ) );
        ASSERT_TRUE( report.Has( CRepositoryVerifier::ISSUE_MANIFEST_MISSING ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( manifestPath, saved ) && fixture.VerifyRepository( true, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a repository signed with another key does not verify" )
    try
    {
        CPublisherFixture fixture( "patcher_verify_key" );
        CReleasePublishResult second;
        ASSERT_TRUE( fixture.IsReady() && PublishTwoReleases( fixture, second ) );
        CORE::CString otherSeed;
        CORE::CString otherPublicKey;
        ASSERT_TRUE( CReleasePublisher::GenerateKeyPair( otherSeed, otherPublicKey ) );
        CTrustedKeySet otherKeys;
        ASSERT_TRUE( otherKeys.AddKey( otherPublicKey ) );
        CRepositoryVerifier::SReport report;
        ASSERT_FALSE( CReleasePublisher::VerifyRepository( VFS::CVfsGlobal::Instance()->GetVfs(), fixture.GetRepositoryVfsPath(), otherKeys, false, report ) );
        ASSERT_TRUE( 3 == report.Count( CRepositoryVerifier::ISSUE_SIGNATURE_INVALID ) );     // the pointer and the two manifests
        ASSERT_TRUE( 0 == report.blobsChecked );                                                // nothing that does not verify is read further
        bool unknownKey = false;
        for ( size_t i=0; i<report.issues.size(); ++i )
            if ( report.issues[ i ].detail == CSignedDocument::VerifyResultToString( CSignedDocument::VERIFY_UNKNOWN_KEY ) )
                unknownKey = true;
        ASSERT_TRUE( unknownKey );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "prune keeps the newest releases per channel and every blob a kept release of any product uses" )
    try
    {
        CPublisherFixture fixture( "patcher_prune" );
        ASSERT_TRUE( fixture.IsReady() );
        ASSERT_TRUE( fixture.WritePseudoRandomFile( "shared.bin", 70 * 1024, 9 ) );
        CORE::CString::StringVector releaseBlobs;
        for ( UInt64 sequence=1; sequence<=4; ++sequence )
        {
            ASSERT_TRUE( fixture.WriteSourceFile( "rel.txt", "release " + CORE::ToString( sequence ) ) );
            CReleasePublisherSettings settings = fixture.MakeSettings( "game.one", "live", sequence );
            settings.treeSidecarFromBytes = 64 * 1024;
            CReleasePublishResult result;
            ASSERT_TRUE( fixture.Publish( settings, result ) );
            releaseBlobs.push_back( BlobPathOf( result, "rel.txt" ) );
        }
        ASSERT_TRUE( fixture.WriteSourceFile( "rel.txt", "the beta" ) );
        CReleasePublishResult beta;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.one", "beta", 1 ), beta ) );

        // another product with the content of the first release of game.one
        ASSERT_TRUE( fixture.DeleteSourceFile( "shared.bin" ) );
        ASSERT_TRUE( fixture.WriteSourceFile( "rel.txt", "release 1" ) );
        CReleasePublishResult other;
        ASSERT_TRUE( fixture.Publish( fixture.MakeSettings( "game.two", "live", 1 ), other ) );
        ASSERT_TRUE( BlobPathOf( other, "rel.txt" ) == releaseBlobs[ 0 ] );

        // the leftover of an interrupted write
        CORE::CDynamicBuffer leftover;
        leftover.Append( "part", 4 );
        ASSERT_TRUE( fixture.WriteRepositoryFile( releaseBlobs[ 0 ] + ".partial-0011223344556677", leftover ) );

        CRepositoryPruner::SSettings settings;
        settings.keepReleasesPerChannel = 2;
        settings.minimumAgeInSeconds = 0;
        settings.dryRun = true;
        CRepositoryPruner::SReport report;
        const UInt32 blobsBefore = fixture.CountBlobs();
        ASSERT_TRUE( CReleasePublisher::PruneRepository( VFS::CVfsGlobal::Instance()->GetVfs(), fixture.GetRepositoryVfsPath(), settings, report ) );
        ASSERT_TRUE( 2 == report.removedManifests.size() );
        ASSERT_TRUE( blobsBefore == fixture.CountBlobs() && 1 == fixture.CountTemporaryFiles() );

        settings.dryRun = false;
        ASSERT_TRUE( CReleasePublisher::PruneRepository( VFS::CVfsGlobal::Instance()->GetVfs(), fixture.GetRepositoryVfsPath(), settings, report ) );
        ASSERT_TRUE( 2 == report.removedManifests.size() && report.bytesFreed > 0 );
        CORE::CString::StringVector manifests;
        fixture.GetRepository().ListManifestNames( "game.one", manifests );
        ASSERT_TRUE( 3 == manifests.size() );                                       // live 3 and 4, beta 1
        ASSERT_TRUE( fixture.GetRepository().FileExists( releaseBlobs[ 0 ] ) );     // used by game.two
        ASSERT_FALSE( fixture.GetRepository().FileExists( releaseBlobs[ 1 ] ) );    // used by no kept release
        ASSERT_TRUE( fixture.GetRepository().FileExists( releaseBlobs[ 2 ] ) && fixture.GetRepository().FileExists( releaseBlobs[ 3 ] ) );
        ASSERT_TRUE( 1 == fixture.CountTreeFiles() );                               // of shared.bin, used by kept releases
        ASSERT_TRUE( 0 == fixture.CountTemporaryFiles() );
        CRepositoryVerifier::SReport verifyReport;
        ASSERT_TRUE( fixture.VerifyRepository( true, verifyReport ) );
        ASSERT_TRUE( 4 == verifyReport.manifestsChecked && 3 == verifyReport.pointersChecked );

        // pruned again with a large minimum age: nothing young goes
        settings.keepReleasesPerChannel = 1;
        settings.minimumAgeInSeconds = 3600;
        ASSERT_TRUE( CReleasePublisher::PruneRepository( VFS::CVfsGlobal::Instance()->GetVfs(), fixture.GetRepositoryVfsPath(), settings, report ) );
        ASSERT_TRUE( 0 == report.removedManifests.size() && 0 == report.removedFiles.size() && report.tooYoung > 0 );

        settings.keepReleasesPerChannel = 0;
        ASSERT_FALSE( CReleasePublisher::PruneRepository( VFS::CVfsGlobal::Instance()->GetVfs(), fixture.GetRepositoryVfsPath(), settings, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the PatchSetGenerator tool: keygen, publish, verify-repo, show and prune end to end, with its exit codes" )
    try
    {
        const CORE::CString tool = FindTool();
        ASSERT_TRUE( !tool.IsNULLOrEmpty() );
        if ( !tool.IsNULLOrEmpty() )
        {
            CPublisherFixture fixture( "patcher_tool" );
            ASSERT_TRUE( fixture.IsReady() );
            ASSERT_TRUE( fixture.WriteSourceFile( "readme.txt", "published by the tool" ) );
            ASSERT_TRUE( fixture.WritePseudoRandomFile( "bin/data.bin", 300 * 1024, 21 ) );
            const CORE::CString root = fixture.GetRootDir();
            const CORE::CString privateKey = CORE::CombinePath( root, "keys/signing.key" );
            const CORE::CString publicKey = CORE::CombinePath( root, "keys/signing.pub" );
            const CORE::CString source = fixture.GetSourceDir();
            const CORE::CString repository = CORE::CombinePath( root, "tool_repository" );
            CORE::CreateDirs( CORE::CombinePath( root, "keys" ) );

            const char* keygen[] = { "keygen", "--private-key", privateKey.C_String(), "--public-key", publicKey.C_String() };
            ASSERT_TRUE( 0 == RunTool( tool, root, keygen, 5 ) );
            ASSERT_TRUE( CORE::FileExists( privateKey ) && CORE::FileExists( publicKey ) );
            #ifdef PATCHER_TEST_POSIX
            struct stat info;
            ASSERT_TRUE( 0 == ::stat( privateKey.C_String(), &info ) && 0600 == ( info.st_mode & 0777 ) );
            #endif
            ASSERT_TRUE( 1 == RunTool( tool, root, keygen, 5 ) );                   // a key is never overwritten

            const char* publish[] = { "publish", "--source", source.C_String(), "--repository", repository.C_String(),
                                      "--product", "tool.test", "--channel", "live", "--private-key", privateKey.C_String(),
                                      "--version", "1.0", "--sequence", "1", "--zlib-below", "4096" };
            ASSERT_TRUE( 0 == RunTool( tool, root, publish, 17 ) );
            ASSERT_TRUE( 1 == RunTool( tool, root, publish, 17 ) );                 // the sequence is not higher

            const char* verify[] = { "verify-repo", "--repository", repository.C_String(), "--public-key", publicKey.C_String(), "--deep" };
            ASSERT_TRUE( 0 == RunTool( tool, root, verify, 6 ) );
            const char* verifyOtherKey[] = { "verify-repo", "--repository", repository.C_String(), "--public-key-hex", fixture.GetPublicKeyHex().C_String() };
            ASSERT_TRUE( 1 == RunTool( tool, root, verifyOtherKey, 5 ) );

            const char* show[] = { "show", "--repository", repository.C_String() };
            ASSERT_TRUE( 0 == RunTool( tool, root, show, 3 ) );

            ASSERT_TRUE( fixture.WriteSourceFile( "readme.txt", "the second release of the tool" ) );
            const char* publishNext[] = { "publish", "--source", source.C_String(), "--repository", repository.C_String(),
                                          "--product", "tool.test", "--channel", "live", "--private-key", privateKey.C_String() };
            ASSERT_TRUE( 0 == RunTool( tool, root, publishNext, 11 ) );
            const char* prune[] = { "prune", "--repository", repository.C_String(), "--keep", "1", "--min-age", "0" };
            ASSERT_TRUE( 0 == RunTool( tool, root, prune, 7 ) );
            ASSERT_TRUE( 0 == RunTool( tool, root, verify, 6 ) );

            // what the tool made verifies here too
            VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
            const CORE::CString mount = TESTFW::UniqueTestName( "patcher_tool_repo" );
            ASSERT_TRUE( vfs.AddRoot( repository, mount, false, false, mount ) );
            CRepositoryVerifier::SReport report;
            ASSERT_TRUE( CReleasePublisher::VerifyRepository( vfs, mount, fixture.GetTrustedKeys(), false, report ) == false );   // another key
            CTrustedKeySet toolKeys;
            CORE::CString error;
            const CORE::CString keysMount = TESTFW::UniqueTestName( "patcher_tool_keys" );
            ASSERT_TRUE( vfs.AddRoot( CORE::CombinePath( root, "keys" ), keysMount, false, false, keysMount ) );
            ASSERT_TRUE( CReleaseSigningKey::ReadPublicKeyFile( vfs, keysMount + "/signing.pub", toolKeys, error ) );
            ASSERT_TRUE( CReleasePublisher::VerifyRepository( vfs, mount, toolKeys, true, report ) );
            ASSERT_TRUE( 1 == report.manifestsChecked );
            vfs.UnmountArchiveByName( mount );
            vfs.UnmountArchiveByName( keysMount );

            // command lines that are not ones
            const char* noValue[] = { "publish", "--source" };
            ASSERT_TRUE( 2 == RunTool( tool, root, noValue, 2 ) );
            const char* unknown[] = { "frobnicate" };
            ASSERT_TRUE( 2 == RunTool( tool, root, unknown, 1 ) );
            const char* missing[] = { "publish", "--source", source.C_String(), "--repository", repository.C_String() };
            ASSERT_TRUE( 2 == RunTool( tool, root, missing, 5 ) );
            const char* help[] = { "--help" };
            ASSERT_TRUE( 0 == RunTool( tool, root, help, 1 ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
