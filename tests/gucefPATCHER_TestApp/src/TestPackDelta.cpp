/*
 *  gucefPATCHER_TestApp: Test application for the gucefPATCHER module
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

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CPULSEGENERATOR_H
#include "gucefCORE_CPulseGenerator.h"
#define GUCEF_CORE_CPULSEGENERATOR_H
#endif /* GUCEF_CORE_CPULSEGENERATOR_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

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

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CPACKDELTAPLANNER_H
#include "gucefPATCHER_CPackDeltaPlanner.h"
#define GUCEF_PATCHER_CPACKDELTAPLANNER_H
#endif /* GUCEF_PATCHER_CPACKDELTAPLANNER_H ? */

#include "TestPatcherUtils.h"
#include "TestPublisherFixture.h"
#include "TestScratchInstall.h"
#include "TestClientView.h"
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestPackDelta.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PATCHER;
using namespace PatcherTest;

namespace {

static const char* const FakeKind = "fakepack";
static const UInt32 PackSize = 300000;

/*-------------------------------------------------------------------------*/

bool
ReadAll( VFS::CVFS& vfs, const CORE::CString& path, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    return CVfsDocumentFile::LOAD_OK == CVfsDocumentFile::LoadBytes( vfs, path, bytes );
}

/*-------------------------------------------------------------------------*/

/** Stores the bytes as a file, whole or not at all, the directory above it made when it is not there */
bool
StoreBytes( VFS::CVFS& vfs, const CORE::CString& path, const CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    const CORE::CString parent = CORE::StripFilename( path );
    if ( !parent.IsNULLOrEmpty() && !vfs.DirExists( parent ) && !vfs.CreateDir( parent ) )
        return false;
    return CVfsDocumentFile::StoreBytesAtomically( vfs, path, bytes );
}

/*-------------------------------------------------------------------------*/

CORE::CString
HashBytes( const void* data, UInt32 size )
{GUCEF_TRACE;

    UInt8 digest[ CORE::CSha256::DigestSize ];
    CORE::CSha256::Hash( data, size, digest );
    return CORE::ConvertBytesToLowerHexString( digest, CORE::CSha256::DigestSize );
}

/*-------------------------------------------------------------------------*/

void
PutUInt32( CORE::CDynamicBuffer& buffer, UInt32 value )
{GUCEF_TRACE;

    UInt8 bytes[ 4 ] = { (UInt8) value, (UInt8) ( value >> 8 ), (UInt8) ( value >> 16 ), (UInt8) ( value >> 24 ) };
    buffer.Append( bytes, 4 );
}

/*-------------------------------------------------------------------------*/

UInt32
GetUInt32( const UInt8* bytes )
{GUCEF_TRACE;

    return (UInt32) bytes[ 0 ] | ( (UInt32) bytes[ 1 ] << 8 ) | ( (UInt32) bytes[ 2 ] << 16 ) | ( (UInt32) bytes[ 3 ] << 24 );
}

/*-------------------------------------------------------------------------*/

/**
 *  A strategy for a made up kind of pack that has no format: a pack is "FAKEPACK" and bytes, its version is the SHA-256 of
 *  all of it, and a delta is the two versions and the regions of equal length that differ. It counts what it is asked
 *  and can be told to fail, so the engine is tested without a pack library
 */
class CFakePackStrategy : public IContentUpdateStrategy
{
    public:

    CFakePackStrategy( void ) : m_kind( FakeKind ), applyCalls( 0 ), generateCalls( 0 ), identifyCalls( 0 ), recoverCalls( 0 ), maintainCalls( 0 ),
                                failApply( false ), leavePartialOutput( false ), wantMaintenance( false ), lastInstalledPath(), lastOutputPath() {}

    virtual const CORE::CString& GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_kind; }

