/*
 *  gucefASSETSTORE: GUCEF module for online asset stores and the primary asset store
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

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_COMCORE_CDATABASETRANSACTION_H
#include "gucefCOMCORE_CDatabaseTransaction.h"
#define GUCEF_COMCORE_CDATABASETRANSACTION_H
#endif /* GUCEF_COMCORE_CDATABASETRANSACTION_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETDIGEST_H
#include "gucefASSETSTORE_CAssetDigest.h"
#define GUCEF_ASSETSTORE_CASSETDIGEST_H
#endif /* GUCEF_ASSETSTORE_CASSETDIGEST_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#include "gucefASSETSTORE_CPrimaryAssetStore.h"
#define GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H
#endif /* GUCEF_ASSETSTORE_CPRIMARYASSETSTORE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#include "gucefASSETSTORE_CAssetIngestPipeline.h"
#define GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H
#endif /* GUCEF_ASSETSTORE_CASSETINGESTPIPELINE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETEARLIERDOCUMENTS_H
#include "gucefASSETSTORE_CAssetEarlierDocuments.h"
#define GUCEF_ASSETSTORE_CASSETEARLIERDOCUMENTS_H
#endif /* GUCEF_ASSETSTORE_CASSETEARLIERDOCUMENTS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETMANUALLICENCERESOLVER_H
#include "gucefASSETSTORE_CAssetManualLicenceResolver.h"
#define GUCEF_ASSETSTORE_CASSETMANUALLICENCERESOLVER_H
#endif /* GUCEF_ASSETSTORE_CASSETMANUALLICENCERESOLVER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREREGISTRY_H
#include "gucefASSETSTORE_CAssetStoreRegistry.h"
#define GUCEF_ASSETSTORE_CASSETSTOREREGISTRY_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREREGISTRY_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETSTOREPROVIDER_H
#include "gucefASSETSTORE_CIAssetStoreProvider.h"
#define GUCEF_ASSETSTORE_CIASSETSTOREPROVIDER_H
#endif /* GUCEF_ASSETSTORE_CIASSETSTOREPROVIDER_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H
#include "gucefASSETSTORE_CIAssetMetadataNormalizer.h"
#define GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H
#endif /* GUCEF_ASSETSTORE_CIASSETMETADATANORMALIZER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#include "gucefASSETSTORE_CAssetVocabulary.h"
#define GUCEF_ASSETSTORE_CASSETVOCABULARY_H
#endif /* GUCEF_ASSETSTORE_CASSETVOCABULARY_H ? */

#ifndef GUCEF_ASSETSTORE_CIASSETCONVERTERHOOK_H
#include "gucefASSETSTORE_CIAssetConverterHook.h"
#define GUCEF_ASSETSTORE_CIASSETCONVERTERHOOK_H
#endif /* GUCEF_ASSETSTORE_CIASSETCONVERTERHOOK_H ? */

#include "gucefASSETSTORE_CAssetStorageScan.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The name of the last part of a path of a listing, which may end with a separator */
CORE::CString
LastName( const CORE::CString& path )
{
    CORE::CString text = path.ReplaceChar( '\\', '/' );
    while ( !text.IsNULLOrEmpty() && '/' == text.C_String()[ text.ByteSize() - 2 ] )
        text = text.CutChars( 1, false );
    const Int32 slash = text.HasChar( '/', false );
    return slash >= 0 ? text.CutChars( (UInt32) slash + 1, true ) : text;
}

bool
IsHidden( const CORE::CString& name )
{
    return name.IsNULLOrEmpty() || '.' == name.C_String()[ 0 ];
}

void
ListNames( const CORE::CString& folder, bool directories, CORE::CString::StringSet& names )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector list;
    if ( directories )
        vfs.GetDirList( list, folder, false, false, CORE::CString::Empty );
    else
        vfs.GetFileList( list, folder, false, false, CORE::CString::Empty );
    names.clear();
    for ( size_t i=0; i<list.size(); ++i )
    {
        const CORE::CString name = LastName( list[ i ] );
        if ( !IsHidden( name ) )
            names.insert( name );
    }
}

/** The folders that file servers and operating systems make for themselves: never a vendor or a pack */
bool
IsSystemFolder( const CORE::CString& name )
{
    static const char* const names[] = { "@eadir", "@recycle", "@recently-snapshot", "#recycle", "#snapshot", "$recycle.bin", "system volume information", "lost+found", "__macosx" };
    const CORE::CString lower = name.Lowercase();
    for ( UInt32 n=0; n<sizeof( names ) / sizeof( names[ 0 ] ); ++n )
        if ( lower == names[ n ] )
            return true;
    return false;
}

/** Whether two locations are the same storage under two ids */
bool
IsSameStorage( const CAssetStorageLocation& left, const CAssetStorageLocation& right )
{
    if ( CPackStorageLayout::Join( left.vfsRoot, CORE::CString::Empty ).Lowercase() == CPackStorageLayout::Join( right.vfsRoot, CORE::CString::Empty ).Lowercase() )
        return true;
    return !left.fileSystemPath.IsNULLOrEmpty() && left.fileSystemPath == right.fileSystemPath;
}

/** Whether a root path of the earlier layout (a pack referenced in place) is the folder of a pack, is below it or holds it; 'referenced' in lower case: the shares are not case sensitive everywhere */
bool
IsReferencedInPlace( const CORE::CString::StringSet& referenced, const CORE::CString& packFolder )
{
    const CORE::CString folder = CPackStorageLayout::Join( CPackStorageLayout::OriginalArea, packFolder ).Lowercase();
    for ( CORE::CString::StringSet::const_iterator r=referenced.begin(); r!=referenced.end(); ++r )
        if ( (*r) == folder || 0 == (*r).HasSubstr( folder + "/", true ) || 0 == folder.HasSubstr( (*r) + "/", true ) )
            return true;
    return false;
}

/**
 *  How long the scan waits for the index lock of the store: a wait that runs out throws timeout_exception, which ends the
 *  run of the scan; the service runs the scan again after a pause (CLocalAssetStoreService::RunPipelineJob(), CAssetLockRetry)
 */
UInt32
IndexLockWaitMs( const CPrimaryAssetStore& store )
{
    return store.GetStorageScanSettings().lockWaitMs;
}

/** A pack that the scan holds against the jobs of the pack, let go of however the scan of the pack ends, an exception included */
class CScanPackHold
{
    public:

    CScanPackHold( CIAssetStorageScanObserver& observer, const CORE::CString& packId )
        : m_observer( observer )
        , m_packId( packId )
        , m_held( false )
    {
    }

    ~CScanPackHold()
    {
        try
        {
            Release();
        }
        catch ( ... )
        {
            // the end of a scan that is unwound from an exception: no exception leaves a destructor
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStorageScan: the pack " << m_packId << " could not be let go of by the scan" );
        }
    }

    CIAssetStorageScanObserver::EPackHold TryHold( void )
    {
        const CIAssetStorageScanObserver::EPackHold hold = m_observer.TryHoldPack( m_packId );
        m_held = CIAssetStorageScanObserver::PACK_HELD == hold;
        return hold;
    }

