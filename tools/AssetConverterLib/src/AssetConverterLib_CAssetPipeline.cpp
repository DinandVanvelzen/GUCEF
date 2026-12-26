/*
 *  AssetConverterLib: converts and cooks a pack: licence check, import, normalisation, post-processing, validation, export, cooking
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

#include "gucef_timeout_exception.h"

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_CORE_CCOREGLOBAL_H
#include "gucefCORE_CCoreGlobal.h"
#define GUCEF_CORE_CCOREGLOBAL_H
#endif /* GUCEF_CORE_CCOREGLOBAL_H ? */

#ifndef GUCEF_CORE_CTASKMANAGER_H
#include "gucefCORE_CTaskManager.h"
#define GUCEF_CORE_CTASKMANAGER_H
#endif /* GUCEF_CORE_CTASKMANAGER_H ? */

#ifndef GUCEF_CORE_CTHREADPOOL_H
#include "gucefCORE_CThreadPool.h"
#define GUCEF_CORE_CTHREADPOOL_H
#endif /* GUCEF_CORE_CTHREADPOOL_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CGLOBPATTERN_H
#include "gucefCORE_CGlobPattern.h"
#define GUCEF_CORE_CGLOBPATTERN_H
#endif /* GUCEF_CORE_CGLOBPATTERN_H ? */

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

#ifndef ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#include "AssetConverterLib_CAssetConverterGlobal.h"
#define ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERTERGLOBAL_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#include "AssetConverterLib_CAssetPluginRegistry.h"
#define ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H
#endif /* ASSETCONVERTERLIB_CASSETPLUGINREGISTRY_H ? */

#ifndef ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#include "AssetConverterLib_CAssetPackContext.h"
#define ASSETCONVERTERLIB_CASSETPACKCONTEXT_H
#endif /* ASSETCONVERTERLIB_CASSETPACKCONTEXT_H ? */

#ifndef ASSETCONVERTERLIB_CASSETCONVERSIONTASKCONSUMER_H
#include "AssetConverterLib_CAssetConversionTaskConsumer.h"
#define ASSETCONVERTERLIB_CASSETCONVERSIONTASKCONSUMER_H
#endif /* ASSETCONVERTERLIB_CASSETCONVERSIONTASKCONSUMER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETNORMALISER_H
#include "AssetConverterLib_CAssetNormaliser.h"
#define ASSETCONVERTERLIB_CASSETNORMALISER_H
#endif /* ASSETCONVERTERLIB_CASSETNORMALISER_H ? */

#ifndef ASSETCONVERTERLIB_CRIGEDITPOSTPROCESSOR_H
#include "AssetConverterLib_CRigEditPostProcessor.h"
#define ASSETCONVERTERLIB_CRIGEDITPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CRIGEDITPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H
#include "AssetConverterLib_CArrangeModelPostProcessor.h"
#define ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CARRANGEMODELPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#include "AssetConverterLib_CFoliageLevelsPostProcessor.h"
#define ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CFOLIAGELEVELSPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#include "AssetConverterLib_CTransferSurfacePostProcessor.h"
#define ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CTRANSFERSURFACEPOSTPROCESSOR_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#include "AssetConverterLib_CAuthoredInputFiles.h"
#define ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDINPUTFILES_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#include "AssetConverterLib_CAuthoredClips.h"
#define ASSETCONVERTERLIB_CAUTHOREDCLIPS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDCLIPS_H ? */

#ifndef ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#include "AssetConverterLib_CAuthoredReplacements.h"
#define ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H
#endif /* ASSETCONVERTERLIB_CAUTHOREDREPLACEMENTS_H ? */

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CCONTENTHASH_H
#include "AssetConverterLib_CContentHash.h"
#define ASSETCONVERTERLIB_CCONTENTHASH_H
#endif /* ASSETCONVERTERLIB_CCONTENTHASH_H ? */

#ifndef ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#include "AssetConverterLib_CConversionSidecar.h"
#define ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H
#endif /* ASSETCONVERTERLIB_CCONVERSIONSIDECAR_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKSETTINGS_H
#include "AssetConverterLib_CCookSettings.h"
#define ASSETCONVERTERLIB_CCOOKSETTINGS_H
#endif /* ASSETCONVERTERLIB_CCOOKSETTINGS_H ? */

#ifndef ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#include "AssetConverterLib_CImportSettingsBuilder.h"
#define ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H
#endif /* ASSETCONVERTERLIB_CIMPORTSETTINGSBUILDER_H ? */

#ifndef ASSETCONVERTERLIB_CLICENCERECORD_H
#include "AssetConverterLib_CLicenceRecord.h"
#define ASSETCONVERTERLIB_CLICENCERECORD_H
#endif /* ASSETCONVERTERLIB_CLICENCERECORD_H ? */

#ifndef ASSETCONVERTERLIB_CREFERENCEGRAPH_H
#include "AssetConverterLib_CReferenceGraph.h"
#define ASSETCONVERTERLIB_CREFERENCEGRAPH_H
#endif /* ASSETCONVERTERLIB_CREFERENCEGRAPH_H ? */

#ifndef ASSETCONVERTERLIB_CSIZEREPORT_H
#include "AssetConverterLib_CSizeReport.h"
#define ASSETCONVERTERLIB_CSIZEREPORT_H
#endif /* ASSETCONVERTERLIB_CSIZEREPORT_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREBAKER_H
#include "AssetConverterLib_CTextureBaker.h"
#define ASSETCONVERTERLIB_CTEXTUREBAKER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREBAKER_H ? */

#ifndef ASSETCONVERTERLIB_CVFSPATHS_H
#include "AssetConverterLib_CVfsPaths.h"
#define ASSETCONVERTERLIB_CVFSPATHS_H
#endif /* ASSETCONVERTERLIB_CVFSPATHS_H ? */

#ifndef ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#include "AssetConverterLib_CIntermediateLock.h"
#define ASSETCONVERTERLIB_CINTERMEDIATELOCK_H
#endif /* ASSETCONVERTERLIB_CINTERMEDIATELOCK_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXUPDATER_H
#include "AssetConverterLib_CPackIndexUpdater.h"
#define ASSETCONVERTERLIB_CPACKINDEXUPDATER_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXUPDATER_H ? */

#ifndef ASSETCONVERTERLIB_CPACKINDEXLOCATOR_H
#include "AssetConverterLib_CPackIndexLocator.h"
#define ASSETCONVERTERLIB_CPACKINDEXLOCATOR_H
#endif /* ASSETCONVERTERLIB_CPACKINDEXLOCATOR_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#include "AssetConverterLib_CAssetAnimationExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#include "AssetConverterLib_CMaterialGraphExporter.h"
#define ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CMATERIALGRAPHEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H
#include "AssetConverterLib_CAssetAnimationGraphExporter.h"
#define ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETANIMATIONGRAPHEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#include "AssetConverterLib_CAssetRigDocumentExporter.h"
#define ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETRIGDOCUMENTEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#include "AssetConverterLib_CAssetSocketExporter.h"
#define ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H
#endif /* ASSETCONVERTERLIB_CASSETSOCKETEXPORTER_H ? */

#ifndef ASSETCONVERTERLIB_CTEXTUREENCODER_H
#include "AssetConverterLib_CTextureEncoder.h"
#define ASSETCONVERTERLIB_CTEXTUREENCODER_H
#endif /* ASSETCONVERTERLIB_CTEXTUREENCODER_H ? */

#ifndef ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#include "AssetConverterLib_CRigMappingLookup.h"
#define ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H
#endif /* ASSETCONVERTERLIB_CRIGMAPPINGLOOKUP_H ? */

#ifndef ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#include "AssetConverterLib_CCookPhaseLock.h"
#define ASSETCONVERTERLIB_CCOOKPHASELOCK_H
#endif /* ASSETCONVERTERLIB_CCOOKPHASELOCK_H ? */

#include "AssetConverterLib_CAssetPipeline.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETCONVERTER {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const CORE::CString PipelineSource = "Pipeline";
const CORE::CString ConverterPluginKey = "converter:AssetConverterLib";

CAssetPluginRegistry&
Plugins( void )
{
    return CAssetConverterGlobal::Instance()->GetPluginRegistry();
}

/** Asks the tasks of the assets from index 'first' on that are not done to stop; the ones that have not started then do nothing */
void
RequestCancellationOfRest( GUCEF::vector< CORE::CFutureResult >& futures, size_t first )
{
    for ( size_t f=first; f<futures.size(); ++f )
        if ( futures[ f ].HasAFuture() && !futures[ f ].IsReady() )
            futures[ f ].RequestCancellation();
}

/**
 *  The tasks of the assets of a run, for as long as the run has what they use (the manifest, the context of the pack,
 *  the texture baker): however the run ends, an exception included, the tasks that are not done are asked to stop and
 *  are awaited before those are destroyed. A task that has not started then does nothing. While it waits, the thread
 *  carries out queued tasks of the pool itself, so that the wait ends also where it is a thread of that pool or the
 *  pool has no thread free. Declare it after what the tasks use, so that it ends before that
 */
class CAssetTaskScope
{
    public:

    CAssetTaskScope( GUCEF::vector< CORE::CFutureResult >& futures, const CORE::ThreadPoolPtr& pool )
        : m_futures( futures )
        , m_pool( pool )
    {GUCEF_TRACE;
    }

    ~CAssetTaskScope()
    {GUCEF_TRACE;

        CancelAndAwait();
    }

    /** Asks every task that is not done to stop and waits until all are; throws nothing */
    void CancelAndAwait( void )
    {GUCEF_TRACE;

        bool asked = false;
        for ( size_t f=0; f<m_futures.size(); ++f )
        {
            for ( ;; )
            {
                try
                {
                    if ( !asked )
                    {
                        RequestCancellationOfRest( m_futures, 0 );
                        asked = true;
                    }
                    if ( m_futures[ f ].IsReady() )
                        break;
                    if ( m_pool.IsNULL() || 0 == m_pool->CarryOutQueuedTasksIfAny( 1 ) )
                        MT::PrecisionDelay( 1 );
                }
                catch ( ... )
                {
                    // a queued task carried out here that threw, or a lock of the pool: the wait goes on, it is what keeps the run safe
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: An exception while the tasks of a run that ends are awaited; the wait goes on" );
                }
            }
        }
    }

    private:

    CAssetTaskScope( const CAssetTaskScope& src );              /**< not implemented */
    CAssetTaskScope& operator=( const CAssetTaskScope& src );   /**< not implemented */

    GUCEF::vector< CORE::CFutureResult >& m_futures;
    CORE::ThreadPoolPtr m_pool;
};

/** The hashes of the files, by VFS path; a file that cannot be read has an empty hash */
void
HashFiles( const CORE::CString::StringVector& paths, CAssetCacheEntry::THashMap& hashes )
{
    hashes.clear();
    for ( size_t i=0; i<paths.size(); ++i )
        hashes[ paths[ i ] ] = CContentHash::HashFile( paths[ i ] );
}

/**
 *  Puts a post-processor first in the stack, with its settings when the stack names it, or adds it when it does not (and it is
 *  registered): one that is only active for the assets that have something for it
 */
void
PutFirst( const CORE::CString& name, CPluginStackEntry::TEntryVector& stack )
{
    CPluginStackEntry entry( name );
    bool named = false;
    for ( size_t i=0; i<stack.size(); ++i )
    {
        if ( stack[ i ].name == name )
        {
            entry = stack[ i ];
            stack.erase( stack.begin() + i );
            named = true;
            break;
        }
    }
    TAssetPostProcessorPtr processor;
    if ( !named && !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetPostProcessor( name, processor ) )
        return;
    stack.insert( stack.begin(), entry );
}

UInt32
ElapsedMs( UInt64 startTicks )
{
    return (UInt32) MT::PrecisionTimerTicksToMs( MT::PrecisionTickCount() - startTicks );
}

void
Finish( CAssetConversionJob& job, TActivityAction action, TActivityReason reason, const CORE::CString& detail, UInt64 startTicks )
{
    job.activity.assetPath = job.assetPath;
    job.activity.action = action;
    job.activity.reason = reason;
    job.activity.detail = detail;
    job.activity.durationInMs = ElapsedMs( startTicks );
    CConversionReportEntry* entry = job.report.GetCurrentEntry();
    if ( GUCEF_NULL != entry )
        entry->durationInMs = job.activity.durationInMs;
}


/*-------------------------------------------------------------------------*/

/**
 *  The asset was cancelled while it was converted: nothing of it is stored (no cache entry is made for it, as it did not convert), the
 *  report lists it as skipped with the reason "cancelled", and the run is marked as cancelled
 */
bool
FinishCancelled( CAssetConversionJob& job, CConversionReportEntry& entry, UInt64 startTicks )
{
    entry.skipped = true;
    job.report.AddSkipped( PipelineSource, job.assetPath, "the conversion was cancelled" );
    job.report.SetCancelled();
    Finish( job, ACTIVITYACTION_SKIPPED, ACTIVITYREASON_CANCELLED, CORE::CString::Empty, startTicks );
    return false;
}

/*-------------------------------------------------------------------------*/

/** What a run needs of the plugins and the manifest before it looks at the assets */
struct SRunSetup
{
    GUCEF::vector< TAssetImporterPtr > importers;
    TAssetExporterPtr exporter;
    GUCEF::vector< TAssetCookerPtr > cookers;
    CAssetCacheEntry::TPluginVersionMap cookerVersions;
    UInt32 maxBones;
    CORE::CString::StringVector targets;
    CAssetPackManifest::TProfileVector profiles;
    CORE::CString processingHash;
    CORE::CString problem;                  /**< what keeps the run from starting */
    CORE::CString problemSubject;
    CORE::CString::StringVector notes;      /**< what the run leaves out, for the report */

    SRunSetup( void ) : importers(), exporter(), cookers(), cookerVersions(), maxBones( 0 ), targets(), profiles(), processingHash(), problem(), problemSubject(), notes() {}
};

/** An asset of the run: its path in the pack and its importer; a clash names the asset whose intermediate it would overwrite */
struct SSelectedAsset
{
    CORE::CString assetPath;
    TAssetImporterPtr importer;
    CORE::CString clashWith;
};
typedef GUCEF::vector< SSelectedAsset > TSelectedAssetVector;

/** The importers the manifest names: the one by name, or all of them for "auto" */
void
ResolveImporters( const CAssetPackManifest& manifest, SRunSetup& setup )
{
    setup.importers.clear();
    if ( CAssetPackManifest::AutoImporter == manifest.m_importer.Lowercase() )
    {
        Plugins().GetImporters( setup.importers );
    }
    else
    {
        TAssetImporterPtr importer;
        if ( Plugins().TryGetImporter( manifest.m_importer, importer ) )
            setup.importers.push_back( importer );
    }
}

/** Whether a cooker of the run carries out each rule for the cookers. One that only another target of the manifest makes is a note, one that none makes a problem */
bool
CheckCookerRules( const CAssetPackManifest& manifest, SRunSetup& setup )
{
    if ( setup.cookers.empty() )
        return true;    // nothing is cooked
    CORE::CString::StringVector names;
    CAssetPackManifest::GetCookerRules( names );
    for ( size_t r=0; r<names.size(); ++r )
    {
        if ( !CAssetPackManifest::HasRule( manifest.m_rules, names[ r ] ) )
            continue;
        bool isSupported = false;
        for ( size_t c=0; c<setup.cookers.size(); ++c )
            isSupported = isSupported || setup.cookers[ c ]->SupportsRule( names[ r ] );
        if ( isSupported )
            continue;
        CORE::CString otherTarget;
        for ( size_t t=0; t<manifest.m_cookTargets.size() && otherTarget.IsNULLOrEmpty(); ++t )
        {
            TAssetCookerPtr cooker;
            if ( !Plugins().TryGetCooker( manifest.m_cookTargets[ t ], cooker ) || cooker->SupportsRule( names[ r ] ) )
                otherTarget = manifest.m_cookTargets[ t ];
        }
        if ( otherTarget.IsNULLOrEmpty() )
        {
            setup.problemSubject = names[ r ];
            setup.problem = "no cooker of the run carries out this rule of the manifest";
            return false;
        }
        setup.notes.push_back( "the rule " + names[ r ] + " is left out: it is for the target " + otherTarget + ", which this run does not cook" );
    }
    return true;
}

