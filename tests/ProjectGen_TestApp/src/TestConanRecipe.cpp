/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#include "gucefProjectGen_CDirCrawlingProjectInfoGatherer.h"
#define GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H
#endif /* GUCEF_PROJECTGEN_CDIRCRAWLINGPROJECTINFOGATHERER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTINFO_H
#include "gucefProjectGen_CProjectInfo.h"
#define GUCEF_PROJECTGEN_CPROJECTINFO_H
#endif /* GUCEF_PROJECTGEN_CPROJECTINFO_H ? */

#ifndef GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#include "gucefProjectGen_CConanRecipeGenerator.h"
#define GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCONANRECIPEGENERATOR_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestConanRecipe.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------*/

static bool
EnsureXmlCodecIsAvailable( void )
{GUCEF_TRACE;

    CORE::CCoreGlobal* coreGlobal = CORE::CCoreGlobal::Instance();
    CORE::CDStoreCodecRegistry::TDStoreCodecPtr xmlCodec;
    if ( coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false ) )
        return true;

    #ifdef GUCEF_DEBUG_MODE
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    #else
    CORE::CString firstPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML";
    CORE::CString secondPluginPath = "$MODULEDIR$/dstorepluginPARSIFALXML_d";
    #endif

    CORE::CPluginControl& pluginControl = coreGlobal->GetPluginControl();
    if ( !pluginControl.AddPluginFromDir( firstPluginPath, "test", true ) )
        pluginControl.AddPluginFromDir( secondPluginPath, "test", true );

    return coreGlobal->GetDStoreCodecRegistry().TryLookup( "xml", xmlCodec, false );
}

/*-------------------------------------------------------------------------*/

static bool
WriteTestFile( const CORE::CString& dir      ,
               const CORE::CString& filename ,
               const CORE::CString& content  )
{GUCEF_TRACE;

    if ( !CORE::CreateDirs( dir ) )
        return false;
    return CORE::WriteStringAsTextFile( CORE::CombinePath( dir, filename ), content );
}

/*-------------------------------------------------------------------------*/

static bool
WriteModule( const CORE::CString& rootDir   ,
             const CORE::CString& name      ,
             const CORE::CString& type      ,
             const CORE::CString& extraXml  )
{GUCEF_TRACE;

    CORE::CString dir = CORE::CombinePath( rootDir, name );
    return WriteTestFile( dir, "ModuleInfo.xml",
                          "<ModuleInfoEntry>\n"
                          "    <Module Name=\"" + name + "\" Type=\"" + type + "\" Platform=\"All\" >\n"
                          "    </Module>\n" + extraXml +
                          "</ModuleInfoEntry>\n" ) &&
           WriteTestFile( CORE::CombinePath( dir, "include" ), name + ".h", "/* public header */\n" ) &&
           WriteTestFile( CORE::CombinePath( dir, "src" ), name + ".cpp", "/* source */\n" );
}

/*-------------------------------------------------------------------------*/

/**
 *  Creates:
 *      ConanHdrs: header include location
 *      ConanLibA: shared library
 *      ConanLibB: shared library, depends on ConanLibA on linux64 only
 *      ConanStat: static library, depends on ConanLibA
 *      ConanExe:  executable
 *      Conan_Lib_C: shared library that depends on the static library ConanStat, and has underscores in its name
 */
static bool
CreateConanTestProject( const CORE::CString& rootDir )
{GUCEF_TRACE;

    return WriteModule( rootDir, "ConanHdrs", "HeaderIncludeLocation", "" ) &&
           WriteModule( rootDir, "ConanLibA", "SharedLibrary", "" ) &&
           WriteModule( rootDir, "ConanLibB", "SharedLibrary",
                        "    <Module Platform=\"linux64\" >\n"
                        "        <Dependencies>\n"
                        "            <Dependency Name=\"ConanLibA\" />\n"
                        "        </Dependencies>\n"
                        "    </Module>\n" ) &&
           WriteModule( rootDir, "ConanStat", "StaticLibrary",
                        "    <Module Platform=\"All\" >\n"
                        "        <Dependencies>\n"
                        "            <Dependency Name=\"ConanLibA\" />\n"
                        "        </Dependencies>\n"
                        "    </Module>\n" ) &&
           WriteModule( rootDir, "ConanExe", "Executable", "" ) &&
           WriteModule( rootDir, "Conan_Lib_C", "SharedLibrary",
                        "    <Module Platform=\"All\" >\n"
                        "        <Dependencies>\n"
                        "            <Dependency Name=\"ConanStat\" />\n"
                        "        </Dependencies>\n"
                        "    </Module>\n" );
}

