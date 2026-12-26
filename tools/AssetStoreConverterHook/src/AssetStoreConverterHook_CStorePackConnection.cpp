/*
 *  AssetStoreConverterHook: the asset store that a program builds packs from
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

#ifndef ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#include "AssetStoreConverterHook_CStorePackSourceResolver.h"
#define ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H
#endif /* ASSETSTORECONVERTERHOOK_CSTOREPACKSOURCERESOLVER_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#include "gucefASSETSTORE_CIAssetStoreService.h"
#define GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTORESERVICE_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTORESERVICECONFIG_H
#include "gucefASSETSTORE_CAssetStoreServiceConfig.h"
#define GUCEF_ASSETSTORE_CASSETSTORESERVICECONFIG_H
#endif /* GUCEF_ASSETSTORE_CASSETSTORESERVICECONFIG_H ? */

#ifndef GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H
#include "gucefASSETSTORE_CRemoteAssetShares.h"
#define GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H
#endif /* GUCEF_ASSETSTORE_CREMOTEASSETSHARES_H ? */

#ifndef GUCEF_ASSETSTORE_CREMOTEFILESSETTINGS_H
#include "gucefASSETSTORE_CRemoteFilesSettings.h"
#define GUCEF_ASSETSTORE_CREMOTEFILESSETTINGS_H
#endif /* GUCEF_ASSETSTORE_CREMOTEFILESSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CCONVERTERHOOKSETTINGS_H
#include "AssetStoreConverterHook_CConverterHookSettings.h"
#define ASSETSTORECONVERTERHOOK_CCONVERTERHOOKSETTINGS_H
#endif /* ASSETSTORECONVERTERHOOK_CCONVERTERHOOKSETTINGS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H
#include "AssetStoreConverterHook_CPipelineConverterHook.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H ? */

#include "AssetStoreConverterHook_CStorePackConnection.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CONSTANTS                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** How long opening a remote store waits for its files to be online, as long as the default wait for its connection */
const UInt32 ShareWaitInMs = 20000;

} // anonymous namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CStorePackConnection::CStorePackConnection( void )
    : ASSETCONVERTER::CIPackBuildStoreSource()
    , m_service()
    , m_hook( GUCEF_NULL )
    , m_remoteFiles( GUCEF_NULL )
    , m_publishReceiver()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CStorePackConnection::~CStorePackConnection()
{GUCEF_TRACE;

    Close();
}

/*-------------------------------------------------------------------------*/

bool
CStorePackConnection::Open( const CORE::CString& store, const CORE::CString& settingsFile, CORE::CString& reason )
{GUCEF_TRACE;

    Close();
    reason.Clear();
    CORE::CDataNode settings;
    if ( !settingsFile.IsNULLOrEmpty() )
    {
        CORE::CString text;
        if ( !CORE::LoadTextFileAsString( CORE::ResolveVars( settingsFile ), text ) || !ASSETCONVERTER::CCanonicalJson::Parse( text, settings ) )
        {
            reason = "The settings of the asset store cannot be read from \"" + settingsFile + "\"";
            return false;
        }
    }
    const bool opened = IsRemoteAddress( store ) ? OpenRemote( store, settings, reason ) : OpenLocal( store, settings, reason );
    if ( !opened )
        Close();
    return opened;
}

/*-------------------------------------------------------------------------*/

void
CStorePackConnection::Close( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_remoteFiles )
    {
        m_remoteFiles->Close();
        GUCEF_DELETE m_remoteFiles;
        m_remoteFiles = GUCEF_NULL;
    }
    if ( !m_service.IsNULL() )
    {
        m_service->Close();
        m_service.Unlink();
    }
    GUCEF_DELETE m_hook;
    m_hook = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CIAssetStoreService*
