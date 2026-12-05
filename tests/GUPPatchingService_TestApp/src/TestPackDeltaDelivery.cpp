/*
 *  GUPPatchingService_TestApp: Test application for the GUPPatchingService tool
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

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#include "gucefPATCHER_CReleaseSigningKey.h"
#define GUCEF_PATCHER_CRELEASESIGNINGKEY_H
#endif /* GUCEF_PATCHER_CRELEASESIGNINGKEY_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTASTAGE_H
#include "gucefPATCHER_CPackDeltaStage.h"
#define GUCEF_PATCHER_CPACKDELTASTAGE_H
#endif /* GUCEF_PATCHER_CPACKDELTASTAGE_H ? */

#ifndef GUCEF_GUPPACK_H
#include "gucefGUPPACK.h"
#define GUCEF_GUPPACK_H
#endif /* GUCEF_GUPPACK_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#include "gucefGUPPACK_CGupPackDeltaApplier.h"
#define GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H
#endif /* GUCEF_GUPPACK_CGUPPACKDELTAAPPLIER_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#include "gucefGUPPACK_CGupPackGlobal.h"
#define GUCEF_GUPPACK_CGUPPACKGLOBAL_H
#endif /* GUCEF_GUPPACK_CGUPPACKGLOBAL_H ? */

#ifndef GUCEF_GUPPACK_CGUPPACKBUILDER_H
#include "gucefGUPPACK_CGupPackBuilder.h"
#define GUCEF_GUPPACK_CGUPPACKBUILDER_H
#endif /* GUCEF_GUPPACK_CGUPPACKBUILDER_H ? */

#ifndef GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#include "gucefPATCHER_CGupPackContentUpdateSettings.h"
#define GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H
#endif /* GUCEF_PATCHER_CGUPPACKCONTENTUPDATESETTINGS_H ? */

#ifndef GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#include "gucefPATCHER_CContentUpdateRegistry.h"
#define GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H
#endif /* GUCEF_PATCHER_CCONTENTUPDATEREGISTRY_H ? */

#include "TestGupFixture.h"
#include "TestPackDeltaDelivery.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GupTest;

namespace {

static const char* const PackProduct = "gamepack";
static const char* const PackTarget = "game";

/*-------------------------------------------------------------------------*/

/** Runs a verb of the tool for the target and says what it answered when it did not end well */
bool
RunOk( CServiceWorld& world, const char* verb, SToolRun& run )
{
    const Int32 code = world.Run( verb, PackTarget, run );
    if ( 0 != code )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GupTest: the verb " << verb << " ended with " << code << ": " << run.output );
    return 0 == code;
}

/*-------------------------------------------------------------------------*/

/** A pack key: the seed and the public key as the pack library and the release signing key files know them */
class CPackKey
{
    public:

    CPackKey( void ) : seedHex(), publicHex(), ready( false )
    {
        ready = PATCHER::CReleaseSigningKey::GenerateKeyPair( seedHex, publicHex );
    }

    bool WriteFile( const CORE::CString& path ) const
    {
        CORE::CString error;
        return ready && PATCHER::CReleaseSigningKey::WritePrivateKeyFile( path, seedHex, error );
    }

    bool GetSeed( UInt8* seed32 ) const
    {
        return PATCHER::CGupPackContentUpdateSettings::ParseKey( seedHex, seed32 );
    }

