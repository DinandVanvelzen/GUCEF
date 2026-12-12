Local patches of aws-cpp-sdk-secretsmanager in GUCEF
====================================================

The vendored aws-cpp-sdk-secretsmanager (1.10.51) differs from upstream in this place, marked with two `DV edit`
comments. It is the edit of aws-cpp-sdk-core (see `dependencies/aws-cpp-sdk-core/LOCAL_PATCHES.md`) applied to this
library.

1. **Exported API on GCC and Clang** (`include/aws/secretsmanager/SecretsManager_EXPORTS.h`, the branch for builds
   without Windows DLL semantics): upstream defines `AWS_SECRETSMANAGER_API` empty there and relies on the default
   symbol visibility, which GUCEF turns off with `-fvisibility=hidden`. Two changes:
   - `#pragma GCC visibility push(default)` (GCC and Clang), so the vtables and typeinfo of the classes, which carry the
     API macro on their members only, are not hidden. There is no matching `pop` in the header.
     Marker: `// DV edit: upstream builds with default symbol visibility. Our builds hide symbols by default and the classes of the`
   - `AWS_SECRETSMANAGER_API` is `__attribute__((visibility("default")))` with GCC 4 or later (empty otherwise).
     Marker: `// DV edit: our builds hide symbols by default (-fvisibility=hidden) and upstream expects the default visibility on`
