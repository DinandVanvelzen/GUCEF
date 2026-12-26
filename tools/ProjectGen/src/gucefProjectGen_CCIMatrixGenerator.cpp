/*
 *  ProjectGen: GUCEF module providing the business logic to generate module/project files
 *
 *  Copyright (C) 1998 - 2026.  Dinand Vanvelzen
 *
 *  Licensed under the Apache License, Version 2.0 (the "License");
 *  you may not use this file except in compliance with the License.
 *  You may obtain a copy of the License at
 *
 *    http://www.apache.org/licenses/LICENSE-2.0
 *
 *  Unless required by applicable law or agreed to in writing, software
 *  distributed under the License is distributed on an "AS IS" BASIS,
 *  WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 *  See the License for the specific language governing permissions and
 *  limitations under the License.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include "gucefCORE_Logging.h"
#include "dvcppstringutils.h"
#include "gucefProjectGen_CProjectInfo.h"
#include "gucefProjectGen_DataTypes.h"

#include "gucefProjectGen_CCIMatrixGenerator.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace PROJECTGEN {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

/**
 *  One entry of cihelpergen:Matrix:Toolchains: a compiler/platform/runner combination
 */
struct SMatrixToolchain
{
    CORE::CString id;
    CORE::CString platform;     // ProjectGen platform name the toolchain builds, for example linux64
    CORE::CString compiler;     // for example gcc, clang, msvc
    CORE::CString arch;         // for example x64, arm64
    CORE::CString runner;       // runs-on label of the CI runner that has this toolchain
    CORE::CString cmakeArgs;    // extra CMake configure arguments, shell expanded by the CI cell script
    CORE::CString products;     // the products the toolchain builds, space separated, empty: every product of its platform
    UInt32 minStandardYear;     // lowest C++ standard year the toolchain is asked to build, 0: no limit
    UInt32 maxStandardYear;     // highest C++ standard year, 0: no limit
    bool enabled;               // cells of disabled toolchains are not generated
};

typedef std::vector< SMatrixToolchain > TMatrixToolchainVector;

/*-------------------------------------------------------------------------*/

CORE::CString
JsonString( const CORE::CString& value )
{GUCEF_TRACE;

    CORE::CString out = "\"";
    for ( UInt32 i=0; i<value.Length(); ++i )
    {
        char c = value[ i ];
        switch ( c )
        {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:   out += c; break;
        }
    }
    out += '"';
    return out;
}

/*-------------------------------------------------------------------------*/

