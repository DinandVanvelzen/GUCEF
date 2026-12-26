/*
 *  AssetWorkbenchLib: turns one asset of a pack into files the views read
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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVFILEUTILS_H
#include "dvfileutils.h"
#define GUCEF_CORE_DVFILEUTILS_H
#endif /* GUCEF_CORE_DVFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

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

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERSIONJOB_H
#include "AssetConverterLib_CAssetConversionJob.h"
#define ASSETCONVERTERLIB_CASSETCONVERSIONJOB_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERSIONJOB_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#include "AssetConverterLib_CImportSettingsBuilder.h"
#define ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#endif /* ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#include "AssetConverterLib_CSurfaceImportance.h"
#define ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H
#endif /* ASSETCONVERTERLIB_CSURFACEIMPORTANCE_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#include "gucefASSETSTORE_CAssetTargetTable.h"
#define GUCEF_ASSETSTORE_CASSETTARGETTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETTARGETTABLE_H ? */

#ifndef ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#include "AssetWorkbenchLib_CAssetTypeResolver.h"
#define ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H
#endif /* ASSETWORKBENCHLIB_CASSETTYPERESOLVER_H ? */

#ifndef ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#include "AssetWorkbenchLib_CCookedOutputResolver.h"
#define ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H
#endif /* ASSETWORKBENCHLIB_CCOOKEDOUTPUTRESOLVER_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#include "AssetConverterLib_CCookPhaseLock.h"
#define ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#endif /* ASSETCONVERTERLIB_CCOOKPHASELOCK_H ? */

#include "AssetWorkbenchLib_CPackAssetConverter.h"
#include "AssetWorkbenchLib_CPackPreviewPostProcessor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CPackAssetConverter::SRequest::SRequest( void )
    : converter(), sourceFolder(), sourceDisk(), assetPath(), cacheFolder(), id(), cookTarget( "ogre" ), cookTargets(), cook( false ), force( false ), mergeStatic( false ), staticPreview( false ), simplify( "simplify", GUCEF_DATATYPE_OBJECT ), transfer( "transfer", GUCEF_DATATYPE_OBJECT )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CPackAssetConverter::SResult::SResult( void )
    : ok( false ), problem(), mainFile(), sidecarFile(), files(), sidecar(), warningCount( 0 ), errorCount( 0 ), summary(), cookedTargets(), cookedScenes(), skippedTargets(), reductions()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CORE::CString CPackAssetConverter::GetCacheMountPoint( const SRequest& request ) { return "wbpw_" + request.id; }
CORE::CString CPackAssetConverter::GetSourceMountPoint( const SRequest& request ) { return "wbps_" + request.id; }

/*-------------------------------------------------------------------------*/

CORE::CString
CPackAssetConverter::GetCookOutputFolder( const SRequest& request, const CORE::CString& target )
{GUCEF_TRACE;

    const CORE::CString desktop = ASSETCONVERTER::CVfsPaths::Join( ASSETCONVERTER::CVfsPaths::Join( GetCacheMountPoint( request ), "out" ), "desktop" );
    if ( target.IsNULLOrEmpty() || target.Lowercase() == ASSETSTORE::CAssetTargetTable::DefaultTargetId )
        return desktop;
    return ASSETCONVERTER::CVfsPaths::Join( desktop, target.Lowercase() );
}

/*-------------------------------------------------------------------------*/

