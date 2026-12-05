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

#include <string.h>

#ifndef GUCEF_CORE_CORECODECTYPES_H
#include "gucefCORE_CoreCodecTypes.h"
#define GUCEF_CORE_CORECODECTYPES_H
#endif /* GUCEF_CORE_CORECODECTYPES_H ? */

#ifndef GUCEF_CORE_CSHA256_H
#include "gucefCORE_CSha256.h"
#define GUCEF_CORE_CSHA256_H
#endif /* GUCEF_CORE_CSHA256_H ? */

#ifndef GUCEF_VFS_CVFSCACHEDIOACCESS_H
#include "gucefVFS_CVfsCachedIOAccess.h"
#define GUCEF_VFS_CVFSCACHEDIOACCESS_H
#endif /* GUCEF_VFS_CVFSCACHEDIOACCESS_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestPatcherViewUtils.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PatcherViewTest {

using namespace GUCEF;
using namespace GUCEF::PATCHER;

const char* CTestRepository::Product = "testproduct";
const char* CTestRepository::Channel = "stable";

/*-------------------------------------------------------------------------*/

bool
LoadTestPlugin( const CORE::CString& pluginName )
{GUCEF_TRACE;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName;
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/" + pluginName;
    CORE::CString secondPluginPath = "$MODULEDIR$/" + pluginName + "_d";
    #endif

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        return true;
    return pluginControl.AddPluginFromDir( secondPluginPath, "test", true );
}

/*-------------------------------------------------------------------------*/

