# gucefASSETSTORE

Online asset stores and the primary asset store: the catalogue of asset packs and assets in a database, downloads and ingest, content analysis and classification, licences, revisions and adjustments, conversion records and the tools (also for agents) that query and change the catalogue.

## Main classes

`CAssetCatalogue`, `CAssetCatalogueCuration`; `CAssetIngestJob`; `CAssetContentAnalyzerRegistry`; `CAssetRevision`, `CAssetRevisionMaterializer`; the `CAsset...Tool` classes. The module does not convert files itself: conversion is a hook that a consumer provides.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefIMAGE, gucefCOMCORE, gucefCOM, gucefWEB, gucefAUTH, gucefDRN, gucefDRNUTILS.
- Used by: AssetStoreConverterHook, AssetStoreService, AssetToolsMcp, AssetWorkbench, AssetWorkbenchLib, AssetWorkbenchStageOGRE, AssetWorkbenchStageOGRENEXT; also test applications such as AssetStoreConverterHook_TestApp, AssetWorkbenchLib_TestApp, AssetWorkbenchStageConformance_TestApp.
