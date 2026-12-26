# GUCEF ProjectGenerator

A powerful, cross-platform project file generator designed for large-scale mono-repositories. ProjectGenerator is part of the GUCEF (Galaxy Unlimited Framework) ecosystem and serves as a unified build system abstraction layer.

## Overview

ProjectGenerator is an intelligent build system generator that transforms minimal XML module descriptions into comprehensive project files for multiple build systems and IDEs. Born from the necessity to manage complex mono-repositories, it automates the tedious aspects of build system maintenance while providing flexibility for various development workflows.

### Key Philosophy
- **Minimal Input, Maximum Output**: Describe your module with just a name and dependencies - let the tool figure out the rest
- **Build System Agnostic**: Generate files for multiple build systems from a single source of truth
- **Mono-Repo Optimized**: Built specifically to handle the complexities of large, multi-project repositories
- **CI/CD Ready**: Includes intelligent CI pipeline generation with change-based build triggering

## Features

### Intelligent Project Analysis
- **Automatic File Discovery**: Scans directory structures to identify source files, headers, and resources
- **License Detection**: Automatically determines project licenses from copyright headers
- **Semantic Versioning**: Integrates with semVer files when present
- **Dependency Resolution**: Simple name-based dependency references with automatic path resolution

### Multi-Target Generation
Supports **8 different output generators**:

| Generator | Description | Use Case |
|-----------|-------------|----------|
| **XML** | Project information dump | Caching, middleware integration |
| **CMake** | CMake build files | Cross-platform C++ builds |
| **Premake4** | Premake 4 project files | IDE project generation |
| **Premake5** | Premake 5 project files | IDE project generation |
| **Android Make** | Android.mk makefiles | Android NDK development |
| **Arduino CLI** | Arduino IDE projects | Microcontroller development |
| **CI Helper** | CI/CD automation files | GitHub Actions, GitLab CI |
| **Conan** | Conan 2 recipes (`conanfile.py`) per module | Binary packages of modules and plugins |

### Advanced CI/CD Integration
- **Smart Build Triggering**: Only builds targets affected by code changes
- **GitHub Actions Workflows**: Auto-generates complete CI pipelines
- **Glob Pattern Generation**: Creates file watch patterns for change detection
- **Multi-Platform Support**: Handles Windows, Linux, and cross-compilation scenarios

### Extensible Architecture
- **Preprocessor System**: Custom data manipulation before generation
- **Plugin Support**: Visual Studio project import, dependency filtering
- **Template System**: Customizable output with macro replacements
- **Caching Mechanism**: Speeds up subsequent runs with project info caching

## Module Definition (ModuleInfo.xml)

The heart of ProjectGenerator is the `ModuleInfo.xml` file that describes each module in your project. This file should be placed in the root directory of each 'module' you wish to define.

### Supported Module Types

| Module Type | Description | Generated Artifacts |
|-------------|-------------|-------------------|
| `Executable` | Applications and console programs | `.exe`, binary executables |
| `SharedLibrary` | Dynamic libraries | `.dll`, `.so`, `.dylib` |
| `StaticLibrary` | Static libraries | `.lib`, `.a` |
| `HeaderIncludeLocation` | Header-only libraries | Referenced by dependents as include path only |
| `CodeIntegrateLocation` | Source code for inclusion | Code integration into another module |
| `HeaderIntegrateLocation` | Headers for inclusion | Header integration into another module |
| `ReferenceLibrary` | .NET/C# libraries | Managed references |
| `BinaryPackage` | Pre-compiled packages | Package definitions |

### Real GUCEF Examples

#### Simple Executable (from ArchiveDiff tool)
```xml
<ModuleInfoEntry>
    <Module Name="ArchiveDiff" Type="Executable" Platform="mswin;linux" Tags="tools">
        <Dependencies>
            <Dependency Name="gucefMT" />
            <Dependency Name="gucefCORE" />
            <Dependency Name="gucefPATCHER" />
            <Dependency Name="ArchiveDiffLib" />
        </Dependencies>
        <Linker>
            <Dependency Name="gucefMT" />
            <Dependency Name="gucefCORE" />
            <Dependency Name="gucefPATCHER" />
            <Dependency Name="ArchiveDiffLib" />
        </Linker>
        <Preprocessor>
            <Define String="ARCHIVEDIFF_BUILD_MODULE" />
        </Preprocessor>
    </Module>
</ModuleInfoEntry>
```

#### Simple Header-Only Library
```xml
<ModuleInfoEntry>
    <Module Name="gucefHeaders" Type="HeaderIncludeLocation" Platform="All" Tags="platform">
    </Module>
</ModuleInfoEntry>
```

#### Advanced Multi-Platform Library (from gucefCORE)
```xml
<ModuleInfoEntries>
<ModuleInfoEntry>
    <ModuleMetaData>
        <License>APACHEv2</License>
        <SemVer>0.1.0.0</SemVer>
        <DescriptionHeadline>GUCEF module providing O/S abstraction and generic solutions</DescriptionHeadline>
        <Authors>
            <Author>Dinand Vanvelzen</Author>
        </Authors>
        <Maintainers>
            <Maintainer>Dinand Vanvelzen</Maintainer>
        </Maintainers>
    </ModuleMetaData>
    <Module Name="gucefCORE" Type="SharedLibrary" Platform="All" Tags="platform">
        <Dependencies>
            <Dependency Name="gucefMT" />
        </Dependencies>
        <Linker>
            <Dependency Name="gucefMT" />
        </Linker>
        <Preprocessor>
            <Define String="GUCEF_CORE_BUILD_MODULE" />
        </Preprocessor>
    </Module>
    <Module Platform="mswin">
        <Linker>
            <Dependency Name="Ws2_32.lib" />
            <Dependency Name="PowrProf.lib" />
        </Linker>
    </Module>  
    <Module Platform="Linux">
        <Linker>
            <Dependency Name="dl" />
            <Dependency Name="rt" />
        </Linker>
    </Module>
    <Module Platform="Android">
        <Linker>
            <Dependency Name="dl" />
        </Linker>
    </Module>
</ModuleInfoEntry>
</ModuleInfoEntries>
```

#### Application with Dependencies (from gucefPATCHERAPP)
```xml
<ModuleInfoEntry>
    <Module Name="gucefPATCHERAPP" Type="SharedLibrary" Platform="All">
        <Dependencies>
            <Dependency Name="gucefHeaders" />
            <Dependency Name="gucefMT" />
            <Dependency Name="gucefCORE" />
            <Dependency Name="gucefCOMCORE" />
            <Dependency Name="gucefCOM" />
            <Dependency Name="gucefPATCHER" />
            <Dependency Name="gucefINPUT" />
            <Dependency Name="gucefGUI" />
            <Dependency Name="gucefIMAGE" />
        </Dependencies>
        <Linker>
            <Dependency Name="gucefMT" />
            <Dependency Name="gucefCORE" />
            <Dependency Name="gucefCOMCORE" />
            <Dependency Name="gucefCOM" />
            <Dependency Name="gucefPATCHER" />
            <Dependency Name="gucefINPUT" />
            <Dependency Name="gucefGUI" />
            <Dependency Name="gucefIMAGE" />
        </Linker>
        <Preprocessor>
            <Define String="GUCEF_PATCHERAPP_BUILD_MODULE" />
        </Preprocessor>
    </Module>
</ModuleInfoEntry>
```

### Key XML Structure Elements

| Element | Description | Usage |
|---------|-------------|-------|
| `<ModuleInfoEntry>` | Root container for module definition | Single module |
| `<ModuleInfoEntries>` | Root XML node for multiple ModuleInfoEntry sections | Name is arbitrary but per XML we must have a singular root element |
| `<ModuleMetaData>` | Metadata section | License, version, authors |
| `<Module>` | Core module definition | Name, Type, Platform, Tags |
| `<Dependencies>` | Build-time dependencies | Required modules |
| `<RuntimeDependencies>` | run-time dependencies | Inclusion of plugins in output project; `Optional="true"` marks a `<RuntimeDependency>` as user-selectable in generated installers (unless also required via build/link or a non-optional runtime dependency) |
| `<Linker>` | Link-time dependencies | Libraries to link |
| `<Preprocessor>` | Compiler definitions | #define statements |
| `<Compiler>` | Compiler settings | `MinCppStandard` attribute: the minimum C++ standard the module needs (`11`, `14`, `17`, ...). Generated CMake requests it as a PUBLIC compile feature so dependents get it too; a module root fails to configure when `CMAKE_CXX_STANDARD` is below the minimum of the module and the modules it depends on. `<CompilerFlags CompilerName="G++" Flags="..."/>` children pass options to the GNU and Clang compilers, for example to pin a module to an older standard it needs at most: a `-std=` option of `G++` also becomes the `CXX_STANDARD` of the target, so it holds whatever `CMAKE_CXX_STANDARD` is |

### Module Attributes

| Attribute | Description | Values |
|-----------|-------------|--------|
| `Name` | Module identifier | Any valid identifier |
| `Type` | Module type | See supported types above |
| `Platform` | Target platforms | `All`, `mswin`, `linux`, `Android`, etc. |
| `Tags` | Classification tags | `platform`, `tools`, `app`, etc. |

### Platform Support

GUCEF ProjectGenerator supports platform-specific configurations:

