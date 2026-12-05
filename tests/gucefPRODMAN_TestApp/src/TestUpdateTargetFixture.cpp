/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_CIMONOTONICCLOCK_H
#include "gucefCORE_CIMonotonicClock.h"
#define GUCEF_CORE_CIMONOTONICCLOCK_H
#endif /* GUCEF_CORE_CIMONOTONICCLOCK_H ? */

#ifndef GUCEF_CORE_CFILEACCESS_H
#include "CFileAccess.h"
#define GUCEF_CORE_CFILEACCESS_H
#endif /* GUCEF_CORE_CFILEACCESS_H ? */

#ifndef GUCEF_CORE_CPLUGINCONTROL_H
#include "CPluginControl.h"
#define GUCEF_CORE_CPLUGINCONTROL_H
#endif /* GUCEF_CORE_CPLUGINCONTROL_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_PATCHER_CPRODUCTUPDATER_H
#include "gucefPATCHER_CProductUpdater.h"
#define GUCEF_PATCHER_CPRODUCTUPDATER_H
#endif /* GUCEF_PATCHER_CPRODUCTUPDATER_H ? */

#ifndef GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#include "gucefPATCHER_CVfsDocumentFile.h"
#define GUCEF_PATCHER_CVFSDOCUMENTFILE_H
#endif /* GUCEF_PATCHER_CVFSDOCUMENTFILE_H ? */

#ifndef GUCEF_PATCHER_CCHANNELPOINTER_H
#include "gucefPATCHER_CChannelPointer.h"
#define GUCEF_PATCHER_CCHANNELPOINTER_H
#endif /* GUCEF_PATCHER_CCHANNELPOINTER_H ? */

#ifndef GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#include "gucefPATCHER_CRepositoryLayout.h"
#define GUCEF_PATCHER_CREPOSITORYLAYOUT_H
#endif /* GUCEF_PATCHER_CREPOSITORYLAYOUT_H ? */

#ifndef GUCEF_PATCHER_CINSTALLSTATESTORE_H
#include "gucefPATCHER_CInstallStateStore.h"
#define GUCEF_PATCHER_CINSTALLSTATESTORE_H
#endif /* GUCEF_PATCHER_CINSTALLSTATESTORE_H ? */

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#include "gucefPATCHER_CReleaseComponent.h"
#define GUCEF_PATCHER_CRELEASECOMPONENT_H
#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */

#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "TestUpdateTargetFixture.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace UpdateTest {

const char* JsonCodec = "json";

/*-------------------------------------------------------------------------*/

