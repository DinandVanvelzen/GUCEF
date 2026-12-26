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

#ifndef GUCEF_COM_CMCPSCHEMABUILDER_H
#include "gucefCOM_CMcpSchemaBuilder.h"
#define GUCEF_COM_CMCPSCHEMABUILDER_H
#endif /* GUCEF_COM_CMCPSCHEMABUILDER_H ? */

#ifndef GUCEF_COM_CMCPJOBINFO_H
#include "gucefCOM_CMcpJobInfo.h"
#define GUCEF_COM_CMCPJOBINFO_H
#endif /* GUCEF_COM_CMCPJOBINFO_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#include "gucefASSETSTORE_CAssetPackProjectOperations.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTOPERATIONS_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOL_H
#include "gucefASSETSTORE_CAssetPackProjectTool.h"
#define GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOL_H
#endif /* GUCEF_ASSETSTORE_CASSETPACKPROJECTTOOL_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#include "gucefASSETSTORE_CAssetToolsProfile.h"
#define GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H
#endif /* GUCEF_ASSETSTORE_CASSETTOOLSPROFILE_H ? */

#ifndef GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#include "gucefASSETSTORE_CAssetServiceOperations.h"
#define GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H
#endif /* GUCEF_ASSETSTORE_CASSETSERVICEOPERATIONS_H ? */

#include "gucefASSETSTORE_CAssetToolCatalogue.h"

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

typedef COM::CMcpSchemaBuilder S;
typedef CAssetToolCatalogue C;

const char* JobNote = " Runs as a job: answers with the final result when it ends within waitMs, else with the job (poll job_status, read job_result). Cancelling the call only stops the wait; job_cancel stops the job. requestKey makes a repeat safe.";
const char* ShortJobNote = " A job: poll job_status, read job_result.";

