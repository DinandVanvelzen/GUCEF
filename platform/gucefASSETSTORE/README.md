# gucefASSETSTORE

Online asset stores and the primary asset store: the catalogue of asset packs and assets in a database, downloads and ingest, content analysis and classification, licences, revisions and adjustments, conversion records and the tools (also for agents) that query and change the catalogue.

## Main classes

`CAssetCatalogue`, `CAssetCatalogueCuration`; `CAssetIngestJob`; `CAssetContentAnalyzerRegistry`; `CAssetRevision`, `CAssetRevisionMaterializer`; the `CAsset...Tool` classes. The module does not convert files itself: conversion is a hook that a consumer provides.

`CAssetPackProjectOperations`, `CAssetPackProjectToolSchemas`, `CAssetPackProjectTool` and `CAssetPackProjectPrompt` are the operations on pack
projects as tools. The names and the schemas are those of AssetConverterLib, which this module cannot use; a test of AssetStoreConverterHook
compares them. The operations run in the converter hook of the consumer.

- The reads are in the tool group `read`, the changes in `author` and the builds in `convert`. The profile `full` has all of
  them; the profile `product` has the ones to link and build, with the tools to find assets and follow jobs. The profile `workflow` has those of
  `product` without `packproject_get` and `packproject_publish`, so that its tool list stays within its budget.
- A change is previewed first; an apply needs the revision of the preview. `packproject_build`, `packproject_verify` and `packproject_publish` are jobs for
  `job_status`, `job_result` and `job_cancel`. A job goes on when its client disconnects and is found again by its id. It ends with the program
  that has the tools.
- Resources: `assettools://packprojects/{+project}` and `assettools://packprojects/{+project}/records/{+record}`, with rooted paths. The prompt
  `fill-pack-project` leads from the open items to a build.
- No tool takes, gives or lists a key. Keys are named.
- `CAssetStoreServiceHost` lets every paired device read projects. Changes and builds are for the owner role and the machine role.
- `packproject_receive` is the store side of a publication of a client whose project is on another machine: a job for the same roles, not a tool.
  The files come as an upload, and the host names the folder of the content and the publishing device. The list of the files is a file of the
  upload too, so a publication has no limit of its own to their number.
- The files of a published project (area `projects`) have the restrictions of its `licence.json`. Without a readable one they are for the owner role only.

## Remote service

`CRemoteAssetStoreServiceSettings` has `plan` and `bulkPlan` for the links of the client; the files go over the bulk channel when there is one (README of gucefDRNUTILS).

## Search

`CAssetSearchQuery` asks for assets, packs or files (`resultKind`), run by `CAssetSearchEngine`, over the remote service, in saved
searches and by the tool `store_search`. A search for files gives `CAssetSearchResultPage::files`.

- One result per file of a pack. A file that several assets have appears once, under the one with the highest score and of those the
  lowest asset id.
- The filters on assets and packs apply to the asset and the pack of a file. The file filters are name patterns (the rules of
  `CVFS::FilterValidation`, on the name or on the whole path; any of them), extensions, least and most size, roles and digests; they
  are refused on another result kind.
- Sorts: `relevance` (the name when there are no words), `name`, `path` and `size` (largest first). Pages have at most 1000 files and
  reach the first 100000. The total is exact up to 4000000 file rows; past that `totalIsLowerBound` is set.
- The search reads the assets and packs as a search for assets does, then `asset_files`. Asset and pack filters narrow what is read of
  the files; on vfstables a filter on the file alone reads every file row.
- `CAssetFileFilter`, `CAssetFileScan` and `CIAssetFileVisitor` read `asset_files` by packs, assets, a directory and patterns for any
  caller.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH, gucefDRN, gucefDRNUTILS.
- Used by: AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT; also test applications such as AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