    CORE::CString seedHex;
    CORE::CString publicHex;
    bool ready;
};

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
MakeRandom( UInt32 size, UInt32 seed )
{
    CORE::CDynamicBuffer buffer( size, true );
    UInt32 x = seed * 2654435761u + 12345u;
    for ( UInt32 i = 0; i < size; ++i )
    {
        x = x * 1664525u + 1013904223u;
        const UInt8 byte = (UInt8) ( x >> 24 );
        buffer.Append( &byte, 1 );
    }
    return buffer;
}

/*-------------------------------------------------------------------------*/

bool
ReadBytes( const CORE::CString& path, CORE::CDynamicBuffer& bytes )
{
    CORE::CFileAccess file( path, "rb" );
    if ( !file.Opened() )
        return false;
    bytes.Clear();
    return bytes.Append( file ) == file.GetSize();
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256OfFile( const CORE::CString& path )
{
    CORE::CDynamicBuffer bytes;
    if ( !ReadBytes( path, bytes ) )
        return CORE::CString::Empty;
    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( bytes.GetConstBufferPtr(), bytes.GetDataSize(), digest );
    return CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

/**
 *  The signed pack of version 'version' as the bytes of its file: a large file that never changes, a file in which a region of
 *  each version differs and a text. The blocks of 16 KiB make a change cost a few blocks
 */
bool
BuildPack( const CPackKey& key, UInt32 version, const CORE::CString& scratchFile, CORE::CDynamicBuffer& bytes )
{
    UInt8 seed[ 32 ];
    if ( !key.GetSeed( seed ) )
        return false;
    UInt8 packId[ 16 ];
    UInt8 titleId[ 16 ];
    for ( int i = 0; i < 16; ++i )
    {
        packId[ i ] = (UInt8) ( 40 + i );
        titleId[ i ] = (UInt8) ( 90 + i );
    }
    {
        GUPPACK::CGupPackBuilderSettings settings;
        settings.SetPackName( "gamepack" );
        settings.SetPackId( packId );
        settings.SetTitleId( titleId );
        settings.SetGeneration( version );
        settings.SetBlockSizeLog2( 14 );
        settings.GetSecurity().SetSign( true );
        settings.GetSecurity().SetSigningSeed( seed );
        settings.GetSecurity().SetChannel( 1 );
        settings.GetSecurity().SetClaimedProfile( 1 );
        CORE::CFileAccess output( scratchFile, "wb" );
        if ( !output.Opened() )
            return false;
        GUPPACK::CGupPackBuilder builder( output, settings );
        GUPPACK::CGupPackEntrySettings entry;
        entry.SetScope( GUPPACK::GUPPACK_SCOPE_NONE );

        const CORE::CDynamicBuffer world = MakeRandom( 1500000, 11 );
        if ( !builder.AddEntry( "data/world.bin", world.GetConstBufferPtr(), world.GetDataSize(), entry ) )
            return false;
        CORE::CDynamicBuffer level = MakeRandom( 600000, 12 );
        UInt8* levelBytes = static_cast< UInt8* >( level.GetBufferPtr() );
        for ( UInt32 v = 2; v <= version; ++v )
        {
            const CORE::CDynamicBuffer patch = MakeRandom( 3000, 100 + v );
            ::memcpy( levelBytes + 30000 * v, patch.GetConstBufferPtr(), patch.GetDataSize() );
        }
        if ( !builder.AddEntry( "data/level.bin", level.GetConstBufferPtr(), level.GetDataSize(), entry ) )
            return false;
        const CORE::CString notes = "the notes of version " + CORE::ToString( version ) + "\n";
        if ( !builder.AddEntry( "docs/notes.txt", notes.C_String(), notes.Length(), entry ) || !builder.Finish() )
            return false;
    }
    return ReadBytes( scratchFile, bytes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
JsonStringArray( const CORE::CString& item )
{
    return "[ \"" + item + "\" ]";
}

/*-------------------------------------------------------------------------*/

/** The settings of the service for one target that takes deltas: the engine policy and the pack keys that are trusted */
SConfigSpec
PackSpec( const CORE::CString& trustedKeyHex, UInt32 maxChainLength = 8 )
{
    SConfigSpec spec;
    STargetSpec target;
    target.id = PackTarget;
    target.product = PackProduct;
    target.engineJson = "{ \"packDelta\": { \"enabled\": true, \"minimumBaseBytes\": 0, \"maxChainLength\": " + CORE::ToString( maxChainLength ) + " } }";
    spec.targets.push_back( target );
    if ( !trustedKeyHex.IsNULLOrEmpty() )
        spec.contentUpdateSection = "{ \"trustedPackKeys\": " + JsonStringArray( trustedKeyHex ) + " }";
    return spec;
}

/*-------------------------------------------------------------------------*/

PATCHER::CPackDeltaPublishSettings
PublishPolicy( UInt32 window = 4 )
{
    PATCHER::CPackDeltaPublishSettings settings;
    settings.enabled = true;
    settings.kind = "guppack";
    settings.extensions.clear();
    settings.extensions.insert( "guppack" );
    settings.window = window;
    settings.maxLinkPercentOfPack = 50;
    return settings;
}

/*-------------------------------------------------------------------------*/

/** The strategy of the publisher side: trusts the pack keys given and signs deltas with the key file */
bool
MakePublisherRegistry( PATCHER::CContentUpdateRegistry& registry, const CORE::CString& signingKeyFile, const CORE::CString::StringVector& trusted )
{
    PATCHER::CGupPackContentUpdateSettings settings;
    settings.signingKeyFile = signingKeyFile;
    settings.trustedPackKeys = trusted;
    CORE::CString problem;
    return settings.IsValid( problem ) && PATCHER::CContentUpdateRegistry::RegisterGupPackStrategy( registry, settings );
}

/*-------------------------------------------------------------------------*/

/** The path of a blob of the repository of the world, in the file system */
CORE::CString
BlobDiskPath( const CServiceWorld& world, const CORE::CString& blob )
{
    CORE::CString relative;
    PATCHER::CRepositoryLayout::GetBlobPath( blob, "identity", relative );
    return CORE::CombinePath( world.GetRepositoryDir(), relative );
}

/*-------------------------------------------------------------------------*/

/** What a crash of the update stops at: a step of the journal of the library */
class CStopAtStep : public GUPPACK::IGupPackUpdateObserver
{
    public:

    explicit CStopAtStep( UInt32 step ) : m_step( step ), m_seen( 0 ) {}

    virtual bool OnJournalStep( UInt32 step, const CORE::CString& description ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_seen = step;
        return step != m_step;
    }

    UInt32 GetSeen( void ) const { return m_seen; }

    private:

    UInt32 m_step;
    UInt32 m_seen;
};

/*-------------------------------------------------------------------------*/

bool
HasFileMatching( const CORE::CString& directory, const CORE::CString& suffix )
{
    return HasFileEndingWith( directory, suffix );
}

/*-------------------------------------------------------------------------*/

/**
 *  A world with v1 installed and v2 published, then the library applies the delta of v2 and is stopped at a step of its journal, as a crash
 *  stops it: with 'inPlace' on the installed pack (what a tool run by hand or an earlier run of the library leaves), else into the work area
 *  of the engine. The tool then updates: the installed pack is recovered or its work area taken over, and the install is v2 as published.
 *  'cut' tells whether the apply was stopped (the apply was shorter than the step when it is false)
 */
bool
RunCutScenario( const CPackKey& key, bool inPlace, UInt32 step, bool& cut )
{
    CServiceWorld world( CORE::CString( inPlace ? "PackCutPlace" : "PackCutWork" ) + CORE::ToString( step ) );
    if ( !world.IsReady() )
        return false;
    const CORE::CString keyFile = CORE::CombinePath( world.GetRoot(), "pack.key" );
    if ( !key.WriteFile( keyFile ) )
        return false;
    CORE::CString::StringVector trusted;
    trusted.push_back( key.publicHex );
    PATCHER::CContentUpdateRegistry registry;
    if ( !MakePublisherRegistry( registry, keyFile, trusted ) )
        return false;
    GUPPACK::CGupPackTrustPolicy policy;
    policy.SetRequiredProfile( 1 );
    UInt8 publicKey[ 32 ];
    if ( !PATCHER::CGupPackContentUpdateSettings::ParseKey( key.publicHex, publicKey ) )
        return false;
    policy.AddTrustAnchor( publicKey, 1 );

    const CORE::CString packFile = CORE::CombinePath( world.GetRoot(), "pack.build" );
    CORE::CDynamicBuffer pack;
    PATCHER::CReleasePublishResult r1, r2;
    SToolRun run;
    if ( !BuildPack( key, 1, packFile, pack ) || !world.PublishWithPack( PackProduct, 1, pack, &registry, PublishPolicy(), r1 ) ||
         !world.WriteConfig( PackSpec( key.publicHex ) ) || 0 != world.Run( "update", PackTarget, run ) || !world.HasInstalledRelease( PackTarget, PackProduct, 1 ) )
        return false;
    if ( !BuildPack( key, 2, packFile, pack ) || !world.PublishWithPack( PackProduct, 2, pack, &registry, PublishPolicy(), r2 ) ||
         1 != r2.manifest.components[ 0 ].packs[ 0 ].deltas.size() )
        return false;

    const CORE::CString installedPack = world.GetInstalledFile( PackTarget, "data/game.guppack" );
    const CORE::CString deltaPath = BlobDiskPath( world, r2.manifest.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.blob );
    const CORE::CString auxStage = CORE::CombinePath( world.GetInstallDir( PackTarget ), ".patch/stage/" + CORE::ToString( PATCHER::CPackDeltaStage::GetAuxiliarySequence( 2 ) ) );
    const CORE::CString outputPack = inPlace ? CORE::CString::Empty : CORE::CombinePath( auxStage, "work/step0.pack" );
    if ( !inPlace )
        CORE::CreateDirs( CORE::CombinePath( auxStage, "work" ) );

    CStopAtStep observer( step );
    GUPPACK::CGupPackUpdateSettings settings;
    settings.SetPolicy( policy );
    settings.SetObserver( &observer );
    CORE::CString error;
    GUPPACK::TGupPackDeltaReaderPtr delta = GUPPACK::CGupPackDeltaApplier::LoadDelta( deltaPath, settings, error );
    if ( delta.IsNULL() )
        return false;
    GUPPACK::CGupPackUpdateOutcome outcome;
    cut = !GUPPACK::CGupPackDeltaApplier::ApplyToPack( delta, installedPack, outputPack, settings, outcome );
    const CORE::CString v1 = r1.manifest.FindFile( "data/game.guppack" )->sha256;
    const CORE::CString v2 = r2.manifest.FindFile( "data/game.guppack" )->sha256;
    if ( cut && !inPlace && Sha256OfFile( installedPack ) != v1 )
        return false;                                                               // the engine's work area never touches the installed pack

    // the tool runs: it recovers what is cut and brings the install to the release
    if ( 0 != world.Run( "update", PackTarget, run ) || !world.HasInstalledRelease( PackTarget, PackProduct, 2 ) )
        return false;
    if ( Sha256OfFile( installedPack ) != v2 || CORE::DirExists( auxStage ) || HasFileMatching( world.GetInstallDir( PackTarget ), ".guppackjournal" ) ||
         HasFileMatching( world.GetInstallDir( PackTarget ), ".guppackstage" ) )
        return false;
    return RunOk( world, "verify", run );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackDeltaDeliveryTests( void )
{
    CPackKey key;
    CPackKey otherKey;

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: the packs of v1 to v4 are published with their deltas, the tool installs v1, reaches v3 by the chain of deltas and v4 by the base when a delta blob is damaged" )
    try
    {
        ASSERT_TRUE( key.ready );
        CServiceWorld world( "PackDeltas" );
        ASSERT_TRUE( world.IsReady() );
        const CORE::CString keyFile = CORE::CombinePath( world.GetRoot(), "pack.key" );
        ASSERT_TRUE( key.WriteFile( keyFile ) );
        CORE::CString::StringVector trusted;
        trusted.push_back( key.publicHex );
        PATCHER::CContentUpdateRegistry registry;
        ASSERT_TRUE( MakePublisherRegistry( registry, keyFile, trusted ) );
        const CORE::CString packFile = CORE::CombinePath( world.GetRoot(), "pack.build" );

        PATCHER::CReleasePublishResult r1, r2, r3, r4;
        CORE::CDynamicBuffer pack;
        SToolRun run;

        ASSERT_TRUE( BuildPack( key, 1, packFile, pack ) );
        ASSERT_TRUE( world.PublishWithPack( PackProduct, 1, pack, &registry, PublishPolicy(), r1 ) );
        ASSERT_TRUE( 0 == r1.packsWithDeltas );
        ASSERT_TRUE( world.WriteConfig( PackSpec( key.publicHex ) ) );
        ASSERT_TRUE( RunOk( world, "update", run ) );
        ASSERT_TRUE( world.HasInstalledRelease( PackTarget, PackProduct, 1 ) );
        ASSERT_TRUE( Sha256OfFile( world.GetInstalledFile( PackTarget, "data/game.guppack" ) ) == r1.manifest.FindFile( "data/game.guppack" )->sha256 );

        ASSERT_TRUE( BuildPack( key, 2, packFile, pack ) );
        ASSERT_TRUE( world.PublishWithPack( PackProduct, 2, pack, &registry, PublishPolicy(), r2 ) );
        ASSERT_TRUE( 1 == r2.packsWithDeltas && 1 == r2.packDeltasMade );
        ASSERT_TRUE( BuildPack( key, 3, packFile, pack ) );
        ASSERT_TRUE( world.PublishWithPack( PackProduct, 3, pack, &registry, PublishPolicy(), r3 ) );
        ASSERT_TRUE( 1 == r3.packsWithDeltas && 2 == r3.manifest.components[ 0 ].packs[ 0 ].deltas.size() );
        const PATCHER::CReleaseFileEntry* packEntry = r3.manifest.FindFile( "data/game.guppack" );
        ASSERT_TRUE( NULL != packEntry );
        // the deltas are a small share of the pack
        ASSERT_TRUE( r3.manifest.components[ 0 ].packs[ 0 ].GetTotalFetchBytes() * 4 < packEntry->storedSize );

        // v1 to v3: both deltas, made into the pack of the release
        ASSERT_TRUE( RunOk( world, "update", run ) );
        ASSERT_TRUE( run.Has( "1 made from deltas" ) && run.Has( "0 fetched whole" ) );
        ASSERT_TRUE( world.HasInstalledRelease( PackTarget, PackProduct, 3 ) );
        ASSERT_TRUE( Sha256OfFile( world.GetInstalledFile( PackTarget, "data/game.guppack" ) ) == packEntry->sha256 );
        CORE::CDynamicBuffer installed;
        ASSERT_TRUE( ReadBytes( world.GetInstalledFile( PackTarget, "data/game.guppack" ), installed ) && installed.GetDataSize() == packEntry->size );

        // the install verifies against the release it holds
        ASSERT_TRUE( RunOk( world, "verify", run ) );

        // v4, and its delta damaged in the repository: the tool falls back to the base, the install is v4 as published
        ASSERT_TRUE( BuildPack( key, 4, packFile, pack ) );
        ASSERT_TRUE( world.PublishWithPack( PackProduct, 4, pack, &registry, PublishPolicy(), r4 ) );
        const PATCHER::CReleasePack& pack4 = r4.manifest.components[ 0 ].packs[ 0 ];
        ASSERT_TRUE( pack4.deltas.size() >= 1 );
        const CORE::CString damagedBlob = BlobDiskPath( world, pack4.deltas.back().file.blob );
        CORE::CDynamicBuffer blobBytes;
        ASSERT_TRUE( ReadBytes( damagedBlob, blobBytes ) );
        static_cast< UInt8* >( blobBytes.GetBufferPtr() )[ blobBytes.GetDataSize() / 2 ] ^= 0x5A;
        {
            CORE::CFileAccess damaged( damagedBlob, "wb" );
            ASSERT_TRUE( damaged.Opened() && blobBytes.GetDataSize() == damaged.Write( blobBytes.GetConstBufferPtr(), 1, blobBytes.GetDataSize() ) );
        }
        ASSERT_TRUE( RunOk( world, "update", run ) );
        ASSERT_TRUE( run.Has( "0 made from deltas" ) && run.Has( "1 fetched whole" ) );
        ASSERT_TRUE( world.HasInstalledRelease( PackTarget, PackProduct, 4 ) );
        ASSERT_TRUE( Sha256OfFile( world.GetInstalledFile( PackTarget, "data/game.guppack" ) ) == r4.manifest.FindFile( "data/game.guppack" )->sha256 );
        ASSERT_TRUE( RunOk( world, "verify", run ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: a delta signed by a key that the settings do not trust, and a pack key that is not trusted at all, end in the base" )
    try
    {
        ASSERT_TRUE( key.ready && otherKey.ready );
        CServiceWorld world( "PackDeltasTrust" );
        ASSERT_TRUE( world.IsReady() );
        const CORE::CString otherKeyFile = CORE::CombinePath( world.GetRoot(), "other.key" );
        ASSERT_TRUE( otherKey.WriteFile( otherKeyFile ) );
        // the deltas are signed with the other key, the packs with the key of the release of the product
        CORE::CString::StringVector trusted;
        trusted.push_back( key.publicHex );
        trusted.push_back( otherKey.publicHex );
        PATCHER::CContentUpdateRegistry registry;
        ASSERT_TRUE( MakePublisherRegistry( registry, otherKeyFile, trusted ) );
        const CORE::CString packFile = CORE::CombinePath( world.GetRoot(), "pack.build" );
        CORE::CDynamicBuffer pack;
        PATCHER::CReleasePublishResult r1, r2;
        SToolRun run;

        ASSERT_TRUE( BuildPack( key, 1, packFile, pack ) );
        ASSERT_TRUE( world.PublishWithPack( PackProduct, 1, pack, &registry, PublishPolicy(), r1 ) );
        // the service trusts the key of the packs only
        ASSERT_TRUE( world.WriteConfig( PackSpec( key.publicHex ) ) );
        ASSERT_TRUE( RunOk( world, "update", run ) && world.HasInstalledRelease( PackTarget, PackProduct, 1 ) );
        ASSERT_TRUE( BuildPack( key, 2, packFile, pack ) );
        ASSERT_TRUE( world.PublishWithPack( PackProduct, 2, pack, &registry, PublishPolicy(), r2 ) );
        ASSERT_TRUE( 1 == r2.packsWithDeltas );
        ASSERT_TRUE( RunOk( world, "update", run ) );
        ASSERT_TRUE( run.Has( "0 made from deltas" ) && run.Has( "1 fetched whole" ) );
        ASSERT_TRUE( world.HasInstalledRelease( PackTarget, PackProduct, 2 ) );
        ASSERT_TRUE( Sha256OfFile( world.GetInstalledFile( PackTarget, "data/game.guppack" ) ) == r2.manifest.FindFile( "data/game.guppack" )->sha256 );

        // a service that trusts no pack key cannot tell the version of its pack: the base, with the update done
        CServiceWorld bare( "PackDeltasBare" );
        ASSERT_TRUE( bare.IsReady() );
        PATCHER::CContentUpdateRegistry bareRegistry;
        const CORE::CString keyFile = CORE::CombinePath( bare.GetRoot(), "pack.key" );
        ASSERT_TRUE( key.WriteFile( keyFile ) );
        CORE::CString::StringVector onlyKey;
        onlyKey.push_back( key.publicHex );
        ASSERT_TRUE( MakePublisherRegistry( bareRegistry, keyFile, onlyKey ) );
        PATCHER::CReleasePublishResult b1, b2;
        ASSERT_TRUE( BuildPack( key, 1, packFile, pack ) );
        ASSERT_TRUE( bare.PublishWithPack( PackProduct, 1, pack, &bareRegistry, PublishPolicy(), b1 ) );
        ASSERT_TRUE( bare.WriteConfig( PackSpec( CORE::CString::Empty ) ) );
        ASSERT_TRUE( RunOk( bare, "update", run ) && bare.HasInstalledRelease( PackTarget, PackProduct, 1 ) );
        ASSERT_TRUE( BuildPack( key, 2, packFile, pack ) );
        ASSERT_TRUE( bare.PublishWithPack( PackProduct, 2, pack, &bareRegistry, PublishPolicy(), b2 ) );
        ASSERT_TRUE( RunOk( bare, "update", run ) );
        ASSERT_TRUE( run.Has( "0 made from deltas" ) && bare.HasInstalledRelease( PackTarget, PackProduct, 2 ) );
        ASSERT_TRUE( Sha256OfFile( bare.GetInstalledFile( PackTarget, "data/game.guppack" ) ) == b2.manifest.FindFile( "data/game.guppack" )->sha256 );

        // pack keys that are not 64 hex digits are refused with the settings
        SConfigSpec broken = PackSpec( "not a key" );
        ASSERT_TRUE( bare.WriteConfig( broken ) );
        ASSERT_TRUE( 0 != bare.Run( "validate", CORE::CString::Empty, run ) || 0 != bare.Run( "update", PackTarget, run ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "GUPPatchingService: an update of the pack that was cut, in the work of the engine and in the installed pack, at every step of the journal, is recovered and the pack is the published one" )
    try
    {
        ASSERT_TRUE( key.ready );
        UInt32 workCuts = 0;
        UInt32 placeCuts = 0;
        for ( UInt32 step = 1; step <= 12; ++step )
        {
            bool cut = false;
            ASSERT_TRUE( RunCutScenario( key, false, step, cut ) );
            if ( cut )
                ++workCuts;
            cut = false;
            ASSERT_TRUE( RunCutScenario( key, true, step, cut ) );
            if ( cut )
                ++placeCuts;
        }
        // a pack in one file has about eight steps in its journal: every one of them was cut
        ASSERT_TRUE( workCuts >= 6 && placeCuts >= 6 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "GUPPatchingService: the packs published with the tool PatchSetGenerator and its pack options are installed by deltas, and the repository verifies deep" )
    try
    {
        ASSERT_TRUE( key.ready );
        const CORE::CString publisher = FindNamedTool( "PatchSetGenerator" );
        ASSERT_FALSE( publisher.IsNULLOrEmpty() );
        CServiceWorld world( "PackPublisher" );
        ASSERT_TRUE( world.IsReady() );

        // the release key signs the manifest, the pack key the packs and their deltas
        CORE::CString releaseSeed, releasePublic, error;
        ASSERT_TRUE( PATCHER::CReleaseSigningKey::GenerateKeyPair( releaseSeed, releasePublic ) );
        const CORE::CString releaseKeyFile = CORE::CombinePath( world.GetRoot(), "publisher release.key" );
        const CORE::CString packKeyFile = CORE::CombinePath( world.GetRoot(), "pack.key" );
        ASSERT_TRUE( PATCHER::CReleaseSigningKey::WritePrivateKeyFile( releaseKeyFile, releaseSeed, error ) );
        ASSERT_TRUE( key.WriteFile( packKeyFile ) );

        const CORE::CString source = CORE::CombinePath( world.GetRoot(), "publisher source" );
        const CORE::CString scratch = CORE::CombinePath( world.GetRoot(), "publisher scratch" );
        CORE::CreateDirs( CORE::CombinePath( source, "data" ) );
        CORE::CreateDirs( scratch );
        const CORE::CString packBuild = CORE::CombinePath( world.GetRoot(), "pack.build" );
        SToolRun run;
        for ( UInt32 version = 1; version <= 3; ++version )
        {
            CORE::CDynamicBuffer pack;
            ASSERT_TRUE( BuildPack( key, version, packBuild, pack ) );
            {
                CORE::CFileAccess out( CORE::CombinePath( source, "data/game.guppack" ), "wb" );
                ASSERT_TRUE( out.Opened() && pack.GetDataSize() == out.Write( pack.GetConstBufferPtr(), 1, pack.GetDataSize() ) );
            }
            ASSERT_TRUE( WriteTextFile( CORE::CombinePath( source, "readme.txt" ), "version " + CORE::ToString( version ) ) );
            CORE::CProcess::TStringVector arguments;
            arguments.push_back( "publish" );
            arguments.push_back( "--source" );  arguments.push_back( source );
            arguments.push_back( "--repository" );  arguments.push_back( world.GetRepositoryDir() );
            arguments.push_back( "--product" );  arguments.push_back( PackProduct );
            arguments.push_back( "--channel" );  arguments.push_back( "stable" );
            arguments.push_back( "--private-key" );  arguments.push_back( releaseKeyFile );
            arguments.push_back( "--pack-delta" );  arguments.push_back( "guppack" );
            arguments.push_back( "--pack-delta-scratch" );  arguments.push_back( scratch );
            arguments.push_back( "--pack-key" );  arguments.push_back( packKeyFile );
            ASSERT_TRUE( RunToolFile( publisher, arguments, run ) && 0 == run.exitCode );
            if ( 1 == version )
                ASSERT_TRUE( run.Has( "0 packs with deltas, 0 deltas made" ) );
            else
                ASSERT_TRUE( run.Has( "1 packs with deltas, 1 deltas made" ) );
        }

        // the repository: signatures, documents, every blob, the delta files too
        {
            CORE::CProcess::TStringVector arguments;
            arguments.push_back( "verify-repo" );
            arguments.push_back( "--repository" );  arguments.push_back( world.GetRepositoryDir() );
            arguments.push_back( "--public-key-hex" );  arguments.push_back( releasePublic );
            arguments.push_back( "--deep" );
            ASSERT_TRUE( RunToolFile( publisher, arguments, run ) && 0 == run.exitCode );
        }

        // a release with pack options that cannot work is a usage error, before anything is written
        {
            CORE::CProcess::TStringVector arguments;
            arguments.push_back( "publish" );
            arguments.push_back( "--source" );  arguments.push_back( source );
            arguments.push_back( "--repository" );  arguments.push_back( world.GetRepositoryDir() );
            arguments.push_back( "--product" );  arguments.push_back( PackProduct );
            arguments.push_back( "--channel" );  arguments.push_back( "stable" );
            arguments.push_back( "--private-key" );  arguments.push_back( releaseKeyFile );
            arguments.push_back( "--pack-delta" );  arguments.push_back( "guppack" );
            ASSERT_TRUE( RunToolFile( publisher, arguments, run ) && 2 == run.exitCode && run.Has( "scratch" ) );
        }

        // the tool installs what the publisher published: release 3 of the channel, the pack made from the deltas of the manifest
        SConfigSpec spec = PackSpec( key.publicHex );
        spec.trustedKey = releasePublic;
        ASSERT_TRUE( world.WriteConfig( spec ) );
        ASSERT_TRUE( RunOk( world, "update", run ) );
        ASSERT_TRUE( run.Has( "installed sequence 3" ) );
        // verify rehashes the install against the manifest it holds: the pack made from deltas is the pack of the release
        ASSERT_TRUE( RunOk( world, "verify", run ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUPPACK::CGupPackGlobal::Deinstance();
}
