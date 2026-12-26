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

#ifndef GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H
#define GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_ASSETSTORE_MACROS_H
#include "gucefASSETSTORE_macros.h"
#define GUCEF_ASSETSTORE_MACROS_H
#endif /* GUCEF_ASSETSTORE_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETSTORE {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The names of the operations of the converter pipeline and of the render path that the asset store service hands to
 *  the converter hook (CIAssetConverterHook::RunPipelineOperation()) and to the render hook, as the 'operation' of a
 *  CAssetPipelineRequest. The names are those of the tools of the asset tool set that use them. The service starts the
 *  operations that are jobs as jobs of its own, previews a write unless the request asks to apply it, and hands the
 *  operations that render to the render hook. The operations on pack projects (CAssetPackProjectOperations) are operations of
 *  the pipeline too.
 */
class GUCEF_ASSETSTORE_PUBLIC_CPP CAssetPipelineOperations
{
    public:

    static const CORE::CString PackList;             /**< "pack_list" */
    static const CORE::CString PackGet;              /**< "pack_get" */
    static const CORE::CString PackAssets;           /**< "pack_assets" */
    static const CORE::CString AssetReport;          /**< "asset_report" */
    static const CORE::CString PackActivity;         /**< "pack_activity" */
    static const CORE::CString ExplainReimport;      /**< "asset_explain_reimport" */
    static const CORE::CString CookOutputs;          /**< "pack_cook_outputs" */
    static const CORE::CString PipelinePlugins;      /**< "pipeline_plugins" */
    static const CORE::CString LicenceCheck;         /**< "licence_check" */
    static const CORE::CString LicenceDraftRecord;   /**< "licence_draft_record" */
    static const CORE::CString ConvertPlan;          /**< "convert_plan" */
    static const CORE::CString ConvertPack;          /**< "convert_pack": a job */
    static const CORE::CString ConvertFile;          /**< "convert_file": a job */
    static const CORE::CString CookPack;             /**< "cook_pack": a job */
    static const CORE::CString ValidatePack;         /**< "validate_pack": a job */
    static const CORE::CString IndexPack;            /**< "index-pack": a job of the service itself (not of the converter): loads or builds the pack index of a pack, or of every pack with the argument "fromStorage" or "missing" */
    static const CORE::CString SyncLibrary;          /**< "sync-library": a job of the service itself (not of the converter): the library sync of a store, its spec (CAssetLibrarySyncSpec) in the arguments */
    static const CORE::CString ScanStorage;          /**< "scan-storage": a job of the service itself (not of the converter): the storage scan (CAssetStorageScan), its report as the result */
    static const CORE::CString CompareRoutes;        /**< "compare_routes" */
    static const CORE::CString ManifestPropose;      /**< "manifest_propose" */
    static const CORE::CString ManifestCreate;       /**< "manifest_create": a write */
    static const CORE::CString ManifestEdit;         /**< "manifest_edit": a write */
    static const CORE::CString OverrideWrite;        /**< "override_write": a write */
    static const CORE::CString OverrideRemove;       /**< "override_remove": a write */
    static const CORE::CString RigEditWrite;         /**< "rigedit_write": a write of the rig edit document of an asset, in the intermediate */
    static const CORE::CString RigEditRemove;        /**< "rigedit_remove": a write: removes the rig edit document of an asset */
    static const CORE::CString MaterialMapSuggest;   /**< "material_map_suggest" */
    static const CORE::CString ReadResource;         /**< "read_resource": the argument "uri" names the resource */
    static const CORE::CString RenderSheet;          /**< "render_sheet": carried out by the render hook */

    // the clip harvest from the packs of the primary store
    static const CORE::CString HarvestClips;         /**< "harvest-clips": a job of the service itself: it lists the packs with a pack index and the converter (hook) groups their skeletons into rig templates with clip candidates, written as "rig-templates.json" beside the pack indexes; incremental per pack index generation */
    static const CORE::CString HarvestTemplates;     /**< "harvest_templates": the rig templates and clip candidates of the last harvest with the decisions on them, answered by the service itself; a caller of a learning role sees no source with noMachineLearning */
    static const CORE::CString HarvestDecide;        /**< "harvest_decide": a write: accept (bake to role space, stored as a clip of the library), reject, tag or reset a clip candidate; carried out by the converter */

    // the catalogue of the primary store
    static const CORE::CString Reclassify;           /**< "reclassify": a job of the service itself: the category map and rules applied again to packs ("packIds" of the arguments; every pack when none), as CIAssetStoreService::Reclassify() starts it */

    // the reprocessing of a pack of the primary store (packId: a store pack id), jobs of the service itself (CAssetReprocessRequest has their arguments)
    static const CORE::CString PackRedownloadOriginal;      /**< "pack_redownload_original": downloads the original of a pack again from its store and verifies it; different files become a new pack */
    static const CORE::CString PackRegenerateIntermediate;  /**< "pack_regenerate_intermediate": the intermediate resources (and the cooked ones) made again from the originals */
    static const CORE::CString PackRegenerateTarget;        /**< "pack_regenerate_target": the engine target resources made again from the intermediate */
    static const CORE::CString PackReprocess;               /**< "pack_reprocess": the steps above in a row, as the arguments ask */
    static const CORE::CString AssetRegenerateIntermediate; /**< "asset_regenerate_intermediate": pack_regenerate_intermediate for assets of a pack */
    static const CORE::CString AssetRegenerateTarget;       /**< "asset_regenerate_target": pack_regenerate_target for assets of a pack */
    static const CORE::CString ReprocessRollback;           /**< "reprocess_rollback": the previous generation of the outputs of a pack becomes current again */
    static const CORE::CString ReprocessPlan;               /**< "reprocess_plan": what a reprocessing would do, read only (RunPipelineQuery) */
    static const CORE::CString RevisionApply;               /**< "revision_apply": the job of a change set of asset revisions on the queue of the reprocessing; started by PublishRevision() and SetCurrentRevision() only */

    /** Whether the operation runs as a job: convert_pack, convert_file, cook_pack, validate_pack, index-pack and sync-library (the last two are carried out by the service itself), and the jobs of pack projects */
    static bool IsJob( const CORE::CString& operation );

    /** Whether the operation is a job that the service carries out itself, not the converter: index-pack, sync-library, scan-storage, harvest-clips (the converter does its part) and the reprocessing */
    static bool IsServiceJob( const CORE::CString& operation );

    /** Whether the operation is a job of the reprocessing of a pack of the primary store (not reprocess_plan, which is a query) */
    static bool IsReprocess( const CORE::CString& operation );

    /** Whether the operation writes (previewed unless applied): manifest_create, manifest_edit, override_write, override_remove, rigedit_write, rigedit_remove, harvest_decide, and the writes of pack projects */
    static bool IsWrite( const CORE::CString& operation );

    /** Whether a call with these arguments has to be applied with ApplyPipelineChange(): a write that is not a preview, or a query of pack projects that writes its answer to a file */
    static bool IsAppliedWrite( const CORE::CString& operation, bool apply, const CORE::CDataNode& arguments );

    /** Whether the operation renders: render_sheet */
    static bool IsRender( const CORE::CString& operation );

    /** Whether the name is one of the operations */
    static bool IsKnown( const CORE::CString& operation );

    private:

    CAssetPipelineOperations( void );                                       /**< not implemented: names only */
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_ASSETSTORE_CASSETPIPELINEOPERATIONS_H ? */