/** The first rule for the cookers that a preset or an override of the asset gives a value the cookers do not see; empty when there is none */
CORE::CString
FindOverriddenCookerRule( const CAssetPackManifest& manifest, const CORE::CDataNode& settings )
{
    CORE::CString::StringVector names;
    CAssetPackManifest::GetCookerRules( names );
    for ( size_t r=0; r<names.size(); ++r )
    {
        if ( !CAssetPackManifest::HasRule( settings, names[ r ] ) )
            continue;
        const CORE::CDataNode* own = settings.FindChild( names[ r ] );
        const CORE::CDataNode* ofPack = manifest.m_rules.FindChild( names[ r ] );
        if ( !CAssetPackManifest::HasRule( manifest.m_rules, names[ r ] ) || ( GUCEF_NULL == own ) != ( GUCEF_NULL == ofPack ) )
            return names[ r ];
        if ( GUCEF_NULL != own && CCanonicalJson::Hash( *own ) != CCanonicalJson::Hash( *ofPack ) )
            return names[ r ];
    }
    return CORE::CString::Empty;
}

/** The exporter, the cookers and the processing settings of the run; false with the problem when a plugin is missing */
bool
ResolvePlugins( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, SRunSetup& setup )
{
    CAssetPluginRegistry& plugins = Plugins();
    if ( setup.importers.empty() )
    {
        setup.problemSubject = manifest.m_importer;
        if ( CAssetPackManifest::AutoImporter == manifest.m_importer.Lowercase() )
            setup.problem = "no importer is registered (are the importer plugins loaded?)";
        else
            setup.problem = "the importer is not registered (is its plugin loaded?)";
        return false;
    }
    if ( !plugins.TryGetExporter( manifest.m_exporter, setup.exporter ) && PIPELINEMODE_FULL == options.mode )
    {
        setup.problemSubject = manifest.m_exporter;
        setup.problem = "the exporter of the intermediate is not registered (is its plugin loaded?)";
        return false;
    }
    if ( !options.noCook )
        setup.targets = options.cookTargets.empty() ? manifest.m_cookTargets : options.cookTargets;
    for ( size_t i=0; i<setup.targets.size(); ++i )
    {
        TAssetCookerPtr cooker;
        if ( !plugins.TryGetCooker( setup.targets[ i ], cooker ) )
        {
            setup.problemSubject = setup.targets[ i ];
            setup.problem = "there is no cooker for the target (is its plugin loaded?)";
            return false;
        }
        // a target that was asked for by an alias is the cooker's own name from here on
        setup.targets[ i ] = cooker->GetTargetName();
        setup.cookers.push_back( cooker );
        setup.cookerVersions[ "cooker:" + cooker->GetTargetName() ] = CTextureEncoder::GetCacheVersion( cooker->GetVersion() );
        const UInt32 limit = cooker->GetMaxBonesPerSubMesh();
        if ( limit > 0 && ( 0 == setup.maxBones || limit < setup.maxBones ) )
            setup.maxBones = limit;
    }
    if ( !CheckCookerRules( manifest, setup ) )
        return false;
    setup.profiles = manifest.m_cookProfiles;
    if ( setup.profiles.empty() )
        setup.profiles.push_back( CCookProfile() );

    CORE::CDataNode processing;
    manifest.GetProcessingSettings( processing );
    // the intermediate does not depend on the cook targets: a run with other targets does not import again
    processing.DelChild( "cookTargets" );
    processing.SetAttribute( "maxBones", setup.maxBones );
    setup.processingHash = CCanonicalJson::Hash( processing );
    return true;
}

/** Why the licence record refuses the pack; empty when it allows the conversion. 'record' is the record when one was read */
CORE::CString
CheckLicence( const CAssetPackManifest& manifest, CLicenceRecord& record, bool& recordRead )
{
    recordRead = false;
    const CORE::CString recordPath = manifest.GetLicenceRecordPath();
    if ( recordPath.IsNULLOrEmpty() )
        return "the manifest names no licence record";
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( recordPath ) || !record.Load( recordPath ) )
        return "there is no readable licence record at " + recordPath;
    recordRead = true;
    if ( record.m_id != manifest.m_licenceRecord )
        return "the licence record at " + recordPath + " has the identifier " + record.m_id + ", not " + manifest.m_licenceRecord;
    CORE::CString refusal;
    record.AllowsConversion( refusal );
    return refusal;
}

/** Whether an entry of the asset filter names one file: it has no wildcard */
bool
IsPathRequest( const CORE::CString& entry )
{
    return entry.HasChar( '*' ) < 0 && entry.HasChar( '?' ) < 0;
}

/**
 *  Makes the files the run works on files of the pack: each file asked for by its path is taken from the VFS, whatever a
 *  listing says, after the archive files it passes through are opened ('problems' has the ones that cannot be had). The
 *  archive files of the whole source are opened and listed for work on the whole pack: a run without filter or with a glob,
 *  and a run that indexes the pack.
 */
void
PrepareSources( const CAssetPipelineOptions& options, CAssetPackContext& context, const GUCEF::vector< TAssetImporterPtr >& importers,
                CORE::CString::StringMap& problems )
{
    bool wholePack = options.assetGlobs.empty() || options.indexOnly || !options.noIndex;
    for ( size_t g=0; g<options.assetGlobs.size(); ++g )
    {
        if ( !IsPathRequest( options.assetGlobs[ g ] ) )
        {
            wholePack = true;
            continue;
        }
        CORE::CString problem;
        if ( !context.AddRequestedFile( options.assetGlobs[ g ], problem ) )
            problems[ options.assetGlobs[ g ] ] = problem;
    }
    if ( wholePack )
        context.ExpandArchives( importers );
}

/** Tells in the report which archive files of the pack could not be opened. A run over the pack that may not open more is not complete: an error */
void
ReportArchiveProblems( const CAssetPipelineOptions& options, const CAssetPackContext& context, CConversionReport& report )
{
    bool wholePack = options.assetGlobs.empty();
    for ( size_t g=0; g<options.assetGlobs.size() && !wholePack; ++g )
        wholePack = !IsPathRequest( options.assetGlobs[ g ] );
    const CAssetPackContext::TArchiveProblemVector& problems = context.GetArchiveProblems();
    for ( size_t p=0; p<problems.size(); ++p )
    {
        report.SelectAsset( CORE::CString::Empty );
        if ( problems[ p ].limitReached && wholePack && !options.indexOnly )
            report.AddError( PipelineSource, problems[ p ].assetPath, problems[ p ].assetPath + ": " + problems[ p ].message );
        else
            report.AddWarning( PipelineSource, problems[ p ].assetPath, problems[ p ].assetPath + ": " + problems[ p ].message );
    }
}

/** The entries of the asset filter no asset of the run answers, with the reason */
void
FindUnmatchedRequests( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, const CAssetPackContext& context,
                       const TSelectedAssetVector& selected, const CORE::CString::StringMap& problems, CConversionReport::TUnmatchedVector& unmatched )
{
    unmatched.clear();
    for ( size_t g=0; g<options.assetGlobs.size(); ++g )
    {
        const CORE::CString& request = options.assetGlobs[ g ];
        bool matched = false;
        for ( size_t s=0; s<selected.size() && !matched; ++s )
            matched = request == selected[ s ].assetPath || CORE::CGlobPattern::IsMatch( request, selected[ s ].assetPath, false );
        if ( matched )
            continue;
        CConversionReport::CUnmatchedRequest item;
        item.request = request;
        if ( !IsPathRequest( request ) )
        {
            item.reason = "no asset of the pack that can be converted matches it";
        }
        else
        {
            const CORE::CString path = CVfsPaths::Normalize( request );
            CORE::CString::StringMap::const_iterator problem = problems.find( request );
            if ( !context.HasFile( path ) )
            {
                item.missing = true;
                item.reason = problem != problems.end() ? (*problem).second : CORE::CString( "the source of the pack has no such file" );
            }
            else
            if ( !manifest.IsAssetSelected( path ) )
                item.reason = "the assets globs of the manifest do not convert it";
            else
            if ( CAssetPackContext::IsContentArchive( path ) )
                item.reason = "it is an archive file: ask for files in it, or for \"" + path + "/**\"";
            else
                item.reason = "no loaded importer converts this file";
        }
        unmatched.push_back( item );
    }
}

/**
 *  Writes the unmatched requests into the report, as findings about the pack: a file that was asked for and is not there is
 *  an error, and a run that matches nothing at all has failed. False in the latter case
 */
bool
ReportUnmatchedRequests( const CAssetPipelineOptions& options, const CConversionReport::TUnmatchedVector& unmatched, bool nothingSelected, CConversionReport& report )
{
    const bool nothing = nothingSelected && !options.assetGlobs.empty();
    for ( size_t u=0; u<unmatched.size(); ++u )
    {
        const CConversionReport::CUnmatchedRequest& item = unmatched[ u ];
        report.AddUnmatchedRequest( item.request, item.reason, item.missing );
        const CORE::CString message = "\"" + item.request + "\" was asked for: " + item.reason;
        report.SelectAsset( CORE::CString::Empty );
        if ( item.missing || nothing )
            report.AddError( PipelineSource, item.request, message );
        else
            report.AddWarning( PipelineSource, item.request, message );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPipeline: Pack " << report.GetPackId() << ": " << message );
    }
    if ( nothing )
        report.SetNothingMatched();
    return !nothing;
}

/** The assets of the run: the files an importer can import, selected by the manifest and the asset filter of the options */
void
SelectAssets( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, CAssetPackContext& context,
              const GUCEF::vector< TAssetImporterPtr >& importers, TSelectedAssetVector& selected, CORE::CString::StringVector& filteredOut )
{
    selected.clear();
    filteredOut.clear();
    GUCEF::map< CORE::CString, CORE::CString > intermediateNames;
    const CORE::CString::StringVector& files = context.GetFiles();
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !manifest.IsAssetSelected( files[ f ] ) )
            continue;
        for ( size_t i=0; i<importers.size(); ++i )
        {
            if ( !importers[ i ]->CanImport( context.ToVfsPath( files[ f ] ), context ) )
                continue;
            if ( !options.IsInAssetFilter( files[ f ] ) )
            {
                filteredOut.push_back( files[ f ] );
                break;
            }
            SSelectedAsset asset;
            asset.assetPath = files[ f ];
            asset.importer = importers[ i ];
            const CORE::CString stem = CVfsPaths::WithoutExtension( files[ f ] ).Lowercase();
            GUCEF::map< CORE::CString, CORE::CString >::const_iterator taken = intermediateNames.find( stem );
            if ( taken != intermediateNames.end() )
                asset.clashWith = (*taken).second;
            else
                intermediateNames[ stem ] = files[ f ];
            selected.push_back( asset );
            break;
        }
    }
}

/**
 *  Reads the authored mesh that stands in for the source of an asset. It is in the form of the intermediate, so it is
 *  read with the defaults of the glTF importer, not with the settings of the source
 */
bool
ImportReplacementMesh( const CORE::CString& meshPath, const CAssetPackManifest& manifest, CAssetScene& scene, CConversionReport& report )
{
    TAssetImporterPtr importer;
    if ( !CAssetConverterGlobal::Instance()->GetPluginRegistry().TryGetImporter( "gltf", importer ) )
    {
        report.AddError( "AssetPipeline", meshPath, "the glTF importer that reads replacement meshes is not registered" );
        return false;
    }
    CAssetPackManifest replacement;
    replacement.m_id = manifest.m_id;
    replacement.m_source = "/" + CVfsPaths::Normalize( CVfsPaths::FolderOf( meshPath ) );
    replacement.m_intermediate = replacement.m_source;
    CAssetPackContext replacementContext;
    if ( !replacementContext.Open( replacement ) )
    {
        report.AddError( "AssetPipeline", meshPath, "the folder of the replacement mesh cannot be read" );
        return false;
    }
    const CORE::CDataNode settings = scene.m_settings;
    CORE::CDataNode defaults( "settings", GUCEF_DATATYPE_OBJECT );
    importer->GetDefaultSettings( defaults );
    scene.m_settings = defaults;
    const bool imported = importer->Import( CVfsPaths::Join( CVfsPaths::FolderOf( meshPath ), CVfsPaths::NameOf( meshPath ) ), replacementContext, scene, report );
    scene.m_settings = settings;
    scene.AddDependency( meshPath );
    if ( imported )
        report.AddInfo( "AssetPipeline", meshPath, "the authored mesh takes the place of the source" );
    return imported;
}

/** The cook target of a "cooker:<target>" key of the cooker versions */
CORE::CString
GetTargetOfCookerKey( const CORE::CString& key )
{
    return key.CutChars( (UInt32) key.HasChar( ':', true ) + 1, true );
}

/**
 *  The targets of the run whose cooker is not the one that made the cooked files of the stored entry: the target is missing
 *  from 'cookedBy' or its version differs. 'detail' names the first of them like the cache comparison does.
 */
void
FindStaleCookTargets( const CAssetCacheEntry& stored, const CAssetCacheEntry::TPluginVersionMap& cookerVersions,
                      CORE::CString::StringVector& targets, CORE::CString& detail )
{
    targets.clear();
    detail.Clear();
    for ( CAssetCacheEntry::TPluginVersionMap::const_iterator c=cookerVersions.begin(); c!=cookerVersions.end(); ++c )
    {
        const CORE::CString target = GetTargetOfCookerKey( (*c).first );
        CAssetCacheEntry::TPluginVersionMap::const_iterator recorded = stored.m_cookedBy.find( target );
        if ( recorded != stored.m_cookedBy.end() && (*recorded).second == (*c).second )
            continue;
        if ( detail.IsNULLOrEmpty() )
        {
            if ( recorded == stored.m_cookedBy.end() )
                detail = (*c).first + " added";
            else
                detail = (*c).first + " " + CORE::UInt32ToString( (*recorded).second ) + " -> " + CORE::UInt32ToString( (*c).second );
        }
        targets.push_back( target );
    }
}

/** The targets of the run, those a run that cooks everything cooks the asset for */
void
GetAllCookTargets( const CAssetCacheEntry::TPluginVersionMap& cookerVersions, CORE::CString::StringVector& targets )
{
    targets.clear();
    for ( CAssetCacheEntry::TPluginVersionMap::const_iterator c=cookerVersions.begin(); c!=cookerVersions.end(); ++c )
        targets.push_back( GetTargetOfCookerKey( (*c).first ) );
}

/** Whether the target is one of the list */
bool
HasCookTarget( const CORE::CString::StringVector& targets, const CORE::CString& target )
{
    return targets.end() != std::find( targets.begin(), targets.end(), target );
}

/** Whether the list has a file of this path and cook profile */
bool
HasFile( const CAssetCacheEntry::TFileVector& files, const CConversionReportFile& file )
{
    for ( size_t i=0; i<files.size(); ++i )
        if ( files[ i ].path == file.path && files[ i ].profile == file.profile )
            return true;
    return false;
}

/**
 *  Writes the cache entry of an asset that converted without errors, with the files its report entry lists. The cooked files
 *  that the stored entry holds for cook targets this run did not cook ('cookerVersions' names those it did) stay in it;
 *  those of the targets of the run that are not listed are kept as superseded ones for RemoveSupersededFiles().
 */