    void Release( void )
    {
        if ( m_held )
        {
            m_held = false;
            m_observer.ReleasePack( m_packId );
        }
    }

    private:

    CScanPackHold( const CScanPackHold& src );              /**< not implemented */
    CScanPackHold& operator=( const CScanPackHold& src );   /**< not implemented */

    CIAssetStorageScanObserver& m_observer;
    CORE::CString m_packId;
    bool m_held;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------*/

CAssetStorageScan::CAssetStorageScan( CPrimaryAssetStore& store, CIAssetStorageScanObserver* observer, const CORE::CFutureResultSource* cancel )
    : m_store( store )
    , m_observer( observer )
    , m_noObserver()
    , m_cancel( cancel )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_observer )
        m_observer = &m_noObserver;
}

/*-------------------------------------------------------------------------*/

CAssetStorageScan::~CAssetStorageScan()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::IsCancelRequested( void ) const
{GUCEF_TRACE;

    return ( GUCEF_NULL != m_cancel && m_cancel->IsCancellationRequested() ) || m_observer->IsCancelRequested();
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScan::ListPackFolders( const CORE::CString& originalFolder, CORE::CString::StringVector& packFolders, CORE::CString::StringVector& looseFiles )
{GUCEF_TRACE;

    packFolders.clear();
    looseFiles.clear();
    CORE::CString::StringSet names;
    ListNames( originalFolder, false, names );
    looseFiles.assign( names.begin(), names.end() );
    CORE::CString::StringSet vendors;
    ListNames( originalFolder, true, vendors );
    for ( CORE::CString::StringSet::const_iterator v=vendors.begin(); v!=vendors.end(); ++v )
    {
        if ( IsSystemFolder( (*v) ) )
            continue;
        const CORE::CString vendorFolder = CPackStorageLayout::Join( originalFolder, (*v) );
        ListNames( vendorFolder, false, names );
        for ( CORE::CString::StringSet::const_iterator f=names.begin(); f!=names.end(); ++f )
            looseFiles.push_back( CPackStorageLayout::Join( (*v), (*f) ) );
        ListNames( vendorFolder, true, names );
        for ( CORE::CString::StringSet::const_iterator p=names.begin(); p!=names.end(); ++p )
            if ( !IsSystemFolder( (*p) ) )
                packFolders.push_back( CPackStorageLayout::MakePackFolder( (*v), (*p) ) );
    }
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::Run( CAssetStorageScanReport& report )
{GUCEF_TRACE;

    report = CAssetStorageScanReport();
    if ( !m_store.IsOpen() || m_store.GetCatalogue().GetSchemaVersion() < 7 )
    {
        report.message = "the catalogue is not open";
        return report.status = ASSETSTORE_STATUS_UNAVAILABLE;
    }
    m_store.RefreshLocationStates();
    const CPrimaryAssetStoreSettings settings = m_store.GetSettings();
    for ( size_t l=0; l<settings.locations.size() && !IsCancelRequested(); ++l )
    {
        const CORE::CString locationId = settings.locations[ l ].locationId;
        if ( !IsLocationReachable( locationId ) )
        {
            ++report.offline;
            report.Add( locationId, CORE::CString::Empty, CORE::CString::Empty, CAssetStorageScanEntry::ActionOffline,
                        "the storage location cannot be reached, or its root is empty while packs are registered there: it was not scanned" );
            continue;
        }
        ++report.locations;
        ScanLocation( locationId, report );
    }
    if ( IsCancelRequested() )
    {
        report.message = "cancelled: " + report.ToSummaryText();
        return report.status = ASSETSTORE_STATUS_CANCELLED;
    }
    report.message = report.ToSummaryText();
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScan: " << report.message );
    return report.status = ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScan::ScanLocation( const CORE::CString& locationId, CAssetStorageScanReport& report )
{GUCEF_TRACE;

    m_store.EnsureAreaFolders( locationId );
    const CORE::CString root = m_store.GetLocationRoot( locationId );
    const CORE::CString originalRoot = CPackStorageLayout::Join( root, CPackStorageLayout::OriginalArea );
    CORE::CString::StringVector packFolders;
    CORE::CString::StringVector looseFiles;
    ListPackFolders( originalRoot, packFolders, looseFiles );

    // every pack of the catalogue: those of this location, and those that mean the same folders under another location
    CORE::CDataTableQuery query;
    CAssetCatalogue::TRowVector packRows;
    if ( ASSETSTORE_STATUS_OK != m_store.GetCatalogue().Select( "packs", query, packRows ) )
    {
        ++report.failed;
        report.Add( locationId, CORE::CString::Empty, CORE::CString::Empty, CAssetStorageScanEntry::ActionFailed, "the packs of the location cannot be read from the catalogue" );
        return;
    }
    CORE::CString::StringSet claimed;
    m_store.GetClaimedPackFolders( locationId, claimed );
    const CPrimaryAssetStoreSettings settings = m_store.GetSettings();
    const CAssetStorageLocation* location = settings.FindLocation( locationId );
    if ( GUCEF_NULL == location )
        return;

    TKnownPackVector known;
    CORE::CString::StringSet knownFolders;
    CORE::CString::StringMap orphans;                  // pack folder to the id of a pack whose adoption was interrupted
    CORE::CString::StringMap blocked;                  // pack folder in lower case to why it is not a new pack
    CORE::CString::StringSet referenced;
    for ( size_t r=0; r<packRows.size(); ++r )
    {
        const CORE::CString rootPath = CAssetCatalogue::GetText( packRows[ r ], "root_path" );
        if ( rootPath.IsNULLOrEmpty() )
            continue;
        const CPackStorageLayout layout( rootPath );
        const CORE::CString rowLocation = CAssetCatalogue::GetText( packRows[ r ], "location_id" );
        const CORE::CString packId = CAssetCatalogue::GetText( packRows[ r ], "pack_id" );
        if ( rowLocation != locationId )
        {
            const CAssetStorageLocation* other = settings.FindLocation( rowLocation );
            if ( GUCEF_NULL != other && !IsSameStorage( *other, *location ) )
                continue;
            if ( layout.IsAreaLayout() )
                blocked[ layout.GetPackFolder().Lowercase() ] = "the pack " + packId + " is registered with this folder under the storage location \"" + rowLocation + "\"" +
                                                              ( GUCEF_NULL == other ? ", which is not configured" : ", which is the same storage" );
            else
                referenced.insert( layout.GetLegacyRoot().Lowercase() );
            continue;
        }
        if ( !layout.IsAreaLayout() )
        {
            referenced.insert( layout.GetLegacyRoot().Lowercase() );
            continue;
        }
        const CORE::CString state = CAssetCatalogue::GetText( packRows[ r ], "state" );
        SKnownPack pack;
        pack.packId = packId;
        pack.packFolder = layout.GetPackFolder();
        if ( AssetPackStateIsIngested( state ) || ASSETPACK_STATE_MISSING == AssetPackStateFromString( state ) )
        {
            known.push_back( pack );
            knownFolders.insert( pack.packFolder );
            blocked[ pack.packFolder.Lowercase() ] = "the folder differs only in case from that of the pack " + packId;
            continue;
        }
        // only what an adoption of the scan left half done is made again; a pack of an ingest that is staged or failed stays as it is
        CAssetCatalogue::TRow scanRow;
        if ( ASSETSTORE_STATUS_OK == LoadScanRow( packId, scanRow ) && CAssetCatalogue::GetBool( scanRow, "adopting" ) )
            orphans[ pack.packFolder ] = packId;
        else
            blocked[ pack.packFolder.Lowercase() ] = "the folder belongs to the pack " + packId + " in the state " + state + ": it is not touched";
    }

    for ( size_t f=0; f<looseFiles.size(); ++f )
    {
        if ( IsReferencedInPlace( referenced, looseFiles[ f ] ) )
            continue;
        ++report.notPacks;
        report.Add( locationId, looseFiles[ f ], CORE::CString::Empty, CAssetStorageScanEntry::ActionNotAPack,
                    "a pack is a folder \"original/<vendor>/<pack>/\": this file cannot be a pack without being moved; put it in a folder of its own" );
    }

    // the folders the catalogue does not know come first, so a pack whose folder was renamed is reported as a duplicate
    CORE::CString::StringVector unknown;
    for ( size_t f=0; f<packFolders.size(); ++f )
    {
        if ( knownFolders.end() != knownFolders.find( packFolders[ f ] ) )
            continue;
        if ( claimed.end() != claimed.find( packFolders[ f ].Lowercase() ) )
        {
            ++report.busy;
            report.Add( locationId, packFolders[ f ], CORE::CString::Empty, CAssetStorageScanEntry::ActionBusy, "an ingest works on the folder" );
            continue;
        }
        if ( IsReferencedInPlace( referenced, packFolders[ f ] ) )
            continue;
        CORE::CString::StringMap::const_iterator reason = blocked.find( packFolders[ f ].Lowercase() );
        if ( reason != blocked.end() && orphans.end() == orphans.find( packFolders[ f ] ) )
        {
            ++report.notPacks;
            report.Add( locationId, packFolders[ f ], CORE::CString::Empty, CAssetStorageScanEntry::ActionNotAPack, (*reason).second );
            continue;
        }
        unknown.push_back( packFolders[ f ] );
    }

    const UInt32 total = (UInt32) ( unknown.size() + known.size() );
    UInt32 done = 0;
    for ( size_t u=0; u<unknown.size() && !IsCancelRequested(); ++u )
    {
        m_observer->OnScanProgress( done++, total, unknown[ u ] );
        CORE::CString::StringMap::const_iterator orphan = orphans.find( unknown[ u ] );
        ++report.packs;
        AdoptFolder( locationId, unknown[ u ], orphan == orphans.end() ? CORE::CString::Empty : (*orphan).second, report );
    }

    // the packs of the catalogue; one that another job works on comes after the others
    TKnownPackVector deferred;
    for ( size_t k=0; k<known.size() && !IsCancelRequested(); ++k )
    {
        if ( claimed.end() != claimed.find( known[ k ].packFolder.Lowercase() ) )
        {
            ++report.busy;
            report.Add( locationId, known[ k ].packFolder, known[ k ].packId, CAssetStorageScanEntry::ActionBusy, "an ingest works on the pack" );
            continue;
        }
        CScanPackHold packHold( *m_observer, known[ k ].packId );
        if ( CIAssetStorageScanObserver::PACK_HELD != packHold.TryHold() )
        {
            deferred.push_back( known[ k ] );
            continue;
        }
        m_observer->OnScanProgress( done++, total, known[ k ].packFolder );
        ++report.packs;
        ScanPack( locationId, known[ k ], report );
        packHold.Release();
    }
    for ( size_t d=0; d<deferred.size() && !IsCancelRequested(); ++d )
    {
        m_observer->OnScanProgress( done++, total, deferred[ d ].packFolder );
        ++report.packs;
        CScanPackHold packHold( *m_observer, deferred[ d ].packId );
        CIAssetStorageScanObserver::EPackHold hold = packHold.TryHold();
        while ( CIAssetStorageScanObserver::PACK_BUSY_RUNNING == hold && !IsCancelRequested() )
        {
            MT::ThreadDelay( 20 );
            hold = packHold.TryHold();
        }
        if ( CIAssetStorageScanObserver::PACK_HELD == hold )
        {
            ScanPack( locationId, deferred[ d ], report );
            packHold.Release();
        }
        else
        if ( !IsCancelRequested() )
        {
            ++report.busy;
            report.Add( locationId, deferred[ d ].packFolder, deferred[ d ].packId, CAssetStorageScanEntry::ActionBusy, "a job of the pack waits for its turn" );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::ListPackFiles( const CORE::CString& originalFolder, TFileMap& files ) const
{GUCEF_TRACE;

    files.clear();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const Int64 settleMs = (Int64) m_store.GetStorageScanSettings().settleSeconds * 1000;
    const Int64 now = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    CORE::CString::StringVector names;
    CAssetIngestPipeline::ListFiles( originalFolder, names );
    bool settled = true;
    for ( size_t n=0; n<names.size(); ++n )
    {
        const CORE::CString path = CPackStorageLayout::Join( originalFolder, names[ n ] );
        const Int64 modified = (Int64) vfs.GetFileModificationTime( path ).ToUnixEpochBasedTicksInMillisecs();
        // a time far in the future is not a copy that runs: a clock that is off is taken within the settle time only
        const Int64 age = now > modified ? now - modified : modified - now;
        if ( age < settleMs )
            settled = false;
        CORE::CString reason;
        if ( !CAssetIngestPipeline::IsPackFile( names[ n ], reason ) )
            continue;
        SFile file;
        file.sizeBytes = (Int64) vfs.GetFileSize( path );
        file.modifiedMs = modified;
        files[ names[ n ] ] = file;
    }
    return settled;
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScan::AdoptFolder( const CORE::CString& locationId, const CORE::CString& packFolder, const CORE::CString& orphanPackId, CAssetStorageScanReport& report )
{GUCEF_TRACE;

    const CORE::CString root = m_store.GetLocationRoot( locationId );
    const CPackStorageLayout layout( CPackStorageLayout::MakeRootPath( packFolder ) );
    TFileMap files;
    const bool settled = ListPackFiles( layout.GetOriginalFolder( root ), files );
    if ( !settled )
    {
        ++report.settling;
        report.Add( locationId, packFolder, orphanPackId, CAssetStorageScanEntry::ActionSettling, "a file changed within the settle time: left for the next run" );
        return;
    }
    if ( files.empty() )
    {
        ++report.notPacks;
        report.Add( locationId, packFolder, CORE::CString::Empty, CAssetStorageScanEntry::ActionNotAPack, "the folder has no files" );
        return;
    }

    CAssetEarlierDocuments documents;
    const bool hasDocuments = documents.Read( layout.GetIntermediateFolder( root, CORE::CString::Empty ), m_store.GetVocabulary() );
    CORE::CString packId = orphanPackId;
    if ( !orphanPackId.IsNULLOrEmpty() )
    {
        // an adoption or an ingest that was interrupted left rows and nothing that goes on with them: made again
        MT::CScopeMutex indexLock( m_store.GetIndexLock(), IndexLockWaitMs( m_store ) );
        m_store.RemovePackRows( orphanPackId );
    }
    else
    if ( hasDocuments && !documents.packId.IsNULLOrEmpty() )
    {
        CAssetPackRecord other;
        const TAssetStoreStatus found = m_store.GetPack( documents.packId, other );
        if ( ASSETSTORE_STATUS_OK == found && !AssetPackStateIsIngested( other.m_state ) && ASSETPACK_STATE_MISSING != other.m_state )
        {
            ++report.notPacks;
            report.Add( locationId, packFolder, other.m_packId, CAssetStorageScanEntry::ActionNotAPack,
                        "the folder was left by the pack " + other.m_packId + ", whose ingest did not finish: it is not registered a second time" );
            return;
        }
        if ( ASSETSTORE_STATUS_NOT_FOUND == found )
        {
            GUCEF::vector< CAssetIngestHistoryEntry > history;
            if ( ASSETSTORE_STATUS_OK == m_store.GetIngestHistory( history, documents.packId ) && !history.empty() )
            {
                ++report.notPacks;
                report.Add( locationId, packFolder, documents.packId, CAssetStorageScanEntry::ActionNotAPack,
                            "the folder was left by the pack " + documents.packId + " of this catalogue, which was removed or never finished: to register it as new content, remove " +
                            CPackStorageLayout::Join( CPackStorageLayout::IntermediateArea, packFolder ) );
                return;
            }
            packId = documents.packId;
        }
    }

    CAssetIngestPipeline pipeline( m_store, m_cancel );
    CAssetIngestResult result;
    const TAssetStoreStatus status = pipeline.Adopt( locationId, packFolder, packId, hasDocuments ? &documents : GUCEF_NULL, result );
    if ( ASSETSTORE_STATUS_CANCELLED == status )
        return;
    if ( ASSETSTORE_STATUS_OK != status )
    {
        ++report.failed;
        report.Add( locationId, packFolder, CORE::CString::Empty, CAssetStorageScanEntry::ActionFailed, result.message );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScan: The folder " << packFolder << " of location " << locationId << " was not adopted: " << result.message );
        return;
    }
    report.filesHashed += result.assetCount;

    // the files as they were when the folder was taken: a change that came in since is found by the next run
    TAssetRecordVector assets;
    if ( ASSETSTORE_STATUS_OK == m_store.GetAssets( result.packId, assets ) )
    {
        const CORE::CString prefix = layout.GetOriginalPrefix() + "/";
        for ( size_t a=0; a<assets.size(); ++a )
        {
            if ( 0 != assets[ a ].m_originalPath.HasSubstr( prefix, true ) )
                continue;
            TFileMap::iterator f = files.find( assets[ a ].m_originalPath.CutChars( prefix.Length(), true ) );
            if ( f != files.end() )
                (*f).second.digest = assets[ a ].m_digest;
        }
        if ( ASSETSTORE_STATUS_OK == ReplaceFileRows( result.packId, files ) )
            SetBaselineTaken( result.packId );
    }

    ++report.adopted;
    CORE::CString text = CORE::ToString( result.assetCount ) + " asset(s)";
    if ( !result.duplicateOfPackId.IsNULLOrEmpty() )
    {
        ++report.duplicates;
        text += ", a duplicate of the pack " + result.duplicateOfPackId;
    }
    if ( !result.problems.empty() )
        text += "; " + result.problems[ 0 ];
    report.Add( locationId, packFolder, result.packId, CAssetStorageScanEntry::ActionAdopted, text, result.duplicateOfPackId );
    m_observer->OnPackChanged( result.packId, true );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::LoadScanRow( const CORE::CString& packId, CAssetCatalogue::TRow& row ) const
{GUCEF_TRACE;

    row.clear();
    CORE::CDataTableQuery query;
    query.WhereEquals( "pack_id", CORE::CVariant( packId ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_store.GetCatalogue().Select( "pack_scans", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    if ( rows.empty() )
        return ASSETSTORE_STATUS_NOT_FOUND;
    row = rows[ 0 ];
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::StoreScanRow( const CORE::CString& packId, CAssetCatalogue::TRow& row )
{GUCEF_TRACE;

    row[ "pack_id" ] = CORE::CVariant( packId );
    row[ "scanned_ms" ] = CORE::CVariant( (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() );
    CAssetCatalogue::TRowVector rows( 1, row );
    MT::CScopeMutex indexLock( m_store.GetIndexLock(), IndexLockWaitMs( m_store ) );
    return m_store.GetCatalogue().Write( "pack_scans", rows );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::LoadFileRows( const CORE::CString& packId, TFileMap& files ) const
{GUCEF_TRACE;

    files.clear();
    CORE::CDataTableQuery query;
    query.WhereEquals( "pack_id", CORE::CVariant( packId ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = m_store.GetCatalogue().Select( "pack_scan_files", query, rows );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    for ( size_t r=0; r<rows.size(); ++r )
    {
        SFile file;
        file.sizeBytes = CAssetCatalogue::GetInt( rows[ r ], "size_bytes" );
        file.modifiedMs = CAssetCatalogue::GetInt( rows[ r ], "modified_ms" );
        file.digest = CAssetCatalogue::GetText( rows[ r ], "digest" );
        file.missing = CAssetCatalogue::GetBool( rows[ r ], "missing" );
        files[ CAssetCatalogue::GetText( rows[ r ], "path" ) ] = file;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::StoreFileRows( const CORE::CString& packId, const TFileMap& files )
{GUCEF_TRACE;

    if ( files.empty() )
        return ASSETSTORE_STATUS_OK;
    CAssetCatalogue::TRowVector rows;
    rows.reserve( files.size() );
    for ( TFileMap::const_iterator f=files.begin(); f!=files.end(); ++f )
    {
        CAssetCatalogue::TRow row;
        row[ "pack_id" ] = CORE::CVariant( packId );
        row[ "path" ] = CORE::CVariant( (*f).first );
        row[ "size_bytes" ] = CORE::CVariant( (*f).second.sizeBytes );
        row[ "modified_ms" ] = CORE::CVariant( (*f).second.modifiedMs );
        row[ "digest" ] = CORE::CVariant( (*f).second.digest );
        row[ "missing" ] = CORE::CVariant( (*f).second.missing );
        rows.push_back( row );
    }
    MT::CScopeMutex indexLock( m_store.GetIndexLock(), IndexLockWaitMs( m_store ) );
    return m_store.GetCatalogue().Write( "pack_scan_files", rows );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::ReplaceFileRows( const CORE::CString& packId, const TFileMap& files )
{GUCEF_TRACE;

    {
        MT::CScopeMutex indexLock( m_store.GetIndexLock(), IndexLockWaitMs( m_store ) );
        const TAssetStoreStatus status = m_store.GetCatalogue().DeleteWhereEquals( "pack_scan_files", "pack_id", CORE::CVariant( packId ) );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
    }
    return StoreFileRows( packId, files );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::SetBaselineTaken( const CORE::CString& packId )
{GUCEF_TRACE;

    CAssetCatalogue::TRow row;
    const TAssetStoreStatus loaded = LoadScanRow( packId, row );
    if ( ASSETSTORE_STATUS_OK != loaded && ASSETSTORE_STATUS_NOT_FOUND != loaded )
        return loaded;
    row[ "baseline" ] = CORE::CVariant( true );
    return StoreScanRow( packId, row );
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::IsLocationReachable( const CORE::CString& locationId )
{GUCEF_TRACE;

    m_store.RefreshLocationStates();
    return m_store.IsLocationOnline( locationId ) && VFS::CVfsGlobal::Instance()->GetVfs().DirExists( m_store.GetLocationRoot( locationId ) ) &&
           !m_store.IsLocationStorageGone( locationId );
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScan::ReportUnreachable( const CORE::CString& locationId, const CORE::CString& path, const CORE::CString& packId, CAssetStorageScanReport& report )
{GUCEF_TRACE;

    // the location went away while the run was on it: nothing is taken to be missing
    ++report.busy;
    report.Add( locationId, path, packId, CAssetStorageScanEntry::ActionOffline, "the storage location cannot be reached" );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::ListCatalogueFiles( const CAssetPackRecord& pack, TFileMap& files ) const
{GUCEF_TRACE;

    files.clear();
    TAssetRecordVector assets;
    const TAssetStoreStatus status = m_store.GetAssets( pack.m_packId, assets );
    if ( ASSETSTORE_STATUS_OK != status )
        return status;
    const CORE::CString prefix = CPackStorageLayout::OriginalArea + "/";
    CORE::CString::StringSet paths;
    for ( size_t a=0; a<assets.size(); ++a )
        if ( 0 == assets[ a ].m_originalPath.HasSubstr( prefix, true ) )
            paths.insert( assets[ a ].m_originalPath );
    for ( size_t a=0; a<assets.size(); ++a )
    {
        const CORE::CString& path = assets[ a ].m_originalPath;
        if ( 0 != path.HasSubstr( prefix, true ) || assets[ a ].m_files.empty() )
            continue;
        // a member of an archive file goes with the archive: only the files of the folder count
        const CORE::CString relative = path.CutChars( prefix.Length(), true );
        const CORE::CString::StringVector parts = relative.ParseElements( '/', false );
        CORE::CString above = CPackStorageLayout::OriginalArea;
        bool member = false;
        for ( size_t p=0; p+1<parts.size() && !member; ++p )
        {
            above = CPackStorageLayout::Join( above, parts[ p ] );
            member = paths.end() != paths.find( above );
        }
        if ( member )
            continue;
        SFile file;
        file.sizeBytes = assets[ a ].m_sizeBytes;
        file.digest = assets[ a ].m_digest;
        file.missing = assets[ a ].m_files[ 0 ].role == CAssetIngestPipeline::MissingRole;
        files[ relative ] = file;
    }
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScan::TakeBaseline( const CORE::CString& locationId, const SKnownPack& known, const CAssetPackRecord& pack, const TFileMap& disk, CAssetStorageScanReport& report )
{GUCEF_TRACE;

    TFileMap catalogue;
    if ( ASSETSTORE_STATUS_OK != ListCatalogueFiles( pack, catalogue ) )
    {
        ++report.failed;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, "the assets of the pack cannot be read" );
        return;
    }

    // by name and size only: a file of the size the catalogue has is taken to be that file, nothing is read
    TFileMap record( disk );
    UInt32 notInCatalogue = 0;
    UInt32 notFound = 0;
    UInt32 otherSize = 0;
    for ( TFileMap::iterator d=record.begin(); d!=record.end(); ++d )
    {
        TFileMap::const_iterator c = catalogue.find( (*d).first );
        if ( c == catalogue.end() || (*c).second.missing )
            ++notInCatalogue;
        else
        if ( (*c).second.sizeBytes != (*d).second.sizeBytes )
            ++otherSize;
        else
            (*d).second.digest = (*c).second.digest;
    }
    for ( TFileMap::const_iterator c=catalogue.begin(); c!=catalogue.end(); ++c )
        if ( !(*c).second.missing && disk.end() == disk.find( (*c).first ) )
            ++notFound;

    CORE::CString licenceNote;
    const bool licenceChanged = CheckLicence( pack, licenceNote );
    if ( licenceChanged )
    {
        ++report.licenceChanges;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionLicence, "the licence of the pack changed" );
        m_observer->OnPackChanged( pack.m_packId, false );
    }
    if ( ASSETSTORE_STATUS_OK != ReplaceFileRows( pack.m_packId, record ) || ASSETSTORE_STATUS_OK != SetBaselineTaken( pack.m_packId ) )
    {
        ++report.failed;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, "the files of the pack cannot be written to the catalogue" );
        return;
    }

    CORE::CString text;
    if ( notInCatalogue > 0 || notFound > 0 || otherSize > 0 )
    {
        text = "differs from the catalogue, not applied: " + CORE::ToString( notInCatalogue ) + " files not in the catalogue, " + CORE::ToString( notFound ) + " not found";
        if ( otherSize > 0 )
            text += ", " + CORE::ToString( otherSize ) + " of another size";
    }
    if ( !licenceNote.IsNULLOrEmpty() )
        text += ( text.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "; " ) ) + licenceNote;
    if ( text.IsNULLOrEmpty() )
    {
        if ( !licenceChanged )
            ++report.unchanged;
        return;
    }
    ++report.differs;
    report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionDiffers, text );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScan: Pack " << pack.m_packId << " (" << known.packFolder << "): " << text );
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::SetPackState( const CORE::CString& packId, TAssetPackState state, const CORE::CString& reason )
{GUCEF_TRACE;

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    MT::CScopeMutex indexLock( m_store.GetIndexLock(), IndexLockWaitMs( m_store ) );
    CORE::CDataTableQuery query;
    query.WhereEquals( "pack_id", CORE::CVariant( packId ) );
    CAssetCatalogue::TRowVector rows;
    const TAssetStoreStatus status = catalogue.Select( "packs", query, rows );
    if ( ASSETSTORE_STATUS_OK != status || rows.empty() )
        return ASSETSTORE_STATUS_OK != status ? status : ASSETSTORE_STATUS_NOT_FOUND;
    rows[ 0 ][ "state" ] = CORE::CVariant( CORE::CString( AssetPackStateToString( state ) ) );
    rows[ 0 ][ "state_reason" ] = CORE::CVariant( reason );
    return catalogue.Write( "packs", rows );
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::MarkMissing( const CAssetPackRecord& pack, const CORE::CString& reason )
{GUCEF_TRACE;

    CAssetCatalogue::TRow row;
    const TAssetStoreStatus loaded = LoadScanRow( pack.m_packId, row );
    if ( ASSETSTORE_STATUS_OK != loaded && ASSETSTORE_STATUS_NOT_FOUND != loaded )
        return false;
    row[ "state_before" ] = CORE::CVariant( CORE::CString( AssetPackStateToString( pack.m_state ) ) );
    if ( ASSETSTORE_STATUS_OK != StoreScanRow( pack.m_packId, row ) )
        return false;
    return ASSETSTORE_STATUS_OK == SetPackState( pack.m_packId, ASSETPACK_STATE_MISSING, reason );
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::RestoreMissing( CAssetPackRecord& pack )
{GUCEF_TRACE;

    CAssetCatalogue::TRow row;
    LoadScanRow( pack.m_packId, row );
    const CORE::CString before = CAssetCatalogue::GetText( row, "state_before" );
    TAssetPackState state = before.IsNULLOrEmpty() ? ASSETPACK_STATE_INGESTED : AssetPackStateFromString( before );
    if ( !AssetPackStateIsIngested( state ) )
        state = ASSETPACK_STATE_INGESTED;
    if ( ASSETSTORE_STATUS_OK != SetPackState( pack.m_packId, state, CORE::CString::Empty ) )
        return false;
    pack.m_state = state;
    pack.m_stateReason.Clear();
    row[ "state_before" ] = CORE::CVariant( CORE::CString::Empty );
    StoreScanRow( pack.m_packId, row );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CAssetStorageScan::ScanPack( const CORE::CString& locationId, const SKnownPack& known, CAssetStorageScanReport& report )
{GUCEF_TRACE;

    CAssetPackRecord pack;
    if ( ASSETSTORE_STATUS_OK != m_store.GetPack( known.packId, pack ) )
        return;     // removed while the run went on
    // whatever the files of the pack are: a licence record that the rules contradict is corrected
    const bool corrected = CorrectLicence( pack );
    if ( corrected )
    {
        ++report.licenceChanges;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionLicence, "the licence record of the pack was corrected to the class " + pack.m_licence.m_licenceClass );
        m_observer->OnPackChanged( pack.m_packId, false );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString root = m_store.GetLocationRoot( locationId );
    const CPackStorageLayout layout( pack.m_rootPath );
    const CORE::CString originalFolder = layout.GetOriginalFolder( root );
    const bool keepsOriginals = !( ASSETKEEP_CONVERTED == pack.m_keep && CAssetConversionRecord::OutcomeConverted == pack.m_conversion.outcome );

    TFileMap disk;
    const bool settled = ListPackFiles( originalFolder, disk );
    CAssetCatalogue::TRow scanRow;
    const TAssetStoreStatus loaded = LoadScanRow( pack.m_packId, scanRow );
    TFileMap rows;
    if ( ( ASSETSTORE_STATUS_OK != loaded && ASSETSTORE_STATUS_NOT_FOUND != loaded ) || ASSETSTORE_STATUS_OK != LoadFileRows( pack.m_packId, rows ) )
    {
        ++report.failed;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, "the files of the pack cannot be read from the catalogue" );
        return;
    }

    // the first look records the files and changes nothing
    if ( ASSETSTORE_STATUS_OK != loaded || !CAssetCatalogue::GetBool( scanRow, "baseline" ) )
    {
        if ( !IsLocationReachable( locationId ) )
            ReportUnreachable( locationId, known.packFolder, pack.m_packId, report );
        else
        if ( !settled )
        {
            ++report.settling;
            report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionSettling, "a file changed within the settle time: left for the next run" );
        }
        else
            TakeBaseline( locationId, known, pack, disk, report );
        return;
    }

    if ( !vfs.DirExists( originalFolder ) || ( disk.empty() && keepsOriginals ) )
    {
        // a folder that held nothing when its files were recorded has not lost anything
        bool held = false;
        for ( TFileMap::const_iterator row=rows.begin(); row!=rows.end() && !held; ++row )
            held = !(*row).second.missing;
        if ( !keepsOriginals || !held || ASSETPACK_STATE_MISSING == pack.m_state )
        {
            if ( !corrected )
                ++report.unchanged;     // the originals went by the keep policy, or this is known already
            return;
        }
        if ( !IsLocationReachable( locationId ) )
        {
            ReportUnreachable( locationId, known.packFolder, pack.m_packId, report );
            return;
        }
        const CORE::CString reason = "the folder original/" + known.packFolder + ( vfs.DirExists( originalFolder ) ? " has no files" : " is gone from the storage" );
        if ( MarkMissing( pack, reason ) )
        {
            ++report.missing;
            report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionMissing, reason );
            m_observer->OnPackChanged( pack.m_packId, false );
        }
        else
            ++report.failed;
        return;
    }
    if ( !settled )
    {
        ++report.settling;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionSettling, "a file changed within the settle time: left for the next run" );
        return;
    }

    bool recovered = false;
    if ( ASSETPACK_STATE_MISSING == pack.m_state )
    {
        if ( !RestoreMissing( pack ) )
        {
            ++report.failed;
            return;
        }
        recovered = true;
        ++report.recovered;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionRecovered, "the files of the pack are back" );
    }
    if ( !keepsOriginals )
    {
        if ( !corrected )
            ++report.unchanged;
        if ( recovered )
            m_observer->OnPackChanged( pack.m_packId, false );
        return;
    }

    // size and modification time first: only a file that is new, back or looks different is read
    CAssetIngestPipeline::TFileMap files;
    CORE::CString::StringSet changed;
    CORE::CString::StringSet removed;
    TFileMap dirty;
    for ( TFileMap::iterator d=disk.begin(); d!=disk.end(); ++d )
    {
        TFileMap::const_iterator row = rows.find( (*d).first );
        const bool same = row != rows.end() && !(*row).second.missing && (*row).second.sizeBytes == (*d).second.sizeBytes && (*row).second.modifiedMs == (*d).second.modifiedMs;
        if ( same )
            (*d).second.digest = (*row).second.digest;
        else
        {
            if ( IsCancelRequested() )
                return;
            UInt64 size = 0;
            if ( !CAssetDigest::ComputeVfsFileDigest( CPackStorageLayout::Join( originalFolder, (*d).first ), CAssetDigest::Sha256, (*d).second.digest, &size ) )
            {
                ++report.failed;
                report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, "the file " + (*d).first + " cannot be read" );
                return;
            }
            ++report.filesHashed;
            if ( row == rows.end() || (*row).second.missing || (*row).second.digest != (*d).second.digest )
                changed.insert( (*d).first );
            dirty[ (*d).first ] = (*d).second;
        }
        CAssetFileRecord file;
        file.path = (*d).first;
        file.sizeBytes = (*d).second.sizeBytes;
        file.digest = (*d).second.digest;
        files[ (*d).first ] = file;
    }
    for ( TFileMap::const_iterator row=rows.begin(); row!=rows.end(); ++row )
    {
        if ( disk.end() != disk.find( (*row).first ) )
            continue;
        SFile gone = (*row).second;
        if ( !gone.missing )
        {
            removed.insert( (*row).first );
            gone.missing = true;
            dirty[ (*row).first ] = gone;
        }
    }
    if ( !removed.empty() && !IsLocationReachable( locationId ) )
    {
        ReportUnreachable( locationId, known.packFolder, pack.m_packId, report );
        return;
    }

    UInt32 added = 0;
    UInt32 updated = 0;
    UInt32 vanished = 0;
    UInt32 returned = 0;
    if ( !changed.empty() || !removed.empty() )
    {
        // only what differs from the record of the files is applied: what already differed from the catalogue at the first look stays
        CORE::CString::StringSet scope( changed );
        scope.insert( removed.begin(), removed.end() );
        CAssetIngestPipeline pipeline( m_store, m_cancel );
        CORE::CString message;
        UInt32 hashed = 0;
        TAssetStoreStatus status = ASSETSTORE_STATUS_FAILED;
        try
        {
            status = pipeline.Refresh( pack, files, changed, scope, added, updated, vanished, returned, hashed, message );
        }
        catch ( const timeout_exception& )
        {
            // a lock that another thread held for too long is no fault of the pack: the run of the scan ends and is made again
            throw;
        }
        catch ( ... )
        {
            message = "an exception ended the update";
        }
        report.filesHashed += hashed;
        if ( ASSETSTORE_STATUS_OK != status )
        {
            if ( ASSETSTORE_STATUS_CANCELLED != status )
            {
                ++report.failed;
                report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, message );
            }
            return;
        }
    }
    if ( !dirty.empty() && ASSETSTORE_STATUS_OK != StoreFileRows( pack.m_packId, dirty ) )
    {
        ++report.failed;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, "the files of the pack cannot be written to the catalogue" );
        return;
    }

    const bool updatedPack = added > 0 || updated > 0 || vanished > 0 || returned > 0;
    if ( updatedPack )
    {
        report.filesAdded += added;
        report.filesChanged += updated;
        report.filesMissing += vanished;
        report.filesReturned += returned;
        ++report.updated;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionUpdated,
                    CORE::ToString( added ) + " added, " + CORE::ToString( updated ) + " changed, " + CORE::ToString( vanished ) + " missing, " + CORE::ToString( returned ) + " returned" );
        // the pack index follows the files
        CAssetPackIndexOptions indexOptions;
        indexOptions.reindex = true;
        CAssetPackIndexOutcome indexOutcome;
        const TAssetStoreStatus indexed = m_store.RunIndexPack( pack.m_packId, indexOptions, indexOutcome, m_cancel );
        if ( ASSETSTORE_STATUS_OK != indexed && ASSETSTORE_STATUS_UNSUPPORTED != indexed && ASSETSTORE_STATUS_CANCELLED != indexed )
            report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionFailed, "the pack index could not be made again: " + indexOutcome.message );
    }

    bool licenceChanged = false;
    CAssetPackRecord now;
    CORE::CString licenceNote;
    if ( ASSETSTORE_STATUS_OK == m_store.GetPack( pack.m_packId, now ) && CheckLicence( now, licenceNote ) )
    {
        licenceChanged = true;
        ++report.licenceChanges;
        report.Add( locationId, known.packFolder, pack.m_packId, CAssetStorageScanEntry::ActionLicence, "the licence of the pack changed" );
    }
    if ( !updatedPack && !recovered && !licenceChanged && !corrected )
        ++report.unchanged;
    else
        m_observer->OnPackChanged( pack.m_packId, false );
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::CheckLicence( const CAssetPackRecord& pack, CORE::CString& notApplied )
{GUCEF_TRACE;

    notApplied.Clear();
    // content from online stores keeps the licence of its store
    if ( pack.m_sourceId != CPrimaryAssetStoreSettings::DiskSourceId )
        return false;
    const CPackStorageLayout layout( pack.m_rootPath );
    const CORE::CString originalFolder = layout.GetOriginalFolder( m_store.GetLocationRoot( pack.m_locationId ) );
    const CAssetLicenceSettings licenceSettings = m_store.GetLicenceSettings();
    const CAssetStorageScanSettings scanSettings = m_store.GetStorageScanSettings();
    const CORE::CString fileBasis = CAssetManualLicenceResolver::MakeFileBasis( originalFolder );
    const CORE::CString settingsBasis = CAssetManualLicenceResolver::MakeSettingsBasis( layout.GetSiteFolder(), licenceSettings, scanSettings );

    CAssetCatalogue::TRow row;
    const TAssetStoreStatus loaded = LoadScanRow( pack.m_packId, row );
    if ( ASSETSTORE_STATUS_OK != loaded && ASSETSTORE_STATUS_NOT_FOUND != loaded )
        return false;
    CORE::CString origin = CAssetCatalogue::GetText( row, "licence_origin" );
    const bool first = origin.IsNULLOrEmpty();
    // a pack the scan sees for the first time that states no licence gets that of content placed by hand; a licence it
    // states stays until a licence file says something else
    if ( first )
        origin = "unknown" == pack.m_licence.m_licenceClass && pack.m_licence.m_url.IsNULLOrEmpty() && pack.m_licence.m_text.IsNULLOrEmpty() && pack.m_licence.m_name.IsNULLOrEmpty()
                 ? CAssetManualLicenceResolver::OriginDefault : CORE::CString( "stated" );
    const bool bySettings = "documents" != origin && "stated" != origin;
    const bool filesSame = fileBasis == CAssetCatalogue::GetText( row, "licence_files" );
    if ( !first && filesSame && ( !bySettings || settingsBasis == CAssetCatalogue::GetText( row, "licence_settings" ) ) )
        return false;

    bool changed = false;
    {
        CAssetLicence licence;
        CORE::CString resolved;
        CAssetManualLicenceResolver::Resolve( originalFolder, layout.GetSiteFolder(), m_store.GetVocabulary(), licenceSettings, scanSettings, licence, resolved );
        licenceSettings.ApplyAcquisitionTerms( licence, m_store.GetVocabulary() );
        const bool fromFile = CAssetManualLicenceResolver::OriginVendorSetting != resolved && CAssetManualLicenceResolver::OriginDefault != resolved;
        if ( bySettings || fromFile )
        {
            if ( !first || bySettings )
                origin = resolved;
            const bool differs = licence.m_licenceClass != pack.m_licence.m_licenceClass || licence.m_restrictions != pack.m_licence.m_restrictions || licence.m_name != pack.m_licence.m_name ||
                                 licence.m_url != pack.m_licence.m_url || licence.m_text != pack.m_licence.m_text;
            if ( differs && first )
                notApplied = "the licence of content placed by hand (class " + licence.m_licenceClass + ", from " + resolved +
                             ") is not applied: it follows at the next change of a licence file or of the licence settings";
            else
            if ( differs )
            {
                if ( ASSETSTORE_STATUS_OK != ApplyLicence( pack, licence ) )
                    return false;       // tried again at the next run
                changed = true;
            }
        }
    }
    row[ "licence_origin" ] = CORE::CVariant( origin );
    row[ "licence_files" ] = CORE::CVariant( fileBasis );
    row[ "licence_settings" ] = CORE::CVariant( "documents" != origin && "stated" != origin ? settingsBasis : CORE::CString::Empty );
    StoreScanRow( pack.m_packId, row );
    return changed;
}

/*-------------------------------------------------------------------------*/

bool
CAssetStorageScan::CorrectLicence( CAssetPackRecord& pack )
{GUCEF_TRACE;

    const CAssetLicenceSettings settings = m_store.GetLicenceSettings();
    if ( !CAssetLicenceSettings::IsNonCommercialClass( pack.m_licence.m_licenceClass ) )
        return false;
    // without the terms of the acquisition only a noncommercial record of content of an online store is judged again:
    // content placed by hand follows its licence files and settings. The record changes only when the rules call the
    // recorded name or address a licence that allows commercial use
    const bool placedByHand = pack.m_sourceId == CPrimaryAssetStoreSettings::DiskSourceId;
    if ( !settings.commercialAcquisitions && ( placedByHand || "noncommercial" != pack.m_licence.m_licenceClass ) )
        return false;

    CAssetStoreItem item;
    item.providerId = pack.m_sourceId;
    item.itemId = pack.m_sourceItemId;
    item.title = pack.m_title;
    item.licenceName = pack.m_licence.m_name;
    item.licenceUrl = pack.m_licence.m_url;
    item.licenceText = pack.m_licence.m_text;
    item.licenceRestrictions = pack.m_licence.m_restrictions;
    item.licenceRestrictions.erase( "noCommercialUse" );
    item.licenceRestrictions.erase( "editorialOnly" );
    item.licenceRestrictions.erase( "licenceToReview" );

    const CAssetVocabulary& vocabulary = m_store.GetVocabulary();
    CAssetLicence licence;
    TAssetStoreProviderPtr provider;
    if ( !placedByHand && CAssetStoreGlobal::Instance()->GetRegistry().TryGetProvider( pack.m_sourceId, provider ) && GUCEF_NULL != provider->GetMetadataNormalizer() )
        provider->GetMetadataNormalizer()->ClassifyItemLicence( item, vocabulary, licence );
    else
    {
        licence.m_name = item.licenceName;
        licence.m_url = item.licenceUrl;
        licence.m_text = item.licenceText;
        licence.m_restrictions = item.licenceRestrictions;
        vocabulary.ClassifyLicence( licence );
    }
    settings.ApplyAcquisitionTerms( licence, vocabulary );
    if ( CAssetLicenceSettings::IsNonCommercialClass( licence.m_licenceClass ) )
        return false;       // the rules say the same still

    // the record keeps what names the licence; the class and its flags are what was wrong
    CAssetLicence corrected( pack.m_licence );
    corrected.m_licenceClass = licence.m_licenceClass;
    corrected.m_restrictions = licence.m_restrictions;
    if ( ASSETSTORE_STATUS_OK != ApplyLicence( pack, corrected ) )
        return false;           // tried again at the next run
    const CORE::CString packId = pack.m_packId;
    if ( ASSETSTORE_STATUS_OK != m_store.GetPack( packId, pack ) )
        pack.m_licence = corrected;
    return true;
}

/*-------------------------------------------------------------------------*/

TAssetStoreStatus
CAssetStorageScan::ApplyLicence( const CAssetPackRecord& pack, const CAssetLicence& licence )
{GUCEF_TRACE;

    CAssetCatalogue& catalogue = m_store.GetCatalogue();
    CAssetPackRecord updated( pack );
    updated.m_licence = licence;
    if ( updated.m_licence.m_licenceId.IsNULLOrEmpty() )
        updated.m_licence.m_licenceId = updated.m_licence.MakeLicenceId();
    {
        MT::CScopeMutex indexLock( m_store.GetIndexLock(), IndexLockWaitMs( m_store ) );
        CAssetCatalogue::TRowVector licences( 1 );
        licences[ 0 ][ "licence_id" ] = CORE::CVariant( updated.m_licence.m_licenceId );
        licences[ 0 ][ "licence_class" ] = CORE::CVariant( updated.m_licence.m_licenceClass );
        licences[ 0 ][ "name" ] = CORE::CVariant( updated.m_licence.m_name );
        licences[ 0 ][ "url" ] = CORE::CVariant( updated.m_licence.m_url );
        licences[ 0 ][ "text" ] = CORE::CVariant( updated.m_licence.m_text );
        licences[ 0 ][ "restrictions" ] = CORE::CVariant( CAssetCatalogue::JoinSet( updated.m_licence.m_restrictions ) );
        TAssetStoreStatus status = catalogue.Write( "licences", licences );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
        CORE::CDataTableQuery facetQuery;
        facetQuery.WhereEquals( "object_id", CORE::CVariant( pack.m_packId ) );
        facetQuery.WhereEquals( "facet", CORE::CVariant( CORE::CString( "licenceRestriction" ) ) );
        status = catalogue.Delete( "facets", facetQuery );
        CAssetCatalogue::TRowVector facets;
        for ( CORE::CString::StringSet::const_iterator r=updated.m_licence.m_restrictions.begin(); r!=updated.m_licence.m_restrictions.end(); ++r )
        {
            CAssetCatalogue::TRow facet;
            facet[ "object_id" ] = CORE::CVariant( pack.m_packId );
            facet[ "facet" ] = CORE::CVariant( CORE::CString( "licenceRestriction" ) );
            facet[ "value" ] = CORE::CVariant( (*r) );
            facet[ "object_type" ] = CORE::CVariant( CORE::CString( "pack" ) );
            facet[ "pack_id" ] = CORE::CVariant( pack.m_packId );
            facets.push_back( facet );
        }
        if ( ASSETSTORE_STATUS_OK == status )
            status = catalogue.Write( "facets", facets );
        CORE::CDataTableQuery query;
        query.WhereEquals( "pack_id", CORE::CVariant( pack.m_packId ) );
        CAssetCatalogue::TRowVector rows;
        if ( ASSETSTORE_STATUS_OK == status )
            status = catalogue.Select( "packs", query, rows );
        if ( ASSETSTORE_STATUS_OK != status || rows.empty() )
            return ASSETSTORE_STATUS_OK != status ? status : ASSETSTORE_STATUS_NOT_FOUND;
        rows[ 0 ][ "licence_id" ] = CORE::CVariant( updated.m_licence.m_licenceId );
        rows[ 0 ][ "licence_class" ] = CORE::CVariant( updated.m_licence.m_licenceClass );
        rows[ 0 ][ "licence_restrictions" ] = CORE::CVariant( CAssetCatalogue::JoinSet( updated.m_licence.m_restrictions ) );
        if ( ASSETPACK_STATE_CONVERSION_REFUSED == pack.m_state )
        {
            rows[ 0 ][ "state" ] = CORE::CVariant( CORE::CString( AssetPackStateToString( ASSETPACK_STATE_CONVERSION_PENDING ) ) );
            rows[ 0 ][ "state_reason" ] = CORE::CVariant( CORE::CString( "the licence of the pack changed" ) );
        }
        status = catalogue.Write( "packs", rows );
        if ( ASSETSTORE_STATUS_OK != status )
            return status;
    }
    // the record the converter reads for what it converted already follows, so nothing is judged by the licence that was
    CIAssetConverterHook* hook = m_store.GetConverterHook();
    if ( GUCEF_NULL != hook )
    {
        const CPackStorageLayout layout( pack.m_rootPath );
        const CORE::CString intermediate = layout.GetIntermediateFolder( m_store.GetLocationRoot( pack.m_locationId ), hook->GetProfileName() );
        const TAssetStoreStatus status = hook->UpdateLicenceRecord( updated, intermediate );
        if ( ASSETSTORE_STATUS_OK != status && ASSETSTORE_STATUS_UNSUPPORTED != status )
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScan: The licence record of the converted files of pack " << pack.m_packId << " cannot be written" );
    }
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStorageScan: The licence of pack " << pack.m_packId << " is now of the class " << updated.m_licence.m_licenceClass );
    return ASSETSTORE_STATUS_OK;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
