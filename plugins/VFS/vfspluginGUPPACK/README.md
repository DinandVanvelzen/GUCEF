# vfspluginGUPPACK

gucefVFS archive and archive writer for guppack packs, delta packs and layered packs. The format itself is implemented by gucefGUPPACK; the specification is `docs/GuppackFormatSpecification.md`.

## Main classes

`CGupPackArchive`, `CGupPackArchiveWriter`, `CGupPackDeltaArchive`, `CGupPackLayeredArchive`; `CGupPackMountPolicy`, which reads the trust and key settings of a mount (`guppack.requiredProfile`,
`guppack.trustAnchors`, `guppack.titleId`, `guppack.packId`, `guppack.minimumGeneration`, `guppack.keyProvider`) and adds them to
the policy that the application set for the mount path with `CGupPackPolicyRegistry` of gucefGUPPACK. Settings only add demands to such a policy. Without one they are the whole policy, so that a
signed or encrypted pack can be mounted from a configuration. A key provider is named, never given: the application registers it with `CGupPackKeyProviderRegistry`. A pack that does not open
with the key of a provider named this way is not mounted; with a provider from the policy of the application the mount works and the reads fail.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS, gucefGUPPACK.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) vfspluginGUPPACK_TestApp.
