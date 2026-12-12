Local patches of aws-cpp-sdk-core in GUCEF
==========================================

The vendored aws-cpp-sdk-core (1.10.51) differs from upstream in this place, marked with two `DV edit` comments. The same
edit is in the export headers of aws-cpp-sdk-s3, -sns, -sqs and -secretsmanager (see their `LOCAL_PATCHES.md`).

1. **Exported API on GCC and Clang** (`include/aws/core/Core_EXPORTS.h`, the branch for builds without Windows DLL
   semantics): upstream defines `AWS_CORE_API` empty there and relies on the default symbol visibility. GUCEF compiles
   with `-fvisibility=hidden`, which left the shared library without exported symbols, so other modules could not link
   it. Two changes:
   - `#pragma GCC visibility push(default)` (GCC and Clang). The classes of the library carry the API macro on their
     members only, which leaves their vtables and typeinfo hidden; the pragma gives them default visibility. The header
     has no matching `pop`, so the default visibility holds for the rest of every translation unit that includes it.
     Marker: `// DV edit: upstream builds with default symbol visibility. Our builds hide symbols by default and the classes of the`
   - `AWS_CORE_API` is `__attribute__((visibility("default")))` with GCC 4 or later (empty otherwise).
     Marker: `// DV edit: our builds hide symbols by default (-fvisibility=hidden) and upstream expects the default visibility on`

   The Windows `dllexport`/`dllimport` definitions are those of upstream.

Users: `plugins/SHARED/pluginglueAWSSDK`, `plugins/PUBSUB/pubsubpluginAWSSNS`, `plugins/PUBSUB/pubsubpluginAWSSQS`,
`plugins/VFS/vfspluginAWSS3`.
