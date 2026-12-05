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

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CKEYSTATEMENT_H
#include "gucefPATCHER_CKeyStatement.h"
#define GUCEF_PATCHER_CKEYSTATEMENT_H
#endif /* GUCEF_PATCHER_CKEYSTATEMENT_H ? */

#ifndef GUCEF_PATCHER_CTRUSTEDKEYSET_H
#include "gucefPATCHER_CTrustedKeySet.h"
#define GUCEF_PATCHER_CTRUSTEDKEYSET_H
#endif /* GUCEF_PATCHER_CTRUSTEDKEYSET_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#include "vfspluginPATCHER_CPatcherViewGlobal.h"
#define GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H
#endif /* GUCEF_VFSPLUGIN_PATCHER_CPATCHERVIEWGLOBAL_H ? */

#include "TestPatcherViewUtils.h"
#include "TestPatcherViewMounting.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace PatcherViewTest;

typedef PATCHER::CSignedDocument TSignedDocument;

namespace {

/** Whether a mount of the settings succeeds and serves the release of the sequence with the standard files */
bool
MountsStandardRelease( const TViewSettings& settings, UInt64 sequence, const CTestRepository& repository )
{GUCEF_TRACE;

    TViewArchive archive;
    if ( !archive.LoadArchive( settings, "patcher-test" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: the mount failed: " << archive.GetLastLoadResult().ToString() );
        return false;
    }
    bool ok = archive.GetLastLoadResult().IsOk() && !archive.GetRelease().IsNULL() && sequence == archive.GetRelease()->sequence;
    ok = ok && archive.GetRelease()->fileCount == (UInt32) repository.GetFiles().size();
    ok = ok && archive.FileExists( SmallFile ) && archive.FileExists( ZlibFile ) && archive.DirExists( "dir" );
    CORE::CDynamicBuffer content;
    ok = ok && ReadArchiveFile( archive, SmallFile, content ) && SameBytes( content, repository.FindFile( SmallFile )->content );
    ok = ok && archive.IsHealthy() && archive.IsConnected() && !archive.IsWriteable();
    archive.UnloadArchive();
    return ok;
}

/*-------------------------------------------------------------------------*/

void
TestMountForms( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mount: the URI of the channel pointer mounts the release it points at, with its files" )
    try
    {
        CTestRepository repository( "patcherview_mount_pointer" );
        ASSERT_TRUE( repository.IsUsable() );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 3 ) );
        ASSERT_TRUE( MountsStandardRelease( repository.MakePointerSettings(), 3, repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: the repository root with product and channel mounts the same release" )
    try
    {
        CTestRepository repository( "patcherview_mount_root" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 4 ) );
        ASSERT_TRUE( MountsStandardRelease( repository.MakeRootSettings(), 4, repository ) );

        // a root URI without the trailing separator is the same root
        TViewSettings settings = repository.MakeRootSettings();
        settings.pointerUri = settings.pointerUri.CutChars( 1, false );
        ASSERT_TRUE( MountsStandardRelease( settings, 4, repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: a fixed manifest mounts, with the blobs found below the root of the repository or at blobBase" )
    try
    {
        CTestRepository repository( "patcherview_mount_manifest" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( MountsStandardRelease( repository.MakeManifestSettings(), 2, repository ) );

        TViewSettings settings = repository.MakeManifestSettings();
        settings.blobBase = repository.GetRootUri() + "blobs";
        ASSERT_TRUE( MountsStandardRelease( settings, 2, repository ) );

        // with product and channel given they are checked against the manifest
        settings.product = CTestRepository::Product;
        settings.channel = CTestRepository::Channel;
        ASSERT_TRUE( MountsStandardRelease( settings, 2, repository ) );
        settings.channel = "beta";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_POINTER_MISMATCH, "a manifest of another channel" ) );

        // a manifest of a fixed release has nothing to refresh
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( repository.MakeManifestSettings(), "fixed" ) );
        TLoadResult result;
        ASSERT_TRUE( TViewArchive::REFRESH_FAILED == archive.Refresh( &result ) );
        ASSERT_TRUE( TLoadResult::LOADRESULT_NOT_SUPPORTED == result.code );
        ASSERT_TRUE( archive.FileExists( SmallFile ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount through the VFS: archive type patcher with its settings as archive specific settings of CArchiveSettings" )
    try
    {
        CTestRepository repository( "patcherview_mount_vfs" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 7 ) );

        ASSERT_TRUE( VFSPLUGIN::PATCHERVIEW::CPatcherViewGlobal::Instance()->IsArchiveTypeRegistered() );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

        VFS::CArchiveSettings archiveSettings;
        archiveSettings.SetArchiveName( "patcherview_vfs" );
        archiveSettings.SetArchiveType( TViewArchive::ArchiveTypeName );
        archiveSettings.SetArchivePath( repository.GetPointerUri() );
        archiveSettings.SetActualArchivePath( repository.GetPointerUri() );
        archiveSettings.SetMountPath( "/patcherview_vfs/" );
        archiveSettings.SetWriteableRequested( false );
        repository.MakeRootSettings().SaveToArchiveSettings( archiveSettings );
        ASSERT_TRUE( vfs.MountArchive( archiveSettings ) );

        ASSERT_TRUE( vfs.FileExists( "/patcherview_vfs/a.txt" ) );
        ASSERT_TRUE( vfs.DirExists( "/patcherview_vfs/dir/sub" ) );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( vfs.LoadFile( content, "/patcherview_vfs/dir/sub/c.txt", "rb" ) );
        ASSERT_TRUE( SameBytes( content, repository.FindFile( ZlibFile )->content ) );

        VFS::CVFS::TArchivePtr mounted = vfs.GetMountedArchive( "patcherview_vfs" );
        ASSERT_TRUE( !mounted.IsNULL() && TViewArchive::ArchiveTypeName == mounted->GetType() );
        ASSERT_TRUE( vfs.UnmountArchiveByName( "patcherview_vfs" ) );
        ASSERT_FALSE( vfs.FileExists( "/patcherview_vfs/a.txt" ) );

        // a mount that does not verify is not made
        TViewSettings wrong = repository.MakeRootSettings();
        wrong.trustedKeys = repository.GetOtherKey().publicKeyHex;
        VFS::CArchiveSettings refusedSettings( archiveSettings );
        refusedSettings.SetArchiveName( "patcherview_vfs_refused" );
        refusedSettings.SetMountPath( "/patcherview_vfs_refused/" );
        refusedSettings.GetArchiveSpecificSettings().Clear();
        wrong.SaveToArchiveSettings( refusedSettings );
        ASSERT_FALSE( vfs.MountArchive( refusedSettings ) );
        // the VFS carries the reason of the archive: a caller that mounts through the generic call learns why
        const CORE::CString refusedReason = vfs.GetLastMountFailureReason();
        ASSERT_TRUE( refusedReason.HasSubstr( "LOADRESULT_SIGNATURE_REFUSED" ) >= 0 );
        ASSERT_TRUE( refusedReason.HasSubstr( "patcherview_vfs_refused" ) >= 0 );
        ASSERT_TRUE( vfs.GetMountedArchive( "patcherview_vfs_refused" ).IsNULL() );
        ASSERT_FALSE( vfs.FileExists( "/patcherview_vfs_refused/a.txt" ) );
        ASSERT_FALSE( vfs.DirExists( "/patcherview_vfs_refused/dir" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: the trusted keys come from a file read through the VFS, one key per line" )
    try
    {
        CTestRepository repository( "patcherview_mount_keyfile" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        TESTFW::CScopedTestDir keysDir( "patcherview_keys" );
        ASSERT_TRUE( WriteFileBytes( keysDir.GetPath() + "/keys.txt", TextBuffer( "# the keys of the test\r\n" + repository.GetOtherKey().publicKeyHex + "\r\n\r\n  " +
                                                                               repository.GetKey().publicKeyHex.Uppercase() + "  \n" ) ) );
        ASSERT_TRUE( WriteFileBytes( keysDir.GetPath() + "/other.txt", TextBuffer( repository.GetOtherKey().publicKeyHex + "\n" ) ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( keysDir.GetPath(), "patcherview_keys", false, false, "/patcherview_keys/" ) );

        TViewSettings settings = repository.MakePointerSettings();
        settings.trustedKeys.Clear();
        settings.trustedKeysFile = "/patcherview_keys/keys.txt";
        ASSERT_TRUE( MountsStandardRelease( settings, 1, repository ) );

        settings.trustedKeysFile = "/patcherview_keys/other.txt";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a key file without the signing key" ) );
        settings.trustedKeysFile = "/patcherview_keys/absent.txt";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "a key file that is not there" ) );

        // the keys of both are taken together
        settings.trustedKeysFile = "/patcherview_keys/other.txt";
        settings.trustedKeys = repository.GetKey().publicKeyHex;
        ASSERT_TRUE( MountsStandardRelease( settings, 1, repository ) );

        ASSERT_TRUE( vfs.UnmountArchiveByName( "patcherview_keys" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestVerificationFailures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Mount refused: signatures of a key that is not trusted" )
    try
    {
        CTestRepository repository( "patcherview_refuse_key" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        TViewSettings settings = repository.MakePointerSettings();
        settings.trustedKeys = repository.GetOtherKey().publicKeyHex;
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "an untrusted key" ) );
        TViewArchive archive;
        ASSERT_FALSE( archive.LoadArchive( settings, "patcher-test" ) );
        ASSERT_TRUE( TSignedDocument::VERIFY_UNKNOWN_KEY == archive.GetLastLoadResult().verifyResult );

        // the manifest signed by another key than the pointer: the pointer verifies, the manifest does not
        CTestRepository::SPublishOptions options;
        options.signingKey = &repository.GetOtherKey();
        ASSERT_TRUE( repository.Publish( 2, options ) );
        CORE::CDynamicBuffer pointerBytes;
        PATCHER::CChannelPointer pointer = repository.GetLastPointer();
        ASSERT_TRUE( repository.WritePointer( pointer, repository.GetKey(), pointerBytes ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a manifest of an untrusted key" ) );

        // both keys trusted: the release mounts
        settings.trustedKeys = repository.GetKey().publicKeyHex + "; " + repository.GetOtherKey().publicKeyHex;
        ASSERT_TRUE( MountsStandardRelease( settings, 2, repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount: a release signed by a later key mounts for a client that holds only the first key, through the key statement of the repository" )
    try
    {
        CTestRepository repository( "patcherview_key_statement" );
        AddStandardFiles( repository );
        CTestRepository::SPublishOptions options;
        options.signingKey = &repository.GetOtherKey();
        ASSERT_TRUE( repository.Publish( 1, options ) );
        CORE::CDynamicBuffer pointerBytes;
        ASSERT_TRUE( repository.WritePointer( repository.GetLastPointer(), repository.GetOtherKey(), pointerBytes ) );

        TViewSettings settings = repository.MakePointerSettings();
        settings.trustedKeys = repository.GetKey().publicKeyHex;
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "the later key without a statement" ) );

        // the first key introduces the later key in the repository: keys/<first key id>.rotate.json
        UInt8 firstPublic[ PATCHER::CTrustedKeySet::PublicKeySize ];
        ASSERT_TRUE( DRN::CDRNCrypto::GetSignaturePublicKey( repository.GetKey().seed, firstPublic ) );
        const CORE::CString firstId = PATCHER::CTrustedKeySet::ComputeKeyId( firstPublic );
        const UInt64 now = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
        PATCHER::CKeyStatement rotate;
        rotate.MakeRotate( firstId, 1, now - 3600000, repository.GetOtherKey().publicKeyHex );
        rotate.newKeyValidFromUtc = now - 3600000;
        CORE::CDynamicBuffer statementBytes;
        ASSERT_TRUE( ToJsonBytes( rotate, statementBytes ) );
        CORE::CString statementPath;
        ASSERT_TRUE( PATCHER::CRepositoryLayout::GetKeyStatementPath( firstId, "rotate", statementPath ) );
        const CORE::CString statementFile = CORE::CombinePath( repository.GetRootDir(), statementPath );
        ASSERT_TRUE( CTestRepository::WriteSigned( statementFile, statementBytes, PATCHER::CSignedDocument::DOCUMENTKIND_KEYSTATEMENT, repository.GetKey() ) );
        ASSERT_TRUE( MountsStandardRelease( settings, 1, repository ) );

        // a statement that a key outside the trusted set signed does not count
        ASSERT_TRUE( CTestRepository::WriteSigned( statementFile, statementBytes, PATCHER::CSignedDocument::DOCUMENTKIND_KEYSTATEMENT, repository.GetOtherKey() ) );
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a statement signed by a key that is not the introducing key" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount refused: a manifest or a pointer that was changed after it was signed" )
    try
    {
        CTestRepository repository( "patcherview_refuse_tamper" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        const CORE::CDynamicBuffer manifestBytes = repository.GetLastManifestBytes();
        const CORE::CDynamicBuffer pointerBytes = repository.GetLastPointerBytes();

        ASSERT_TRUE( CorruptFileByte( repository.GetLastManifestFilePath(), manifestBytes.GetDataSize() / 2 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a tampered manifest" ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakeManifestSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a tampered fixed manifest" ) );
        {
            TViewArchive archive;
            ASSERT_FALSE( archive.LoadArchive( repository.MakePointerSettings(), "patcher-test" ) );
            ASSERT_TRUE( TSignedDocument::VERIFY_BAD_SIGNATURE == archive.GetLastLoadResult().verifyResult );
        }
        ASSERT_TRUE( WriteFileBytes( repository.GetLastManifestFilePath(), manifestBytes ) );
        ASSERT_TRUE( MountsStandardRelease( repository.MakePointerSettings(), 1, repository ) );

        ASSERT_TRUE( CorruptFileByte( repository.GetPointerFilePath(), pointerBytes.GetDataSize() / 2 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a tampered pointer" ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakeRootSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a tampered pointer by the root" ) );

        // a signature file that is not one
        ASSERT_TRUE( WriteFileBytes( repository.GetPointerFilePath(), pointerBytes ) );
        ASSERT_TRUE( WriteFileBytes( PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetPointerFilePath() ), TextBuffer( "not a signature" ) ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a malformed signature file" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount refused: a pointer and a manifest that do not belong together, or a pointer of another channel" )
    try
    {
        CTestRepository repository( "patcherview_refuse_mismatch" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );
        const PATCHER::CChannelPointer good = repository.GetLastPointer();
        CORE::CDynamicBuffer bytes;

        // the manifest named is not the one whose digest the pointer has
        PATCHER::CChannelPointer pointer = good;
        pointer.manifestSha256 = Sha256Hex( TextBuffer( "another manifest" ) );
        ASSERT_TRUE( repository.WritePointer( pointer, repository.GetKey(), bytes ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_POINTER_MISMATCH, "a digest of another manifest" ) );

        // the pointer says another sequence than the manifest has
        pointer = good;
        pointer.sequence = 2;
        ASSERT_TRUE( repository.WritePointer( pointer, repository.GetKey(), bytes ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_POINTER_MISMATCH, "a sequence the manifest does not have" ) );

        // the pointer of another channel at the place of this one
        pointer = good;
        pointer.channel = "beta";
        ASSERT_TRUE( repository.WritePointer( pointer, repository.GetKey(), bytes ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_POINTER_MISMATCH, "the pointer of another channel by its URI" ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakeRootSettings(), TLoadResult::LOADRESULT_POINTER_MISMATCH, "the pointer of another channel by the root" ) );

        // the right pointer again
        ASSERT_TRUE( repository.WritePointer( good, repository.GetKey(), bytes ) );
        ASSERT_TRUE( MountsStandardRelease( repository.MakeRootSettings(), 1, repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount refused: a sequence below minimumSequence, and an expired manifest" )
    try
    {
        CTestRepository repository( "patcherview_refuse_sequence" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 3 ) );

        TViewSettings settings = repository.MakePointerSettings();
        settings.minimumSequence = 4;
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_ROLLBACK, "below the minimum sequence" ) );
        settings = repository.MakeManifestSettings();
        settings.minimumSequence = 4;
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_ROLLBACK, "a fixed manifest below the minimum sequence" ) );
        settings.minimumSequence = 3;
        ASSERT_TRUE( MountsStandardRelease( settings, 3, repository ) );

        CTestRepository::SPublishOptions options;
        options.createdUtc = 1000000;
        options.expiresUtc = 2000000;
        ASSERT_TRUE( repository.Publish( 4, options ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_EXPIRED, "an expired manifest" ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakeManifestSettings(), TLoadResult::LOADRESULT_EXPIRED, "an expired fixed manifest" ) );

        // an expiry ahead is no expiry
        options.createdUtc = 0;
        options.expiresUtc = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() + 86400000;
        ASSERT_TRUE( repository.Publish( 5, options ) );
        ASSERT_TRUE( MountsStandardRelease( repository.MakePointerSettings(), 5, repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount refused: a signature file that is missing, a document that is missing, a document above maxDocumentBytes" )
    try
    {
        CTestRepository repository( "patcherview_refuse_missing" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        const CORE::CString manifestSignature = PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetLastManifestFilePath() );
        ASSERT_TRUE( CORE::DeleteFile( manifestSignature ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_MISSING, "a manifest without a signature" ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakeManifestSettings(), TLoadResult::LOADRESULT_SIGNATURE_MISSING, "a fixed manifest without a signature" ) );

        ASSERT_TRUE( repository.Publish( 1 ) );
        ASSERT_TRUE( CORE::DeleteFile( PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetPointerFilePath() ) ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_MISSING, "a pointer without a signature" ) );

        // a signature at another place, named by signatureUri
        ASSERT_TRUE( repository.Publish( 1 ) );
        const CORE::CString pointerSignature = PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetPointerFilePath() );
        CORE::CDynamicBuffer signatureFile;
        ASSERT_TRUE( ReadFileBytes( pointerSignature, signatureFile ) );
        ASSERT_TRUE( WriteFileBytes( repository.GetRootDir() + "/elsewhere/pointer.sig", signatureFile ) );
        ASSERT_TRUE( CORE::DeleteFile( pointerSignature ) );
        TViewSettings settings = repository.MakePointerSettings();
        settings.signatureUri = repository.GetRootUri() + "elsewhere/pointer.sig";
        ASSERT_TRUE( MountsStandardRelease( settings, 1, repository ) );

        settings = repository.MakePointerSettings();
        settings.pointerUri = repository.GetRootUri() + "nothing/here.json";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_FETCH_FAILED, "a pointer that is not there" ) );
        settings.pointerUri = "noscheme";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_FETCH_FAILED, "a pointer URI without a scheme" ) );

        // too large: the pointer, then the manifest
        ASSERT_TRUE( repository.Publish( 1 ) );
        settings = repository.MakePointerSettings();
        settings.maxDocumentBytes = 20;
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_DOCUMENT_TOO_LARGE, "a pointer above the limit" ) );
        settings.maxDocumentBytes = repository.GetLastPointerBytes().GetDataSize() + 16;
        ASSERT_TRUE( settings.maxDocumentBytes < repository.GetLastManifestBytes().GetDataSize() );
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_DOCUMENT_TOO_LARGE, "a manifest above the limit" ) );
        settings.maxDocumentBytes = repository.GetLastManifestBytes().GetDataSize();
        ASSERT_TRUE( MountsStandardRelease( settings, 1, repository ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount refused: settings without a trusted key or with a malformed one, and settings that do not say what to mount" )
    try
    {
        CTestRepository repository( "patcherview_refuse_settings" );
        AddStandardFiles( repository );
        ASSERT_TRUE( repository.Publish( 1 ) );

        TViewSettings settings = repository.MakePointerSettings();
        settings.trustedKeys.Clear();
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "no trusted key" ) );
        settings.trustedKeys = "abcdef";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "a malformed key" ) );
        settings.trustedKeys = repository.GetKey().publicKeyHex + ";zz";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_NO_TRUSTED_KEYS, "a malformed second key" ) );

        settings = repository.MakePointerSettings();
        settings.manifestUri = repository.GetLastManifestUri();
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_BAD_SETTINGS, "a pointer and a manifest" ) );
        settings.pointerUri.Clear();
        settings.manifestUri.Clear();
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_BAD_SETTINGS, "neither a pointer nor a manifest" ) );
        settings = repository.MakeRootSettings();
        settings.channel.Clear();
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_BAD_SETTINGS, "a product without a channel" ) );
        settings = repository.MakeRootSettings();
        settings.channel = "no/channel";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_BAD_SETTINGS, "a channel that is no identifier" ) );

        // a manifest that tells no root, without blobBase
        TESTFW::CScopedTestDir loose( "patcherview_loose_manifest" );
        CORE::CDynamicBuffer manifestBytes;
        CORE::CDynamicBuffer signature;
        ASSERT_TRUE( ReadFileBytes( repository.GetLastManifestFilePath(), manifestBytes ) );
        ASSERT_TRUE( ReadFileBytes( PATCHER::CRepositoryLayout::GetSignaturePath( repository.GetLastManifestFilePath() ), signature ) );
        ASSERT_TRUE( WriteFileBytes( loose.GetPath() + "/release.json", manifestBytes ) );
        ASSERT_TRUE( WriteFileBytes( loose.GetPath() + "/release.json.sig", signature ) );
        settings = repository.MakeManifestSettings();
        settings.manifestUri = ToFileUri( loose.GetPath() + "/release.json" );
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_BAD_SETTINGS, "a manifest outside a repository without blobBase" ) );
        settings.blobBase = repository.GetRootUri() + "blobs/";
        ASSERT_TRUE( MountsStandardRelease( settings, 1, repository ) );

        // the data store codec of the documents has to be there
        settings = repository.MakePointerSettings();
        settings.documentCodec = "nosuchcodec";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_NO_CODEC, "an unknown document codec" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Mount refused: a manifest with a file in the reserved directory .release, or that breaks a rule of the documents" )
    try
    {
        CTestRepository repository( "patcherview_refuse_reserved" );
        AddStandardFiles( repository );
        repository.AddFile( ".release/manifest.json", TextBuffer( "a file that would hide the verified manifest" ) );
        ASSERT_TRUE( repository.Publish( 1 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_RESERVED_PATH, "a file in .release" ) );

        repository.RemoveFile( ".release/manifest.json" );
        repository.AddFile( ".Release/other.txt", TextBuffer( "the reserved directory in another case" ) );
        ASSERT_TRUE( repository.Publish( 2 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_RESERVED_PATH, "a file in .Release" ) );

        repository.RemoveFile( ".Release/other.txt" );
        repository.AddFile( ".release", TextBuffer( "a file with the name of the reserved directory" ) );
        ASSERT_TRUE( repository.Publish( 3 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_RESERVED_PATH, "a file named .release" ) );

        // a name that only starts like it is a name like any other
        repository.RemoveFile( ".release" );
        repository.AddFile( ".released/notes.txt", TextBuffer( "not reserved" ) );
        ASSERT_TRUE( repository.Publish( 4 ) );
        TViewArchive archive;
        ASSERT_TRUE( archive.LoadArchive( repository.MakePointerSettings(), "patcher-test" ) );
        ASSERT_TRUE( archive.FileExists( ".released/notes.txt" ) );
        archive.UnloadArchive();

        // a path that leaves the tree: the rules of the documents refuse it
        repository.RemoveFile( ".released/notes.txt" );
        repository.AddFile( "dir/../../escape.txt", TextBuffer( "outside" ) );
        ASSERT_TRUE( repository.Publish( 5 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_INVALID_DOCUMENT, "a path with .." ) );

        // the same path twice
        repository.RemoveFile( "dir/../../escape.txt" );
        repository.AddFile( SmallFile, TextBuffer( "a second a.txt" ), false, false, "other" );
        ASSERT_TRUE( repository.Publish( 6 ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_INVALID_DOCUMENT, "a path twice" ) );

        // a manifest that is no manifest, signed
        CORE::CString filePath;
        CORE::CString uri;
        CORE::CDynamicBuffer bytes = TextBuffer( "{ \"format\": \"something else\" }" );
        ASSERT_TRUE( CTestRepository::WriteSigned( repository.GetRootDir() + "/testproduct/manifests/other.json", bytes, TSignedDocument::DOCUMENTKIND_MANIFEST, repository.GetKey() ) );
        TViewSettings settings = repository.MakeManifestSettings();
        settings.manifestUri = repository.GetRootUri() + "testproduct/manifests/other.json";
        ASSERT_TRUE( ExpectLoadFailure( settings, TLoadResult::LOADRESULT_MALFORMED_DOCUMENT, "a document of another format" ) );

        // a pointer signed as a manifest is refused: the kind is part of what is signed
        CORE::CDynamicBuffer pointerBytes = repository.GetLastPointerBytes();
        ASSERT_TRUE( CTestRepository::WriteSigned( repository.GetPointerFilePath(), pointerBytes, TSignedDocument::DOCUMENTKIND_MANIFEST, repository.GetKey() ) );
        ASSERT_TRUE( ExpectLoadFailure( repository.MakePointerSettings(), TLoadResult::LOADRESULT_SIGNATURE_REFUSED, "a pointer signed as a manifest" ) );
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
PerformPatcherViewMountingTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "vfspluginPATCHER.Mounting" );

    TestMountForms();
    TestVerificationFailures();
}

/*-------------------------------------------------------------------------*/