    virtual bool Identify( VFS::CVFS& vfs, const CORE::CString& vfsPath, CORE::CString& version, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        ++identifyCalls;
        CORE::CDynamicBuffer bytes;
        if ( !ReadAll( vfs, vfsPath, bytes ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, "the file cannot be read" );
        if ( bytes.GetDataSize() < 8 || 0 != ::memcmp( bytes.GetConstBufferPtr(), "FAKEPACK", 8 ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_CONTENT, "not a fake pack" );
        version = HashBytes( bytes.GetConstBufferPtr(), bytes.GetDataSize() );
        outcome.Clear();
        outcome.success = true;
        outcome.fromVersion = version;
        return true;
    }

    virtual bool ApplyDelta( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, const CORE::CString& deltaVfsPath, const CORE::CString& outputVfsPath, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        ++applyCalls;
        lastInstalledPath = installedVfsPath;
        lastOutputPath = outputVfsPath;
        CORE::CDynamicBuffer installed, delta;
        if ( !ReadAll( vfs, installedVfsPath, installed ) || !ReadAll( vfs, deltaVfsPath, delta ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, "a file cannot be read" );
        const UInt8* d = static_cast< const UInt8* >( delta.GetConstBufferPtr() );
        if ( delta.GetDataSize() < 8 + 64 + 64 + 4 || 0 != ::memcmp( d, "FAKEDLT1", 8 ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_DELTA_REFUSED, "not a fake delta" );
        const CORE::CString from( reinterpret_cast< const char* >( d + 8 ), 64 );
        const CORE::CString to( reinterpret_cast< const char* >( d + 72 ), 64 );
        if ( HashBytes( installed.GetConstBufferPtr(), installed.GetDataSize() ) != from )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_BASE_MISMATCH, "the delta does not apply to this pack" );
        if ( failApply )
        {
            if ( leavePartialOutput )
            {
                CORE::CDynamicBuffer half = installed;
                half.SetDataSize( installed.GetDataSize() / 2 );
                StoreBytes( vfs, outputVfsPath, half );
            }
            return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, "the apply was told to fail" );
        }
        const UInt32 count = GetUInt32( d + 136 );
        UInt32 at = 140;
        UInt8* target = static_cast< UInt8* >( installed.GetBufferPtr() );
        for ( UInt32 i=0; i<count; ++i )
        {
            if ( at + 8 > delta.GetDataSize() )
                return outcome.Fail( CContentUpdateOutcome::FAILURE_DELTA_REFUSED, "a region is cut" );
            const UInt32 offset = GetUInt32( d + at );
            const UInt32 length = GetUInt32( d + at + 4 );
            at += 8;
            if ( at + length > delta.GetDataSize() || offset + length > installed.GetDataSize() )
                return outcome.Fail( CContentUpdateOutcome::FAILURE_DELTA_REFUSED, "a region is outside the pack" );
            ::memcpy( target + offset, d + at, length );
            at += length;
        }
        if ( HashBytes( installed.GetConstBufferPtr(), installed.GetDataSize() ) != to )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_RESULT_REFUSED, "the result is not the version of the delta" );
        if ( !StoreBytes( vfs, outputVfsPath, installed ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, "the output cannot be written" );
        outcome.Clear();
        outcome.success = true;
        outcome.fromVersion = from;
        outcome.toVersion = to;
        outcome.resultBytes = installed.GetDataSize();
        return true;
    }

    virtual bool Recover( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        ++recoverCalls;
        outcome.Clear();
        outcome.success = true;
        return true;
    }

    virtual bool GenerateDelta( VFS::CVFS& vfs, const CORE::CString& baseVfsPath, const CORE::CString& newVfsPath, const CORE::CString& deltaVfsPath, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        ++generateCalls;
        CORE::CDynamicBuffer base, made;
        if ( !ReadAll( vfs, baseVfsPath, base ) || !ReadAll( vfs, newVfsPath, made ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, "a file cannot be read" );
        if ( base.GetDataSize() != made.GetDataSize() )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_NOT_CONTENT, "the fake packs have one size" );
        const UInt8* a = static_cast< const UInt8* >( base.GetConstBufferPtr() );
        const UInt8* b = static_cast< const UInt8* >( made.GetConstBufferPtr() );
        const CORE::CString from = HashBytes( a, base.GetDataSize() );
        const CORE::CString to = HashBytes( b, made.GetDataSize() );
        CORE::CDynamicBuffer regions;
        UInt32 count = 0;
        UInt32 i = 0;
        while ( i < made.GetDataSize() )
        {
            if ( a[ i ] == b[ i ] )
            {
                ++i;
                continue;
            }
            UInt32 end = i;
            while ( end < made.GetDataSize() && a[ end ] != b[ end ] )
                ++end;
            PutUInt32( regions, i );
            PutUInt32( regions, end - i );
            regions.Append( b + i, end - i );
            ++count;
            i = end;
        }
        CORE::CDynamicBuffer delta;
        delta.Append( "FAKEDLT1", 8 );
        delta.Append( from.C_String(), 64 );
        delta.Append( to.C_String(), 64 );
        PutUInt32( delta, count );
        delta.Append( regions.GetConstBufferPtr(), regions.GetDataSize() );
        if ( !StoreBytes( vfs, deltaVfsPath, delta ) )
            return outcome.Fail( CContentUpdateOutcome::FAILURE_IO, "the delta cannot be written" );
        outcome.Clear();
        outcome.success = true;
        outcome.fromVersion = from;
        outcome.toVersion = to;
        outcome.deltaBytes = delta.GetDataSize();
        return true;
    }

    virtual bool EvaluateMaintenance( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, bool& wanted, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        wanted = wantMaintenance;
        outcome.Clear();
        outcome.success = true;
        return true;
    }

    virtual bool Maintain( VFS::CVFS& vfs, const CORE::CString& installedVfsPath, CContentUpdateOutcome& outcome ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;
        ++maintainCalls;
        outcome.Clear();
        outcome.success = true;
        return true;
    }

    CORE::CString m_kind;
    UInt32 applyCalls;
    UInt32 generateCalls;
    UInt32 identifyCalls;
    UInt32 recoverCalls;
    UInt32 maintainCalls;
    bool failApply;
    bool leavePartialOutput;
    bool wantMaintenance;
    CORE::CString lastInstalledPath;
    CORE::CString lastOutputPath;
};

/*-------------------------------------------------------------------------*/

/** The bytes of version 'version' of the fake pack: version 1 from the seed, each next one changes some regions */
void
MakePack( UInt32 version, CORE::CDynamicBuffer& pack )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( PackSize, true );
    CTestRandom random( 7 );
    bytes.Append( "FAKEPACK", 8 );
    while ( bytes.GetDataSize() < PackSize )
    {
        const UInt32 value = random.Next();
        const UInt32 left = PackSize - bytes.GetDataSize();
        bytes.Append( &value, left < 4 ? left : 4 );
    }
    UInt8* data = static_cast< UInt8* >( bytes.GetBufferPtr() );
    for ( UInt32 v = 2; v <= version; ++v )
    {
        // version v changes two regions of the pack, at places that differ per version
        for ( UInt32 r = 0; r < 2; ++r )
        {
            const UInt32 offset = 100 + ( v * 7919 + r * 40009 ) % ( PackSize - 1000 );
            for ( UInt32 i = 0; i < 150; ++i )
                data[ offset + i ] = (UInt8) ( data[ offset + i ] + v * 31 + i );
        }
    }
    pack = bytes;
}

/*-------------------------------------------------------------------------*/

CORE::CString
Digest( UInt32 number )
{GUCEF_TRACE;

    static const char digits[] = "0123456789abcdef";
    CORE::CString text;
    for ( UInt32 i = 0; i < 64; ++i )
    {
        const UInt32 nibble = i >= 56 ? ( number >> ( ( 63 - i ) * 4 ) ) & 15 : 0;
        text += CORE::CString( digits + nibble, 1 );
    }
    return text;
}

/*-------------------------------------------------------------------------*/

/** A link from version number 'from' to 'to' with a blob of its own whose stored size is 'bytes' */
CReleasePackDelta
MakeLink( UInt32 from, UInt32 to, UInt64 bytes, UInt32 blobNumber )
{GUCEF_TRACE;

    CReleasePackDelta link;
    link.fromVersion = Digest( from );
    link.toVersion = Digest( to );
    link.file.sha256 = Digest( 1000 + blobNumber );
    link.file.blob = link.file.sha256;
    link.file.merkleRoot = Digest( 2000 + blobNumber );
    link.file.size = bytes;
    link.file.storedSize = bytes;
    link.file.encoding = CReleaseFileEntry::EncodingIdentity;
    link.file.path = CReleasePackDelta::MakeViewPath( link.file.blob );
    return link;
}

/*-------------------------------------------------------------------------*/

CReleaseFileEntry
MakeFileEntry( const CORE::CString& path, UInt32 blobNumber, UInt64 size )
{GUCEF_TRACE;

    CReleaseFileEntry entry;
    entry.path = path;
    entry.size = size;
    entry.sha256 = Digest( 3000 + blobNumber );
    entry.blob = entry.sha256;
    entry.merkleRoot = Digest( 4000 + blobNumber );
    entry.storedSize = size;
    entry.encoding = CReleaseFileEntry::EncodingIdentity;
    return entry;
}

/*-------------------------------------------------------------------------*/

/** A manifest of one component with a pack "data/game.pack" at version 3 and the links 1 to 2 and 2 to 3 */
CReleaseManifest
MakeManifestWithPack( void )
{GUCEF_TRACE;

    CReleaseManifest manifest;
    manifest.product = "game.one";
    manifest.channel = "live";
    manifest.sequence = 3;
    manifest.version = "1.0.3";
    manifest.createdUtc = 1764000000000ULL;
    CReleaseComponent component;
    component.name = "main";
    component.files.push_back( MakeFileEntry( "data/game.pack", 1, 5000000 ) );
    component.files.push_back( MakeFileEntry( "readme.txt", 2, 100 ) );
    CReleasePack pack;
    pack.target = "data/game.pack";
    pack.kind = CReleasePack::KindGupPack;
    pack.version = Digest( 3 );
    pack.deltas.push_back( MakeLink( 1, 2, 100000, 1 ) );
    pack.deltas.push_back( MakeLink( 2, 3, 120000, 2 ) );
    component.packs.push_back( pack );
    manifest.components.push_back( component );
    return manifest;
}

/*-------------------------------------------------------------------------*/

bool
IsInvalidWith( const CReleaseManifest& manifest, CReleaseValidationReport::TIssueCode code )
{GUCEF_TRACE;

    CReleaseValidationReport report;
    manifest.Validate( report );
    return !report.IsValid() && report.HasError( code );
}

/*-------------------------------------------------------------------------*/

CPackDeltaPlanner::CInput
MakeInput( const CReleasePack& pack, UInt64 baseBytes, const CORE::CString& installed )
{GUCEF_TRACE;

    CPackDeltaPlanner::CInput input;
    input.pack = &pack;
    input.baseStoredBytes = baseBytes;
    input.installedVersion = installed;
    input.strategyAvailable = true;
    input.settings.enabled = true;
    input.settings.minimumBaseBytes = 0;
    return input;
}

/*-------------------------------------------------------------------------*/

/** A pack at version 4 with the links 1 to 2, 2 to 3, 3 to 4 of 100, 200 and 300 bytes */
CReleasePack
MakeChainPack( void )
{GUCEF_TRACE;

    CReleasePack pack;
    pack.target = "data/game.pack";
    pack.version = Digest( 4 );
    pack.deltas.push_back( MakeLink( 1, 2, 100, 1 ) );
    pack.deltas.push_back( MakeLink( 2, 3, 200, 2 ) );
    pack.deltas.push_back( MakeLink( 3, 4, 300, 3 ) );
    return pack;
}

/*-------------------------------------------------------------------------*/

/** The tree of the files of a release as the install should show them */
bool
InstallHolds( const CScratchInstall& install, const CORE::CString& path, const CORE::CDynamicBuffer& expected )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes;
    if ( !ReadAll( VFS::CVfsGlobal::Instance()->GetVfs(), install.VfsPath( path ), bytes ) )
        return false;
    return bytes.GetDataSize() == expected.GetDataSize() && 0 == ::memcmp( bytes.GetConstBufferPtr(), expected.GetConstBufferPtr(), expected.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

/** What the tests of the flows share: the fixture, the scratch mount for the work of the publisher, the strategy and its registry */
class CPackRig
{
    public:

    explicit CPackRig( const char* name )
        : fixture( ( CORE::CString( name ) + "_fx" ).C_String() )
        , scratch( CORE::CString( name ) + "_scratch" )
        , strategy( GUCEF_NEW CFakePackStrategy() )
        , registry()
    {GUCEF_TRACE;
        registry.Register( TContentUpdateStrategyPtr( strategy ) );
    }

    bool IsReady( void ) const { return fixture.IsReady() && scratch.IsMounted(); }

    /** Publishes version 'version' of the pack with a readme that changes per version */
    bool PublishVersion( UInt32 version, CReleasePublishResult& result, UInt32 window = 4, UInt32 maxPercent = 50 )
    {GUCEF_TRACE;
        CORE::CDynamicBuffer pack;
        MakePack( version, pack );
        return PublishPack( version, pack, result, window, maxPercent );
    }

    /** Publishes the bytes as the pack of the release of the sequence */
    bool PublishPack( UInt32 version, const CORE::CDynamicBuffer& pack, CReleasePublishResult& result, UInt32 window = 4, UInt32 maxPercent = 50 )
    {GUCEF_TRACE;
        if ( !fixture.WriteSourceBytes( "data/game.fakepack", pack.GetConstBufferPtr(), pack.GetDataSize() ) ||
             !fixture.WriteSourceFile( "readme.txt", "readme of version " + CORE::ToString( version ) ) )
            return false;
        CReleasePublisherSettings settings = fixture.MakeSettings( "game.one", "live", version );
        settings.packDelta.enabled = true;
        settings.packDelta.kind = FakeKind;
        settings.packDelta.extensions.clear();
        settings.packDelta.extensions.insert( "fakepack" );
        settings.packDelta.window = window;
        settings.packDelta.maxLinkPercentOfPack = maxPercent;
        settings.packDelta.scratchPath = scratch.GetRoot();
        return fixture.Publish( settings, result, &registry );
    }

    CPackDeltaSettings EngineSettings( void ) const
    {GUCEF_TRACE;
        CPackDeltaSettings settings;
        settings.enabled = true;
        settings.minimumBaseBytes = 0;
        return settings;
    }

    CPublisherFixture fixture;
    CScratchInstall scratch;
    CFakePackStrategy* strategy;
    CContentUpdateRegistry registry;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformPackDeltaTests( void )
{GUCEF_TRACE;
    GUCEF_TESTFW_SUITE_SCOPE( "PackDelta" );

    if ( !IsSignatureCodecAvailable() || !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PackDelta tests: the ed25519 or the json codec is not there, the tests are not run" );
        return;
    }

    // ------------------------------------------------------------------------------------------------
    // the data model
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "a pack and its links survive the manifest document, and a reader without the list reads the same files" )
    try
    {
        const CReleaseManifest manifest = MakeManifestWithPack();
        ASSERT_TRUE( manifest.IsValid() );
        CORE::CDynamicBuffer bytes;
        ASSERT_TRUE( CReleaseRepository::DocumentToBytes( manifest, "json", bytes ) );
        CReleaseManifest read;
        ASSERT_TRUE( CReleaseRepository::DocumentFromBytes( bytes, "json", read ) && read.IsValid() );
        ASSERT_TRUE( 1 == read.components.size() && 1 == read.components[ 0 ].packs.size() );
        ASSERT_TRUE( read.components[ 0 ].packs[ 0 ] == manifest.components[ 0 ].packs[ 0 ] );
        ASSERT_TRUE( 2 == read.components[ 0 ].packs[ 0 ].deltas.size() && read.components[ 0 ].packs[ 0 ].version == Digest( 3 ) );
        ASSERT_FALSE( read.components[ 0 ].packs[ 0 ].required );
        ASSERT_TRUE( NULL != read.components[ 0 ].FindPack( "data/game.pack" ) && NULL == read.components[ 0 ].FindPack( "readme.txt" ) );

        // a manifest of a publisher that has no packs has no list and is read as before
        CReleaseManifest plain = manifest;
        plain.components[ 0 ].packs.clear();
        CORE::CDynamicBuffer plainBytes;
        ASSERT_TRUE( CReleaseRepository::DocumentToBytes( plain, "json", plainBytes ) );
        CReleaseManifest plainRead;
        ASSERT_TRUE( CReleaseRepository::DocumentFromBytes( plainBytes, "json", plainRead ) && plainRead.components[ 0 ].packs.empty() );
        ASSERT_TRUE( plainRead.components[ 0 ].files == read.components[ 0 ].files );
        ASSERT_TRUE( bytes.GetDataSize() > plainBytes.GetDataSize() );

        // the delta files are blobs of the release, after the files
        TReleaseFileEntryVector entries;
        manifest.CollectBlobEntries( entries );
        ASSERT_TRUE( 4 == entries.size() && entries[ 2 ].path == CReleasePackDelta::MakeViewPath( Digest( 1001 ) ) );
        ASSERT_TRUE( manifest.GetTotalSize() == 5000100 && manifest.GetFileCount() == 2 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a manifest with a pack that breaks a rule is refused with the rule" )
    try
    {
        CReleaseManifest m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].target = "data/other.pack";
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK ) );

        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].version = "not a digest";
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK ) );

        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].kind = "bad kind!";
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK ) );

        m = MakeManifestWithPack();
        m.components[ 0 ].packs.push_back( m.components[ 0 ].packs[ 0 ] );
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK ) );

        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].deltas[ 0 ].toVersion = m.components[ 0 ].packs[ 0 ].deltas[ 0 ].fromVersion;
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK_DELTA ) );

        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].deltas[ 1 ].file.path = "data/not-the-view-path";
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK_DELTA ) );

        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].deltas.push_back( m.components[ 0 ].packs[ 0 ].deltas[ 0 ] );
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK_DELTA ) );

        // no link leads to the version
        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].deltas.pop_back();
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK_DELTA ) );

        // a link that is a blob of another size than the same blob elsewhere in the release
        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.blob = m.components[ 0 ].files[ 1 ].blob;
        m.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.sha256 = m.components[ 0 ].files[ 1 ].blob;
        m.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.path = CReleasePackDelta::MakeViewPath( m.components[ 0 ].files[ 1 ].blob );
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BLOB_INCONSISTENT ) );

        // too many links
        m = MakeManifestWithPack();
        for ( UInt32 i = 0; i < CReleasePack::MaxDeltas; ++i )
            m.components[ 0 ].packs[ 0 ].deltas.push_back( MakeLink( 100 + i, 101 + i, 10, 100 + i ) );
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_BAD_PACK_DELTA ) );

        // a pack of a kind that this reader does not know is fine, unless the release requires it
        m = MakeManifestWithPack();
        m.components[ 0 ].packs[ 0 ].kind = "futurepack";
        ASSERT_TRUE( m.IsValid() );
        m.components[ 0 ].packs[ 0 ].required = true;
        ASSERT_TRUE( IsInvalidWith( m, CReleaseValidationReport::ISSUE_UNSUPPORTED_REQUIRED_KIND ) );
        m.components[ 0 ].packs[ 0 ].kind = CReleasePack::KindGupPack;
        ASSERT_TRUE( m.IsValid() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the settings and the registry
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "the pack delta settings of the engine and of the publisher keep their values through the configuration, and refuse what cannot be decided by" )
    try
    {
        CPackDeltaSettings settings;
        ASSERT_FALSE( settings.enabled );
        ASSERT_TRUE( 8 == settings.maxChainLength && 90 == settings.maxChainPercentOfBase && settings.recoverAtStart && !settings.maintainAfterUpdate );
        settings.enabled = true;
        settings.maxChainLength = 3;
        settings.maxChainPercentOfBase = 40;
        settings.minimumBaseBytes = 12345;
        settings.maintainAfterUpdate = true;
        CORE::CDataNode node( "packDelta" );
        ASSERT_TRUE( settings.SaveConfig( node ) );
        CPackDeltaSettings read;
        ASSERT_TRUE( read.LoadConfig( node ) && read == settings );
        CORE::CString problem;
        ASSERT_TRUE( settings.IsValid( problem ) );
        settings.maxChainLength = 0;
        ASSERT_FALSE( settings.IsValid( problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );
        settings.maxChainLength = 8;
        settings.maxChainPercentOfBase = 101;
        ASSERT_FALSE( settings.IsValid( problem ) );

        // inside the settings of the engine
        CProductUpdaterSettings engine;
        engine.packDelta.enabled = true;
        engine.packDelta.maxChainLength = 5;
        CORE::CDataNode engineNode( "engine" );
        ASSERT_TRUE( engine.SaveConfig( engineNode ) );
        CProductUpdaterSettings engineRead;
        ASSERT_TRUE( engineRead.LoadConfig( engineNode ) && engineRead.packDelta == engine.packDelta );

        // the publisher
        CPackDeltaPublishSettings publish;
        ASSERT_FALSE( publish.enabled );
        ASSERT_TRUE( publish.IsValid( problem ) );
        ASSERT_TRUE( publish.IsPackFile( "data/game.guppack" ) && publish.IsPackFile( "a/B.GUPPACK" ) && !publish.IsPackFile( "a/guppack" ) && !publish.IsPackFile( "a/b.txt" ) );
        publish.enabled = true;
        ASSERT_FALSE( publish.IsValid( problem ) );             // no scratch directory
        publish.scratchPath = "scratch";
        ASSERT_TRUE( publish.IsValid( problem ) );
        publish.window = 0;
        ASSERT_FALSE( publish.IsValid( problem ) );
        publish.window = 3;
        publish.maxLinkPercentOfPack = 0;
        ASSERT_FALSE( publish.IsValid( problem ) );
        publish.maxLinkPercentOfPack = 30;
        CORE::CDataNode publishNode( "packDelta" );
        ASSERT_TRUE( publish.SaveConfig( publishNode ) );
        CPackDeltaPublishSettings publishRead;
        ASSERT_TRUE( publishRead.LoadConfig( publishNode ) && 3 == publishRead.window && 30 == publishRead.maxLinkPercentOfPack && "scratch" == publishRead.scratchPath );

        CReleasePublisherSettings all;
        all.packDelta = publish;
        CORE::CDataNode allNode( "publisher" );
        ASSERT_TRUE( all.Serialize( allNode, CORE::CDataNodeSerializableSettings() ) );
        CReleasePublisherSettings allRead;
        ASSERT_TRUE( allRead.Deserialize( allNode, CORE::CDataNodeSerializableSettings() ) && allRead.packDelta.enabled && 3 == allRead.packDelta.window );
        CORE::CString denyProblem;
        ASSERT_TRUE( allRead.zlibDenyExtensions.find( "guppack" ) != allRead.zlibDenyExtensions.end() && allRead.zlibDenyExtensions.find( "guppackdelta" ) != allRead.zlibDenyExtensions.end() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the registry keeps the strategies by kind in the order they came, and refuses a kind twice" )
    try
    {
        CContentUpdateRegistry registry;
        ASSERT_TRUE( 0 == registry.GetCount() );
        TContentUpdateStrategyPtr first( GUCEF_NEW CFakePackStrategy() );
        ASSERT_TRUE( registry.Register( first ) && registry.IsRegistered( FakeKind ) );
        ASSERT_FALSE( registry.Register( TContentUpdateStrategyPtr( GUCEF_NEW CFakePackStrategy() ) ) );
        ASSERT_FALSE( registry.Register( TContentUpdateStrategyPtr() ) );
        CFakePackStrategy* other = GUCEF_NEW CFakePackStrategy();
        other->m_kind = "another";
        ASSERT_TRUE( registry.Register( TContentUpdateStrategyPtr( other ) ) );
        CORE::CString::StringVector kinds;
        registry.GetKinds( kinds );
        ASSERT_TRUE( 2 == kinds.size() && kinds[ 0 ] == FakeKind && kinds[ 1 ] == "another" );
        TContentUpdateStrategyPtr found;
        ASSERT_TRUE( registry.TryGet( "another", found ) && found.GetPointer() == other );
        ASSERT_FALSE( registry.TryGet( "none", found ) );
        // a strategy that is unregistered while a caller holds it stays alive for the caller
        ASSERT_TRUE( registry.Unregister( "another" ) && !registry.Unregister( "another" ) && 1 == registry.GetCount() );
        ASSERT_TRUE( found->GetKind() == "another" );
        registry.Clear();
        ASSERT_TRUE( 0 == registry.GetCount() );

        // what the interface answers by default: it does nothing and says so
        class CBare : public IContentUpdateStrategy
        {
            public:
            CBare( void ) : m_kind( "bare" ) {}
            virtual const CORE::CString& GetKind( void ) const GUCEF_VIRTUAL_OVERRIDE { return m_kind; }
            CORE::CString m_kind;
        } bare;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CContentUpdateOutcome outcome;
        CORE::CString version;
        ASSERT_FALSE( bare.Identify( vfs, "a", version, outcome ) );
        ASSERT_TRUE( CContentUpdateOutcome::FAILURE_UNSUPPORTED == outcome.failure );
        ASSERT_FALSE( bare.ApplyDelta( vfs, "a", "b", "c", outcome ) );
        ASSERT_FALSE( bare.GenerateDelta( vfs, "a", "b", "c", outcome ) );
        ASSERT_FALSE( bare.Maintain( vfs, "a", outcome ) );
        bool wanted = true;
        ASSERT_TRUE( bare.Recover( vfs, "a", outcome ) && bare.EvaluateMaintenance( vfs, "a", wanted, outcome ) && !wanted );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the decision, a pure function
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "the planner takes the chain, or the base with the reason, by the policy" )
    try
    {
        const CReleasePack pack = MakeChainPack();
        CPackDeltaPlanner::CDecision decision;

        // one link, two links, three links from the version that is installed; 600 bytes of chain against a base of 1000
        CPackDeltaPlanner::CInput input = MakeInput( pack, 1000, Digest( 3 ) );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == decision.action && CPackDeltaPlanner::REASON_CHAIN_CHEAPER == decision.reason );
        ASSERT_TRUE( 1 == decision.chain.size() && 300 == decision.chainBytes && 1000 == decision.baseBytes && 700 == decision.GetSavedBytes() );
        ASSERT_TRUE( decision.chain[ 0 ].fromVersion == Digest( 3 ) && decision.chain[ 0 ].toVersion == Digest( 4 ) );

        input = MakeInput( pack, 1000, Digest( 1 ) );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == decision.action && 3 == decision.chain.size() && 600 == decision.chainBytes );
        ASSERT_TRUE( decision.chain[ 0 ].toVersion == Digest( 2 ) && decision.chain[ 1 ].toVersion == Digest( 3 ) && decision.chain[ 2 ].toVersion == Digest( 4 ) );

        // the version of the release is installed
        input = MakeInput( pack, 1000, Digest( 4 ) );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_ALREADY_CURRENT == decision.action && CPackDeltaPlanner::REASON_ALREADY_CURRENT == decision.reason && decision.chain.empty() );

        // policy off, no strategy, nothing installed, a version nobody knows
        input = MakeInput( pack, 1000, Digest( 1 ) );
        input.settings.enabled = false;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_FETCH_BASE == decision.action && CPackDeltaPlanner::REASON_DISABLED == decision.reason );
        input = MakeInput( pack, 1000, Digest( 1 ) );
        input.strategyAvailable = false;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::REASON_NO_STRATEGY == decision.reason );
        input = MakeInput( pack, 1000, CORE::CString::Empty );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::REASON_NO_INSTALLED_VERSION == decision.reason );
        input = MakeInput( pack, 1000, Digest( 77 ) );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_FETCH_BASE == decision.action && CPackDeltaPlanner::REASON_NO_ROUTE == decision.reason );
        input.pack = NULL;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::REASON_NO_ROUTE == decision.reason );

        // a base below the minimum is fetched
        input = MakeInput( pack, 1000, Digest( 1 ) );
        input.settings.minimumBaseBytes = 1001;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::REASON_BASE_TOO_SMALL == decision.reason );
        input.settings.minimumBaseBytes = 1000;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == decision.action );

        // the length of the chain
        input = MakeInput( pack, 1000, Digest( 1 ) );
        input.settings.maxChainLength = 2;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_FETCH_BASE == decision.action && CPackDeltaPlanner::REASON_CHAIN_TOO_LONG == decision.reason && 600 == decision.chainBytes );
        input.settings.maxChainLength = 3;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == decision.action );

        // the share of the base: at the line the chain is taken, one byte over it is not
        input = MakeInput( pack, 1000, Digest( 1 ) );
        input.settings.maxChainPercentOfBase = 60;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == decision.action );
        input.baseStoredBytes = 999;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_FETCH_BASE == decision.action && CPackDeltaPlanner::REASON_CHAIN_NOT_CHEAPER == decision.reason && 600 == decision.chainBytes );
        input.baseStoredBytes = 500;
        input.settings.maxChainPercentOfBase = 100;
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::REASON_CHAIN_NOT_CHEAPER == decision.reason );

        // a blob that failed is not routed over; with the other route left, that one is taken
        input = MakeInput( pack, 1000, Digest( 1 ) );
        input.excludedBlobs.insert( pack.deltas[ 1 ].file.blob );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_FETCH_BASE == decision.action && CPackDeltaPlanner::REASON_ROUTE_EXCLUDED == decision.reason );
        input = MakeInput( pack, 1000, Digest( 3 ) );
        input.excludedBlobs.insert( pack.deltas[ 0 ].file.blob );
        CPackDeltaPlanner::Plan( input, decision );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == decision.action );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "the planner picks the cheapest route, the same one in any order of the links, and never a route that cycles" )
    try
    {
        // 1 to 2 to 3 to 4 of 100 each (300), a direct link 1 to 4 of 250, a longer way with a smaller sum 1 to 5 to 4 of 40 and 50
        CReleasePack pack;
        pack.target = "x";
        pack.version = Digest( 4 );
        pack.deltas.push_back( MakeLink( 1, 2, 100, 1 ) );
        pack.deltas.push_back( MakeLink( 2, 3, 100, 2 ) );
        pack.deltas.push_back( MakeLink( 3, 4, 100, 3 ) );
        pack.deltas.push_back( MakeLink( 1, 4, 250, 4 ) );
        pack.deltas.push_back( MakeLink( 1, 5, 40, 5 ) );
        pack.deltas.push_back( MakeLink( 5, 4, 50, 6 ) );
        pack.deltas.push_back( MakeLink( 4, 1, 1, 7 ) );        // a cycle back
        CPackDeltaPlanner::CDecision first;
        CPackDeltaPlanner::CInput input = MakeInput( pack, 10000, Digest( 1 ) );
        CPackDeltaPlanner::Plan( input, first );
        ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == first.action && 2 == first.chain.size() && 90 == first.chainBytes );
        ASSERT_TRUE( first.chain[ 0 ].toVersion == Digest( 5 ) && first.chain[ 1 ].toVersion == Digest( 4 ) );

        // with the limit of one link the direct one is what is left
        input.settings.maxChainLength = 1;
        CPackDeltaPlanner::CDecision limited;
        CPackDeltaPlanner::Plan( input, limited );
        ASSERT_TRUE( 1 == limited.chain.size() && 250 == limited.chainBytes );

        // every order of the links gives the same decision
        CTestRandom random( 99 );
        for ( UInt32 round = 0; round < 40; ++round )
        {
            CReleasePack shuffled = pack;
            for ( size_t i = shuffled.deltas.size() - 1; i > 0; --i )
            {
                const size_t j = random.Below( (UInt32) i + 1 );
                CReleasePackDelta swap = shuffled.deltas[ i ];
                shuffled.deltas[ i ] = shuffled.deltas[ j ];
                shuffled.deltas[ j ] = swap;
            }
            CPackDeltaPlanner::CDecision again;
            CPackDeltaPlanner::CInput shuffledInput = MakeInput( shuffled, 10000, Digest( 1 ) );
            CPackDeltaPlanner::Plan( shuffledInput, again );
            ASSERT_TRUE( again == first );
        }

        // two routes of the same bytes and links: the blob digests decide
        CReleasePack tie;
        tie.target = "x";
        tie.version = Digest( 3 );
        tie.deltas.push_back( MakeLink( 1, 2, 100, 20 ) );
        tie.deltas.push_back( MakeLink( 2, 3, 100, 21 ) );
        tie.deltas.push_back( MakeLink( 1, 4, 100, 10 ) );
        tie.deltas.push_back( MakeLink( 4, 3, 100, 11 ) );
        CPackDeltaPlanner::CDecision tieDecision;
        CPackDeltaPlanner::CInput tieInput = MakeInput( tie, 10000, Digest( 1 ) );
        CPackDeltaPlanner::Plan( tieInput, tieDecision );
        ASSERT_TRUE( 2 == tieDecision.chain.size() && tieDecision.chain[ 0 ].toVersion == Digest( 4 ) );
        const CReleasePackDelta swapA = tie.deltas[ 0 ];
        const CReleasePackDelta swapB = tie.deltas[ 1 ];
        tie.deltas[ 0 ] = tie.deltas[ 2 ];
        tie.deltas[ 1 ] = tie.deltas[ 3 ];
        tie.deltas[ 2 ] = swapA;
        tie.deltas[ 3 ] = swapB;
        CPackDeltaPlanner::CDecision tieAgain;
        CPackDeltaPlanner::CInput tieInputAgain = MakeInput( tie, 10000, Digest( 1 ) );
        CPackDeltaPlanner::Plan( tieInputAgain, tieAgain );
        ASSERT_TRUE( tieAgain == tieDecision );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the publisher
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "the publisher carries the links of a chain, up to the window, and publishes a pack that the strategy makes from the previous one" )
    try
    {
        CPackRig rig( "pk_publish" );
        ASSERT_TRUE( rig.IsReady() );
        CReleasePublishResult one, two, three, four, five;
        ASSERT_TRUE( rig.PublishVersion( 1, one ) );
        ASSERT_TRUE( 0 == one.packsWithDeltas && 0 == one.packDeltasMade );
        ASSERT_TRUE( 1 == one.manifest.components[ 0 ].packs.size() && one.manifest.components[ 0 ].packs[ 0 ].deltas.empty() );
        ASSERT_TRUE( 0 == rig.strategy->generateCalls );

        ASSERT_TRUE( rig.PublishVersion( 2, two, 3 ) );
        ASSERT_TRUE( 1 == two.packsWithDeltas && 1 == two.packDeltasMade && two.packDeltaBytes > 100 && two.packDeltaBytes < 2000 );
        ASSERT_TRUE( 1 == rig.strategy->generateCalls && 1 == rig.strategy->applyCalls );
        ASSERT_TRUE( 1 == two.manifest.components[ 0 ].packs[ 0 ].deltas.size() );
        ASSERT_TRUE( rig.PublishVersion( 3, three, 3 ) && rig.PublishVersion( 4, four, 3 ) );
        const CReleasePack& pack = four.manifest.components[ 0 ].packs[ 0 ];
        ASSERT_TRUE( 3 == pack.deltas.size() );
        // the window of 3: the links 2 to 3, 3 to 4, and the one before them, in order
        ASSERT_TRUE( pack.deltas[ 0 ].toVersion == pack.deltas[ 1 ].fromVersion && pack.deltas[ 1 ].toVersion == pack.deltas[ 2 ].fromVersion );
        ASSERT_TRUE( pack.deltas[ 2 ].toVersion == pack.version );

        ASSERT_TRUE( rig.PublishVersion( 5, five, 3 ) );
        const CReleasePack& newest = five.manifest.components[ 0 ].packs[ 0 ];
        ASSERT_TRUE( 3 == newest.deltas.size() && newest.deltas[ 0 ].fromVersion == pack.deltas[ 1 ].fromVersion );
        ASSERT_TRUE( newest.deltas[ 1 ] == pack.deltas[ 2 ] );              // carried over as it was: the same blob

        // what is published is the pack, byte for byte
        CORE::CDynamicBuffer expected;
        MakePack( 5, expected );
        const CReleaseFileEntry* entry = five.manifest.FindFile( "data/game.fakepack" );
        ASSERT_TRUE( NULL != entry && entry->sha256 == HashBytes( expected.GetConstBufferPtr(), expected.GetDataSize() ) );
        ASSERT_TRUE( newest.version == entry->sha256 );

        // the repository is sound: the manifests, the blobs, the delta files too, deep
        CRepositoryVerifier::SReport report;
        ASSERT_TRUE( rig.fixture.VerifyRepository( true, report ) && report.IsOk() );
        ASSERT_TRUE( 5 == report.manifestsChecked );

        // nothing of the work is left behind
        CORE::CString::StringVector left;
        VFS::CVfsGlobal::Instance()->GetVfs().GetFileList( left, rig.scratch.GetRoot(), true, true, CORE::CString::EmptyStringSet );
        ASSERT_TRUE( left.empty() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a delta that is too large starts a new chain, a pack that did not change keeps its blob, and a missing strategy publishes files" )
    try
    {
        CPackRig rig( "pk_limits" );
        ASSERT_TRUE( rig.IsReady() );
        CReleasePublishResult one, two, three, four;
        ASSERT_TRUE( rig.PublishVersion( 1, one ) && rig.PublishVersion( 2, two ) );
        ASSERT_TRUE( 1 == two.manifest.components[ 0 ].packs[ 0 ].deltas.size() );

        // a limit that the delta does not meet: no link, and not the older ones either
        CORE::CDynamicBuffer big;
        MakePack( 2, big );
        for ( UInt32 i = 2000; i < 9000; ++i )
            static_cast< UInt8* >( big.GetBufferPtr() )[ i ] = (UInt8) ( static_cast< UInt8* >( big.GetBufferPtr() )[ i ] + 1 );
        ASSERT_TRUE( rig.PublishPack( 3, big, three, 4, 1 ) );
        ASSERT_TRUE( 0 == three.packsWithDeltas && three.manifest.components[ 0 ].packs[ 0 ].deltas.empty() );
        ASSERT_TRUE( !three.warnings.empty() );

        // the same pack again: the previous bytes, so the blob is the same and the chain goes on from there
        const CReleaseFileEntry* before = three.manifest.FindFile( "data/game.fakepack" );
        ASSERT_TRUE( rig.fixture.WriteSourceFile( "readme.txt", "another readme" ) );
        CReleasePublisherSettings settings = rig.fixture.MakeSettings( "game.one", "live", 4 );
        settings.packDelta.enabled = true;
        settings.packDelta.kind = FakeKind;
        settings.packDelta.extensions.clear();
        settings.packDelta.extensions.insert( "fakepack" );
        settings.packDelta.scratchPath = rig.scratch.GetRoot();
        const UInt32 generated = rig.strategy->generateCalls;
        ASSERT_TRUE( rig.fixture.Publish( settings, four, &rig.registry ) );
        ASSERT_TRUE( generated == rig.strategy->generateCalls );
        const CReleaseFileEntry* after = four.manifest.FindFile( "data/game.fakepack" );
        ASSERT_TRUE( NULL != before && NULL != after && before->sha256 == after->sha256 );
        ASSERT_TRUE( 0 == four.packDeltasMade );

        // no strategy for the kind: the packs are files, with a word of warning
        CContentUpdateRegistry empty;
        CReleasePublishResult five;
        settings.sequence = 5;
        ASSERT_TRUE( rig.fixture.Publish( settings, five, &empty ) );
        ASSERT_TRUE( five.manifest.components[ 0 ].packs.empty() && !five.warnings.empty() );
        CReleasePublishResult six;
        settings.sequence = 6;
        ASSERT_TRUE( rig.fixture.Publish( settings, six, GUCEF_NULL ) );
        ASSERT_TRUE( six.manifest.components[ 0 ].packs.empty() );

        // settings that cannot work are refused before anything is written
        settings.sequence = 7;
        settings.packDelta.scratchPath.Clear();
        CReleasePublishResult refused;
        ASSERT_FALSE( rig.fixture.Publish( settings, refused, &rig.registry ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "prune keeps the delta files that a kept release carries and removes the others, and the verifier finds a delta file that is gone" )
    try
    {
        CPackRig rig( "pk_prune" );
        ASSERT_TRUE( rig.IsReady() );
        CReleasePublishResult results[ 4 ];
        for ( UInt32 v = 1; v <= 4; ++v )
            ASSERT_TRUE( rig.PublishVersion( v, results[ v - 1 ], 1 ) );        // a window of one: each release carries its own link only
        const CORE::CString blobTwo = results[ 1 ].manifest.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.blob;
        const CORE::CString blobThree = results[ 2 ].manifest.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.blob;
        const CORE::CString blobFour = results[ 3 ].manifest.components[ 0 ].packs[ 0 ].deltas[ 0 ].file.blob;
        CORE::CString pathTwo, pathThree, pathFour;
        ASSERT_TRUE( CRepositoryLayout::GetBlobPath( blobTwo, "identity", pathTwo ) && CRepositoryLayout::GetBlobPath( blobThree, "identity", pathThree ) &&
                     CRepositoryLayout::GetBlobPath( blobFour, "identity", pathFour ) );
        ASSERT_TRUE( rig.fixture.GetRepository().FileExists( pathTwo ) && rig.fixture.GetRepository().FileExists( pathFour ) );

        CRepositoryPruner::SSettings settings;
        settings.keepReleasesPerChannel = 2;
        settings.minimumAgeInSeconds = 0;
        CRepositoryPruner::SReport report;
        ASSERT_TRUE( CReleasePublisher::PruneRepository( VFS::CVfsGlobal::Instance()->GetVfs(), rig.fixture.GetRepositoryVfsPath(), settings, report ) );
        ASSERT_TRUE( 2 == report.removedManifests.size() );
        ASSERT_FALSE( rig.fixture.GetRepository().FileExists( pathTwo ) );      // only the removed releases carried it
        ASSERT_TRUE( rig.fixture.GetRepository().FileExists( pathThree ) && rig.fixture.GetRepository().FileExists( pathFour ) );
        CRepositoryVerifier::SReport verify;
        ASSERT_TRUE( rig.fixture.VerifyRepository( true, verify ) && verify.IsOk() );

        // a delta file that is gone, or of other content
        CORE::CDynamicBuffer saved;
        ASSERT_TRUE( rig.fixture.ReadRepositoryFile( pathFour, saved ) && rig.fixture.DeleteRepositoryFile( pathFour ) );
        ASSERT_FALSE( rig.fixture.VerifyRepository( false, verify ) );
        ASSERT_TRUE( verify.Has( CRepositoryVerifier::ISSUE_BLOB_MISSING ) );
        CORE::CDynamicBuffer damaged = saved;
        static_cast< UInt8* >( damaged.GetBufferPtr() )[ 20 ] ^= 0x55;
        ASSERT_TRUE( rig.fixture.WriteRepositoryFile( pathFour, damaged ) );
        ASSERT_TRUE( rig.fixture.VerifyRepository( false, verify ) );
        ASSERT_FALSE( rig.fixture.VerifyRepository( true, verify ) );
        ASSERT_TRUE( verify.Has( CRepositoryVerifier::ISSUE_BLOB_CONTENT_MISMATCH ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    // ------------------------------------------------------------------------------------------------
    // the engine
    // ------------------------------------------------------------------------------------------------

    GUCEF_TESTFW_TESTCASE( "the engine makes the pack from the chain of deltas, and the install is the published release byte for byte" )
    try
    {
        CPackRig rig( "pk_engine" );
        ASSERT_TRUE( rig.IsReady() );
        CReleasePublishResult r1, r2, r3;
        CScratchInstall install( "pk_engine_install" );
        ASSERT_TRUE( install.IsMounted() );
        CProductUpdater::SJobResult result;
        CORE::CString error;
        const CPackDeltaSettings policy = rig.EngineSettings();

        ASSERT_TRUE( rig.PublishVersion( 1, r1 ) );
        {
            CClientView view( "PkEngineOne" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            ASSERT_TRUE( view.UpdateInstall( install, result, &rig.registry, policy ) && result.success );
            // nothing was installed: the base is fetched
            ASSERT_TRUE( 1 == result.packs.size() && CPackDeltaPlanner::REASON_NO_INSTALLED_VERSION == result.packs[ 0 ].reason && !result.packs[ 0 ].applied );
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
        }
        ASSERT_TRUE( rig.PublishVersion( 2, r2 ) && rig.PublishVersion( 3, r3 ) );
        {
            CClientView view( "PkEngineThree" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            const UInt32 appliesBefore = rig.strategy->applyCalls;
            ASSERT_TRUE( view.UpdateInstall( install, result, &rig.registry, policy ) && result.success );
            ASSERT_TRUE( 1 == result.packs.size() );
            const CPackDeltaStage::CPackResult& pack = result.packs[ 0 ];
            ASSERT_TRUE( pack.applied && !pack.fellBack && 2 == pack.linksPlanned && 2 == pack.linksApplied );
            ASSERT_TRUE( CPackDeltaPlanner::ACTION_APPLY_CHAIN == pack.action && pack.GetSavedBytes() > 200000 && pack.chainBytes < 5000 );
            ASSERT_TRUE( appliesBefore + 2 == rig.strategy->applyCalls );          // the two links, each applied by the engine
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
            CORE::CDynamicBuffer expected;
            MakePack( 3, expected );
            ASSERT_TRUE( InstallHolds( install, "data/game.fakepack", expected ) );
            // the installed pack is the file of the release: its recorded digest is the digest of the entry
            CORE::CString text;
            ASSERT_TRUE( install.ReadFile( "readme.txt", text ) && text == "readme of version 3" );
            // no work is left behind
            ASSERT_FALSE( install.DirExists( ".patch/stage" ) && !install.Snapshot( ".patch/stage", true ).files.empty() );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a delta that is damaged, a strategy that fails, a pack that is not the base and a missing strategy all end in the base, and a repair never uses deltas" )
    try
    {
        CPackRig rig( "pk_fallback" );
        ASSERT_TRUE( rig.IsReady() );
        CReleasePublishResult r1, r2, r3;
        CScratchInstall install( "pk_fallback_install" );
        ASSERT_TRUE( install.IsMounted() );
        CProductUpdater::SJobResult result;
        CORE::CString error;
        CPackDeltaSettings policy = rig.EngineSettings();

        ASSERT_TRUE( rig.PublishVersion( 1, r1 ) );
        {
            CClientView view( "PkFallbackOne" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            ASSERT_TRUE( view.UpdateInstall( install, result ) && result.success );
        }
        ASSERT_TRUE( rig.PublishVersion( 2, r2 ) );

        // the delta file of the view is damaged: the transfer refuses it against the signed manifest, the base comes
        {
            CClientView view( "PkFallbackTwo" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            const CReleasePack& pack = view.GetManifest().components[ 0 ].packs[ 0 ];
            ASSERT_TRUE( 1 == pack.deltas.size() );
            const CORE::CString deltaDisk = view.GetDeltaDiskPath( pack.deltas[ 0 ].file.blob );
            CORE::CFileAccess file( deltaDisk, "r+b" );
            ASSERT_TRUE( file.IsValid() );
            ASSERT_TRUE( 0 == file.Setpos( 150 ) );
            const UInt8 flipped = 0x5A;
            file.Write( &flipped, 1, 1 );
            file.Close();
            const UInt32 appliesBefore = rig.strategy->applyCalls;
            ASSERT_TRUE( view.UpdateInstall( install, result, &rig.registry, policy ) && result.success );
            ASSERT_TRUE( 1 == result.packs.size() && result.packs[ 0 ].fellBack && !result.packs[ 0 ].applied && !result.packs[ 0 ].detail.IsNULLOrEmpty() );
            ASSERT_TRUE( appliesBefore == rig.strategy->applyCalls );            // the strategy never saw the damaged delta
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
            CORE::CDynamicBuffer expected;
            MakePack( 2, expected );
            ASSERT_TRUE( InstallHolds( install, "data/game.fakepack", expected ) );
        }

        // a strategy that fails halfway and leaves part of a file: nothing of it reaches the install
        ASSERT_TRUE( rig.PublishVersion( 3, r3 ) );
        {
            CClientView view( "PkFallbackThree" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            rig.strategy->failApply = true;
            rig.strategy->leavePartialOutput = true;
            ASSERT_TRUE( view.UpdateInstall( install, result, &rig.registry, policy ) && result.success );
            ASSERT_TRUE( 1 == result.packs.size() && result.packs[ 0 ].fellBack && !result.packs[ 0 ].applied );
            ASSERT_TRUE( result.packs[ 0 ].detail.HasSubstr( "is not applied", false ) >= 0 );
            ASSERT_TRUE( view.InstallHoldsRelease( install, error ) );
            rig.strategy->failApply = false;
            ASSERT_TRUE( 0 == CountFiles( install.DiskPath( ".patch/stage" ) ) );
        }

        // an install whose pack is not the base of the chain: the strategy says so, the base comes
        {
            CPackRig rigTwo( "pk_fallback_two" );
            ASSERT_TRUE( rigTwo.IsReady() );
            CReleasePublishResult a1, a2;
            ASSERT_TRUE( rigTwo.PublishVersion( 1, a1 ) && rigTwo.PublishVersion( 2, a2 ) );
            CScratchInstall other( "pk_fallback_install_two" );
            ASSERT_TRUE( other.IsMounted() );
            CORE::CDynamicBuffer foreign;
            MakePack( 9, foreign );
            ASSERT_TRUE( StoreBytes( VFS::CVfsGlobal::Instance()->GetVfs(), other.VfsPath( "data/game.fakepack" ), foreign ) );
            CClientView view( "PkFallbackFour" );
            ASSERT_TRUE( view.Prepare( rigTwo.fixture.GetRepository(), "game.one", "live", rigTwo.fixture.GetTrustedKeys(), false, error ) );
            ASSERT_TRUE( view.UpdateInstall( other, result, &rigTwo.registry, policy ) && result.success );
            ASSERT_TRUE( 1 == result.packs.size() && CPackDeltaPlanner::REASON_NO_ROUTE == result.packs[ 0 ].reason && !result.packs[ 0 ].applied );
            ASSERT_TRUE( view.InstallHoldsRelease( other, error ) );

            // no strategy: the base, with the reason
            CScratchInstall third( "pk_fallback_install_three" );
            ASSERT_TRUE( third.IsMounted() );
            CORE::CDynamicBuffer previous;
            MakePack( 1, previous );
            ASSERT_TRUE( StoreBytes( VFS::CVfsGlobal::Instance()->GetVfs(), third.VfsPath( "data/game.fakepack" ), previous ) );
            CContentUpdateRegistry empty;
            ASSERT_TRUE( view.UpdateInstall( third, result, &empty, policy ) && result.success );
            ASSERT_TRUE( 1 == result.packs.size() && CPackDeltaPlanner::REASON_NO_STRATEGY == result.packs[ 0 ].reason );
            ASSERT_TRUE( view.InstallHoldsRelease( third, error ) );

            // the policy is off: no pack result at all
            CScratchInstall fourth( "pk_fallback_install_four" );
            ASSERT_TRUE( fourth.IsMounted() );
            ASSERT_TRUE( StoreBytes( VFS::CVfsGlobal::Instance()->GetVfs(), fourth.VfsPath( "data/game.fakepack" ), previous ) );
            CPackDeltaSettings off;
            const UInt32 appliesBefore = rigTwo.strategy->applyCalls;
            ASSERT_TRUE( view.UpdateInstall( fourth, result, &rigTwo.registry, off ) && result.success );
            ASSERT_TRUE( result.packs.empty() && appliesBefore == rigTwo.strategy->applyCalls );
            ASSERT_TRUE( view.InstallHoldsRelease( fourth, error ) );

            // a repair never uses deltas, also with the policy on: a damaged pack comes back from the base
            CORE::CDynamicBuffer damaged = previous;
            static_cast< UInt8* >( damaged.GetBufferPtr() )[ 5000 ] ^= 1;
            ASSERT_TRUE( StoreBytes( VFS::CVfsGlobal::Instance()->GetVfs(), fourth.VfsPath( "data/game.fakepack" ), damaged ) );
            ASSERT_TRUE( view.RepairInstall( fourth, result, &rigTwo.registry, rigTwo.EngineSettings() ) && result.success );
            ASSERT_TRUE( result.packs.empty() && appliesBefore == rigTwo.strategy->applyCalls );
            ASSERT_TRUE( view.InstallHoldsRelease( fourth, error ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "a release that requires a pack of a kind with no strategy is refused with the reason" )
    try
    {
        // a plain release view with a required pack: the engine refuses it, whatever the policy says, unless a strategy of the kind is there
        CTestReleaseSource source( "PkRequiredView" );
        ASSERT_TRUE( source.IsMounted() );
        TReleaseFileVector files;
        files.push_back( SReleaseFile( "data/game.pack", "the content of the pack" ) );
        CReleaseManifest manifest = MakeRelease( "game.one", "live", 1, files );
        ASSERT_TRUE( 1 == manifest.components.size() );
        CReleasePack pack;
        pack.target = "data/game.pack";
        pack.kind = CReleasePack::KindGupPack;
        pack.version = HashBytes( "the content of the pack", 23 );
        pack.required = true;
        manifest.components[ 0 ].packs.push_back( pack );
        ASSERT_TRUE( manifest.IsValid() );
        ASSERT_TRUE( source.Publish( manifest, files ) );

        CScratchInstall install( "pk_required_install_a" );
        ASSERT_TRUE( install.IsMounted() );
        CORE::PulseGeneratorPtr pulse( CORE::CPulseGenerator::CreateSharedObj() );
        CProductUpdater updater( pulse );
        CProductUpdaterSettings settings;
        settings.installRoot = install.GetRoot();
        settings.cpuThreadPoolName = "patcher.test.cpu";
        settings.ioThreadPoolName = "patcher.test.io";
        settings.jobThreadPoolName = "patcher.test.job";
        settings.freeSpaceMarginBytes = 0;
        settings.sources.push_back( source.GetPrefix() );
        updater.SetSettings( settings );
        CProductUpdater::SJobResult result;
        ASSERT_FALSE( updater.Update( result ) );
        ASSERT_TRUE( result.error.HasSubstr( "requires", false ) >= 0 && !install.FileExists( "data/game.pack" ) );

        // with a strategy of the kind it is delivered
        CContentUpdateRegistry registry;
        CFakePackStrategy* strategy = GUCEF_NEW CFakePackStrategy();
        strategy->m_kind = CReleasePack::KindGupPack;
        ASSERT_TRUE( registry.Register( TContentUpdateStrategyPtr( strategy ) ) );
        updater.SetContentUpdateRegistry( &registry );
        ASSERT_TRUE( updater.Update( result ) && result.success && install.FileExists( "data/game.pack" ) );
        for ( UInt32 i=0; i<100000 && updater.HasMail(); ++i )
            pulse->ForceDirectPulse();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "recovery and maintenance are asked of the strategy" )
    try
    {
        CPackRig rig( "pk_required" );
        ASSERT_TRUE( rig.IsReady() );
        CReleasePublishResult r1, r2;
        CScratchInstall install( "pk_required_install" );
        ASSERT_TRUE( install.IsMounted() );
        CProductUpdater::SJobResult result;
        CORE::CString error;
        ASSERT_TRUE( rig.PublishVersion( 1, r1 ) );
        {
            CClientView view( "PkRequiredOne" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            rig.strategy->wantMaintenance = true;
            CPackDeltaSettings policy = rig.EngineSettings();
            policy.maintainAfterUpdate = true;
            ASSERT_TRUE( view.UpdateInstall( install, result, &rig.registry, policy ) && result.success );
            ASSERT_TRUE( 1 == rig.strategy->maintainCalls && 1 == result.packsMaintained );
        }
        ASSERT_TRUE( rig.PublishVersion( 2, r2 ) );
        {
            CClientView view( "PkRequiredTwo" );
            ASSERT_TRUE( view.Prepare( rig.fixture.GetRepository(), "game.one", "live", rig.fixture.GetTrustedKeys(), false, error ) );
            const UInt32 recoversBefore = rig.strategy->recoverCalls;
            CPackDeltaSettings policy = rig.EngineSettings();
            ASSERT_TRUE( view.UpdateInstall( install, result, &rig.registry, policy ) && result.success );
            ASSERT_TRUE( recoversBefore + 1 == rig.strategy->recoverCalls );         // recovery at the start of the job
            CORE::CDynamicBuffer expected;
            MakePack( 2, expected );
            ASSERT_TRUE( InstallHolds( install, "data/game.fakepack", expected ) );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