void
CPackAssetConverter::GetCookTargets( const SRequest& request, CORE::CString::StringVector& targets, CORE::CString::StringVector& missing )
{GUCEF_TRACE;

    targets.clear();
    missing.clear();
    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
        return;
    ASSETCONVERTER::CAssetPluginRegistry& registry = global->GetPluginRegistry();

    CORE::CString::StringVector wanted;
    wanted.push_back( request.cookTarget.IsNULLOrEmpty() ? CORE::CString( ASSETSTORE::CAssetTargetTable::DefaultTargetId ) : request.cookTarget );
    if ( request.cookTargets.empty() )
    {
        CORE::CString::StringVector registered;
        registry.GetCookers().GetRegisteredObjNames( registered );
        std::sort( registered.begin(), registered.end() );
        wanted.insert( wanted.end(), registered.begin(), registered.end() );
    }
    else
    {
        wanted.insert( wanted.end(), request.cookTargets.begin(), request.cookTargets.end() );
    }

    for ( size_t i=0; i<wanted.size(); ++i )
    {
        const CORE::CString target = registry.ResolveCookerName( wanted[ i ].Trim( true ).Trim( false ).Lowercase() );
        if ( target.IsNULLOrEmpty() )
            continue;
        bool known = false;
        for ( size_t k=0; k<targets.size() && !known; ++k )
            known = targets[ k ] == target;
        for ( size_t k=0; k<missing.size() && !known; ++k )
            known = missing[ k ].HasSubstr( target + ": " ) == 0;
        if ( known )
            continue;
        ASSETCONVERTER::TAssetCookerPtr cooker;
        if ( registry.TryGetCooker( target, cooker ) )
            targets.push_back( target );
        else
            missing.push_back( target + ": the " + CCookedOutputResolver::GetCookTargetEngineName( target ) + " cooker plugin is not loaded" );
    }
}

/*-------------------------------------------------------------------------*/

namespace {

/** The file written into a cache folder when it is mounted: finding it through the mount tells which folder the mount is of */
const char* const MountMarkerName = "wbmount.marker";

bool
IsMountOfFolder( VFS::CVFS& vfs, const CORE::CString& mountPoint, const CORE::CString& folder )
{
    CORE::CString actual;
    if ( !vfs.GetActualFilePath( mountPoint + "/" + MountMarkerName, actual ) )
        return false;
    CORE::CString wanted = folder;
    CORE::AppendToPath( wanted, MountMarkerName );
    return CORE::RelativePath( actual ).ReplaceChar( '\\', '/' ) == CORE::RelativePath( wanted ).ReplaceChar( '\\', '/' );
}

}

/*-------------------------------------------------------------------------*/

bool
CPackAssetConverter::Mount( const SRequest& request )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString cache = CORE::RelativePath( request.cacheFolder );
    if ( !CORE::DirExists( cache ) )
        CORE::CreateDirs( cache );
    if ( vfs.IsMountedArchive( GetCacheMountPoint( request ) ) )
    {
        // the mount of the same pack id can be of another cache folder (the cache moved, another workbench in the process): that one is stale.
        // A mount of this folder stays: mounting it again would take it from under a conversion or a load that reads it on its thread
        if ( IsMountOfFolder( vfs, GetCacheMountPoint( request ), cache ) )
            return true;
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "CPackAssetConverter: The mount " << GetCacheMountPoint( request ) << " is of another folder than " << cache << ": it is mounted again" );
        Unmount( request );
    }
    if ( !vfs.MountArchive( "AssetWorkbench/pack/" + request.id + "/w", cache, VFS::CVFS::FileSystemArchiveTypeName, GetCacheMountPoint( request ), true, false, cache ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPackAssetConverter: The cache folder " << cache << " cannot be mounted" );
        return false;
    }
    CORE::CDynamicBuffer marker;
    marker.Append( "1", 1 );
    vfs.StoreAsFile( GetCacheMountPoint( request ) + "/" + MountMarkerName, marker, 0, true );
    if ( !request.sourceDisk.IsNULLOrEmpty() )
    {
        const CORE::CString folder = CORE::StripFilename( CORE::RelativePath( request.sourceDisk ) );
        if ( !vfs.MountArchive( "AssetWorkbench/pack/" + request.id + "/s", folder, VFS::CVFS::FileSystemArchiveTypeName, GetSourceMountPoint( request ), false, false, folder ) )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "CPackAssetConverter: The folder " << folder << " of the source cannot be mounted" );
            vfs.UnmountArchiveByName( "AssetWorkbench/pack/" + request.id + "/w" );
            return false;
        }
    }
    return true;
}

/*-------------------------------------------------------------------------*/