bool
AreRequiredCodecsAvailable( void )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr json;
    const bool hasJson = CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", json, false ) && !json.IsNULL();
    const bool hasZlib = !CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::CompressionCodec, "zlib" ).IsNULL();
    return hasJson && hasZlib && DRN::CDRNCrypto::IsSignatureAvailable();
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256Hex( const void* data, UInt32 size )
{GUCEF_TRACE;

    UInt8 digest[ 32 ];
    CORE::CSha256::Hash( data, size, digest );
    return VFS::CVfsDigest::FromBytes( VFS::CVfsDigest::ALGORITHM_SHA256, digest, sizeof( digest ) ).value;
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256Hex( const CORE::CDynamicBuffer& data )
{GUCEF_TRACE;

    return Sha256Hex( data.GetConstBufferPtr(), data.GetDataSize() );
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
MakeContent( UInt32 seed, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content( size, true );
    content.SetDataSize( size );
    UInt8* bytes = static_cast< UInt8* >( content.GetBufferPtr() );
    UInt32 state = seed * 2654435761u + 0x9E3779B9u;
    if ( 0 == state )
        state = 1;
    for ( UInt32 i=0; i<size; ++i )
    {
        state ^= state << 13;
        state ^= state >> 17;
        state ^= state << 5;
        bytes[ i ] = (UInt8) ( state >> 11 );
    }
    return content;
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
MakeCompressibleContent( UInt32 seed, UInt32 size )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content( size, true );
    content.SetDataSize( size );
    UInt8* bytes = static_cast< UInt8* >( content.GetBufferPtr() );
    const char* words = "release view of a repository with blobs and a manifest ";
    const UInt32 wordsLength = (UInt32) ::strlen( words );
    for ( UInt32 i=0; i<size; ++i )
        bytes[ i ] = (UInt8) words[ ( i + seed ) % wordsLength ] ^ (UInt8) ( ( i / 4096 ) & 1 );
    return content;
}

/*-------------------------------------------------------------------------*/

CORE::CDynamicBuffer
TextBuffer( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CDynamicBuffer buffer;
    const UInt32 bytes = VFS::CVfsRemotePath::GetByteCount( text );
    if ( bytes > 0 )
        buffer.Append( text.C_String(), bytes );
    return buffer;
}

/*-------------------------------------------------------------------------*/

bool
WriteFileBytes( const CORE::CString& path, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    CORE::CreateDirs( CORE::StripFilename( path ) );
    CORE::CFileAccess file;
    if ( !file.Open( path, "wb" ) )
        return false;
    UInt32 written = 0;
    if ( content.GetDataSize() > 0 )
        written = file.Write( content.GetConstBufferPtr(), 1, content.GetDataSize() );
    file.Close();
    return written == content.GetDataSize();
}

/*-------------------------------------------------------------------------*/

bool
ReadFileBytes( const CORE::CString& path, CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    content.Clear( true );
    if ( !CORE::FileExists( path ) )
        return false;
    if ( 0 == CORE::FileSize( path ) )
        return true;
    return content.LoadContentFromFile( path );
}

/*-------------------------------------------------------------------------*/

CORE::CString
ToFileUri( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString forward = path.ReplaceChar( '\\', '/' );
    if ( !forward.IsNULLOrEmpty() && '/' != forward[ 0 ] )
        return "file:///" + forward;
    return "file://" + forward;
}

/*-------------------------------------------------------------------------*/

bool
ZlibEncode( const CORE::CDynamicBuffer& input, CORE::CDynamicBuffer& output )
{GUCEF_TRACE;

    CORE::CCodecRegistry::TICodecPtr codec = CORE::CCoreGlobal::Instance()->GetCodecRegistry().TryGetCodec( CORE::CoreCodecTypes::CompressionCodec, "zlib" );
    if ( codec.IsNULL() )
        return false;
    output.Clear( true );
    CORE::CDynamicBufferAccess in( input );
    CORE::CDynamicBufferAccess out( output );
    return codec->Encode( in, out );
}

/*-------------------------------------------------------------------------*/

bool
ToJsonBytes( const CORE::CIDataNodeSerializable& serializable, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    if ( !CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( "json", codec, false ) || codec.IsNULL() )
        return false;
    CORE::CDataNode root;
    CORE::CDataNodeSerializableSettings settings;
    if ( !serializable.Serialize( root, settings ) )
        return false;
    bytes.Clear( true );
    CORE::CDynamicBufferAccess access( bytes );
    return codec->StoreDataTree( &root, &access );
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, const CORE::CDynamicBuffer& b )
{GUCEF_TRACE;

    return a.GetDataSize() == b.GetDataSize() &&
           ( 0 == a.GetDataSize() || 0 == ::memcmp( a.GetConstBufferPtr(), b.GetConstBufferPtr(), a.GetDataSize() ) );
}

/*-------------------------------------------------------------------------*/

bool
SameBytes( const CORE::CDynamicBuffer& a, UInt32 offset, const void* data, UInt32 size )
{GUCEF_TRACE;

    if ( (UInt64) offset + size > a.GetDataSize() )
        return false;
    return 0 == size || 0 == ::memcmp( a.GetConstBufferPtr( offset ), data, size );
}

/*-------------------------------------------------------------------------*/

VFS::CVfsCallResult
GetAccessResult( const CORE::IOAccessPtr& access )
{GUCEF_TRACE;

    const VFS::CVfsCachedIOAccess* cached = dynamic_cast< const VFS::CVfsCachedIOAccess* >( access.GetPointerAlways() );
    if ( GUCEF_NULL == cached )
        return VFS::CVfsCallResult( CORE::FILESYSTEMACCESS_FAILED, "not an access of a remote archive" );
    return cached->GetLastResult();
}

/*-------------------------------------------------------------------------*/

bool
ReadArchiveFile( VFS::CArchive& archive, const CORE::CString& path, CORE::CDynamicBuffer& content, VFS::CVfsCallResult* readResult )
{GUCEF_TRACE;

    content.Clear( true );
    VFS::TBasicVfsResourcePtr file = archive.GetFile( path, "rb" );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    const UInt64 size = access->GetSize();
    content.SetBufferSize( (UInt32) size + 1, false );
    if ( size > 0 )
    {
        content.SetDataSize( (UInt32) size );
        const UInt32 got = access->Read( content.GetBufferPtr(), 1, (UInt32) size );
        content.SetDataSize( got );
    }
    if ( GUCEF_NULL != readResult )
        *readResult = GetAccessResult( access );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
ReadArchiveRange( VFS::CArchive& archive, const CORE::CString& path, UInt64 offset, UInt32 length, CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    content.Clear( true );
    VFS::TBasicVfsResourcePtr file = archive.GetFile( path, "rb" );
    if ( file.IsNULL() || file->GetAccess().IsNULL() )
        return false;
    CORE::IOAccessPtr access = file->GetAccess();
    if ( 0 != access->Setpos( offset ) )
        return false;
    content.SetBufferSize( length + 1, false );
    content.SetDataSize( length );
    const UInt32 got = length > 0 ? access->Read( content.GetBufferPtr(), 1, length ) : 0;
    content.SetDataSize( got );
    return true;
}

/*-------------------------------------------------------------------------*/

STestKey::STestKey( void )
    : publicKeyHex()
{GUCEF_TRACE;

    ::memset( seed, 0, sizeof( seed ) );
}

/*-------------------------------------------------------------------------*/

bool
STestKey::Generate( void )
{GUCEF_TRACE;

    UInt8 publicKey[ 32 ];
    if ( !DRN::CDRNCrypto::GenerateSignatureKeyPair( seed, publicKey ) )
        return false;
    publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
    return true;
}

/*-------------------------------------------------------------------------*/

CTestRepository::SFile::SFile( void )
    : path()
    , content()
    , executable( false )
    , zlib( false )
    , component( "main" )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestRepository::SPublishOptions::SPublishOptions( void )
    : createdUtc( 0 )
    , expiresUtc( 0 )
    , writePointer( true )
    , writeBlobs( true )
    , signingKey( GUCEF_NULL )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CTestRepository::CTestRepository( const CORE::CString& baseName )
    : m_dir( baseName )
    , m_key()
    , m_otherKey()
    , m_usable( false )
    , m_files()
    , m_lastManifestBytes()
    , m_lastPointerBytes()
    , m_lastManifestFilePath()
    , m_lastManifestUri()
    , m_lastPointer()
{GUCEF_TRACE;

    m_usable = m_key.Generate() && m_otherKey.Generate();
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::IsUsable( void ) const
{GUCEF_TRACE;

    return m_usable;
}

/*-------------------------------------------------------------------------*/

const STestKey&
CTestRepository::GetKey( void ) const
{GUCEF_TRACE;

    return m_key;
}

/*-------------------------------------------------------------------------*/

const STestKey&
CTestRepository::GetOtherKey( void ) const
{GUCEF_TRACE;

    return m_otherKey;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestRepository::GetRootDir( void ) const
{GUCEF_TRACE;

    return m_dir.GetPath();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestRepository::GetRootUri( void ) const
{GUCEF_TRACE;

    return ToFileUri( m_dir.GetPath() ) + "/";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestRepository::GetPointerFilePath( void ) const
{GUCEF_TRACE;

    CORE::CString pointerPath;
    CRepositoryLayout::GetPointerPath( Product, Channel, pointerPath );
    return m_dir.GetPath() + "/" + pointerPath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestRepository::GetPointerUri( void ) const
{GUCEF_TRACE;

    CORE::CString pointerPath;
    CRepositoryLayout::GetPointerPath( Product, Channel, pointerPath );
    return GetRootUri() + pointerPath;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CTestRepository::GetBlobFilePath( const CORE::CString& sha256, bool zlib ) const
{GUCEF_TRACE;

    CORE::CString blobPath;
    CRepositoryLayout::GetBlobPath( sha256, zlib ? CReleaseFileEntry::EncodingZlib : CReleaseFileEntry::EncodingIdentity, blobPath );
    return m_dir.GetPath() + "/" + blobPath;
}

/*-------------------------------------------------------------------------*/

void
CTestRepository::ClearFiles( void )
{GUCEF_TRACE;

    m_files.clear();
}

/*-------------------------------------------------------------------------*/

void
CTestRepository::AddFile( const CORE::CString& path, const CORE::CDynamicBuffer& content, bool executable, bool zlib, const CORE::CString& component )
{GUCEF_TRACE;

    SFile file;
    file.path = path;
    file.content = content;
    file.executable = executable;
    file.zlib = zlib;
    file.component = component;
    m_files.push_back( file );
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::ChangeFile( const CORE::CString& path, const CORE::CDynamicBuffer& content )
{GUCEF_TRACE;

    for ( TFileVector::iterator i = m_files.begin(); i != m_files.end(); ++i )
    {
        if ( (*i).path == path )
        {
            (*i).content = content;
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::RemoveFile( const CORE::CString& path )
{GUCEF_TRACE;

    for ( TFileVector::iterator i = m_files.begin(); i != m_files.end(); ++i )
    {
        if ( (*i).path == path )
        {
            m_files.erase( i );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CTestRepository::SFile*
CTestRepository::FindFile( const CORE::CString& path ) const
{GUCEF_TRACE;

    for ( TFileVector::const_iterator i = m_files.begin(); i != m_files.end(); ++i )
    {
        if ( (*i).path == path )
            return &(*i);
    }
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CTestRepository::TFileVector&
CTestRepository::GetFiles( void ) const
{GUCEF_TRACE;

    return m_files;
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::BuildManifest( UInt64 sequence, const SPublishOptions& options, CReleaseManifest& manifest ) const
{GUCEF_TRACE;

    const UInt64 now = CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    manifest = CReleaseManifest();
    manifest.product = Product;
    manifest.channel = Channel;
    manifest.sequence = sequence;
    manifest.version = "1.0." + CORE::ToString( sequence );
    manifest.createdUtc = 0 == options.createdUtc ? now - 3600000 : options.createdUtc;
    manifest.expiresUtc = options.expiresUtc;

    for ( TFileVector::const_iterator i = m_files.begin(); i != m_files.end(); ++i )
    {
        const SFile& file = (*i);
        CReleaseComponent* component = GUCEF_NULL;
        for ( TReleaseComponentVector::iterator c = manifest.components.begin(); c != manifest.components.end(); ++c )
        {
            if ( (*c).name == file.component )
                component = &(*c);
        }
        if ( GUCEF_NULL == component )
        {
            CReleaseComponent added;
            added.name = file.component;
            added.ownership = CReleaseComponent::OwnershipLauncher;
            manifest.components.push_back( added );
            component = &manifest.components.back();
        }

        CReleaseFileEntry entry;
        entry.path = file.path;
        entry.size = file.content.GetDataSize();
        entry.sha256 = Sha256Hex( file.content );
        CORE::CDynamicBuffer merkleInput = TextBuffer( "merkle:" );
        merkleInput.Append( file.content );
        entry.merkleRoot = Sha256Hex( merkleInput );
        entry.blob = entry.sha256;
        entry.executable = file.executable;
        if ( file.zlib && file.content.GetDataSize() > 0 )
        {
            CORE::CDynamicBuffer encoded;
            if ( !ZlibEncode( file.content, encoded ) )
                return false;
            entry.encoding = CReleaseFileEntry::EncodingZlib;
            entry.storedSize = encoded.GetDataSize();
        }
        else
        {
            entry.encoding = CReleaseFileEntry::EncodingIdentity;
            entry.storedSize = entry.size;
        }
        component->files.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::WriteSigned( const CORE::CString& filePath, const CORE::CDynamicBuffer& bytes, CSignedDocument::TDocumentKind kind, const STestKey& key )
{GUCEF_TRACE;

    CSignedDocument document;
    document.SetDocument( bytes );
    if ( !document.Sign( kind, key.seed ) )
        return false;
    CORE::CDynamicBuffer signatureFile;
    if ( !document.SerializeSignatureFile( signatureFile ) )
        return false;
    return WriteFileBytes( filePath, bytes ) && WriteFileBytes( CRepositoryLayout::GetSignaturePath( filePath ), signatureFile );
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::WriteManifest( const CReleaseManifest& manifest, const STestKey& key, CORE::CString& filePath, CORE::CString& uri, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    if ( !ToJsonBytes( manifest, bytes ) )
        return false;
    CORE::CString manifestName;
    CORE::CString manifestPath;
    if ( !CRepositoryLayout::GetManifestName( manifest.sequence, Sha256Hex( bytes ), manifestName ) ||
         !CRepositoryLayout::GetManifestPath( Product, manifestName, manifestPath ) )
        return false;
    filePath = m_dir.GetPath() + "/" + manifestPath;
    uri = GetRootUri() + manifestPath;
    return WriteSigned( filePath, bytes, CSignedDocument::DOCUMENTKIND_MANIFEST, key );
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::WritePointer( const CChannelPointer& pointer, const STestKey& key, CORE::CDynamicBuffer& bytes )
{GUCEF_TRACE;

    if ( !ToJsonBytes( pointer, bytes ) )
        return false;
    return WriteSigned( GetPointerFilePath(), bytes, CSignedDocument::DOCUMENTKIND_POINTER, key );
}

/*-------------------------------------------------------------------------*/

bool
CTestRepository::Publish( UInt64 sequence, const SPublishOptions& options )
{GUCEF_TRACE;

    if ( !m_usable )
        return false;
    const STestKey& key = GUCEF_NULL != options.signingKey ? *options.signingKey : m_key;

    // blobs first, then the manifest, then the pointer, as a publisher does
    if ( options.writeBlobs )
    {
        for ( TFileVector::const_iterator i = m_files.begin(); i != m_files.end(); ++i )
        {
            const SFile& file = (*i);
            const bool zlib = file.zlib && file.content.GetDataSize() > 0;
            const CORE::CString blobFile = GetBlobFilePath( Sha256Hex( file.content ), zlib );
            if ( zlib )
            {
                CORE::CDynamicBuffer encoded;
                if ( !ZlibEncode( file.content, encoded ) || !WriteFileBytes( blobFile, encoded ) )
                    return false;
            }
            else
            if ( !WriteFileBytes( blobFile, file.content ) )
            {
                return false;
            }
        }
    }

    CReleaseManifest manifest;
    if ( !BuildManifest( sequence, options, manifest ) )
        return false;
    if ( !WriteManifest( manifest, key, m_lastManifestFilePath, m_lastManifestUri, m_lastManifestBytes ) )
        return false;

    if ( options.writePointer )
    {
        CChannelPointer pointer;
        pointer.product = Product;
        pointer.channel = Channel;
        pointer.sequence = sequence;
        pointer.manifestSha256 = Sha256Hex( m_lastManifestBytes );
        CRepositoryLayout::GetManifestName( sequence, pointer.manifestSha256, pointer.manifestName );
        pointer.createdUtc = manifest.createdUtc;
        if ( !WritePointer( pointer, key, m_lastPointerBytes ) )
            return false;
        m_lastPointer = pointer;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CTestRepository::GetLastManifestBytes( void ) const
{GUCEF_TRACE;

    return m_lastManifestBytes;
}

/*-------------------------------------------------------------------------*/

const CORE::CDynamicBuffer&
CTestRepository::GetLastPointerBytes( void ) const
{GUCEF_TRACE;

    return m_lastPointerBytes;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestRepository::GetLastManifestFilePath( void ) const
{GUCEF_TRACE;

    return m_lastManifestFilePath;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestRepository::GetLastManifestUri( void ) const
{GUCEF_TRACE;

    return m_lastManifestUri;
}

/*-------------------------------------------------------------------------*/

const CChannelPointer&
CTestRepository::GetLastPointer( void ) const
{GUCEF_TRACE;

    return m_lastPointer;
}

/*-------------------------------------------------------------------------*/

TViewSettings
CTestRepository::MakePointerSettings( void ) const
{GUCEF_TRACE;

    TViewSettings settings;
    settings.pointerUri = GetPointerUri();
    settings.trustedKeys = m_key.publicKeyHex;
    return settings;
}

/*-------------------------------------------------------------------------*/

TViewSettings
CTestRepository::MakeRootSettings( void ) const
{GUCEF_TRACE;

    TViewSettings settings;
    settings.pointerUri = GetRootUri();
    settings.product = Product;
    settings.channel = Channel;
    settings.trustedKeys = m_key.publicKeyHex;
    return settings;
}

/*-------------------------------------------------------------------------*/

TViewSettings
CTestRepository::MakeManifestSettings( void ) const
{GUCEF_TRACE;

    TViewSettings settings;
    settings.manifestUri = m_lastManifestUri;
    settings.trustedKeys = m_key.publicKeyHex;
    return settings;
}

/*-------------------------------------------------------------------------*/

const char* const SmallFile = "a.txt";
const char* const MidFile = "dir/b.bin";
const char* const ZlibFile = "dir/sub/c.txt";
const char* const RangeFile = "big/range.bin";
const char* const EmptyFile = "empty.bin";
const char* const SharedFileA = "dup/one.bin";
const char* const SharedFileB = "dup/two.bin";
const char* const ExecutableFile = "bin/tool";
const char* const UnicodeDir = "uni";

/*-------------------------------------------------------------------------*/

CORE::CString
UnicodeFile( void )
{GUCEF_TRACE;

    return CORE::CString( UnicodeDir ) + "/" + "\xC3\xBC" "ber-" "\xE3\x83\x95" ".txt";
}

/*-------------------------------------------------------------------------*/

void
AddStandardFiles( CTestRepository& repository )
{GUCEF_TRACE;

    repository.AddFile( SmallFile, TextBuffer( "hello release view" ) );
    repository.AddFile( MidFile, MakeContent( 2, 300000 ) );
    repository.AddFile( ZlibFile, MakeCompressibleContent( 3, 200000 ), false, true );
    repository.AddFile( RangeFile, MakeContent( 4, 700000 ), false, false, "extra" );
    repository.AddFile( EmptyFile, CORE::CDynamicBuffer() );
    repository.AddFile( SharedFileA, MakeCompressibleContent( 5, 50000 ), false, true );
    repository.AddFile( SharedFileB, MakeCompressibleContent( 5, 50000 ), false, true );
    repository.AddFile( ExecutableFile, MakeContent( 7, 4096 ), true );
    repository.AddFile( UnicodeFile(), MakeContent( 6, 777 ) );
}

/*-------------------------------------------------------------------------*/

bool
CorruptFileByte( const CORE::CString& path, UInt32 offset )
{GUCEF_TRACE;

    CORE::CDynamicBuffer content;
    if ( !ReadFileBytes( path, content ) || offset >= content.GetDataSize() )
        return false;
    UInt8* bytes = static_cast< UInt8* >( content.GetBufferPtr() );
    bytes[ offset ] = (UInt8) ~bytes[ offset ];
    return WriteFileBytes( path, content );
}

/*-------------------------------------------------------------------------*/

bool
ExpectLoadFailure( const TViewSettings& settings, TLoadResult::TCode expectedCode, const char* caseName )
{GUCEF_TRACE;

    TViewArchive archive;
    const bool loaded = archive.LoadArchive( settings, "patcher-test" );
    const TLoadResult result = archive.GetLastLoadResult();
    const bool ok = !loaded && expectedCode == result.code && !result.reason.IsNULLOrEmpty() && archive.GetRelease().IsNULL() &&
                    archive.GetCore().IsNULL() && !archive.FileExists( "a.txt" );
    if ( !ok )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: " << caseName << ": expected " << TLoadResult::CodeToString( expectedCode ) << ", the load gave " <<
            ( loaded ? "success" : "failure" ) << " with " << result.ToString() );
    }
    else
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PatcherViewTest: " << caseName << ": refused as expected: " << result.ToString() );
    }
    return ok;
}

} /* namespace PatcherViewTest */

/*-------------------------------------------------------------------------*/