void
SaveCacheEntry( CAssetConversionJob& job, const CConversionReportEntry* entry, bool cookPending, const CORE::CString& intermediateDir )
{
    if ( GUCEF_NULL == entry || entry->HasErrors() )
        return;
    job.cacheEntry.m_files = entry->files;
    const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath );
    CAssetCacheEntry previous;
    if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( entryPath ) && previous.Load( entryPath ) )
    {
        for ( size_t f=0; f<previous.m_superseded.size(); ++f )
            if ( !HasFile( job.cacheEntry.m_superseded, previous.m_superseded[ f ] ) )
                job.cacheEntry.m_superseded.push_back( previous.m_superseded[ f ] );
        for ( size_t f=0; f<previous.m_files.size(); ++f )
        {
            const CConversionReportFile& old = previous.m_files[ f ];
            if ( !old.IsCooked() || old.target.IsNULLOrEmpty() || HasFile( job.cacheEntry.m_files, old ) )
                continue;
            if ( job.cookerVersions.end() == job.cookerVersions.find( "cooker:" + old.target ) )
                job.cacheEntry.m_files.push_back( old );
            else
            if ( !HasFile( job.cacheEntry.m_superseded, old ) )
                job.cacheEntry.m_superseded.push_back( old );
        }
    }
    // the cookers that made the cooked files of this run; the stored versions of the other targets stay
    if ( !cookPending && job.cookAllowed )
    {
        for ( size_t t=0; t<job.cookTargets.size(); ++t )
        {
            CAssetCacheEntry::TPluginVersionMap::const_iterator v = job.cookerVersions.find( "cooker:" + job.cookTargets[ t ] );
            if ( v != job.cookerVersions.end() )
                job.cacheEntry.m_cookedBy[ job.cookTargets[ t ] ] = (*v).second;
        }
    }
    job.cacheEntry.m_cookPending = cookPending;
    if ( !job.cacheEntry.Save( CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath ) ) )
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: The cache entry of " << job.assetPath << " cannot be written" );
}

/**
 *  The authored inputs of an asset that are part of its cache key: those the run names, and the authored clips, which the
 *  cookers read whatever the run names
 */
void
ListAuthoredInputs( const CORE::CString& intermediateDir, const CORE::CString& assetPath, const CORE::CString::StringVector& named, CORE::CString::StringVector& paths )
{
    CORE::CString::StringVector placements;
    const CORE::CString clips = CAuthoredInputFiles::StemToken + CAuthoredClips::FolderSuffix + "/" + CAuthoredInputFiles::NameToken;
    placements.push_back( clips + CAuthoredClips::ClipSuffix );
    placements.push_back( clips + CAuthoredClips::MetaSuffix );
    for ( size_t i=0; i<named.size(); ++i )
        if ( placements.end() == std::find( placements.begin(), placements.end(), named[ i ] ) )
            placements.push_back( named[ i ] );
    CAuthoredInputFiles::ListOfAsset( intermediateDir, assetPath, placements, paths );
}

/** The placements of a run: those it names, else every authored input the converter reads */
CORE::CString::StringVector
GetPlacementsOfRun( const CORE::CString::StringVector& named )
{
    if ( !named.empty() )
        return named;
    CORE::CString::StringVector placements;
    CAuthoredInputFiles::GetDefaultPlacements( placements );
    return placements;
}

/** A recorded path moved from below one folder to below another, when it was below the first */
void
MovePath( CORE::CString& path, const CORE::CString& from, const CORE::CString& to )
{
    CORE::CString relative;
    if ( CVfsPaths::MakeRelative( from, path, relative ) )
        path = CVfsPaths::Join( to, relative );
}

/** The intermediate folder the files of an entry were written in: the one of the sidecar the entry lists; empty when it lists none */
CORE::CString
GetRecordedIntermediateDir( const CAssetCacheEntry& entry )
{
    const CORE::CString sidecar = "/" + CVfsPaths::WithoutExtension( entry.m_assetPath ) + ".conversion.json";
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        const CORE::CString path = CVfsPaths::Normalize( entry.m_files[ f ].path );
        if ( !entry.m_files[ f ].IsCooked() && path.Length() > sidecar.Length() && path.EndsWith( sidecar ) )
            return path.CutChars( sidecar.Length(), false );
    }
    return CORE::CString::Empty;
}

/**
 *  Puts the rig edit document of the asset of a stored entry into the current state of that entry, so it is judged as a
 *  conversion judges it: one that came since the conversion, that differs or that is gone is a changed dependency. The
 *  folder that counts is the one the entry was read from, else the one its files name. A document the conversion read
 *  keeps the path it was recorded with, which can be that of a staging folder. A document that is not there is only
 *  taken as gone when the sidecar of the asset shows that the folder is the intermediate.
 */
void
CheckRigEditDocument( const CAssetCacheEntry& stored, CAssetCacheEntry& now )
{
    const CORE::CString recordedDir = GetRecordedIntermediateDir( stored );
    const CORE::CString intermediateDir = stored.m_intermediateDir.IsNULLOrEmpty() ? recordedDir : stored.m_intermediateDir;
    const CORE::CString documentPath = CRigEditPostProcessor::GetDocumentPath( intermediateDir, stored.m_assetPath );
    if ( documentPath.IsNULLOrEmpty() )
        return;
    CORE::CString key = CRigEditPostProcessor::GetDocumentPath( recordedDir, stored.m_assetPath );
    if ( stored.m_dependencies.end() == stored.m_dependencies.find( key ) )
        key = documentPath;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( vfs.FileExists( documentPath ) )
        now.m_dependencies[ key ] = CContentHash::HashFile( documentPath );
    else
    if ( stored.m_dependencies.end() != stored.m_dependencies.find( key ) && vfs.FileExists( CConversionSidecar::GetPath( intermediateDir, stored.m_assetPath ) ) )
        now.m_dependencies[ key ] = CORE::CString::Empty;
}

/**
 *  The rig mapping files that can matter to the stored entry of an asset: all of an asset whose conversion made skeletons
 *  (it can have one per skeleton), else only the one named after the asset, which spares a folder listing per asset.
 */
void
ListRigMappingDocuments( const CAssetCacheEntry& stored, const CORE::CString& intermediateDir, const CORE::CString& assetPath, CORE::CString::StringVector& documents )
{
    documents.clear();
    if ( stored.m_plugins.end() != stored.m_plugins.find( CAssetAnimationExporter::SettingsName ) )
    {
        CRigMappingLookup::ListDocuments( intermediateDir, assetPath, documents );
        return;
    }
    const CORE::CString own = CRigMappingLookup::GetMappingPath( intermediateDir, assetPath );
    if ( !own.IsNULLOrEmpty() && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( own ) )
        documents.push_back( own );
}

/**
 *  Puts the rig mapping files of the asset of a stored entry into the current state of that entry, as
 *  CheckRigEditDocument() does for the rig edit document: one that came since the conversion, that differs or that is
 *  gone is a changed dependency.
 */
void
CheckRigMappingDocuments( const CAssetCacheEntry& stored, CAssetCacheEntry& now )
{
    const CORE::CString recordedDir = GetRecordedIntermediateDir( stored );
    const CORE::CString intermediateDir = stored.m_intermediateDir.IsNULLOrEmpty() ? recordedDir : stored.m_intermediateDir;
    if ( intermediateDir.IsNULLOrEmpty() )
        return;
    CORE::CString::StringVector documents;
    ListRigMappingDocuments( stored, intermediateDir, stored.m_assetPath, documents );
    for ( size_t i=0; i<documents.size(); ++i )
    {
        // a file the conversion read keeps the path it was recorded with, which can be that of a staging folder
        CORE::CString key = documents[ i ];
        CORE::CString relative;
        if ( !recordedDir.IsNULLOrEmpty() && CVfsPaths::MakeRelative( intermediateDir, documents[ i ], relative ) )
        {
            const CORE::CString recorded = CVfsPaths::Join( recordedDir, relative );
            if ( stored.m_dependencies.end() != stored.m_dependencies.find( recorded ) )
                key = recorded;
        }
        now.m_dependencies[ key ] = CContentHash::HashFile( documents[ i ] );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( CConversionSidecar::GetPath( intermediateDir, stored.m_assetPath ) ) )
        return;
    for ( CAssetCacheEntry::THashMap::const_iterator d = stored.m_dependencies.begin(); d != stored.m_dependencies.end(); ++d )
        if ( (*d).first.EndsWith( CRigMappingLookup::FileSuffix ) && !vfs.FileExists( (*d).first ) && documents.end() == std::find( documents.begin(), documents.end(), (*d).first ) )
            now.m_dependencies[ (*d).first ] = CORE::CString::Empty;
}

/**
 *  Puts the other authored inputs of the asset of a stored entry (CAuthoredInputFiles::GetDefaultPlacements()) into the
 *  current state of that entry: one that came since the conversion, that differs or that is gone is a changed dependency.
 */
void
CheckAuthoredFiles( const CAssetCacheEntry& stored, CAssetCacheEntry& now )
{
    const CORE::CString recordedDir = GetRecordedIntermediateDir( stored );
    const CORE::CString intermediateDir = stored.m_intermediateDir.IsNULLOrEmpty() ? recordedDir : stored.m_intermediateDir;
    if ( intermediateDir.IsNULLOrEmpty() )
        return;
    CORE::CString::StringVector placements;
    CAuthoredInputFiles::GetDefaultPlacements( placements );
    CORE::CString::StringVector paths;
    CAuthoredInputFiles::ListOfAsset( intermediateDir, stored.m_assetPath, placements, paths );
    CORE::CString::StringSet keys;
    for ( size_t i=0; i<paths.size(); ++i )
    {
        CORE::CString key = paths[ i ];
        CORE::CString relative;
        if ( !recordedDir.IsNULLOrEmpty() && CVfsPaths::MakeRelative( intermediateDir, paths[ i ], relative ) )
        {
            const CORE::CString recorded = CVfsPaths::Join( recordedDir, relative );
            if ( stored.m_dependencies.end() != stored.m_dependencies.find( recorded ) )
                key = recorded;
        }
        keys.insert( key );
        now.m_dependencies[ key ] = CContentHash::HashFile( paths[ i ] );
    }
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.FileExists( CConversionSidecar::GetPath( intermediateDir, stored.m_assetPath ) ) )
        return;
    for ( CAssetCacheEntry::THashMap::const_iterator d = stored.m_dependencies.begin(); d != stored.m_dependencies.end(); ++d )
        if ( keys.end() == keys.find( (*d).first ) && CAuthoredInputFiles::IsAuthoredInput( (*d).first, placements ) && !vfs.FileExists( (*d).first ) )
            now.m_dependencies[ (*d).first ] = CORE::CString::Empty;
}

/**
 *  The variant folder of a cook target below its output folder: a target with an output of its own has no folder of the
 *  target in it, the others have one when the run has more than one target.
 */
CORE::CString
GetTargetVariantFolder( const CAssetPackManifest& manifest, const CORE::CString& target, const CORE::CString& profile,
                        UInt32 targetCount, UInt32 profileCount )
{
    return CAssetPipeline::GetCookVariantFolder( target, profile, GUCEF_NULL != manifest.FindTargetOutput( target ) ? 1 : targetCount, profileCount );
}

/** Whether a cooked file is one of the cook target; a file that names no target is taken as one of any, a run that names none moves all */
bool
IsFileOfCookTarget( const CConversionReportFile& file, const CORE::CString& cookTarget )
{
    return cookTarget.IsNULLOrEmpty() || file.target.IsNULLOrEmpty() || file.target == cookTarget;
}

/**
 *  The recorded paths of a cache entry as they are now, for outputs that were made in other folders than the ones they are
 *  in (a run into a staging folder that was put in place afterwards). The folder the intermediate files were made in is the
 *  one of the sidecar the entry lists. The cooked files of a profile of the earlier layout are below "<profile folder>/<pack id>",
 *  where the profile folder is below one of the cook target 'target' when a run has several (empty else); those of the present
 *  layout are below the folder of the asset ("<asset path without extension>/") or beside it in the folder they were cooked in,
 *  which is the folder of the profile. With an empty 'profileDir' the intermediate files alone are moved. Of the cooked files only
 *  those of the cook target 'cookTarget' (and those that name no target) are moved: a run of one target leaves the files of the
 *  others where they are; an empty 'cookTarget' means a run that names no target. True when a path changed.
 */
bool
RelocateEntry( CAssetCacheEntry& entry, const CORE::CString& intermediateDir, const CORE::CString& profile, const CORE::CString& profileDir,
               const CORE::CString& packId, const CORE::CString& target, const CORE::CString& cookTarget )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString madeIn = GetRecordedIntermediateDir( entry );
    if ( !madeIn.IsNULLOrEmpty() && vfs.FileExists( CConversionSidecar::GetPath( madeIn, entry.m_assetPath ) ) )
        madeIn.Clear();
    const CORE::CString marker = "/" + ( target.IsNULLOrEmpty() ? CORE::CString::Empty : target + "/" ) + profile + "/" + packId + "/";
    CORE::CString::StringVector packMarkers;
    packMarkers.push_back( marker );
    if ( !target.IsNULLOrEmpty() )
        packMarkers.push_back( "/" + target + "/" + packId + "/" );
    packMarkers.push_back( "/" + profile + "/" + packId + "/" );
    packMarkers.push_back( "/" + packId + "/" );
    // the folder the cooked files of the present layout were made in: what comes before the folder of the asset
    CORE::CString cookedIn;
    const CORE::CString assetMarker = "/" + CVfsPaths::WithoutExtension( CVfsPaths::Normalize( entry.m_assetPath ) ) + "/";
    for ( size_t f=0; f<entry.m_files.size() && cookedIn.IsNULLOrEmpty() && !profileDir.IsNULLOrEmpty(); ++f )
    {
        if ( !entry.m_files[ f ].IsCooked() || entry.m_files[ f ].profile != profile || !IsFileOfCookTarget( entry.m_files[ f ], cookTarget ) )
            continue;
        const CORE::CString path = "/" + CVfsPaths::Normalize( entry.m_files[ f ].path );
        const Int32 at = path.HasSubstr( assetMarker, true );
        if ( at <= 0 || path.HasSubstr( marker, true ) >= 0 )
            continue;
        // with several targets the folder of the target is part of the folder the files were made in
        const CORE::CString madeIn = CVfsPaths::Normalize( path.SubstrFromRange( 0, (UInt32) at ) );
        if ( target.IsNULLOrEmpty() || ( "/" + madeIn + "/" ).HasSubstr( "/" + target + "/", true ) >= 0 )
            cookedIn = madeIn;
    }
    if ( cookedIn == CVfsPaths::Normalize( profileDir ) )
        cookedIn.Clear();
    bool changed = false;
    for ( size_t f=0; f<entry.m_files.size(); ++f )
    {
        CConversionReportFile& file = entry.m_files[ f ];
        CORE::CString::StringVector paths( file.references );
        paths.push_back( file.path );
        for ( size_t p=0; p<paths.size(); ++p )
        {
            const CORE::CString recorded = paths[ p ];
            if ( !madeIn.IsNULLOrEmpty() )
                MovePath( paths[ p ], madeIn, intermediateDir );
            if ( !profileDir.IsNULLOrEmpty() && file.profile == profile && IsFileOfCookTarget( file, cookTarget ) )
            {
                const CORE::CString path = CVfsPaths::Normalize( paths[ p ] );
                // the folders of a cooker that names its files with the pack id below the folder of the profile: the earlier layout
                // with its profile folder, then without one (the folder of the target or the output folder itself); a path is only
                // moved to a file that is there
                bool moved = false;
                for ( size_t m=0; m<packMarkers.size() && !moved; ++m )
                {
                    const Int32 at = path.HasSubstr( packMarkers[ m ], true );
                    if ( at < 0 )
                        continue;
                    const CORE::CString there = CVfsPaths::Join( profileDir, path.CutChars( (UInt32) at + packMarkers[ m ].Length() - packId.Length() - 1, true ) );
                    if ( there != path && vfs.FileExists( there ) )
                    {
                        paths[ p ] = there;
                        moved = true;
                    }
                }
                if ( !moved && !cookedIn.IsNULLOrEmpty() )
                {
                    CORE::CString there = path;
                    MovePath( there, cookedIn, CVfsPaths::Normalize( profileDir ) );
                    if ( there != path && vfs.FileExists( there ) )
                        paths[ p ] = there;
                }
            }
            changed = changed || recorded != paths[ p ];
        }
        file.path = paths.back();
        paths.pop_back();
        file.references = paths;
    }
    return changed;
}