void
CPackAssetConverter::Unmount( const SRequest& request )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !request.sourceDisk.IsNULLOrEmpty() )
        vfs.UnmountArchiveByName( "AssetWorkbench/pack/" + request.id + "/s" );
    vfs.UnmountArchiveByName( "AssetWorkbench/pack/" + request.id + "/w" );
}

/*-------------------------------------------------------------------------*/

namespace {

/** The index of the longest of the normalised folders (each ends in a slash) that holds the path; -1 when none does */
Int32
FindFolderOfPath( const CORE::CString::StringVector& folders, const CORE::CString& path )
{GUCEF_TRACE;

    const CORE::CString normalised = ASSETCONVERTER::CVfsPaths::Normalize( path );
    Int32 found = -1;
    UInt32 foundLength = 0;
    for ( size_t i=0; i<folders.size(); ++i )
        if ( folders[ i ].Length() > foundLength && 0 == normalised.HasSubstr( folders[ i ], true ) )
        {
            found = (Int32) i;
            foundLength = folders[ i ].Length();
        }
    return found;
}

}

/*-------------------------------------------------------------------------*/

namespace {

/** What the importers of a long conversion look at: the load control of the job tells when the user cancelled or something else was opened */
bool
IsControlCancelled( void* context )
{
    return GUCEF_NULL != context && static_cast< const CAssetLoadControl* >( context )->IsCancelled();
}

void
ReportControlProgress( void* context, Float32 fraction )
{
    if ( GUCEF_NULL != context )
        static_cast< CAssetLoadControl* >( context )->SetProgress( fraction );
}

}

/*-------------------------------------------------------------------------*/