/** The tools in the order of tools/list */
const C::SEntry g_tools[] =
{
    // pack inspection
    { "pack_list", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "List converter packs",
      "Lists the converter packs (manifests) with their licence decision, whether their content may be shown (contentExposure), whether they can run through MCP, and their last run." },
    { "pack_get", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Get a converter pack",
      "The effective manifest of a pack, its licence summary, cook profiles and last run, with links to its manifest, licence record, report and activity resources." },
    { "pack_assets", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "List the assets of a pack",
      "The assets of a pack from its last report: state, counts of errors, warnings and approximations, triangles, vertices, materials, duration. Filter by state, glob, importer or kind; paged with cursor." },
    { "asset_report", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Report of one asset",
      "Report items (messages are untrusted text), files written, sidecar summary, effective settings and their layers, the last activity entry and the cache entry of one asset." },
    { "pack_activity", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Activity of a run",
      "The activity log of a run of a pack (0 = the last run): per asset the action, the reason and a detail. Paged with cursor." },
    { "asset_explain_reimport", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Why an asset would reimport",
      "What the last run did with an asset and whether a run now would import it again, with the reasons and the settings that changed (JSON pointers)." },
    { "pack_cook_outputs", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Cooked files of a pack",
      "The cooked files of a profile with their own and inclusive sizes and their references, of the target named or the first with files; targets lists those that have files. Paged with cursor." },
    { "pipeline_plugins", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Converter plugins",
      "The importers (with their default settings), exporters, cookers, post-processors and validators that are loaded." },
    { "licence_check", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Check the licence of a pack",
      "Whether the licence record of a pack (packId) or of a source (sourcePath) allows conversion and whether content may be shown, with the restrictions and the missing fields." },
    { "licence_draft_record", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Draft a licence record",
      "A draft licence record for the owner to review and save; the decisions (flags and restrictions) are left unset and listed. Writes nothing." },
    // conversion
    { "convert_plan", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Plan a conversion",
      "What a conversion of the pack would do now, without doing it: the licence decision, counts per planned action and per asset the reason (a paged sample; the full plan is a resource)." },
    { "convert_pack", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Convert a pack",
      "Converts a pack (optionally only the assets matching the globs) to the intermediate and cooks it." },
    { "convert_file", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Convert one file",
      "Converts one source file through a scratch pack under the work root; needs the id of an existing licence record." },
    { "cook_pack", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Cook a pack",
      "Cooks a pack from its existing intermediate; refused when there is none." },
    { "validate_pack", "read", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_READ_ONLY, false, false, "Validate a pack",
      "Imports and validates a pack (or the assets matching the globs) without writing anything; the result groups the findings per validator and severity." },
    { "compare_routes", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Compare conversion routes",
      "Compares the same asset converted through different packs (routes) from their sidecars: counts, bounds, orientation; converts nothing. render adds contact sheets where the licence and the service allow." },
    { "job_status", "read", C::FAMILY_JOB, COM::MCP_TOOLEFFECT_READ_ONLY, false, false, "Status of a job",
      "The job object: state, progress and times. Poll until the state is completed, failed, cancelled or interrupted." },
    { "job_result", "read", C::FAMILY_JOB, COM::MCP_TOOLEFFECT_READ_ONLY, false, false, "Result of a job",
      "The summary of a job's result, or its failures, approximations or assets paged with cursor; a session job gives its tool's result." },
    { "job_list", "read", C::FAMILY_JOB, COM::MCP_TOOLEFFECT_READ_ONLY, false, false, "List jobs",
      "The jobs of the caller, newest first, filtered by state, kind or pack." },
    { "job_cancel", "convert", C::FAMILY_JOB, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Cancel a job",
      "Asks a job to stop; assets that run finish, nothing more starts. The run can be resumed by starting it again." },
    // visual verification
    { "render_sheet", "read", C::FAMILY_RENDER, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Render contact sheets",
      "Contact sheets (front, side, top, three quarter) of up to 4 assets. Packs whose licence withholds content give no picture. Answers unsupported when the service has no renderer." },
    // authoring
    { "manifest_propose", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Propose a manifest",
      "Looks at a source folder or archive and proposes a manifest (importer, globs, folders, cook targets) with notes. Writes nothing." },
    { "manifest_create", "author", C::FAMILY_PIPELINE_CHANGE, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Create a manifest",
      "Writes a new manifest. Without apply: a preview with a diff and a changeToken. With apply and the changeToken: the write." },
    { "manifest_edit", "author", C::FAMILY_PIPELINE_CHANGE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Edit a manifest",
      "Edits a manifest with JSON pointer operations. Without apply: a preview with a diff and a changeToken. With apply and the changeToken: the write. id, licenceRecord and licenceFolder cannot change." },
    { "override_write", "author", C::FAMILY_PIPELINE_CHANGE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Write an asset override",
      "Writes the import settings override of an asset. Without apply: a preview with the diff, the effective settings and unknown keys. With apply and the changeToken: the write." },
    { "override_remove", "author", C::FAMILY_PIPELINE_CHANGE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Remove an asset override",
      "Removes the import settings override of an asset (kept in the history). Preview first, then apply with the changeToken." },
    { "rigedit_write", "author", C::FAMILY_PIPELINE_CHANGE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Write the rig edits of an asset",
      "Writes the rig edit document (format gucef.rigedit) of an asset beside its intermediate; the next conversion of the asset applies it. Without apply: a preview with the diff and the operations. With apply and the changeToken: the write." },
    { "rigedit_remove", "author", C::FAMILY_PIPELINE_CHANGE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Remove the rig edits of an asset",
      "Removes the rig edit document of an asset (kept in the history); the next conversion of the asset is without rig edits. Preview first, then apply with the changeToken." },
    // the clip harvest: the rig templates and clip candidates (read), the harvest job and the decisions on candidates (group anim)
    { "harvest_templates", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Rig templates and clip candidates",
      "The rig templates of the last clip harvest over the packs of the store (skeletons grouped by similarity, their profile and representative model) with their clip candidates: name, duration, loop, root motion, proposed tag, state (pending, accepted, rejected), tags and every source with its pack and licence. summary true leaves the candidates out; templateId gives one template. Sources whose licence forbids machine learning are left out for a learning caller." },
    { "harvest_clips", "anim", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Harvest the clips of the store",
      "Runs the clip harvest over every pack with a pack index (only new or changed pack indexes are read again): rig templates and clip candidates for harvest_templates." },
    { "harvest_decide", "anim", C::FAMILY_CATALOG_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Decide on a clip candidate",
      "Accepts (bakes the clip into the library), rejects, tags or resets a clip candidate of harvest_templates. Without apply: what the decision would do and a changeToken. With apply and the changeToken: the decision." },
    { "material_map_suggest", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Suggest a shader property map",
      "Gathers the source materials of a shader from the sidecars and proposes a shaderPropertyMaps fragment for manifest_edit." },
    // primary store
    { "store_search", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Search the primary store",
      "Searches the assets or packs of the primary store with facets. The enumerations come from the vocabulary of the store." },
    { "store_asset", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "An asset of the store",
      "An asset record of the primary store with its typed properties, relations, pack and licence summary and availability." },
    { "store_pack", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "A pack of the store",
      "A pack record of the primary store (the description is untrusted text), its licence, asset counts per kind, ingest history and conversion state." },
    { "store_licence", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "A licence of the store",
      "The class, name, URL and restrictions of a licence (by licenceId or storePackId); its text as untrusted text, capped, with a link to the full text." },
    { "store_locations", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Storage locations",
      "The storage locations of the primary store: id, name, whether they are online, and their root without credentials." },
    { "store_vocabulary", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Vocabulary of the store",
      "The kinds, categories, themes, styles, licence classes and restriction flags of the primary store." },
    { "store_saved_searches", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Saved searches",
      "The saved searches of the primary store with their queries." },
    { "store_unclassified", "read", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, false, false, "Unclassified items",
      "Packs or assets without a category, with their names, keywords and source categories (untrusted)." },
    { "store_save_search", "store", C::FAMILY_STORE_WRITE, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Save a search",
      "Saves a query of store_search under a name." },
    { "store_delete_search", "store", C::FAMILY_STORE_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Delete a saved search",
      "Deletes a saved search of the user." },
    { "store_classify", "store", C::FAMILY_STORE_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Classify items",
      "Sets the category, themes and art style of assets or packs. Without apply: a preview of current and new values with a changeToken. With apply and the changeToken: the write." },
    { "store_edit_rules", "store", C::FAMILY_STORE_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Edit classification rules",
      "Upserts or removes category rules and category map rows. Without apply: a preview with a changeToken. With apply and the changeToken: the write." },
    { "store_reclassify", "store", C::FAMILY_STORE_WRITE, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Reclassify packs",
      "Applies the rules and maps again to the packs (all when none are named)." },
    { "store_ingest", "store", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Ingest into the store",
      "Ingests a pack folder or archive (a rooted path in a source or staging root) into the primary store." },
    { "store_ingest_resume", "store", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Resume an ingest",
      "Resumes an ingest that stopped." },
    { "online_import", "store", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, true, "Import an item of an online store",
      "Imports an item of an online store library: download, ingest, convert (convert false: originals only). Needs the sign-in; daily limit." },
    { "upload_list", "store", C::FAMILY_STORE_READ, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "List upload folders",
      "Lists an upload folder (for local_upload); no path: the folders." },
    { "local_upload", "store", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Upload files as a new pack",
      "Uploads a file or folder of an upload root as a new pack, ingested and converted, with the licence class of the root. Daily limit." },
    // curation of the catalogue of the primary store
    { "pack_metadata_set", "catalog", C::FAMILY_CATALOG_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Edit the metadata of a pack",
      "Sets the title, description or tags of a store pack (expectedRevision: catalogueRevision of store_pack). Without apply: current and new values and a changeToken. With apply and the changeToken: the write; conflict when the catalogue changed." },
    { "asset_tags_set", "catalog", C::FAMILY_CATALOG_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Tag an asset",
      "Adds and removes tags of a store asset; searchable at once. Without apply: the tags before and after and a changeToken. With apply and the changeToken: the write." },
    { "location_verify", "catalog", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Verify a storage location",
      "Checks that every file of every pack of a storage location (store_locations) is there with its digest; the result counts the files and names the first missing or changed ones." },
    { "location_relocate", "catalog", C::FAMILY_CATALOG_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Move a storage location",
      "Points a storage location at another root (the files were moved there). Without apply: the change and a changeToken. Apply with the changeToken; the owner always confirms." },
    { "pack_remove", "catalog", C::FAMILY_CATALOG_WRITE, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Remove a pack",
      "Takes a store pack out of the catalogue; deleteFiles also deletes its files and revisions. Without apply: what would go and a changeToken. Apply with the changeToken; the owner always confirms." },
    // online stores and transfers
    { "online_stores", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Online stores",
      "The online stores the service knows and whether they are signed in." },
    { "online_library", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, true, true, "Library of an online store",
      "The items the owner has in an online store; read only. A store that is not signed in answers not-signed-in: ask the owner to sign in through the viewer." },
    { "online_item", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, true, true, "An item of an online store",
      "The details of an item of an online store: formats and files, licence, categories and description (untrusted)." },
    { "transfer_queue", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, false, false, "Transfer queue",
      "The downloads, ingests and conversions of the service with their state and progress." },
    // the library sync: metadata only; a run that downloads is not started through these tools
    { "sync_plan", "store", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, true, "Plan a library sync",
      "Plans the sync of the library of an online store with the profile the service keeps for it, without downloading anything: a dry run job that writes only the observations of the items. The result has the counts (missing, stale, current, unavailable), the estimate of the download and the free space of the library." },
    { "sync_status", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "State of a library sync",
      "The state of a library sync or plan (by jobId, or the last one of a store by storeId): the job, the counts of the plan and the run, and a page of the lines of the plan (item, title, state, reason; titles are untrusted)." },
    { "sync_marks", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Marks of a library sync",
      "The ignore and pin marks the user set on items of an online store, with their reasons (untrusted)." },
    // the run-time settings of the service: read only; a change is made by the user through the workbench or the admin command line
    { "settings_get", "read", C::FAMILY_ONLINE, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Settings of the service",
      "The run-time settings of the asset store service (reprocessing, downloads, the service itself), per setting the key, group, type, range or choices, default, the value in effect, a value that applies after a restart, where the value comes from (site, overridden, default) and whether a change applies at once or after a restart; and whether clients may change settings. Read only: there is no tool that changes them, the user changes them in the workbench." },
    // reprocessing of a pack of the primary store (store pack ids "pk..."): the outputs are made again with the converter as it is now; the
    // previous generation of the outputs is kept, so reprocess_rollback undoes a regeneration that made things worse; originals are never changed
    { "reprocess_plan", "read", C::FAMILY_PIPELINE_QUERY, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Plan a reprocessing",
      "What a reprocessing of a store pack would do now, without doing it: the steps, the assets in scope, the size of the outputs and of a download again, whether the store needs a sign in, whether a rollback is possible and whether a limit would refuse it (refusals). Use it before the other reprocess tools." },
    { "pack_regenerate_target", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Regenerate the engine resources of a pack",
      "Cooks the engine target resources (target ogre: gucef-ogre3d) of a store pack again from its existing intermediate (glTF). Use it when the cooked output looks wrong but the intermediate is right, or after the cooker improved, or to move a pack whose cooked files are in the earlier layout (a folder per profile and pack id) to the present one (the cooked folder mirrors the originals). Filters: assets (globs), onlyStatuses, kinds. The result has the counts before and after; the replaced output is kept for reprocess_rollback." },
    { "pack_regenerate_intermediate", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Regenerate the intermediate resources of a pack",
      "Imports the originals of a store pack again with the importers as they are now (the cache ignored) into new intermediate resources (glTF, report, pack index) and cooks them (cook false: intermediate only). Use it when an importer improved or the intermediate is wrong. Filters: assets (globs), onlyStatuses (for example failed and skipped), kinds. The result lists the counts before and after and the assets that improved or regressed; the replaced output is kept for reprocess_rollback." },
    { "asset_regenerate_target", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Regenerate the engine resources of assets",
      "pack_regenerate_target for some assets of a store pack (assetPath, assets or storeAssetIds); the other assets keep their outputs." },
    { "asset_regenerate_intermediate", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Regenerate the intermediate resources of assets",
      "pack_regenerate_intermediate for some assets of a store pack (assetPath, assets or storeAssetIds); the other assets keep their outputs." },
    { "pack_redownload_original", "store", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, true, "Download the original of a pack again",
      "Downloads the original of a store pack again from the store it came from and verifies it. Use it when an original file is missing or damaged, or the store has a corrected version. The same files: nothing changes (missing or damaged original files are put back). Other files: a new pack, the old one kept as superseded, then converted unless thenConvert is false. Needs the store to be signed in by the user (else the result says sign-in-needed); counts against the download limits of the store; packs from uploads or folders cannot be downloaded again." },
    { "pack_reprocess", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, true, "Reprocess a pack",
      "Runs the steps given in their order (redownload, intermediate, target; default intermediate and target) for a store pack: the convenience of the three tools above in one job. The step redownload needs the tool group store." },
    { "reprocess_rollback", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Roll back a regeneration",
      "Makes the previous generation of the outputs of a store pack current again (and the current one the previous, so a rollback can be rolled back). Use it when a regeneration made things worse (see the regressed assets of its result)." },
    // publication of adjusted revisions of assets of the primary store: every revision is kept, any can be made current again
    { "changes_list", "publish", C::FAMILY_REVISION, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Pending changes",
      "The changes of the working copies of the workbench that are not published yet. A host without working copies answers no-working-copy: publish files from a folder with revision_publish." },
    { "changes_discard", "publish", C::FAMILY_REVISION, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Discard pending changes",
      "Discards changes of a working copy of the workbench that are not published. A host without working copies answers no-working-copy." },
    { "revision_publish", "publish", C::FAMILY_REVISION, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Publish a revision",
      "Publishes adjustment files of assets of one store pack, read from a folder (sourceRooted), as new revisions with notes (required). Without apply: the plan and a changeToken. Apply with the changeToken; the owner confirms. Every revision is kept." },
    { "asset_history", "publish", C::FAMILY_REVISION, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Revisions of an asset",
      "The revisions of a store asset, newest first: number, state, notes (untrusted), author, files, and the current revision. Paged with cursor." },
    { "revision_get", "publish", C::FAMILY_REVISION, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "A revision of an asset",
      "One revision of a store asset with its files; with entry, a part of the content of that file (base64), when the licence of the pack lets content be shown." },
    { "revision_make_current", "publish", C::FAMILY_REVISION, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Make a revision current",
      "Makes an earlier revision current again, as a new revision with notes. Preview first; apply with the changeToken, confirmed by the owner." },
    // pack projects: the operations of CAssetPackProjectOperations in their order
    { "packproject_list", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "List pack projects",
      "The pack projects: name, number of items and how many have no source. Paged with cursor." },
    { "packproject_get", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Get a pack project",
      "A pack project: revision, targets, variants, packs with the settings in force, mounts, indexes, item counts and problems." },
    { "packproject_create", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Make a pack project",
      "Makes an empty pack project. A preview unless apply is true." },
    { "packproject_edit", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Edit a pack project",
      "Sets or removes settings, mounts, targets, variants, packs and indexes of a pack project, many in one call. Without apply: the changes and the revision to apply with." },
    { "packproject_items", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Items of a pack project",
      "The items of a pack project with source, status and size. status open lists what has no source. Notes are untrusted text. Paged with cursor." },
    { "packproject_items_edit", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Edit items of a pack project",
      "Edits items, many in one call; link takes the mount and path of a candidate. Without apply: the changes and the revision to apply with." },
    { "packproject_csv_import", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Import a mapping table",
      "Takes the items of a pack project from a CSV table, given as text or as a file below a project folder. mode replace removes the items the table does not have." },
    { "packproject_csv_export", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Export the mapping table",
      "The items of a pack project as the text of a CSV table that packproject_csv_import reads." },
    { "packproject_index_import", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Items from an index",
      "Adds an item for each file that an index file of the pack project names and that has none." },
    { "packproject_references", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "References of the indexes",
      "What the index files of a pack project name, the path each reference gets per variant, and the ones that lead nowhere. Paged with cursor." },
    { "packproject_suggest_sources", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Suggest sources for items",
      "Candidates of the store for items without a source, by type and words of the path. Their texts are untrusted." },
    { "packproject_saved", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Assets saved for later",
      "The assets kept for later with a pack project: list, add or remove. add and remove are previews unless apply is true." },
    { "packproject_workflow_update", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_DESTRUCTIVE, false, false, "Update workflows",
      "Brings the workflow of items up to the standard one of their type; pinned steps stay as they are." },
    { "packproject_key_create", "author", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_ADDITIVE, false, false, "Make a key for a pack",
      "Makes a signing or content key on the server and names it in the pack; the answer has the name and the public part, never the key. A development key unless the host allows its name as a release key." },
    { "platformprofile_list", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "List platform profiles",
      "The platform profiles: what each class of device can load and at which sizes." },
    { "platformprofile_get", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Get a platform profile",
      "A platform profile, or a variant of a project with its overrides: each value with the layer it comes from and whether it is an estimate, from a source or measured." },
    { "packproject_plan", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Plan a build",
      "What a build would do, without doing it: steps with reasons, reused results, problems, sizes. problemCount 0 means it can be built. Paged with cursor." },
    { "packproject_flow", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Workflow of an item",
      "The steps from the source of an item to each pack it goes into, as nodes and connections; withPicture adds a picture." },
    { "packproject_tree", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Content of a pack",
      "The files of a pack as they will be, or with record compared with a finished pack. Paged with cursor." },
    { "packproject_build", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Build packs",
      "Builds the packs of a pack project with development keys; release keys only when the host allows them by name." },
    { "packproject_verify", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_ADDITIVE, true, false, "Verify a finished pack",
      "Checks a finished pack against its build record: signature, entries and content." },
    { "packproject_publish", "convert", C::FAMILY_JOB_START, COM::MCP_TOOLEFFECT_DESTRUCTIVE, true, false, "Publish a pack project",
      "Puts the finished packs of a project, the project file and its sources in the asset store. Refuses when files there differ, unless replace is true; those are kept as the previous generation. dryRun only compares." },
    { "packproject_records", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Build records",
      "The build records of the packs of a project, or one of them with its steps and sizes. Paged with cursor." },
    { "packproject_compare", "read", C::FAMILY_PACK_PROJECT, COM::MCP_TOOLEFFECT_READ_ONLY, true, false, "Compare builds or profiles",
      "Compares two build records or two platform profiles: sizes, rates and changed items." }
};

