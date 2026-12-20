# ProjectGenRpmPackages

ProjectGen package provider for RPM package feeds; packages are unpacked into the repository, nothing is installed on the system.

## Main classes

`CRpmPackageProvider`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, ProjectGen.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) ProjectGen_TestApp.