bool
CPackAssetConverter::CopyModel( const SRequest& request, const CORE::CString& destinationVfsFolder, CORE::CString::StringVector& copied, CORE::CString& problem )
{GUCEF_TRACE;

    copied.clear();
    const CORE::CString intermediate = "/" + GetCacheMountPoint( request ) + "/intermediate";
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    // the glTF with its buffer and textures: everything of the intermediate that is not a description of the conversion
    VFS::CVFS::TStringVector files;
    if ( !vfs.GetFileList( files, intermediate, true, true, CORE::CString::Empty ) )
    {
        problem = "The converted files cannot be listed";
        return false;
    }
    const CORE::CString prefix = ASSETCONVERTER::CVfsPaths::Normalize( intermediate ) + "/";
    // the glTF says which files it needs: the pictures that were taken out of the source for the conversion are not among them
    CORE::CString model;
    for ( size_t i=0; i<files.size(); ++i )
    {
        if ( "gltf" != ASSETCONVERTER::CVfsPaths::ExtensionOf( files[ i ] ).Lowercase() )
            continue;
        CORE::CString path = ASSETCONVERTER::CVfsPaths::Normalize( files[ i ] );
        if ( 0 != path.HasSubstr( prefix, true ) )
            path = prefix + path;
        CORE::CDynamicBuffer buffer;
        if ( vfs.LoadFile( buffer, "/" + path, "rb" ) && buffer.GetDataSize() > 0 )
        {
            const char* bytes = static_cast< const char* >( buffer.GetConstBufferPtr() );
            GUCEF::vector< char > text( bytes, bytes + buffer.GetDataSize() );
            text.push_back( '\0' );
            model += CORE::CString( &text[ 0 ], (UInt32) text.size(), true );
        }
    }
    bool hasModel = false;
    for ( size_t i=0; i<files.size(); ++i )
    {
        CORE::CString relative = ASSETCONVERTER::CVfsPaths::Normalize( files[ i ] );
        if ( 0 == relative.HasSubstr( prefix, true ) )
            relative = relative.SubstrToIndex( prefix.Length(), false );
        const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( relative ).Lowercase();
        if ( relative.IsNULLOrEmpty() || "json" == extension || "tmp" == extension ||
             ( 0 == relative.HasSubstr( "embedded/", true ) && model.HasSubstr( relative, true ) < 0 ) )
            continue;
        const CORE::CString target = ASSETCONVERTER::CVfsPaths::Join( destinationVfsFolder, relative );
        if ( relative.HasChar( '/', true ) >= 0 )
            vfs.CreateDir( "/" + ASSETCONVERTER::CVfsPaths::FolderOf( target ) );
        if ( !vfs.CopyFileContent( "/" + prefix + relative, "/" + ASSETCONVERTER::CVfsPaths::Normalize( target ), true ) )
        {
            problem = "The file " + relative + " cannot be written to the export folder";
            return false;
        }
        if ( "gltf" == extension || "glb" == extension )
        {
            copied.insert( copied.begin(), relative );
            hasModel = true;
        }
        else
            copied.push_back( relative );
    }
    if ( !hasModel )
    {
        problem = "The conversion made no glTF file";
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CPackAssetConverter::Convert( const SRequest& request, SResult& result, const CAssetLoadControl* control )
{GUCEF_TRACE;

    result = SResult();
    ASSETCONVERTER::CAssetConverterGlobal* global = ASSETCONVERTER::CAssetConverterGlobal::Instance();
    if ( GUCEF_NULL == global )
    {
        result.problem = "The asset converter is not available";
        return false;
    }
    ASSETCONVERTER::CAssetPluginRegistry& registry = global->GetPluginRegistry();
    ASSETCONVERTER::TAssetImporterPtr importer;
    ASSETCONVERTER::TAssetExporterPtr exporter;
    if ( !registry.TryGetImporter( request.converter, importer ) )
    {
        result.problem = "The converter plugin " + request.converter + " is not loaded";
        return false;
    }
    if ( !registry.TryGetExporter( "gltf", exporter ) )
    {
        result.problem = "The glTF exporter plugin is not loaded";
        return false;
    }

    // the cookers are wanted before the import: their versions are part of the key of the cache entry
    ASSETCONVERTER::TAssetCookerPtr cooker;
    CORE::CString::StringVector cookTargets;
    typedef GUCEF::vector< ASSETCONVERTER::TAssetCookerPtr > TCookerVector;
    TCookerVector cookerList;
    if ( request.cook )
    {
        if ( !registry.TryGetCooker( request.cookTarget, cooker ) )
        {
            result.problem = "The " + CCookedOutputResolver::GetCookTargetEngineName( request.cookTarget ) + " cooker plugin is not loaded";
            return false;
        }
        CORE::CString::StringVector missing;
        GetCookTargets( request, cookTargets, missing );
        for ( size_t i=0; i<missing.size(); ++i )
        {
            result.skippedTargets.push_back( missing[ i ] );
            ++result.warningCount;
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPackAssetConverter: The cook of " << request.assetPath << " leaves out the target " << missing[ i ] );
        }
        for ( size_t i=0; i<cookTargets.size(); ++i )
        {
            ASSETCONVERTER::TAssetCookerPtr listed;
            registry.TryGetCooker( cookTargets[ i ], listed );
            cookerList.push_back( listed );
        }
    }

    const CORE::CString cacheRoot = "/" + GetCacheMountPoint( request );
    ASSETCONVERTER::CAssetPackManifest manifest;
    manifest.id = "wbpack_" + request.id;
    manifest.title = manifest.id;
    manifest.importer = request.converter;
    manifest.exporter = "gltf";
    manifest.intermediate = cacheRoot + "/intermediate";
    manifest.output = cacheRoot + "/out";
    if ( request.sourceDisk.IsNULLOrEmpty() )
    {
        manifest.source = request.sourceFolder.IsNULLOrEmpty() || '/' == request.sourceFolder[ 0 ] ? request.sourceFolder : "/" + request.sourceFolder;
    }
    else
    {
        manifest.source = "/" + GetSourceMountPoint( request );
        manifest.include.push_back( request.assetPath );
    }

    if ( request.simplify.AttributeBegin() != request.simplify.AttributeEnd() )
    {
        manifest.rules.SetNodeType( GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* simplify = manifest.rules.AddChild( ASSETCONVERTER::CSimplifyMeshesPostProcessor::TypeName, GUCEF_DATATYPE_OBJECT );
        ASSETCONVERTER::CImportSettingsBuilder::Merge( *simplify, request.simplify );
        if ( request.importance.HasChildren() )
        {
            manifest.rules.DelChild( ASSETCONVERTER::CSurfaceImportance::SettingsName );
            ASSETCONVERTER::CImportSettingsBuilder::Merge( *manifest.rules.AddChild( ASSETCONVERTER::CSurfaceImportance::SettingsName, GUCEF_DATATYPE_OBJECT ), request.importance );
        }
        if ( request.transfer.AttributeBegin() != request.transfer.AttributeEnd() )
        {
            CORE::CDataNode* transfer = manifest.rules.FindChild( ASSETCONVERTER::CTransferSurfacePostProcessor::TypeName );
            if ( GUCEF_NULL == transfer )
                transfer = manifest.rules.AddChild( ASSETCONVERTER::CTransferSurfacePostProcessor::TypeName, GUCEF_DATATYPE_OBJECT );
            ASSETCONVERTER::CImportSettingsBuilder::Merge( *transfer, request.transfer );
        }
    }

    // the portrait of a character: the default post-processors of the importer, then the one that drops the rig
    if ( request.staticPreview || request.mergeStatic )
    {
        const CORE::CString& processorName = request.mergeStatic ? CPackPreviewPostProcessor::MergedProcessorName : CPackPreviewPostProcessor::ProcessorName;
        ASSETCONVERTER::TAssetPostProcessorPtr preview;
        if ( !registry.TryGetPostProcessor( processorName, preview ) )
            registry.RegisterPostProcessor( ASSETCONVERTER::TAssetPostProcessorPtr( GUCEF_NEW CPackPreviewPostProcessor( request.mergeStatic ) ) );
        CORE::CString::StringVector names;
        importer->GetDefaultPostProcessors( names );
        names.push_back( processorName );
        ASSETCONVERTER::CPluginStackEntry::TEntryVector stack;
        for ( size_t i=0; i<names.size(); ++i )
            stack.push_back( ASSETCONVERTER::CPluginStackEntry( names[ i ] ) );
        manifest.postProcessors[ ASSETCONVERTER::CAssetPackManifest::AnySourceFormat ] = stack;
    }

    ASSETCONVERTER::CAssetPackContext context;
    if ( !context.Open( manifest ) )
    {
        result.problem = "The source of the pack cannot be opened";
        return false;
    }
    CORE::CString missing;
    if ( !context.AddRequestedFile( request.assetPath, missing ) )
    {
        result.problem = "The asset " + request.assetPath + " is not in the pack: " + missing;
        return false;
    }
    if ( !importer->IndexPack( context ) )
    {
        result.problem = "The pack cannot be indexed by the " + request.converter + " importer";
        return false;
    }
    if ( GUCEF_NULL != control && control->IsCancelled() )
    {
        result.problem = "Cancelled";
        return false;
    }

    ASSETCONVERTER::CTextureBaker baker( ASSETCONVERTER::CVfsPaths::Join( manifest.GetIntermediatePath(), "textures" ) );
    ASSETCONVERTER::CAssetConversionJob job;
    job.manifest = &manifest;
    job.context = &context;
    job.baker = &baker;
    job.importer = importer;
    job.exporter = exporter;
    job.assetPath = request.assetPath;
    job.reimport = request.force;
    // the files a store reads beside the intermediate of an asset (a working copy placed there) count here as they do there
    ASSETSTORE::CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().GetAuthoredInputPlacements( job.authoredInputPlacements );
    for ( size_t i=0; i<cookerList.size(); ++i )
        job.cookerVersions[ "cooker:" + cookerList[ i ]->GetTargetName() ] = ASSETCONVERTER::CTextureEncoder::GetCacheVersion( cookerList[ i ]->GetVersion() );
    if ( GUCEF_NULL != control )
    {
        // the importer stops within a moment of a cancel and reports how far it is to the activity of the job
        job.report.SetCancellationCheck( &IsControlCancelled, const_cast< CAssetLoadControl* >( control ) );
        job.report.SetProgressSink( &ReportControlProgress, const_cast< CAssetLoadControl* >( control ) );
    }
    const bool converted = ASSETCONVERTER::CAssetPipeline::ConvertAsset( job );
    job.report.SetCancellationCheck( GUCEF_NULL, GUCEF_NULL );
    job.report.SetProgressSink( GUCEF_NULL, GUCEF_NULL );
    if ( !converted && job.report.IsCancelled() )
    {
        result.problem = "Cancelled";
        return false;
    }

    const ASSETCONVERTER::CConversionReportEntry* entry = GUCEF_NULL;
    const ASSETCONVERTER::CConversionReport::TEntryVector& entries = job.report.GetEntries();
    for ( size_t i=0; i<entries.size(); ++i )
        if ( entries[ i ].assetPath == request.assetPath )
            entry = &entries[ i ];
    if ( GUCEF_NULL != entry )
    {
        result.warningCount += entry->GetItemCount( ASSETCONVERTER::REPORTITEM_WARNING );
        result.errorCount = entry->GetItemCount( ASSETCONVERTER::REPORTITEM_ERROR );
        for ( size_t i=0; i<entry->items.size(); ++i )
            if ( ASSETCONVERTER::CSimplifyMeshesPostProcessor::TypeName == entry->items[ i ].source )
                result.reductions.push_back( ( entry->items[ i ].subject.IsNULLOrEmpty() ? CORE::CString::Empty : entry->items[ i ].subject + ": " ) + entry->items[ i ].message );
        for ( size_t f=0; f<entry->files.size(); ++f )
        {
            result.files.push_back( entry->files[ f ].path );
            const CORE::CString extension = ASSETCONVERTER::CVfsPaths::ExtensionOf( entry->files[ f ].path ).Lowercase();
            if ( result.mainFile.IsNULLOrEmpty() && ( "gltf" == extension || "glb" == extension ) )
                result.mainFile = entry->files[ f ].path;
        }
    }
    if ( !converted )
    {
        result.problem = "The conversion of " + request.assetPath + " failed";
        if ( GUCEF_NULL != entry )
            for ( size_t i=0; i<entry->items.size(); ++i )
                if ( ASSETCONVERTER::REPORTITEM_ERROR == entry->items[ i ].kind )
                {
                    result.problem += ": " + entry->items[ i ].message;
                    break;
                }
        return false;
    }
    // the next open of the asset is a cache hit: the work is done once
    // (with a cook to come the entry says so, as the pipeline does: an interrupted cook leaves the intermediate for the next request to cook)
    if ( job.converted )
        ASSETCONVERTER::CAssetPipeline::StoreCacheEntry( job, request.cook );
    result.sidecarFile = ASSETCONVERTER::CConversionSidecar::GetPath( manifest.GetIntermediatePath(), request.assetPath );
    ASSETCONVERTER::CCanonicalJson::Load( result.sidecarFile, result.sidecar );
    const CORE::CDataNode* extras = result.sidecar.FindChild( "extras" );
    const CORE::CDataNode* reduced = GUCEF_NULL == extras ? GUCEF_NULL : extras->FindChild( ASSETCONVERTER::CSimplifyMeshesPostProcessor::ExtrasName );
    if ( result.reductions.empty() && GUCEF_NULL != reduced )
        for ( CORE::CDataNode::const_iterator r = reduced->ConstBegin(); r != reduced->ConstEnd(); ++r )
        {
            const CORE::CString mesh = (*r)->GetAttributeValueOrChildValueByName( "mesh" ).AsString();
            result.reductions.push_back( ( mesh.IsNULLOrEmpty() ? CORE::CString::Empty : mesh + ": " ) + (*r)->GetAttributeValueOrChildValueByName( "result" ).AsString() );
        }

    // effects: each cooker turns the intermediate into the scripts and the scene that its engine reads, in a folder of its own
    if ( request.cook )
    {
        const CORE::CString::StringVector intermediateFiles = result.files;
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        CORE::CString::StringVector folders;
        for ( size_t t=0; t<cookTargets.size(); ++t )
            folders.push_back( ASSETCONVERTER::CVfsPaths::Normalize( GetCookOutputFolder( request, cookTargets[ t ] ) ) + "/" );

        // the files of the cache entry that are cooked output, by the target whose folder holds them
        GUCEF::vector< CORE::CString::StringVector > entryFiles( cookTargets.size() );
        if ( job.cached && !job.cookPending && !request.force )
            for ( size_t f=0; f<job.cacheEntry.files.size(); ++f )
                if ( job.cacheEntry.files[ f ].IsCooked() )
                {
                    const Int32 owner = FindFolderOfPath( folders, job.cacheEntry.files[ f ].path );
                    if ( owner >= 0 )
                        entryFiles[ (size_t) owner ].push_back( job.cacheEntry.files[ f ].path );
                }

        // what is found current is used when all of it is there for every target (the work is done once); otherwise every target is cooked
        CORE::CString::StringVector sceneOfTarget( cookTargets.size() );
        bool reuse = !cookTargets.empty();
        for ( size_t t=0; t<cookTargets.size() && reuse; ++t )
        {
            reuse = !entryFiles[ t ].empty();
            for ( size_t f=0; f<entryFiles[ t ].size(); ++f )
            {
                reuse = reuse && vfs.FileExists( entryFiles[ t ][ f ] );
                if ( sceneOfTarget[ t ].IsNULLOrEmpty() && CAssetTypeResolver::IsCookedScene( entryFiles[ t ][ f ] ) )
                    sceneOfTarget[ t ] = entryFiles[ t ][ f ];
            }
            reuse = reuse && !sceneOfTarget[ t ].IsNULLOrEmpty();
        }
        CORE::CString::StringVector cookedNow;
        bool cookedAny = false;
        if ( reuse )
        {
            for ( size_t t=0; t<cookTargets.size(); ++t )
                for ( size_t f=0; f<entryFiles[ t ].size(); ++f )
                    result.files.push_back( entryFiles[ t ][ f ] );
        }
        else
        {
            for ( size_t t=0; t<cookTargets.size(); ++t )
                sceneOfTarget[ t ].Clear();
        }
        for ( size_t t=0; t<cookTargets.size() && !reuse; ++t )
        {
            ASSETCONVERTER::CCookSettings settings;
            settings.target = cookTargets[ t ];
            settings.profile = ASSETCONVERTER::CCookProfile( "desktop" );
            settings.packId = manifest.id;
            settings.sourceRoot = context.GetSourceRoot();
            settings.lodPolicy = manifest.GetLodPolicy();
            settings.colliderPolicy = manifest.GetColliderPolicy();
            settings.force = true;
            manifest.GetPackSettings( settings.settings );
            ASSETCONVERTER::CCookSettings::SAsset asset;
            asset.assetPath = request.assetPath;
            asset.sidecarFile = result.sidecarFile;
            for ( size_t f=0; f<intermediateFiles.size(); ++f )
                asset.files.push_back( intermediateFiles[ f ] );
            settings.assets.push_back( asset );
            cookedAny = true;
            // one cook at a time in the process: a conversion of the asset store can run in another task
            ASSETCONVERTER::CCookPhaseLock cookLock;
            cookLock.OnPhase( ASSETCONVERTER::PIPELINEPHASE_COOK );
            const bool cookedWell = cookerList[ t ]->Cook( manifest.GetIntermediatePath(), "/" + GetCookOutputFolder( request, cookTargets[ t ] ), settings, job.report );
            cookLock.OnPhase( ASSETCONVERTER::PIPELINEPHASE_REPORT );
            if ( !cookedWell )
            {
                if ( 0 == t )
                {
                    result.problem = "The cooking of " + request.assetPath + " failed";
                    return false;
                }
                result.skippedTargets.push_back( cookTargets[ t ] + ": the cooking of " + request.assetPath + " failed" );
                ++result.warningCount;
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPackAssetConverter: The cook of " << request.assetPath << " for the target " << cookTargets[ t ] << " failed" );
                job.cookerVersions.erase( "cooker:" + cookerList[ t ]->GetTargetName() );
                continue;
            }
            cookedNow.push_back( cookTargets[ t ] );
        }

        if ( cookedAny )
        {
            // what the cookers could not make is in the report: the log says it, so that a missing mesh has a reason
            const ASSETCONVERTER::CConversionReport::TEntryVector& cooked = job.report.GetEntries();
            for ( size_t i=0; i<cooked.size(); ++i )
                for ( size_t k=0; k<cooked[ i ].items.size(); ++k )
                    if ( ASSETCONVERTER::REPORTITEM_ERROR == cooked[ i ].items[ k ].kind )
                        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPackAssetConverter: The cook of " << request.assetPath << ": " << cooked[ i ].items[ k ].source << ": " <<
                                           cooked[ i ].items[ k ].subject << ": " << cooked[ i ].items[ k ].message );
            for ( size_t i=0; i<cooked.size(); ++i )
            {
                if ( cooked[ i ].assetPath != request.assetPath )
                    continue;
                for ( size_t f=0; f<cooked[ i ].files.size(); ++f )
                {
                    if ( !cooked[ i ].files[ f ].IsCooked() )
                        continue;
                    const Int32 owner = FindFolderOfPath( folders, cooked[ i ].files[ f ].path );
                    bool now = false;
                    for ( size_t n=0; n<cookedNow.size() && owner >= 0; ++n )
                        now = now || cookedNow[ n ] == cookTargets[ (size_t) owner ];
                    if ( !now )
                        continue;
                    result.files.push_back( cooked[ i ].files[ f ].path );
                    if ( sceneOfTarget[ (size_t) owner ].IsNULLOrEmpty() && CAssetTypeResolver::IsCookedScene( cooked[ i ].files[ f ].path ) )
                        sceneOfTarget[ (size_t) owner ] = cooked[ i ].files[ f ].path;
                }
            }
        }

        for ( size_t t=0; t<cookTargets.size(); ++t )
        {
            if ( sceneOfTarget[ t ].IsNULLOrEmpty() )
            {
                if ( 0 == t )
                {
                    result.problem = "The cooker wrote no scene for " + request.assetPath;
                    return false;
                }
                bool reported = false;
                for ( size_t k=0; k<result.skippedTargets.size() && !reported; ++k )
                    reported = 0 == result.skippedTargets[ k ].HasSubstr( cookTargets[ t ] + ": " );
                if ( !reported )
                {
                    result.skippedTargets.push_back( cookTargets[ t ] + ": the cooker wrote no scene for " + request.assetPath );
                    ++result.warningCount;
                    GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "CPackAssetConverter: The cooker of the target " << cookTargets[ t ] << " wrote no scene for " << request.assetPath );
                }
                job.cookerVersions.erase( "cooker:" + cookerList[ t ]->GetTargetName() );
                continue;
            }
            result.cookedTargets.push_back( cookTargets[ t ] );
            result.cookedScenes.push_back( sceneOfTarget[ t ] );
        }
        result.mainFile = sceneOfTarget[ 0 ];

        if ( cookedAny )
        {
            // the entry now lists the cooked files, with the versions of the cookers in its key: the next request finds them
            const bool wasConverted = job.converted;
            job.converted = true;
            ASSETCONVERTER::CAssetPipeline::StoreCacheEntry( job, false );
            job.converted = wasConverted;
        }
    }
    if ( result.mainFile.IsNULLOrEmpty() )
    {
        result.problem = "The conversion of " + request.assetPath + " wrote no glTF file";
        return false;
    }
    result.summary = request.converter + " converter: " + request.assetPath + ", " + CORE::UInt32ToString( result.warningCount ) + " warnings" + ( job.cached ? ", from the cache" : "" );
    result.ok = true;
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCH */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