const UInt32 g_toolCount = (UInt32) ( sizeof( g_tools ) / sizeof( g_tools[ 0 ] ) );

CORE::CString::StringVector
List( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL, const char* d = GUCEF_NULL, const char* e = GUCEF_NULL,
      const char* f = GUCEF_NULL, const char* g = GUCEF_NULL )
{GUCEF_TRACE;

    CORE::CString::StringVector list;
    const char* all[] = { a, b, c, d, e, f, g };
    for ( UInt32 i=0; i<7; ++i )
        if ( GUCEF_NULL != all[ i ] )
            list.push_back( all[ i ] );
    return list;
}

CORE::CDataNode PackId( void ) { return S::String( 1, 128, "The id of a converter pack (pack_list)" ); }
CORE::CDataNode AssetPath( void ) { return S::String( 1, 512, "The path of an asset relative to its pack" ); }
CORE::CDataNode RootedPath( const char* description ) { return S::String( 3, 1100, description ); }
CORE::CDataNode Globs( void ) { return S::StringList( 64, 512, "Globs or exact pack relative asset paths; only these this time (the manifest is not changed)" ); }
CORE::CDataNode CookTargets( void ) { return S::StringList( 4, 32, "Cook targets (cookers by target name)" ); }
CORE::CDataNode Profiles( void ) { return S::StringList( 8, 64, "Cook profiles of the manifest" ); }
CORE::CDataNode WaitMs( void ) { return S::Integer( 0, 60000, "Wait this long for the job to end, else answer with the job" ); }
CORE::CDataNode RequestKey( void ) { return S::String( 1, 64, "A repeat with this key and the same arguments answers the first outcome" ); }
CORE::CDataNode StorePackId( void ) { return S::String( 1, 128, "A store pack id (store_search): pk..." ); }