CORE::CString
Trimmed( const CORE::CString& value )
{GUCEF_TRACE;

    return value.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

TStringVector
ParseList( const CORE::CString& list )
{GUCEF_TRACE;

    TStringVector result;
    TStringVector elements = list.ParseElements( ',', false );
    for ( size_t i=0; i<elements.size(); ++i )
    {
        CORE::CString element = Trimmed( elements[ i ] );
        if ( !element.IsNULLOrEmpty() )
            result.push_back( element );
    }
    return result;
}

/*-------------------------------------------------------------------------*/

CORE::CString
ToolchainParam( const CORE::CValueList& params ,
                const CORE::CString& id        ,
                const char* key                ,
                const CORE::CString& defaultValue )
{GUCEF_TRACE;

    return params.GetValueAlways( "cihelpergen:Matrix:Toolchain:" + id + ':' + key ).AsString( defaultValue, true );
}

/*-------------------------------------------------------------------------*/

void
LoadToolchains( const CORE::CValueList& params, TMatrixToolchainVector& toolchains )
{GUCEF_TRACE;

    TStringVector ids = ParseList( params.GetValueAlways( "cihelpergen:Matrix:Toolchains" ).AsString( "gcc-linux-x64,clang-linux-x64", true ) );
    for ( size_t i=0; i<ids.size(); ++i )
    {
        SMatrixToolchain toolchain;
        toolchain.id = ids[ i ];
        toolchain.platform = ToolchainParam( params, toolchain.id, "Platform", "linux64" );
        toolchain.compiler = ToolchainParam( params, toolchain.id, "Compiler", CORE::CString::Empty );
        toolchain.arch = ToolchainParam( params, toolchain.id, "Arch", "x64" );
        toolchain.runner = ToolchainParam( params, toolchain.id, "Runner", "gucef-linux" );
        toolchain.cmakeArgs = ToolchainParam( params, toolchain.id, "CMakeArgs", CORE::CString::Empty );
        toolchain.products = ToolchainParam( params, toolchain.id, "Products", CORE::CString::Empty ).ReplaceChar( ',', ' ' );
        toolchain.minStandardYear = CppStandardToYear( ToolchainParam( params, toolchain.id, "MinCppStandard", CORE::CString::Empty ) );
        toolchain.maxStandardYear = CppStandardToYear( ToolchainParam( params, toolchain.id, "MaxCppStandard", CORE::CString::Empty ) );
        toolchain.enabled = CORE::StringToBool( ToolchainParam( params, toolchain.id, "Enabled", "true" ), true );
        toolchains.push_back( toolchain );
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CellToJson( const SMatrixToolchain& toolchain, UInt32 standardYear, const CORE::CString& buildType )
{GUCEF_TRACE;

    CORE::CString standardName = CppStandardYearToName( standardYear );
    return "{ \"id\": " + JsonString( toolchain.id + "-cxx" + standardName + '-' + buildType ) +
           ", \"toolchain\": " + JsonString( toolchain.id ) +
           ", \"platform\": " + JsonString( toolchain.platform ) +
           ", \"compiler\": " + JsonString( toolchain.compiler ) +
           ", \"arch\": " + JsonString( toolchain.arch ) +
           ", \"runner\": " + JsonString( toolchain.runner ) +
           ", \"cppStandard\": " + JsonString( standardName ) +
           ", \"cppStandardYear\": " + CORE::ToString( standardYear ) +
           ", \"buildType\": " + JsonString( buildType ) +
           ", \"cmakeArgs\": " + JsonString( toolchain.cmakeArgs ) +
           ( toolchain.products.IsNULLOrEmpty() ? CORE::CString::Empty : ", \"productFilter\": " + JsonString( toolchain.products ) ) + " }";
}

/*-------------------------------------------------------------------------*/

bool
WriteMatrixJson( const TMatrixToolchainVector& toolchains ,
                 const TStringVector& standards           ,
                 const TStringVector& buildTypes          ,
                 const CORE::CString& matrixDir           )
{GUCEF_TRACE;

    CORE::CString json = "{\n  \"cppStandards\": [";
    for ( size_t i=0; i<standards.size(); ++i )
        json += ( i > 0 ? ", " : "" ) + JsonString( CppStandardYearToName( CppStandardToYear( standards[ i ] ) ) );
    json += "],\n  \"buildTypes\": [";
    for ( size_t i=0; i<buildTypes.size(); ++i )
        json += ( i > 0 ? ", " : "" ) + JsonString( buildTypes[ i ] );
    json += "],\n  \"toolchains\": [\n";

    for ( size_t i=0; i<toolchains.size(); ++i )
    {
        const SMatrixToolchain& t = toolchains[ i ];
        json += "    { \"id\": " + JsonString( t.id ) + ", \"platform\": " + JsonString( t.platform ) +
                ", \"compiler\": " + JsonString( t.compiler ) + ", \"arch\": " + JsonString( t.arch ) +
                ", \"runner\": " + JsonString( t.runner ) + ", \"enabled\": " + ( t.enabled ? "true" : "false" ) + " }";
        json += ( i + 1 < toolchains.size() ) ? ",\n" : "\n";
    }
    json += "  ],\n  \"cells\": [\n";

    bool firstCell = true;
    for ( size_t i=0; i<toolchains.size(); ++i )
    {
        const SMatrixToolchain& toolchain = toolchains[ i ];
        if ( !toolchain.enabled )
            continue;

        for ( size_t s=0; s<standards.size(); ++s )
        {
            UInt32 year = CppStandardToYear( standards[ s ] );
            if ( 0 == year )
            {
                GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Ignoring unknown C++ standard: " + standards[ s ] );
                continue;
            }
            if ( ( 0 != toolchain.minStandardYear && year < toolchain.minStandardYear ) ||
                 ( 0 != toolchain.maxStandardYear && year > toolchain.maxStandardYear )  )
                continue;

            for ( size_t b=0; b<buildTypes.size(); ++b )
            {
                json += ( firstCell ? "    " : ",\n    " ) + CellToJson( toolchain, year, buildTypes[ b ] );
                firstCell = false;
            }
        }
    }
    json += "\n  ]\n}\n";

    CORE::CString path = CORE::CombinePath( matrixDir, "matrix.json" );
    if ( !CORE::WriteStringAsTextFile( path, json ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Failed to write " + path );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Wrote " + path );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
WriteProductsJson( const CProjectInfo& projectInfo                  ,
                   const CProjectTargetInfoBundle& targets          ,
                   const CORE::CString::StringSet& platformFilter   ,
                   const CORE::CString& pathToTargetsOutputDir      ,
                   const CORE::CString& pathToCMakeTargetsOutputDir ,
                   const CORE::CString& matrixDir                   ,
                   const TStringVector& productPrefixes             ,
                   const TStringVector& excludedProducts            )
{GUCEF_TRACE;

    CORE::CString targetsDir = pathToTargetsOutputDir.ReplaceChar( '\\', '/' );
    CORE::CString cmakeDir = pathToCMakeTargetsOutputDir.ReplaceChar( '\\', '/' );

    CORE::CString json = "{\n  \"products\": [\n";
    bool first = true;
    CProjectTargetInfoBundle::TProjectTargetInfoPtrMapMap::const_iterator i = targets.GetAllTargets().begin();
    while ( i != targets.GetAllTargets().end() )
    {
        const CORE::CString& targetName = (*i).first;
        const CProjectTargetInfoBundle::TProjectTargetInfoPtrMap& targetsPerPlatform = (*i).second;

        // Only the configured kinds of targets are products: building every executable separately recompiles the shared modules for each
        bool isProduct = productPrefixes.empty();
        for ( size_t p=0; p<productPrefixes.size() && !isProduct; ++p )
            isProduct = 0 == targetName.HasSubstr( productPrefixes[ p ], true );
        for ( size_t p=0; p<excludedProducts.size() && isProduct; ++p )
            isProduct = targetName != excludedProducts[ p ];
        if ( !isProduct )
        {
            ++i;
            continue;
        }

        CProjectTargetInfoBundle::TProjectTargetInfoPtrMap::const_iterator n = targetsPerPlatform.begin();
        while ( n != targetsPerPlatform.end() )
        {
            const CORE::CString& platformName = (*n).first;
            if ( platformFilter.find( platformName ) != platformFilter.end() )
            {
                const CProjectTargetInfoPtr& targetInfo = (*n).second;

                // The target needs the highest minimum standard of any module it links
                UInt32 minYear = 0;
                TModuleInfoEntryPtrSet::const_iterator m = targetInfo->modules.begin();
                while ( m != targetInfo->modules.end() )
                {
                    UInt32 year = projectInfo.GetEffectiveMinCppStandardYear( (*m), platformName );
                    if ( year > minYear )
                        minYear = year;
                    ++m;
                }

                json += first ? "    " : ",\n    ";
                first = false;
                json += "{ \"name\": " + JsonString( targetName ) +
                        ", \"platform\": " + JsonString( platformName ) +
                        ", \"minCppStandard\": " + JsonString( CppStandardYearToName( minYear ) ) +
                        ", \"minCppStandardYear\": " + CORE::ToString( minYear ) +
                        ", \"project\": " + JsonString( cmakeDir + '/' + targetName ) +
                        ", \"globpaths\": " + JsonString( targetsDir + '/' + platformName + '/' + targetName + "/globpaths.txt" ) + " }";
            }
            ++n;
        }
        ++i;
    }
    json += "\n  ]\n}\n";

    CORE::CString path = CORE::CombinePath( matrixDir, "products.json" );
    if ( !CORE::WriteStringAsTextFile( path, json ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Failed to write " + path );
        return false;
    }
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Wrote " + path );
    return true;
}

/*-------------------------------------------------------------------------*/

/**
 *  The job that builds and pushes container images. It does not depend on the matrix: the repository holds many products,
 *  and each image is published when the packages of its own program could be made.
 *  Emitted only when cihelpergen:Matrix:Images is true. The plan job decides which images are built (ci_image_plan.py):
 *  those that changed or are missing from the registry, or those the dispatch input 'images' names. The hand maintained
 *  list of buildable images is <Matrix:Dir>/images.json. Published images go to the registry of the repository variable
 *  CI_IMAGE_REGISTRY when it is set.
 */
CORE::CString
GenerateImagesJob( const CORE::CValueList& params        ,
                   const CORE::CString& checkout         ,
                   const CORE::CString& pushBranchList   ,
                   const CORE::CString& reportOwner      ,
                   const CORE::CString& matrixDir        )
{GUCEF_TRACE;

    CORE::CString runner = params.GetValueAlways( "cihelpergen:Matrix:ImageRunnerLabel" ).AsString( "gucef-oci", true );
    // Empty host: ci_image.sh takes host and port of the server URL of the run
    CORE::CString registryHost = params.GetValueAlways( "cihelpergen:Matrix:ImageRegistryHost" ).AsString( CORE::CString::Empty, true );
    // Without a configured owner the packages go to the owner of the repository the run is in
    CORE::CString registryOwner = params.GetValueAlways( "cihelpergen:Matrix:ImageRegistryOwner" ).AsString( "${{ github.repository_owner }}", true );
    CORE::CString registryUser = params.GetValueAlways( "cihelpergen:Matrix:ImageRegistryUser" ).AsString( "ci-bot", true );
    CORE::CString scratchOwner = params.GetValueAlways( "cihelpergen:Matrix:ScratchPackageOwner" ).AsString( "ci-scratch", true );

    return
        "\n"
        "  images:\n"
        "    needs: [plan, packages]\n"
        "    if: always() && needs.plan.outputs.images != ''\n"
        "    runs-on: " + runner + "\n"
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "        with:\n"
        "          fetch-depth: 0\n"
        "      - name: Build and push the images of the plan\n"
        "        shell: sh\n"
        "        env:\n"
        "          CI_RUN_ID: ${{ github.run_id }}\n"
        "          CI_SERVER_URL: ${{ github.server_url }}\n"
        "          CI_REF: ${{ github.ref }}\n"
        "          CI_SHA: ${{ github.sha }}\n"
        "          CI_IMAGES: ${{ needs.plan.outputs.images }}\n"
        "          CI_PUSH_BRANCHES: '" + pushBranchList + "'\n"
        "          CI_MATRIX_DIR: " + matrixDir + "\n"
        "          CI_IMAGE_REGISTRY: ${{ vars.CI_IMAGE_REGISTRY }}\n"
        "          CI_IMAGE_REGISTRY_USER: ${{ vars.CI_IMAGE_REGISTRY_USER }}\n"
        "          CI_IMAGE_REGISTRY_TOKEN: ${{ secrets.CI_IMAGE_REGISTRY_TOKEN }}\n"
        "          CI_REGISTRY_HOST: '" + registryHost + "'\n"
        "          CI_REGISTRY_OWNER: '" + registryOwner + "'\n"
        "          CI_SCRATCH_OWNER: ${{ vars.CI_SCRATCH_OWNER || '" + scratchOwner + "' }}\n"
        "          CI_REGISTRY_USER: ${{ vars.CI_REGISTRY_USER || '" + registryUser + "' }}\n"
        "          CI_DEB_DISTRIBUTION: ${{ needs.packages.outputs.distribution }}\n"
        "          CI_PACKAGE_MANIFEST: ${{ needs.packages.outputs.manifest }}\n"
        "          CI_PACKAGE_BLOCKED: ${{ needs.packages.outputs.blocked }}\n"
        "          CI_PUBLISH_FAILED_TESTS: ${{ github.event_name == 'workflow_dispatch' && inputs.publishFailedTests || vars.CI_PUBLISH_FAILED_TESTS }}\n"
        "          CI_REGISTRY_TOKEN: ${{ secrets.CI_REGISTRY_TOKEN }}\n"
        "          CI_REPORT_UPLOAD_URL: ${{ github.server_url }}/api/packages/" + reportOwner + "/generic\n"
        "          CI_REPORT_TOKEN: ${{ secrets.CI_REPORT_TOKEN }}\n"
        "          CI_TOOL: FORGEJO-ACTIONS\n"
        "        run: |\n"
        "          if ! command -v bash >/dev/null 2>&1; then\n"
        "            if command -v apk >/dev/null 2>&1; then apk add --no-cache bash; elif command -v apt-get >/dev/null 2>&1; then apt-get update -qq && apt-get install -y -qq bash; fi\n"
        "          fi\n"
        "          command -v bash >/dev/null 2>&1 || { echo \"bash is missing on the image runner and could not be installed\"; exit 1; }\n"
        "          bash projects/CI/scripts/ci_image.sh\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  The job that builds the executable targets a run asks for and uploads a Debian package per target (ci_deb.sh). The
 *  container images are made from these packages, so the images job needs this one. Emitted only when
 *  cihelpergen:Matrix:DebianPackages is true.
 */
CORE::CString
GeneratePackagesJob( const CORE::CValueList& params      ,
                     const CORE::CString& checkout       ,
                     const CORE::CString& pushBranchList ,
                     const CORE::CString& reportOwner    ,
                     const CORE::CString& matrixDir      )
{GUCEF_TRACE;

    CORE::CString runner = params.GetValueAlways( "cihelpergen:Matrix:PackageRunnerLabel" ).AsString( "gucef-linux", true );
    CORE::CString scratchOwner = params.GetValueAlways( "cihelpergen:Matrix:ScratchPackageOwner" ).AsString( "ci-scratch", true );

    return
        "\n"
        "  packages:\n"
        "    needs: plan\n"
        "    if: always() && (needs.plan.outputs.packages != '' || needs.plan.outputs.images != '')\n"
        "    runs-on: " + runner + "\n"
        "    outputs:\n"
        "      distribution: ${{ steps.packages.outputs.distribution }}\n"
        "      manifest: ${{ steps.packages.outputs.manifest }}\n"
        "      blocked: ${{ steps.packages.outputs.blocked }}\n"
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "        with:\n"
        "          fetch-depth: 0\n"
        "      - id: packages\n"
        "        name: Build and upload the Debian packages\n"
        "        env:\n"
        "          CI_RUN_ID: ${{ github.run_id }}\n"
        "          CI_SERVER_URL: ${{ github.server_url }}\n"
        "          CI_REF: ${{ github.ref }}\n"
        "          CI_SHA: ${{ github.sha }}\n"
        "          CI_PACKAGES: ${{ needs.plan.outputs.packages }}\n"
        "          CI_IMAGES: ${{ needs.plan.outputs.images }}\n"
        "          CI_PUSH_BRANCHES: '" + pushBranchList + "'\n"
        "          CI_MATRIX_DIR: " + matrixDir + "\n"
        "          CI_PACKAGE_OWNER: ${{ github.repository_owner }}\n"
        "          CI_SCRATCH_OWNER: ${{ vars.CI_SCRATCH_OWNER || '" + scratchOwner + "' }}\n"
        "          CI_PACKAGE_TOKEN: ${{ secrets.CI_REGISTRY_TOKEN }}\n"
        "          CI_PUBLISH_FAILED_TESTS: ${{ github.event_name == 'workflow_dispatch' && inputs.publishFailedTests || vars.CI_PUBLISH_FAILED_TESTS }}\n"
        "          CI_REPORT_UPLOAD_URL: ${{ github.server_url }}/api/packages/" + reportOwner + "/generic\n"
        "          CI_REPORT_TOKEN: ${{ secrets.CI_REPORT_TOKEN }}\n"
        "        run: bash projects/CI/scripts/ci_deb.sh\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  The job that builds the packages of one feed type (Conan, RPM, NuGet or Cargo) and uploads them to the registry of
 *  Forgejo with the script of that type (ci_conan.sh, ci_rpm.sh, ci_nuget.sh, ci_cargo.sh). Emitted only when the key
 *  cihelpergen:Matrix:ConanPackages, RpmPackages, NugetPackages or CargoPackages is true. It takes the same inputs and
 *  variables as the Debian package job and runs beside it. feedUrlPrefix is the prefix of the repository variables that
 *  hold the feed URLs ("CONAN_FEED"), empty when the feed is always the registry of the owner. runnerKey, defaultRunner
 *  and extraEnv (ready made lines of the env block) are for a job that needs another runner or more variables.
 *  With cihelpergen:Matrix:ConanPackagesMacOs there is a second Conan job, 'conan-macos', on the runner
 *  cihelpergen:Matrix:ConanMacOsRunnerLabel (default gucef-macos): the packages of macOS have package ids and package sets
 *  of their own.
 */
CORE::CString
GenerateFeedPackagesJob( const CORE::CValueList& params      ,
                         const CORE::CString& checkout       ,
                         const CORE::CString& pushBranchList ,
                         const CORE::CString& reportOwner    ,
                         const CORE::CString& matrixDir      ,
                         const CORE::CString& jobId          ,
                         const CORE::CString& label          ,
                         const CORE::CString& script         ,
                         const CORE::CString& feedUrlPrefix  ,
                         const CORE::CString& runnerKey      = "cihelpergen:Matrix:PackageRunnerLabel" ,
                         const CORE::CString& defaultRunner  = "gucef-linux"                           ,
                         const CORE::CString& extraEnv       = CORE::CString::Empty                    )
{GUCEF_TRACE;

    CORE::CString runner = params.GetValueAlways( runnerKey ).AsString( defaultRunner, true );
    CORE::CString scratchOwner = params.GetValueAlways( "cihelpergen:Matrix:ScratchPackageOwner" ).AsString( "ci-scratch", true );

    CORE::CString feedVars;
    if ( !feedUrlPrefix.IsNULLOrEmpty() )
    {
        feedVars =
            "          " + feedUrlPrefix + "_URL: ${{ vars." + feedUrlPrefix + "_URL }}\n"
            "          " + feedUrlPrefix + "_SCRATCH_URL: ${{ vars." + feedUrlPrefix + "_SCRATCH_URL }}\n";
    }

    return
        "\n"
        "  " + jobId + ":\n"
        "    needs: plan\n"
        "    if: always() && needs.plan.outputs.packages != ''\n"
        "    runs-on: " + runner + "\n"
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "        with:\n"
        "          fetch-depth: 0\n"
        "      - name: Build and upload the " + label + " packages\n"
        "        env:\n"
        "          CI_RUN_ID: ${{ github.run_id }}\n"
        "          CI_SERVER_URL: ${{ github.server_url }}\n"
        "          CI_REF: ${{ github.ref }}\n"
        "          CI_SHA: ${{ github.sha }}\n"
        "          CI_PACKAGES: ${{ needs.plan.outputs.packages }}\n"
        "          CI_PUSH_BRANCHES: '" + pushBranchList + "'\n"
        "          CI_MATRIX_DIR: " + matrixDir + "\n"
        "          CI_PACKAGE_OWNER: ${{ github.repository_owner }}\n"
        "          CI_SCRATCH_OWNER: ${{ vars.CI_SCRATCH_OWNER || '" + scratchOwner + "' }}\n"
        "          CI_PACKAGE_USER: ${{ vars.CI_REGISTRY_USER || 'ci-bot' }}\n"
        "          CI_PACKAGE_TOKEN: ${{ secrets.CI_REGISTRY_TOKEN }}\n" +
        feedVars +
        "          CI_PUBLISH_FAILED_TESTS: ${{ github.event_name == 'workflow_dispatch' && inputs.publishFailedTests || vars.CI_PUBLISH_FAILED_TESTS }}\n"
        "          CI_REPORT_UPLOAD_URL: ${{ github.server_url }}/api/packages/" + reportOwner + "/generic\n"
        "          CI_REPORT_TOKEN: ${{ secrets.CI_REPORT_TOKEN }}\n" +
        extraEnv +
        "        run: bash projects/CI/scripts/" + script + "\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  The job that runs the tests of the package provider plugins of ProjectGenerator against local package servers
 *  (projects/CI/packages/test_all_providers.sh: Debian, Conan, RPM, NuGet and Cargo). It is a job of its own: it needs
 *  no plan and no matrix cell, publishes no package and uploads a report like those of the cells. It runs on every push and on a manual run.
 *  Emitted only when cihelpergen:Matrix:PackageProviderTests is true. The script is
 *  cihelpergen:Matrix:PackageProviderTestScript.
 */
CORE::CString
GeneratePackageProviderTestsJob( const CORE::CValueList& params, const CORE::CString& checkout )
{GUCEF_TRACE;

    CORE::CString runner = params.GetValueAlways( "cihelpergen:Matrix:PackageRunnerLabel" ).AsString( "gucef-linux", true );
    CORE::CString script = params.GetValueAlways( "cihelpergen:Matrix:PackageProviderTestScript" ).AsString( "projects/CI/packages/test_all_providers.sh", true );
    CORE::CString reportOwner = params.GetValueAlways( "cihelpergen:Matrix:ReportPackageOwner" ).AsString( "ci-bot", true );

    return
        "\n"
        "  package-providers:\n"
        "    if: github.event_name == 'push' || github.event_name == 'workflow_dispatch'\n"
        "    runs-on: " + runner + "\n"
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "      - name: Test the package providers against local package servers\n"
        "        env:\n"
        "          CI_RUN_ID: ${{ github.run_id }}\n"
        "          CI_REPORT_UPLOAD_URL: ${{ github.server_url }}/api/packages/" + reportOwner + "/generic\n"
        "          CI_REPORT_TOKEN: ${{ secrets.CI_REPORT_TOKEN }}\n"
        "        run: bash " + script + "\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  The settings of a workflow of a project in a subdirectory of its repository, or with its CI scripts in another
 *  checkout. Each is empty by default, which leaves the workflow as it is:
 *    cihelpergen:Matrix:ScriptsDir         dir of the CI scripts in the steps that run them, instead of projects/CI/scripts
 *                                          (it may hold a variable that the shell of the step expands: $GUCEF_HOME/...)
 *    cihelpergen:Matrix:PrepareCommand     a step 'Prepare' after the checkout of every job, which runs this command
 *    cihelpergen:Matrix:WorkingDirectory   the dir of the repository the steps run in
 *    cihelpergen:Matrix:Inputs             extra workflow_dispatch inputs, comma separated, each with
 *                                          cihelpergen:Matrix:Input:<name>:Description and :Default. Every job has the
 *                                          value as CI_INPUT_<NAME>: the input of a manual run, else the repository
 *                                          variable CI_<NAME>
 */
/**
 *  The job that builds Windows NSIS multi-component installers (projects/NSIS/<id>/installer-manifest.json,
 *  generated by the nsis generator of ProjectGenerator) and uploads them to the Forgejo generic package registry
 *  via ci_nsis.ps1. Emitted only when cihelpergen:Matrix:NsisInstallers is true.
 */
CORE::CString
GenerateNsisInstallersJob( const CORE::CValueList& params      ,
                           const CORE::CString& checkout       ,
                           const CORE::CString& pushBranchList ,
                           const CORE::CString& reportOwner    ,
                           const CORE::CString& matrixDir      )
{GUCEF_TRACE;

    CORE::CString runner = params.GetValueAlways( "cihelpergen:Matrix:NsisRunnerLabel" ).AsString( "gucef-windows", true );
    CORE::CString nsisDir = params.GetValueAlways( "cihelpergen:Matrix:NsisDir" ).AsString( "projects/NSIS", true ).ReplaceChar( '\\', '/' );
    CORE::CString scratchOwner = params.GetValueAlways( "cihelpergen:Matrix:ScratchPackageOwner" ).AsString( "ci-scratch", true );
    CORE::CString winPrepareCommand = params.GetValueAlways( "cihelpergen:Matrix:WindowsPrepareCommand" ).AsString( CORE::CString::Empty, true );
    CORE::CString scriptsDir = params.GetValueAlways( "cihelpergen:Matrix:ScriptsDir" ).AsString( CORE::CString::Empty, true ).ReplaceChar( '\\', '/' );

    // Convert shell-style $GUCEF_HOME/... to PowerShell $env:GUCEF_HOME\...
    CORE::CString psScriptPath;
    if ( !scriptsDir.IsNULLOrEmpty() )
    {
        psScriptPath = scriptsDir.ReplaceSubstr( "${GUCEF_HOME}", "$env:GUCEF_HOME" )
                                 .ReplaceSubstr( "$GUCEF_HOME", "$env:GUCEF_HOME" )
                                 .ReplaceChar( '/', '\\' ) + "\\ci_nsis.ps1";
    }
    else
    {
        psScriptPath = "projects\\CI\\scripts\\ci_nsis.ps1";
    }

    CORE::CString prepareStep;
    if ( !winPrepareCommand.IsNULLOrEmpty() )
    {
        prepareStep =
            "      - name: Prepare\n"
            "        shell: powershell\n"
            "        run: " + winPrepareCommand + "\n";
    }

    return
        "\n"
        "  nsis:\n"
        "    needs: plan\n"
        "    if: always() && needs.plan.outputs.packages != ''\n"
        "    runs-on: " + runner + "\n"
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "        with:\n"
        "          fetch-depth: 0\n" +
        prepareStep +
        "      - name: Build and upload the Windows NSIS installers\n"
        "        shell: powershell\n"
        "        env:\n"
        "          CI_RUN_ID: ${{ github.run_id }}\n"
        "          CI_SERVER_URL: ${{ github.server_url }}\n"
        "          CI_REF: ${{ github.ref }}\n"
        "          CI_SHA: ${{ github.sha }}\n"
        "          CI_PACKAGES: ${{ needs.plan.outputs.packages }}\n"
        "          CI_PUSH_BRANCHES: '" + pushBranchList + "'\n"
        "          CI_MATRIX_DIR: " + matrixDir + "\n"
        "          CI_NSIS_DIR: " + nsisDir + "\n"
        "          CI_PACKAGE_OWNER: ${{ github.repository_owner }}\n"
        "          CI_SCRATCH_OWNER: ${{ vars.CI_SCRATCH_OWNER || '" + scratchOwner + "' }}\n"
        "          CI_PACKAGE_USER: ${{ vars.CI_REGISTRY_USER || 'ci-bot' }}\n"
        "          CI_PACKAGE_TOKEN: ${{ secrets.CI_REGISTRY_TOKEN }}\n"
        "          CI_REPORT_UPLOAD_URL: ${{ github.server_url }}/api/packages/" + reportOwner + "/generic\n"
        "          CI_REPORT_TOKEN: ${{ secrets.CI_REPORT_TOKEN }}\n"
        "        run: powershell -NoProfile -NonInteractive -ExecutionPolicy Bypass -File \"" + psScriptPath + "\"\n";
}

/*-------------------------------------------------------------------------*/

CORE::CString
ApplyWorkflowSettings( const CORE::CValueList& params, const CORE::CString& workflow )
{GUCEF_TRACE;

    CORE::CString yml = workflow;

    CORE::CString scriptsDir = params.GetValueAlways( "cihelpergen:Matrix:ScriptsDir" ).AsString( CORE::CString::Empty, true ).ReplaceChar( '\\', '/' );
    if ( !scriptsDir.IsNULLOrEmpty() )
    {
        yml = yml.ReplaceSubstr( "bash projects/CI/scripts/", "bash " + scriptsDir + "/" );
        yml = yml.ReplaceSubstr( "python3 projects/CI/scripts/", "python3 " + scriptsDir + "/" );
    }

    CORE::CString prepareCommand = params.GetValueAlways( "cihelpergen:Matrix:PrepareCommand" ).AsString( CORE::CString::Empty, true );
    if ( !prepareCommand.IsNULLOrEmpty() )
    {
        // after each checkout step and its 'with' block
        static const CORE::CString stepStart = "      - ";
        static const CORE::CString stepBody = "        ";
        CORE::CString::StringVector lines = yml.ParseElements( '\n', true );
        CORE::CString result;
        for ( size_t i=0; i<lines.size(); ++i )
        {
            result += lines[ i ];
            if ( i+1 < lines.size() )
                result += '\n';
            if ( lines[ i ].StartsWith( stepStart + "uses: " ) && 0 <= lines[ i ].HasSubstr( "checkout", true ) )
            {
                while ( i+1 < lines.size() && lines[ i+1 ].StartsWith( stepBody ) )
                {
                    ++i;
                    result += lines[ i ] + '\n';
                }
                // Do not inject the bash PrepareCommand if the job already has its own Prepare step or runs PowerShell (e.g. Windows nsis job)
                bool alreadyHasPrepare = ( i+1 < lines.size() && lines[ i+1 ] == ( stepStart + "name: Prepare" ) );
                bool isPowerShellJob = false;
                for ( size_t k = i+1; k < lines.size(); ++k )
                {
                    if ( !lines[ k ].IsNULLOrEmpty() && !lines[ k ].StartsWith( "    " ) )
                        break;
                    if ( 0 <= lines[ k ].HasSubstr( "shell: powershell", true ) )
                    {
                        isPowerShellJob = true;
                        break;
                    }
                }
                if ( !alreadyHasPrepare && !isPowerShellJob )
                    result += stepStart + "name: Prepare\n" + stepBody + "run: " + prepareCommand + "\n";
            }
        }
        yml = result;
    }

    CORE::CString jobsHeader;
    CORE::CString workingDirectory = params.GetValueAlways( "cihelpergen:Matrix:WorkingDirectory" ).AsString( CORE::CString::Empty, true ).ReplaceChar( '\\', '/' );
    if ( !workingDirectory.IsNULLOrEmpty() )
        jobsHeader += "defaults:\n  run:\n    working-directory: " + workingDirectory + "\n\n";

    TStringVector inputs = ParseList( params.GetValueAlways( "cihelpergen:Matrix:Inputs" ).AsString( CORE::CString::Empty, true ) );
    if ( !inputs.empty() )
    {
        CORE::CString inputsText;
        CORE::CString envText = "env:\n";
        TStringVector::const_iterator i = inputs.begin();
        while ( i != inputs.end() )
        {
            const CORE::CString& name = (*i);
            CORE::CString description = params.GetValueAlways( "cihelpergen:Matrix:Input:" + name + ":Description" ).AsString( name, true );
            CORE::CString defaultValue = params.GetValueAlways( "cihelpergen:Matrix:Input:" + name + ":Default" ).AsString( CORE::CString::Empty, true );
            inputsText += "      " + name + ":\n"
                          "        description: '" + description.ReplaceSubstr( "'", "''" ) + "'\n"
                          "        required: false\n"
                          "        default: '" + defaultValue.ReplaceSubstr( "'", "''" ) + "'\n";
            envText += "  CI_INPUT_" + name.Uppercase() + ": ${{ inputs." + name + " || vars.CI_" + name.Uppercase() + " }}\n";
            ++i;
        }
        yml = yml.ReplaceSubstr( "  workflow_dispatch:\n    inputs:\n", "  workflow_dispatch:\n    inputs:\n" + inputsText );
        jobsHeader += envText + "\n";
    }

    if ( !jobsHeader.IsNULLOrEmpty() )
        yml = yml.ReplaceSubstr( "\njobs:\n", "\n" + jobsHeader + "jobs:\n" );
    return yml;
}

/*-------------------------------------------------------------------------*/

CORE::CString
GenerateNightlyWorkflow( const CORE::CValueList& params, const CORE::CString& pathToMatrixDir )
{GUCEF_TRACE;

    CORE::CString cron = params.GetValueAlways( "cihelpergen:Matrix:NightlyCron" ).AsString( "0 1 * * *", true );
    CORE::CString planRunner = params.GetValueAlways( "cihelpergen:Matrix:PlanRunner" ).AsString( "gucef-linux", true );
    CORE::CString checkout = params.GetValueAlways( "cihelpergen:ForgejoActionsCheckoutAction" ).AsString( "actions/checkout@v4", true );
    CORE::CString windowHours = params.GetValueAlways( "cihelpergen:Matrix:ChangeWindowHours" ).AsString( "25", true );
    CORE::CString dir = pathToMatrixDir.ReplaceChar( '\\', '/' );

    // Pushes (including commits fetched by a mirror sync) build what the push changed
    CORE::CString pushTrigger;
    CORE::CString pushBranchList;
    TStringVector branches = ParseList( params.GetValueAlways( "cihelpergen:Matrix:PushBranches" ).AsString( "master,main", true ) );
    if ( !branches.empty() )
    {
        pushTrigger = "  push:\n    branches:\n";
        for ( size_t i=0; i<branches.size(); ++i )
        {
            pushTrigger += "      - " + branches[ i ] + "\n";
            pushBranchList += ( i > 0 ? "," : "" ) + branches[ i ];
        }

        // Only pushes that change these paths of the repository, for a project in a subdirectory of its repository
        TStringVector paths = ParseList( params.GetValueAlways( "cihelpergen:Matrix:PushPaths" ).AsString( CORE::CString::Empty, true ) );
        if ( !paths.empty() )
        {
            pushTrigger += "    paths:\n";
            for ( size_t i=0; i<paths.size(); ++i )
                pushTrigger += "      - '" + paths[ i ] + "'\n";
        }
    }
    CORE::CString workflowName = params.GetValueAlways( "cihelpergen:Matrix:WorkflowName" ).AsString( "gucef-ci", true );

    // Each cell uploads its report and logs to the generic package registry of this owner when the
    // repository secret CI_REPORT_TOKEN exists (a token of a user that may write packages of the owner)
    CORE::CString reportOwner = params.GetValueAlways( "cihelpergen:Matrix:ReportPackageOwner" ).AsString( "ci-bot", true );

    // Optional package and image jobs: off by default, so the workflow of a configuration without the keys stays as it
    // was. The images are made from the packages
    bool packages = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:DebianPackages" ), false );
    bool conanPackages = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:ConanPackages" ), false );
    bool rpmPackages = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:RpmPackages" ), false );
    bool nugetPackages = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:NugetPackages" ), false );
    bool cargoPackages = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:CargoPackages" ), false );
    bool androidPackages = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:AndroidPackages" ), false );
    bool nsisInstallers = CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:NsisInstallers" ), false );
    CORE::CString packageKinds;
    if ( packages )      packageKinds += "Debian";
    if ( conanPackages ) packageKinds += ( packageKinds.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "Conan" );
    if ( rpmPackages )   packageKinds += ( packageKinds.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "RPM" );
    if ( nugetPackages ) packageKinds += ( packageKinds.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "NuGet" );
    if ( cargoPackages ) packageKinds += ( packageKinds.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "Cargo" );
    if ( androidPackages ) packageKinds += ( packageKinds.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "Android" );
    if ( nsisInstallers ) packageKinds += ( packageKinds.IsNULLOrEmpty() ? "" : ", " ) + CORE::CString( "NSIS" );
    bool images = packages && CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:Images" ), false );
    CORE::CString packagesHeader;
    CORE::CString packagesInput;
    // the outputs and the environment of the plan job that decide what is packaged and which images are built
    CORE::CString planOutputs;
    CORE::CString planEnv;
    if ( !packageKinds.IsNULLOrEmpty() )
    {
        packagesHeader =
            "# A manual run of a push branch without inputs does what the nightly run does.\n"
            "# Executable targets are built as one Debian package each: those of the input 'packages', else on the push branches\n"
            "# those of the repository variable CI_PUBLISH_PACKAGES. See projects/CI/scripts/ci_deb.sh. They are uploaded\n"
            "# with the repository secret CI_REGISTRY_TOKEN to the owner of the repository, or to the scratch owner (kept for a\n"
            "# day) when the ref is not a push branch. The tests of what is about to be published run first: a failed test holds\n"
            "# back its module and what depends on it, unless the input 'publishFailedTests' or, when that is empty, the\n"
            "# repository variable CI_PUBLISH_FAILED_TESTS is true.\n";
        planOutputs =
            "      packages: ${{ steps.plan.outputs.packages }}\n"
            "      images: ${{ steps.plan.outputs.images }}\n";
        planEnv =
            "          CI_PACKAGES: ${{ inputs.packages }}\n"
            "          CI_PUBLISH_PACKAGES: ${{ vars.CI_PUBLISH_PACKAGES }}\n";
        packagesInput =
            "      packages:\n"
            "        description: '" + packageKinds + " packages to build and upload: comma separated programs or executable targets, all, none; empty: as the nightly run, on other branches none'\n"
            "        required: false\n"
            "        default: ''\n"
            "      publishFailedTests:\n"
            "        description: 'true: publish packages and images even when tests of what they are made of fail (empty: as the nightly run)'\n"
            "        required: false\n"
            "        default: ''\n";
    }
    CORE::CString imagesHeader;
    CORE::CString imagesInput;
    if ( images )
    {
        imagesHeader =
            "# Container images (" + dir + "/images.json) are built on the image runner, each as soon as the packages of its\n"
            "# program exist, whatever the result of the matrix cells: on the push branches those that changed since their\n"
            "# 'latest' was built and those the registry does not have, else those of the input 'images'. See\n"
            "# projects/CI/scripts/ci_image_plan.py and ci_image.sh. They are pushed to the registry of the repository variable\n"
            "# CI_IMAGE_REGISTRY (set by infra/k3s/registry/install.sh), and those of other branches under the owner of the\n"
            "# packages. The job report is uploaded like the cell reports.\n";
        planEnv +=
            "          CI_IMAGES_ENABLED: 'true'\n"
            "          CI_IMAGES: ${{ inputs.images }}\n"
            "          CI_IMAGE_REGISTRY: ${{ vars.CI_IMAGE_REGISTRY }}\n"
            "          CI_IMAGE_REGISTRY_USER: ${{ vars.CI_IMAGE_REGISTRY_USER }}\n"
            "          CI_IMAGE_REGISTRY_TOKEN: ${{ secrets.CI_IMAGE_REGISTRY_TOKEN }}\n";
        imagesInput =
            "      images:\n"
            "        description: 'Container images to build and push: comma separated image names, all, none; empty: as the nightly run, the changed and the missing ones, on other branches none'\n"
            "        required: false\n"
            "        default: ''\n";
    }

    CORE::CString yml =
        "# AUTO GENERATED BY PROJECTGENERATOR CI HELPER\n"
        "#\n"
        "# Builds every enabled toolchain x C++ standard x build type cell for the products impacted by the changes:\n# on pushes (also commits fetched by a mirror sync) and nightly.\n"
        "# The cells come from " + dir + "/matrix.json, the targets from " + dir + "/products.json.\n"
        "# Manual runs (workflow_dispatch) select toolchains, C++ standards, products and the mode (build, or build and test);\n"
        "# on a branch other than the push branches (for example scratch/...) a manual run builds everything selected.\n"
        "# Every cell writes report.json and gzip compressed logs per product, see projects/CI/scripts/ci_cell.sh.\n" +
        packagesHeader +
        imagesHeader +
        "name: " + workflowName + "\n"
        "\n"
        "on:\n" +
        pushTrigger +
        "  schedule:\n"
        "    - cron: '" + cron + "'\n"
        "  workflow_dispatch:\n"
        "    inputs:\n"
        "      force:\n"
        "        description: 'Build everything regardless of changes? (true/false; empty: false on the push branches, true on other branches)'\n"
        "        required: false\n"
        "        default: ''\n"
        "      cppStandards:\n"
        "        description: 'Only these C++ standards, comma separated (empty: all)'\n"
        "        required: false\n"
        "        default: ''\n"
        "      toolchains:\n"
        "        description: 'Only these toolchains, comma separated (empty: all enabled)'\n"
        "        required: false\n"
        "        default: ''\n"
        "      products:\n"
        "        description: 'Only these products, comma separated (empty: all)'\n"
        "        required: false\n"
        "        default: ''\n"
        "      mode:\n"
        "        description: 'build: build only; test: build and run the test applications'\n"
        "        required: false\n"
        "        default: 'build'\n" +
        packagesInput +
        imagesInput +
        "\n"
        "jobs:\n"
        "  plan:\n"
        "    runs-on: " + planRunner + "\n"
        "    outputs:\n"
        "      cells: ${{ steps.plan.outputs.cells }}\n"
        "      any: ${{ steps.plan.outputs.any }}\n" +
        planOutputs +
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "        with:\n"
        "          fetch-depth: 0\n"
        "      - id: plan\n"
        "        env:\n"
        "          CI_BEFORE: ${{ github.event.before }}\n"
        "          CI_FORCE: ${{ inputs.force }}\n"
        "          CI_CPP_STANDARDS: ${{ inputs.cppStandards }}\n"
        "          CI_TOOLCHAINS: ${{ inputs.toolchains }}\n"
        "          CI_PRODUCTS: ${{ inputs.products }}\n"
        "          CI_MODE: ${{ inputs.mode }}\n"
        "          CI_EVENT: ${{ github.event_name }}\n"
        "          CI_REF: ${{ github.ref }}\n"
        "          CI_PUSH_BRANCHES: '" + pushBranchList + "'\n"
        "          CI_SINCE_HOURS: '" + windowHours + "'\n"
        "          CI_MATRIX_DIR: " + dir + "\n" +
        planEnv +
        "        run: python3 projects/CI/scripts/ci_plan.py\n"
        "\n"
        "  build:\n"
        "    needs: plan\n"
        "    if: needs.plan.outputs.any == 'true'\n"
        "    name: ${{ matrix.cell.id }}\n"
        "    runs-on: ${{ matrix.cell.runner }}\n"
        "    strategy:\n"
        "      fail-fast: false\n"
        "      matrix:\n"
        "        cell: ${{ fromJSON(needs.plan.outputs.cells) }}\n"
        "    steps:\n"
        "      - uses: " + checkout + "\n"
        "      - name: Build ${{ matrix.cell.id }}\n"
        "        env:\n"
        "          CELL_ID: ${{ matrix.cell.id }}\n"
        "          CELL_PLATFORM: ${{ matrix.cell.platform }}\n"
        "          CELL_COMPILER: ${{ matrix.cell.compiler }}\n"
        "          CELL_CPP_STANDARD: ${{ matrix.cell.cppStandard }}\n"
        "          CELL_BUILD_TYPE: ${{ matrix.cell.buildType }}\n"
        "          CELL_CMAKE_ARGS: ${{ matrix.cell.cmakeArgs }}\n"
        "          CELL_PRODUCTS: ${{ matrix.cell.products }}\n"
        "          CELL_MODE: ${{ matrix.cell.mode }}\n"
        "          CI_RUN_ID: ${{ github.run_id }}\n"
        "          CI_SERVER_URL: ${{ github.server_url }}\n"
        "          CI_REPORT_UPLOAD_URL: ${{ github.server_url }}/api/packages/" + reportOwner + "/generic\n"
        "          CI_REPORT_TOKEN: ${{ secrets.CI_REPORT_TOKEN }}\n"
        "          CI_TOOL: FORGEJO-ACTIONS\n"
        "        run: bash projects/CI/scripts/ci_cell.sh\n";

    if ( packages )
        yml += GeneratePackagesJob( params, checkout, pushBranchList, reportOwner, dir );

    if ( conanPackages )
        yml += GenerateFeedPackagesJob( params, checkout, pushBranchList, reportOwner, dir, "conan", "Conan", "ci_conan.sh", "CONAN_FEED" );

    if ( conanPackages && CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:ConanPackagesMacOs" ), false ) )
        yml += GenerateFeedPackagesJob( params, checkout, pushBranchList, reportOwner, dir, "conan-macos", "macOS Conan", "ci_conan.sh", "CONAN_FEED",
                                        "cihelpergen:Matrix:ConanMacOsRunnerLabel", "gucef-macos",
                                        "          CI_PACKAGE_PLATFORM: osx\n" );

    if ( rpmPackages )
        yml += GenerateFeedPackagesJob( params, checkout, pushBranchList, reportOwner, dir, "rpm", "RPM", "ci_rpm.sh", "" );

    if ( nugetPackages )
        yml += GenerateFeedPackagesJob( params, checkout, pushBranchList, reportOwner, dir, "nuget", "NuGet", "ci_nuget.sh", "NUGET_FEED" );

    if ( cargoPackages )
        yml += GenerateFeedPackagesJob( params, checkout, pushBranchList, reportOwner, dir, "cargo", "Cargo", "ci_cargo.sh", "CARGO_FEED" );

    if ( androidPackages )
    {
        // The signing key of the store upload: the secrets of the repository. Without them the files are signed with the
        // debug key, which is for side-loading only
        CORE::CString signingEnv =
            "          ANDROID_KEYSTORE_BASE64: ${{ secrets.ANDROID_KEYSTORE_BASE64 }}\n"
            "          ANDROID_KEYSTORE_PASSWORD: ${{ secrets.ANDROID_KEYSTORE_PASSWORD }}\n"
            "          ANDROID_KEY_ALIAS: ${{ secrets.ANDROID_KEY_ALIAS }}\n"
            "          ANDROID_KEY_PASSWORD: ${{ secrets.ANDROID_KEY_PASSWORD }}\n";
        yml += GenerateFeedPackagesJob( params, checkout, pushBranchList, reportOwner, dir, "android", "Android (APK and AAB)", "ci_android.sh", "",
                                        "cihelpergen:Matrix:AndroidRunnerLabel", "gucef-android", signingEnv );
    }

    if ( nsisInstallers )
        yml += GenerateNsisInstallersJob( params, checkout, pushBranchList, reportOwner, dir );

    if ( CORE::StringToBool( params.GetValueAlways( "cihelpergen:Matrix:PackageProviderTests" ), false ) )
        yml += GeneratePackageProviderTestsJob( params, checkout );

    if ( images )
        yml += GenerateImagesJob( params, checkout, pushBranchList, reportOwner, dir );

    return ApplyWorkflowSettings( params, yml );
}

/*-------------------------------------------------------------------------*/

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

bool
GenerateCIMatrix( const CProjectInfo& projectInfo                  ,
                  const CProjectTargetInfoBundle& targets          ,
                  const CORE::CString::StringSet& platformFilter   ,
                  const CORE::CString& pathToTargetsOutputDir      ,
                  const CORE::CString& pathToCMakeTargetsOutputDir ,
                  const CORE::CValueList& params                   )
{GUCEF_TRACE;

    if ( projectInfo.rootDirs.empty() )
        return false;

    CORE::CString matrixRelDir = params.GetValueAlways( "cihelpergen:Matrix:Dir" ).AsString( "projects/CI/matrix", true ).ReplaceChar( '\\', '/' );
    CORE::CString matrixDir = CORE::CombinePath( projectInfo.rootDirs[ 0 ], matrixRelDir );
    if ( !CORE::CreateDirs( matrixDir ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Failed to create directories. Dir path: " + matrixDir );
        return false;
    }

    TMatrixToolchainVector toolchains;
    LoadToolchains( params, toolchains );
    TStringVector standards = ParseList( params.GetValueAlways( "cihelpergen:Matrix:CppStandards" ).AsString( "98,11,14,17,20,23", true ) );
    TStringVector buildTypes = ParseList( params.GetValueAlways( "cihelpergen:Matrix:BuildTypes" ).AsString( "Release", true ) );

    // The matrix covers more platforms than the per target workflows do, so it has its own filter
    CORE::CString::StringSet matrixPlatformFilter = params.GetValueAlways( "cihelpergen:Matrix:PlatformFilter" ).AsString( CORE::CString::Empty, true ).ParseUniqueElements( ',', false );
    if ( matrixPlatformFilter.empty() )
        matrixPlatformFilter = platformFilter;

    bool totalSuccess = WriteMatrixJson( toolchains, standards, buildTypes, matrixDir );
    TStringVector productPrefixes = ParseList( params.GetValueAlways( "cihelpergen:Matrix:ProductPrefixes" ).AsString( "GUCEF_tag_", true ) );
    TStringVector excludedProducts = ParseList( params.GetValueAlways( "cihelpergen:Matrix:ExcludedProducts" ).AsString( "GUCEF_tag_obsolete", true ) );
    totalSuccess = WriteProductsJson( projectInfo, targets, matrixPlatformFilter, pathToTargetsOutputDir, pathToCMakeTargetsOutputDir, matrixDir, productPrefixes, excludedProducts ) && totalSuccess;

    // The workflow is written into every project root, same as the per target workflows, or into the root of the
    // repository that holds the project (cihelpergen:Matrix:WorkflowRootDir) when the project is a subdirectory of it
    CORE::CString workflowsDir = params.GetValueAlways( "cihelpergen:ForgejoActionsWorkflowsDir" ).AsString( ".forgejo/workflows", true );
    CORE::CString workflowFileName = params.GetValueAlways( "cihelpergen:Matrix:WorkflowName" ).AsString( "gucef-ci", true ) + ".yml";
    CORE::CString workflow = GenerateNightlyWorkflow( params, matrixRelDir );
    TStringVector workflowRootDirs = projectInfo.rootDirs;
    CORE::CString workflowRootDir = params.GetValueAlways( "cihelpergen:Matrix:WorkflowRootDir" ).AsString( CORE::CString::Empty, true );
    if ( !workflowRootDir.IsNULLOrEmpty() )
    {
        workflowRootDirs.clear();
        workflowRootDirs.push_back( CORE::RelativePath( workflowRootDir, true ) );
    }
    TStringVector::const_iterator m = workflowRootDirs.begin();
    while ( m != workflowRootDirs.end() )
    {
        CORE::CString dir = CORE::CombinePath( (*m), workflowsDir ).ReplaceChar( GUCEF_DIRSEPCHAROPPOSITE, GUCEF_DIRSEPCHAR );
        CORE::CString path = CORE::CombinePath( dir, workflowFileName );
        if ( CORE::CreateDirs( dir ) && CORE::WriteStringAsTextFile( path, workflow ) )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Wrote " + path );
        }
        else
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "GenerateCIMatrix: Failed to write " + path );
            totalSuccess = false;
        }
        ++m;
    }
    return totalSuccess;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace PROJECTGEN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