| Platform | Description | Common Uses |
|----------|-------------|-------------|
| `All` | Cross-platform code | Default implementation |
| `mswin` | Microsoft Windows | MS Windows-specific code |
| `win32` | 32-bit Microsoft Windows | MS Windows-specific code |
| `win64` | 64-bit Microsoft Windows | MS Windows-specific code |
| `linux` | Linux systems | Linux based distribution specific code |
| `linux32` | 32-bit Linux systems | Linux based distribution specific code |
| `linux64` | 64-bit Linux systems | Linux based distribution specific code |
| `android` | Android with support for native Linux code | Android NDK |
| `android32` | 32-bit Android with support for native Linux code | Linux based distribution specific code |
| `android64` | 64-bit Android with support for native Linux code | Linux based distribution specific code |

Note that mswin is an alias for win32 and win64, specifying both at the same time.
The same exists for linux and android, where linux is an alias for linux32 and linux64, and android is an alias for android32 and android64.

## Configuration Files

### Directory Processing Control

ProjectGenerator supports several configuration files to control how directories and files are processed:

#### ProjectGenExcludeList.txt

A simple text file listing directories and files to ignore during processing. Supports wildcard patterns.
# Comments start with #
temp/
*.tmp
build*/
.git
.svn
node_modules/
*.bak

#### ProjectGenInstructions.xml

Can be placed in any directory of a module. It names files and directories, relative to that directory, which are left out
of the module or added to it:

```xml
<PROJECTGENERATOR>
    <EXCLUDES PLATFORM="All">
        <ITEM NAME="example_*.c" TYPE="FILE" />
    </EXCLUDES>
    <INCLUDES PLATFORM="linux">
        <ITEM NAME="example_unix.c" TYPE="FILE" />
    </INCLUDES>
    <EXCLUDES PLATFORM="All" CPU="!mips">
        <ITEM NAME="*_mips32.c" TYPE="FILE" />
    </EXCLUDES>
</PROJECTGENERATOR>
```

`PLATFORM` takes the names of the table above, `;` separated. `TYPE` is `FILE`, `DIR` or, in `EXCLUDES`, `INCLUDEDIR`: a
directory that is not to be an include search path while its headers stay part of the module.

##### Files for certain CPU architectures

The optional attribute `CPU` limits a section to CPU architectures. It is a `;` separated list of names, or of names that all
have a `!` in front for every CPU except those. The last section of the example excludes the files for every CPU that is not
`mips`, on all platforms: they are only compiled in a build for MIPS.

| Name | CPU |
|------|-----|
| `x86`, `amd64` | 32 and 64 bit x86 |
| `arm`, `arm64` | 32 and 64 bit ARM |
| `mips`, `mips64` | 32 and 64 bit MIPS, of either byte order |
| `wasm` | WebAssembly |
| `atmega328p`, `atmega2560`, `atmega4809` | the AVR microcontrollers of Arduino boards |

* Apart from `mips` and `mips64` these are the `GUCEF_CPU_ARCHITECTURE_` names of `gucef_platform.h` in lowercase.
* A section with an unknown name, or with a mixture of names with and without `!`, is ignored with an error in the log.
* The CPU is a property of the build, not of the platform, so it is not known when the build files are generated. The files
  are part of the module, and the generated build files hold the condition.
* It applies to source files: `FILE` items, and `DIR` items of an `EXCLUDES` section for all source files below the directory.
  Headers are not compiled and stay listed. An `INCLUDES` section adds to what is found already: it does not limit a file
  that is not excluded. A file is compiled for the CPUs that are left after all `EXCLUDES`, plus those of the `INCLUDES`.
* A source file in a `Files` section of a `ModuleInfo.xml` has the same as attribute `Cpu` (`<File Name=".." Cpu="mips" />`),
  which is also how `Project.xml` stores it.

| Generator | How the build knows the CPU |
|-----------|-----------------------------|
| CMake, also used by the Conan recipes and the Android Gradle projects | `GUCEF_add_cpu_sources()` of `projects/CMake/Utils/GUCEFTargetCpu.cmake` compares with `GUCEF_TARGET_CPUS`, which is determined from the toolchain. Give `-DGUCEF_TARGET_CPUS=<name>` for a toolchain whose processor name is not recognized. A macOS build for several architectures compiles a file that at least one of them needs |
| Android.mk | `TARGET_ARCH` of ndk-build |
| Premake 4 and 5 | Premake does not tell its scripts the CPU: the environment variable `GUCEF_TARGET_CPU` names it when Premake runs, `amd64` if it is not set |
| Arduino CLI | cannot express it: all files are part of the sketch folder, and a warning is logged |

## Quick Start

### Basic Module Definition
Create a simple XML file describing your module:
```xml
<ModuleInfoEntry>
    <Module Name="MyLibrary" Type="SharedLibrary" Platform="All" Tags="myproject">
        <Dependencies>
            <Dependency Name="gucefCORE" />
        </Dependencies>
        <Linker>
            <Dependency Name="gucefCORE" />
        </Linker>
        <Preprocessor>
            <Define String="MYLIBRARY_BUILD_MODULE" />
        </Preprocessor>
    </Module>
</ModuleInfoEntry>
```

### Running ProjectGenerator # Generate all supported formats
ProjectGenerator.exe

### Running ProjectGenerator
```bash

# Specify config file to use
ProjectGenerator.exe *ConfigPath=C:\example\GUCEF\projects\ProjectGenerator.ini*

```

### Generated Output Structure

output/
??? targets/                    # Individual target files
?   ??? MyLibrary/
?   ?   ??? CMakeLists.txt
??? .github/workflows/          # GitHub Actions
?   ??? MyLibrary.yml
??? Project.xml                 # Cached project info

## Command Line Parameters

