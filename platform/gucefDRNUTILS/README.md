# gucefDRNUTILS

The remote service kit: remote view and control of job schedulers and the task manager over RPC and DRN published tables, with device pairing, a device registry, access rules, idempotent commands and share mounts.

## Main classes

`CRemoteServiceHost`, `CRemoteServiceConnection`; `CSchedulerHost` / `CSchedulerClient`; `CTaskManagerHost` / `CTaskManagerClient`; `CDevicePairingHost` / `CDevicePairingClient`, `CDeviceRegistry`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, gucefVFS.
- Used by: AssetStoreService, GUPPatchingService, Launcher, gucefASSETSTORE, gucefDRNUTILSGUI, gucefLabLink, gucefPRODMAN, gucefPRODMANGUI; also test applications such as GUPPatchingService_TestApp, Launcher_TestApp, gucefASSETSTORE_TestApp.