/**
 *  The dependencies of a stored entry that are not where they are recorded because the folders the run read them from are
 *  gone: those below the intermediate folder the files were made in ('madeIn', empty when that folder is still there; the
 *  rig edit document) go below the present one, those of the source (an ingest reads the content in a staging folder) are
 *  found by the path in the pack the sidecar of the asset names them by. True when a path changed.
 */
bool
RelocateDependencies( CAssetCacheEntry& entry, const CAssetPackContext& context, const CORE::CString& madeIn, const CORE::CString& intermediateDir )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    CORE::CString::StringVector named;
    bool sidecarRead = false;
    bool changed = false;
    CAssetCacheEntry::THashMap moved;
    for ( CAssetCacheEntry::THashMap::const_iterator d=entry.m_dependencies.begin(); d!=entry.m_dependencies.end(); ++d )
    {
        CORE::CString path = (*d).first;
        if ( !vfs.FileExists( path ) )
        {
            CORE::CString relative;
            if ( !madeIn.IsNULLOrEmpty() && CVfsPaths::MakeRelative( madeIn, path, relative ) )
            {
                path = CVfsPaths::Join( intermediateDir, relative );
            }
            else
            {
                if ( !sidecarRead )
                {
                    CORE::CDataNode sidecar;
                    const CORE::CString sidecarPath = CConversionSidecar::GetPath( intermediateDir, entry.m_assetPath );
                    if ( vfs.FileExists( sidecarPath ) && CCanonicalJson::Load( sidecarPath, sidecar ) )
                        sidecar.GetValuesOfChildByName( "dependencies", named );
                    sidecarRead = true;
                }
                const CORE::CString recorded = CVfsPaths::Normalize( path );
                CORE::CString inPack;
                for ( size_t n=0; n<named.size(); ++n )
                    if ( named[ n ].Length() > inPack.Length() && recorded.EndsWith( "/" + named[ n ] ) )
                        inPack = named[ n ];
                if ( !inPack.IsNULLOrEmpty() && vfs.FileExists( context.ToVfsPath( inPack ) ) )
                    path = context.ToVfsPath( inPack );
            }
            changed = changed || path != (*d).first;
        }
        moved[ path ] = (*d).second;
    }
    entry.m_dependencies = moved;
    return changed;
}

/** Moves the recorded paths of the stored entry of a job to the folders of the job; true when a path changed */
bool
RelocateStoredEntry( const CAssetConversionJob& job, CAssetCacheEntry& stored )
{
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CAssetPackManifest& manifest = *job.manifest;
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    const CORE::CString outputDir = job.outputDir.IsNULLOrEmpty() ? manifest.GetOutputPath() : job.outputDir;

    // the dependencies first: the folder the entry was made in is read from the files before they move
    CORE::CString madeIn = GetRecordedIntermediateDir( stored );
    if ( !madeIn.IsNULLOrEmpty() && vfs.FileExists( CConversionSidecar::GetPath( madeIn, stored.m_assetPath ) ) )
        madeIn.Clear();
    bool changed = RelocateDependencies( stored, *job.context, madeIn, intermediateDir );
    changed = RelocateEntry( stored, intermediateDir, CORE::CString::Empty, CORE::CString::Empty, manifest.m_id, CORE::CString::Empty, CORE::CString::Empty ) || changed;

    CORE::CString::StringSet profiles;
    for ( size_t f=0; f<stored.m_files.size(); ++f )
        if ( stored.m_files[ f ].IsCooked() )
            profiles.insert( stored.m_files[ f ].profile );
    const UInt32 profileCount = manifest.m_cookProfiles.empty() ? 1 : (UInt32) manifest.m_cookProfiles.size();
    for ( CORE::CString::StringSet::const_iterator p=profiles.begin(); p!=profiles.end(); ++p )
    {
        if ( job.cookerVersions.size() <= 1 )
        {
            const CORE::CString variant = CAssetPipeline::GetCookVariantFolder( CORE::CString::Empty, (*p), 1, profileCount );
            const CORE::CString singleTarget = job.cookerVersions.empty() ? CORE::CString::Empty : GetTargetOfCookerKey( job.cookerVersions.begin()->first );
            changed = RelocateEntry( stored, intermediateDir, (*p), CVfsPaths::Join( manifest.GetTargetOutputPath( singleTarget, outputDir ), variant ), manifest.m_id, CORE::CString::Empty, singleTarget ) || changed;
            continue;
        }
        for ( CAssetCacheEntry::TPluginVersionMap::const_iterator c=job.cookerVersions.begin(); c!=job.cookerVersions.end(); ++c )
        {
            // "cooker:<target>"
            const CORE::CString target = GetTargetOfCookerKey( (*c).first );
            const bool ownOutput = GUCEF_NULL != manifest.FindTargetOutput( target );
            const CORE::CString variant = GetTargetVariantFolder( manifest, target, (*p), (UInt32) job.cookerVersions.size(), profileCount );
            changed = RelocateEntry( stored, intermediateDir, (*p), CVfsPaths::Join( manifest.GetTargetOutputPath( target, outputDir ), variant ), manifest.m_id,
                                     ownOutput ? CORE::CString::Empty : target, target ) || changed;
        }
    }
    return changed;
}

/** The cache entries of assets inside archive files of the source that are not among the jobs and the files the filter left out */
void
LoadArchiveMemberEntries( const CORE::CString& intermediateDir, const CAssetPackContext& context, const GUCEF::vector< CAssetConversionJob >& jobs,
                          const CORE::CString::StringVector& filteredOut, GUCEF::vector< CAssetCacheEntry >& entries )
{
    static const CORE::CString suffix = ".cache.json";
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    const CORE::CString cacheDir = CVfsPaths::Join( intermediateDir, ".cache" );
    CORE::CString::StringSet known( filteredOut.begin(), filteredOut.end() );
    for ( size_t j=0; j<jobs.size(); ++j )
        known.insert( jobs[ j ].assetPath );
    VFS::CVFS::TStringVector listed;
    vfs.GetFileList( listed, cacheDir, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString relative;
        const CORE::CString path = CVfsPaths::Normalize( listed[ i ] );
        if ( !CVfsPaths::MakeRelative( cacheDir, path, relative ) )
            relative = path;
        if ( relative.Length() <= suffix.Length() || !relative.EndsWith( suffix ) )
            continue;
        const CORE::CString assetPath = relative.CutChars( suffix.Length(), false );
        CORE::CString::StringVector archiveFiles;
        VFS::CVfsSubArchiveLease::GetArchiveFilesOfPath( assetPath, archiveFiles );
        if ( archiveFiles.empty() || known.end() != known.find( assetPath ) || !vfs.FileExists( context.ToVfsPath( archiveFiles[ 0 ] ) ) )
            continue;
        CAssetCacheEntry stored;
        if ( stored.Load( CAssetCacheEntry::GetEntryPath( intermediateDir, assetPath ) ) )
            entries.push_back( stored );
    }
}

/** The cooking of the jobs that are to be cooked, per profile, with the reference graph and the size report of each */
void
CookAssets( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, CAssetPackContext& context, const SRunSetup& setup,
            GUCEF::vector< CAssetConversionJob >& jobs, const CORE::CString::StringVector& filteredOut, CConversionReport& report )
{
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    const CORE::CString outputDir = options.outputDir.IsNULLOrEmpty() ? manifest.GetOutputPath() : options.outputDir;

    // the assets the filter left out keep their files in the references and sizes of the profiles
    GUCEF::vector< CAssetCacheEntry > otherEntries;
    for ( size_t i=0; i<filteredOut.size(); ++i )
    {
        CAssetCacheEntry stored;
        const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( intermediateDir, filteredOut[ i ] );
        if ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( entryPath ) && stored.Load( entryPath ) )
            otherEntries.push_back( stored );
    }

    // a run that did not list the archive files of the pack finds the assets in them through their cache entries
    if ( !options.assetGlobs.empty() && !context.AreArchivesExpanded() )
        LoadArchiveMemberEntries( intermediateDir, context, jobs, filteredOut, otherEntries );

    for ( size_t c=0; c<setup.cookers.size(); ++c )
    {
        for ( size_t p=0; p<setup.profiles.size(); ++p )
        {
            const CORE::CString targetName = setup.cookers[ c ]->GetTargetName();
            const bool ownOutput = GUCEF_NULL != manifest.FindTargetOutput( targetName );
            const CORE::CString variantFolder = GetTargetVariantFolder( manifest, targetName, setup.profiles[ p ].m_name,
                                                                        (UInt32) setup.cookers.size(), (UInt32) setup.profiles.size() );
            const CORE::CString profileDir = CVfsPaths::Join( manifest.GetTargetOutputPath( targetName, outputDir ), variantFolder );
            CCookSettings cookSettings;
            cookSettings.m_target = setup.cookers[ c ]->GetTargetName();
            cookSettings.m_profile = setup.profiles[ p ];
            cookSettings.m_packId = manifest.m_id;
            cookSettings.m_resourcePath = CVfsPaths::Join( manifest.GetTargetOutputResourcePath( targetName ), variantFolder );
            cookSettings.m_variantFolder = variantFolder;
            cookSettings.m_sourceRoot = context.GetSourceRoot();
            cookSettings.m_lodPolicy = manifest.GetLodPolicy();
            const CORE::CDataNode* lod = manifest.m_rules.FindChild( "lod" );
            if ( GUCEF_NULL != lod )
                cookSettings.m_lodSettings = *lod;
            cookSettings.m_colliderPolicy = manifest.GetColliderPolicy();
            cookSettings.m_force = options.force;
            manifest.GetPackSettings( cookSettings.m_settings );
            for ( size_t j=0; j<jobs.size(); ++j )
            {
                if ( !jobs[ j ].cookAllowed || !HasCookTarget( jobs[ j ].cookTargets, cookSettings.m_target ) )
                    continue;
                CCookSettings::SAsset asset;
                asset.assetPath = jobs[ j ].assetPath;
                asset.sidecarFile = CConversionSidecar::GetPath( intermediateDir, jobs[ j ].assetPath );
                for ( size_t f=0; f<jobs[ j ].cacheEntry.m_files.size(); ++f )
                    if ( !jobs[ j ].cacheEntry.m_files[ f ].IsCooked() )
                        asset.files.push_back( jobs[ j ].cacheEntry.m_files[ f ].path );
                cookSettings.m_assets.push_back( asset );
            }
            TAssetCookerPtr cooker = setup.cookers[ c ];
            // one cook at a time in the process: a caller that holds the lock for its whole cook phase is on this thread
            CCookPhaseLock cookLock;
            cookLock.OnPhase( PIPELINEPHASE_COOK );
            report.SetCookTarget( cookSettings.m_target );
            const bool cooked = cookSettings.m_assets.empty() || cooker->Cook( intermediateDir, profileDir, cookSettings, report );
            report.SetCookTarget( CORE::CString::Empty );
            cookLock.OnPhase( PIPELINEPHASE_REPORT );
            if ( !cooked )
            {
                report.SelectAsset( CORE::CString::Empty );
                report.AddError( setup.cookers[ c ]->GetTargetName(), setup.profiles[ p ].m_name, "the cooking failed" );
                // the cooked files of the target are not those of its cooker
                for ( size_t j=0; j<jobs.size(); ++j )
                {
                    CORE::CString::StringVector& cookTargets = jobs[ j ].cookTargets;
                    cookTargets.erase( std::remove( cookTargets.begin(), cookTargets.end(), cookSettings.m_target ), cookTargets.end() );
                }
            }

            // the reference graph and the size report of the profile, of every asset that has cooked files in it
            CConversionReport graphReport;
            const CConversionReport* graphSource = &report;
            if ( !otherEntries.empty() )
            {
                graphReport = report;
                for ( size_t o=0; o<otherEntries.size(); ++o )
                {
                    if ( GUCEF_NULL != graphReport.FindEntry( otherEntries[ o ].m_assetPath ) )
                        continue;
                    CAssetCacheEntry moved = otherEntries[ o ];
                    RelocateEntry( moved, intermediateDir, setup.profiles[ p ].m_name, profileDir, manifest.m_id,
                                   setup.cookers.size() > 1 && !ownOutput ? targetName : CORE::CString::Empty, targetName );
                    CConversionReportEntry& other = graphReport.SelectAsset( moved.m_assetPath );
                    other.cached = true;
                    for ( size_t f=0; f<moved.m_files.size(); ++f )
                        other.AddFile( moved.m_files[ f ] );
                }
                graphSource = &graphReport;
            }
            CReferenceGraph graph;
            graph.Build( *graphSource, setup.profiles[ p ].m_name, profileDir, cookSettings.m_target );
            // the normalized relations of every asset with cooked files in the profile, from its sidecar
            const CConversionReport::TEntryVector& graphEntries = graphSource->GetEntries();
            for ( size_t e=0; e<graphEntries.size(); ++e )
            {
                CORE::CString::StringVector cookedFiles;
                graph.GetFilesOfAsset( graphEntries[ e ].assetPath, cookedFiles );
                const CORE::CString sidecarPath = CConversionSidecar::GetPath( intermediateDir, graphEntries[ e ].assetPath );
                if ( cookedFiles.empty() || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( sidecarPath ) )
                    continue;
                CORE::CDataNode sidecar;
                CAssetReference::TReferenceVector relations;
                if ( CCanonicalJson::Load( sidecarPath, sidecar ) && CConversionSidecar::ReadRelations( sidecar, relations ) )
                    graph.SetRelations( graphEntries[ e ].assetPath, relations );
            }
            CSizeReport sizes;
            sizes.Build( graph, profileDir );
            graph.Save( CVfsPaths::Join( profileDir, "references.json" ) );
            sizes.Save( CVfsPaths::Join( profileDir, "sizes.json" ) );
        }
    }
}

/*-------------------------------------------------------------------------*/

/** The paths a file and its references name, as the keys RemoveSupersededFiles() compares (without case: two names that
 *  differ in case alone are one file on some platforms) */
void
AddNamedPaths( const CAssetCacheEntry::TFileVector& files, CORE::CString::StringSet& paths )
{
    for ( size_t f=0; f<files.size(); ++f )
    {
        paths.insert( CVfsPaths::Normalize( files[ f ].path ).Lowercase() );
        for ( size_t r=0; r<files[ f ].references.size(); ++r )
            paths.insert( CVfsPaths::Normalize( files[ f ].references[ r ] ).Lowercase() );
    }
}

/**
 *  Removes the cooked files that an earlier cook of the assets of the run wrote and this one did not: only files that the
 *  cache entry of the asset records, of a target that was cooked for it without errors, inside the output folder of that
 *  target and profile, in a folder that this run cooked files of the target and profile into (a run with another folder
 *  layout, such as one target of two, leaves the other layout), and that no asset of the pack and nothing of this run lists
 *  or references.
 */
