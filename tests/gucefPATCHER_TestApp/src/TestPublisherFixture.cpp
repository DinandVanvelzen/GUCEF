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

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_CRESOURCEMETADATA_H
#include "gucefCORE_CResourceMetaData.h"
#define GUCEF_CORE_CRESOURCEMETADATA_H
#endif /* GUCEF_CORE_CRESOURCEMETADATA_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_DRN_CDRNRESOURCEHASHTREE_H
#include "gucefDRN_CDRNResourceHashTree.h"
#define GUCEF_DRN_CDRNRESOURCEHASHTREE_H
#endif /* GUCEF_DRN_CDRNRESOURCEHASHTREE_H ? */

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
#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestPublisherFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherTest {

using namespace GUCEF;
using namespace GUCEF::PATCHER;

/*-------------------------------------------------------------------------*/

namespace {

bool
EnsureParentDir( const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString dir = CORE::StripFilename( path );
    return CORE::DirExists( dir ) || CORE::CreateDirs( dir );
}

}

/*-------------------------------------------------------------------------*/

CPublisherFixture::CPublisherFixture( const char* name )
    : m_dir( name )
    , m_sourceVfsPath( TESTFW::UniqueTestName( CORE::CString( name ) + "_src" ) )
    , m_repositoryVfsPath( TESTFW::UniqueTestName( CORE::CString( name ) + "_repo" ) )
    , m_publicKeyHex()
    , m_keys()
    , m_ready( false )
{GUCEF_TRACE;

    ::memset( m_seed, 0, sizeof( m_seed ) );
    CORE::CreateDirs( GetSourceDir() );
    CORE::CreateDirs( GetRepositoryDir() );

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const bool mounted = vfs.AddRoot( GetSourceDir(), m_sourceVfsPath, false, false, m_sourceVfsPath ) &&
                         vfs.AddRoot( GetRepositoryDir(), m_repositoryVfsPath, true, false, m_repositoryVfsPath );

    UInt8 publicKey[ CTrustedKeySet::PublicKeySize ];
    const bool keyMade = DRN::CDRNCrypto::GenerateSignatureKeyPair( m_seed, publicKey );
    if ( keyMade )
    {
        m_publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
        m_keys.AddKey( m_publicKeyHex );
    }
    m_ready = mounted && keyMade;
}

/*-------------------------------------------------------------------------*/

CPublisherFixture::~CPublisherFixture()
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    vfs.UnmountArchiveByName( m_sourceVfsPath );
    vfs.UnmountArchiveByName( m_repositoryVfsPath );
}

/*-------------------------------------------------------------------------*/

bool CPublisherFixture::IsReady( void ) const { return m_ready; }
const CORE::CString& CPublisherFixture::GetRootDir( void ) const { return m_dir.GetPath(); }
CORE::CString CPublisherFixture::GetSourceDir( void ) const { return CORE::CombinePath( m_dir.GetPath(), "source" ); }
CORE::CString CPublisherFixture::GetRepositoryDir( void ) const { return CORE::CombinePath( m_dir.GetPath(), "repository" ); }
const CORE::CString& CPublisherFixture::GetSourceVfsPath( void ) const { return m_sourceVfsPath; }
const CORE::CString& CPublisherFixture::GetRepositoryVfsPath( void ) const { return m_repositoryVfsPath; }
const UInt8* CPublisherFixture::GetSeed( void ) const { return m_seed; }
const CORE::CString& CPublisherFixture::GetPublicKeyHex( void ) const { return m_publicKeyHex; }
const CTrustedKeySet& CPublisherFixture::GetTrustedKeys( void ) const { return m_keys; }

/*-------------------------------------------------------------------------*/

