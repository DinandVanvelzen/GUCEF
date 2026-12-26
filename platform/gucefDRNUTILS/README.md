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

## Machinery and receive rate of the links

`CRemoteServiceHost` and `CRemoteServiceConnection` choose the machinery of their DRN links (`latency`, `balanced`, `throughput`, or a preset) with sections of the form of `DRN::CDRNPlanSettings`:

| setting | of | default |
|---|---|---|
| `plan` | host settings | `throughput`: the host has one node, so this applies to every client link, control and bulk alike |
| `plan` | connection settings, the control channel | `balanced` when there are bulk channels, else `throughput`, as the control channel then carries the files too |
| `bulkPlan` | connection settings, the bulk channels | `throughput` |
| `receiveBytesPerSecond` | host settings | 0: the receive limits of the default security policy. Else the limits are derived from this rate |

```json
{ "plan": { "machinery": "throughput" }, "receiveBytesPerSecond": 209715200 }
```

An unknown machinery or preset is refused at the start, with the name in the reason. The two ends may choose different machineries. The receive limits are part of the security policy that both ends compare: a
device takes the policy of the host when it pairs, so a device paired before a change of `receiveBytesPerSecond` is refused ("the security policies differ") until it pairs again.

The links of a remote service are `tcp://` links: the transport acknowledges and retransmits, and the machinery changes nothing on them.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefCOMCORE, gucefCOM, gucefWEB, gucefDRN, gucefAUTH, gucefVFS.
- Used by: AssetStoreService, GUPPatchingService, Launcher, gucefASSETSTORE, gucefDRNUTILSGUI, gucefLabLink, gucefPRODMAN, gucefPRODMANGUI; also test applications such as GUPPatchingService_TestApp, Launcher_TestApp, gucefASSETSTORE_TestApp.