void
RemoveSupersededFiles( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, const SRunSetup& setup,
                       const GUCEF::vector< CAssetConversionJob >& jobs, const CConversionReport& report )
{
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    const CORE::CString outputDir = options.outputDir.IsNULLOrEmpty() ? manifest.GetOutputPath() : options.outputDir;
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();

    CAssetCacheEntry::TFileVector candidates;
    GUCEF::vector< CAssetCacheEntry > changed;
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        const CAssetConversionJob& job = jobs[ j ];
        const CConversionReportEntry* entry = report.FindEntry( job.assetPath );
        if ( !( job.converted || job.cookPending ) || !job.cookAllowed || GUCEF_NULL == entry || entry->HasErrors() )
            continue;
        CAssetCacheEntry stored;
        const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath );
        if ( !vfs.FileExists( entryPath ) || !stored.Load( entryPath ) || stored.m_cookPending || stored.m_superseded.empty() )
            continue;
        CAssetCacheEntry::TFileVector kept;
        for ( size_t f=0; f<stored.m_superseded.size(); ++f )
        {
            if ( HasCookTarget( job.cookTargets, stored.m_superseded[ f ].target ) )
                candidates.push_back( stored.m_superseded[ f ] );
            else
                kept.push_back( stored.m_superseded[ f ] );
        }
        if ( kept.size() == stored.m_superseded.size() )
            continue;
        stored.m_superseded = kept;
        changed.push_back( stored );
    }
    if ( candidates.empty() )
        return;

    // what the pack still names
    CORE::CString::StringSet named;
    CORE::CString::StringSet writtenFolders;
    const CConversionReport::TEntryVector& reportEntries = report.GetEntries();
    for ( size_t e=0; e<reportEntries.size(); ++e )
    {
        AddNamedPaths( reportEntries[ e ].files, named );
        for ( size_t f=0; f<reportEntries[ e ].files.size(); ++f )
        {
            const CConversionReportFile& file = reportEntries[ e ].files[ f ];
            if ( file.IsCooked() )
                writtenFolders.insert( file.target + "|" + file.profile + "|" + CVfsPaths::FolderOf( CVfsPaths::Normalize( file.path ) ) );
        }
    }
    static const CORE::CString suffix = ".cache.json";
    const CORE::CString cacheDir = CVfsPaths::Join( intermediateDir, ".cache" );
    VFS::CVFS::TStringVector listed;
    vfs.GetFileList( listed, cacheDir, true, true, CORE::CString::Empty, GUCEF_UINT32MAX );
    for ( size_t i=0; i<listed.size(); ++i )
    {
        CORE::CString relative;
        const CORE::CString path = CVfsPaths::Normalize( listed[ i ] );
        if ( !CVfsPaths::MakeRelative( cacheDir, path, relative ) )
            relative = path;
        if ( !relative.EndsWith( suffix ) )
            continue;
        CAssetCacheEntry stored;
        if ( !stored.Load( CVfsPaths::Join( cacheDir, relative ) ) )
        {
            // what this asset names is not known, so nothing is removed
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: The cache entry " << relative << " cannot be read: files of earlier cooks are not removed" );
            return;
        }
        AddNamedPaths( stored.m_files, named );
        // an entry can record the folders a run made its files in before they were put in place
        for ( size_t c=0; c<setup.cookers.size(); ++c )
        {
            const CORE::CString targetName = setup.cookers[ c ]->GetTargetName();
            const bool ownOutput = GUCEF_NULL != manifest.FindTargetOutput( targetName );
            for ( size_t p=0; p<setup.profiles.size(); ++p )
            {
                const CORE::CString profileDir = CVfsPaths::Join( manifest.GetTargetOutputPath( targetName, outputDir ),
                    GetTargetVariantFolder( manifest, targetName, setup.profiles[ p ].m_name, (UInt32) setup.cookers.size(), (UInt32) setup.profiles.size() ) );
                CAssetCacheEntry moved = stored;
                if ( RelocateEntry( moved, intermediateDir, setup.profiles[ p ].m_name, profileDir, manifest.m_id,
                                    setup.cookers.size() > 1 && !ownOutput ? targetName : CORE::CString::Empty, targetName ) )
                    AddNamedPaths( moved.m_files, named );
            }
        }
    }

    UInt32 removed = 0;
    for ( size_t i=0; i<candidates.size(); ++i )
    {
        const CConversionReportFile& file = candidates[ i ];
        const CORE::CString path = CVfsPaths::Normalize( file.path );
        if ( named.end() != named.find( path.Lowercase() ) ||
             writtenFolders.end() == writtenFolders.find( file.target + "|" + file.profile + "|" + CVfsPaths::FolderOf( path ) ) )
            continue;
        for ( size_t p=0; p<setup.profiles.size(); ++p )
        {
            if ( setup.profiles[ p ].m_name != file.profile )
                continue;
            const CORE::CString profileDir = CVfsPaths::Join( manifest.GetTargetOutputPath( file.target, outputDir ),
                GetTargetVariantFolder( manifest, file.target, file.profile, (UInt32) setup.cookers.size(), (UInt32) setup.profiles.size() ) );
            CORE::CString relative;
            if ( CVfsPaths::MakeRelative( profileDir, path, relative ) && ( "/" + relative + "/" ).HasSubstr( "/../", true ) < 0 &&
                 vfs.FileExists( path ) && vfs.DeleteFile( path, true ) )
            {
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Removed " << path << ", which an earlier cook wrote and this one did not" );
                ++removed;
            }
        }
    }
    for ( size_t i=0; i<changed.size(); ++i )
        if ( !changed[ i ].Save( CAssetCacheEntry::GetEntryPath( intermediateDir, changed[ i ].m_assetPath ) ) )
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: The cache entry of " << changed[ i ].m_assetPath << " cannot be written" );
    if ( removed > 0 )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << ": " << removed << " files of earlier cooks removed" );
    }
}

/*-------------------------------------------------------------------------*/

/** The run of the cook-only mode: cooks what the intermediate holds for the assets of the run */
bool
CookOnlyRun( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, CAssetPackContext& context,
                          const SRunSetup& setup, GUCEF::vector< CAssetConversionJob >& jobs, const CORE::CString::StringVector& filteredOut,
                          CConversionReport& report, const CORE::CString& reportPath )
{
    // the assets with an intermediate: their cache entries name the files to cook
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    UInt32 withIntermediate = 0;
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        CAssetConversionJob& job = jobs[ j ];
        CConversionReportEntry& entry = report.SelectAsset( job.assetPath );
        entry.importer = job.importer->GetName();
        CAssetCacheEntry stored;
        const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath );
        CORE::CString missing;
        if ( !vfs.FileExists( entryPath ) || !stored.Load( entryPath ) )
            missing = "there is no cache entry of the asset in the intermediate";
        else
            RelocateEntry( stored, intermediateDir, CORE::CString::Empty, CORE::CString::Empty, manifest.m_id, CORE::CString::Empty, CORE::CString::Empty );
        for ( size_t f=0; missing.IsNULLOrEmpty() && f<stored.m_files.size(); ++f )
            if ( !stored.m_files[ f ].IsCooked() && !vfs.FileExists( stored.m_files[ f ].path ) )
                missing = "the intermediate file " + stored.m_files[ f ].path + " is gone";
        if ( !missing.IsNULLOrEmpty() )
        {
            entry.skipped = true;
            report.AddSkipped( PipelineSource, job.assetPath, missing + ": convert the asset first" );
            continue;
        }
        entry.cached = true;
        for ( size_t f=0; f<stored.m_files.size(); ++f )
            if ( !stored.m_files[ f ].IsCooked() )
                entry.AddFile( stored.m_files[ f ] );
        job.cacheEntry = stored;
        job.cached = true;
        job.cookPending = true;
        job.cookAllowed = true;
        GetAllCookTargets( job.cookerVersions, job.cookTargets );
        ++withIntermediate;
    }
    if ( 0 == withIntermediate )
    {
        report.SelectAsset( CORE::CString::Empty );
        report.AddError( PipelineSource, intermediateDir, "there is no intermediate to cook from: convert the pack first" );
        report.SaveJson( reportPath );
        report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
        return false;
    }

    CIAssetPipelineObserver* observer = options.observer;
    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_COOK );
    CookAssets( manifest, options, context, setup, jobs, filteredOut, report );

    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_REPORT );
    UInt32 done = 0;
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        if ( !jobs[ j ].cookPending )
            continue;
        const CConversionReportEntry* entry = report.FindEntry( jobs[ j ].assetPath );
        SaveCacheEntry( jobs[ j ], entry, false, intermediateDir );
        ++done;
        if ( GUCEF_NULL != observer )
        {
            observer->OnAssetFinished( done, withIntermediate, jobs[ j ].assetPath );
            if ( GUCEF_NULL != entry )
                observer->OnAssetReport( *entry, done, withIntermediate );
        }
    }
    RemoveSupersededFiles( manifest, options, setup, jobs, report );
    report.SaveJson( reportPath );
    report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << " cooked from its intermediate: " << withIntermediate << " of " << (UInt32) jobs.size() << " assets" );
    return !report.HasFailures();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CAssetPipeline::CAssetPipeline( void )
    : m_lastRun()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CAssetPipeline::~CAssetPipeline()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CImportActivityLog::SRun&
