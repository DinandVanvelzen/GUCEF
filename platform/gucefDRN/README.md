# gucefDRN

Data replication networking: nodes, sessions and links over pluggable channels, with authentication and encryption, replicated data grids and data streams, bulk file transfers, published tables, namespaces and ban lists.

## Main classes

`CDRNNode`, `CDRNSession`, `CDRNPeerLink`, `CDRNConnector`; `CDRNDataGrid`, `CDRNDataStream`; `CDRNBulkTransferManager`; `CDRNPublishedTable`; `CIDRNChannel`, `CIDRNAuthenticator`, `CDRNBanList`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB.
- Used by: AssetStoreService, GUPPatchingService, Launcher, PatchSetGenerator, drnchannelpluginEOSP2P, gucefASSETSTORE, gucefDRNUTILS, gucefDRNUTILSGUI and 11 more; also test applications such as GUPPatchingService_TestApp, Launcher_TestApp, gucefASSETSTORE_TestApp.
