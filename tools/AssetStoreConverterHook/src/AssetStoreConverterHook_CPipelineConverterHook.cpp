/*
 *  AssetStoreConverterHook: the converter pipeline as the conversion step of the primary asset store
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

#include <algorithm>

#ifndef GUCEF_MT_CSCOPEMUTEX_H
#include "gucefMT_CScopeMutex.h"
#define GUCEF_MT_CSCOPEMUTEX_H
#endif /* GUCEF_MT_CSCOPEMUTEX_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETNAMEHINTS_H
#include "gucefASSETSTORE_CAssetNameHints.h"
#define GUCEF_ASSETSTORE_CASSETNAMEHINTS_H
#endif /* GUCEF_ASSETSTORE_CASSETNAMEHINTS_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPIPELINE_H
#include "AssetConverterLib_CAssetPipeline.h"
#define ASSETCONVERTERLIB_CASSETPIPELINE_H
#endif /* ASSETCONVERTERLIB_CASSETPIPELINE_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#include "AssetConverterLib_CConversionReport.h"
#define ASSETCONVERTERLIB_CCONVERSIONREPORT_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H
#include "AssetStoreConverterHook_CPipelineOperationCall.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONCALL_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CLICENCERECORDBUILDER_H
#include "AssetStoreConverterHook_CLicenceRecordBuilder.h"
#define ASSETSTORECONVERTERHOOK_CLICENCERECORDBUILDER_H
#endif /* ASSETSTORECONVERTERHOOK_CLICENCERECORDBUILDER_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H
#include "gucefASSETSTORE_CAssetLicenceSettings.h"
#define GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H
#endif /* GUCEF_ASSETSTORE_CASSETLICENCESETTINGS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#include "gucefASSETSTORE_CPackStorageLayout.h"
#define GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H
#endif /* GUCEF_ASSETSTORE_CPACKSTORAGELAYOUT_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPACKINDEXOPERATIONS_H
#include "AssetStoreConverterHook_CPackIndexOperations.h"
#define ASSETSTORECONVERTERHOOK_CPACKINDEXOPERATIONS_H
#endif /* ASSETSTORECONVERTERHOOK_CPACKINDEXOPERATIONS_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#include "AssetConverterLib_CCookPhaseLock.h"
#define ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#endif /* ASSETCONVERTERLIB_CCOOKPHASELOCK_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#include "AssetStoreConverterHook_CPipelineConverterHook.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORECONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 MaxProblemsFromReport = 20;

/** Gives what the pipeline tells to the observer of the request, which is what the store gave */
class CRequestPipelineObserver : public ASSETCONVERTER::CIAssetPipelineObserver
{
    public:

    explicit CRequestPipelineObserver( ASSETSTORE::CIAssetConversionObserver* observer )
        : ASSETCONVERTER::CIAssetPipelineObserver()
        , m_observer( observer )
        , m_cookLock()
    {

    }

    virtual bool IsCancelRequested( void ) const GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        return GUCEF_NULL != m_observer && m_observer->IsCancelRequested();
    }

    virtual void OnAssetFinished( UInt32 done, UInt32 total, const CORE::CString& assetPath ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        CPipelineOperationRunner::ReportProgress( m_observer, done, total, assetPath );
    }

    virtual void OnPhase( ASSETCONVERTER::TPipelinePhase phase ) GUCEF_VIRTUAL_OVERRIDE
    {GUCEF_TRACE;

        m_cookLock.OnPhase( phase );
    }

    private:

    ASSETSTORE::CIAssetConversionObserver* m_observer;
    ASSETCONVERTER::CCookPhaseLock m_cookLock;
};

ASSETCONVERTER::CAssetPluginRegistry&
Plugins( void )
{
    return ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
}

CORE::CString
AbsoluteVfsPath( const CORE::CString& vfsPath )
{
    return "/" + ASSETCONVERTER::CVfsPaths::Normalize( vfsPath );
}

/** The converted file of the asset: the first extension of the list among its cooked files, else among its intermediate files */
bool
PickMainFile( const ASSETCONVERTER::CConversionReportEntry& entry, const CConverterHookSettings& settings, const CORE::CString& convertedFolder, const CORE::CString& cookedFolder, CORE::CString& relativePath, bool& inCookedFolder )
{
    for ( UInt32 pass=0; pass<2; ++pass )
    {
        for ( size_t e=0; e<settings.mainExtensions.size(); ++e )
        {
            for ( size_t f=0; f<entry.files.size(); ++f )
            {
                const ASSETCONVERTER::CConversionReportFile& file = entry.files[ f ];
                if ( file.IsCooked() != ( 0 == pass ) )
                    continue;
                if ( ASSETCONVERTER::CVfsPaths::ExtensionOf( file.path ) != settings.mainExtensions[ e ].Lowercase() )
                    continue;
                inCookedFolder = false;
                if ( !cookedFolder.IsNULLOrEmpty() && file.IsCooked() && ASSETCONVERTER::CVfsPaths::MakeRelative( cookedFolder, file.path, relativePath ) )
                {
                    inCookedFolder = true;
                    return true;
                }
                if ( ASSETCONVERTER::CVfsPaths::MakeRelative( convertedFolder, file.path, relativePath ) )
                    return true;
            }
        }
    }
    return false;
}

