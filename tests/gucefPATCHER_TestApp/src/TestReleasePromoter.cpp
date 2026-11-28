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

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_PATCHER_CRELEASEPROMOTER_H
#include "gucefPATCHER_CReleasePromoter.h"
#define GUCEF_PATCHER_CRELEASEPROMOTER_H
#endif /* GUCEF_PATCHER_CRELEASEPROMOTER_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#include "TestPatcherUtils.h"
#include "TestPublisherFixture.h"
#include "TestScratchInstall.h"
#include "TestClientView.h"
#include "TestReleasePromoter.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

namespace {

const char* const Product = "game.promo";

/*-------------------------------------------------------------------------*/

bool
Has( const CORE::CString& text, const char* part )
{GUCEF_TRACE;
    return text.HasSubstr( part ) >= 0;
}

/*-------------------------------------------------------------------------*/

/** The tree of a release: a text that zlib makes smaller and changes with the number, a binary with leaf hashes, a file in a directory */
bool
WriteTree( const CPublisherFixture& fixture, UInt32 number )
{GUCEF_TRACE;
    CORE::CString text;
    for ( int i=0; i<100; ++i )
        text += "a text that zlib makes smaller\n";
    return fixture.WriteSourceFile( "a.txt", text + "release " + CORE::ToString( number ) + "\n" ) &&
           fixture.WritePseudoRandomFile( "b.bin", 200 * 1024, 3 ) &&
           fixture.WriteSourceFile( "c/d.txt", "d" );
}

/*-------------------------------------------------------------------------*/

bool
PublishRelease( const CPublisherFixture& fixture, const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, UInt32 number, CReleasePublishResult& result )
{GUCEF_TRACE;
    CReleasePublisherSettings settings = fixture.MakeSettings( product, channel, sequence );
    settings.treeSidecarFromBytes = 64 * 1024;
    return WriteTree( fixture, number ) && fixture.Publish( settings, result );
}

/*-------------------------------------------------------------------------*/

CReleasePromoter::SSettings
MakeSettings( const CPublisherFixture& source, const CORE::CString& product, const CORE::CString& from, const CORE::CString& to )
{GUCEF_TRACE;
    CReleasePromoter::SSettings settings;
    settings.product = product;
    settings.sourceChannel = from;
    settings.targetChannel = to;
    settings.sourceRepositoryPath = source.GetRepositoryVfsPath();
    settings.copyThreadPoolName = "patcher.cpu.test";
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
Promote( const CPublisherFixture& fixture, const CReleasePromoter::SSettings& settings, CReleasePromoter::SResult& result )
{GUCEF_TRACE;
    CReleasePromoter promoter( VFS::CVfsGlobal::Instance()->GetVfs() );
    return promoter.Promote( settings, fixture.GetTrustedKeys(), fixture.GetSeed(), result );
}

/*-------------------------------------------------------------------------*/

UInt32
CountManifests( const CPublisherFixture& fixture, const CORE::CString& product )
{GUCEF_TRACE;
    CORE::CString::StringVector names;
    fixture.GetRepository().ListManifestNames( product, names );
    return (UInt32) names.size();
}

/*-------------------------------------------------------------------------*/

bool
PointerExists( const CPublisherFixture& fixture, const CORE::CString& product, const CORE::CString& channel )
{GUCEF_TRACE;
    CORE::CString path;
    return CRepositoryLayout::GetPointerPath( product, channel, path ) && fixture.GetRepository().FileExists( path );
}

/*-------------------------------------------------------------------------*/

bool
PointerBytes( const CPublisherFixture& fixture, const CORE::CString& product, const CORE::CString& channel, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;
    CORE::CString path;
    return CRepositoryLayout::GetPointerPath( product, channel, path ) && fixture.ReadRepositoryFile( path, bytes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
BlobPathOfFile( const CReleaseManifest& manifest, const CORE::CString& filePath )
{GUCEF_TRACE;
    CORE::CString blobPath;
    const CReleaseFileEntry* entry = manifest.FindFile( filePath );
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
SameFiles( const CReleaseManifest& a, const CReleaseManifest& b )
{GUCEF_TRACE;
    if ( a.GetFileCount() != b.GetFileCount() || a.version != b.version || a.createdUtc != b.createdUtc )
        return false;
    for ( size_t c=0; c<a.components.size(); ++c )
    {
        for ( size_t f=0; f<a.components[ c ].files.size(); ++f )
        {
            const CReleaseFileEntry* other = b.FindFile( a.components[ c ].files[ f ].path );
            if ( GUCEF_NULL == other || !( *other == a.components[ c ].files[ f ] ) )
                return false;
        }
    }
    return true;
}

}

/*-------------------------------------------------------------------------*/

void
PerformReleasePromoterTests( void )
{GUCEF_TRACE;
    GUCEF_TESTFW_SUITE_SCOPE( "ReleasePromoter" );

    if ( !IsSignatureCodecAvailable() || !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ReleasePromoter tests: the ed25519 or the json codec is not there, the tests are not run" );
        return;
    }

    GUCEF_TESTFW_TESTCASE( "the release of beta is promoted to stable: no blob is written, the pointer names it and a client updates from stable" )
    try
    {
        CPublisherFixture fixture( "patcher_promote_basic" );
        ASSERT_TRUE( fixture.IsReady() );
        CReleasePublishResult beta1, beta2;
        ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 1, 1, beta1 ) && PublishRelease( fixture, Product, "beta", 2, 2, beta2 ) );
        const UInt32 blobs = fixture.CountBlobs();
        const UInt32 trees = fixture.CountTreeFiles();

        CReleasePromoter::SResult result;
        ASSERT_TRUE( Promote( fixture, MakeSettings( fixture, Product, "beta", "stable" ), result ) );
        ASSERT_TRUE( result.success && !result.unchanged && !result.dryRun && result.errors.empty() );
        ASSERT_TRUE( 2 == result.sequence && 2 == result.sourceSequence && 0 == result.previousTargetSequence );
        ASSERT_TRUE( 0 == result.blobsCopied && 0 == result.blobsPresent && 3 == result.blobsInRelease );
        ASSERT_TRUE( beta2.manifestName == result.sourceManifestName && result.manifestName != result.sourceManifestName );
        ASSERT_TRUE( blobs == fixture.CountBlobs() && trees == fixture.CountTreeFiles() );
        ASSERT_TRUE( 3 == CountManifests( fixture, Product ) && PointerExists( fixture, Product, "stable" ) );

        // the repository as a whole verifies, deep, and the manifest of stable is the release of beta named for its channel
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
        ASSERT_TRUE( 2 == report.pointersChecked && 3 == report.manifestsChecked );
        CReleaseManifest stable;
        CReleaseManifest beta;
        CChannelPointer stablePointer;
        CChannelPointer betaPointer;
        CORE::CDynamicBuffer stableBytes;
        CORE::CDynamicBuffer betaBytes;
        ASSERT_TRUE( ReadPublishedManifest( fixture, Product, "stable", stable, stableBytes, stablePointer ) );
        ASSERT_TRUE( ReadPublishedManifest( fixture, Product, "beta", beta, betaBytes, betaPointer ) );
        ASSERT_TRUE( "stable" == stable.channel && "beta" == beta.channel && 2 == stable.sequence );
        ASSERT_TRUE( SameFiles( stable, beta ) && stable.IsValid() );
        ASSERT_TRUE( stablePointer.manifestName == result.manifestName && stablePointer.manifestSha256 == result.manifestSha256 && stablePointer.IsConsistentWith( stable, CReleaseRepository::Sha256Hex( stableBytes ) ) );
        ASSERT_TRUE( beta2.manifestName == betaPointer.manifestName );          // beta is as it was

        // a client of stable gets the files of the release from the blobs
        {
            CClientView view( "PromoteStable" );
            CScratchInstall install( "PromoteInstall" );
            CORE::CString error;
            ASSERT_TRUE( install.IsMounted() && view.Prepare( fixture.GetRepository(), Product, "stable", fixture.GetTrustedKeys(), false, error ) );
            CProductUpdater::SJobResult update;
            ASSERT_TRUE( view.UpdateInstall( install, update ) && update.success && 2 == update.targetSequence && "stable" == update.channel );
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );

            // the same promotion again is no change
            const CORE::CString before = result.pointerPath;
            ASSERT_TRUE( Promote( fixture, MakeSettings( fixture, Product, "beta", "stable" ), result ) );
            ASSERT_TRUE( result.success && result.unchanged && before == result.pointerPath );
            ASSERT_TRUE( 3 == CountManifests( fixture, Product ) );

            // the next release of beta, promoted: the client moves on
            CReleasePublishResult beta3;
            ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 3, 3, beta3 ) );
            ASSERT_TRUE( Promote( fixture, MakeSettings( fixture, Product, "beta", "stable" ), result ) );
            ASSERT_TRUE( result.success && !result.unchanged && 3 == result.sequence && 2 == result.previousTargetSequence );
            CClientView viewThree( "PromoteStableThree" );
            ASSERT_TRUE( viewThree.Prepare( fixture.GetRepository(), Product, "stable", fixture.GetTrustedKeys(), false, error ) );
            ASSERT_TRUE( viewThree.UpdateInstall( install, update ) && update.success && 3 == update.targetSequence );
            ASSERT_TRUE( viewThree.InstallHoldsRelease( install, error ) );
        }
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the sequence of the target channel only goes up: lower, equal for another release, and a channel that is further on" )
    try
    {
        CPublisherFixture fixture( "patcher_promote_sequence" );
        ASSERT_TRUE( fixture.IsReady() );
        CReleasePublishResult published;
        ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 1, 1, published ) && PublishRelease( fixture, Product, "beta", 2, 2, published ) );
        CReleasePromoter::SResult result;
        ASSERT_TRUE( Promote( fixture, MakeSettings( fixture, Product, "beta", "stable" ), result ) && 2 == result.sequence );
        ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 3, 3, published ) );
        CORE::CDynamicBuffer pointerBefore;
        ASSERT_TRUE( PointerBytes( fixture, Product, "stable", pointerBefore ) );
        const UInt32 manifests = CountManifests( fixture, Product );

        // a lower sequence, and the sequence of the pointer for another release
        CReleasePromoter::SSettings lower = MakeSettings( fixture, Product, "beta", "stable" );
        lower.sequence = 1;
        ASSERT_FALSE( Promote( fixture, lower, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "below" ) );
        CReleasePromoter::SSettings equal = MakeSettings( fixture, Product, "beta", "stable" );
        equal.sequence = 2;
        ASSERT_FALSE( Promote( fixture, equal, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "another release" ) );

        // nothing changed: the pointer is the same bytes, no manifest was written
        CORE::CDynamicBuffer pointerAfter;
        ASSERT_TRUE( PointerBytes( fixture, Product, "stable", pointerAfter ) && pointerAfter.GetDataSize() == pointerBefore.GetDataSize() &&
                     0 == memcmp( pointerAfter.GetConstBufferPtr(), pointerBefore.GetConstBufferPtr(), pointerBefore.GetDataSize() ) );
        ASSERT_TRUE( manifests == CountManifests( fixture, Product ) );

        // a channel that is further on than the release is: the release is renumbered on request only
        CReleasePublishResult stable10;
        ASSERT_TRUE( PublishRelease( fixture, "game.ahead", "stable", 10, 10, stable10 ) && PublishRelease( fixture, "game.ahead", "beta", 5, 5, published ) );
        ASSERT_FALSE( Promote( fixture, MakeSettings( fixture, "game.ahead", "beta", "stable" ), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "below" ) && Has( result.GetFirstError(), "--sequence" ) );
        CReleasePromoter::SSettings renumbered = MakeSettings( fixture, "game.ahead", "beta", "stable" );
        renumbered.sequence = 11;
        ASSERT_TRUE( Promote( fixture, renumbered, result ) );
        ASSERT_TRUE( result.success && 11 == result.sequence && 5 == result.sourceSequence && 10 == result.previousTargetSequence );
        CReleaseManifest manifest;
        CChannelPointer pointer;
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( ReadPublishedManifest( fixture, "game.ahead", "stable", manifest, bytes, pointer ) );
        ASSERT_TRUE( 11 == manifest.sequence && 11 == pointer.sequence && "stable" == manifest.channel );
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );

        // a manifest of the target channel at the sequence that no pointer names: left by a publish that did not finish
        CReleasePublishResult stray;
        ASSERT_TRUE( PublishRelease( fixture, "game.stray", "stable", 7, 70, stray ) && PublishRelease( fixture, "game.stray", "beta", 7, 71, published ) );
        ASSERT_TRUE( fixture.DeleteRepositoryFile( "game.stray/channels/stable.json" ) && fixture.DeleteRepositoryFile( "game.stray/channels/stable.json.sig" ) );
        ASSERT_FALSE( Promote( fixture, MakeSettings( fixture, "game.stray", "beta", "stable" ), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "another manifest of the sequence 7" ) );
        ASSERT_FALSE( PointerExists( fixture, "game.stray", "stable" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a dry run does every check and writes nothing" )
    try
    {
        CPublisherFixture fixture( "patcher_promote_dry" );
        CPublisherFixture production( "patcher_promote_dry_production" );
        ASSERT_TRUE( fixture.IsReady() && production.IsReady() );
        CReleasePublishResult published;
        ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 1, 1, published ) );
        const UInt32 manifests = CountManifests( fixture, Product );
        const UInt32 blobs = fixture.CountBlobs();

        CReleasePromoter::SSettings dry = MakeSettings( fixture, Product, "beta", "stable" );
        dry.dryRun = true;
        CReleasePromoter::SResult result;
        ASSERT_TRUE( Promote( fixture, dry, result ) );
        ASSERT_TRUE( result.success && result.dryRun && !result.unchanged && 1 == result.sequence && !result.manifestName.IsNULLOrEmpty() );
        ASSERT_TRUE( !PointerExists( fixture, Product, "stable" ) && manifests == CountManifests( fixture, Product ) && blobs == fixture.CountBlobs() );

        // a dry run refuses what the real one would
        ASSERT_TRUE( fixture.GetRepository().FileExists( "game.promo/channels/beta.json" ) && fixture.DeleteRepositoryFile( "game.promo/channels/beta.json.sig" ) );
        ASSERT_FALSE( Promote( fixture, dry, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "refused" ) );

        // between repositories it counts what would be copied and copies nothing
        CPublisherFixture fresh( "patcher_promote_dry_fresh" );
        ASSERT_TRUE( fresh.IsReady() );
        CReleasePublishResult freshPublished;
        ASSERT_TRUE( PublishRelease( fresh, Product, "beta", 1, 1, freshPublished ) );
        CReleasePromoter::SSettings across = MakeSettings( fresh, Product, "beta", "stable" );
        across.targetRepositoryPath = production.GetRepositoryVfsPath();
        across.dryRun = true;
        ASSERT_TRUE( Promote( fresh, across, result ) );
        ASSERT_TRUE( result.success && 3 == result.blobsCopied && 0 == result.blobsPresent && result.bytesCopied > 200 * 1024 );
        ASSERT_TRUE( 0 == production.CountBlobs() && 0 == CountManifests( production, Product ) && !PointerExists( production, Product, "stable" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a missing, truncated or damaged blob stops the promotion before the manifest and the pointer are written" )
    try
    {
        CPublisherFixture fixture( "patcher_promote_damage" );
        ASSERT_TRUE( fixture.IsReady() );
        CReleasePublishResult beta;
        ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 1, 1, beta ) );
        const UInt32 manifests = CountManifests( fixture, Product );
        const CORE::CString binaryBlob = BlobPathOfFile( beta.manifest, "b.bin" );
        const CORE::CString textBlob = BlobPathOfFile( beta.manifest, "a.txt" );
        CORE::CDynamicBuffer saved;
        CReleasePromoter::SResult result;
        CReleasePromoter::SSettings shallow = MakeSettings( fixture, Product, "beta", "stable" );
        CReleasePromoter::SSettings deep = shallow;
        deep.deep = true;

        // missing
        ASSERT_TRUE( fixture.ReadRepositoryFile( textBlob, saved ) && fixture.DeleteRepositoryFile( textBlob ) );
        ASSERT_FALSE( Promote( fixture, shallow, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "blob missing" ) && Has( result.GetFirstError(), textBlob.C_String() ) );
        ASSERT_TRUE( !PointerExists( fixture, Product, "stable" ) && manifests == CountManifests( fixture, Product ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( textBlob, saved ) );

        // truncated: the stored size says so, without reading it
        ASSERT_TRUE( fixture.ReadRepositoryFile( binaryBlob, saved ) );
        CORE::CDynamicBuffer half( saved );
        half.SetDataSize( half.GetDataSize() / 2 );
        ASSERT_TRUE( fixture.DeleteRepositoryFile( binaryBlob ) && fixture.WriteRepositoryFile( binaryBlob, half ) );
        ASSERT_FALSE( Promote( fixture, shallow, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "size mismatch" ) );
        ASSERT_TRUE( !PointerExists( fixture, Product, "stable" ) && manifests == CountManifests( fixture, Product ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( binaryBlob, saved ) );

        // the same size and other content: only the deep promotion reads it
        ASSERT_TRUE( FlipByte( fixture, binaryBlob, 1000 ) );
        ASSERT_FALSE( Promote( fixture, deep, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "content mismatch" ) );
        ASSERT_TRUE( !PointerExists( fixture, Product, "stable" ) && manifests == CountManifests( fixture, Product ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( binaryBlob, saved ) );

        // a zlib blob that does not decode
        ASSERT_TRUE( fixture.ReadRepositoryFile( textBlob, saved ) && FlipByte( fixture, textBlob, 10 ) );
        ASSERT_FALSE( Promote( fixture, deep, result ) );
        ASSERT_TRUE( !PointerExists( fixture, Product, "stable" ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( textBlob, saved ) );

        // leaf hashes of another file
        CORE::CString treePath;
        const CReleaseFileEntry* binary = beta.manifest.FindFile( "b.bin" );
        ASSERT_TRUE( GUCEF_NULL != binary && CRepositoryLayout::GetBlobTreePath( binary->blob, treePath ) && fixture.ReadRepositoryFile( treePath, saved ) );
        ASSERT_TRUE( FlipByte( fixture, treePath, 5 ) );
        ASSERT_FALSE( Promote( fixture, deep, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "leaf hashes" ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( treePath, saved ) );

        // all well again: the promotion goes through
        ASSERT_TRUE( Promote( fixture, deep, result ) && result.success && PointerExists( fixture, Product, "stable" ) );
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( fixture.VerifyRepository( true, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a source that does not verify, an expired release, a wrong channel and wrong settings are refused; the time of the check can be given" )
    try
    {
        CPublisherFixture fixture( "patcher_promote_refused" );
        ASSERT_TRUE( fixture.IsReady() );
        CReleasePublishResult beta;
        ASSERT_TRUE( PublishRelease( fixture, Product, "beta", 1, 1, beta ) );
        CReleasePromoter::SResult result;

        // another key: the pointer is not trusted
        CTrustedKeySet nobody;
        CReleasePromoter promoter( VFS::CVfsGlobal::Instance()->GetVfs() );
        ASSERT_FALSE( promoter.Promote( MakeSettings( fixture, Product, "beta", "stable" ), nobody, fixture.GetSeed(), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "pointer" ) && Has( result.GetFirstError(), "refused" ) );

        // the manifest tampered with after it was signed
        CORE::CDynamicBuffer saved;
        const CORE::CString manifestPath = "game.promo/manifests/" + beta.manifestName;
        ASSERT_TRUE( fixture.ReadRepositoryFile( manifestPath, saved ) && FlipByte( fixture, manifestPath, 30 ) );
        ASSERT_FALSE( Promote( fixture, MakeSettings( fixture, Product, "beta", "stable" ), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "manifest" ) );
        ASSERT_TRUE( fixture.WriteRepositoryFile( manifestPath, saved ) );

        // a channel that has no pointer
        ASSERT_FALSE( Promote( fixture, MakeSettings( fixture, Product, "alpha", "stable" ), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "no pointer" ) );

        // an expired release is not promoted, unless the check is made as of a time before the expiry
        CReleasePublisherSettings expiring = fixture.MakeSettings( "game.expiry", "beta", 1 );
        expiring.expiresUtc = expiring.createdUtc + 1000;
        CReleasePublishResult expired;
        ASSERT_TRUE( WriteTree( fixture, 9 ) && fixture.Publish( expiring, expired ) );
        ASSERT_FALSE( Promote( fixture, MakeSettings( fixture, "game.expiry", "beta", "stable" ), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "expired" ) );
        CReleasePromoter::SSettings atThen = MakeSettings( fixture, "game.expiry", "beta", "stable" );
        atThen.atUtc = expiring.createdUtc + 10;
        ASSERT_TRUE( Promote( fixture, atThen, result ) && result.success );

        // a target pointer that is not one
        ASSERT_TRUE( PointerExists( fixture, "game.expiry", "stable" ) );
        CORE::CDynamicBuffer garbage;
        garbage.Append( "not a pointer", 13 );
        ASSERT_TRUE( fixture.WriteRepositoryFile( "game.expiry/channels/stable.json", garbage ) );
        CReleasePublishResult second;
        expiring.sequence = 2;
        expiring.expiresUtc = 0;
        ASSERT_TRUE( fixture.Publish( expiring, second ) );
        ASSERT_FALSE( Promote( fixture, MakeSettings( fixture, "game.expiry", "beta", "stable" ), result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "cannot be read" ) );

        // settings that cannot be right
        CReleasePromoter::SSettings settings = MakeSettings( fixture, Product, "beta", "beta" );
        CORE::CString problem;
        ASSERT_FALSE( settings.IsValid( problem ) );
        ASSERT_TRUE( Has( problem, "same channel" ) );
        ASSERT_FALSE( Promote( fixture, settings, result ) );
        settings = MakeSettings( fixture, "keys", "beta", "stable" );
        ASSERT_FALSE( settings.IsValid( problem ) );
        settings = MakeSettings( fixture, Product, "beta", "bad/channel" );
        ASSERT_FALSE( settings.IsValid( problem ) );
        settings = MakeSettings( fixture, Product, "beta", "stable" );
        settings.readChunkBytes = 1000;
        ASSERT_FALSE( settings.IsValid( problem ) );
        settings = MakeSettings( fixture, Product, "beta", "stable" );
        settings.sourceRepositoryPath.Clear();
        ASSERT_FALSE( settings.IsValid( problem ) );
        settings = MakeSettings( fixture, Product, "beta", "stable" );
        settings.targetRepositoryPath = "no.such.mount";
        ASSERT_FALSE( Promote( fixture, settings, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "writeable" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "from a staging repository to a production one: the missing blobs are copied and verified, then the manifest, then the pointer" )
    try
    {
        CPublisherFixture staging( "patcher_promote_staging" );
        CPublisherFixture production( "patcher_promote_production" );
        ASSERT_TRUE( staging.IsReady() && production.IsReady() );
        CReleasePublishResult one, two;
        ASSERT_TRUE( PublishRelease( staging, Product, "beta", 1, 1, one ) && PublishRelease( staging, Product, "beta", 2, 2, two ) );

        CReleasePromoter::SSettings across = MakeSettings( staging, Product, "beta", "stable" );
        across.targetRepositoryPath = production.GetRepositoryVfsPath();
        across.deep = true;
        CReleasePromoter::SResult result;
        ASSERT_TRUE( Promote( staging, across, result ) );
        ASSERT_TRUE( result.success && 2 == result.sequence && 3 == result.blobsCopied && 0 == result.blobsPresent );
        ASSERT_TRUE( result.bytesCopied > 200 * 1024 && result.bytesHashed > 0 );
        ASSERT_TRUE( 3 == production.CountBlobs() && 1 == production.CountTreeFiles() && 0 == production.CountTemporaryFiles() );
        ASSERT_TRUE( 1 == CountManifests( production, Product ) && PointerExists( production, Product, "stable" ) && !PointerExists( production, Product, "beta" ) );
        ASSERT_TRUE( !PointerExists( staging, Product, "stable" ) );

        // production holds a sound repository by itself, deep, with the key of the promotion
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( CReleasePublisher::VerifyRepository( VFS::CVfsGlobal::Instance()->GetVfs(), production.GetRepositoryVfsPath(), staging.GetTrustedKeys(), true, report ) );
        ASSERT_TRUE( 1 == report.pointersChecked && 1 == report.manifestsChecked );

        // and a client of production installs from it
        {
            CClientView view( "PromoteProduction" );
            CScratchInstall install( "PromoteProductionInstall" );
            CORE::CString error;
            ASSERT_TRUE( install.IsMounted() && view.Prepare( production.GetRepository(), Product, "stable", staging.GetTrustedKeys(), false, error ) );
            CProductUpdater::SJobResult update;
            ASSERT_TRUE( view.UpdateInstall( install, update ) && update.success && 2 == update.targetSequence );
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
        }

        // the next release: only what production lacks is copied
        CReleasePublishResult three;
        ASSERT_TRUE( PublishRelease( staging, Product, "beta", 3, 3, three ) );
        ASSERT_TRUE( Promote( staging, across, result ) );
        ASSERT_TRUE( result.success && 3 == result.sequence && 1 == result.blobsCopied && 2 == result.blobsPresent && 2 == result.previousTargetSequence );
        ASSERT_TRUE( 4 == production.CountBlobs() && 2 == CountManifests( production, Product ) );

        // again: the pointer names it already
        ASSERT_TRUE( Promote( staging, across, result ) );
        ASSERT_TRUE( result.success && result.unchanged && 0 == result.blobsCopied );

        // a blob of production that is damaged is written again by a deep promotion
        CReleasePublishResult four;
        ASSERT_TRUE( PublishRelease( staging, Product, "beta", 4, 4, four ) );
        ASSERT_TRUE( Promote( staging, across, result ) && 4 == result.sequence );
        const CORE::CString binaryBlob = BlobPathOfFile( four.manifest, "b.bin" );
        ASSERT_TRUE( FlipByte( production, binaryBlob, 777 ) );
        CReleasePublishResult five;
        ASSERT_TRUE( PublishRelease( staging, Product, "beta", 5, 5, five ) );
        ASSERT_TRUE( Promote( staging, across, result ) && 5 == result.sequence );
        ASSERT_TRUE( 2 == result.blobsCopied && 1 == result.blobsPresent );          // the new text, and the damaged binary written again
        CRepositoryVerifier::SReport damaged;
        ASSERT_TRUE( CReleasePublisher::VerifyRepository( VFS::CVfsGlobal::Instance()->GetVfs(), production.GetRepositoryVfsPath(), staging.GetTrustedKeys(), true, damaged ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "between repositories a source blob that is damaged is found by the copy, and the pointer, the manifest and the blob name stay as they were" )
    try
    {
        CPublisherFixture staging( "patcher_promote_copy_damage" );
        CPublisherFixture production( "patcher_promote_copy_damage_production" );
        ASSERT_TRUE( staging.IsReady() && production.IsReady() );
        CReleasePublishResult one, two;
        ASSERT_TRUE( PublishRelease( staging, Product, "beta", 1, 1, one ) );
        CReleasePromoter::SSettings across = MakeSettings( staging, Product, "beta", "stable" );
        across.targetRepositoryPath = production.GetRepositoryVfsPath();
        CReleasePromoter::SResult result;
        ASSERT_TRUE( Promote( staging, across, result ) && 1 == result.sequence );
        const UInt32 blobs = production.CountBlobs();
        CORE::CDynamicBuffer pointerBefore;
        ASSERT_TRUE( PointerBytes( production, Product, "stable", pointerBefore ) );

        // release 2 with a new text: its blob has the right size and other content in the staging repository, which a shallow promotion does not look at
        ASSERT_TRUE( PublishRelease( staging, Product, "beta", 2, 2, two ) );
        const CORE::CString textBlob = BlobPathOfFile( two.manifest, "a.txt" );
        ASSERT_TRUE( textBlob != BlobPathOfFile( one.manifest, "a.txt" ) );
        CORE::CDynamicBuffer saved;
        ASSERT_TRUE( staging.ReadRepositoryFile( textBlob, saved ) && FlipByte( staging, textBlob, 12 ) );
        ASSERT_FALSE( Promote( staging, across, result ) );
        ASSERT_TRUE( Has( result.GetFirstError(), "cannot be brought" ) );
        ASSERT_TRUE( blobs == production.CountBlobs() && 0 == production.CountTemporaryFiles() );
        ASSERT_TRUE( 1 == CountManifests( production, Product ) );
        CORE::CDynamicBuffer pointerAfter;
        ASSERT_TRUE( PointerBytes( production, Product, "stable", pointerAfter ) && pointerAfter.GetDataSize() == pointerBefore.GetDataSize() &&
                     0 == memcmp( pointerAfter.GetConstBufferPtr(), pointerBefore.GetConstBufferPtr(), pointerBefore.GetDataSize() ) );
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( CReleasePublisher::VerifyRepository( VFS::CVfsGlobal::Instance()->GetVfs(), production.GetRepositoryVfsPath(), staging.GetTrustedKeys(), true, report ) );

        // repaired, it goes through
        ASSERT_TRUE( staging.WriteRepositoryFile( textBlob, saved ) );
        ASSERT_TRUE( Promote( staging, across, result ) && 2 == result.sequence );
        ASSERT_TRUE( CReleasePublisher::VerifyRepository( VFS::CVfsGlobal::Instance()->GetVfs(), production.GetRepositoryVfsPath(), staging.GetTrustedKeys(), true, report ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