CAssetPipeline::GetLastRun( void ) const
{GUCEF_TRACE;

    return m_lastRun;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetPipeline::GetCookVariantFolder( const CORE::CString& target, const CORE::CString& profile, UInt32 targetCount, UInt32 profileCount )
{GUCEF_TRACE;

    return CVfsPaths::Join( targetCount > 1 ? target : CORE::CString::Empty, profileCount > 1 ? profile : CORE::CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::GetCurrentPluginVersion( const CORE::CString& pluginKey, UInt32& version )
{GUCEF_TRACE;

    if ( ConverterPluginKey == pluginKey )
    {
        version = CAssetConverterGlobal::GetConverterVersion();
        return true;
    }
    if ( CAssetAnimationExporter::SettingsName == pluginKey )
    {
        version = CAssetAnimationExporter::Version;
        return true;
    }
    const Int32 colon = pluginKey.HasChar( ':', true );
    if ( colon <= 0 )
        return false;
    const CORE::CString role = pluginKey.SubstrFromRange( 0, (UInt32) colon );
    const CORE::CString name = pluginKey.CutChars( (UInt32) colon+1, true );
    CAssetPluginRegistry& plugins = Plugins();
    if ( "importer" == role )
    {
        TAssetImporterPtr plugin;
        if ( !plugins.TryGetImporter( name, plugin ) )
            return false;
        version = plugin->GetVersion();
        return true;
    }
    if ( "missingTool" == role )
    {
        // 1 as long as the tool is missing, as in the key; anything else makes what was imported without it out of date
        const Int32 toolColon = name.HasChar( ':', true );
        TAssetImporterPtr plugin;
        if ( toolColon <= 0 || !plugins.TryGetImporter( name.SubstrFromRange( 0, (UInt32) toolColon ), plugin ) )
            return false;
        CORE::CString::StringVector tools;
        plugin->GetMissingTools( tools );
        version = 0;
        for ( size_t i=0; i<tools.size(); ++i )
        {
            if ( CIAssetImporter::GetMissingToolKey( plugin->GetName(), tools[ i ] ) == pluginKey )
                version = 1;
        }
        return true;
    }
    if ( "exporter" == role )
    {
        TAssetExporterPtr plugin;
        if ( !plugins.TryGetExporter( name, plugin ) )
            return false;
        version = plugin->GetVersion();
        return true;
    }
    if ( "cooker" == role )
    {
        TAssetCookerPtr plugin;
        if ( !plugins.TryGetCooker( name, plugin ) )
            return false;
        version = plugin->GetVersion();
        return true;
    }
    if ( "postProcessor" == role )
    {
        TAssetPostProcessorPtr plugin;
        if ( !plugins.TryGetPostProcessor( name, plugin ) )
            return false;
        version = plugin->GetVersion();
        return true;
    }
    if ( "validator" == role )
    {
        TAssetValidatorPtr plugin;
        if ( !plugins.TryGetValidator( name, plugin ) )
            return false;
        version = plugin->GetVersion();
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

TActivityReason
CAssetPipeline::CheckStoredEntry( const CAssetCacheEntry& stored, const CORE::CString& sourceVfsPath, const CORE::CString& expectedSettingsHash, CORE::CString& detail, bool& sourceVerified )
{GUCEF_TRACE;

    return CheckStoredEntry( stored, sourceVfsPath, expectedSettingsHash, detail, sourceVerified, true );
}

/*-------------------------------------------------------------------------*/

TActivityReason
CAssetPipeline::CheckStoredEntry( const CAssetCacheEntry& stored, const CORE::CString& sourceVfsPath, const CORE::CString& expectedSettingsHash, CORE::CString& detail, bool& sourceVerified, bool judgePluginVersions )
{GUCEF_TRACE;

    detail.Clear();
    CAssetCacheEntry now = stored;

    // the source
    const CORE::CString sourceHash = sourceVfsPath.IsNULLOrEmpty() ? CORE::CString::Empty : CContentHash::HashFile( sourceVfsPath );
    sourceVerified = !sourceHash.IsNULLOrEmpty();
    if ( sourceVerified )
        now.m_sourceHash = sourceHash;

    // the settings, when the caller knows them
    if ( !expectedSettingsHash.IsNULLOrEmpty() )
        now.m_settingsHash = expectedSettingsHash;

    // the plugins that are there now; the others cannot be judged
    CAssetCacheEntry::TPluginVersionMap::const_iterator p = stored.m_plugins.begin();
    while ( judgePluginVersions && p != stored.m_plugins.end() )
    {
        UInt32 version = 0;
        if ( GetCurrentPluginVersion( (*p).first, version ) )
            now.m_plugins[ (*p).first ] = version;
        ++p;
    }

    // the files the import read besides the source
    CAssetCacheEntry::THashMap::const_iterator d = stored.m_dependencies.begin();
    while ( d != stored.m_dependencies.end() )
    {
        const CORE::CString hash = CContentHash::HashFile( (*d).first );
        if ( !hash.IsNULLOrEmpty() )
            now.m_dependencies[ (*d).first ] = hash;
        ++d;
    }

    // the authored input of the asset in the intermediate
    CheckRigEditDocument( stored, now );
    CheckRigMappingDocuments( stored, now );
    CheckAuthoredFiles( stored, now );
    const TActivityReason reason = stored.CompareWith( now, detail );
    if ( ACTIVITYREASON_UNCHANGED != reason || !judgePluginVersions )
        return reason;

    // the cookers that are there now: the cooked files of another version are out of date
    CAssetCacheEntry::TPluginVersionMap::const_iterator c = stored.m_cookedBy.begin();
    while ( c != stored.m_cookedBy.end() )
    {
        UInt32 version = 0;
        if ( GetCurrentPluginVersion( "cooker:" + (*c).first, version ) && version != (*c).second )
        {
            detail = "cooker:" + (*c).first + " " + CORE::UInt32ToString( (*c).second ) + " -> " + CORE::UInt32ToString( version );
            return ACTIVITYREASON_VERSION_CHANGED;
        }
        ++c;
    }
    return reason;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::EvaluateCache( const CAssetConversionJob& job        ,
                               CORE::CDataNode& settings             ,
                               CORE::CString::StringVector& layers   ,
                               CAssetCacheEntry& current             ,
                               CAssetCacheEntry& stored              ,
                               bool& hasStored                       ,
                               TActivityReason& reason               ,
                               CORE::CString& detail                 ,
                               CORE::CString& sourceProblem          )
{GUCEF_TRACE;

    hasStored = false;
    reason = job.reimport ? ACTIVITYREASON_FORCED : ACTIVITYREASON_NEW;
    detail.Clear();
    sourceProblem.Clear();
    if ( GUCEF_NULL == job.manifest || GUCEF_NULL == job.context || job.importer.IsNULL() )
    {
        sourceProblem = "the conversion job is incomplete";
        return false;
    }
    const CAssetPackManifest& manifest = *job.manifest;
    const CORE::CString vfsPath = job.context->ToVfsPath( job.assetPath );
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();

    // the effective settings
    CORE::CDataNode defaults( "settings", GUCEF_DATATYPE_OBJECT );
    job.importer->GetDefaultSettings( defaults );
    layers.clear();
    CImportSettingsBuilder::Build( defaults, manifest, job.assetPath, job.importer->GetName(), settings, layers );

    // the parts of the key that are known before the import
    current = CAssetCacheEntry();
    current.m_assetPath = job.assetPath;
    current.m_sourceHash = CContentHash::HashFile( vfsPath );
    if ( current.m_sourceHash.IsNULLOrEmpty() )
    {
        sourceProblem = "the source " + vfsPath + " cannot be read";
        return false;
    }
    {
        CORE::CDataNode keySettings( "settings", GUCEF_DATATYPE_OBJECT );
        CORE::CDataNode* effective = keySettings.AddChild( settings );
        effective->SetName( "effective" );
        keySettings.SetAttribute( "processing", job.processingHash );
        current.m_settingsHash = CCanonicalJson::Hash( keySettings );
    }

    // the stored entry with the current versions of its plugins and the current hashes of its dependencies
    const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath );
    if ( job.reimport || !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( entryPath ) || !stored.Load( entryPath ) )
        return false;
    hasStored = true;
    // a run into staging folders that were put in place afterwards recorded the paths of those
    stored.m_relocated = RelocateStoredEntry( job, stored );
    CAssetCacheEntry now = current;
    CAssetCacheEntry::TPluginVersionMap::const_iterator p = stored.m_plugins.begin();
    while ( p != stored.m_plugins.end() )
    {
        UInt32 version = 0;
        if ( GetCurrentPluginVersion( (*p).first, version ) )
            now.m_plugins[ (*p).first ] = version;
        ++p;
    }
    CORE::CString::StringVector dependencyPaths;
    CAssetCacheEntry::THashMap::const_iterator d = stored.m_dependencies.begin();
    while ( d != stored.m_dependencies.end() )
    {
        dependencyPaths.push_back( (*d).first );
        ++d;
    }
    // an authored input of the asset in the intermediate (its rig edit document) that came since the last run is a changed dependency
    const CORE::CString rigEditPath = CRigEditPostProcessor::GetDocumentPath( intermediateDir, job.assetPath );
    if ( stored.m_dependencies.end() == stored.m_dependencies.find( rigEditPath ) && VFS::CVfsGlobal::Instance()->GetVfs().FileExists( rigEditPath ) )
        dependencyPaths.push_back( rigEditPath );
    // so are its rig mapping files
    CORE::CString::StringVector mappingPaths;
    ListRigMappingDocuments( stored, intermediateDir, job.assetPath, mappingPaths );
    for ( size_t i=0; i<mappingPaths.size(); ++i )
        if ( stored.m_dependencies.end() == stored.m_dependencies.find( mappingPaths[ i ] ) )
            dependencyPaths.push_back( mappingPaths[ i ] );
    // and the other authored inputs of the asset the run names
    CORE::CString::StringVector authoredPaths;
    ListAuthoredInputs( intermediateDir, job.assetPath, job.authoredInputPlacements, authoredPaths );
    for ( size_t i=0; i<authoredPaths.size(); ++i )
        if ( stored.m_dependencies.end() == stored.m_dependencies.find( authoredPaths[ i ] ) )
            dependencyPaths.push_back( authoredPaths[ i ] );
    HashFiles( dependencyPaths, now.m_dependencies );
    reason = stored.CompareWith( now, detail );
    if ( ACTIVITYREASON_UNCHANGED == reason )
    {
        for ( size_t f=0; f<stored.m_files.size(); ++f )
        {
            if ( !VFS::CVfsGlobal::Instance()->GetVfs().FileExists( stored.m_files[ f ].path ) )
            {
                reason = ACTIVITYREASON_OUTPUT_MISSING;
                detail = stored.m_files[ f ].path;
                break;
            }
        }
    }
    return ACTIVITYREASON_UNCHANGED == reason;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::ConvertAsset( CAssetConversionJob& job )
{GUCEF_TRACE;

    const UInt64 startTicks = MT::PrecisionTickCount();
    job.cached = false;
    job.converted = false;
    job.cookAllowed = false;
    job.cookPending = false;
    job.cookTargets.clear();
    if ( GUCEF_NULL == job.manifest || GUCEF_NULL == job.context || GUCEF_NULL == job.baker || job.importer.IsNULL() )
        return false;

    const CAssetPackManifest& manifest = *job.manifest;
    CAssetPackContext& context = *job.context;
    CConversionReport& report = job.report;
    report.SetPackId( manifest.m_id );
    report.SetLicenceRecordId( manifest.m_licenceRecord );
    CConversionReportEntry& entry = report.SelectAsset( job.assetPath );
    entry.importer = job.importer->GetName();
    const CORE::CString vfsPath = context.ToVfsPath( job.assetPath );
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();

    // the effective settings and the cache: an unchanged asset keeps the files of the last run
    CORE::CDataNode settings;
    CORE::CString::StringVector layers;
    CAssetCacheEntry current;
    CAssetCacheEntry stored;
    bool hasStored = false;
    TActivityReason reason = ACTIVITYREASON_NEW;
    CORE::CString detail;
    CORE::CString sourceProblem;
    const bool unchanged = EvaluateCache( job, settings, layers, current, stored, hasStored, reason, detail, sourceProblem );
    if ( !sourceProblem.IsNULLOrEmpty() )
    {
        report.AddError( PipelineSource, job.assetPath, sourceProblem );
        Finish( job, ACTIVITYACTION_FAILED, ACTIVITYREASON_NEW, "source not readable", startTicks );
        return false;
    }
    const CORE::CString overriddenRule = FindOverriddenCookerRule( manifest, settings );
    if ( !overriddenRule.IsNULLOrEmpty() )
    {
        report.AddError( PipelineSource, job.assetPath, "the rule " + overriddenRule + " is read from the rules of the manifest only: a preset or an override of the asset cannot give it" );
        Finish( job, ACTIVITYACTION_FAILED, reason, "rule " + overriddenRule + " outside the rules of the manifest", startTicks );
        return false;
    }
    if ( unchanged && !job.validateOnly )
    {
        // the intermediate stands; the targets whose cooker is not the one that cooked the asset are cooked again
        CORE::CString::StringVector staleTargets;
        CORE::CString staleDetail;
        FindStaleCookTargets( stored, job.cookerVersions, staleTargets, staleDetail );
        if ( stored.m_cookPending )
            GetAllCookTargets( job.cookerVersions, staleTargets );
        entry.cached = true;
        for ( size_t f=0; f<stored.m_files.size(); ++f )
            if ( !( stored.m_files[ f ].IsCooked() && HasCookTarget( staleTargets, stored.m_files[ f ].target ) ) )
                entry.AddFile( stored.m_files[ f ] );
        if ( stored.m_relocated )
        {
            // other readers of the entry find the files where they are
            stored.ComputeKey();
            if ( !stored.Save( CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath ) ) )
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: The cache entry of " << job.assetPath << " cannot be written" );
        }
        job.cacheEntry = stored;
        job.cached = true;
        if ( stored.m_cookPending )
        {
            // the intermediate stands, an earlier run did not get to the cooking: this run cooks it
            job.cookPending = true;
            job.cookAllowed = true;
            job.cookTargets = staleTargets;
            Finish( job, ACTIVITYACTION_CACHED, ACTIVITYREASON_COOK_PENDING, CORE::CString::Empty, startTicks );
        }
        else
        if ( !staleTargets.empty() )
        {
            job.cookPending = true;
            job.cookAllowed = true;
            job.cookTargets = staleTargets;
            Finish( job, ACTIVITYACTION_CACHED, ACTIVITYREASON_VERSION_CHANGED, staleDetail, startTicks );
        }
        else
        {
            Finish( job, ACTIVITYACTION_CACHED, ACTIVITYREASON_UNCHANGED, CORE::CString::Empty, startTicks );
        }
        return true;
    }

    // the import
    CAssetScene scene;
    scene.m_name = CVfsPaths::StemOf( job.assetPath );
    scene.m_settings = settings;
    scene.m_provenance.packId = manifest.m_id;
    scene.m_provenance.assetPath = job.assetPath;
    scene.m_provenance.sourceId = job.assetPath;
    scene.m_provenance.sourceFormat = CVfsPaths::ExtensionOf( job.assetPath );
    scene.m_provenance.importerName = job.importer->GetName();
    scene.m_provenance.importerVersion = job.importer->GetVersion();
    scene.m_provenance.converterVersion = CAssetConverterGlobal::GetConverterVersion();
    // an authored mesh takes the place of what the importer makes of the source
    CORE::CString replacementMesh;
    CORE::CString replacementProblem;
    bool imported = false;
    if ( CAuthoredReplacements::FindMesh( intermediateDir, job.assetPath, replacementMesh, replacementProblem ) )
        imported = ImportReplacementMesh( replacementMesh, manifest, scene, report );
    else
    if ( replacementProblem.IsNULLOrEmpty() )
        imported = job.importer->Import( vfsPath, context, scene, report );
    else
        report.AddError( PipelineSource, job.assetPath, replacementProblem );
    if ( report.IsCancellationRequested() )
        return FinishCancelled( job, entry, startTicks );
    if ( !imported )
    {
        if ( entry.skipped && !entry.HasErrors() )
        {
            // the importer found nothing it converts in the asset and said why (CConversionReport::SetCurrentAssetSkipped())
            Finish( job, ACTIVITYACTION_SKIPPED, reason, "nothing the importer converts", startTicks );
            return false;
        }
        if ( !entry.HasErrors() )
            report.AddError( job.importer->GetName(), job.assetPath, "the import failed" );
        Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
        return false;
    }
    if ( scene.m_provenance.sourceFormat.IsNULLOrEmpty() )
        scene.m_provenance.sourceFormat = CVfsPaths::ExtensionOf( job.assetPath );
    current.m_plugins[ "importer:" + job.importer->GetName() ] = job.importer->GetVersion();
    CORE::CString::StringVector missingTools;
    job.importer->GetMissingTools( missingTools );
    for ( size_t i=0; i<missingTools.size(); ++i )
        current.m_plugins[ CIAssetImporter::GetMissingToolKey( job.importer->GetName(), missingTools[ i ] ) ] = 1;
    current.m_plugins[ ConverterPluginKey ] = CAssetConverterGlobal::GetConverterVersion();

    // the normalisation
    if ( !CAssetNormaliser::Normalise( scene, report ) )
    {
        Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
        return false;
    }

    // the authored material parameters and textures, which the post-processors and validators then see
    CAuthoredReplacements::Apply( scene, intermediateDir, job.assetPath, report );

    // the post-processors: the stack of the manifest for the source format, else the default of the importer
    CPluginStackEntry::TEntryVector stack;
    if ( !manifest.GetPostProcessorStack( scene.m_provenance.sourceFormat, stack ) )
    {
        CORE::CString::StringVector names;
        job.importer->GetDefaultPostProcessors( names );
        for ( size_t i=0; i<names.size(); ++i )
            stack.push_back( CPluginStackEntry( names[ i ] ) );
    }
    // the rig edits run first, on the normalised scene their coordinates are in; they are only active for an asset with a document. A model
    // is made of parts of the asset and the meshes are reduced after them, as they have the vertices by number, and before tangents are made; then the reduced
    // meshes get the surface of what they were, for an asset whose settings ask for it. Then trees get their levels of detail
    PutFirst( CFoliageLevelsPostProcessor::TypeName, stack );
    PutFirst( CTransferSurfacePostProcessor::TypeName, stack );
    PutFirst( CSimplifyMeshesPostProcessor::TypeName, stack );
    PutFirst( CArrangeModelPostProcessor::TypeName, stack );
    PutFirst( CRigEditPostProcessor::TypeName, stack );
    for ( size_t i=0; i<stack.size(); ++i )
    {
        TAssetPostProcessorPtr processor;
        if ( !Plugins().TryGetPostProcessor( stack[ i ].name, processor ) )
        {
            report.AddError( PipelineSource, stack[ i ].name, "the post-processor is not registered" );
            continue;
        }
        if ( !processor->AppliesTo( scene.m_provenance.sourceFormat ) )
            continue;
        CORE::CDataNode pluginSettings;
        CImportSettingsBuilder::GetPluginSettings( scene.m_settings, stack[ i ].settings, processor->GetName(), pluginSettings );
        pluginSettings.SetAttribute( CIAssetPostProcessor::SettingIntermediateDir, intermediateDir );
        pluginSettings.SetAttribute( CIAssetPostProcessor::SettingAssetPath, job.assetPath );
        pluginSettings.SetAttribute( CIAssetPostProcessor::SettingSourceHash, current.m_sourceHash );
        if ( !processor->IsActiveFor( scene, pluginSettings ) )
            continue;
        if ( !processor->Process( scene, pluginSettings, report ) )
            report.AddError( processor->GetName(), job.assetPath, "the post-processor failed" );
        current.m_plugins[ "postProcessor:" + processor->GetName() ] = processor->GetVersion();
    }
    if ( entry.HasErrors() )
    {
        Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
        return false;
    }

    // the textures
    for ( size_t t=0; t<scene.m_textures.size(); ++t )
    {
        if ( report.IsCancellationRequested() )
            return FinishCancelled( job, entry, startTicks );
        job.baker->Bake( scene.m_textures[ t ], report );
    }
    if ( report.IsCancellationRequested() )
        return FinishCancelled( job, entry, startTicks );

    // the validators; their errors keep the asset from being cooked unless forced
    const UInt32 errorsBefore = entry.GetItemCount( REPORTITEM_ERROR );
    CPluginStackEntry::TEntryVector validators;
    manifest.GetValidators( validators );
    for ( size_t i=0; i<validators.size(); ++i )
    {
        TAssetValidatorPtr validator;
        if ( !Plugins().TryGetValidator( validators[ i ].name, validator ) )
        {
            report.AddWarning( PipelineSource, validators[ i ].name, "the validator is not registered" );
            continue;
        }
        CORE::CDataNode pluginSettings;
        CImportSettingsBuilder::GetPluginSettings( scene.m_settings, validators[ i ].settings, validator->GetName(), pluginSettings );
        if ( job.maxBones > 0 && pluginSettings.GetAttributeValueOrChildValueByName( "maxBones" ).IsNULLOrEmpty() )
            pluginSettings.SetAttribute( "maxBones", job.maxBones );
        if ( !validator->Validate( scene, pluginSettings, report ) )
            report.AddWarning( validator->GetName(), job.assetPath, "the validator could not run" );
        current.m_plugins[ "validator:" + validator->GetName() ] = validator->GetVersion();
    }
    const bool validationErrors = entry.GetItemCount( REPORTITEM_ERROR ) > errorsBefore;

    // validate-only: nothing is exported, nothing is written
    if ( job.validateOnly )
    {
        Finish( job, validationErrors ? ACTIVITYACTION_FAILED : ACTIVITYACTION_IMPORTED, reason, detail, startTicks );
        return !validationErrors;
    }

    // the export and the sidecar
    if ( job.exporter.IsNULL() )
    {
        report.AddError( PipelineSource, job.assetPath, "there is no exporter for the intermediate" );
        Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
        return false;
    }
    if ( report.IsCancellationRequested() )
        return FinishCancelled( job, entry, startTicks );
    // the material graphs: written first, so the extensions of the materials in the intermediate name the files
    if ( CMaterialGraphExporter::AppliesTo( scene ) )
    {
        CMaterialGraphExporter::Export( scene, intermediateDir, job.assetPath, report );
        current.m_plugins[ "materialGraphs" ] = CMaterialGraphExporter::Version;
        if ( entry.HasErrors() && !validationErrors )
        {
            Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
            return false;
        }
    }
    const CORE::CString exportDir = CVfsPaths::Join( intermediateDir, CVfsPaths::FolderOf( job.assetPath ) );
    if ( !job.exporter->Export( scene, exportDir, report ) )
    {
        report.AddError( job.exporter->GetName(), job.assetPath, "the export failed" );
        Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
        return false;
    }
    current.m_plugins[ "exporter:" + job.exporter->GetName() ] = job.exporter->GetVersion();

    // the skeletons, rig mapping proposals and clips of a skinned asset; their facts go into the sidecar
    if ( CAssetAnimationExporter::AppliesTo( scene ) )
    {
        CAssetAnimationExporter::Export( scene, intermediateDir, job.assetPath, manifest.m_licenceRecord, report );
        current.m_plugins[ CAssetAnimationExporter::SettingsName ] = CAssetAnimationExporter::Version;
        if ( entry.HasErrors() && !validationErrors )
        {
            Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
            return false;
        }
    }

    // the animation graphs (blend spaces, state machines, controllers): the clip tokens become the paths of the clips
    if ( CAssetAnimationGraphExporter::AppliesTo( scene ) )
    {
        CAssetAnimationGraphExporter::Export( scene, intermediateDir, job.assetPath, report );
        current.m_plugins[ "animationGraphs" ] = CAssetAnimationGraphExporter::Version;
        if ( entry.HasErrors() && !validationErrors )
        {
            Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
            return false;
        }
    }

    // the rig documents (IK rigs, retargeters, rig programs): written next to the asset, the references of a retargeter
    // become the paths of the IK rig files
    if ( CAssetRigDocumentExporter::AppliesTo( scene ) )
    {
        CAssetRigDocumentExporter::Export( scene, intermediateDir, job.assetPath, report );
        current.m_plugins[ "rigDocuments" ] = CAssetRigDocumentExporter::Version;
        if ( entry.HasErrors() && !validationErrors )
        {
            Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
            return false;
        }
    }

    // the sockets that hang on no joint (those of a static mesh): a socket set on the origin of the model
    if ( CAssetSocketExporter::AppliesTo( scene ) )
    {
        CAssetSocketExporter::Export( scene, intermediateDir, job.assetPath, report );
        current.m_plugins[ "originSockets" ] = CAssetSocketExporter::Version;
        if ( entry.HasErrors() && !validationErrors )
        {
            Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
            return false;
        }
    }

    const CORE::CString sidecarPath = CConversionSidecar::GetPath( intermediateDir, job.assetPath );
    CORE::CDataNode sidecar;
    CConversionSidecar::Build( scene, entry, layers, manifest.m_licenceRecord, context, intermediateDir, sidecar );
    if ( !CCanonicalJson::Store( sidecarPath, sidecar ) )
    {
        report.AddError( PipelineSource, sidecarPath, "the sidecar cannot be written" );
        Finish( job, ACTIVITYACTION_FAILED, reason, detail, startTicks );
        return false;
    }
    report.AddOutputFile( sidecarPath, CORE::CString::StringVector() );

    // the cache entry as this run makes it; the pipeline adds the cooked files and stores it
    CORE::CString::StringVector authoredPaths;
    ListAuthoredInputs( intermediateDir, job.assetPath, job.authoredInputPlacements, authoredPaths );
    for ( size_t i=0; i<authoredPaths.size(); ++i )
        scene.AddDependency( authoredPaths[ i ] );
    HashFiles( scene.m_dependencies, current.m_dependencies );
    current.m_files = entry.files;
    current.ComputeKey();
    job.cacheEntry = current;
    job.converted = true;
    if ( validationErrors )
        entry.cookBlocked = !job.force;
    job.cookAllowed = !validationErrors || job.force;
    GetAllCookTargets( job.cookerVersions, job.cookTargets );
    Finish( job, validationErrors ? ACTIVITYACTION_FAILED : ACTIVITYACTION_IMPORTED, reason, detail, startTicks );
    return !validationErrors;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::StoreCacheEntry( CAssetConversionJob& job, bool cookPending )
{GUCEF_TRACE;

    if ( GUCEF_NULL == job.manifest || !job.converted || job.report.IsCancelled() )
        return false;
    const CConversionReportEntry* entry = job.report.FindEntry( job.assetPath );
    if ( GUCEF_NULL == entry || entry->HasErrors() )
        return false;
    const CORE::CString intermediateDir = job.manifest->GetIntermediatePath();
    SaveCacheEntry( job, entry, cookPending, intermediateDir );
    return VFS::CVfsGlobal::Instance()->GetVfs().FileExists( CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath ) );
}

/*-------------------------------------------------------------------------*/

CORE::CFutureResult
CAssetPipeline::ConvertAssetAsync( const CAssetConversionJob& job, const CORE::CString& threadPoolName )
{GUCEF_TRACE;

    CORE::CTaskManager& taskManager = CORE::CCoreGlobal::Instance()->GetTaskManager();
    CORE::ThreadPoolPtr pool = taskManager.GetOrCreateThreadPool( threadPoolName.IsNULLOrEmpty() ? CORE::CTaskManager::DefaultThreadPoolName : threadPoolName );
    if ( pool.IsNULL() )
        return CORE::CFutureResult( CORE::TASKSTATUS_QUEUEING_FAILED );
    CAssetConversionJob copy( job );
    return pool->QueueTask( CAssetConversionTaskConsumer::TaskType, &copy );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::TryGetResult( const CORE::CFutureResult& future, CAssetConversionJob*& job )
{GUCEF_TRACE;

    job = GUCEF_NULL;
    if ( future.HasNoFuture() || !future.IsReady() )
        return false;
    CORE::CTaskPtr task = future.GetResult();
    if ( task.IsNULL() )
        return false;
    job = CORE::CICloneable::CloneableAs< CAssetConversionJob >( task->GetTaskData() );
    return GUCEF_NULL != job;
}

/*-------------------------------------------------------------------------*/

void
CAssetPipeline::Refuse( const CORE::CString& reason, const CAssetPipelineOptions& options, CAssetPackContext& context,
                        const GUCEF::vector< TAssetImporterPtr >& importers, CConversionReport& report )
{GUCEF_TRACE;

    report.SetRefused( reason );
    GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPipeline: Pack " << context.GetManifest().m_id << " is refused: " << reason );
    const CORE::CString::StringVector& files = context.GetFiles();
    for ( size_t f=0; f<files.size(); ++f )
    {
        if ( !context.GetManifest().IsAssetSelected( files[ f ] ) || !options.IsInAssetFilter( files[ f ] ) )
            continue;
        for ( size_t i=0; i<importers.size(); ++i )
        {
            if ( !importers[ i ]->CanImport( context.ToVfsPath( files[ f ] ), context ) )
                continue;
            CConversionReportEntry& entry = report.SelectAsset( files[ f ] );
            entry.refused = true;
            entry.importer = importers[ i ]->GetName();
            CImportActivityEntry activity;
            activity.assetPath = files[ f ];
            activity.action = ACTIVITYACTION_REFUSED;
            activity.reason = ACTIVITYREASON_LICENCE;
            activity.detail = reason;
            m_lastRun.entries.push_back( activity );
            break;
        }
    }
}

/*-------------------------------------------------------------------------*/

namespace {

/** The inputs of the pack index of a pack the pipeline holds open: one listing (the files the context already knows), the profile the recognisers give and the options */
void
MakeIndexInputs( const CAssetPackManifest& manifest, const CAssetPackContext& context, const CLicenceRecord* record, const CORE::CString::StringVector& authoredInputPlacements,
                 CAssetPackListing& listing, CAssetPackProfile& profile, CPackIndexBuildOptions& buildOptions )
{GUCEF_TRACE;

    listing.SetVfsRoot( context.GetSourceRoot() );
    listing.SetPackName( manifest.m_id );
    const CORE::CString::StringVector& files = context.GetFiles();
    for ( size_t i=0; i<files.size(); ++i )
        listing.AddFile( files[ i ] );

    CAssetPluginRegistry& registry = Plugins();
    registry.RecognisePack( listing, profile );
    buildOptions.packName = manifest.m_id;
    buildOptions.packTitle = manifest.m_title;
    buildOptions.tool = "AssetConverterLib";
    buildOptions.toolVersion = CORE::UInt32ToString( CAssetConverterGlobal::GetConverterVersion() );
    buildOptions.outputRoot = "intermediate";
    buildOptions.authoredInputsHash = CRigEditPostProcessor::HashDocuments( manifest.GetIntermediatePath(), GetPlacementsOfRun( authoredInputPlacements ) );
    GUCEF::vector< TAssetImporterPtr > importers;
    registry.GetImporters( importers );
    for ( size_t i=0; i<importers.size(); ++i )
        buildOptions.plugins[ "recogniser:" + importers[ i ]->GetName() ] = importers[ i ]->GetVersion();
    buildOptions.licence.recordId = manifest.m_licenceRecord;
    if ( GUCEF_NULL != record )
        for ( CORE::CString::StringSet::const_iterator r = record->m_restrictions.begin(); r != record->m_restrictions.end(); ++r )
            buildOptions.licence.restrictions.push_back( *r );
}

}

/*-------------------------------------------------------------------------*/

const CPackIndexRunResult&
CAssetPipeline::GetLastIndexResult( void ) const
{GUCEF_TRACE;

    return m_lastIndexResult;
}

/*-------------------------------------------------------------------------*/

void
CAssetPipeline::UpdateIndex( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, const CAssetPackContext& context, const CConversionReport* report, bool licenceRefused )
{GUCEF_TRACE;

    if ( options.noIndex )
        return;
    CLicenceRecord record;
    bool recordRead = false;
    CheckLicence( manifest, record, recordRead );

    CAssetPackListing listing;
    CAssetPackProfile profile;
    CPackIndexBuildOptions buildOptions;
    MakeIndexInputs( manifest, context, recordRead ? &record : GUCEF_NULL, options.authoredInputPlacements, listing, profile, buildOptions );

    CPackIndexUpdateOptions updateOptions;
    updateOptions.level = ( options.analyse || options.reanalyse || options.retryFailed ) ? CPackIndexUpdateOptions::LEVEL_ANALYSIS : CPackIndexUpdateOptions::LEVEL_STRUCTURE;
    updateOptions.redo.reindex = options.reindex;
    updateOptions.redo.reanalyse = options.reanalyse;
    updateOptions.redo.rethumbnail = options.rethumbnail;
    updateOptions.redo.reimport = options.reimport;
    updateOptions.redo.retryFailed = options.retryFailed;
    updateOptions.intermediateDir = manifest.GetIntermediatePath();
    updateOptions.report = report;
    updateOptions.licenceRefused = licenceRefused;
    updateOptions.packVfsRoot = context.GetSourceRoot();

    const CORE::CString indexFolder = options.indexFolder.IsNULLOrEmpty() ? manifest.GetIntermediatePath() : options.indexFolder;
    CPackIndexUpdater updater( Plugins().GetKinds() );
    CPackIndexDocument document;
    updater.EnsureIndex( listing, profile, buildOptions, updateOptions, indexFolder, document, m_lastIndexResult );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << ": " << m_lastIndexResult.ToSummaryText() );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::PlanPack( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, CAssetPackPlan& plan )
{GUCEF_TRACE;

    plan.Clear();
    plan.packId = manifest.m_id;
    plan.mode = options.mode;
    plan.licenceRecordId = manifest.m_licenceRecord;
    plan.assetFilter = options.assetGlobs;
    plan.intermediateDir = manifest.GetIntermediatePath();
    CIntermediateLock::GetCurrentHolder( plan.intermediateDir, plan.lockHolder );

    SRunSetup setup;
    ResolveImporters( manifest, setup );
    plan.cookTargets = options.cookTargets.empty() ? manifest.m_cookTargets : options.cookTargets;

    CAssetPackContext context;
    if ( !context.Open( manifest ) )
    {
        plan.problems.push_back( "the source of the pack " + manifest.GetSourcePath() + " cannot be opened" );
        return false;
    }

    // the licence decision; a refused pack lists its assets as refused, as a run does
    CLicenceRecord record;
    bool recordRead = false;
    plan.licenceReason = CheckLicence( manifest, record, recordRead );
    CORE::CString::StringMap requestProblems;
    PrepareSources( options, context, setup.importers, requestProblems );
    if ( recordRead )
        plan.restrictions = record.m_restrictions;
    plan.conversionAllowed = plan.licenceReason.IsNULLOrEmpty() || options.bypassLicence;
    if ( !options.noIndex )
    {
        CAssetPackListing indexListing;
        CAssetPackProfile indexProfile;
        CPackIndexBuildOptions indexBuildOptions;
        MakeIndexInputs( manifest, context, recordRead ? &record : GUCEF_NULL, options.authoredInputPlacements, indexListing, indexProfile, indexBuildOptions );
        CPackIndexUpdateOptions indexUpdateOptions;
        indexUpdateOptions.redo.reindex = options.reindex;
        indexUpdateOptions.redo.reanalyse = options.reanalyse;
        indexUpdateOptions.redo.retryFailed = options.retryFailed;
        CPackIndexUpdater indexUpdater( Plugins().GetKinds() );
        const CORE::CString indexFolder = options.indexFolder.IsNULLOrEmpty() ? plan.intermediateDir : options.indexFolder;
        plan.indexNote = indexUpdater.PlanIndex( indexListing, indexProfile, indexBuildOptions, indexUpdateOptions, indexFolder ).ToString();
    }
    if ( !plan.conversionAllowed )
    {
        const CORE::CString::StringVector& files = context.GetFiles();
        for ( size_t f=0; f<files.size(); ++f )
        {
            if ( !manifest.IsAssetSelected( files[ f ] ) )
                continue;
            for ( size_t i=0; i<setup.importers.size(); ++i )
            {
                if ( !setup.importers[ i ]->CanImport( context.ToVfsPath( files[ f ] ), context ) )
                    continue;
                if ( !options.IsInAssetFilter( files[ f ] ) )
                {
                    ++plan.filteredOut;
                    break;
                }
                CAssetPlanEntry entry;
                entry.assetPath = files[ f ];
                entry.importer = setup.importers[ i ]->GetName();
                entry.action = PLANACTION_REFUSED;
                entry.reason = ACTIVITYREASON_LICENCE;
                entry.detail = plan.licenceReason;
                plan.entries.push_back( entry );
                break;
            }
        }
        return true;
    }

    if ( !ResolvePlugins( manifest, options, setup ) )
    {
        plan.problems.push_back( setup.problemSubject + ": " + setup.problem );
        return true;
    }
    plan.cookTargets = setup.targets;
    plan.problems.insert( plan.problems.end(), setup.notes.begin(), setup.notes.end() );

    for ( size_t i=0; i<setup.importers.size(); ++i )
        setup.importers[ i ]->IndexPack( context );
    TSelectedAssetVector selected;
    CORE::CString::StringVector filteredOut;
    SelectAssets( manifest, options, context, setup.importers, selected, filteredOut );
    plan.filteredOut = (UInt32) filteredOut.size();
    CConversionReport::TUnmatchedVector unmatched;
    FindUnmatchedRequests( manifest, options, context, selected, requestProblems, unmatched );
    for ( size_t u=0; u<unmatched.size(); ++u )
        plan.problems.push_back( "\"" + unmatched[ u ].request + "\" was asked for: " + unmatched[ u ].reason );

    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    for ( size_t s=0; s<selected.size(); ++s )
    {
        CAssetPlanEntry entry;
        entry.assetPath = selected[ s ].assetPath;
        entry.importer = selected[ s ].importer->GetName();
        if ( !selected[ s ].clashWith.IsNULLOrEmpty() )
        {
            entry.action = PLANACTION_FAILED;
            entry.reason = ACTIVITYREASON_NEW;
            entry.detail = "its intermediate would have the name of that of " + selected[ s ].clashWith;
            plan.entries.push_back( entry );
            continue;
        }

        CAssetConversionJob job;
        job.manifest = &manifest;
        job.context = &context;
        job.importer = selected[ s ].importer;
        job.exporter = setup.exporter;
        job.cookerVersions = setup.cookerVersions;
        job.processingHash = setup.processingHash;
        job.maxBones = setup.maxBones;
        job.force = options.force;
        job.reimport = options.reimport && PIPELINEMODE_COOK_ONLY != options.mode;
        job.validateOnly = PIPELINEMODE_VALIDATE_ONLY == options.mode;
        job.assetPath = selected[ s ].assetPath;
        job.outputDir = options.outputDir;
        job.authoredInputPlacements = GetPlacementsOfRun( options.authoredInputPlacements );

        CAssetCacheEntry current;
        CAssetCacheEntry stored;
        bool hasStored = false;
        CORE::CString sourceProblem;
        const bool unchanged = EvaluateCache( job, entry.settings, entry.layers, current, stored, hasStored, entry.reason, entry.detail, sourceProblem );
        if ( !sourceProblem.IsNULLOrEmpty() )
        {
            entry.action = PLANACTION_FAILED;
            entry.reason = ACTIVITYREASON_NEW;
            entry.detail = sourceProblem;
        }
        else
        if ( PIPELINEMODE_COOK_ONLY == options.mode )
        {
            CAssetCacheEntry intermediate;
            const CORE::CString entryPath = CAssetCacheEntry::GetEntryPath( intermediateDir, job.assetPath );
            if ( hasStored || ( VFS::CVfsGlobal::Instance()->GetVfs().FileExists( entryPath ) && intermediate.Load( entryPath ) ) )
            {
                entry.action = PLANACTION_COOK;
            }
            else
            {
                entry.action = PLANACTION_NO_INTERMEDIATE;
                entry.detail = "there is no cache entry of the asset in the intermediate";
            }
        }
        else
        if ( PIPELINEMODE_VALIDATE_ONLY == options.mode )
        {
            entry.action = PLANACTION_VALIDATE;
        }
        else
        if ( unchanged )
        {
            CORE::CString::StringVector staleTargets;
            CORE::CString staleDetail;
            FindStaleCookTargets( stored, job.cookerVersions, staleTargets, staleDetail );
            if ( stored.m_cookPending )
            {
                entry.action = PLANACTION_COOK;
                entry.reason = ACTIVITYREASON_COOK_PENDING;
            }
            else
            if ( !staleTargets.empty() )
            {
                entry.action = PLANACTION_COOK;
                entry.reason = ACTIVITYREASON_VERSION_CHANGED;
                entry.detail = staleDetail;
            }
            else
            {
                entry.action = PLANACTION_CACHED;
            }
        }
        else
        {
            entry.action = PLANACTION_IMPORT;
        }
        plan.entries.push_back( entry );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::RunPack( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, CConversionReport& report )
{GUCEF_TRACE;

    report.Clear();
    report.SetPackId( manifest.m_id );
    report.SetLicenceRecordId( manifest.m_licenceRecord );
    report.SetMode( options.mode );
    report.SetAssetFilter( options.assetGlobs );
    m_lastRun = CImportActivityLog::SRun();
    m_lastRun.time = CImportActivityLog::GetUtcTimeText();
    m_lastRun.packId = manifest.m_id;

    // a run that writes holds the lock of the intermediate: two runs never write the same intermediate at once
    if ( PIPELINEMODE_VALIDATE_ONLY == options.mode )
        return RunPackImpl( manifest, options, report );
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    CIntermediateLock lock( intermediateDir );
    if ( !lock.IsHeld() )
    {
        report.SetLocked( lock.GetHolder() );
        report.AddError( PipelineSource, intermediateDir, "the intermediate is in use by " + lock.GetHolder() );
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPipeline: Pack " << manifest.m_id << " is not run: its intermediate " << intermediateDir << " is in use by " << lock.GetHolder() );
        return false;
    }
    return RunPackImpl( manifest, options, report );
}

/*-------------------------------------------------------------------------*/

bool
CAssetPipeline::RunPackImpl( const CAssetPackManifest& manifest, const CAssetPipelineOptions& options, CConversionReport& report )
{GUCEF_TRACE;

    const bool validateOnly = PIPELINEMODE_VALIDATE_ONLY == options.mode;
    const bool cookOnly = PIPELINEMODE_COOK_ONLY == options.mode;
    const bool writesActivity = options.writeActivityLog && PIPELINEMODE_FULL == options.mode;
    const CORE::CString intermediateDir = manifest.GetIntermediatePath();
    const CORE::CString reportPath = options.reportPath.IsNULLOrEmpty() ? CVfsPaths::Join( intermediateDir, "report.json" ) : options.reportPath;
    const bool writesReport = !validateOnly || !options.reportPath.IsNULLOrEmpty();
    CIAssetPipelineObserver* observer = options.observer;

    SRunSetup setup;
    ResolveImporters( manifest, setup );

    // the source
    CAssetPackContext context;
    if ( !context.Open( manifest ) )
    {
        report.AddError( PipelineSource, manifest.GetSourcePath(), "the source of the pack cannot be opened" );
        if ( writesReport )
            report.SaveJson( reportPath );
        return false;
    }

    // the files asked for, and the files inside the archive files of the pack where the run is about the whole of it
    CORE::CString::StringMap requestProblems;
    PrepareSources( options, context, setup.importers, requestProblems );
    ReportArchiveProblems( options, context, report );

    // the pack index alone: no licence check (the index is metadata), no conversion, no cooking
    if ( options.indexOnly )
    {
        UpdateIndex( manifest, options, context, GUCEF_NULL, false );
        const bool indexed = m_lastIndexResult.reused || m_lastIndexResult.written || m_lastIndexResult.locked;
        if ( !indexed )
            report.AddError( PipelineSource, manifest.m_id, "the pack index could not be built: " + m_lastIndexResult.message );
        return indexed && !report.HasFailures();
    }

    // the licence record decides whether anything is converted
    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_LICENCE );
    CLicenceRecord record;
    bool recordRead = false;
    const CORE::CString refusal = CheckLicence( manifest, record, recordRead );
    if ( !refusal.IsNULLOrEmpty() && options.bypassLicence )
    {
        report.AddWarning( PipelineSource, manifest.m_id, "licence restriction bypassed by setting: " + refusal );
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPipeline: Pack " << manifest.m_id << ": licence restriction bypassed by setting: " << refusal );
    }
    else
    if ( !refusal.IsNULLOrEmpty() )
    {
        Refuse( refusal, options, context, setup.importers, report );
        UpdateIndex( manifest, options, context, &report, true );
        if ( writesActivity )
            CImportActivityLog::AppendRun( CImportActivityLog::GetLogPath( intermediateDir ), m_lastRun );
        if ( writesReport )
        {
            report.SaveJson( reportPath );
            report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
        }
        return false;
    }

    // the plugins of the run
    if ( !ResolvePlugins( manifest, options, setup ) )
    {
        report.AddError( PipelineSource, setup.problemSubject, setup.problem );
        if ( writesReport )
            report.SaveJson( reportPath );
        return false;
    }
    for ( size_t n=0; n<setup.notes.size(); ++n )
        report.AddWarning( PipelineSource, manifest.m_id, setup.notes[ n ] );

    // the index of the pack, then the assets: the files an importer can import that the run is for
    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_INDEX );
    for ( size_t i=0; i<setup.importers.size(); ++i )
    {
        if ( !setup.importers[ i ]->IndexPack( context ) )
            report.AddWarning( setup.importers[ i ]->GetName(), manifest.m_id, "the index of the pack could not be built completely" );
    }
    CTextureBaker baker( CVfsPaths::Join( intermediateDir, "textures" ) );
    baker.SetWritesFiles( !validateOnly );
    TSelectedAssetVector selected;
    CORE::CString::StringVector filteredOut;
    SelectAssets( manifest, options, context, setup.importers, selected, filteredOut );
    CConversionReport::TUnmatchedVector unmatched;
    FindUnmatchedRequests( manifest, options, context, selected, requestProblems, unmatched );
    if ( !ReportUnmatchedRequests( options, unmatched, selected.empty(), report ) )
    {
        // nothing of what was asked for is here: nothing is converted or cooked
        if ( writesReport )
        {
            report.SaveJson( reportPath );
            report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
        }
        return false;
    }
    GUCEF::vector< CAssetConversionJob > jobs;
    for ( size_t s=0; s<selected.size(); ++s )
    {
        if ( !selected[ s ].clashWith.IsNULLOrEmpty() )
        {
            CConversionReportEntry& entry = report.SelectAsset( selected[ s ].assetPath );
            entry.importer = selected[ s ].importer->GetName();
            report.AddError( PipelineSource, selected[ s ].assetPath, "its intermediate would have the name of that of " + selected[ s ].clashWith );
            continue;
        }
        CAssetConversionJob job;
        job.manifest = &manifest;
        job.context = &context;
        job.baker = &baker;
        job.importer = selected[ s ].importer;
        job.exporter = setup.exporter;
        job.cookerVersions = setup.cookerVersions;
        job.processingHash = setup.processingHash;
        job.maxBones = setup.maxBones;
        job.force = options.force;
        job.reimport = options.reimport;
        job.validateOnly = validateOnly;
        job.assetPath = selected[ s ].assetPath;
        job.outputDir = options.outputDir;
        job.authoredInputPlacements = GetPlacementsOfRun( options.authoredInputPlacements );
        jobs.push_back( job );
    }
    const CORE::CString::StringVector& files = context.GetFiles();
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << ": " << (UInt32) jobs.size() << " assets of " << (UInt32) files.size() << " files"
               << ( filteredOut.empty() ? CORE::CString::Empty : ", " + CORE::ToString( (UInt32) filteredOut.size() ) + " left out by the asset filter" )
               << ( PIPELINEMODE_FULL == options.mode ? CORE::CString::Empty : CORE::CString( ", mode " ) + ToString( options.mode ) ) );
    const UInt32 totalAssets = (UInt32) jobs.size();
    if ( GUCEF_NULL != observer )
        observer->OnPackIndexed( totalAssets );

    if ( cookOnly )
        {
            const bool cooked = CookOnlyRun( manifest, options, context, setup, jobs, filteredOut, report, reportPath );
            UpdateIndex( manifest, options, context, &report, false );
            return cooked;
        }

    // the assets as tasks; this thread waits for them, and works on them itself when the pool has no threads
    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_CONVERT );
    const CORE::CString poolName = options.threadPoolName.IsNULLOrEmpty() ? CORE::CTaskManager::DefaultThreadPoolName : options.threadPoolName;
    CORE::ThreadPoolPtr pool = CORE::CCoreGlobal::Instance()->GetTaskManager().GetOrCreateThreadPool( poolName );
    if ( !pool.IsNULL() )
    {
        if ( options.threads > 0 )
        {
            pool->SetDesiredMaxTotalNrOfThreads( (Int32) options.threads );
            pool->SetDesiredMinNrOfWorkerThreads( options.threads );
        }
        else
        {
            pool->SetNrOfWorkerThreadsToLogicalCPUs( 1 );
        }
    }
    // asked to stop before anything is queued: nothing is started. With one thread the assets are queued one by one, as a
    // worker takes the next queued task as soon as it is done with one: only a task that is not queued yet is certain not
    // to start before the observer, which is asked on this thread, is told about the asset before it
    bool cancelled = GUCEF_NULL != observer && observer->IsCancelRequested();
    const bool oneAtATime = 1 == options.threads;
    GUCEF::vector< CORE::CFutureResult > futures;
    futures.reserve( jobs.size() );
    // from here on every way out of the run, an exception included, first stops and awaits the tasks of the assets:
    // they use the manifest, the context and the baker
    CAssetTaskScope taskScope( futures, pool );
    for ( size_t j=0; j<jobs.size(); ++j )
        futures.push_back( cancelled || oneAtATime ? CORE::CFutureResult( CORE::TASKSTATUS_UNDEFINED ) : ConvertAssetAsync( jobs[ j ], poolName ) );
    UInt32 finishedAssets = 0;
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        if ( !cancelled && GUCEF_NULL != observer && observer->IsCancelRequested() )
        {
            cancelled = true;
            RequestCancellationOfRest( futures, j );
        }
        if ( oneAtATime && !cancelled )
            futures[ j ] = ConvertAssetAsync( jobs[ j ], poolName );
        if ( futures[ j ].HasNoFuture() )
        {
            // the task could not be queued: the asset is converted here, unless the run was asked to stop
            if ( !cancelled )
                ConvertAsset( jobs[ j ] );
        }
        else
        {
            while ( !futures[ j ].IsReady() )
            {
                if ( !pool.IsNULL() && 0 == pool->GetActiveNrOfWorkerThreads() && pool->CarryOutQueuedTasksIfAny( 1 ) > 0 )
                    continue;
                MT::PrecisionDelay( 2 );
                if ( !cancelled && GUCEF_NULL != observer && observer->IsCancelRequested() )
                {
                    cancelled = true;
                    RequestCancellationOfRest( futures, j + 1 );
                }
            }
            if ( CAssetConversionTaskConsumer::EndedInLockTimeout( futures[ j ] ) )
            {
                // a busy lock on the thread of the task: a delay for the caller (who may run the pack again), once
                // nothing of this run is at work any more
                GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "AssetPipeline: Pack " << manifest.m_id << ": the task of " << jobs[ j ].assetPath
                                   << " met a busy lock; the run ends in a timeout once its other tasks are done" );
                taskScope.CancelAndAwait();
                throw timeout_exception();
            }
            CAssetConversionJob* result = GUCEF_NULL;
            if ( TryGetResult( futures[ j ], result ) )
            {
                jobs[ j ] = *result;
            }
            else
            if ( !cancelled )
            {
                jobs[ j ].report.SelectAsset( jobs[ j ].assetPath );
                jobs[ j ].report.AddError( PipelineSource, jobs[ j ].assetPath, "the task of the asset did not finish" );
            }
        }

        CAssetConversionJob& job = jobs[ j ];
        const bool ran = job.converted || job.cached || !job.report.GetEntries().empty();
        if ( !ran )
        {
            // not started before the run was asked to stop: skipped, the next run converts it
            CConversionReportEntry& entry = job.report.SelectAsset( job.assetPath );
            entry.importer = job.importer->GetName();
            entry.skipped = true;
            job.report.AddSkipped( PipelineSource, job.assetPath, "the run was cancelled before the asset was converted" );
            job.activity.assetPath = job.assetPath;
            job.activity.action = ACTIVITYACTION_SKIPPED;
            job.activity.reason = ACTIVITYREASON_CANCELLED;
            job.activity.detail.Clear();
            job.activity.durationInMs = 0;
            continue;
        }

        // the cache entry as soon as the asset is exported: a run that stops later resumes after it
        if ( !validateOnly && job.converted )
            SaveCacheEntry( job, job.report.FindEntry( job.assetPath ), job.cookAllowed && !setup.cookers.empty(), intermediateDir );

        ++finishedAssets;
        if ( GUCEF_NULL != observer )
        {
            observer->OnAssetFinished( finishedAssets, totalAssets, job.assetPath );
            const CConversionReportEntry* entry = job.report.FindEntry( job.assetPath );
            if ( GUCEF_NULL != entry )
                observer->OnAssetReport( *entry, finishedAssets, totalAssets );
        }
    }
    futures.clear();
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        report.Merge( jobs[ j ].report );
        if ( !jobs[ j ].activity.assetPath.IsNULLOrEmpty() )
            m_lastRun.entries.push_back( jobs[ j ].activity );
    }

    // asked to stop: no cooking; the assets that finished have their cache entries, the report says what did not run
    if ( cancelled )
    {
        if ( GUCEF_NULL != observer )
            observer->OnPhase( PIPELINEPHASE_REPORT );
        report.SetCancelled();
        if ( writesActivity )
            CImportActivityLog::AppendRun( CImportActivityLog::GetLogPath( intermediateDir ), m_lastRun );
        if ( writesReport )
        {
            report.SaveJson( reportPath );
            report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << " was cancelled after " << finishedAssets << " of " << totalAssets << " assets" );
        return false;
    }

    // validate-only: the findings are the result
    if ( validateOnly )
    {
        if ( GUCEF_NULL != observer )
            observer->OnPhase( PIPELINEPHASE_REPORT );
        if ( writesReport )
        {
            report.SaveJson( reportPath );
            report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << " validated: " << report.GetItemCount( REPORTITEM_ERROR ) << " errors, "
                   << report.GetItemCount( REPORTITEM_WARNING ) << " warnings in " << totalAssets << " assets" );
        return !report.HasFailures();
    }

    // the cooking, per profile; with more than one target each has its own folder
    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_COOK );
    CookAssets( manifest, options, context, setup, jobs, filteredOut, report );

    // the cache entries of the assets that were converted or cooked without errors, now with their cooked files
    if ( GUCEF_NULL != observer )
        observer->OnPhase( PIPELINEPHASE_REPORT );
    for ( size_t j=0; j<jobs.size(); ++j )
    {
        if ( jobs[ j ].converted || jobs[ j ].cookPending )
            SaveCacheEntry( jobs[ j ], report.FindEntry( jobs[ j ].assetPath ), false, intermediateDir );
    }
    RemoveSupersededFiles( manifest, options, setup, jobs, report );

    if ( writesActivity )
        CImportActivityLog::AppendRun( CImportActivityLog::GetLogPath( intermediateDir ), m_lastRun );
    report.SaveJson( reportPath );
    report.SaveSummary( CVfsPaths::WithoutExtension( reportPath ) + ".txt" );
    UpdateIndex( manifest, options, context, &report, false );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "AssetPipeline: Pack " << manifest.m_id << " done: " << report.GetAssetCount( ASSETSTATUS_CONVERTED ) << " converted, "
               << report.GetAssetCount( ASSETSTATUS_APPROXIMATED ) << " approximated, " << report.GetAssetCount( ASSETSTATUS_CACHED ) << " cached, "
               << report.GetAssetCount( ASSETSTATUS_FAILED ) << " failed" );
    return !report.HasFailures();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETCONVERTER */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