/**
 *  The cooked files a run that failed wrote: the files its report lists below the cooked folder, the folders that are left
 *  empty by that, and the reference graph, size report and script names of the folder
 */
void
RemoveCookedFilesOfRun( const ASSETCONVERTER::CConversionReport& report, const CORE::CString& cookedFolder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::Normalize( cookedFolder );
    CORE::CString::StringSet folders;
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        for ( size_t f=0; f<entries[ e ].files.size(); ++f )
        {
            const ASSETCONVERTER::CConversionReportFile& file = entries[ e ].files[ f ];
            CORE::CString relative;
            if ( !file.IsCooked() || !ASSETCONVERTER::CVfsPaths::MakeRelative( folder, file.path, relative ) )
                continue;
            vfs.DeleteFile( file.path, true );
            for ( CORE::CString parent = ASSETCONVERTER::CVfsPaths::FolderOf( relative ); !parent.IsNULLOrEmpty(); parent = ASSETCONVERTER::CVfsPaths::FolderOf( parent ) )
                folders.insert( parent );
        }
    }
    // the deepest folders first: a folder is only taken away when nothing is left in it
    for ( CORE::CString::StringSet::const_reverse_iterator i=folders.rbegin(); i!=folders.rend(); ++i )
    {
        const CORE::CString path = ASSETCONVERTER::CVfsPaths::Join( folder, (*i) );
        VFS::CVFS::TStringVector files, dirs;
        vfs.GetFileList( files, path, false, false, CORE::CString::Empty, 1 );
        vfs.GetDirList( dirs, path, false, false, CORE::CString::Empty, 1 );
        if ( files.empty() && dirs.empty() )
            vfs.DeleteDir( path, false );
    }
    vfs.DeleteFile( ASSETCONVERTER::CVfsPaths::Join( folder, "references.json" ), true );
    vfs.DeleteFile( ASSETCONVERTER::CVfsPaths::Join( folder, "sizes.json" ), true );
    vfs.DeleteFile( ASSETCONVERTER::CVfsPaths::Join( folder, "material-names.json" ), true );
}

