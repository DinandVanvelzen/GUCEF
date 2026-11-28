/*
 *  gucefPRODMANGUI_TestApp: GUCEF test application for the gucefPRODMANGUI module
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

#include "TestPmGuiRig.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace PmRig {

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
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_CRITICAL, "PmRig: dstorepluginJSONPARSER is not available, the end to end tests are skipped" );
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
    : m_dir( "gucefPRODMANGUI_TestApp_" + name )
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
CReleaseSourceDir::Publish( const CORE::CString& product, const CORE::CString& channel, UInt64 sequence, const TReleaseFileVector& files )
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

CProductRig::CProductRig( const CORE::CString& name )
    : pulse( CORE::CPulseGenerator::CreateSharedObj() )
    , app( "PrApp" + name )
    , installs( "PrInst" + name )
    , content( "PrCont" + name )
    , source( "PrSrc" + name )
    , dlcSource( "PrDlc" + name )
    , otherSource( "PrOth" + name )
    , running()
    , stores()
    , entitlements()
    , feeds()
    , selectors( "static" )
    , telemetry( "null" )
    , catalogueProviders( "signed" )
    , installed( GUCEF_NULL )
    , coordinator( GUCEF_NULL )
    , manager( GUCEF_NULL )
    , m_registryPath( app.GetRoot() + "/installed.json" )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    stores.RegisterProvider( PRODMAN::CStoreIntegrationRegistry::DirectStoreId, PRODMAN::CStoreIntegrationPtr( new PRODMAN::CDirectStoreIntegration() ) );
    entitlements.RegisterProvider( "null", PRODMAN::CEntitlementProviderPtr( new PRODMAN::CNullEntitlementProvider() ) );
    selectors.RegisterProvider( "static", PRODMAN::CRepositorySelectorPtr( new PRODMAN::CStaticRepositorySelector() ) );
    telemetry.RegisterProvider( "null", PRODMAN::CUpdateTelemetrySinkPtr( new PRODMAN::CNullUpdateTelemetrySink() ) );
    catalogueProviders.RegisterProvider( "signed", PRODMAN::CProductCatalogueProviderPtr( new PRODMAN::CSignedCatalogueProvider( vfs ) ) );

    installed = GUCEF_NEW PRODMAN::CInstalledProducts( vfs, m_registryPath, pulse );
    coordinator = GUCEF_NEW PRODMAN::CUpdateCoordinator( pulse, GUCEF_NULL, GUCEF_NULL );
    manager = GUCEF_NEW PRODMAN::CProductManager( vfs, pulse );
    manager->SetInstalledProducts( installed );
    manager->SetCoordinator( coordinator );
    manager->SetInstallBase( installs.GetRoot() );
    manager->SetContentBase( content.GetRoot() );
    manager->SetRunningProbe( &running );
    manager->SetStoreIntegrations( &stores );
    manager->SetEntitlementProviders( &entitlements );
    manager->SetContentFeeds( &feeds );
    manager->SetRepositorySelectors( &selectors );
    manager->SetTelemetrySinks( &telemetry );
    manager->SetCatalogueProviders( &catalogueProviders );

    PRODMAN::CUpdateTargetSettings settings;
    settings.kind = PRODMAN::CUpdateTargetSettings::TARGETKIND_NONE;
    settings.applyMode = PATCHER::CApplyJournal::MODE_IN_PLACE;
    settings.engine.cpuThreadPoolName = "prodmangui.test.cpu";
    settings.engine.ioThreadPoolName = "prodmangui.test.io";
    settings.engine.jobThreadPoolName = "prodmangui.test.job";
    settings.engine.freeSpaceMarginBytes = 0;
    settings.engine.retryPolicy.SetMaxAttempts( 2 );
    settings.engine.retryPolicy.SetBackoffInitialMs( 2 );
    settings.engine.retryPolicy.SetBackoffMaxMs( 5 );
    settings.engine.healthPollIntervalMs = 1;
    settings.engine.documentCodec = JsonCodec;
    manager->SetTargetDefaults( settings );
    manager->SetRetryBackoff( 20, 100 );
    manager->SetSweepIntervalMs( 2 );
    manager->SetCheckIntervalMs( 100000 );
    manager->SetRunningCheckIntervalMs( 5 );
}

/*-------------------------------------------------------------------------*/