CStorePackConnection::GetService( void ) const
{GUCEF_TRACE;

    ASSETSTORE::TAssetStoreServicePtr service( m_service );
    return service.GetPointerAlways();
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::CRemoteAssetShares*
CStorePackConnection::GetRemoteFiles( void ) const
{GUCEF_TRACE;

    return m_remoteFiles;
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::TIPackBuildSourceResolverPtr
CStorePackConnection::CreateResolver( const CORE::CString& mountName )
{GUCEF_TRACE;

    ASSETSTORE::CIAssetStoreService* service = GetService();
    if ( GUCEF_NULL == service )
        return ASSETCONVERTER::TIPackBuildSourceResolverPtr();
    CStorePackSourceResolver* resolver = GUCEF_NEW CStorePackSourceResolver( *service, mountName );
    resolver->SetRemoteFiles( m_remoteFiles );
    return ASSETCONVERTER::TIPackBuildSourceResolverPtr( resolver );
}

/*-------------------------------------------------------------------------*/

bool
CStorePackConnection::GetPublishFolder( CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    return FindPublishFolder( GetService(), CORE::CString::Empty, vfsFolder, reason );
}

/*-------------------------------------------------------------------------*/

ASSETCONVERTER::CIPackPublishReceiver*
CStorePackConnection::GetPublishReceiver( void )
{GUCEF_TRACE;

    return m_publishReceiver.For( GetService(), CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CStorePackConnection::FindPublishFolder( ASSETSTORE::CIAssetStoreService* service, const CORE::CString& diskFolder, CORE::CString& vfsFolder, CORE::CString& reason )
{GUCEF_TRACE;

    vfsFolder.Clear();
    if ( !diskFolder.IsNULLOrEmpty() )
    {
        const CORE::CString disk = CORE::RelativePath( diskFolder );
        const CORE::CString mountPoint = ".packpublish/" + ASSETCONVERTER::CContentHash::HashText( disk ).SubstrToIndex( 16 );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        // of two calls at once one mounts it: what counts is that it is there
        if ( CORE::DirExists( disk ) && ( vfs.DirExists( mountPoint ) || vfs.MountArchive( mountPoint, disk, VFS::CVFS::FileSystemArchiveTypeName, mountPoint, true, false, disk ) || vfs.DirExists( mountPoint ) ) )
        {
            vfsFolder = mountPoint;
            return true;
        }
        reason = "The folder to publish to does not exist or cannot be used";
        return false;
    }
    if ( GUCEF_NULL == service )
    {
        reason = "No asset store is open";
        return false;
    }
    if ( !service->IsInProcess() )
    {
        reason = "The files of an asset store of another machine can only be read here: its service publishes. Or name the folder of its storage location (setting \"packPublishFolder\", option --publish-to)";
        return false;
    }
    ASSETSTORE::CAssetLocationPage page;
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != service->GetLocations( page ) || page.entries.empty() )
    {
        reason = "The asset store has no storage location";
        return false;
    }
    size_t chosen = 0;
    for ( size_t l=0; l<page.entries.size(); ++l )
        if ( page.entries[ l ].isDefault )
            chosen = l;
    const ASSETSTORE::CAssetLocationInfo& info = page.entries[ chosen ];
    if ( !info.online || !info.location.writeable || info.location.vfsRoot.IsNULLOrEmpty() )
    {
        reason = "The storage location \"" + info.location.locationId + "\" of the asset store " + ( info.online ? "cannot be written" : "is not online" );
        return false;
    }
    vfsFolder = ASSETCONVERTER::CVfsPaths::Normalize( info.location.vfsRoot );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackConnection::IsRemoteAddress( const CORE::CString& store )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = store.ParseElements( ':', true );
    if ( parts.size() < 2 || store.HasChar( '/' ) >= 0 || store.HasChar( '\\' ) >= 0 || CORE::DirExists( store ) )
        return false;
    const CORE::CString& port = parts[ parts.size()-1 ];
    if ( port.IsNULLOrEmpty() || port.Length() > 5 || store.Length() == port.Length() + 1 )
        return false;
    for ( UInt32 i=0; i<port.Length(); ++i )
        if ( port[ i ] < '0' || port[ i ] > '9' )
            return false;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackConnection::OpenLocal( const CORE::CString& folder, const CORE::CDataNode& settings, CORE::CString& reason )
{GUCEF_TRACE;

    const CORE::CDataNodeSerializableSettings serializerSettings;
    ASSETSTORE::CAssetStoreServiceConfig config;
    const CORE::CDataNode* section = settings.FindChild( "AssetStoreService" );
    if ( GUCEF_NULL != section && !config.Deserialize( *section, serializerSettings ) )
    {
        reason = "The section AssetStoreService of the settings of the asset store is refused";
        return false;
    }
    CConverterHookSettings hookSettings;
    const CORE::CDataNode* hookSection = settings.FindChild( "ConverterHook" );
    if ( GUCEF_NULL != hookSection && !hookSettings.Deserialize( *hookSection, serializerSettings ) )
    {
        reason = "The section ConverterHook of the settings of the asset store is refused";
        return false;
    }
    if ( !folder.IsNULLOrEmpty() )
    {
        const CORE::CString path = CORE::ResolveVars( folder );
        if ( !CORE::DirExists( path ) )
        {
            reason = "There is no asset store at \"" + folder + "\"";
            return false;
        }
        if ( GUCEF_NULL == section && !CORE::DirExists( CORE::CombinePath( path, "catalogue" ) ) )
        {
            reason = "The folder \"" + folder + "\" has no catalogue of an asset store: give the settings of its database, or use it as a folder mount";
            return false;
        }
        if ( config.primaryStore.locations.size() > 1 )
        {
            reason = "The settings name " + CORE::ToString( (UInt32) config.primaryStore.locations.size() ) + " locations: leave the folder of the store out";
            return false;
        }
        if ( config.primaryStore.locations.empty() )
            config.primaryStore.locations = ASSETSTORE::CPrimaryAssetStoreSettings().locations;
        config.primaryStore.locations[ 0 ].fileSystemPath = path;
    }

    // a build reads the store: the downloads and half done ingests stay with the program that has the store
    m_hook = GUCEF_NEW CPipelineConverterHook( hookSettings );
    config.implementationId = ASSETSTORE::CAssetStoreServiceConfig::LocalImplementationId;
    config.converterHook = m_hook;
    config.loadDownloadQueue = false;
    config.startDownloads = false;
    config.resumeIngestsOnStart = false;
    config.stateDirectory.Clear();
    // the licence of a source is information for a pack build; the report of the conversion notes what was passed over
    config.licence.bypassStoreRestrictions = true;
    CORE::CString error;
    m_service = ASSETSTORE::CAssetStoreGlobal::Instance()->CreateService( config, error );
    if ( m_service.IsNULL() )
    {
        reason = "The asset store cannot be made: " + error;
        return false;
    }
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service->Open() )
    {
        reason = "The asset store did not open: " + m_service->GetStatusMessage();
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CStorePackConnection::OpenRemote( const CORE::CString& address, const CORE::CDataNode& settings, CORE::CString& reason )
{GUCEF_TRACE;

    ASSETSTORE::CRemoteFilesSettings files;
    const CORE::CDataNode* filesSection = settings.FindChild( "RemoteFiles" );
    if ( GUCEF_NULL != filesSection && !files.Deserialize( *filesSection, CORE::CDataNodeSerializableSettings() ) )
    {
        reason = "The section RemoteFiles of the settings of the asset store is refused";
        return false;
    }
    ASSETSTORE::CAssetStoreServiceConfig config;
    config.implementationId = ASSETSTORE::CAssetStoreServiceConfig::RemoteImplementationId;
    const CORE::CDataNode* section = settings.FindChild( "RemoteAssetStore" );
    if ( GUCEF_NULL != section )
        config.implementationSettings.Copy( *section );
    config.implementationSettings.SetName( "service" );
    config.implementationSettings.SetNodeType( GUCEF_DATATYPE_OBJECT );
    config.implementationSettings.SetAttribute( "endpoint", "tcp://" + address );
    config.implementationSettings.SetAttribute( "lanDiscovery", false );
    CORE::CString error;
    m_service = ASSETSTORE::CAssetStoreGlobal::Instance()->CreateService( config, error );
    if ( m_service.IsNULL() )
    {
        reason = "The connection to the asset store cannot be made: " + error;
        return false;
    }
    if ( ASSETSTORE::ASSETSTORE_STATUS_OK != m_service->Open() )
    {
        reason = "The asset store at \"" + address + "\" did not open: " + m_service->GetStatusMessage();
        return false;
    }
    m_remoteFiles = GUCEF_NEW ASSETSTORE::CRemoteAssetShares( *m_service, files );
    if ( !m_remoteFiles->Open( "remote-assetstore" ) )
    {
        reason = "The files of the asset store at \"" + address + "\" cannot be mounted";
        return false;
    }

    // a file asked for before the share is online is not found, which a build takes for a source that is not in the store
    CORE::PulseGeneratorPtr pulse = CORE::CCoreGlobal::Instance()->GetPulseGenerator();
    for ( UInt32 waited=0; m_remoteFiles->IsOffline() && waited<ShareWaitInMs; ++waited )
    {
        pulse->ForceDirectPulse();
        MT::PrecisionDelay( 1 );
    }
    if ( m_remoteFiles->IsOffline() )
    {
        reason = "The files of the asset store at \"" + address + "\" did not come online";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