static UInt32
ByteLength( const CORE::CString& text )
{
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

bool
IsCodecAvailable( const char* codecName )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

static bool
LoadTestPlugin( const CORE::CString& pluginName )
{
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
PrepareCodecs( void )
{
    VFS::CVfsGlobal::Instance();
    if ( !IsCodecAvailable( JsonCodec ) )
        LoadTestPlugin( "dstorepluginJSONPARSER" );
    if ( !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "UpdateTest: dstorepluginJSONPARSER is not available, the update coordinator tests are skipped" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
PrepareProductCodecs( void )
{
    if ( !PrepareCodecs() )
        return false;
    if ( !DRN::CDRNCrypto::IsSignatureAvailable() )
        LoadTestPlugin( "codecspluginMONOCYPHER" );
    if ( !DRN::CDRNCrypto::IsSignatureAvailable() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "ProductTest: codecspluginMONOCYPHER is not available, the product layer tests are skipped" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CTestKey::CTestKey( UInt8 fill )
    : m_publicKeyHex()
    , m_keyId()
{
    for ( UInt32 i=0; i<sizeof( m_seed ); ++i )
        m_seed[ i ] = (UInt8) ( fill + i * 7 );
    UInt8 publicKey[ PATCHER::CTrustedKeySet::PublicKeySize ];
    memset( publicKey, 0, sizeof( publicKey ) );
    if ( DRN::CDRNCrypto::GetSignaturePublicKey( m_seed, publicKey ) )
    {
        m_publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
        m_keyId = PATCHER::CTrustedKeySet::ComputeKeyId( publicKey );
    }
}

/*-------------------------------------------------------------------------*/

const UInt8*
CTestKey::GetSeed( void ) const
{
    return m_seed;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestKey::GetPublicKeyHex( void ) const
{
    return m_publicKeyHex;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CTestKey::GetKeyId( void ) const
{
    return m_keyId;
}

/*-------------------------------------------------------------------------*/

PATCHER::CTrustedKeySet
CTestKey::MakeKeySet( UInt64 validFromUtc, UInt64 validToUtc ) const
{
    PATCHER::CTrustedKeySet keys;
    keys.AddKey( m_publicKeyHex, validFromUtc, validToUtc );
    return keys;
}

/*-------------------------------------------------------------------------*/

bool
DocumentBytes( const CORE::CIDataNodeSerializable& document, CORE::CDynamicBuffer& bytes )
{
    return PATCHER::CVfsDocumentFile::ToBytes( document, JsonCodec, bytes );
}

/*-------------------------------------------------------------------------*/

bool
SignBytes( const CORE::CDynamicBuffer& bytes, PATCHER::CSignedDocument::TDocumentKind kind, const CTestKey& key, CORE::CDynamicBuffer& signatureFile )
{
    PATCHER::CSignedDocument signedDocument;
    signedDocument.SetDocument( bytes );
    return signedDocument.Sign( kind, key.GetSeed() ) && signedDocument.SerializeSignatureFile( signatureFile );
}

/*-------------------------------------------------------------------------*/

bool
WriteSignedDocument( const CORE::CString& vfsPath, const CORE::CIDataNodeSerializable& document, PATCHER::CSignedDocument::TDocumentKind kind, const CTestKey* key )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer bytes;
    if ( !DocumentBytes( document, bytes ) )
        return false;
    if ( GUCEF_NULL != key )
    {
        CORE::CDynamicBuffer signatureFile;
        if ( !SignBytes( bytes, kind, *key, signatureFile ) )
            return false;
        if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, vfsPath + PATCHER::CRepositoryLayout::SignatureSuffix, signatureFile ) )
            return false;
    }
    return PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, vfsPath, bytes );
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

CORE::CString
Sha256OfText( const CORE::CString& text )
{
    CORE::CDynamicBuffer bytes;
    const UInt32 size = ByteLength( text );
    if ( size > 0 )
        bytes.Append( text.C_String(), size );
    return PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
}

/*-------------------------------------------------------------------------*/

TReleaseFileVector
MakeReleaseFiles( UInt64 sequence, UInt32 extraFiles, UInt32 extraFileSize )
{
    const CORE::CString seq = CORE::ToString( sequence );
    TReleaseFileVector files;
    files.push_back( SReleaseFile( "bin/service", "#!/bin/sh\necho service " + seq + "\n", true ) );
    files.push_back( SReleaseFile( "data/config.txt", "configuration of release " + seq ) );
    files.push_back( SReleaseFile( "caf\xC3\xA9/men\xC3\xBC \xE2\x82\xAC.txt", "pri\xC3\xA8re \xE2\x82\xAC " + seq ) );
    for ( UInt32 i=0; i<extraFiles; ++i )
    {
        CORE::CString content = "release " + seq + " file " + CORE::ToString( i ) + " ";
        while ( ByteLength( content ) < extraFileSize )
            content += "0123456789abcdefghijklmnopqrstuvwxyz";
        files.push_back( SReleaseFile( "payload/file" + CORE::ToString( i ) + ".bin", content ) );
    }
    return files;
}

/*-------------------------------------------------------------------------*/

CScratchDir::CScratchDir( const CORE::CString& name )
    : m_dir( "gucefPRODMAN_TestApp_" + name )
    , m_archiveName( TESTFW::UniqueTestName( "ProdmanTestDir" ) )
    , m_root( TESTFW::UniqueTestName( "prodmantest" ) )
    , m_mounted( false )
{
    m_mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir.GetPath(), m_archiveName, true, false, m_root );
}

/*-------------------------------------------------------------------------*/

CScratchDir::~CScratchDir()
{
    if ( m_mounted )
        VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_archiveName );
}

/*-------------------------------------------------------------------------*/

bool
CScratchDir::IsMounted( void ) const
{
    return m_mounted;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CScratchDir::GetRoot( void ) const
{
    return m_root;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CScratchDir::DiskPath( const CORE::CString& relativePath ) const
{
    if ( relativePath.IsNULLOrEmpty() )
        return m_dir.GetPath();
    return CORE::CombinePath( m_dir.GetPath(), relativePath.ReplaceChar( '/', GUCEF_DIRSEPCHAR ) );
}

/*-------------------------------------------------------------------------*/

bool
CScratchDir::WriteFile( const CORE::CString& relativePath, const CORE::CString& content )
{
    const CORE::CString path = DiskPath( relativePath );
    if ( !CORE::CreateDirs( CORE::StripFilename( path ) ) )
        return false;
    CORE::CFileAccess file;
    if ( !file.Open( path, "wb" ) )
        return false;
    const UInt32 size = ByteLength( content );
    if ( size > 0 && size != file.Write( content.C_String(), 1, size ) )
        return false;
    file.Close();
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScratchDir::ReadFile( const CORE::CString& relativePath, CORE::CString& content ) const
{
    content.Clear();
    const CORE::CString path = DiskPath( relativePath );
    if ( !CORE::FileExists( path ) )
        return false;
    if ( 0 == CORE::FileSize( path ) )
        return true;
    CORE::CDynamicBuffer buffer;
    if ( !buffer.LoadContentFromFile( path ) )
        return false;
    content = CORE::CString( buffer.AsConstTypePtr< char >(), buffer.GetDataSize() );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CScratchDir::FileExists( const CORE::CString& relativePath ) const
{
    return CORE::FileExists( DiskPath( relativePath ) );
}

/*-------------------------------------------------------------------------*/

static void
ListFiles( const CORE::CString& diskDir, const CORE::CString& relativeDir, CORE::CString::StringVector& files )
{
    CORE::CString::StringVector subDirs;
    CORE::CFileSystemIterator it;
    if ( it.FindFirst( diskDir ) )
    {
        do
        {
            const CORE::CString name = it.GetResourceName();
            if ( name.IsNULLOrEmpty() || "." == name || ".." == name )
                continue;
            if ( it.IsADirectory() )
                subDirs.push_back( name );
            else
                files.push_back( relativeDir.IsNULLOrEmpty() ? name : relativeDir + '/' + name );
        }
        while ( it.FindNext() );
        it.FindClose();
    }
    for ( size_t i=0; i<subDirs.size(); ++i )
        ListFiles( CORE::CombinePath( diskDir, subDirs[ i ] ), relativeDir.IsNULLOrEmpty() ? subDirs[ i ] : relativeDir + '/' + subDirs[ i ], files );
}

/*-------------------------------------------------------------------------*/

bool
CScratchDir::HasFileWithSuffix( const CORE::CString& relativeDir, const CORE::CString& suffix ) const
{
    CORE::CString::StringVector files;
    ListFiles( DiskPath( relativeDir ), CORE::CString::Empty, files );
    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].EndsWith( suffix ) )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

CReleaseSourceDir::CReleaseSourceDir( const CORE::CString& name )
    : m_dir( "Source" + name )
{
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CReleaseSourceDir::GetPrefix( void ) const
{
    return m_dir.GetRoot();
}

/*-------------------------------------------------------------------------*/

CScratchDir&
CReleaseSourceDir::Dir( void )
{
    return m_dir;
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSourceDir::Publish( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files,
                            CORE::CString* manifestSha256 )
{
    TReleaseComponentVector components;
    components.push_back( SReleaseComponent( "main", PATCHER::CReleaseComponent::OwnershipLauncher, files ) );
    return PublishComponents( product, channel, sequence, components, manifestSha256 );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSourceDir::PublishWithPack( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files,
                                    const CORE::CString& packPath, const CORE::CString& packVersion, const TPackDeltaSpecVector& deltas,
                                    CORE::CString* manifestSha256 )
{
    PATCHER::CReleaseManifest manifest;
    manifest.product = product;
    manifest.channel = channel;
    manifest.sequence = sequence;
    manifest.version = "1.0." + CORE::ToString( sequence );
    manifest.createdUtc = 1764000000000ULL + sequence;
    PATCHER::CReleaseComponent component;
    component.name = "main";
    component.ownership = PATCHER::CReleaseComponent::OwnershipLauncher;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( !m_dir.WriteFile( files[ i ].path, files[ i ].content ) )
            return false;
        PATCHER::CReleaseFileEntry entry;
        entry.path = files[ i ].path;
        entry.size = ByteLength( files[ i ].content );
        entry.sha256 = Sha256OfText( files[ i ].content );
        entry.merkleRoot = Sha256OfText( "merkle:" + files[ i ].content );
        entry.blob = entry.sha256;
        entry.encoding = PATCHER::CReleaseFileEntry::EncodingIdentity;
        entry.storedSize = entry.size;
        entry.executable = files[ i ].executable;
        component.files.push_back( entry );
    }
    PATCHER::CReleasePack pack;
    pack.target = packPath;
    pack.kind = PATCHER::CReleasePack::KindGupPack;
    pack.version = packVersion;
    for ( size_t d=0; d<deltas.size(); ++d )
    {
        PATCHER::CReleasePackDelta link;
        link.fromVersion = deltas[ d ].fromVersion;
        link.toVersion = deltas[ d ].toVersion;
        link.file.sha256 = Sha256OfText( deltas[ d ].content );
        link.file.blob = link.file.sha256;
        link.file.merkleRoot = Sha256OfText( "merkle:" + deltas[ d ].content );
        link.file.size = ByteLength( deltas[ d ].content );
        link.file.storedSize = link.file.size;
        link.file.encoding = PATCHER::CReleaseFileEntry::EncodingIdentity;
        link.file.path = PATCHER::CReleasePackDelta::MakeViewPath( link.file.blob );
        if ( !m_dir.WriteFile( link.file.path, deltas[ d ].content ) )
            return false;
        pack.deltas.push_back( link );
    }
    component.packs.push_back( pack );
    manifest.components.push_back( component );
    if ( !manifest.IsValid() )
        return false;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString documents = m_dir.GetRoot() + '/' + PATCHER::CProductUpdater::ReleaseDocumentDir;
    if ( !vfs.DirExists( documents ) && !vfs.CreateDir( documents ) )
        return false;
    CORE::CDynamicBuffer bytes;
    if ( !PATCHER::CVfsDocumentFile::ToBytes( manifest, JsonCodec, bytes ) )
        return false;
    const CORE::CString sha = PATCHER::CVfsDocumentFile::Sha256Hex( bytes );
    vfs.DeleteFile( documents + '/' + PATCHER::CProductUpdater::PointerFileName, true );
    if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::ManifestFileName, bytes ) )
        return false;
    PATCHER::CChannelPointer pointer;
    pointer.product = product;
    pointer.channel = channel;
    pointer.sequence = sequence;
    pointer.manifestSha256 = sha;
    PATCHER::CRepositoryLayout::GetManifestName( sequence, sha, pointer.manifestName );
    pointer.createdUtc = manifest.createdUtc;
    if ( !PATCHER::CVfsDocumentFile::StoreAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::PointerFileName, pointer, JsonCodec ) )
        return false;
    if ( GUCEF_NULL != manifestSha256 )
        *manifestSha256 = sha;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CReleaseSourceDir::Withdraw( void )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString documents = m_dir.GetRoot() + '/' + PATCHER::CProductUpdater::ReleaseDocumentDir;
    vfs.DeleteFile( documents + '/' + PATCHER::CProductUpdater::PointerFileName, true );
    vfs.DeleteFile( documents + '/' + PATCHER::CProductUpdater::ManifestFileName, true );
}

/*-------------------------------------------------------------------------*/

bool
CReleaseSourceDir::PublishComponents( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseComponentVector& components,
                                      CORE::CString* manifestSha256 )
{
    PATCHER::CReleaseManifest manifest;
    manifest.product = product;
    manifest.channel = channel;
    manifest.sequence = sequence;
    manifest.version = "1.0." + CORE::ToString( sequence );
    manifest.createdUtc = 1764000000000ULL + sequence;
    manifest.expiresUtc = 0;
    for ( size_t c=0; c<components.size(); ++c )
    {
        PATCHER::CReleaseComponent component;
        component.name = components[ c ].name;
        component.ownership = components[ c ].ownership;
        const TReleaseFileVector& files = components[ c ].files;
        for ( size_t i=0; i<files.size(); ++i )
        {
            if ( !m_dir.WriteFile( files[ i ].path, files[ i ].content ) )
                return false;
            PATCHER::CReleaseFileEntry entry;
            entry.path = files[ i ].path;
            entry.size = ByteLength( files[ i ].content );
            entry.sha256 = Sha256OfText( files[ i ].content );
            entry.merkleRoot = Sha256OfText( "merkle:" + files[ i ].content );
            entry.blob = entry.sha256;
            entry.encoding = PATCHER::CReleaseFileEntry::EncodingIdentity;
            entry.storedSize = entry.size;
            entry.executable = files[ i ].executable;
            component.files.push_back( entry );
        }
        manifest.components.push_back( component );
    }

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString documents = m_dir.GetRoot() + '/' + PATCHER::CProductUpdater::ReleaseDocumentDir;
    if ( !vfs.DirExists( documents ) && !vfs.CreateDir( documents ) )
        return false;
    CORE::CDynamicBuffer bytes;
    if ( !PATCHER::CVfsDocumentFile::ToBytes( manifest, JsonCodec, bytes ) )
        return false;
    const CORE::CString sha = PATCHER::CVfsDocumentFile::Sha256Hex( bytes );

    // the pointer first goes, then the manifest is replaced and the pointer written for it: a reader sees one release
    vfs.DeleteFile( documents + '/' + PATCHER::CProductUpdater::PointerFileName, true );
    if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::ManifestFileName, bytes ) )
        return false;
    PATCHER::CChannelPointer pointer;
    pointer.product = product;
    pointer.channel = channel;
    pointer.sequence = sequence;
    pointer.manifestSha256 = sha;
    PATCHER::CRepositoryLayout::GetManifestName( sequence, sha, pointer.manifestName );
    pointer.createdUtc = manifest.createdUtc;
    if ( !PATCHER::CVfsDocumentFile::StoreAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::PointerFileName, pointer, JsonCodec ) )
        return false;
    if ( GUCEF_NULL != manifestSha256 )
        *manifestSha256 = sha;
    return true;
}

/*-------------------------------------------------------------------------*/

CInstallDir::CInstallDir( const CORE::CString& name )
    : CScratchDir( "Install" + name )
{
}

/*-------------------------------------------------------------------------*/

CORE::CString
CInstallDir::ContentDir( void )
{
    return PATCHER::CApplyTransaction::CurrentDirName;
}

/*-------------------------------------------------------------------------*/

bool
CInstallDir::HasRelease( const TReleaseFileVector& files, CORE::CString& difference ) const
{
    CORE::CString::StringVector found;
    ListFiles( DiskPath( ContentDir() ), CORE::CString::Empty, found );
    if ( found.size() != files.size() )
    {
        difference = "the install has " + CORE::ToString( (UInt32) found.size() ) + " files instead of " + CORE::ToString( (UInt32) files.size() );
        return false;
    }
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CString content;
        if ( !ReadFile( ContentDir() + '/' + files[ i ].path, content ) )
        {
            difference = "the file \"" + files[ i ].path + "\" is missing";
            return false;
        }
        if ( content != files[ i ].content )
        {
            difference = "the file \"" + files[ i ].path + "\" holds \"" + content + "\" instead of \"" + files[ i ].content + "\"";
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

PATCHER::CInstallState
CInstallDir::LoadState( void ) const
{
    PATCHER::CInstallStateStore store( GetRoot(), JsonCodec );
    PATCHER::CInstallState state;
    PATCHER::CInstallStateStore::TLoadSource source = PATCHER::CInstallStateStore::LOADED_NONE;
    store.Load( state, source );
    return state;
}

/*-------------------------------------------------------------------------*/

CFakeServiceControl::CFakeServiceControl( void )
    : CORE::CIServiceControl()
    , m_calls()
    , m_running()
    , m_stopFails()
    , m_startFailures()
    , m_mainPids()
    , m_startFiles()
    , m_callDelayMs( 0 )
    , m_lock()
{
}

/*-------------------------------------------------------------------------*/

CFakeServiceControl::~CFakeServiceControl()
{
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::Record( const CORE::CString& call )
{
    m_calls.push_back( call );
}

/*-------------------------------------------------------------------------*/

bool
CFakeServiceControl::GetState( const CORE::CString& serviceName, TServiceState& state )
{
    MT::CScopeMutex lock( m_lock );
    Record( "state:" + serviceName );
    state = m_running.find( serviceName ) != m_running.end() ? SERVICESTATE_RUNNING : SERVICESTATE_STOPPED;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFakeServiceControl::GetMainProcessId( const CORE::CString& serviceName, CORE::TProcessId& processId )
{
    MT::CScopeMutex lock( m_lock );
    Record( "pid:" + serviceName );
    GUCEF::map< CORE::CString, CORE::TProcessId >::const_iterator i = m_mainPids.find( serviceName );
    if ( i == m_mainPids.end() )
        return false;
    processId = (*i).second;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFakeServiceControl::Start( const CORE::CString& serviceName, UInt32 timeoutInMs )
{
    UInt32 delay = 0;
    CORE::CString file;
    bool ok = true;
    {
        MT::CScopeMutex lock( m_lock );
        Record( "start:" + serviceName );
        delay = m_callDelayMs;
        UInt32& failures = m_startFailures[ serviceName ];
        if ( failures > 0 )
        {
            --failures;
            ok = false;
        }
        else
        {
            m_running.insert( serviceName );
            CORE::CString::StringMap::const_iterator f = m_startFiles.find( serviceName );
            if ( f != m_startFiles.end() )
                file = (*f).second;
        }
    }
    if ( delay > 0 )
        MT::PrecisionDelay( delay );
    if ( !file.IsNULLOrEmpty() )
    {
        // the service says it is healthy once it runs: a health file newer than the start
        MT::PrecisionDelay( 5 );
        CORE::CreateDirs( CORE::StripFilename( file ) );
        CORE::CFileAccess access;
        if ( access.Open( file, "wb" ) )
        {
            access.Write( "ok", 1, 2 );
            access.Close();
        }
    }
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
CFakeServiceControl::Stop( const CORE::CString& serviceName, UInt32 timeoutInMs )
{
    UInt32 delay = 0;
    bool ok = true;
    {
        MT::CScopeMutex lock( m_lock );
        Record( "stop:" + serviceName );
        delay = m_callDelayMs;
        if ( m_stopFails.find( serviceName ) != m_stopFails.end() )
        {
            // fails while its main process runs; a process that is gone has no image any more
            GUCEF::map< CORE::CString, CORE::TProcessId >::const_iterator i = m_mainPids.find( serviceName );
            CORE::CString image;
            if ( i == m_mainPids.end() || CORE::GetExeImagePathForProcessId( (*i).second, image ) )
                ok = false;
        }
        if ( ok )
            m_running.erase( serviceName );
    }
    if ( delay > 0 )
        MT::PrecisionDelay( delay );
    return ok;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeServiceControl::Calls( void ) const
{
    MT::CScopeMutex lock( m_lock );
    CORE::CString text;
    for ( size_t i=0; i<m_calls.size(); ++i )
        text += ( 0 == i ? "" : "," ) + m_calls[ i ];
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CFakeServiceControl::StopsAndStarts( void ) const
{
    MT::CScopeMutex lock( m_lock );
    CORE::CString text;
    for ( size_t i=0; i<m_calls.size(); ++i )
    {
        if ( !m_calls[ i ].StartsWith( "stop:" ) && !m_calls[ i ].StartsWith( "start:" ) )
            continue;
        text += ( text.IsNULLOrEmpty() ? "" : "," ) + m_calls[ i ];
    }
    return text;
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::ClearCalls( void )
{
    MT::CScopeMutex lock( m_lock );
    m_calls.clear();
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::SetStopFails( const CORE::CString& serviceName, bool fails )
{
    MT::CScopeMutex lock( m_lock );
    if ( fails )
        m_stopFails.insert( serviceName );
    else
        m_stopFails.erase( serviceName );
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::FailNextStarts( const CORE::CString& serviceName, UInt32 count )
{
    MT::CScopeMutex lock( m_lock );
    m_startFailures[ serviceName ] = count;
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::SetMainProcessId( const CORE::CString& serviceName, CORE::TProcessId pid )
{
    MT::CScopeMutex lock( m_lock );
    m_mainPids[ serviceName ] = pid;
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::SetStartWritesFile( const CORE::CString& serviceName, const CORE::CString& diskPath )
{
    MT::CScopeMutex lock( m_lock );
    m_startFiles[ serviceName ] = diskPath;
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::SetRunning( const CORE::CString& serviceName, bool running )
{
    MT::CScopeMutex lock( m_lock );
    if ( running )
        m_running.insert( serviceName );
    else
        m_running.erase( serviceName );
}

/*-------------------------------------------------------------------------*/

bool
CFakeServiceControl::IsRunning( const CORE::CString& serviceName ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_running.find( serviceName ) != m_running.end();
}

/*-------------------------------------------------------------------------*/

void
CFakeServiceControl::SetCallDelayMs( UInt32 delayMs )
{
    MT::CScopeMutex lock( m_lock );
    m_callDelayMs = delayMs;
}

/*-------------------------------------------------------------------------*/

CScriptedProbeFactory::CScriptedProbeFactory( void )
    : PRODMAN::IUpdateHealthProbeFactory()
    , m_unhealthy()
    , m_created( 0 )
    , m_destroyed( 0 )
    , m_lock()
{
}

/*-------------------------------------------------------------------------*/

CScriptedProbeFactory::~CScriptedProbeFactory()
{
}

/*-------------------------------------------------------------------------*/

void
CScriptedProbeFactory::SetUnhealthy( const CORE::CString& targetId, bool unhealthy )
{
    MT::CScopeMutex lock( m_lock );
    if ( unhealthy )
        m_unhealthy.insert( targetId );
    else
        m_unhealthy.erase( targetId );
}

/*-------------------------------------------------------------------------*/

PATCHER::IUpdateHealthProbe*
CScriptedProbeFactory::CreateHealthProbe( const PRODMAN::CUpdateTargetSettings& target, UInt64 applyStartUtcMs, CORE::CString& error )
{
    MT::CScopeMutex lock( m_lock );
    ++m_created;
    const bool unhealthy = m_unhealthy.find( target.id ) != m_unhealthy.end();
    return GUCEF_NEW CScriptedProbe( unhealthy ? PATCHER::IUpdateHealthProbe::HEALTH_UNHEALTHY : PATCHER::IUpdateHealthProbe::HEALTH_HEALTHY );
}

/*-------------------------------------------------------------------------*/

void
CScriptedProbeFactory::DestroyHealthProbe( PATCHER::IUpdateHealthProbe* probe )
{
    MT::CScopeMutex lock( m_lock );
    ++m_destroyed;
    GUCEF_DELETE probe;
}

/*-------------------------------------------------------------------------*/

UInt32
CScriptedProbeFactory::GetCreated( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_created;
}

/*-------------------------------------------------------------------------*/

UInt32
CScriptedProbeFactory::GetDestroyed( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_destroyed;
}

/*-------------------------------------------------------------------------*/

bool
CSlowReadHook::OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes )
{
    {
        MT::CScopeMutex lock( m_lock );
        ++m_reads;
    }
    MT::PrecisionDelay( m_delayMs );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CSlowReadHook::GetReads( void ) const
{
    MT::CScopeMutex lock( m_lock );
    return m_reads;
}

/*-------------------------------------------------------------------------*/

PRODMAN::CUpdateTargetSettings
MakeTarget( const CORE::CString& id                  ,
            const CORE::CString& product             ,
            const CInstallDir& install               ,
            const CReleaseSourceDir& source          ,
            PRODMAN::CUpdateTargetSettings::TTargetKind kind )
{
    PRODMAN::CUpdateTargetSettings settings;
    settings.id = id;
    settings.product = product;
    settings.channel = "stable";
    settings.installRoot = install.GetRoot();
    settings.sources.push_back( source.GetPrefix() );
    settings.kind = kind;
    settings.serviceName = "svc-" + id;
    settings.gracefulStopTimeoutMs = 2000;
    settings.forcedStopWaitMs = 5000;
    settings.startTimeoutMs = 2000;
    settings.healthType = PRODMAN::CUpdateTargetSettings::HEALTHTYPE_NONE;
    settings.healthTimeoutMs = 5000;
    settings.applyMode = PATCHER::CApplyJournal::MODE_SIDE_BY_SIDE;
    settings.policy = PRODMAN::CUpdateTargetSettings::UPDATEPOLICY_AUTOMATIC;
    settings.engine.cpuThreadPoolName = "prodman.test.cpu";
    settings.engine.ioThreadPoolName = "prodman.test.io";
    settings.engine.jobThreadPoolName = "prodman.test.job";
    settings.engine.freeSpaceMarginBytes = 0;
    settings.engine.retryPolicy.SetMaxAttempts( 2 );
    settings.engine.retryPolicy.SetBackoffInitialMs( 2 );
    settings.engine.retryPolicy.SetBackoffMaxMs( 5 );
    settings.engine.healthPollIntervalMs = 1;
    settings.engine.documentCodec = JsonCodec;
    return settings;
}

/*-------------------------------------------------------------------------*/

bool
CCoordinatorIdle::IsMet( void )
{
    if ( m_coordinator.GetPendingRequestCount() > 0 )
        return false;
    for ( UInt32 i=0; i<m_coordinator.GetTargetCount(); ++i )
        if ( m_coordinator.GetTarget( i )->IsBusy() )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

static UInt64
MonotonicNowMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

bool
PumpTargetUntil( CORE::PulseGeneratorPtr pulse, PRODMAN::CUpdateTarget& target, CCondition& condition, UInt32 timeoutMs, UInt64 fixedNowUtcMs )
{
    const UInt64 end = MonotonicNowMs() + timeoutMs;
    for ( ;; )
    {
        pulse->ForceDirectPulse();
        target.Update( 0 != fixedNowUtcMs ? fixedNowUtcMs : NowUtcMs() );
        if ( condition.IsMet() )
            return true;
        if ( MonotonicNowMs() > end )
            return false;
        MT::PrecisionDelay( 2 );
    }
}

/*-------------------------------------------------------------------------*/

bool
PumpCoordinatorUntil( CORE::PulseGeneratorPtr pulse, PRODMAN::CUpdateCoordinator& coordinator, CCondition& condition, UInt32 timeoutMs, UInt64 fixedNowUtcMs )
{
    const UInt64 end = MonotonicNowMs() + timeoutMs;
    for ( ;; )
    {
        pulse->ForceDirectPulse();
        coordinator.Update( 0 != fixedNowUtcMs ? fixedNowUtcMs : NowUtcMs() );
        if ( condition.IsMet() )
            return true;
        if ( MonotonicNowMs() > end )
            return false;
        MT::PrecisionDelay( 2 );
    }
}

/*-------------------------------------------------------------------------*/

void
PumpCoordinatorFor( CORE::PulseGeneratorPtr pulse, PRODMAN::CUpdateCoordinator& coordinator, UInt32 milliseconds, UInt64 fixedNowUtcMs )
{
    const UInt64 end = MonotonicNowMs() + milliseconds;
    do
    {
        pulse->ForceDirectPulse();
        coordinator.Update( 0 != fixedNowUtcMs ? fixedNowUtcMs : NowUtcMs() );
        MT::PrecisionDelay( 2 );
    }
    while ( MonotonicNowMs() < end );
}

/*-------------------------------------------------------------------------*/

void
GetSleeperCommand( CORE::CString& exe, CORE::CProcess::TStringVector& args )
{
    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_MSWIN )
    exe = "ping";
    args.push_back( "-n" );
    args.push_back( "60" );
    args.push_back( "127.0.0.1" );
    #else
    exe = "sleep";
    args.push_back( "60" );
    #endif
}

/*-------------------------------------------------------------------------*/

} /* namespace UpdateTest */

/*-------------------------------------------------------------------------*/