/** The arguments of the reprocessing tools of the operation */
void
AddReprocessInput( CORE::CDataNode& schema, const CORE::CString& name )
{GUCEF_TRACE;

    const bool plan = "reprocess_plan" == name;
    const bool assetLevel = "asset_regenerate_intermediate" == name || "asset_regenerate_target" == name;
    const bool wholePack = "pack_redownload_original" == name || "reprocess_rollback" == name;
    S::AddProperty( schema, "storePackId", StorePackId(), !assetLevel );
    if ( plan )
        S::AddProperty( schema, "operation", S::Enum( List( "pack_regenerate_intermediate", "pack_regenerate_target", "asset_regenerate_intermediate", "asset_regenerate_target",
                                                            "pack_redownload_original", "pack_reprocess", "reprocess_rollback" ) ) );
    if ( plan || "pack_reprocess" == name )
        S::AddProperty( schema, "steps", S::Array( S::Enum( List( "redownload", "intermediate", "target" ) ), 1, 3, "The steps in their order; default intermediate and target" ) );
    if ( !wholePack )
    {
        S::AddProperty( schema, "assetPath", S::String( 1, 512, "The path of an asset in the pack, below its original folder" ) );
        S::AddProperty( schema, "assets", S::StringList( 200, 512, "Paths of assets in the pack below its original folder, or globs" ) );
        S::AddProperty( schema, "storeAssetIds", S::StringList( 200, 128, "Asset ids of the store (store_search)" ) );
        S::AddProperty( schema, "onlyStatuses", S::Array( S::Enum( List( "failed", "skipped", "approximated", "refused" ) ), 1, 4, "Only the assets with one of these statuses in the last conversion report" ) );
        S::AddProperty( schema, "kinds", S::StringList( 16, 64, "Only the assets of these kinds (store_vocabulary)" ) );
        S::AddProperty( schema, "targets", S::Array( S::Enum( List( "ogre", "ogrenext", "all" ) ), 1, 4, "The engine targets to cook; default all configured (ogre: gucef-ogre3d, ogrenext: gucef-ogrenext, when the store has it enabled)" ) );
        S::AddProperty( schema, "acceptErrors", S::Boolean( "Put the outputs of a run with errors in place too (the failed assets have none)", true, false ) );
    }
    if ( plan || "pack_regenerate_intermediate" == name || "asset_regenerate_intermediate" == name || "pack_reprocess" == name )
        S::AddProperty( schema, "cook", S::Boolean( "Also cook the regenerated intermediate", true, true ) );
    if ( plan || "pack_redownload_original" == name || "pack_reprocess" == name )
    {
        S::AddProperty( schema, "thenConvert", S::Boolean( "A new pack gets its intermediate and engine resources", true, true ) );
        S::AddProperty( schema, "allowLarge", S::Boolean( "Let the download through the size guard of the store plugin", true, false ) );
        S::AddProperty( schema, "repairOriginals", S::Boolean( "When the download is the same: put back missing or damaged original files", true, true ) );
    }
    if ( !plan )
    {
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
}

void
AddPaging( CORE::CDataNode& schema, UInt32 maxLimit )
{GUCEF_TRACE;

    S::AddProperty( schema, "cursor", S::String( 1, 256, "nextCursor of the page before" ) );
    S::AddProperty( schema, "limit", S::Integer( 1, maxLimit ) );
}

void
AddWrite( CORE::CDataNode& schema )
{GUCEF_TRACE;

    S::AddProperty( schema, "apply", S::Boolean( "false: a preview with a changeToken; true: the write, with that changeToken", true, false ) );
    S::AddProperty( schema, "changeToken", S::String( 1, 64, "Of the preview, with apply" ) );
    S::AddProperty( schema, "requestKey", RequestKey() );
}

CORE::CDataNode
AnyValue( const char* description )
{GUCEF_TRACE;

    CORE::CDataNode schema( GUCEF_DATATYPE_OBJECT );
    schema.SetAttribute( "description", description );
    return schema;
}

CORE::CDataNode
Range( void )
{GUCEF_TRACE;

    CORE::CDataNode range = S::Object();
    S::AddProperty( range, "min", S::UnboundedNumber() );
    S::AddProperty( range, "max", S::UnboundedNumber() );
    return range;
}

CORE::CDataNode
VocabularyList( const CORE::CString::StringVector& values, UInt32 maxItems, const char* description )
{GUCEF_TRACE;

    if ( values.empty() )
        return S::StringList( maxItems, 128, description );
    return S::Array( S::Enum( values ), 0, maxItems, description );
}

CORE::CDataNode
LooseObject( const char* description )
{GUCEF_TRACE;

    return S::Object( description, true );
}

CORE::CDataNode
ListOutput( const char* description )
{GUCEF_TRACE;

    CORE::CDataNode schema = LooseObject( description );
    S::AddProperty( schema, "items", S::Array( S::Object( CORE::CString::Empty, true ) ), true );
    S::AddProperty( schema, "nextCursor", S::Nullable( S::String() ) );
    S::AddProperty( schema, "total", S::Nullable( S::UnboundedInteger() ) );
    S::AddProperty( schema, "truncated", S::Boolean() );
    return schema;
}

/** The job object of a tool of a profile for local models: the members a client relies on, within the budget of those profiles */
CORE::CDataNode
LocalJobSchema( void )
{GUCEF_TRACE;

    CORE::CDataNode schema = LooseObject( "The job" );
    S::AddProperty( schema, "jobId", S::String(), true );
    S::AddProperty( schema, "state", S::String(), true );
    S::AddProperty( schema, "progress", S::Object( CORE::CString::Empty, true ) );
    S::AddProperty( schema, "packId", S::Nullable( S::String() ) );
    S::AddProperty( schema, "summary", S::Nullable( LooseObject( "When it ended" ) ) );
    return schema;
}

CORE::CDataNode
WriteOutput( void )
{GUCEF_TRACE;

    CORE::CDataNode schema = LooseObject( "A preview (diff and changeToken) or the outcome of the write" );
    S::AddProperty( schema, "target", S::Nullable( S::String() ) );
    S::AddProperty( schema, "changeToken", S::Nullable( S::String() ) );
    S::AddProperty( schema, "written", S::Boolean() );
    return schema;
}

CORE::CDataNode
StoreSearchInput( const CAssetVocabularyInfo* vocabulary )
{GUCEF_TRACE;

    static const CAssetVocabularyInfo none;
    const CAssetVocabularyInfo& v = GUCEF_NULL != vocabulary ? *vocabulary : none;
    CORE::CDataNode schema = S::Object();
    S::AddProperty( schema, "text", S::String( 0, 200, "Words to search for" ) );
    S::AddProperty( schema, "savedSearchId", S::String( 1, 128, "Run this saved search instead" ) );
    S::AddProperty( schema, "kinds", VocabularyList( v.kinds, 32, "Kinds of assets" ) );
    S::AddProperty( schema, "categories", S::StringList( 32, 256, "Category ids, with their sub categories" ) );
    S::AddProperty( schema, "themes", VocabularyList( v.themes, 32, "Themes" ) );
    S::AddProperty( schema, "artStyles", VocabularyList( v.styles, 32, "Art styles" ) );
    S::AddProperty( schema, "sources", S::StringList( 32, 64, "Store ids, or disk" ) );
    S::AddProperty( schema, "sellers", S::StringList( 32, 128 ) );
    S::AddProperty( schema, "licenceClasses", VocabularyList( v.licenceClasses, 32, "Licence classes" ) );
    S::AddProperty( schema, "requireLicenceRestrictions", VocabularyList( v.restrictionFlags, 16, "Restriction flags a licence must have" ) );
    S::AddProperty( schema, "excludeLicenceRestrictions", VocabularyList( v.restrictionFlags, 16, "Restriction flags a licence must not have" ) );
    S::AddProperty( schema, "formats", S::StringList( 32, 32, "Format ids held" ) );
    S::AddProperty( schema, "triangles", Range() );
    S::AddProperty( schema, "vertices", Range() );
    S::AddProperty( schema, "assetBytes", Range() );
    S::AddProperty( schema, "packBytes", Range() );
    S::AddProperty( schema, "textureResolution", Range() );
    S::AddProperty( schema, "animationSeconds", Range() );
    S::AddProperty( schema, "rigged", S::Boolean() );
    S::AddProperty( schema, "animated", S::Boolean() );
    S::AddProperty( schema, "hasLods", S::Boolean() );
    S::AddProperty( schema, "hasCollision", S::Boolean() );
    S::AddProperty( schema, "adjusted", S::Boolean() );
    S::AddProperty( schema, "pbrRoles", S::StringList( 16, 64 ) );
    S::AddProperty( schema, "unclassified", S::Boolean( "Only items without a category" ) );
    S::AddProperty( schema, "storePackIds", S::StringList( 50, 128, "Only these packs" ) );
    S::AddProperty( schema, "filePatterns", S::StringList( 16, 128, "Only with resultKind files: file name patterns, any of them; the parts between '*' are found in this order, case sensitive and not anchored" ) );
    S::AddProperty( schema, "filePatternsOn", S::Enum( List( "name", "path" ) ) );
    S::AddProperty( schema, "fileExtensions", S::StringList( 32, 32, "Only with resultKind files: file name extensions" ) );
    S::AddProperty( schema, "fileBytes", Range() );
    S::AddProperty( schema, "fileRoles", S::StringList( 16, 64, "Only with resultKind files: main, texture, sidecar, ..." ) );
    S::AddProperty( schema, "fileDigests", S::StringList( 50, 64, "Only with resultKind files: SHA-256 digests in hexadecimal" ) );
    S::AddProperty( schema, "resultKind", S::Enum( List( "assets", "packs", "files" ) ) );
    S::AddProperty( schema, "sort", S::Enum( List( "relevance", "name", "size", "triangles", "newest", "path" ) ) );
    S::AddProperty( schema, "withFacets", S::Boolean( "Add facet counts", true, true ) );
    S::AddProperty( schema, "cursor", S::String( 1, 256 ) );
    S::AddProperty( schema, "limit", S::Integer( 1, 50 ) );
    return schema;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

UInt32
CAssetToolCatalogue::GetCount( void )
{GUCEF_TRACE;

    return g_toolCount;
}

/*-------------------------------------------------------------------------*/

const CAssetToolCatalogue::SEntry*
CAssetToolCatalogue::GetEntry( UInt32 index )
{GUCEF_TRACE;

    return index < g_toolCount ? &g_tools[ index ] : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

const CAssetToolCatalogue::SEntry*
CAssetToolCatalogue::Find( const CORE::CString& name )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<g_toolCount; ++i )
        if ( name == g_tools[ i ].name )
            return &g_tools[ i ];
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolCatalogue::GetGroup( const CORE::CString& name )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    return GUCEF_NULL != entry ? CORE::CString( entry->group ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolCatalogue::GetGroupOfJobKind( const CORE::CString& kind )
{GUCEF_TRACE;

    const CORE::CString group = GetGroup( kind );
    return group.IsNULLOrEmpty() ? CORE::CString( "store" ) : group;
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolCatalogue::IsWriteTool( const CORE::CString& name )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    return GUCEF_NULL == entry || COM::MCP_TOOLEFFECT_READ_ONLY != entry->effect;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CAssetToolCatalogue::GetListedServiceOperation( const CORE::CString& name )
{GUCEF_TRACE;

    if ( "revision_publish" == name )
        return CAssetServiceOperations::PublishRevision;
    if ( "revision_make_current" == name )
        return CAssetServiceOperations::SetCurrentRevision;
    if ( "asset_history" == name || "revision_get" == name )
        return CAssetServiceOperations::GetAssetRevisions;
    if ( "asset_tags_set" == name )
        return CAssetServiceOperations::SetAssetTags;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CAssetToolCatalogue::BuildJobSchema( void )
{GUCEF_TRACE;

    CORE::CDataNode schema = COM::CMcpJobInfo::GetSchema();
    S::AddProperty( schema, "packId", S::Nullable( S::String() ) );
    S::AddProperty( schema, "resultUri", S::Nullable( S::String() ) );
    S::AddProperty( schema, "summary", S::Nullable( LooseObject( "The summary of the result of a job that ended" ) ) );
    S::AddProperty( schema, "hint", S::String() );
    return schema;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CAssetToolCatalogue::BuildInputSchema( const CORE::CString& name, const CAssetVocabularyInfo* vocabulary )
{GUCEF_TRACE;

    if ( CAssetPackProjectOperations::IsKnown( name ) )
    {
        CORE::CDataNode project;
        if ( CAssetPackProjectTool::BuildToolInputSchema( name, project ) )
            return project;
    }
    CORE::CDataNode schema = S::Object();
    if ( "pack_list" == name )
    {
        S::AddProperty( schema, "text", S::String( 0, 200, "Words in the id or title" ) );
        S::AddProperty( schema, "root", S::String( 1, 32, "Only manifests in this root" ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "pack_get" == name || "asset_explain_reimport" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        if ( "asset_explain_reimport" == name )
            S::AddProperty( schema, "assetPath", AssetPath(), true );
    }
    else
    if ( "pack_assets" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "state", S::Enum( List( "converted", "cached", "approximated", "failed", "refused", "skipped", "not-run" ) ) );
        S::AddProperty( schema, "glob", S::String( 1, 512 ) );
        S::AddProperty( schema, "importer", S::String( 1, 64 ) );
        S::AddProperty( schema, "kind", S::String( 1, 64 ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "asset_report" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "assetPath", AssetPath(), true );
        S::AddProperty( schema, "sections", S::Array( S::Enum( List( "report", "sidecar", "activity", "cache" ) ), 0, 4 ) );
    }
    else
    if ( "pack_activity" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "runIndex", S::Integer( 0, 1000, "0: the last run" ) );
        S::AddProperty( schema, "action", S::String( 1, 32 ) );
        S::AddProperty( schema, "reason", S::String( 1, 64 ) );
        S::AddProperty( schema, "glob", S::String( 1, 512 ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "pack_cook_outputs" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "profile", S::String( 1, 64 ) );
        S::AddProperty( schema, "target", S::String( 1, 64 ) );
        S::AddProperty( schema, "assetPath", AssetPath() );
        S::AddProperty( schema, "sort", S::Enum( List( "inclusive-size", "name" ) ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "pipeline_plugins" == name )
    {
        S::AddProperty( schema, "kind", S::Enum( List( "importers", "exporters", "cookers", "postProcessors", "validators" ) ) );
    }
    else
    if ( "licence_check" == name || "licence_draft_record" == name )
    {
        S::AddProperty( schema, "packId", PackId() );
        S::AddProperty( schema, "sourcePath", RootedPath( "A rooted path <rootId>:<relative> in a source or staging root" ) );
        if ( "licence_draft_record" == name )
        {
            S::AddProperty( schema, "storeId", S::String( 1, 64, "An online store whose item gives the product and licence names" ) );
            S::AddProperty( schema, "itemId", S::String( 1, 128 ) );
        }
    }
    else
    if ( "convert_plan" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "assets", Globs() );
        S::AddProperty( schema, "cookTargets", CookTargets() );
        S::AddProperty( schema, "reimport", S::Boolean( "Ignore the cache", true, false ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "convert_pack" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "assets", Globs() );
        S::AddProperty( schema, "cookTargets", CookTargets() );
        S::AddProperty( schema, "profiles", Profiles() );
        S::AddProperty( schema, "force", S::Boolean( "Cook assets whose validation has errors", true, false ) );
        S::AddProperty( schema, "reimport", S::Boolean( "Ignore the cache", true, false ) );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "convert_file" == name )
    {
        S::AddProperty( schema, "sourcePath", RootedPath( "A rooted path of a file in a source or staging root" ), true );
        S::AddProperty( schema, "importer", S::String( 1, 64 ) );
        S::AddProperty( schema, "licenceRecordId", S::String( 1, 128, "The id of an existing licence record" ), true );
        S::AddProperty( schema, "cookTargets", CookTargets() );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "cook_pack" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "targets", CookTargets() );
        S::AddProperty( schema, "profiles", Profiles() );
        S::AddProperty( schema, "assets", Globs() );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "sync_plan" == name )
    {
        S::AddProperty( schema, "storeId", S::String( 1, 64 ), true );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "sync_status" == name )
    {
        S::AddProperty( schema, "jobId", S::String( 1, 64 ) );
        S::AddProperty( schema, "storeId", S::String( 1, 64 ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "sync_marks" == name )
    {
        S::AddProperty( schema, "storeId", S::String( 1, 64 ), true );
        AddPaging( schema, 100 );
    }
    else
    if ( "settings_get" == name )
    {
        S::AddProperty( schema, "group", S::String( 1, 64, "Only the settings of this group (Reprocessing, Downloads, Service)" ) );
        S::AddProperty( schema, "key", S::String( 1, 128, "Only this setting, by its key (reprocess.maxConcurrentJobs)" ) );
    }
    else
    if ( "validate_pack" == name )
    {
        CORE::CDataNode validator = S::Object();
        S::AddProperty( validator, "name", S::String( 1, 64 ), true );
        S::AddProperty( validator, "settings", LooseObject( "The settings of the validator" ) );
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "assets", Globs() );
        S::AddProperty( schema, "validators", S::Array( validator, 0, 16, "Replace the validators of the manifest for this run" ) );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "compare_routes" == name )
    {
        CORE::CDataNode route = S::Object();
        S::AddProperty( route, "label", S::String( 0, 32 ) );
        S::AddProperty( route, "packId", PackId(), true );
        S::AddProperty( route, "assetPath", AssetPath(), true );
        S::AddProperty( route, "stage", S::Enum( List( "intermediate", "cooked" ) ) );
        S::AddProperty( route, "profile", S::String( 1, 64 ) );
        S::AddProperty( schema, "routes", S::Array( route, 2, 4 ), true );
        S::AddProperty( schema, "tolerance", S::Number( 0.0, 0.5, "Relative tolerance for sizes" ) );
        S::AddProperty( schema, "render", S::Boolean( "Add a contact sheet per route", true, false ) );
    }
    else
    if ( "job_status" == name || "job_cancel" == name )
    {
        S::AddProperty( schema, "jobId", S::String( 1, 64 ), true );
        if ( "job_cancel" == name )
            S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "job_result" == name )
    {
        S::AddProperty( schema, "jobId", S::String( 1, 64 ), true );
        S::AddProperty( schema, "section", S::Enum( List( "summary", "failures", "approximations", "assets" ) ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "job_list" == name )
    {
        S::AddProperty( schema, "state", S::Enum( List( "queued", "working", "completed", "failed", "cancelled", "interrupted" ) ) );
        S::AddProperty( schema, "kind", S::String( 1, 64 ) );
        S::AddProperty( schema, "packId", PackId() );
        AddPaging( schema, 100 );
    }
    else
    if ( "render_sheet" == name )
    {
        CORE::CDataNode target = S::Object();
        S::AddProperty( target, "packId", PackId() );
        S::AddProperty( target, "assetPath", AssetPath() );
        S::AddProperty( target, "stage", S::Enum( List( "source", "intermediate", "cooked" ) ) );
        S::AddProperty( target, "profile", S::String( 1, 64 ) );
        S::AddProperty( target, "storeAssetId", S::String( 1, 128 ) );
        S::AddProperty( schema, "targets", S::Array( target, 1, 4 ), true );
        S::AddProperty( schema, "tile", S::Integer( 128, 512, "Tile size in pixels" ) );
        S::AddProperty( schema, "cookTarget", S::String( 1, 32, "The cook target whose engine draws the sheets (ogre, ogrenext); the stage cooked follows it, the other stages default to the previewTarget setting of the renderer" ) );
    }
    else
    if ( "manifest_propose" == name )
    {
        S::AddProperty( schema, "sourcePath", RootedPath( "A rooted path of a folder or archive in a source or staging root" ), true );
        S::AddProperty( schema, "packId", PackId() );
        S::AddProperty( schema, "store", S::String( 0, 64 ) );
        S::AddProperty( schema, "title", S::String( 0, 200 ) );
    }
    else
    if ( "manifest_create" == name )
    {
        S::AddProperty( schema, "target", RootedPath( "Where the new manifest goes: a rooted path in a manifests root that does not exist" ), true );
        S::AddProperty( schema, "manifest", LooseObject( "The manifest" ), true );
        AddWrite( schema );
    }
    else
    if ( "manifest_edit" == name )
    {
        CORE::CDataNode operation = S::Object();
        S::AddProperty( operation, "op", S::Enum( List( "set", "remove", "append" ) ), true );
        S::AddProperty( operation, "path", S::String( 1, 512, "A JSON pointer into the manifest" ), true );
        S::AddProperty( operation, "value", AnyValue( "The value for set and append" ) );
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "operations", S::Array( operation, 1, 64 ), true );
        AddWrite( schema );
    }
    else
    if ( "override_write" == name || "override_remove" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "assetPath", AssetPath(), true );
        if ( "override_write" == name )
            S::AddProperty( schema, "settings", LooseObject( "The import settings of the asset" ), true );
        AddWrite( schema );
    }
    else
    if ( "rigedit_write" == name || "rigedit_remove" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "assetPath", AssetPath(), true );
        if ( "rigedit_write" == name )
            S::AddProperty( schema, "document", LooseObject( "The rig edit document: format gucef.rigedit, version, asset, base, operations, weightSets" ), true );
        AddWrite( schema );
    }
    else
    if ( "material_map_suggest" == name )
    {
        S::AddProperty( schema, "packId", PackId(), true );
        S::AddProperty( schema, "shaderName", S::String( 1, 128 ) );
        S::AddProperty( schema, "assets", Globs() );
        S::AddProperty( schema, "withTextures", S::Boolean( "Add sheets of the slot textures where the licence and the service allow", true, false ) );
    }
    else
    if ( "store_search" == name )
    {
        return StoreSearchInput( vocabulary );
    }
    else
    if ( "store_asset" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128 ), true );
    }
    else
    if ( "store_pack" == name )
    {
        S::AddProperty( schema, "storePackId", S::String( 1, 128 ), true );
    }
    else
    if ( "store_licence" == name )
    {
        S::AddProperty( schema, "licenceId", S::String( 1, 128 ) );
        S::AddProperty( schema, "storePackId", S::String( 1, 128 ) );
    }
    else
    if ( "store_vocabulary" == name )
    {
        S::AddProperty( schema, "axis", S::Enum( List( "kind", "category", "theme", "style" ) ) );
    }
    else
    if ( "upload_list" == name )
    {
        S::AddProperty( schema, "path", RootedPath( "<root>:<folder>" ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "store_saved_searches" == name || "transfer_queue" == name )
    {
        if ( "transfer_queue" == name )
            S::AddProperty( schema, "state", S::Enum( List( "queued", "running", "paused", "finishing", "done", "failed", "cancelled" ) ) );
        AddPaging( schema, 100 );
    }
    else
    if ( "store_unclassified" == name )
    {
        S::AddProperty( schema, "level", S::Enum( List( "pack", "asset" ) ), true );
        S::AddProperty( schema, "kind", S::String( 1, 64 ) );
        S::AddProperty( schema, "storePackId", S::String( 1, 128 ) );
        AddPaging( schema, 50 );
    }
    else
    if ( "store_save_search" == name )
    {
        S::AddProperty( schema, "name", S::String( 1, 128 ), true );
        S::AddProperty( schema, "query", StoreSearchInput( vocabulary ), true );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "store_delete_search" == name )
    {
        S::AddProperty( schema, "searchId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "store_classify" == name )
    {
        CORE::CDataNode item = S::Object();
        S::AddProperty( item, "storeAssetId", S::String( 1, 128 ) );
        S::AddProperty( item, "storePackId", S::String( 1, 128 ) );
        S::AddProperty( item, "categoryId", S::String( 1, 256 ) );
        S::AddProperty( item, "themes", S::StringList( 16, 64 ) );
        S::AddProperty( item, "artStyle", S::String( 1, 64 ) );
        S::AddProperty( schema, "items", S::Array( item, 1, 200 ), true );
        AddWrite( schema );
    }
    else
    if ( "store_edit_rules" == name )
    {
        CORE::CDataNode operation = S::Object();
        S::AddProperty( operation, "op", S::Enum( List( "upsert", "remove" ) ), true );
        S::AddProperty( operation, "table", S::Enum( List( "category_rules", "category_map" ) ), true );
        S::AddProperty( operation, "key", S::String( 1, 256, "category_rules: the rule id; category_map: <sourceId>/<store category>" ), true );
        S::AddProperty( operation, "value", LooseObject( "category_rules: matchOn, pattern, categoryId, kind, themes, artStyles; category_map: categoryId, theme, kind" ) );
        S::AddProperty( schema, "operations", S::Array( operation, 1, 64 ), true );
        AddWrite( schema );
    }
    else
    if ( "store_reclassify" == name )
    {
        S::AddProperty( schema, "storePackIds", S::StringList( 1000, 128 ) );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "store_ingest" == name )
    {
        S::AddProperty( schema, "path", RootedPath( "A rooted path of a pack folder or archive in a source or staging root" ), true );
        S::AddProperty( schema, "keep", S::Enum( List( "original", "converted", "both" ) ), true );
        S::AddProperty( schema, "locationId", S::String( 1, 128 ) );
        S::AddProperty( schema, "duplicatePolicy", S::Enum( List( "skip", "keep" ) ) );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "store_ingest_resume" == name )
    {
        S::AddProperty( schema, "ingestId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "online_library" == name )
    {
        S::AddProperty( schema, "storeId", S::String( 1, 64 ), true );
        S::AddProperty( schema, "text", S::String( 0, 200 ) );
        S::AddProperty( schema, "listingType", S::String( 1, 64 ) );
        S::AddProperty( schema, "formatGroup", S::String( 1, 64 ) );
        S::AddProperty( schema, "sort", S::String( 1, 32 ) );
        AddPaging( schema, 50 );
    }
    else
    if ( "online_item" == name )
    {
        S::AddProperty( schema, "storeId", S::String( 1, 64 ), true );
        S::AddProperty( schema, "itemId", S::String( 1, 128 ), true );
    }
    else
    if ( "reprocess_plan" == name || "pack_regenerate_target" == name || "pack_regenerate_intermediate" == name || "asset_regenerate_target" == name ||
         "asset_regenerate_intermediate" == name || "pack_redownload_original" == name || "pack_reprocess" == name || "reprocess_rollback" == name )
    {
        AddReprocessInput( schema, name );
    }
    else
    if ( "changes_list" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128, "Only the changes of this asset" ) );
    }
    else
    if ( "changes_discard" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128, "The asset whose changes go" ), true );
        S::AddProperty( schema, "entries", S::StringList( 256, 1024, "Only these (intermediate/<path>, target/<targetId>/<path>)" ) );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "revision_publish" == name )
    {
        CORE::CDataNode file = S::Object();
        S::AddProperty( file, "kind", S::String( 1, 64, "rig-edit, rig-mapping, clip, conversion-override, texture-replacement, ..." ), true );
        S::AddProperty( file, "relativePath", S::String( 1, 512, "Below the place of the asset in its tier" ), true );
        S::AddProperty( file, "targetId", S::String( 1, 64, "The engine target of an overlay of a cooked file; none: intermediate" ) );
        S::AddProperty( file, "removes", S::Boolean( "Removes the file of the current revision", true, false ) );
        S::AddProperty( file, "cookerId", S::String( 1, 128 ) );
        S::AddProperty( file, "cookerVersion", S::Integer( 0, 2147483647 ) );
        S::AddProperty( file, "baseDigest", S::String( 64, 64, "SHA-256 of the cooked file it replaces" ) );
        CORE::CDataNode asset = S::Object();
        S::AddProperty( asset, "storeAssetId", S::String( 1, 128 ), true );
        S::AddProperty( asset, "baseRevision", S::Integer( 0, 2147483647, "The current revision it is based on (asset_history)" ), true );
        S::AddProperty( asset, "files", S::Array( file, 1, 256, "All adjustment files of the new revision" ), true );
        S::AddProperty( schema, "storePackId", StorePackId(), true );
        S::AddProperty( schema, "notes", S::String( 1, 4000, "What changed and why; required" ), true );
        S::AddProperty( schema, "sourceRooted", RootedPath( "A folder below a writable root: intermediate/<relativePath>, target/<targetId>/<relativePath>" ), true );
        S::AddProperty( schema, "assets", S::Array( asset, 1, 64 ), true );
        AddWrite( schema );
    }
    else
    if ( "asset_history" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128 ), true );
        AddPaging( schema, 50 );
    }
    else
    if ( "revision_get" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "revision", S::Integer( 0, 2147483647 ), true );
        S::AddProperty( schema, "entry", S::String( 1, 1024, "A file of the revision (intermediate/<path>, target/<targetId>/<path>): gives a part of its content" ) );
        S::AddProperty( schema, "offset", S::Integer( 0, 2147483647, "The first byte of the part" ) );
        S::AddProperty( schema, "length", S::Integer( 1, 65536, "The bytes of the part; default what fits the result" ) );
    }
    else
    if ( "revision_make_current" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "revision", S::Integer( 0, 2147483647, "The revision to make current; 0: the plain conversion" ), true );
        S::AddProperty( schema, "baseRevision", S::Integer( 0, 2147483647, "The current revision (asset_history); default: current" ) );
        S::AddProperty( schema, "notes", S::String( 1, 4000, "Why; required" ), true );
        AddWrite( schema );
    }
    else
    if ( "harvest_clips" == name || "location_verify" == name )
    {
        if ( "location_verify" == name )
            S::AddProperty( schema, "locationId", S::String( 1, 128, "A storage location (store_locations)" ), true );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "harvest_decide" == name )
    {
        S::AddProperty( schema, "candidateId", S::String( 1, 128, "A clip candidate of harvest_templates" ), true );
        S::AddProperty( schema, "decision", S::Enum( List( "accept", "reject", "tag", "reset" ) ), true );
        S::AddProperty( schema, "tags", S::StringList( 16, 64, "Tags of the clip (accept, tag)" ) );
        S::AddProperty( schema, "source", S::Integer( 0, 1000, "The source of the candidate to bake (accept); default the best" ) );
        S::AddProperty( schema, "threshold", S::Number( 0.0, 1.0, "The least share of mapped bones (accept); default 0.8" ) );
        AddWrite( schema );
    }
    else
    if ( "online_import" == name )
    {
        S::AddProperty( schema, "storeId", S::String( 1, 64 ), true );
        S::AddProperty( schema, "itemId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "formatId", S::String( 1, 64, "A format of the item (online_item)" ), true );
        S::AddProperty( schema, "convert", S::Boolean( "Convert the pack after the ingest", true, true ) );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "local_upload" == name )
    {
        S::AddProperty( schema, "path", RootedPath( "<upload root>:<file or folder>" ), true );
        S::AddProperty( schema, "name", S::String( 1, 200, "Title of the pack; a pack.json title wins" ), true );
        S::AddProperty( schema, "waitMs", WaitMs() );
        S::AddProperty( schema, "requestKey", RequestKey() );
    }
    else
    if ( "pack_metadata_set" == name )
    {
        S::AddProperty( schema, "storePackId", StorePackId(), true );
        S::AddProperty( schema, "expectedRevision", S::Integer( 0, 2147483647, "The catalogueRevision the pack was read at (store_pack)" ), true );
        S::AddProperty( schema, "title", S::String( 1, 200 ) );
        S::AddProperty( schema, "description", S::String( 0, 20000 ) );
        S::AddProperty( schema, "sourceTags", S::StringList( 64, 64, "All tags of the pack (replaces them)" ) );
        AddWrite( schema );
    }
    else
    if ( "asset_tags_set" == name )
    {
        S::AddProperty( schema, "storeAssetId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "add", S::StringList( 64, 64, "Tags to add" ) );
        S::AddProperty( schema, "remove", S::StringList( 64, 64, "Tags to remove" ) );
        AddWrite( schema );
    }
    else
    if ( "location_relocate" == name )
    {
        S::AddProperty( schema, "locationId", S::String( 1, 128 ), true );
        S::AddProperty( schema, "newRoot", S::String( 1, 1024, "The new root of the location, a VFS path" ), true );
        AddWrite( schema );
    }
    else
    if ( "pack_remove" == name )
    {
        S::AddProperty( schema, "storePackId", StorePackId(), true );
        S::AddProperty( schema, "deleteFiles", S::Boolean( "Also delete the files and revisions of the pack", true, false ) );
        AddWrite( schema );
    }
    else
    if ( "harvest_templates" == name )
    {
        S::AddProperty( schema, "templateId", S::String( 1, 64, "Only this template, with its candidates" ) );
        S::AddProperty( schema, "summary", S::Boolean( "The templates without their candidates (counts only)", true, false ) );
    }
    // store_locations and online_stores take no arguments
    return schema;
}

/*-------------------------------------------------------------------------*/

CORE::CDataNode
CAssetToolCatalogue::BuildOutputSchema( const CORE::CString& name )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    const bool local = CAssetToolsProfile::IsLocal( CAssetToolsProfile::FindProfileOf( name ) );
    if ( ( GUCEF_NULL != entry && FAMILY_JOB_START == entry->family ) || "job_status" == name || "job_cancel" == name )
        return local ? LocalJobSchema() : BuildJobSchema();
    if ( GUCEF_NULL != entry && FAMILY_PACK_PROJECT == entry->family )
    {
        CORE::CDataNode project;
        if ( CAssetPackProjectTool::BuildToolOutputSchema( name, project ) )
            return project;
    }
    if ( GUCEF_NULL != entry && ( FAMILY_PIPELINE_CHANGE == entry->family || FAMILY_CATALOG_WRITE == entry->family ) )
        return WriteOutput();
    if ( "store_classify" == name || "store_edit_rules" == name || "revision_publish" == name || "revision_make_current" == name ||
         "changes_discard" == name )
        return WriteOutput();
    if ( "asset_history" == name || "changes_list" == name )
        return ListOutput( "A page of entries" );
    if ( "upload_list" == name )
        return local ? LooseObject( "items, nextCursor" ) : ListOutput( "A page of entries" );
    if ( "pack_list" == name || "pack_assets" == name || "pack_activity" == name || "pack_cook_outputs" == name ||
         "job_list" == name || "store_search" == name || "store_saved_searches" == name || "store_unclassified" == name ||
         "store_locations" == name || "online_stores" == name || "online_library" == name || "transfer_queue" == name ||
         "sync_marks" == name )
        return ListOutput( "A page of entries" );
    if ( "job_result" == name )
    {
        CORE::CDataNode schema = LooseObject( "The summary or a page of a section" );
        S::AddProperty( schema, "job", local ? LocalJobSchema() : BuildJobSchema(), true );
        S::AddProperty( schema, "section", S::String(), true );
        return schema;
    }
    if ( "render_sheet" == name )
    {
        CORE::CDataNode schema = LooseObject( "Per target the sheet, or why there is none" );
        S::AddProperty( schema, "targets", S::Array( LooseObject( "A target" ) ), true );
        S::AddProperty( schema, "supported", S::Boolean(), true );
        return schema;
    }
    if ( "pack_get" == name || "asset_report" == name || "asset_explain_reimport" == name )
    {
        CORE::CDataNode schema = LooseObject( "The pack or asset" );
        S::AddProperty( schema, "packId", S::String(), true );
        return schema;
    }
    if ( "settings_get" == name )
    {
        CORE::CDataNode schema = LooseObject( "The settings" );
        S::AddProperty( schema, "settings", S::Array( LooseObject( "A setting" ) ), true );
        S::AddProperty( schema, "changesAllowed", S::Boolean(), true );
        return schema;
    }
    if ( "reprocess_plan" == name )
    {
        CORE::CDataNode schema = LooseObject( "The plan of the reprocessing" );
        S::AddProperty( schema, "packId", S::String(), true );
        S::AddProperty( schema, "wouldRun", S::Boolean(), true );
        S::AddProperty( schema, "refusals", S::Array( S::String() ), true );
        S::AddProperty( schema, "summary", S::String() );
        return schema;
    }
    if ( "convert_plan" == name )
    {
        CORE::CDataNode schema = LooseObject( "The plan" );
        S::AddProperty( schema, "packId", S::String(), true );
        S::AddProperty( schema, "counts", LooseObject( "Assets per planned action" ), true );
        return schema;
    }
    if ( "compare_routes" == name )
    {
        CORE::CDataNode schema = LooseObject( "The routes and their differences" );
        S::AddProperty( schema, "routes", S::Array( LooseObject( "A route" ) ), true );
        return schema;
    }
    return LooseObject( "The result" );
}

/*-------------------------------------------------------------------------*/

bool
CAssetToolCatalogue::BuildDescriptor( const CORE::CString& name, const CAssetVocabularyInfo* vocabulary, COM::CMcpToolDescriptor& descriptor )
{GUCEF_TRACE;

    const SEntry* entry = Find( name );
    if ( GUCEF_NULL == entry )
        return false;
    descriptor = COM::CMcpToolDescriptor();
    descriptor.name = entry->name;
    descriptor.title = entry->title;
    descriptor.description = entry->description;
    if ( FAMILY_JOB_START == entry->family )
    {
        // a tool of a profile for local models keeps its description within the budget of those profiles
        const bool local = CAssetToolsProfile::IsLocal( CAssetToolsProfile::FindProfileOf( name ) );
        descriptor.description += local ? ShortJobNote : JobNote;
    }
    descriptor.effect = entry->effect;
    descriptor.idempotent = entry->idempotent;
    descriptor.openWorld = entry->openWorld;
    descriptor.inputSchema = BuildInputSchema( name, vocabulary );
    descriptor.outputSchema = BuildOutputSchema( name );
    descriptor.hasOutputSchema = true;
    descriptor.secretArguments.insert( "changeToken" );
    // the compact list of a local profile: what a small model rarely needs is taken but not listed
    descriptor.compactOmitArguments.insert( "requestKey" );
    descriptor.compactOmitArguments.insert( "waitMs" );
    if ( "store_search" == name )
    {
        static const char* const rare[] = { "savedSearchId", "categories", "themes", "artStyles", "sources", "sellers", "licenceClasses", "requireLicenceRestrictions",
                                            "excludeLicenceRestrictions", "formats", "triangles", "vertices", "assetBytes", "packBytes", "textureResolution",
                                            "animationSeconds", "hasLods", "hasCollision", "pbrRoles", "unclassified", "fileExtensions", "filePatternsOn",
                                            "fileBytes", "fileRoles", "fileDigests", "withFacets" };
        for ( UInt32 i=0; i<(UInt32) ( sizeof( rare ) / sizeof( rare[ 0 ] ) ); ++i )
            descriptor.compactOmitArguments.insert( rare[ i ] );
    }
    if ( CAssetPackProjectOperations::IsKnown( name ) )
    {
        static const char* const rare[] = { "planned", "output", "threads", "release", "locked", "limit" };
        for ( UInt32 i=0; i<(UInt32) ( sizeof( rare ) / sizeof( rare[ 0 ] ) ); ++i )
            descriptor.compactOmitArguments.insert( rare[ i ] );
        if ( CAssetPackProjectOperations::Build == name || CAssetPackProjectOperations::Plan == name )
        {
            // a part of a build: for one item or step
            descriptor.compactOmitArguments.insert( "items" );
            descriptor.compactOmitArguments.insert( "steps" );
        }
        if ( CAssetPackProjectOperations::ItemsEdit == name )
        {
            // for files that were made outside of the project, folders in part and steps before there is a workflow
            descriptor.compactOmitArguments.insert( "operations.without" );
            descriptor.compactOmitArguments.insert( "operations.originalMount" );
            descriptor.compactOmitArguments.insert( "operations.originalPath" );
            descriptor.compactOmitArguments.insert( "operations.operation" );
        }
    }
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETSTORE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