CORE::CString
CPublisherFixture::SourceFile( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return CORE::CombinePath( GetSourceDir(), relativePath.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPublisherFixture::RepositoryFile( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return CORE::CombinePath( GetRepositoryDir(), relativePath.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::WriteSourceBytes( const CORE::CString& relativePath, const void* data, UInt32 size ) const
{GUCEF_TRACE;

    const CORE::CString path = SourceFile( relativePath );
    if ( !EnsureParentDir( path ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    const bool ok = 0 == size || size == file.Write( data, 1, size );
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::WriteSourceFile( const CORE::CString& relativePath, const CORE::CString& content ) const
{GUCEF_TRACE;

    return WriteSourceBytes( relativePath, content.C_String(), content.ByteSize() > 0 ? content.ByteSize() - 1 : 0 );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::WritePseudoRandomFile( const CORE::CString& relativePath, UInt64 size, UInt32 seed ) const
{GUCEF_TRACE;

    const CORE::CString path = SourceFile( relativePath );
    if ( !EnsureParentDir( path ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    CTestRandom random( seed );
    UInt32 piece[ 16 * 1024 ];
    UInt64 written = 0;
    bool ok = true;
    while ( ok && written < size )
    {
        for ( UInt32 i=0; i<sizeof( piece ) / sizeof( piece[ 0 ] ); ++i )
            piece[ i ] = random.Next();
        const UInt64 left = size - written;
        const UInt32 bytes = left < sizeof( piece ) ? (UInt32) left : (UInt32) sizeof( piece );
        ok = bytes == file.Write( piece, 1, bytes );
        written += bytes;
    }
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::WriteSparseFile( const CORE::CString& relativePath, UInt64 size ) const
{GUCEF_TRACE;

    const CORE::CString path = SourceFile( relativePath );
    if ( 0 == size || !EnsureParentDir( path ) )
        return false;
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() || 0 != file.Setpos( size - 1 ) )
        return false;
    const UInt8 zero = 0;
    const bool ok = 1 == file.Write( &zero, 1, 1 );
    file.Close();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::SetExecutable( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    CORE::CResourceMetaData metaData;
    metaData.hasIsExecutable = true;
    metaData.isExecutable = true;
    return CORE::SetFileMetaData( SourceFile( relativePath ), metaData );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::DeleteSourceFile( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return CORE::DeleteFile( SourceFile( relativePath ) );
}

/*-------------------------------------------------------------------------*/

CReleasePublisherSettings
CPublisherFixture::MakeSettings( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence ) const
{GUCEF_TRACE;

    CReleasePublisherSettings settings;
    settings.sourcePath = m_sourceVfsPath;
    settings.repositoryPath = m_repositoryVfsPath;
    settings.product = product;
    settings.channel = channel;
    settings.sequence = sequence;
    settings.version = "1.0." + CORE::ToString( sequence );
    settings.createdUtc = 1764000000000ULL + sequence;
    settings.cpuThreadPoolName = "patcher.cpu.test";
    settings.cpuThreads = 4;
    settings.jobThreadPoolName = "patcher.io.test";
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::Publish( const CReleasePublisherSettings& settings, CReleasePublishResult& result ) const
{GUCEF_TRACE;

    CReleasePublisher publisher( VFS::CVfsGlobal::Instance()->GetVfs() );
    return publisher.Publish( settings, m_seed, result );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::Publish( const CReleasePublisherSettings& settings, CReleasePublishResult& result, const CContentUpdateRegistry* registry ) const
{GUCEF_TRACE;

    CReleasePublisher publisher( VFS::CVfsGlobal::Instance()->GetVfs() );
    publisher.SetContentUpdateRegistry( registry );
    return publisher.Publish( settings, m_seed, result );
}

/*-------------------------------------------------------------------------*/

CReleaseRepository
CPublisherFixture::GetRepository( void ) const
{GUCEF_TRACE;

    return CReleaseRepository( VFS::CVfsGlobal::Instance()->GetVfs(), m_repositoryVfsPath );
}

/*-------------------------------------------------------------------------*/

UInt32
CPublisherFixture::CountBlobs( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector files;
    GetRepository().ListBlobDirectoryFiles( files );
    UInt32 count = 0;
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CString digest;
        CORE::CString encoding;
        if ( CRepositoryLayout::ParseBlobPath( files[ i ], digest, encoding ) )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CPublisherFixture::CountTreeFiles( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector files;
    GetRepository().ListBlobDirectoryFiles( files );
    UInt32 count = 0;
    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].EndsWith( ".tree" ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

UInt32
CPublisherFixture::CountTemporaryFiles( void ) const
{GUCEF_TRACE;

    CORE::CString::StringVector files;
    GetRepository().ListBlobDirectoryFiles( files );
    UInt32 count = 0;
    for ( size_t i=0; i<files.size(); ++i )
        if ( CReleaseRepository::IsTemporaryPath( files[ i ] ) )
            ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::ReadRepositoryFile( const CORE::CString& relativePath, CORE::CDynamicBuffer& bytes ) const
{GUCEF_TRACE;

    bytes.Clear( true );
    return bytes.LoadContentFromFile( RepositoryFile( relativePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::WriteRepositoryFile( const CORE::CString& relativePath, const CORE::CDynamicBuffer& bytes ) const
{GUCEF_TRACE;

    // a file that is there goes first: the new one has exactly these bytes
    const CORE::CString path = RepositoryFile( relativePath );
    if ( CORE::FileExists( path ) && !CORE::DeleteFile( path ) )
        return false;
    return EnsureParentDir( path ) && bytes.WriteContentToFile( path, 0, true );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::DeleteRepositoryFile( const CORE::CString& relativePath ) const
{GUCEF_TRACE;

    return CORE::DeleteFile( RepositoryFile( relativePath ) );
}

/*-------------------------------------------------------------------------*/

bool
CPublisherFixture::VerifyRepository( bool deep, CRepositoryVerifier::SReport& report ) const
{GUCEF_TRACE;

    CRepositoryVerifier::SSettings settings;
    settings.deep = deep;
    return CRepositoryVerifier::Verify( VFS::CVfsGlobal::Instance()->GetVfs(), m_repositoryVfsPath, m_keys, settings, report );
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256OfFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !CORE::FileExists( path ) )
        return CORE::CString::Empty;
    if ( 0 == CORE::FileSize( path ) )
        return CReleaseDocumentRules::EmptySha256Hex;
    if ( !content.LoadContentFromFile( path ) )
        return CORE::CString::Empty;
    return Sha256Hex( content.GetConstBufferPtr(), content.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

CORE::CString
MerkleRootOfFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    const UInt64 size = CORE::FileExists( path ) ? CORE::FileSize( path ) : 0;
    if ( size > 0 && !content.LoadContentFromFile( path ) )
        return CORE::CString::Empty;
    DRN::CDRNResourceHashTree tree;
    DRN::CDRNResourceHasher hasher;
    if ( !tree.Reset( size ) )
        return CORE::CString::Empty;
    const UInt8* bytes = static_cast< const UInt8* >( content.GetConstBufferPtr() );
    for ( UInt64 leaf=0; leaf<tree.GetLeafCount(); ++leaf )
    {
        const UInt64 offset = leaf * 64 * 1024;
        const UInt32 leafSize = ( size - offset ) < 64 * 1024 ? (UInt32) ( size - offset ) : 64 * 1024;
        UInt8 leafHash[ 32 ];
        hasher.HashLeaf( bytes + offset, leafSize, leafHash );
        tree.SetLeafHash( leaf, leafHash );
    }
    UInt8 root[ 32 ];
    if ( !tree.Finish( hasher ) || !tree.GetRoot( root ) )
        return CORE::CString::Empty;
    return CORE::ConvertBytesToLowerHexString( root, 32 );
}

/*-------------------------------------------------------------------------*/

bool
ReadPublishedManifest( const CPublisherFixture& fixture, const CORE::CString& product, const CORE::CString& channel,
                       CReleaseManifest& manifest, CORE::CDynamicBuffer& manifestBytes, CChannelPointer& pointer )
{GUCEF_TRACE;

    const CReleaseRepository repository = fixture.GetRepository();
    CORE::CString pointerPath;
    CORE::CString error;
    bool hasSignature = false;
    CSignedDocument signedPointer;
    if ( !CRepositoryLayout::GetPointerPath( product, channel, pointerPath ) ||
         !repository.ReadSignedDocument( pointerPath, signedPointer, hasSignature, error ) || !hasSignature ||
         CSignedDocument::VERIFY_OK != signedPointer.Verify( CSignedDocument::DOCUMENTKIND_POINTER, fixture.GetTrustedKeys(), 1764000000000ULL ) ||
         !CReleaseRepository::DocumentFromBytes( signedPointer.GetDocument(), "json", pointer ) )
        return false;

    CORE::CString manifestPath;
    CSignedDocument signedManifest;
    if ( !CRepositoryLayout::GetManifestPath( product, pointer.manifestName, manifestPath ) ||
         !repository.ReadSignedDocument( manifestPath, signedManifest, hasSignature, error ) || !hasSignature ||
         CSignedDocument::VERIFY_OK != signedManifest.Verify( CSignedDocument::DOCUMENTKIND_MANIFEST, fixture.GetTrustedKeys(), 1764000000000ULL ) ||
         !CReleaseRepository::DocumentFromBytes( signedManifest.GetDocument(), "json", manifest ) )
        return false;
    manifestBytes = signedManifest.GetDocument();
    return true;
}

} /* namespace PatcherTest */

/*-------------------------------------------------------------------------*/