| Parameter | Description | Default |
|-----------|-------------|---------|
| `rootDir` | Source directory to scan | Current directory |
| `ConfigPath` | Path where a config file can be found | Current working directory etc |
| `MinimalLogLevel` | Logging verbosity (0-6) | `2` |
| `envOverridesFile` | Path to a text file which includes overrides for environment variables for use in restrictive environments | Not used by default |
| `outputDir` | Directory where the log file will be written. Independent of ProjectGenerator output | Current working directory |
| `projectName` | Name of the overall project, the overarching name of the body of work | Auto-detected: root dir name |
| `useProjectInfoCache` | Reuse the project information stored in `Project.xml` instead of gathering it again, when its input fingerprint matches the current inputs: the gathering settings, the names of all source and header files and the content of all definition files (`ModuleInfo.xml`, processing instructions, license and semver files). Line ending differences and file timestamps do not affect the fingerprint | `false` |
| `generators` | Semicolon-separated list of generators | `xml` |
| `dirsToIgnore` | Semicolon-separated ignore list | Empty |
| `projectDependencies` | Semicolon-separated names of the projects this project depends on, in resolution order. See [Project Dependencies](#project-dependencies) | Empty |
| `projectDependencySearchDepth` | How many dir levels below the parent dir of `outputDir` are searched for the `Project.xml` of a project dependency | `3` |

Parameters given on the command line override the `[Bootstrap\Main\AppArgs]` values of the config file. For parameters which take multiple values the command line values come first, followed by the config file values.


### Generator-Specific Parameters

#### CMake Generator
- `cmakegen:TargetsDir` - Custom targets output directory
- `cmakegen:GenerateTargetsOnly` - Only generate target files
- `cmakegen:AndroidPlatform` - The `ANDROID_PLATFORM` of the Android presets (default `android-26`)
- `cmakegen:AndroidToolchainFile` - The CMake toolchain file of the Android presets (default `${sourceDir}/projects/CMake/Android.cmake`; a project built on GUCEF points it at the file of its GUCEF checkout, for example `$env{GUCEF_HOME}/projects/CMake/Android.cmake`)

#### CI Helper Generator  
- `cihelpergen:GenerateGithubActionsWorkflowTargetsYml` - Generate GitHub workflows
- `cihelpergen:GithubActionsWorkflowsUseSelfHostedRunners` - Use self-hosted runners
- `cihelpergen:GenerateForgejoActionsWorkflowTargetsYml` - Generate Forgejo Actions workflows (default `false`). Written to `.forgejo/workflows`, `workflow_dispatch` only
- `cihelpergen:ForgejoActionsWorkflowsDir` - Output dir relative to the project root (default `.forgejo/workflows`)
- `cihelpergen:ForgejoActionsLinuxRunnerLabel` / `cihelpergen:ForgejoActionsWindowsRunnerLabel` - `runs-on` labels, must match the labels the Forgejo runner is registered with (defaults `gucef-linux` / `windows-msvc`)
- `cihelpergen:ForgejoActionsCheckoutAction` / `cihelpergen:ForgejoActionsUploadArtifactAction` - Action references (defaults `actions/checkout@v4` / `actions/upload-artifact@v3`; Forgejo does not support upload-artifact v4)

Nightly build matrix (Forgejo Actions / GitHub Actions style runners). Generates `<Matrix:Dir>/matrix.json` (toolchains and cells: toolchain x C++ standard x build type), `<Matrix:Dir>/products.json` (buildable targets with their effective minimum C++ standard and path lists) and `<ForgejoActionsWorkflowsDir>/gucef-ci.yml`. The workflow runs on pushes to the configured branches (the planner diffs against the commit before the push) and on a schedule (the planner looks at the recent commit window), builds only the impacted products, and fans the cells out as a `strategy.matrix`. The hand written helpers it calls are `projects/CI/scripts/ci_plan.py` (change detection, cell selection), `projects/CI/scripts/ci_cell.sh` (builds one cell) and, with `Matrix:Images`, `projects/CI/scripts/ci_image.sh` (builds and pushes the requested images).
- `cihelpergen:Matrix:Enabled` - Generate the matrix and nightly workflow (default `false`)
- `cihelpergen:Matrix:Dir` - Output dir relative to the project root (default `projects/CI/matrix`)
- `cihelpergen:Matrix:CppStandards` - Comma separated C++ standards (default `98,11,14,17,20,23`). Cells below a target's effective `MinCppStandard` are not built
- `cihelpergen:Matrix:BuildTypes` - Comma separated CMake build types (default `Release`)
- `cihelpergen:Matrix:NightlyCron` - Cron schedule of the nightly workflow (default `0 1 * * *`)
- `cihelpergen:Matrix:PushBranches` - Comma separated branches whose pushes trigger a build of the impacted products (default `master,main`; empty: no push trigger)
- `cihelpergen:Matrix:ChangeWindowHours` - Commits newer than this many hours count as changes (default `25`)
- `cihelpergen:Matrix:PlanRunner` - `runs-on` label of the planning job (default `gucef-linux`)
- `cihelpergen:Matrix:PlatformFilter` - Platforms listed in products.json (default: the `cihelpergen:platformFilter` value)
- `cihelpergen:Matrix:ProductPrefixes` / `cihelpergen:Matrix:ExcludedProducts` - Which targets are products (defaults `GUCEF_tag_` / `GUCEF_tag_obsolete`)
- `cihelpergen:Matrix:Toolchains` - Comma separated toolchain ids (default `gcc-linux-x64,clang-linux-x64`). Each id has `cihelpergen:Matrix:Toolchain:<id>:` keys `Platform`, `Compiler`, `Arch`, `Runner` (the `runs-on` label), `CMakeArgs` (extra configure arguments, shell expanded), `MinCppStandard`, `MaxCppStandard`, `Products` (comma separated products the toolchain builds, default all products of its platform) and `Enabled` (default `true`; disabled toolchains produce no cells, use this until the runner for the label exists)
- `cihelpergen:Matrix:Toolchain:<id>:Runner` labels must match labels a registered runner has, otherwise the cell job waits for a runner indefinitely
- `cihelpergen:Matrix:Images` - Add the container image job to the workflow (default `false`; without it the workflow is unchanged). The workflow gains the dispatch input `images` (comma separated image names, `all`, empty: none) and a job `images` that runs after the `packages` job, independent of the matrix cells: each image is published when the packages of its own program could be made. It runs `projects/CI/scripts/ci_image.sh`, which builds the images listed in the hand maintained `<Matrix:Dir>/images.json` (`name`, `serviceEnv`, `registryName`, `builder`) with `infra/k3s/gucef_service/scripts/build_image.sh`, pushes them as `sha-<commit>` plus `scratch-<run id>` (scratch refs) or `candidate` (the push branches), and uploads `images.json` and the logs to the report package as version `<run id>-images`. The push uses the repository secret `CI_REGISTRY_TOKEN`
- `cihelpergen:Matrix:ImageRunnerLabel` - `runs-on` label of the image job (default `gucef-oci`: the isolated runner that has the image builder; the matrix runners have none)
- `cihelpergen:Matrix:ImageRegistryHost` - `host:port` of the container registry (default empty: the host and port of the server URL of the run)
- `cihelpergen:Matrix:ImageRegistryOwner` / `cihelpergen:Matrix:ImageRegistryUser` - Owner the images of the push branches are pushed under (default: the owner of the repository) and the default user of `CI_REGISTRY_TOKEN` (`ci-bot`; the repository variable `CI_REGISTRY_USER` overrides it)
- `cihelpergen:Matrix:ScratchPackageOwner` - Owner of the packages and images of every other ref (default `ci-scratch`; the repository variable `CI_SCRATCH_OWNER` overrides it)
- `cihelpergen:Matrix:DebianPackages` - `true` adds a job that builds executable targets and uploads one Debian package per module and program, building only what changed according to `Project.xml` and the history (`projects/CI/scripts/ci_deb.sh`). Tests of what is about to be published run first and hold back what depends on a failed one, unless the dispatch input `publishFailedTests` (or the repository variable `CI_PUBLISH_FAILED_TESTS`) is `true`; the image job needs it, the images are made from the packages
- `cihelpergen:Matrix:PackageRunnerLabel` - Runner of that job (default `gucef-linux`)
- `cihelpergen:Matrix:ConanPackages` - `true` adds a job `conan` that builds one Conan 2 package per library, plugin, static library and header location with `conan create` and uploads what the feed lacks (`projects/CI/scripts/ci_conan.sh`). It shares the plan, the tests gate and the retention rules with the Debian job and records its package sets as `set-conan.xml`. The feed is the Conan registry of the Forgejo owner, or the URL in the repository variable `CONAN_FEED_URL` (`CONAN_FEED_SCRATCH_URL` for scratch refs); the secret `CI_REGISTRY_TOKEN` is the password. See `infra/k3s/forgejo/README.md`
- `cihelpergen:Matrix:ConanPackagesMacOs` - `true`, together with `ConanPackages`, adds a second job `conan-macos` that runs the same script with `CI_PACKAGE_PLATFORM=osx` on the runner `cihelpergen:Matrix:ConanMacOsRunnerLabel` (default `gucef-macos`). It packages the targets of `projects/CI/targets/osx`; the binaries have package ids of their own and the package sets are `latest-conan-osx`. The Mac gets `cmake`, `ccache` and `conan` from `bootstrap-tools.sh` (`infra/k3s/cluster-node-installation-media/macos`)
- `cihelpergen:Matrix:RpmPackages`, `cihelpergen:Matrix:NugetPackages`, `cihelpergen:Matrix:CargoPackages` - `true` adds a job `rpm`, `nuget` or `cargo` that runs `projects/CI/scripts/ci_rpm.sh`, `ci_nuget.sh` or `ci_cargo.sh`. Each job is built like the `conan` job: it runs when the input `packages` (manual run) or the variable `CI_PUBLISH_PACKAGES` is set, publishes only what its script's test gate lets through, uploads to the registry of the repository owner (the scratch owner for refs that are not push branches) with the secret `CI_REGISTRY_TOKEN`, and uploads its report and package set. The feed URLs of NuGet and Cargo can be set with the repository variables `NUGET_FEED_URL`, `NUGET_FEED_SCRATCH_URL`, `CARGO_FEED_URL` and `CARGO_FEED_SCRATCH_URL`. The scripts install missing tools (`rpm`, `patchelf`, `python3`, `cmake`, `ninja`, conan) on the runner when they can (apt, `sudo -n`)
- `cihelpergen:Matrix:AndroidPackages` - `true` adds a job `android` that runs `projects/CI/scripts/ci_android.sh` for the applications among the requested packages (the Gradle projects of `projects/Android/gradle`, one per module with `<Android><App>`). It builds each one in the three variants of the PC builds, `release`, `relWithDebInfo` (release with the symbols kept in the native libraries) and `debug` (`projects/Android/build-apk.sh <dir> <type> --bundle`; `CI_ANDROID_BUILD_TYPES` limits the variants) and uploads the APK (side-loading) and the Android App Bundle (Google Play upload) of each variant to the generic package `<package>-android`, as `<package>-<version>-release[-debugkey].*`, `<package>-<version>-relWithDebInfo[-debugkey].*` and `<package>-<version>-debug.*` of the owner (the scratch owner for refs that are not push branches). A run of a push branch with the repository secrets `ANDROID_KEYSTORE_BASE64`, `ANDROID_KEYSTORE_PASSWORD`, `ANDROID_KEY_ALIAS` (and `ANDROID_KEY_PASSWORD`) signs the release and relWithDebInfo variants with that key; any other run signs them with the debug key of the SDK and marks the file names with `-debugkey`. The debug variant is always signed with the debug key. The job runs when the input `packages` or the variable `CI_PUBLISH_PACKAGES` is set, so its runner has to exist before the key is switched on
- `cihelpergen:Matrix:AndroidRunnerLabel` - Runner of that job (default `gucef-android`): a runner with the Android SDK, NDK and JDK of `projects/Android/install-android-sdk.sh`. The NDK runs on x86-64 Linux hosts, so Android builds do not belong on ARM64 runners. In `test` mode the cells of an Android toolchain (platform `android64`, ABI from `-DANDROID_ABI` in its `CMakeArgs`) run each test application on the device that adb reaches, so the runner needs one (`adb connect <host>:<port>` for a board on the network; `ANDROID_SERIAL` selects it)
- `cihelpergen:Matrix:NsisInstallers` - `true` adds a job `nsis` that runs `projects/CI/scripts/ci_nsis.ps1` on Windows to build and upload CPack/NSIS installers from `<NsisDir>/<id>/installer-manifest.json` to the generic package registry as `<package>-nsis/<version>/<filename>`
- `cihelpergen:Matrix:NsisRunnerLabel` - Runner of the `nsis` job (default `gucef-windows`)
- `cihelpergen:Matrix:NsisDir` - Directory containing generated NSIS installer subdirectories (default `projects/NSIS`)
- `cihelpergen:Matrix:WindowsPrepareCommand` - PowerShell prepare command for the `nsis` job after checkout (default empty)
- `cihelpergen:Matrix:PackageProviderTests` - `true` adds a job `package-providers` that runs `projects/CI/packages/test_all_providers.sh` (or the script in `cihelpergen:Matrix:PackageProviderTestScript`) on every push and on a manual run, on the runner of `cihelpergen:Matrix:PackageRunnerLabel`. The job needs no plan or matrix cell and publishes no package: the tests of the package providers run against package servers on the runner itself. It uploads a report (package `ci-reports`, version `<run id>-package-providers`) with the token of the matrix cells
- `cihelpergen:GenerateGlobPatternPathListPerTarget` - Generate glob patterns

Keys for a project in a subdirectory of its repository, with the CI scripts of another checkout (each empty by default,
which leaves the workflow as it is):
- `cihelpergen:Matrix:WorkflowName` - The `name:` of the workflow and its file name without `.yml` (default `gucef-ci`)
- `cihelpergen:Matrix:WorkflowRootDir` - The dir the workflow is written below (`<dir>/<ForgejoActionsWorkflowsDir>`), the root of the repository; default: every root dir of the project
- `cihelpergen:Matrix:WorkingDirectory` - The dir of the repository the steps of every job run in (`defaults.run.working-directory`)
- `cihelpergen:Matrix:PushPaths` - Comma separated path filters of the push trigger, relative to the root of the repository
- `cihelpergen:Matrix:ScriptsDir` - The dir of the CI scripts in the steps that run them, instead of `projects/CI/scripts`. The shell of the step expands it: `$GUCEF_HOME/projects/CI/scripts`
- `cihelpergen:Matrix:PrepareCommand` - A step `Prepare` after the checkout of every job that runs this command, for example one that checks out GUCEF and writes `GUCEF_HOME` to `$GITHUB_ENV`
- `cihelpergen:Matrix:Inputs` - Comma separated extra `workflow_dispatch` inputs, each with `cihelpergen:Matrix:Input:<name>:Description` and `:Default`. Every job has the value as the environment variable `CI_INPUT_<NAME>`: the input of a manual run, else the repository variable `CI_<NAME>`

The scripts then run in that dir: `ci_plan.py` compares the changed files relative to the current dir (`git --relative`)
with the path lists, and `CI_GLOBAL_PATHS` (comma separated path prefixes, default `projects/CMake/,projects/CI/,.forgejo/`)
holds the changes that rebuild every product. `ci_cell.sh` builds the project in `CI_PROJECT_DIR` (default the
repository, `GITHUB_WORKSPACE`).

#### Conan Generator
Generator name `conan`. Writes `conanfile.py` into the module root (`projects/CMake/modules/<module>`) of every shared library, plugin, static library and header location, next to the `CMakeLists.txt` that the CMake generator writes there. Executables get none. The recipe builds that module root and installs it with `GUCEF_install_module_package`, so the package holds the same CMake config package as the Debian packages: the CMake package is the contract, the feed type only the transport. The recipe is made from the template `ConanRecipe.cnt` in the template dir.
- `conangen:ModulesDir` - Where the module roots are (default: `cmakegen:ModulesDir`)
- `conangen:TemplateDir` - Dir with `ConanRecipe.cnt` (default: `cmakegen:TemplateDir`)
- `conangen:PackageNamePrefix` - Prefix of the package names of the modules of this project (default `gucef-`)
- `conangen:KeepNamePrefixes` - Comma separated module name prefixes whose package names get no prefix (default `gucef,gup`)

Package names are lowercase and follow the Debian names: `gucefCORE` gives `gucefcore`, `dstorepluginJSONPARSER` gives `gucef-dstorepluginjsonparser`. The package id holds the settings `os`, `arch`, `compiler` and `build_type` and the options `shared`, `allocator` (1 standard, 2 diagnostic), `memtrack_debug` and `memtrack_release`: a consumer with other settings or options gets another package id, and `conan` reports the binary as missing instead of linking an incompatible one. Header locations have the package type `header-library` and no settings, except `gucefHeaders`, which keeps the allocator and memtracking options because `gucef_config.h` is generated from them. The requires between modules are ranges (`[>=V <1]`) of the versions that `projects/CI/scripts/ci_package_plan.py` computes for the Debian packages; scratch versions are required exactly. The package `gucef-cmake-dev` (`projects/CI/conan/gucef-cmake-dev`) holds the build files of `projects/CMake` and is required by `gucefHeaders`.

#### Android Gradle Generator
Generator name `androidgradle`. Writes the Gradle project of every module that has an `<Android><App>` element in its `ModuleInfo.xml` (see [Android apps](#android-apps)): `settings.gradle.kts`, `build.gradle.kts`, `gradle.properties`, `src/main/AndroidManifest.xml` and `.gitignore`, in `<OutputDir>/<Project>_exe_<Module>/` (the name of the CMake target of the module). The Gradle project drives the generated CMake project through the NDK toolchain and packages the native libraries, the Java sources and the assets of the module and of everything it depends on into an APK. The module is flattened for `android64`; the closure is that of its dependencies and runtime dependencies. Paths in the output are relative; the roots of dependency projects (see [Project Dependencies](#project-dependencies)) are read from `PROJECT_ROOT_<NAME>` or `<NAME>_HOME` at Gradle time.
- `androidgradlegen:OutputDir` - Output directory (default `<output dir>/projects/Android/gradle`)
- `androidgradlegen:BuildDir` - Gradle build dir and CMake staging dir (default `<output dir>/common/bin/android`)
- `androidgradlegen:VersionsFile` - Required: the `versions.properties` with the pinned versions (`projects/Android/versions.properties`). Without it nothing is generated and an error is logged

#### NSIS Installer Generator
Generator name `nsis`. Writes a multi-component CPack + NSIS Windows installer project per configured installer id in `<nsisgen:OutputDir>/<id>/` (`CMakeLists.txt`, `installer-defines.nsh`, `installer-install.nsh`, `installer-uninstall.nsh`, `installer-manifest.json`, `build-installer.ps1`). The generated `build-installer.ps1` and `ci_nsis.ps1` default to writing installers under `<projectRoot>/common/bin/<id>-windows-installer/` (overridable via `-OutDir` or `CI_NSIS_OUT_DIR`). Runtime dependencies marked `Optional="true"` in `ModuleInfo.xml` become selectable plugin checkboxes nested under each group's `Plugins` subgroup, with cross-plugin `DEPENDS` and exclusive helper libraries wired automatically; optional plugins that are also required via build/link or non-optional runtime dependencies are folded into `<group>_core`.
- `nsisgen:OutputDir` - Output directory (default `<output dir>/projects/NSIS`)
- `nsisgen:Installers` - Comma-separated installer ids
- `nsisgen:Installer:<id>:DisplayName`, `:Vendor`, `:Contact`, `:Description`, `:Version`, `:InstallDir`, `:RegistryKey`, `:Platform` (default `win64`), `:Groups`
- `nsisgen:Installer:<id>:ExtraDefinesNsh`, `:ExtraInstallNsh`, `:ExtraUninstallNsh` - Optional `.nsh` fragments appended to the generated hooks
- `nsisgen:Installer:<id>:BundleWithPlugin:<primaryPlugin>` - Comma-separated companion optional plugins installed inside `<primaryPlugin>`'s component instead of getting separate checkboxes
- `nsisgen:Installer:<id>:Group:<gid>:DisplayName`, `:Description`, `:Modules` (comma-separated executable module names), `:DefaultSelected` (default `true`), `:Expanded`, `:InstallSubDir`
- `nsisgen:Installer:<id>:Group:<gid>:Shortcuts` - Comma-separated `<ExeModule>:<Shortcut Label>`
- `nsisgen:Installer:<id>:Group:<gid>:ConfigDirs` - Comma-separated `<ExeModule>:<RelativeDir>`
- `nsisgen:Installer:<id>:Group:<gid>:InstallScript`, `:UninstallScript`, `:ServiceName` - Optional PowerShell service install/uninstall scripts and Windows service name

#### Premake Generators
- `premake4gen:TemplateDir` - Template directory for Premake4
- `premake5gen:TemplateDir` - Template directory for Premake5
- `premake4gen:PM4OutputDir` - Premake4 output directory
- `premake5gen:PM5OutputDir` - Premake5 output directory

## Android apps

A module becomes an Android app with an `<Android>` element in its `ModuleInfo.xml`. The module itself is an `Executable` on the other platforms and a `SharedLibrary` on Android (an entry with `Platform="android"` and `Type="SharedLibrary"`): the glue module `gucefANDROIDGLUE` loads the library and calls its `GUCEF_OSMain` (exported by `GUCEF_OSMAIN_BEGIN`). All elements are optional except `App` for a module that is an app:

```xml
<Android>
  <App ApplicationId="com.example.app" Label="Example" Activity="com.vanvelzensoftware.gucef.GucefActivity"
       VersionCode="1" VersionName="0.1.0" MinSdk="26" Orientation="sensorLandscape" Assets="config" />
  <JavaSources Path="java" />
  <MavenDependency Coordinate="androidx.appcompat:appcompat:$appcompatVersion$" />
  <Permission Name="android.permission.INTERNET" />
  <Permission Name="android.permission.ACCESS_LOCAL_NETWORK" Runtime="true" />
</Android>
```

- `App`: `ApplicationId` (required), `Label`, `Activity` (default `com.vanvelzensoftware.gucef.GucefActivity`), `VersionCode` (default 1), `VersionName` (default the `SemVer` of the module), `MinSdk` (default from the versions file), `Orientation` (default `unspecified`), `Assets` (a directory of the module, copied to `bin/` of the app resource directory `$APPRESOURCEDIR$`).
- `JavaSources`: a directory of the module with Java sources, relative to the module root. Every module in the closure of the app can have one.
- `MavenDependency`: an `implementation` dependency of the APK. A package of a feed that a module depends on (see Binary package dependencies) brings its coordinate by itself. `$name$` is replaced by the value of the key `name` of the versions file. Two versions of one `group:artifact` in the closure are an error.
- `Permission`: a permission of the manifest; `Runtime="true"` makes the activity request it at start.
- Every module in the closure with a `data/` directory has it copied to `data/<module>` of the app resource directory.

Entries with a `Platform` merge into the module entry as for the other elements: sets are united, `Runtime` is ORed, and the scalar fields of `App` of the module entry win unless empty.

## Project Dependencies

A project can build on the modules of other projects, each in its own repository, without scanning their trees. Each
project is generated on its own, with the `xml` generator among its `generators`, which writes its `Project.xml` in
`outputDir`. A project that depends on others names them in `projectDependencies`:

```
"projectName"="MyProduct"
"generators"="cmake;xml"
"projectDependencies"="GUCEF"
```

The generator then loads the modules of each named project from the `Project.xml` in that project's root, and the
projects that project names in its own `Project.xml`, before them. The loaded modules can be dependencies of the own
modules. No file is written for them, and they make no targets of their own.

* **Finding a root.** For a project `<NAME>` (its name in upper case, every character outside `[A-Z0-9]` as `_`), in this
  order: the environment variable `PROJECT_ROOT_<NAME>`; the environment variable `<NAME>_HOME` (`GUCEF_HOME` for GUCEF);
  the dirs below the parent dir of `outputDir`, down to `projectDependencySearchDepth` levels, breadth first, with a
  `Project.xml` of that name (two at the same depth are an error); the fetched packages, `share/*/Project.xml` under
  `packagesDir`. Otherwise the run fails and names the variable to set.
* **Visibility.** A module can depend on modules of its own project and of the projects its own project lists. A module
  of A that depends on a module of C, while A lists only B (which lists C), is an error: A has to list C as well.
* **Unique names.** A module name in two projects is an error. A module that a package feed describes as well comes from
  the loaded project.
* **Missing modules.** A module in a loaded `Project.xml` whose dir is gone is an error: regenerate that project.
* **Errors** stop the run before any file is written, with a non-zero exit code.
* **Project.xml** of a project with dependencies holds its own modules only, and a `<ProjectDependencies>` section with
  a `<ProjectDependency Name=".."/>` per listed project. Paths into another project are written as
  `$ENVVAR:PROJECT_ROOT_<NAME>$/...`. Such a project does not use `useProjectInfoCache`.
* **CMake.** Paths into another project are written as `${PROJECT_ROOT_<NAME>}/...`. The generated `_ModuleDirs.cmake`
  and `_ModuleRoot.cmake` files call `GUCEF_project_root( <name> )` (`projects/CMake/GUCEFBuildSetup.cmake`) per
  project dependency, which finds the root in the same order: `-DPROJECT_ROOT_<NAME>`, the environment, the dirs below
  the parent dir of the calling project down to `GUCEF_PROJECT_SEARCH_DEPTH` (default `3`), and
  `PACKAGES_ROOT_PROJECT_ROOT_<NAME>`. `PROJECT_ROOT_GUCEF` is `GUCEF_SOURCE_DIR`.
* **Module roots and Conan.** The module roots (`cmakegen:ModulesDir`) of such a project are made from
  `ProjectModuleRoot.cmt`: the module sources are below `${PROJECT_ROOT_<OWN NAME>}`, the root of the project, and the
  GUCEF build files come from `-DGUCEF_SOURCE_DIR` or `GUCEF_HOME`. Its Conan recipes are made from
  `ProjectConanRecipe.cnt`: they require the packages of the modules of the other projects under the names those
  packages have (`gucefcore`, ...), take the build files from the package `gucef-cmake-dev` (a tool requirement, passed
  as `GUCEF_SOURCE_DIR`) and export only the sources of the project.
* **Premake and Android.mk.** Paths into another project are written as
  `( os.getenv( "PROJECT_ROOT_<NAME>" ) or os.getenv( "<NAME>_HOME" ) ) .. "/..."` and as `$(PROJECT_ROOT_<NAME>)/...`,
  which an Android.mk sets to `$(<NAME>_HOME)` when the environment does not set it.
* **A file of another project in a module.** `ProjectGenInstructions.xml` adds it with the root variable:
  `<ITEM NAME="$ENVVAR:PROJECT_ROOT_GUCEF$/tests/gucefWEB_TestApp/src/TestFakeDevToolsBrowser.cpp" TYPE="FILE" />`. The
  generators write it as `$ENV{PROJECT_ROOT_GUCEF}/...` (CMake; `GUCEFBuildSetup.cmake` exports it), with the premake
  expression above and as `$(PROJECT_ROOT_GUCEF)/...`. A relative path to the other project would hold the dir layout of
  one machine.
* **CI and packages.** The GUCEF scripts in `projects/CI/scripts` build such a project from its own dir
  (`CI_PROJECT_DIR`). `ci_deb.sh` packages only its own modules, named by `CI_TARGET_PREFIX`, `CI_PACKAGE_PREFIX`,
  `CI_PACKAGE_KEEP_PREFIXES` and `CI_VENDOR` (`ci_names.sh`), and makes them depend on the packages of the other
  projects by name and interface (`ci_package_plan.py --foreign`, computed in the checkout that `PROJECT_ROOT_<NAME>`
  names). `ci_plan.py` reads the target lists of the platform and of `all`.
* **Shell scripts** use `projects/CI/scripts/project-root.sh <name>` for the same lookup.

A project without `projectDependencies`, such as GUCEF itself, generates the same files as without this feature.

## Package Feeds

A repository can build against published packages instead of building their modules from source. ProjectGenerator
manages those packages in a packages dir, by default `dependencies/external` below the current dir:

| In the packages dir | | Committed |
| --- | --- | --- |
| `PackageFeeds.xml` | the feeds and what is wanted from them | yes |
| `Packages.lock.xml` | the exact packages, with checksums | yes |
| `Packages.cmake` | where the fetched packages are, for the build | no |
| `<feed>/` | downloads, the unpacked packages and a `ModuleInfo.xml` per packaged module | no |

```xml
<PackageFeeds>
  <Feed Name="gucef" Type="debian" SourceRootVariable="GUCEF_SOURCE_DIR" Distribution="bookworm"
        Url="$ENVVAR:GUCEF_FEED_URL$" SetUrl="$ENVVAR:GUCEF_FEED_SET_URL$" TokenEnvVar="GUCEF_FEED_TOKEN">
    <Require Module="gucefCORE" />
  </Feed>
</PackageFeeds>
```

`Name`, `Type`, `TokenEnvVar` (the environment variable holding the access token) and `SourceRootVariable` (the CMake
variable the build files use for the root of the repository the packages are built from, see
`cmakegen:RootVariable:<name>`) apply to every feed; the other attributes belong to the provider of the feed type. Every
`<Require>` names a `Module` or a `Package`; what those depend on comes along. Several feeds combine in one packages dir.

Commands, given as parameters (`packagesDir`, `packageFeed` and `packageSet` are optional), with the provider plugins
loaded by the ini file that is used:

| Parameter | Effect |
| --- | --- |
| `packages=update` | locks the newest package set of the feeds, or the one named by `packageSet`, and fetches it |
| `packages=fetch` | fetches what the lock file pins, doing nothing when it is there |
| `packages=status` | reports what is locked and fetched |

`projects/CI/scripts/gucef_packages.sh fetch|update|status` runs these in a fresh checkout: it finds a ProjectGenerator,
or gets one from a `debian` feed, or builds it from a GUCEF checkout. A repository that uses packages keeps a copy of it
in its `tools/` dir.

A packaged module is an ordinary dependency: the generator reads its `ModuleInfo.xml` from the packages dir when the
module is not in the source trees it scans, and writes no build files for it. In the build, `GUCEF_DEPENDENCIES=SOURCE`
or `PACKAGES` and `GUCEF_SOURCE_MODULES` choose where each module declared with `GUCEF_add_module()` comes from
(`projects/CMake/Utils/GUCEFConfigTargets.cmake`).

### Binary package dependencies

A module can depend on a binary package that a feed serves: a library that is not built from source in the tree. The
package is defined once, in the `ModuleInfo.xml` of the packages dir (the same file that defines `BinaryPackage` modules for
SDKs on the machine), as a module of the type `BinaryPackage` with a `<Package>` element. The name of the module is the alias
that other modules use as a dependency:

```xml
<!-- dependencies/external/ModuleInfo.xml -->
<ModuleInfoEntry>
  <Module Name="GameActivity" Type="BinaryPackage" Platform="android">
    <Package Feed="google-maven" ExternalPackageName="androidx.games:games-activity" Version="4.4.2" Prefab="game-activity" />
  </Module>
</ModuleInfoEntry>
```

```xml
<!-- platform/gucefANDROIDGLUE/ModuleInfo.xml: the alias is a dependency like any other -->
<Dependency Name="GameActivity" />
```

`Feed` names a feed of `PackageFeeds.xml` (which only says where the feed is and what type it is: nothing about specific
packages), `ExternalPackageName` is the name of the package in that feed and `Version` is exact. The other attributes are
options of the provider of the feed type. A package that no module depends on is not fetched.

When the generator runs and a module depends on the alias:

1. a package that is not in the lock is resolved and locked in `Packages.lock.xml` (`packagesOnGenerate=lock`, the default).
   With `packagesOnGenerate=fetch` the lock is never changed: a package that it does not pin is an error. `off` leaves the
   packages alone and adds nothing of them;
2. a package that is not in place is fetched, checked against the checksum of the lock and unpacked into the dir of its own,
   `<feed>/<package>/` below the packages dir (`androidx.games_games-activity`: `:`, `/` and `\` become `_`);
3. the provider writes `ModuleInfo.xml` into that dir. It supplements the definition: include dirs and library dirs relative
   to the package, the libraries to link, and what else the package carries, such as the Maven coordinate for Gradle
   (`<Android><MavenDependency Coordinate="..." /></Android>`). The generator reads it, rebases the paths to the dir of the
   definition and merges it into the module of the alias;
4. the modules that depend on the alias get the include dirs, library dirs and libraries in their build files, as paths
   relative to themselves. The ABI of an Android build is left to the build: `#$#TARGETABI#$#` in a library dir becomes
   `${ANDROID_ABI}` in CMake and the environment variable `ANDROID_ABI` in the premake generators.

The build files of the modules that depend on the package are committed like all generated files, so someone who builds only
has to fetch: `packages=fetch` downloads what the lock pins and does nothing else. A change of `Version` is locked again on the
next run and the dir of the package is made again.

**Platforms.** The `Platform` of the module says which platforms the package is for, as for every module: `all` (or none), a
platform (`win64`, `android64`) or an alias (`mswin`, `linux`, `android`), several separated by `;`. A package is only fetched when
one of its platforms is among the target platforms, which are the platform the tool runs on unless `packagePlatforms` (a parameter
of `ProjectGenerator`, `GUCEF_PACKAGE_PLATFORMS` for `gucef_packages.sh`) names others: `packagePlatforms=android` on a Linux
machine that builds for Android, `packagePlatforms=all` for everything. A package for `mswin` is not downloaded on Linux and
one for `android` not on Windows. The lock holds what the provider says about each package (the `Description` attribute: the
`ModuleInfo.xml` of step 3), so the build files of a platform that is no target are the same as where the package is
fetched, and generating on Linux for Windows needs no download. The description is recorded when the package is locked (that
downloads the package once, wherever that is done).

**Several processes.** Update, fetch and the fetch of the definitions hold an exclusive lock of the operating system on
`<packages dir>/.lock`, so that parallel CI cells, or a generator run and a fetch, take turns in one packages dir. A process
that finds it taken waits up to 600 seconds. Where the lock dir cannot be made nothing is locked.

### The `debian` provider

Plugin `plugins/PROJECTGEN/ProjectGenDebianPackages`. Attributes: `Url` (the apt repository), `Distribution`,
`Component`, `Architecture`, and `SetUrl`: where the package set manifests are, with `{set}` standing for a set id or
`latest-<Distribution>`. Without `SetUrl` the newest version of every package in the apt index is taken. Needs `curl` for
http feeds and `dpkg-deb`.

### The `conan` provider

Plugin `plugins/PROJECTGEN/ProjectGenConanPackages`. Needs Conan 2 (`conan` on the path, or the attribute `Conan`). Attributes: `Url` (the Conan remote), `Remote` (the name of the remote in the Conan home of the provider, default `gucef-feed`), `SetUrl` (where the package set manifests `set-conan.xml` are, with `{set}` standing for a set id or `latest-conan`; required), `User` (the Conan user, with the token of `TokenEnvVar` as password), `Conan` (the conan program). The provider uses its own Conan home below the dir of the feed, so it does not touch the one of the user. A package is downloaded with `conan download`, saved as a `.conan.tgz` with `conan cache save`, checked (the package revision in the set must be the one in the archive) and unpacked into `<feed>/prefix/conan`, which has the layout of the install tree of a GUCEF module.

```xml
<Feed Name="gucef" Type="conan" SourceRootVariable="GUCEF_SOURCE_DIR" Remote="gucef-feed"
      Url="$ENVVAR:GUCEF_FEED_URL$" SetUrl="$ENVVAR:GUCEF_FEED_SET_URL$"
      User="$ENVVAR:GUCEF_FEED_USER$" TokenEnvVar="GUCEF_FEED_TOKEN">
  <Require Module="gucefCORE" />
</Feed>
```

For users of plain Conan, without ProjectGenerator: add the remote (`conan remote add gucef-feed <url>`), use the profile `projects/CI/conan/profiles/gucef-linux-gcc` (adjust the compiler version) and require the packages in a `conanfile.txt` (`[requires] gucefcore/[>=0.1 <1]`, `[generators] CMakeDeps CMakeToolchain`), run `conan install . -r gucef-feed -pr:h projects/CI/conan/profiles/gucef-linux-gcc -pr:b default` and configure with `-DCMAKE_TOOLCHAIN_FILE=conan_toolchain.cmake`: `find_package( gucefCORE )` finds the CMake config package of the package, and `gucefCORE` is the target to link.

### The `rpm` provider

Plugin `plugins/PROJECTGEN/ProjectGenRpmPackages`, for RPM repositories (`repodata/repomd.xml`), for example the RPM
registry of Forgejo (`<server>/api/packages/<owner>/rpm`). Attributes: `Url` (the repository: the dir that has
`repodata/`; a local dir works too), `Architecture` (default `x86_64`; `noarch` packages are always taken), `Distribution`
(names the series of package sets, default `rpm`) and `SetUrl`: where the package set manifests are (`set-rpm.xml`), with
`{set}` standing for a set id or `latest-<Distribution>`. Without `SetUrl` the newest version of every package in the
`primary` metadata of the repository is taken, in the order rpm uses (epoch, version, release). The metadata is checked
against the sha256 of `repomd.xml`, a package against the sha256 of the metadata or of the set. The package versions are
`[epoch:]version-release`. The modules of a package are the names it provides as `gucef-module(<module>)`. Needs `curl` for
http feeds, `gzip`, `xz` or `zstd` for the compression of the metadata, and `rpm2cpio` and `cpio` to unpack (Linux hosts).
The packages are unpacked below the packages dir, nothing is installed and no root is needed; the layout is that of the
Debian packages (`/opt/gucef/...`, debug symbols in `/usr/lib/debug`).

```xml
<Feed Name="gucef" Type="rpm" SourceRootVariable="GUCEF_SOURCE_DIR"
      Url="$ENVVAR:GUCEF_FEED_URL$" SetUrl="$ENVVAR:GUCEF_FEED_SET_URL$" TokenEnvVar="GUCEF_FEED_TOKEN">
  <Require Module="gucefCORE" />
</Feed>
```

### The `cargo` provider

Plugin `plugins/PROJECTGEN/ProjectGenCargoPackages`. Reads a Cargo registry with the sparse protocol (`config.json`, the
index files by crate name prefix `1/`, `2/`, `3/<a>/` and `<ab>/<cd>/`, the `dl` template with its markers, the `cksum` of
each version) and takes crates (`.crate`, a gzip compressed tar archive), checks their SHA-256 and unpacks each into
`<feed>/prefix/<name>-<version>`. Needs `curl` (http feeds) and `tar`. Attributes: `Url` (where `config.json` is; a
`sparse+` prefix is removed; a local dir or `file://` URL is a registry of static files), `SetUrl` (package set manifests
`set-cargo.xml`, `{set}` standing for a set id or `latest-cargo`), `Crates` (crates to take besides the `<Require>`s,
separated by `;`) and `TokenEnvVar`. Without `SetUrl` a `<Require Package=".."/>` is a crate and a `<Require Module=".."/>`
the crate `ci_cargo.sh` makes of the module (`gucefCORE` is `gucefCORE`, non-`gucef`/`gup` modules get `gucef-<module>`); the newest version that is not yanked is taken,
and for each normal, non optional dependency without a target the newest version that fits its requirement.

What a crate offers is declared in its `Cargo.toml`:

```toml
[package.metadata.gucef]
module            = "gucefCORE"      # name of the module and of the CMake package, default the crate name
include-dirs      = ["include"]      # header dirs, relative to the crate
lib-dirs          = ["lib"]          # dirs with libraries to link
lib-names         = ["gucefCORE"]    # default: the name of the [lib] of the crate
runtime-lib-dirs  = ["lib"]          # dirs with shared libraries and plugins for run time
cmake-prefix      = "."              # a dir with lib/cmake/<package>, when the crate has CMake config files
module-info       = ["share/gucef/modules/gucefCORE/ModuleInfo.xml"]
build-files-dir   = "share/gucef"
debug-symbol-dirs = ["lib/debug"]
```

A crate with `[lib] crate-type` `cdylib` or `staticlib` and no such table offers `target/release` as library and run time
dir and `include` (the headers of cbindgen). A crate with `include-dirs` or `lib-dirs` but no CMake config files gets a
generated CMake package (`<feed>/prefix/.gucef-cargo/<crate>`) with an imported target named after the module. Paths that
leave the crate are ignored. `projects/CI/scripts/ci_cargo.sh` publishes the GUCEF modules in this layout;
`projects/CI/cargo/test_cargo_provider.sh` tests the provider against a registry of static files served over http.

### The `nuget` provider

Plugin `plugins/PROJECTGEN/ProjectGenNuGetPackages`. It reads any NuGet v3 feed (the NuGet registry of Forgejo, nuget.org,
a local server): the service index, the registration resource (versions, dependencies, package hash) and the flat container
(`PackageBaseAddress`) the files come from. Needs `curl` for http feeds and `unzip` (on Windows the `tar` of the system). Attributes:
`Url` (the service index), `SetUrl` (where the package set manifests `set-nuget.xml` are, with `{set}` standing for a set id
or `latest-nuget`), `Prerelease` (`true`: versions with a pre-release label, such as the scratch versions of CI, count),
`RuntimeId` (the runtime identifier whose files are used, `linux-x64` on a 64 bit Linux by default) and the common
`TokenEnvVar` (sent as `Authorization: token`).

A `<Require Module="gucefCORE" />` names the packages `gucefCORE` and `gucefCORE.dev` that `projects/CI/scripts/ci_nuget.sh`
makes of a module; `<Require Package="Some.Id" />` names a package by its id as the feed spells it. Without `SetUrl` the
provider takes the newest listed version of each and of everything it depends on, and a dependency the feed does not have is
left out. A feed has no list of its packages, so such a feed needs `<Require>` entries.

The lock records the hash of the registration resource (`sha512:`) when the feed gives one, as nuget.org does, and the sha256
of the file as it is when the lock is made otherwise (Forgejo gives none). Every download is checked against it. A package is
a zip file: the provider reads its central directory first and refuses a package with an absolute path, a `..` part, a
control character, a symbolic link that is not for a shared library, or an entry below such a link; a package that unpacks to
more than 16 GiB is refused too.

A package is unpacked into `<feed>/prefix/nuget-packages/<id>/<version>`; Describe maps the files of all of them into
`<feed>/prefix/nuget`, which is what CMake looks in (`CMAKE_PREFIX_PATH`):

| In the package | In `prefix/nuget` |
| --- | --- |
| `include/`, `build/native/include/` | `include/` |
| `lib/native/<rid>/`, `build/native/lib/`, `build/native/lib/<rid>/` | `lib/` (also holds `lib/cmake/<module>`) |
| `runtimes/<rid>/native/`, its `plugins/` dir | `lib/`, `plugins/` (both are runtime library dirs) |
| `share/`, `build/native/share/` | `share/` (module definitions in `share/gucef/modules/<module>`) |
| `debug/<rid>/` | `debug/` (debug symbols by build id) |

Files of other runtime identifiers are left out, as are the NuGet files of the package. The packages of GUCEF modules
(`ci_nuget.sh`) put the CMake package, the headers and the module definition in `<module>.dev` below `build/native`, the
binaries in `<module>` below `runtimes/<rid>/native`, and the split debug symbols in `<module>.dev` below `debug/<rid>`, so
the prefix has the layout of the install tree of a GUCEF module. Native packages of other makers that have `include/` and
`lib/native/<rid>` or `runtimes/<rid>/native` work without a CMake package: CMake finds them with `find_library` and
`find_path`.

```xml
<Feed Name="gucef" Type="nuget" SourceRootVariable="GUCEF_SOURCE_DIR" RuntimeId="linux-x64"
      Url="$ENVVAR:GUCEF_FEED_URL$" SetUrl="$ENVVAR:GUCEF_FEED_SET_URL$" TokenEnvVar="GUCEF_FEED_TOKEN">
  <Require Module="gucefCORE" />
</Feed>
```

A feed of this type serves `BinaryPackage` definitions (see Binary package dependencies) too: `ExternalPackageName` is the id of
the package and `Version` is exact, so the lock pins that version and not the newest one. The package is unpacked into
`<feed>/<id>/nuget-packages/<id>/<version>` and described for the platforms `win32` (architecture `x86`) and `win64` (`x64`):
the include dir is `build/native/include` or `include`, the library dir is the first of `build/native/<configuration>/lib/<arch>`,
`build/native/lib/<arch>`, `build/native/lib/win-<arch>`, `lib/native/<arch>` and `lib/native/win-<arch>` that has `.lib` files, and
every `.lib` file there is linked. The option `Configuration` of the `<Package>` element names the `<configuration>` dir (`release`
by default). The Direct3D 9/10/11 utility libraries of the legacy DirectX SDK come this way, from the package
`Microsoft.DXSDK.D3DX` of nuget.org, as the module `D3DX` in `dependencies/external/ModuleInfo.xml`:

```xml
<!-- PackageFeeds.xml -->
<Feed Name="nuget-org" Type="nuget" Url="https://api.nuget.org/v3/index.json" />
<!-- ModuleInfo.xml -->
<Module Name="D3DX" Type="BinaryPackage" Platform="mswin">
  <Package Feed="nuget-org" ExternalPackageName="Microsoft.DXSDK.D3DX" Version="9.29.952.8" />
</Module>
```

The licence of that package is the one of the DirectX SDK, which the package marks as to be accepted before use: whoever fetches it
accepts it. The `BinaryPackage` modules `Direct3D9`, `Direct3D10`, `Direct3D11`, `Direct3D8` and `DirectInput8` use a DirectX SDK
that is installed on the machine instead, found through the environment variable `DXSDK_DIR`; both ways can be used together.

The test of the provider against a local NuGet v3 server is `projects/CI/nuget/test_nuget_provider.sh`; the settings of the
registry of Forgejo are in `infra/k3s/forgejo/nuget.md`.

### The `maven` provider

Plugin `plugins/PROJECTGEN/ProjectGenMavenPackages`. It serves the packages that a `BinaryPackage` definition names (see Binary
package dependencies) from a Maven repository, such as Google Maven or Maven Central: `ExternalPackageName` is
`<group>:<artifact>` and `Version` is exact. Needs `curl` for http feeds and `unzip` (on Windows the `tar` of the system).
Attributes of the feed: `Url` (the base URL of the repository, for example `https://dl.google.com/android/maven2`), `Abis` (the
ABIs whose libraries are kept, separated by `,` or `;`, `arm64-v8a,x86_64` by default) and the common `TokenEnvVar`. Options of
the `<Package>` element: `Packaging` (`aar` by default) and `Prefab` (the prefab modules to use, separated by `;`, all of them
by default).

```xml
<!-- PackageFeeds.xml -->
<PackageFeeds>
  <Feed Name="google-maven" Type="maven" Url="https://dl.google.com/android/maven2" />
</PackageFeeds>
```

The artifact is `<group path>/<artifact>/<version>/<artifact>-<version>.<packaging>`. The lock holds the SHA-256 that the
repository publishes next to it (`.sha256`); a repository that publishes none gets the SHA-256 of the file as it is when the
lock is made, with a warning. Every download is checked against it. The archive is read before anything is unpacked, as for
`nuget`, and only its `prefab/` dir is unpacked, without the libraries of the ABIs the feed does not name. The description of
the package has the include dir of every prefab module (`prefab/modules/<module>/include`), the library dir
`prefab/modules/<module>/libs/android.#$#TARGETABI#$#`, the libraries that are there (`lib<name>.a` is linked as `<name>`) and
the Maven coordinate for the Gradle project of the app. A library that is only Java (`androidx.appcompat:appcompat`) has no
prefab package: it is a `<MavenDependency>` of the module that needs it, with its version in `projects/Android/versions.properties`.

### Testing the providers

`projects/CI/packages/test_all_providers.sh [debian|conan|rpm|nuget|cargo]...` runs the test of every provider against a
package server on the machine itself, with no root, no secret and no publishing. Each test makes packages, serves them and
runs `update`, `fetch` and `status` of `gucef_packages.sh`, and checks that a tampered package is refused:

| Provider | Test | Server |
| --- | --- | --- |
| `debian` | `projects/CI/deb/test_deb_provider.sh` | apt repository made with `dpkg-deb` and `dpkg-scanpackages`, a local dir and `python3 -m http.server` |
| `conan` | `projects/CI/conan/test_conan_local_server.sh`, then `test_conan_provider.sh` | `conan_server` on the loopback address |
| `rpm` | `projects/CI/rpm/test_rpm_provider.sh` | repository metadata of `ci_rpm_repo.py`, a local dir and `http.server` |
| `nuget` | `projects/CI/nuget/test_nuget_provider.sh` | `nuget_fixture_server.py` |
| `cargo` | `projects/CI/cargo/test_cargo_provider.sh` | static sparse registry over `http.server` |

A test whose tools are missing exits with code 2 and is reported as skipped (`PACKAGE_TESTS_STRICT=1`: as failed). Conan and
`conan_server` are taken from the path, or installed into a venv (`CONAN_VENV`, default `~/.cache/gucef-ci/conan-venv`) with
pip from pypi.org, without root; a Python without `ensurepip` gets the pip wheel of pypi.org, checked against its sha256.
Without a ProjectGenerator build that has the five plugins the script builds one. `cihelpergen:Matrix:PackageProviderTests`
puts the script in the Forgejo workflow. The C++ side of the providers is tested by `tests/ProjectGen_TestApp`
(`TestConanPackages.cpp`, `TestRpmProvider.cpp`, `TestNuGetPackages.cpp`, `TestMavenPackages.cpp`, `TestCargoPackages.cpp`, and `TestPackageDefinitions.cpp` for the definitions).

`projects/CI/packages/test_cross_provider.sh [provider...]` is the test across feed types: it makes the packages of one fixed
target (`GUCEF_exe_FileDiff`, or `CROSS_TARGET`) into a local feed of each type with the dry run and keep dir
modes of `ci_deb.sh`, `ci_conan.sh` (uploaded to a `conan_server` on the loopback address), `ci_rpm.sh`, `ci_nuget.sh` and
`ci_cargo.sh`, fetches them with `gucef_packages.sh update`, builds the scratch consumer `projects/CI/packages/consumer`
(a target with one small module that uses gucefCORE) against them with `GUCEF_DEPENDENCIES=PACKAGES`, runs it and compares
the GUCEF libraries it has loaded: the same for every feed. Every feed makes the packages again, a full build of the target;
it is not part of `test_all_providers.sh` and not of the workflow. The `cargo` provider unpacks every crate in a prefix of its
own, so a library of one crate does not find the libraries of the others by the `$ORIGIN` based rpath of the packages: the
consumer puts `PACKAGES_LIBRARY_DIRS` of `Packages.cmake` into its rpath (as `RPATH`: a `RUNPATH` is not searched for the
libraries of libraries). The other feed types unpack everything into one prefix.

### Platform support of the providers

What has been run is Linux only (x86_64, Debian family). The C++ of the plugins uses the platform abstractions of GUCEF CORE
and compiles on every platform; what it starts as a program is what limits a provider. Windows and macOS have not been run
at all: the table says what the code does there, not what has been observed.

| Provider | Programs it starts | Linux | macOS | Windows |
| --- | --- | --- | --- | --- |
| all | `curl` for http(s) feeds (local dirs and `file://` need none) | tested | `curl` is part of the system | `curl.exe` is part of Windows 10 and later |
| `debian` | `dpkg` (version order), `dpkg-deb` (unpack) | tested | needs dpkg from a package manager, not in the system | not supported |
| `conan` | `conan` (Conan 2) | tested against `conan_server` | Conan runs there; symbolic links of a package are kept as links | Conan runs there; a package that holds symbolic links needs the privilege to make them |
| `rpm` | `gzip`, `xz` or `zstd` (metadata), `sh` with `rpm2cpio` and `cpio` (Linux), `tar` (macOS, Windows) | tested | unpacks with the bsdtar of the system, `gzip` is part of it, `xz` and `zstd` are not | unpacks with the bsdtar of the system; the metadata needs `gzip`, `xz` or `zstd` on the path |
| `nuget` | `unzip` (`bsdtar` as fallback), `tar` on Windows | tested | `unzip` is part of the system | unpacks with `tar` (bsdtar) |
| `cargo` | `tar` with `--strip-components` and `--no-same-owner` | tested | bsdtar understands both options | bsdtar understands both options |

Locations that are absolute paths with a drive letter or `file:///C:/dir` URLs are recognised as local on every platform.
The scripts are bash and python3: `gucef_packages.sh`, `ci_*.sh` and the `test_*.sh` scripts need a Linux host (GNU
coreutils, `sha256sum`, `dpkg-deb`, `patchelf`, `objcopy`, `readelf`, `rpmbuild` for the RPM test). On Windows run
ProjectGenerator itself (`packages=fetch`, see above) or use Git Bash for `gucef_packages.sh`. There are no CI cells for
the package tests of Windows and macOS: the job `package-providers` runs on the Linux package runner, the Windows and macOS
toolchains of the matrix are disabled for lack of runners.

### Adding a provider

1. Create a plugin `plugins/PROJECTGEN/ProjectGen<Type>Packages` with a class derived from `PROJECTGEN::CIPackageProvider`
   (`gucefProjectGen_CIPackageProvider.h`): `GetFeedType()` returns the `Type` of the feeds it serves, `Resolve()` lists
   the packages of a snapshot of a feed, `Fetch()` downloads one, `Unpack()` unpacks it into the dir of the feed and
   `Describe()` says where the CMake packages, libraries, debug symbols and module definitions are. `Verify()` checks
   sha256 checksums unless overridden; `FetchUrl()` and `RunProgram()` are there for the implementation.
2. In `GUCEFPlugin_Load` register an instance with
   `CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider()`, and unregister it in
   `GUCEFPlugin_Unload`.
3. Add the plugin to the `<RuntimeDependencies>` of `tools/ProjectGenerator/ModuleInfo.xml` and regenerate.
4. Use `Type="<type>"` in `PackageFeeds.xml`. `gucef_packages.sh` picks up any `libProjectGen*Packages*` plugin next to
   the ProjectGenerator it uses; downloading ProjectGenerator itself works from `debian` feeds only.
5. A provider that reads package sets can use `CIPackageProvider::ReadPackageSet()` to read the manifest from `SetUrl`.

## Architecture

### Core Components

ProjectGenerator
??? Info Gatherers
?   ??? CDirCrawlingProjectInfoGatherer  # Scans filesystem
?   ??? Visual Studio Importer           # Imports .vcxproj files
??? Preprocessors
?   ??? Dependency Filter               # Filters based on binary deps
?   ??? Visual Studio Preprocessor     # Converts VS projects
??? Generators
    ??? CXmlProjectGenerator           # XML output
    ??? CCMakeProjectGenerator         # CMake files
    ??? CPremake4/5ProjectGenerator    # Premake files
    ??? CAndroidMakefileGenerator      # Android makefiles
    ??? CArduinoCLIGenerator          # Arduino projects
    ??? CCIHelperGenerator            # CI/CD automation

### Processing Pipeline

1. **Configuration Loading**: Loads settings from INI files and command line
2. **Information Gathering**: Scans directories and analyzes source code
3. **Preprocessing**: Applies filters and transformations
4. **Generation**: Creates output files using selected generators
5. **Caching**: Stores project info for faster subsequent runs

## Use Cases

### Large Mono-Repository Management
Perfect for repositories with hundreds of modules where maintaining individual build files becomes impractical.

### Cross-Platform Development
Generate build files for multiple platforms and IDEs from a single source of truth.

### CI/CD Optimization
Automatically generate CI pipelines that only build affected components, dramatically reducing build times.

### Legacy Project Modernization
Use preprocessors to import existing Visual Studio projects and modernize build systems.

### Embedded Development
Arduino CLI generator creates proper directory structures for microcontroller development.

## Advanced Configuration

### Custom Templates
CMake and Premake generators support custom templates with macro replacement:

# Template file: SharedLibrary.cmake.template
```cmake
project(${PROJECT_NAME})
add_library(${TARGET_NAME} SHARED ${SOURCE_FILES})
target_include_directories(${TARGET_NAME} PUBLIC ${INCLUDE_DIRS})
```

### Environment Overrides
Support for environment variable overrides from file:
#### env_overrides.txt
```text
CUSTOM_BUILD_PATH=/path/to/custom/builds
SPECIAL_COMPILER_FLAGS=-O3 -march=native
```

### Platform-Specific Configurations
```xml
<Module Name="PlatformSpecific" Type="SharedLibrary" Platform="All">
    <Dependencies>
        <Dependency Name="gucefCORE" />
    </Dependencies>
    <Linker>
        <Dependency Name="gucefCORE" />
    </Linker>
</Module>
<Module Platform="mswin">
    <Linker>
        <Dependency Name="user32.lib" />
        <Dependency Name="kernel32.lib" />
    </Linker>
</Module>
<Module Platform="linux">
    <Linker>
        <Dependency Name="dl" />
        <Dependency Name="pthread" />
    </Linker>
</Module>
```

## Contributing

ProjectGenerator is one of the oldest surviving projects in the GUCEF ecosystem dating back to the early 2000s and contains battle-tested code handling numerous edge cases. The codebase uses a more functional, C-like style that is being gradually modernized.

### Development Notes
- **Edge Case Handling**: The code accounts for many repository oddities - consider this when making changes
- **Performance Focus**: Current work focuses on optimizing generation time for large repositories
- **Backward Compatibility**: Maintain compatibility with existing project configurations

### Building
ProjectGenerator uses its own tooling for building:# Generate build files
ProjectGenerator.exe *generators=cmake*

# Build with CMake
cd build
cmake --build .

## License

This library is free software; you can redistribute it and/or modify it under the terms of the Apache v2 license.

## Related Projects

ProjectGenerator is part of the larger GUCEF (Galaxy Unlimited Framework) ecosystem:
- **gucefCORE**: Core utilities and platform abstraction
- **gucefMT**: Multi-threading support
- **Build System**: Complete build automation for large C++ projects

---

**Copyright (C) Dinand Vanvelzen**

*ProjectGenerator: Reducing the complexity of build system management for large-scale C++ development.*
## Usage/Examples

```javascript
import Component from 'my-project'

function App() {
  return <Component />
}
```

