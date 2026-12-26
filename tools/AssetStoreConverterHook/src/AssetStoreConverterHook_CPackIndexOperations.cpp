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

#ifndef GUCEF_TIMEOUT_EXCEPTION_H
#include "gucef_timeout_exception.h"
#define GUCEF_TIMEOUT_EXCEPTION_H
#endif /* GUCEF_TIMEOUT_EXCEPTION_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATETIME_H
#include "gucefCORE_CDateTime.h"
#define GUCEF_CORE_CDATETIME_H
#endif /* GUCEF_CORE_CDATETIME_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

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

#ifndef ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#include "AssetConverterLib_CIntermediateLock.h"
#define ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#endif /* ASSETCONVERTERLIB_CINTERMEDIATELOCK_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXBUILDER_H
#include "AssetConverterLib_CPackIndexBuilder.h"
#define ASSETCONVERTERLIB_CPACKINDEXBUILDER_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXWRITER_H
#include "AssetConverterLib_CPackIndexWriter.h"
#define ASSETCONVERTERLIB_CPACKINDEXWRITER_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXWRITER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXLOCATOR_H
#include "AssetConverterLib_CPackIndexLocator.h"
#define ASSETCONVERTERLIB_CPACKINDEXLOCATOR_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXLOCATOR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXDOCUMENT_H
#include "AssetConverterLib_CPackIndexDocument.h"
#define ASSETCONVERTERLIB_CPACKINDEXDOCUMENT_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXDOCUMENT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKLISTING_H
#include "AssetConverterLib_CAssetPackListing.h"
#define ASSETCONVERTERLIB_CASSETPACKLISTING_H
#endif /* ASSETCONVERTERLIB_CASSETPACKLISTING_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#include "AssetConverterLib_CPackIndexClipRecords.h"
#define ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXCLIPRECORDS_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXUPDATER_H
#include "AssetConverterLib_CPackIndexUpdater.h"
#define ASSETCONVERTERLIB_CPACKINDEXUPDATER_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXUPDATER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CLICENCERECORDBUILDER_H
#include "AssetStoreConverterHook_CLicenceRecordBuilder.h"
#define ASSETSTORECONVERTERHOOK_CLICENCERECORDBUILDER_H
#endif /* ASSETSTORECONVERTERHOOK_CLICENCERECORDBUILDER_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H
#include "AssetStoreConverterHook_CPipelineConverterHook.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINECONVERTERHOOK_H ? */

#ifndef ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H
#include "AssetStoreConverterHook_CPipelineOperationRunner.h"
#define ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H
#endif /* ASSETSTORECONVERTERHOOK_CPIPELINEOPERATIONRUNNER_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#include "AssetConverterLib_CCookPhaseLock.h"
#define ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#endif /* ASSETCONVERTERLIB_CCOOKPHASELOCK_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#include "gucefASSETSTORE_CAssetStoreGlobal.h"
#define GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H
#endif /* GUCEF_ASSETSTORE_CASSETSTOREGLOBAL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#include "gucefASSETSTORE_CAssetAdjustmentKindTable.h"
#define GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H
#endif /* GUCEF_ASSETSTORE_CASSETADJUSTMENTKINDTABLE_H ? */

#include "AssetStoreConverterHook_CPackIndexOperations.h"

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

/** Gives what the pipeline tells to the observer of the request */
class CIndexRequestObserver : public ASSETCONVERTER::CIAssetPipelineObserver
{
    public:

    explicit CIndexRequestObserver( ASSETSTORE::CIAssetConversionObserver* observer )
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

/** Makes the folder and the folders above it */
bool
MakeFolders( const CORE::CString& folder )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.DirExists( folder ) )
        return true;
    CORE::CString::StringVector missing;
    CORE::CString parent = folder;
    while ( !parent.IsNULLOrEmpty() && !vfs.DirExists( parent ) )
    {
        missing.push_back( parent );
        parent = ASSETCONVERTER::CVfsPaths::FolderOf( parent );
    }
    for ( size_t m=missing.size(); m>0; --m )
        if ( !vfs.CreateDir( missing[ m-1 ] ) && !vfs.DirExists( missing[ m-1 ] ) )
            return false;
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPackIndexOperations::Build( const CPipelineConverterHook& hook, const ASSETSTORE::CAssetPackIndexRequest& request, ASSETSTORE::CAssetPackIndexOutcome& outcome )
{GUCEF_TRACE;

    outcome = ASSETSTORE::CAssetPackIndexOutcome();
    outcome.packId = request.pack.m_packId;
    if ( request.derive )
        return Derive( request, outcome );

    const CConverterHookSettings settings = hook.GetSettings();
    const Int64 startedMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    const CORE::CString intermediate = ASSETCONVERTER::CVfsPaths::Normalize( request.intermediateVfsFolder );
    if ( intermediate.IsNULLOrEmpty() || request.sourceVfsPath.IsNULLOrEmpty() )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT;
        outcome.message = "the request names no source or no intermediate folder";
        return outcome.status;
    }
    const CORE::CString licenceFolder = ASSETCONVERTER::CVfsPaths::Join( intermediate, "licence" );
    if ( !MakeFolders( licenceFolder ) )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
        outcome.message = "the folder " + licenceFolder + " cannot be made";
        return outcome.status;
    }

    // the manifest of the pack for the pipeline, and its licence record: the flags of the licence go into the document
    ASSETSTORE::CAssetConversionRequest conversion;
    conversion.pack = request.pack;
    conversion.sourceVfsPath = request.sourceVfsPath;
    conversion.sourcePrefix = request.sourcePrefix;
    conversion.convertedVfsFolder = intermediate;
    conversion.cookedVfsFolder = request.cookedVfsFolder;
    ASSETCONVERTER::CAssetPackManifest manifest;
    CORE::CString problem;
    if ( !hook.BuildManifest( conversion, manifest, problem ) )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT;
        outcome.message = problem;
        return outcome.status;
    }
    ASSETCONVERTER::CLicenceRecord licence;
    CORE::CString licenceProblem;
    if ( CLicenceRecordBuilder::Build( request.pack, settings, licence, licenceProblem ) )
    {
        CORE::CDataNode licenceNode( "licence", GUCEF_DATATYPE_OBJECT );
        licence.Serialize( licenceNode );
        ASSETCONVERTER::CCanonicalJson::Store( manifest.GetLicenceRecordPath(), licenceNode );
    }

    ASSETCONVERTER::CAssetPipelineOptions options;
    ASSETSTORE::CAssetStoreGlobal::Instance()->GetAdjustmentKindTable().GetAuthoredInputPlacements( options.authoredInputPlacements );
    options.indexOnly = true;
    options.analyse = request.analyse;
    options.reindex = request.reindex;
    options.reanalyse = request.reanalyse;
    options.threads = settings.threads;
    options.threadPoolName = settings.threadPoolName;
    options.indexFolder = intermediate;
    CIndexRequestObserver observer( request.observer );
    options.observer = &observer;
    ASSETCONVERTER::CAssetPipeline pipeline;
    ASSETCONVERTER::CConversionReport report;
    bool clean = false;
    try
    {
        clean = pipeline.RunPack( manifest, options, report );
    }
    catch ( const timeout_exception& )
    {
        // a busy lock is a delay: the store passes it to the job that runs again, an index run queues no tasks of assets
        throw;
    }
    catch ( ... )
    {
        report.AddError( "AssetStoreConverterHook", request.pack.m_packId, "an exception ended the indexing" );
        clean = false;
    }
    const ASSETCONVERTER::CPackIndexRunResult& result = pipeline.GetLastIndexResult();
    outcome.documentPath = ASSETCONVERTER::CPackIndexLocator::GetManifestPath( result.indexFolder.IsNULLOrEmpty() ? intermediate : result.indexFolder );
    outcome.reused = result.reused;
    outcome.built = result.written;
    outcome.locked = result.locked;
    outcome.durationMs = (UInt32) ( (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() - startedMs );
    if ( report.IsCancelled() || result.cancelled )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_CANCELLED;
        outcome.message = "the indexing was cancelled";
        return outcome.status;
    }
    if ( !clean )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_FAILED;
        outcome.message = result.message.IsNULLOrEmpty() ? CORE::CString( "the pack index could not be built" ) : result.message;
        return outcome.status;
    }
    outcome.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    outcome.message = result.ToSummaryText();
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStoreConverterHook: Pack " << request.pack.m_packId << " index: " << outcome.message );
    return outcome.status;
}

