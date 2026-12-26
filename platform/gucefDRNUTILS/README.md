# gucefDRNUTILS

The remote service kit: remote view and control of job schedulers and the task manager over RPC and DRN published tables, with device pairing, a device registry, access rules, idempotent commands and share mounts. Also a check that the members of a DRN session agree on a set of values.

## Main classes

`CRemoteServiceHost`, `CRemoteServiceConnection`; `CSchedulerHost` / `CSchedulerClient`; `CTaskManagerHost` / `CTaskManagerClient`; `CDevicePairingHost` / `CDevicePairingClient`, `CDeviceRegistry`; `CSessionAgreement`.

## Agreement of a session

`CSessionAgreement` tells whether all members of a DRN session have the same values for a set of keys, such as the version of the program, the settings and the hashes of the data, and names what differs. Every member publishes its values as a data grid of its own; those of the sequencer are the reference. It works in both topologies, before something starts and for a member that joins later.

```cpp
CSessionAgreement agreement;
agreement.SetValue( "version", version );
agreement.SetValue( "settings", settingsDigest );
agreement.Publish();
agreement.Open( session, "myapp.start" );

// once per frame
agreement.Update();
if ( agreement.IsAgreed() )
    settings.contentId = agreement.GetDigest();     // CDRNLockstepSettings: refuses who changes in between
else
    show( agreement.DescribeDifferences( peerId ) );
```

A member is `WAITING` until all of its values are there; how long to wait is for the application to decide. The values are what a member says of itself: the check finds mistakes, not lies.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, gucefVFS.
- Used by: AssetStoreService, GUPPatchingService, Launcher, gucefASSETSTORE, gucefDRNUTILSGUI, gucefLabLink, gucefPRODMAN, gucefPRODMANGUI; also test applications such as GUPPatchingService_TestApp, Launcher_TestApp, gucefASSETSTORE_TestApp.
