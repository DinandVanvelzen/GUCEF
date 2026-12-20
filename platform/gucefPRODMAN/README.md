# gucefPRODMAN

Product management for launchers and updaters: the product catalogue, installs and updates, launching, store integrations and entitlements, news content and pushing releases to a fleet of machines.

## Main classes

`CProductManager`, `CProductCatalogue`, `CProductLauncher`; `CUpdateCoordinator`, `CDownloadsManager`; `CStoreIntegrationRegistry`, `CEntitlementProviderRegistry`; `CContentPack`, `CContentSelector`; `CFleetCoordinator`, `CFleetHubService`, `CFleetNodeService`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefPATCHER, gucefVFS, gucefDRN, gucefAUTH, gucefDRNUTILS.
- Used by: GUPPatchingService, Launcher, PatchSetGenerator, gucefLabLink, gucefPRODMANAPP, gucefPRODMANGUI, prodmanpluginEPIC, prodmanpluginSTEAM; also test applications such as GUPPatchingService_TestApp, Launcher_TestApp, gucefLabLink_TestApp.