CProductRig::~CProductRig()
{
    Teardown();
}

/*-------------------------------------------------------------------------*/

void
CProductRig::Teardown( void )
{
    if ( GUCEF_NULL != coordinator )
        coordinator->Shutdown( 5000 );
    GUCEF_DELETE manager;
    manager = GUCEF_NULL;
    GUCEF_DELETE coordinator;
    coordinator = GUCEF_NULL;
    GUCEF_DELETE installed;
    installed = GUCEF_NULL;
    pulse->ForceDirectPulse();
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductCatalogue
CProductRig::MakeCatalogue( UInt64 sequence ) const
{
    PRODMAN::TProductDefinitionVector products;
    static const char* const ids[] = { "mygame", "mygame-dlc", "other" };
    static const char* const names[] = { "My Game", "My Game Expansion", "Other Game" };
    for ( UInt32 i=0; i<3; ++i )
    {
        PRODMAN::CProductDefinition product;
        product.SetId( ids[ i ] );
        product.SetName( names[ i ] );
        product.SetDescription( CORE::CString( "The product " ) + names[ i ] );
        if ( 1 == i )
        {
            product.SetType( PRODMAN::CProductDefinition::PRODUCTTYPE_EXPANSION );
            product.SetParent( "mygame" );
        }
        if ( 0 == i || 2 == i )
        {
            // "other" has a launch plan whose program is a file that cannot run: starting it fails
            PRODMAN::CLaunchDescriptor launch;
            launch.executable = 0 == i ? "run.sh" : "bad.sh";
            product.SetLaunch( launch );
        }
        product.AddChannel( PRODMAN::CProductCatalogueChannel( "stable", "Stable", true ) );
        PRODMAN::CProductRepositoryRef repository;
        repository.SetId( "main" );
        repository.SetSource( 0 == i ? source.GetPrefix() : ( 1 == i ? dlcSource.GetPrefix() : otherSource.GetPrefix() ) );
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
CProductRig::Start( const PRODMAN::CProductCatalogue& catalogue, CORE::CString& reason )
{
    if ( !manager->Initialize( reason ) )
        return false;
    return manager->SetCatalogue( catalogue, reason );
}

/*-------------------------------------------------------------------------*/

void
CProductRig::Pump( void )
{
    pulse->ForceDirectPulse();
    manager->Update( MonotonicMs(), NowUtcMs() );
}

/*-------------------------------------------------------------------------*/

void
CProductRig::PumpFor( UInt32 milliseconds )
{
    const UInt64 end = MonotonicMs() + milliseconds;
    while ( MonotonicMs() < end )
    {
        Pump();
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

PRODMAN::CProductStatus
CProductRig::StatusOf( const CORE::CString& productId ) const
{
    PRODMAN::CProductStatus status;
    manager->GetStatus( productId, status );
    return status;
}

/*-------------------------------------------------------------------------*/

bool
CProductRig::PumpUntilState( const CORE::CString& productId, PRODMAN::CProductStatus::TProductState state, UInt32 timeoutMs )
{
    const UInt64 end = MonotonicMs() + timeoutMs;
    for ( ;; )
    {
        Pump();
        if ( state == StatusOf( productId ).GetState() )
            return true;
        if ( MonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------*/

bool
CProductRig::PumpUntilInstalled( const CORE::CString& productId, UInt64 sequence, UInt32 timeoutMs )
{
    const UInt64 end = MonotonicMs() + timeoutMs;
    for ( ;; )
    {
        Pump();
        PRODMAN::CInstalledProduct record;
        if ( installed->Find( productId, record ) && sequence == record.GetInstalledSequence() && PRODMAN::CProductStatus::PRODUCTSTATE_READY == StatusOf( productId ).GetState() )
            return true;
        if ( MonotonicMs() >= end )
            return false;
        MT::ThreadDelay( 1 );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

} /* namespace PmRig */

/*-------------------------------------------------------------------------*/
