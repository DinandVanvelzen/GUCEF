/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
 *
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

#ifndef GUCEF_PATCHER_CRELEASECOMPONENT_H
#include "gucefPATCHER_CReleaseComponent.h"
#define GUCEF_PATCHER_CRELEASECOMPONENT_H
#endif /* GUCEF_PATCHER_CRELEASECOMPONENT_H ? */

#ifndef GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#include "gucefPRODMAN_CLaunchDescriptor.h"
#define GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H
#endif /* GUCEF_PRODMAN_CLAUNCHDESCRIPTOR_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#include "Launcher_TestRig.h"
#ifndef GUCEF_DRN_CDRNCRYPTO_H
#include "gucefDRN_CDRNCrypto.h"
#define GUCEF_DRN_CDRNCRYPTO_H
#endif /* GUCEF_DRN_CDRNCRYPTO_H ? */

#ifndef GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#include "gucefPATCHER_CSignedDocument.h"
#define GUCEF_PATCHER_CSIGNEDDOCUMENT_H
#endif /* GUCEF_PATCHER_CSIGNEDDOCUMENT_H ? */

#ifndef GUCEF_PRODMAN_CCONTENTPACK_H
#include "gucefPRODMAN_CContentPack.h"
#define GUCEF_PRODMAN_CCONTENTPACK_H
#endif /* GUCEF_PRODMAN_CCONTENTPACK_H ? */

#ifndef GUCEF_PRODMAN_CNEWSITEM_H
#include "gucefPRODMAN_CNewsItem.h"
#define GUCEF_PRODMAN_CNEWSITEM_H
#endif /* GUCEF_PRODMAN_CNEWSITEM_H ? */

#ifndef GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#include "gucefPRODMAN_CProductCatalogue.h"
#define GUCEF_PRODMAN_CPRODUCTCATALOGUE_H
#endif /* GUCEF_PRODMAN_CPRODUCTCATALOGUE_H ? */

#include "Launcher_CLauncherShots.h"


