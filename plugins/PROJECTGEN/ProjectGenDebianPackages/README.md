# ProjectGenDebianPackages

ProjectGen package provider for Debian package feeds; packages are unpacked into the repository, nothing is installed on the system.

## Main classes

`CDebianPackageProvider`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, ProjectGen.
- Loaded at run time through the plugin system by the application that wants it.