/*-------------------------------------------------------------------------*/

ASSETSTORE::TAssetStoreStatus
CPackIndexOperations::Derive( const ASSETSTORE::CAssetPackIndexRequest& request, ASSETSTORE::CAssetPackIndexOutcome& outcome )
{GUCEF_TRACE;

    outcome.packId = request.pack.m_packId;
    outcome.derived = true;
    const Int64 startedMs = (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs();
    const CORE::CString indexFolder = ASSETCONVERTER::CVfsPaths::Normalize( request.intermediateVfsFolder );
    if ( indexFolder.IsNULLOrEmpty() )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_INVALID_ARGUMENT;
        outcome.message = "the request names no intermediate folder";
        return outcome.status;
    }
    if ( !MakeFolders( indexFolder ) )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
        outcome.message = "the folder " + indexFolder + " cannot be made";
        return outcome.status;
    }

    // the listing is made from the paths and the sizes of the assets: no file of the pack is read
    ASSETCONVERTER::CAssetPackListing listing;
    listing.SetPackName( request.pack.m_packId );
    ASSETCONVERTER::CPackIndexBuilder builder( ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry().GetKinds() );
    GUCEF::map< CORE::CString, size_t > assetOfPath;
    for ( size_t a=0; a<request.assets.size(); ++a )
    {
        const ASSETSTORE::CAssetRecord& asset = request.assets[ a ];
        CORE::CString path = asset.m_originalPath;
        if ( !request.sourcePrefix.IsNULLOrEmpty() && 0 == path.HasSubstr( request.sourcePrefix, true ) )
            path = path.CutChars( request.sourcePrefix.Length(), true );
        if ( path.IsNULLOrEmpty() || assetOfPath.end() != assetOfPath.find( path ) )
            continue;
        assetOfPath[ path ] = a;
        listing.AddFile( path );
        builder.SetFileSize( path, (UInt64) asset.m_sizeBytes );
    }
    ASSETCONVERTER::CAssetPackProfile profile;
    ASSETCONVERTER::CPackIndexBuildOptions options;
    options.packName = request.pack.m_packId;
    options.packTitle = request.pack.m_title;
    options.storePackId = request.pack.m_packId;
    options.tool = "AssetConverterLib";
    options.toolVersion = CORE::UInt32ToString( ASSETCONVERTER::CAssetConverterGlobal::GetConverterVersion() );
    options.outputRoot = "pack";
    options.useFileSystemSizes = false;
    for ( CORE::CString::StringSet::const_iterator r = request.pack.m_licence.m_restrictions.begin(); r != request.pack.m_licence.m_restrictions.end(); ++r )
        options.licence.restrictions.push_back( *r );
    options.licence.recordId = request.pack.m_licence.m_licenceId;
    ASSETCONVERTER::CPackIndexDocument document;
    if ( !builder.BuildStructure( listing, profile, options, document, GUCEF_NULL ) )
    {
        outcome.status = builder.GetError() == "cancelled" ? ASSETSTORE::ASSETSTORE_STATUS_CANCELLED : ASSETSTORE::ASSETSTORE_STATUS_FAILED;
        outcome.message = "the structure of the pack index could not be built: " + builder.GetError();
        return outcome.status;
    }

    // what the catalogue knows goes into the records
    for ( size_t r=0; r<document.resources.size(); ++r )
    {
        ASSETCONVERTER::CPackIndexResource& resource = document.resources[ r ];
        GUCEF::map< CORE::CString, size_t >::const_iterator found = assetOfPath.find( resource.path );
        if ( found == assetOfPath.end() )
            continue;
        const ASSETSTORE::CAssetRecord& asset = request.assets[ (*found).second ];
        resource.digest = asset.m_digest;
        if ( asset.m_model.isSet )
        {
            resource.SetStat( "triangles", (UInt64) asset.m_model.triangles );
            resource.SetStat( "vertices", (UInt64) asset.m_model.vertices );
            resource.SetStat( "subMeshes", (UInt64) asset.m_model.subMeshes );
            resource.SetStat( "bones", (UInt64) asset.m_model.bones );
            resource.SetStat( "lods", (UInt64) asset.m_model.lods );
            resource.SetStat( "animations", (UInt64) asset.m_model.animations );
        }
        if ( asset.m_texture.isSet )
        {
            resource.SetStat( "width", (UInt64) asset.m_texture.width );
            resource.SetStat( "height", (UInt64) asset.m_texture.height );
            if ( asset.m_texture.channels > 0 )
                resource.SetStat( "channels", (UInt64) asset.m_texture.channels );
            if ( asset.m_texture.bitDepth > 0 )
                resource.SetStat( "bitDepth", (UInt64) asset.m_texture.bitDepth );
        }
        if ( asset.m_animation.isSet )
        {
            resource.stats[ "lengthS" ] = CORE::CVariant( asset.m_animation.lengthSeconds );
            resource.stats[ "frameRate" ] = CORE::CVariant( asset.m_animation.frameRate );
        }
        if ( asset.m_audio.isSet )
        {
            resource.stats[ "lengthS" ] = CORE::CVariant( asset.m_audio.lengthSeconds );
            if ( asset.m_audio.channels > 0 )
                resource.SetStat( "channels", (UInt64) asset.m_audio.channels );
            if ( asset.m_audio.sampleRate > 0 )
                resource.SetStat( "sampleRate", (UInt64) asset.m_audio.sampleRate );
        }
        const bool converted = !asset.m_convertedPath.IsNULLOrEmpty();
        if ( converted )
        {
            resource.outputs.intermediate.path = asset.m_convertedPath;
            resource.status.state = ASSETCONVERTER::CPackIndexStatus::Converted;
            resource.status.SetStep( ASSETCONVERTER::CPackIndexStatus::StepConvert, ASSETCONVERTER::CPackIndexStepStatus( ASSETCONVERTER::CPackIndexStepStatus::Fresh ) );
        }
        else
        if ( asset.m_analysed )
            resource.status.state = ASSETCONVERTER::CPackIndexStatus::Analysed;
        if ( asset.m_analysed )
            resource.status.SetStep( ASSETCONVERTER::CPackIndexStatus::StepAnalyse, ASSETCONVERTER::CPackIndexStepStatus( ASSETCONVERTER::CPackIndexStepStatus::Fresh ) );
    }
    // the references: the relations of the catalogue, replaced per resource by the normalized relations of its sidecar where the
    // intermediate folder has one; no file of the pack is read
    GUCEF::map< CORE::CString, CORE::CString > pathOfAsset;
    for ( GUCEF::map< CORE::CString, size_t >::const_iterator p = assetOfPath.begin(); p != assetOfPath.end(); ++p )
        pathOfAsset[ request.assets[ (*p).second ].m_assetId ] = (*p).first;
    GUCEF::map< CORE::CString, size_t > resourceOfPath;
    for ( size_t r=0; r<document.resources.size(); ++r )
        resourceOfPath[ document.resources[ r ].path ] = r;
    for ( size_t r=0; r<request.relations.size(); ++r )
    {
        const ASSETSTORE::CAssetRelationRecord& relation = request.relations[ r ];
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator from = pathOfAsset.find( relation.fromAssetId );
        GUCEF::map< CORE::CString, CORE::CString >::const_iterator to = pathOfAsset.find( relation.toAssetId );
        if ( from == pathOfAsset.end() || to == pathOfAsset.end() || relation.kind.IsNULLOrEmpty() )
            continue;
        GUCEF::map< CORE::CString, size_t >::const_iterator resource = resourceOfPath.find( (*from).second );
        if ( resource == resourceOfPath.end() )
            continue;
        ASSETCONVERTER::CPackIndexReference ref;
        ref.kind = relation.kind;
        ref.path = (*to).second;
        ref.to = ASSETCONVERTER::CPackIndexResource::MakeId( request.pack.m_packId, ref.path );
        document.resources[ (*resource).second ].refs.push_back( ref );
    }
    UInt32 fromSidecars = 0;
    // the animation clips of the conversions are no files of the pack and so no assets of the catalogue: the sidecars list them
    ASSETCONVERTER::CPackIndexResource::TResourceVector clips;
    for ( size_t r=0; r<document.resources.size(); ++r )
    {
        ASSETCONVERTER::CPackIndexResource& resource = document.resources[ r ];
        if ( ASSETCONVERTER::CPackIndexUpdater::ReadSidecarRelations( indexFolder, request.pack.m_packId, resource ) )
            ++fromSidecars;
        std::sort( resource.refs.begin(), resource.refs.end() );
        const CORE::CString sidecarPath = ASSETCONVERTER::CConversionSidecar::GetPath( indexFolder, resource.path );
        CORE::CDataNode sidecar;
        if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( sidecarPath ) && ASSETCONVERTER::CCanonicalJson::Load( sidecarPath, sidecar ) )
            ASSETCONVERTER::CPackIndexClipRecords::FromSidecar( sidecar, resource, indexFolder, request.pack.m_packId, clips );
    }
    ASSETCONVERTER::CPackIndexClipRecords::Replace( document, CORE::CString::StringSet(), clips );
    if ( fromSidecars > 0 )
        GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStoreConverterHook: Pack " << request.pack.m_packId << ": the relations of " << fromSidecars << " resource(s) come from their sidecars" );

    document.producer.derivedFromCatalogue = true;
    document.producer.outputRoot = "pack";
    document.AddLevel( ASSETCONVERTER::CPackIndexDocument::LevelStructure );
    document.AddLevel( ASSETCONVERTER::CPackIndexDocument::LevelAnalysis );
    document.state = ASSETCONVERTER::CPackIndexDocument::StateComplete;
    document.UpdateSummaries();

    // the document says what the pack is as the catalogue has it
    document.identity.fileCount = (UInt64) request.pack.m_fileCount;
    document.identity.totalBytes = (UInt64) request.pack.m_sizeBytes;
    document.producedUtc = CORE::CDateTime::NowUTCDateTime().ToIso8601DateTimeString( true, true );
    document.producedDurationMs = (UInt64) ( (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() - startedMs );

    ASSETCONVERTER::CIntermediateLock lock( ASSETCONVERTER::CPackIndexLocator::GetShardFolder( indexFolder ) );
    if ( !lock.IsHeld() )
    {
        outcome.locked = true;
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_UNAVAILABLE;
        outcome.message = "the pack index is being written by " + lock.GetHolder();
        return outcome.status;
    }
    ASSETCONVERTER::CPackIndexWriter writer;
    if ( !writer.Write( document, indexFolder ) )
    {
        outcome.status = ASSETSTORE::ASSETSTORE_STATUS_IO_ERROR;
        outcome.message = "the pack index could not be written: " + writer.GetError();
        return outcome.status;
    }
    outcome.built = true;
    outcome.documentPath = ASSETCONVERTER::CPackIndexLocator::GetManifestPath( indexFolder );
    outcome.indexKey = document.producer.indexKey;
    outcome.documentHash = document.documentHash;
    outcome.resourceCount = (UInt32) document.resources.size();
    outcome.durationMs = (UInt32) ( (Int64) CORE::CDateTime::NowUTCDateTime().ToUnixEpochBasedTicksInMillisecs() - startedMs );
    outcome.status = ASSETSTORE::ASSETSTORE_STATUS_OK;
    outcome.message = "derived from the catalogue: " + CORE::ToString( outcome.resourceCount ) + " resource(s)";
    GUCEF_SYSTEM_LOG( CORE::LOGLEVEL_NORMAL, "AssetStoreConverterHook: Pack " << request.pack.m_packId << " index " << outcome.message );
    return outcome.status;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORECONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