/** What a run that failed leaves in the intermediate folder goes, but the licence record, the manifest and the report */
void
RemoveWorkOfFailedRun( const CORE::CString& folder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    VFS::CVFS::TStringVector names;
    vfs.GetDirList( names, folder, false, false, CORE::CString::Empty );
    for ( size_t n=0; n<names.size(); ++n )
    {
        const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( names[ n ] );
        if ( "licence" == name )
            continue;
        // the authored inputs (rig edit documents) are no work of a run: the folders that hold them keep them
        const CORE::CString subFolder = ASSETCONVERTER::CVfsPaths::Join( folder, name );
        VFS::CVFS::TStringVector files;
        vfs.GetFileList( files, subFolder, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
        bool authored = false;
        for ( size_t f=0; f<files.size() && !authored; ++f )
            authored = ASSETSTORE::CPackStorageLayout::IsAuthoredInput( files[ f ] );
        if ( !authored )
        {
            vfs.DeleteDir( subFolder, true );
            continue;
        }
        for ( size_t f=0; f<files.size(); ++f )
            if ( !ASSETSTORE::CPackStorageLayout::IsAuthoredInput( files[ f ] ) )
                vfs.DeleteFile( files[ f ], true );
    }
    names.clear();
    vfs.GetFileList( names, folder, false, false, CORE::CString::Empty, GUCEF_UINT32MAX );
    for ( size_t n=0; n<names.size(); ++n )
    {
        const CORE::CString name = ASSETCONVERTER::CVfsPaths::NameOf( names[ n ] );
        if ( "pack.assetpack.json" != name && "report.json" != name && "report.txt" != name && !ASSETSTORE::CPackStorageLayout::IsAuthoredInput( name ) )
            vfs.DeleteFile( ASSETCONVERTER::CVfsPaths::Join( folder, name ), true );
    }
}

/** The versions of the parts of the converter that made the conversion, "key/version" */
void
CollectConverters( const ASSETCONVERTER::CConversionReport& report, const CConverterHookSettings& settings, const CORE::CString::StringVector& cookTargets, CORE::CString::StringSet& converters )
{
    CORE::CString::StringSet keys;
    keys.insert( "converter:AssetConverterLib" );
    keys.insert( "exporter:" + settings.exporter );
    for ( size_t t=0; t<cookTargets.size(); ++t )
        keys.insert( "cooker:" + cookTargets[ t ] );
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
    for ( size_t e=0; e<entries.size(); ++e )
    {
        if ( entries[ e ].importer.IsNULLOrEmpty() )
            continue;
        keys.insert( "importer:" + entries[ e ].importer );
        ASSETCONVERTER::TAssetImporterPtr importer;
        if ( Plugins().TryGetImporter( entries[ e ].importer, importer ) )
        {
            CORE::CString::StringVector processors;
            importer->GetDefaultPostProcessors( processors );
            for ( size_t p=0; p<processors.size(); ++p )
                keys.insert( "postProcessor:" + processors[ p ] );
        }
    }
    for ( CORE::CString::StringSet::const_iterator k=keys.begin(); k!=keys.end(); ++k )
    {
        UInt32 version = 0;
        if ( ASSETCONVERTER::CAssetPipeline::GetCurrentPluginVersion( (*k), version ) )
            converters.insert( ASSETSTORE::CAssetConversionRecord::MakeConverterEntry( (*k), version ) );
    }
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPipelineConverterHook::CPipelineConverterHook( void )
    : ASSETSTORE::CIAssetConverterHook()
    , m_settings()
    , m_lock()
    , m_operations()
    , m_harvest()
    , m_packProjects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPipelineConverterHook::CPipelineConverterHook( const CConverterHookSettings& settings )
    : ASSETSTORE::CIAssetConverterHook()
    , m_settings( settings )
    , m_lock()
    , m_operations()
    , m_harvest()
    , m_packProjects()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPipelineConverterHook::~CPipelineConverterHook()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CPipelineConverterHook::SetSettings( const CConverterHookSettings& settings )
{GUCEF_TRACE;

    {
        MT::CScopeMutex lock( m_lock );
        m_settings = settings;
    }
    CORE::CString::StringVector missing;
    CheckCookTargets( missing );
}

/*-------------------------------------------------------------------------*/

void
CPipelineConverterHook::GetCookTargetsOfRun( const CConverterHookSettings& settings, CORE::CString::StringVector& targets )
{GUCEF_TRACE;

    CORE::CString::StringVector listed;
    settings.GetListedCookTargets( listed );
    targets.clear();
    for ( size_t t=0; t<listed.size(); ++t )
    {
        ASSETCONVERTER::TAssetCookerPtr cooker;
        if ( Plugins().TryGetCooker( listed[ t ], cooker ) )
            targets.push_back( listed[ t ] );
    }
    // no cooker for any listed target: the run keeps the list, so that it fails for the missing cooker as for a single target
    if ( targets.empty() )
        targets = listed;
}

/*-------------------------------------------------------------------------*/

bool
CPipelineConverterHook::CheckCookTargets( CORE::CString::StringVector& missing ) const
{GUCEF_TRACE;

    const CConverterHookSettings settings = GetSettings();
    CORE::CString::StringVector listed;
    settings.GetListedCookTargets( listed );
    missing.clear();
    for ( size_t t=0; t<listed.size(); ++t )
    {
        ASSETCONVERTER::TAssetCookerPtr cooker;
        if ( !Plugins().TryGetCooker( listed[ t ], cooker ) )
            missing.push_back( listed[ t ] );
    }
    const bool othersCooked = missing.size() < listed.size();
    for ( size_t m=0; m<missing.size(); ++m )
    {
        if ( othersCooked )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreConverterHook: The cook target " << missing[ m ] << " is listed in the settings and no cooker for it is loaded: the other targets are cooked" );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreConverterHook: The cook target " << missing[ m ] << " is listed in the settings and no cooker for it is loaded" );
        }
    }
    return missing.empty();
}

/*-------------------------------------------------------------------------*/

