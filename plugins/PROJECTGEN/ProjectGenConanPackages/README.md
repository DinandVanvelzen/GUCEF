# ProjectGenConanPackages

ProjectGen package provider for Conan 2 remotes.

## Main classes

`CConanPackageProvider`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, ProjectGen.
- Loaded at run time through the plugin system by the application that wants it; modules that declare a dependency on it: the test application(s) ProjectGen_TestApp.