/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace LauncherRig {

static const char* const JsonCodec = "json";

/*-------------------------------------------------------------------------*/

static UInt32
ByteLength( const CORE::CString& text )
{
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

static bool
IsCodecAvailable( const char* codecName )
{
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
    return CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryLookup( codecName, codec, false ) && !codec.IsNULL();
}

/*-------------------------------------------------------------------------*/

static bool
LoadPlugin( const CORE::CString& pluginName )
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
        LoadPlugin( "dstorepluginJSONPARSER" );
    if ( !IsCodecAvailable( JsonCodec ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "LauncherRig: dstorepluginJSONPARSER is not available, the end to end tests are skipped" );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

UInt64
NowUtcMs( void )
{
    return CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
}

/*-------------------------------------------------------------------------*/

UInt64
MonotonicMs( void )
{
    return CORE::CSystemMonotonicClock::Instance().GetMonotonicTimeInMs();
}

/*-------------------------------------------------------------------------*/

static CORE::CString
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
    files.push_back( CReleaseFile( "run.sh", "#!/bin/sh\necho release " + seq + "\n", true ) );
    files.push_back( CReleaseFile( "data/config.txt", "configuration of release " + seq ) );
    for ( UInt32 i=0; i<extraFiles; ++i )
    {
        CORE::CString content = "release " + seq + " file " + CORE::ToString( i ) + " ";
        while ( ByteLength( content ) < extraFileSize )
            content += "0123456789abcdefghijklmnopqrstuvwxyz";
        files.push_back( CReleaseFile( "payload/file" + CORE::ToString( i ) + ".bin", content ) );
    }
    return files;
}

/*-------------------------------------------------------------------------*/

CScratchDir::CScratchDir( const CORE::CString& name )
    : m_dir( "Launcher_TestApp_" + name )
    , m_archiveName( TESTFW::UniqueTestName( "PmGuiTestDir" ) )
    , m_root( TESTFW::UniqueTestName( "pmguitest" ) )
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
CScratchDir::FileExists( const CORE::CString& relativePath ) const
{
    return CORE::FileExists( DiskPath( relativePath ) );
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

bool
CReleaseSourceDir::Publish( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files, const TReleaseFileVector* storeOwnedFiles )
{
    PATCHER::CReleaseManifest manifest;
    manifest.product = product;
    manifest.channel = channel;
    manifest.sequence = sequence;
    manifest.version = "1.0." + CORE::ToString( sequence );
    manifest.createdUtc = 1764000000000ULL + sequence;
    manifest.expiresUtc = 0;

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
    manifest.components.push_back( component );

    // the files the store owns are a component of their own: the engine of the launcher leaves it out in a store-managed install
    if ( GUCEF_NULL != storeOwnedFiles )
    {
        PATCHER::CReleaseComponent storeComponent;
        storeComponent.name = "base";
        storeComponent.ownership = PATCHER::CReleaseComponent::OwnershipStore;
        for ( size_t i=0; i<storeOwnedFiles->size(); ++i )
        {
            const CReleaseFile& file = (*storeOwnedFiles)[ i ];
            if ( !m_dir.WriteFile( file.path, file.content ) )
                return false;
            PATCHER::CReleaseFileEntry entry;
            entry.path = file.path;
            entry.size = ByteLength( file.content );
            entry.sha256 = Sha256OfText( file.content );
            entry.merkleRoot = Sha256OfText( "merkle:" + file.content );
            entry.blob = entry.sha256;
            entry.encoding = PATCHER::CReleaseFileEntry::EncodingIdentity;
            entry.storedSize = entry.size;
            entry.executable = file.executable;
            storeComponent.files.push_back( entry );
        }
        manifest.components.push_back( storeComponent );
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
    return PATCHER::CVfsDocumentFile::StoreAtomically( vfs, documents + '/' + PATCHER::CProductUpdater::PointerFileName, pointer, JsonCodec );
}

/*-------------------------------------------------------------------------*/

bool
CSlowReadHook::OnSourceRead( const CORE::CString& sourcePrefix, const CORE::CString& path, UInt64 offset, UInt32 bytes )
{
    MT::PrecisionDelay( m_delayMs );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CFakeRunningProbe::SetRunning( const CORE::CString& productId, bool running )
{
    MT::CScopeMutex lock( m_lock );
    m_running[ productId ] = running;
}

/*-------------------------------------------------------------------------*/

bool
CFakeRunningProbe::IsRunning( const PRODMAN::CProductDefinition& product, const PRODMAN::CInstalledProduct& install )
{
    MT::CScopeMutex lock( m_lock );
    GUCEF::map< CORE::CString, bool >::const_iterator i = m_running.find( product.GetId() );
    return i != m_running.end() && (*i).second;
}

/*-------------------------------------------------------------------------*/

bool
PrepareLauncherCodecs( CORE::CString& missing )
{
    // the plugins load once; what is not there stays missing for every later call
    static bool prepared = false;
    static CORE::CString notFound;
    if ( !prepared )
    {
        prepared = true;
        VFS::CVfsGlobal::Instance();
        static const char* const plugins[] = { "dstorepluginJSONPARSER", "codecspluginMONOCYPHER", "codecspluginZLIB", "imgpluginFreeImage", "fontpluginFREETYPE" };
        for ( UInt32 i=0; i<sizeof( plugins ) / sizeof( plugins[ 0 ] ); ++i )
        {
            if ( !LoadPlugin( plugins[ i ] ) )
            {
                if ( !notFound.IsNULLOrEmpty() )
                    notFound += ", ";
                notFound += plugins[ i ];
            }
        }
    }
    missing = notFound;
    return IsCodecAvailable( JsonCodec );
}

/*-------------------------------------------------------------------------*/

CTestKey::CTestKey( UInt8 fill )
    : m_publicKeyHex()
{
    for ( UInt32 i=0; i<sizeof( m_seed ); ++i )
        m_seed[ i ] = (UInt8) ( fill + i * 7 );
    UInt8 publicKey[ PATCHER::CTrustedKeySet::PublicKeySize ];
    memset( publicKey, 0, sizeof( publicKey ) );
    if ( DRN::CDRNCrypto::GetSignaturePublicKey( m_seed, publicKey ) )
        m_publicKeyHex = CORE::ConvertBytesToLowerHexString( publicKey, sizeof( publicKey ) );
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

bool
WriteSignedDocument( const CORE::CString& vfsPath, const CORE::CIDataNodeSerializable& document, PATCHER::CSignedDocument::TDocumentKind kind, const CTestKey* key )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CDynamicBuffer bytes;
    if ( !PATCHER::CVfsDocumentFile::ToBytes( document, JsonCodec, bytes ) )
        return false;
    if ( GUCEF_NULL != key )
    {
        PATCHER::CSignedDocument signedDocument;
        signedDocument.SetDocument( bytes );
        CORE::CDynamicBuffer signatureFile;
        if ( !signedDocument.Sign( kind, key->GetSeed() ) || !signedDocument.SerializeSignatureFile( signatureFile ) )
            return false;
        if ( !PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, vfsPath + PATCHER::CRepositoryLayout::SignatureSuffix, signatureFile ) )
            return false;
    }
    return PATCHER::CVfsDocumentFile::StoreBytesAtomically( vfs, vfsPath, bytes );
}

/*-------------------------------------------------------------------------*/

CFakeStoreIntegration::CFakeStoreIntegration( const CORE::CString& storeId, const CORE::CString& markerFile )
    : PRODMAN::CIStoreIntegration()
    , id( storeId )
    , marker( markerFile )
    , owned()
    , detects( 0 )
{
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CFakeStoreIntegration::GetStoreId( void ) const
{
    return id;
}

/*-------------------------------------------------------------------------*/

bool
CFakeStoreIntegration::Detect( const PRODMAN::CProductDefinition& product, const PRODMAN::CStoreInstallContext& install, PRODMAN::CStoreDetection& result )
{
    ++detects;
    result = PRODMAN::CStoreDetection();
    result.SetStoreId( id );
    bool marked = false;
    if ( !install.GetInstallRoot().IsNULLOrEmpty() )
        marked = VFS::CVfsGlobal::Instance()->GetVfs().FileExists( install.GetInstallRoot() + "/" + marker );
    if ( !marked && !install.GetNativeInstallRoot().IsNULLOrEmpty() )
        marked = CORE::FileExists( CORE::CombinePath( install.GetNativeInstallRoot(), marker ) );
    result.SetManaged( marked );
    result.SetOwnedComponents( owned );
    result.SetDetail( marked ? "the marker of the store is in the install" : "no marker of the store" );
    return marked;
}

/*-------------------------------------------------------------------------*/

void
CFakeStoreIntegration::GetOwnedComponents( const PRODMAN::CProductDefinition& product, CORE::CString::StringVector& components ) const
{
    components = owned;
}

/*-------------------------------------------------------------------------*/

bool
CFakeStoreIntegration::GetLaunchPlan( const PRODMAN::CProductDefinition& product, const PRODMAN::CStoreInstallContext& install, const PRODMAN::CStoreDetection& detection, PRODMAN::CStoreLaunchPlan& plan )
{
    plan = PRODMAN::CStoreLaunchPlan();
    plan.SetKind( PRODMAN::CStoreLaunchPlan::KindDirect );
    plan.SetDetail( "the plan of the fake store" );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CFakeStoreIntegration::GetStoreInfo( PRODMAN::CStoreInfo& info )
{
    info = PRODMAN::CStoreInfo();
    info.SetStoreId( id );
    info.SetDisplayName( "Fake Store" );
    info.SetUserName( "tester" );
    info.SetRunning( true );
    return true;
}

/*-------------------------------------------------------------------------*/

const char* const CLauncherEnv::ArtMountPath = "tart-launcher";

/*-------------------------------------------------------------------------*/

CLauncherEnv::CLauncherEnv( const CORE::CString& name )
    : data( "LeData" + name )
    , installs( "LeInst" + name )
    , art( "LeArt" + name )
    , catalogueDir( "LeCat" + name )
    , instances( "LeInstances" + name )
    , source( "LeSrcA" + name )
    , dlcSource( "LeSrcB" + name )
    , harborSource( "LeSrcC" + name )
    , key( 11 )
    , storeId()
{
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherEnv::GetCataloguePath( void ) const
{
    return catalogueDir.GetRoot() + "/catalogue.json";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherEnv::GetPackPath( void ) const
{
    return art.GetRoot() + "/launcher-content.json";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLauncherEnv::DataPath( const CORE::CString& relativePath ) const
{
    return data.DiskPath( relativePath );
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductCatalogue
CLauncherEnv::MakeCatalogue( UInt64 sequence, bool withHarbor ) const
{
    PRODMAN::TProductDefinitionVector products;
    const UInt32 count = withHarbor ? 3 : 2;
    static const char* const ids[] = { "nebula-run", "nebula-run-frontier", "iron-harbor" };
    static const char* const names[] = { "Nebula Run", "Nebula Run: Frontier", "Iron Harbor" };
    for ( UInt32 i=0; i<count; ++i )
    {
        PRODMAN::CProductDefinition product;
        product.SetId( ids[ i ] );
        product.SetName( names[ i ] );
        product.SetDescription( CORE::CString( "The product " ) + names[ i ] );
        product.SetInfoUrl( "https://example.org/notes/" + CORE::CString( ids[ i ] ) );
        if ( 1 == i )
        {
            product.SetType( PRODMAN::CProductDefinition::PRODUCTTYPE_EXPANSION );
            product.SetParent( "nebula-run" );
        }
        if ( 0 == i || 2 == i )
        {
            // "iron-harbor" has a program that is not in its release: starting it fails
            PRODMAN::CLaunchDescriptor launch;
            launch.executable = 0 == i ? "run.sh" : "bad.sh";
            product.SetLaunch( launch );
        }
        if ( 0 == i && !storeId.IsNULLOrEmpty() )
        {
            PRODMAN::CProductStoreEntry entry;
            entry.SetStoreId( storeId );
            entry.SetApplicationId( "app-" + CORE::CString( ids[ i ] ) );
            product.AddStore( entry );
        }
        product.AddChannel( PRODMAN::CProductCatalogueChannel( "stable", "Stable", true ) );
        PRODMAN::CProductRepositoryRef repository;
        repository.SetId( "main" );
        repository.SetSource( 0 == i ? source.GetPrefix() : ( 1 == i ? dlcSource.GetPrefix() : harborSource.GetPrefix() ) );
        product.AddRepository( repository );
        products.push_back( product );
    }
    PRODMAN::CProductCatalogue catalogue;
    catalogue.SetName( "Test Publisher" );
    catalogue.SetSequence( sequence );
    catalogue.SetCreatedUtc( 1764000000000ULL );
    for ( size_t i=0; i<products.size(); ++i )
        catalogue.AddProduct( products[ i ] );
    return catalogue;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEnv::PublishReleases( UInt64 sequence, UInt32 extraFiles, UInt32 extraFileSize )
{
    return source.Publish( "nebula-run", "stable", sequence, MakeReleaseFiles( sequence, extraFiles, extraFileSize ) ) &&
           dlcSource.Publish( "nebula-run-frontier", "stable", sequence, MakeReleaseFiles( sequence ) ) &&
           harborSource.Publish( "iron-harbor", "stable", sequence, MakeReleaseFiles( sequence ) );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEnv::PublishCatalogue( UInt64 sequence, bool withHarbor )
{
    return WriteSignedDocument( GetCataloguePath(), MakeCatalogue( sequence, withHarbor ), PATCHER::CSignedDocument::DOCUMENTKIND_CATALOGUE, &key );
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEnv::WriteArt( void )
{
    CORE::CString problem;
    if ( !LAUNCHER::CLauncherShots::WriteArt( VFS::CVfsGlobal::Instance()->GetVfs(), art.GetRoot(), problem ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "LauncherRig: The art cannot be written: " << problem );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLauncherEnv::PublishPack( UInt64 sequence, UInt32 variant, bool news )
{
    PRODMAN::CContentPack pack;
    pack.SetSchemaVersion( 1 );
    pack.SetSequence( sequence );
    pack.SetCreatedUtc( 1764000000000ULL + sequence );
    PRODMAN::CContentProductArt::TVector arts;
    LAUNCHER::CLauncherShots::MakeProductArt( arts );
    for ( size_t i=0; i<arts.size(); ++i )
    {
        if ( 1 == variant && arts[ i ].GetProductId() == "nebula-run" )
        {
            // the art of another product and another accent: what a refresh of the pack changes in the window
            arts[ i ].SetAccentColour( "#3AA0E0" );
            PRODMAN::CContentHeroImage::TVector heroes = arts[ i ].GetHeroes();
            for ( size_t h=0; h<heroes.size(); ++h )
                heroes[ h ].SetPath( CORE::CString( "iron-harbor" ) + ( 0 == h ? "/hero-16x9.png" : "/hero-21x9.png" ) );
            arts[ i ].SetHeroes( heroes );
        }
        pack.AddProductArt( arts[ i ] );
    }
    if ( news )
    {
        LAUNCHER::CLauncherShots shots;
        shots.Prepare( "product-list" );
        const PRODMAN::CResolvedNewsItem::TVector& items = shots.GetNews();
        for ( size_t i=0; i<items.size(); ++i )
        {
            PRODMAN::CNewsItem item;
            item.SetId( items[ i ].GetId() );
            PRODMAN::CLocalizedText title;
            title.SetDefaultText( items[ i ].GetTitle() );
            item.SetTitle( title );
            PRODMAN::CLocalizedText body;
            body.SetDefaultText( items[ i ].GetBody() );
            item.SetBody( body );
            item.SetImagePath( items[ i ].GetImagePath() );
            item.SetPriority( items[ i ].GetPriority() );
            PRODMAN::CNewsAction action;
            action.SetKind( items[ i ].GetActionKind() );
            action.SetTarget( items[ i ].GetActionTarget() );
            item.SetAction( action );
            pack.AddNewsItem( item );
        }
    }
    return WriteSignedDocument( GetPackPath(), pack, PATCHER::CSignedDocument::DOCUMENTKIND_CONTENT, &key );
}

/*-------------------------------------------------------------------------*/

LAUNCHER::CLauncherSettings
CLauncherEnv::MakeSettings( void ) const
{
    LAUNCHER::CLauncherSettings settings;
    settings.SetGuiDriver( "Null" );
    settings.SetWindowSize( 1280, 720 );
    settings.SetDataDirectory( data.DiskPath() );
    settings.SetInstallBase( installs.DiskPath() );
    settings.SetCatalogueProvider( "signed" );
    settings.SetCatalogueLocation( GetCataloguePath() );
    settings.SetArtMount( ArtMountPath );
    settings.SetArtDirectory( art.DiskPath() );
    settings.SetPackFile( "launcher-content.json" );
    settings.SetBundledPackPath( CORE::CString::Empty );
    settings.SetLangFolder( CORE::CString::Empty );
    settings.SetSelfUpdateEnabled( false );
    settings.SetDefaultUpdatePolicy( "manual" );
    settings.SetCheckIntervalMinutes( 60 );
    settings.AddTrustedKey( key.GetPublicKeyHex(), 0, 0 );
    return settings;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace LauncherRig */

/*-------------------------------------------------------------------------*/