CConverterHookSettings
CPipelineConverterHook::GetSettings( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_settings;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPipelineConverterHook::GetName( void ) const
{GUCEF_TRACE;

    return "AssetConverterLib pipeline";
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPipelineConverterHook::GetProfileName( void ) const
{GUCEF_TRACE;

    MT::CScopeMutex lock( m_lock );
    return m_settings.cookProfile.m_name;
}

/*-------------------------------------------------------------------------*/

bool
CPipelineConverterHook::CanConvert( const ASSETSTORE::CAssetRecord& asset ) const
{GUCEF_TRACE;

    const CConverterHookSettings settings = GetSettings();
    if ( settings.convertibleKinds.end() == settings.convertibleKinds.find( asset.m_kind ) )
    {
        // a package of an engine (an Unreal .uasset or .umap: the store has no kind of its own for it) that an importer declares
        // as a package: that importer reads the package into the intermediate
        if ( asset.m_originalPath.IsNULLOrEmpty() || ASSETCONVERTER::ASSETKIND_PACKAGE != Plugins().GetKinds().GetKindOfPath( asset.m_originalPath ) )
            return false;
    }

    // an importer that is not loaded cannot convert anything
    GUCEF::vector< ASSETCONVERTER::TAssetImporterPtr > importers;
    Plugins().GetImporters( importers );
    return !importers.empty();
}

/*-------------------------------------------------------------------------*/

CORE::CString
CPipelineConverterHook::GetCookedResourcePath( const ASSETSTORE::CAssetConversionRequest& request, const ASSETSTORE::CAssetConversionTargetEntry& entry )
{GUCEF_TRACE;

    CORE::CString resourcePath = ASSETCONVERTER::CVfsPaths::Normalize( entry.cookedResourcePath );
    if ( !resourcePath.IsNULLOrEmpty() )
        return resourcePath;

    // the cooked folder of a pack of the store itself: the cooked files name each other by their path below the area of their target
    CORE::CString area = ASSETSTORE::CPackStorageLayout::GetTargetArea( entry.targetId );
    if ( area.IsNULLOrEmpty() )
        area = ASSETSTORE::CAssetTargetTable::DefaultTargetId == entry.targetId ? ASSETSTORE::CPackStorageLayout::CookedArea : entry.cookedPathPrefix;
    const ASSETSTORE::CPackStorageLayout layout( request.pack.m_rootPath );
    const CORE::CString cookedFolder = ASSETCONVERTER::CVfsPaths::Normalize( entry.cookedVfsFolder );
    if ( layout.IsAreaLayout() && !layout.GetPackFolder().IsNULLOrEmpty() && !area.IsNULLOrEmpty() &&
         cookedFolder.EndsWith( "/" + area + "/" + layout.GetPackFolder() ) )
        return layout.GetPackFolder();
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CPipelineConverterHook::BuildManifest( const ASSETSTORE::CAssetConversionRequest& request, ASSETCONVERTER::CAssetPackManifest& manifest, CORE::CString& problem ) const
{GUCEF_TRACE;

    const CConverterHookSettings settings = GetSettings();
    const CORE::CString convertedFolder = ASSETCONVERTER::CVfsPaths::Normalize( request.convertedVfsFolder );
    if ( convertedFolder.IsNULLOrEmpty() || request.sourceVfsPath.IsNULLOrEmpty() )
    {
        problem = "the request names no source or no folder for the converted files";
        return false;
    }
    manifest = ASSETCONVERTER::CAssetPackManifest();
    manifest.m_id = request.pack.m_packId;
    manifest.m_title = request.pack.m_title;
    manifest.m_store = request.pack.m_sourceId;
    manifest.m_licenceRecord = CLicenceRecordBuilder::GetRecordId( request.pack );
    manifest.m_licenceFolder = AbsoluteVfsPath( ASSETCONVERTER::CVfsPaths::Join( convertedFolder, "licence" ) );
    manifest.m_source = AbsoluteVfsPath( request.sourceVfsPath );
    manifest.m_importer = settings.importer.IsNULLOrEmpty() ? ASSETCONVERTER::CAssetPackManifest::AutoImporter : settings.importer;
    manifest.m_exporter = settings.exporter;
    CORE::CString::StringVector runTargets;
    GetCookTargetsOfRun( settings, runTargets );
    ASSETSTORE::TAssetConversionTargetEntryVector entries;
    request.GetTargetEntries( entries );
    // the entry of the default target is the folder of the manifest, the entries of the cooked targets are its target outputs
    size_t defaultEntry = 0;
    for ( size_t e=0; e<entries.size(); ++e )
        if ( ASSETSTORE::CAssetTargetTable::DefaultTargetId == entries[ e ].targetId )
            defaultEntry = e;
    const bool cookedApart = !entries.empty() && !entries[ defaultEntry ].cookedVfsFolder.IsNULLOrEmpty();
    if ( cookedApart )
    {
        // the intermediate files are the folder of the conversion, the cooked files of each profile a folder of the cooked area
        manifest.m_intermediate = AbsoluteVfsPath( convertedFolder );
        manifest.m_output = AbsoluteVfsPath( entries[ defaultEntry ].cookedVfsFolder );
        manifest.m_outputResourcePath = GetCookedResourcePath( request, entries[ defaultEntry ] );
        if ( !request.targetEntries.empty() )
        {
            for ( size_t t=0; t<runTargets.size(); ++t )
            {
                for ( size_t e=0; e<entries.size(); ++e )
                {
                    if ( entries[ e ].targetId == runTargets[ t ] && !entries[ e ].cookedVfsFolder.IsNULLOrEmpty() )
                    {
                        manifest.m_targetOutputs.push_back( ASSETCONVERTER::CAssetPackTargetOutput( runTargets[ t ], AbsoluteVfsPath( entries[ e ].cookedVfsFolder ), GetCookedResourcePath( request, entries[ e ] ) ) );
                        break;
                    }
                }
            }
        }
    }
    else
    {
        manifest.m_intermediate = AbsoluteVfsPath( ASSETCONVERTER::CVfsPaths::Join( convertedFolder, "intermediate" ) );

        // the cooked files of the profile go into the folder of the conversion itself when it is the folder of the profile
        // ("converted/<profile>"), else into the folder of the profile below it; one profile has no folder of its own below the output
        const bool profileFolder = ASSETCONVERTER::CVfsPaths::NameOf( convertedFolder ) == settings.cookProfile.m_name;
        manifest.m_output = AbsoluteVfsPath( profileFolder ? convertedFolder : ASSETCONVERTER::CVfsPaths::Join( convertedFolder, settings.cookProfile.m_name ) );
    }
    manifest.m_manifestFolder = convertedFolder;
    manifest.m_cookTargets = runTargets;
    manifest.m_cookProfiles.push_back( settings.cookProfile );
    return true;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPipelineConverterHook::UpdateLicenceRecord( const ASSETSTORE::CAssetPackRecord& pack, const CORE::CString& intermediateVfsFolder )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString folder = ASSETCONVERTER::CVfsPaths::Normalize( intermediateVfsFolder );
    const CORE::CString manifestPath = ASSETCONVERTER::CVfsPaths::Join( folder, "pack.assetpack.json" );
    CORE::CDataNode manifest;
    if ( !vfs.FileExists( manifestPath ) )
        return ASSETSTORE::ASSETSTORE_STATUS_OK;
    if ( !ASSETCONVERTER::CCanonicalJson::Load( manifestPath, manifest ) )
        return ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
    const CORE::CString recordId = CLicenceRecordBuilder::GetRecordId( pack );
    ASSETCONVERTER::CLicenceRecord licence;
    CORE::CString problem;
    if ( CLicenceRecordBuilder::Build( pack, GetSettings(), licence, problem ) )
    {
        const CORE::CString licenceFolder = ASSETCONVERTER::CVfsPaths::Join( folder, "licence" );
        if ( !vfs.DirExists( licenceFolder ) )
            vfs.CreateDir( licenceFolder );
        CORE::CDataNode licenceNode( "licence", GUCEF_DATATYPE_OBJECT );
        licence.Serialize( licenceNode );
        if ( !ASSETCONVERTER::CCanonicalJson::Store( ASSETCONVERTER::CVfsPaths::Join( licenceFolder, recordId + ".licence.json" ), licenceNode ) )
            return ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
    }
    // a pack without a licence record now names one that is not there: refused, and its content withheld
    manifest.SetAttribute( "licenceRecord", recordId );
    return ASSETCONVERTER::CCanonicalJson::Store( manifestPath, manifest ) ? ASSETSTORE::ASSETSTORE_STATUS_OK : ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPipelineConverterHook::ConvertPack( const ASSETSTORE::CAssetConversionRequest& request ,
                                     ASSETSTORE::TAssetRecordVector& assets             ,
                                     ASSETSTORE::CAssetConversionOutcome& outcome       )
{GUCEF_TRACE;

    const CConverterHookSettings settings = GetSettings();
    outcome.packId = request.pack.m_packId;
    outcome.record = ASSETSTORE::CAssetConversionRecord();
    outcome.record.profile = settings.cookProfile.m_name;
    const CORE::CString convertedFolder = ASSETCONVERTER::CVfsPaths::Normalize( request.convertedVfsFolder );

    // the licence decides first: nothing is written for a pack that is refused
    ASSETCONVERTER::CLicenceRecord licence;
    CORE::CString reason;
    const bool hasRecord = CLicenceRecordBuilder::Build( request.pack, settings, licence, reason );
    outcome.licenceBypass.Clear();
    if ( !hasRecord || !licence.AllowsConversion( reason ) )
    {
        if ( !request.bypassLicence )
        {
            outcome.status = ASSETSTORE::ASSETSTORE_STATUS_REFUSED;
            outcome.message = reason;
            outcome.record.reason = reason;
            GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStoreConverterHook: Pack " << request.pack.m_packId << " is not converted: " << reason );
            return outcome.status;
        }
        // the owner takes the responsibility: the record says what the licence says, and no record is made up for a pack that
        // has none, so what others are given of it is not affected
        outcome.licenceBypass = ASSETSTORE::CAssetLicenceSettings::MakeBypassNote( reason );
        outcome.record.reason = outcome.licenceBypass;
        outcome.problems.push_back( outcome.licenceBypass );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreConverterHook: Pack " << request.pack.m_packId << ": " << outcome.licenceBypass );
    }

    // the folders, the licence record and the manifest
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString licenceFolder = ASSETCONVERTER::CVfsPaths::Join( convertedFolder, "licence" );
    CORE::CString::StringVector folders;
    folders.push_back( convertedFolder );
    folders.push_back( licenceFolder );
    for ( size_t f=0; f<folders.size(); ++f )
    {
        CORE::CString parent = ASSETCONVERTER::CVfsPaths::FolderOf( folders[ f ] );
        CORE::CString::StringVector missing;
        while ( !parent.IsNULLOrEmpty() && !vfs.DirExists( parent ) )
        {
            missing.push_back( parent );
            parent = ASSETCONVERTER::CVfsPaths::FolderOf( parent );
        }
        for ( size_t m=missing.size(); m>0; --m )
            vfs.CreateDir( missing[ m-1 ] );
        if ( !vfs.DirExists( folders[ f ] ) && !vfs.CreateDir( folders[ f ] ) )
        {
            outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
            outcome.message = "the folder " + folders[ f ] + " cannot be made";
            return outcome.status;
        }
    }
    CORE::CDataNode licenceNode( "licence", GUCEF_DATATYPE_OBJECT );
    licence.Serialize( licenceNode );
    ASSETCONVERTER::CAssetPackManifest manifest;
    CORE::CString problem;
    if ( !BuildManifest( request, manifest, problem ) )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT;
        outcome.message = problem;
        return outcome.status;
    }
    CORE::CDataNode manifestNode( "assetpack", GUCEF_DATATYPE_OBJECT );
    manifest.Serialize( manifestNode );
    // a cook only run reads the intermediate of the pack and writes the cooked files elsewhere: the manifest and the licence
    // record of the intermediate stay as the conversion of the intermediate wrote them
    if ( !request.cookOnly &&
         ( ( hasRecord && !ASSETCONVERTER::CCanonicalJson::Store( manifest.GetLicenceRecordPath(), licenceNode ) ) ||
           !ASSETCONVERTER::CCanonicalJson::Store( ASSETCONVERTER::CVfsPaths::Join( convertedFolder, "pack.assetpack.json" ), manifestNode ) ) )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
        outcome.message = "the licence record and the manifest cannot be written in " + convertedFolder;
        return outcome.status;
    }

    // the run
    ASSETCONVERTER::CAssetPipelineOptions options;
    options.bypassLicence = !outcome.licenceBypass.IsNULLOrEmpty();
    options.reimport = request.reconvert && !request.cookOnly;
    // a reprocessing job of the service gives its share of the threads and a pool of its own; other runs use the settings
    options.threads = request.maxThreads > 0 ? request.maxThreads : settings.threads;
    options.threadPoolName = request.threadPoolName.IsNULLOrEmpty() ? settings.threadPoolName : request.threadPoolName;
    options.reportPath = request.reportVfsPath.IsNULLOrEmpty() ? ASSETCONVERTER::CVfsPaths::Join( convertedFolder, "report.json" ) : request.reportVfsPath;
    options.assetGlobs = request.assetGlobs;
    options.noCook = request.noCook && !request.cookOnly;
    // the authored inputs of the intermediate are the kinds of the adjustment kind table that are authored inputs
    ASSETSTORE::CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().GetAuthoredInputPlacements( options.authoredInputPlacements );
    if ( request.cookOnly )
    {
        options.mode = ASSETCONVERTER::PIPELINEMODE_COOK_ONLY;
        options.noIndex = true;
    }
    CRequestPipelineObserver observer( request.observer );
    options.observer = &observer;
    ASSETCONVERTER::CAssetPipeline pipeline;
    ASSETCONVERTER::CConversionReport report;
    bool clean = false;
    try
    {
        clean = pipeline.RunPack( manifest, options, report );
    }
    catch ( ... )
    {
        report.AddError( "AssetStoreConverterHook", request.pack.m_packId, "an exception ended the conversion" );
        clean = false;
    }

    // the counts and the versions, whatever the outcome
    outcome.record.reportPath = request.convertedPathPrefix + "/report.json";
    outcome.record.convertedCount = report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_CONVERTED );
    outcome.record.approximatedCount = report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_APPROXIMATED );
    outcome.record.cachedCount = report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_CACHED );
    outcome.record.skippedCount = report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_SKIPPED );
    outcome.record.failedCount = report.GetAssetCount( ASSETCONVERTER::ASSETSTATUS_FAILED );
    CORE::CString::StringVector runTargets;
    GetCookTargetsOfRun( settings, runTargets );
    CollectConverters( report, settings, runTargets, outcome.record.converters );

    if ( report.IsCancelled() )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
        outcome.message = "the conversion was cancelled";
        return outcome.status;
    }
    if ( report.IsRefused() )
    {
        // the pipeline's own check agrees with ours, unless the record changed in between
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_REFUSED;
        outcome.message = report.GetRefusalReason();
        outcome.record.reason = outcome.message;
        return outcome.status;
    }
    // what was asked for and is not answered, by name; a run that answers none of it did nothing and has failed
    const ASSETCONVERTER::CConversionReport::TUnmatchedVector& unmatched = report.GetUnmatchedRequests();
    CORE::CString unmatchedText;
    bool anyMissing = false;
    for ( size_t u=0; u<unmatched.size() && u<MaxProblemsFromReport; ++u )
    {
        const CORE::CString text = "\"" + unmatched[ u ].request + "\" was asked for: " + unmatched[ u ].reason;
        outcome.problems.push_back( text );
        unmatchedText += ( unmatchedText.IsNULLOrEmpty() ? CORE::CString::Empty : CORE::CString( "; " ) ) + text;
        anyMissing = anyMissing || unmatched[ u ].missing;
    }
    if ( unmatched.size() > MaxProblemsFromReport )
        unmatchedText += "; and " + CORE::ToString( (UInt32) ( unmatched.size() - MaxProblemsFromReport ) ) + " more";
    if ( report.HasNothingMatched() )
    {
        // not a failed conversion of the pack: its record and its outputs stay as they are
        outcome.status = anyMissing ? ASSETSTORE::ASSETSTORE_STATUS_NOT_FOUND : ASSETSTORE::ASSETSTORE_STATUS_UNSUPPORTED;
        outcome.message = "nothing was converted: " + unmatchedText;
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetStoreConverterHook: Pack " << request.pack.m_packId << ": " << outcome.message );
        return outcome.status;
    }
    bool failedRun = false;
    if ( !clean )
    {
        // the errors of the report, a few of them, then what the run wrote goes unless it would take an earlier conversion with it
        failedRun = true;
        UInt32 errors = 0;
        const ASSETCONVERTER::CConversionReport::TEntryVector& entries = report.GetEntries();
        for ( size_t e=0; e<entries.size(); ++e )
        {
            for ( size_t i=0; i<entries[ e ].items.size(); ++i )
            {
                if ( ASSETCONVERTER::REPORTITEM_ERROR != entries[ e ].items[ i ].kind )
                    continue;
                if ( errors < MaxProblemsFromReport )
                    outcome.problems.push_back( ( entries[ e ].assetPath.IsNULLOrEmpty() ? CORE::CString( "pack" ) : entries[ e ].assetPath ) + ": " + entries[ e ].items[ i ].message );
                ++errors;
            }
        }
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_FAILED;
        outcome.message = CORE::ToString( errors ) + " error(s) in the conversion report" + ( outcome.problems.empty() ? CORE::CString::Empty : ", the first: " + outcome.problems[ 0 ] );
        if ( request.keepPartialResult )
        {
            // the caller takes what converted: the assets are mapped below, nothing is taken away
        }
        else
        if ( ASSETSTORE::CAssetConversionRecord::OutcomeConverted != request.pack.m_conversion.outcome )
        {
            // the cooked files of the run are those its report lists (they are below the folders of the assets and the texture folders
            // of the pack), with the documents of the profile folder beside them
            const CORE::CString profileFolder = request.cookedVfsFolder.IsNULLOrEmpty() ? convertedFolder : ASSETCONVERTER::CVfsPaths::Normalize( request.cookedVfsFolder );
            RemoveCookedFilesOfRun( report, profileFolder );
            // the run cooked for its other targets as well, each in the cooked area of the target
            ASSETSTORE::TAssetConversionTargetEntryVector targetEntries;
            request.GetTargetEntries( targetEntries );
            for ( size_t t=0; t<targetEntries.size(); ++t )
            {
                const CORE::CString targetFolder = ASSETCONVERTER::CVfsPaths::Normalize( targetEntries[ t ].cookedVfsFolder );
                if ( !targetFolder.IsNULLOrEmpty() && targetFolder != profileFolder && runTargets.end() != std::find( runTargets.begin(), runTargets.end(), targetEntries[ t ].targetId ) )
                    RemoveCookedFilesOfRun( report, targetFolder );
            }
            if ( request.cookedVfsFolder.IsNULLOrEmpty() )
                vfs.DeleteDir( ASSETCONVERTER::CVfsPaths::Join( convertedFolder, "intermediate" ), true );
            else
            {
                // the intermediate folder holds the licence record, the manifest and the report as well: they stay
                RemoveWorkOfFailedRun( convertedFolder );
            }
        }
        if ( !request.keepPartialResult )
            return outcome.status;
    }

    const CORE::CString cookedFolder = ASSETCONVERTER::CVfsPaths::Normalize( request.cookedVfsFolder );
    // the assets that converted: their main file and its format
    UInt32 mapped = 0;
    for ( size_t a=0; a<assets.size(); ++a )
    {
        assets[ a ].m_convertedPath.Clear();
        assets[ a ].m_convertedFormat.Clear();
        const CORE::CString sourcePath = request.GetSourceRelativePath( assets[ a ] );
        if ( sourcePath.IsNULLOrEmpty() )
            continue;
        const ASSETCONVERTER::CConversionReportEntry* entry = report.FindEntry( sourcePath );
        if ( GUCEF_NULL == entry )
            continue;
        const ASSETCONVERTER::TAssetStatus status = entry->GetStatus();
        if ( ASSETCONVERTER::ASSETSTATUS_CONVERTED != status && ASSETCONVERTER::ASSETSTATUS_APPROXIMATED != status && ASSETCONVERTER::ASSETSTATUS_CACHED != status )
            continue;
        CORE::CString relative;
        bool inCookedFolder = false;
        if ( !PickMainFile( *entry, settings, convertedFolder, cookedFolder, relative, inCookedFolder ) )
            continue;
        assets[ a ].m_convertedPath = ( inCookedFolder ? request.cookedPathPrefix : request.convertedPathPrefix ) + "/" + relative;
        assets[ a ].m_convertedFormat = ASSETSTORE::CAssetNameHints::FormatFromExtension( ASSETCONVERTER::CVfsPaths::ExtensionOf( relative ) );
        ++mapped;
    }
    if ( outcome.record.approximatedCount > 0 )
        outcome.problems.push_back( CORE::ToString( outcome.record.approximatedCount ) + " asset(s) converted with approximations, see the conversion report" );
    if ( outcome.record.skippedCount > 0 )
        outcome.problems.push_back( CORE::ToString( outcome.record.skippedCount ) + " asset(s) skipped by the converter, see the conversion report" );
    if ( failedRun )
    {
        // a run with errors whose result the caller keeps: the outcome stays FAILED with the assets that converted mapped
        outcome.problems.push_back( CORE::ToString( mapped ) + " asset(s) converted in the run with errors" );
        return outcome.status;
    }
    outcome.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    outcome.message = CORE::ToString( mapped ) + " asset(s) converted";
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStoreConverterHook: Pack " << request.pack.m_packId << ": " << outcome.message );
    return outcome.status;
}