/*-------------------------------------------------------------------------*/

/**
 *  A template with every placeholder the generator fills in, one per line
 */
static const char* g_recipeTemplate =
    "name = \"$#$PACKAGE_NAME$#$\"\n"
    "module = \"$#$MODULE$#$\"\n"
    "dir = \"$#$MODULE_DIR$#$\"\n"
    "type = \"$#$PACKAGE_TYPE$#$\"\n"
    "kind = \"$#$KIND$#$\"\n"
    "shared = $#$SHARED_DEFAULT$#$\n"
    "platforms = ( $#$PLATFORMS$#$ )\n"
    "requires = ( $#$REQUIRES$#$ )\n"
    "platform_requires = { $#$PLATFORM_REQUIRES$#$ }\n"
    "notshared = ( $#$NOT_SHARED_REQUIRES$#$ )\n"
    "support = ( $#$SUPPORT_REQUIRES$#$ )\n"
    "extra = ( $#$EXTRA_SOURCE_DIRS$#$ )\n";

/*-------------------------------------------------------------------------*/

static bool
Has( const CORE::CString& text, const CORE::CString& part )
{GUCEF_TRACE;

    return text.HasSubstr( part ) >= 0;
}

/*-------------------------------------------------------------------------*/

void
PerformConanRecipeTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "ConanRecipe" );

    GUCEF_TESTFW_TESTCASE( "Conan recipe: package names are lowercase and follow the names of the Debian packages" )
    try
    {
        ASSERT_TRUE( PROJECTGEN::CConanRecipeGenerator::GetPackageName( "gucefCORE" ) == "gucefcore" );
        ASSERT_TRUE( PROJECTGEN::CConanRecipeGenerator::GetPackageName( "gucefHeaders" ) == "gucefheaders" );
        ASSERT_TRUE( PROJECTGEN::CConanRecipeGenerator::GetPackageName( "gupAgentCore" ) == "gupagentcore" );
        ASSERT_TRUE( PROJECTGEN::CConanRecipeGenerator::GetPackageName( "dstorepluginJSONPARSER" ) == "gucef-dstorepluginjsonparser" );
        ASSERT_TRUE( PROJECTGEN::CConanRecipeGenerator::GetPackageName( "Ogre_Plugin" ) == "gucef-ogre-plugin" );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Conan recipe: shared, static and header modules get a recipe of their type, executables get none" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanRecipe" );
        ASSERT_TRUE( CreateConanTestProject( rootDir ) );

        PROJECTGEN::CProjectInfoPtr projectInfo = PROJECTGEN::CProjectInfo::CreateSharedObj();
        PROJECTGEN::CDirCrawlingProjectInfoGatherer infoGatherer;
        CORE::CValueList params;
        PROJECTGEN::TStringVector rootDirs;
        rootDirs.push_back( rootDir );
        ASSERT_TRUE( infoGatherer.GatherInfo( rootDirs, projectInfo, params ) );

        const CORE::CString recipeTemplate = g_recipeTemplate;

        CORE::CString libA = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanLibA" ), recipeTemplate );
        ASSERT_TRUE( Has( libA, "name = \"gucef-conanliba\"" ) );
        ASSERT_TRUE( Has( libA, "module = \"ConanLibA\"" ) );
        ASSERT_TRUE( Has( libA, "type = \"shared-library\"" ) );
        ASSERT_TRUE( Has( libA, "shared = True" ) );
        // every module of a CMake build has the common headers
        ASSERT_TRUE( Has( libA, "\"gucefHeaders\"" ) );
        ASSERT_FALSE( Has( libA, "$#$" ) );

        // the dependency on a platform only is a requirement of that platform only
        CORE::CString libB = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanLibB" ), recipeTemplate );
        ASSERT_TRUE( Has( libB, "platform_requires = { \"linux64\": ( \"ConanLibA\", ),  }" ) );
        ASSERT_FALSE( Has( libB, "requires = ( \"ConanLibA\"" ) );

        // the dependency on all platforms is a requirement
        CORE::CString stat = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanStat" ), recipeTemplate );
        ASSERT_TRUE( Has( stat, "type = \"static-library\"" ) );
        ASSERT_TRUE( Has( stat, "shared = False" ) );
        ASSERT_TRUE( Has( stat, "\"ConanLibA\"" ) );

        CORE::CString hdrs = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanHdrs" ), recipeTemplate );
        ASSERT_TRUE( Has( hdrs, "type = \"header-library\"" ) );
        ASSERT_TRUE( Has( hdrs, "kind = \"headers\"" ) );

        CORE::CString exe = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanExe" ), recipeTemplate );
        ASSERT_TRUE( exe.IsNULLOrEmpty() );

        CORE::CString underscores = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "Conan_Lib_C" ), recipeTemplate );
        ASSERT_TRUE( Has( underscores, "name = \"gucef-conan-lib-c\"" ) );

        // the modules that are no shared libraries are the ones that get no 'shared' option passed on
        ASSERT_TRUE( Has( underscores, "notshared = ( \"ConanStat\", \"gucefHeaders\",  )" ) );
        ASSERT_FALSE( Has( libB, "\"ConanLibA\", \"gucefHeaders\"" ) );
        ASSERT_TRUE( Has( stat, "notshared = ( \"gucefHeaders\",  )" ) );

        // a module that is not in the project has no recipe
        CORE::CString none = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, PROJECTGEN::CModuleInfoEntryPtr(), recipeTemplate );
        ASSERT_TRUE( none.IsNULLOrEmpty() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Conan recipe: a module defined for all platforms lists the platforms of its dependency chains, with or without an entry of its own" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_ConanRecipePlatforms" );
        ASSERT_TRUE( CreateConanTestProject( rootDir ) );

        PROJECTGEN::CProjectInfoPtr projectInfo = PROJECTGEN::CProjectInfo::CreateSharedObj();
        PROJECTGEN::CDirCrawlingProjectInfoGatherer infoGatherer;
        CORE::CValueList params;
        PROJECTGEN::TStringVector rootDirs;
        rootDirs.push_back( rootDir );
        ASSERT_TRUE( infoGatherer.GatherInfo( rootDirs, projectInfo, params ) );
        ASSERT_TRUE( projectInfo->UpdateDependencyChains() );
        ASSERT_TRUE( projectInfo->DetermineBuildOrderForAllModules() );

        const CORE::CString recipeTemplate = g_recipeTemplate;

        // ConanLibA has no entry of its own for linux64: its build order there equals the one of all platforms, so no entry is
        // made for it. It is in the chain of linux64, the platform the project uses, and its recipe names that platform the
        // same way it does when the build order differs
        CORE::CString libA = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanLibA" ), recipeTemplate );
        ASSERT_TRUE( Has( libA, "platforms = ( \"all\"," ) );
        ASSERT_TRUE( Has( libA, "\"linux64\"" ) );

        // a platform no module names has no chains and is not listed
        ASSERT_FALSE( Has( libA, "\"win64\"" ) );

        // the module that has an entry for linux64 of its own lists the same platforms
        CORE::CString libB = PROJECTGEN::CConanRecipeGenerator::GenerateRecipe( *projectInfo, projectInfo->GetModuleInfoEntry( "ConanLibB" ), recipeTemplate );
        ASSERT_TRUE( Has( libB, "platforms = ( \"all\"," ) );
        ASSERT_TRUE( Has( libB, "\"linux64\"" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
