# ProjectGen

The project generator library: gathers module information (`ModuleInfo.xml`) from directory trees, resolves packages and writes CMake, premake, Android, Gradle, Conan, CI and installer files. Package providers and preprocessors are plugins (`plugins/PROJECTGEN`); the format is described in `tools/ProjectGenerator/README.md`.

## Main classes

`CDirCrawlingProjectInfoGatherer`, `CModuleInfo`, `CProjectInfo`, `CIProjectGenerator` implementations, `CPackageManager`, `CScratchGeneration`.

## Dependencies and users

- Built as: shared library.
- Depends on: gucefMT, gucefCORE, gucefVFS.
- Used by: ProjectGenCargoPackages, ProjectGenConanPackages, ProjectGenDebianPackages, ProjectGenDependsFilter, ProjectGenMavenPackages, ProjectGenNuGetPackages, ProjectGenRpmPackages, ProjectGenVSImporter and 2 more; also the test application(s) ProjectGen_TestApp, gupProjectGeneratorSvc_TestApp.