/*-------------------------------------------------------------------------*/

bool
CPipelineConverterHook::IsConversionStale( const ASSETSTORE::CAssetConversionRecord& recorded, CORE::CString& reason ) const
{GUCEF_TRACE;

    const CConverterHookSettings settings = GetSettings();
    CORE::CString::StringVector runTargets;
    GetCookTargetsOfRun( settings, runTargets );
    CORE::CString::StringSet recordedCookers;
    for ( CORE::CString::StringSet::const_iterator e=recorded.converters.begin(); e!=recorded.converters.end(); ++e )
    {
        CORE::CString key;
        UInt32 recordedVersion = 0;
        if ( !ASSETSTORE::CAssetConversionRecord::ParseConverterEntry( (*e), key, recordedVersion ) )
            continue;
        if ( 0 == key.HasSubstr( "cooker:", true ) )
            recordedCookers.insert( key );
        UInt32 currentVersion = 0;
        if ( !ASSETCONVERTER::CAssetPipeline::GetCurrentPluginVersion( key, currentVersion ) )
        {
            reason = key + " that made the conversion (version " + CORE::ToString( recordedVersion ) + ") is not loaded";
            return true;
        }
        if ( currentVersion != recordedVersion )
        {
            reason = key + " is at version " + CORE::ToString( currentVersion ) + ", the conversion was made with version " + CORE::ToString( recordedVersion );
            return true;
        }
    }
    // a listed target the conversion was not cooked for: only that target is cooked by the next conversion
    for ( size_t t=0; t<runTargets.size(); ++t )
    {
        if ( recordedCookers.end() == recordedCookers.find( "cooker:" + runTargets[ t ] ) )
        {
            reason = "the cook target " + runTargets[ t ] + " was added since the conversion";
            return true;
        }
    }
    if ( runTargets.empty() && !recordedCookers.empty() )
    {
        reason = "the conversion has cooked files, the settings have no cook target now";
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CPipelineConverterHook::SetOperationSettings( const CPipelineOperationSettings& settings )
{GUCEF_TRACE;

    m_operations.SetSettings( settings );
}

/*-------------------------------------------------------------------------*/

CPipelineOperationSettings
CPipelineConverterHook::GetOperationSettings( void ) const
{GUCEF_TRACE;

    return m_operations.GetSettings();
}

/*-------------------------------------------------------------------------*/

const CPipelineOperationRunner&
CPipelineConverterHook::GetOperationRunner( void ) const
{GUCEF_TRACE;

    return m_operations;
}

/*-------------------------------------------------------------------------*/

CPackProjectHookOperations&
CPipelineConverterHook::GetPackProjectOperations( void )
{GUCEF_TRACE;

    return m_packProjects;
}

/*-------------------------------------------------------------------------*/

bool
CPipelineConverterHook::SupportsPipelineOperation( const CORE::CString& operation ) const
{GUCEF_TRACE;

    return CClipHarvestOperations::IsHarvestOperation( operation ) || CPackProjectHookOperations::IsSupported( operation ) || m_operations.IsSupported( operation );
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPipelineConverterHook::RunPipelineOperation( const ASSETSTORE::CAssetPipelineRequest& request    ,
                                              ASSETSTORE::CIAssetConversionObserver* observer     ,
                                              ASSETSTORE::CAssetServiceDocument& result           )
{GUCEF_TRACE;

    // the clip harvest needs no converter pack and no settings of the pipeline operations
    if ( CClipHarvestOperations::IsHarvestOperation( request.operation ) )
        return m_harvest.Run( request, observer, result );
    if ( CPackProjectHookOperations::IsSupported( request.operation ) )
    {
        result.Clear();
        CPipelineOperationCall call( request, observer, result, GetOperationSettings() );
        return m_packProjects.Run( call );
    }
    const CConverterHookSettings settings = GetSettings();
    return m_operations.Run( request, observer, result, settings.threadPoolName, settings.threads );
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPipelineConverterHook::BuildPackIndex( const ASSETSTORE::CAssetPackIndexRequest& request ,
                                        ASSETSTORE::CAssetPackIndexOutcome& outcome       )
{GUCEF_TRACE;

    return CPackIndexOperations::Build( *this, request, outcome );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
