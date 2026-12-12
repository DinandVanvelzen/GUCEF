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

#ifndef GUCEF_PROJECTGEN_CMODULEINFOENTRY_H
#include "gucefProjectGen_CModuleInfoEntry.h"
#define GUCEF_PROJECTGEN_CMODULEINFOENTRY_H
#endif /* GUCEF_PROJECTGEN_CMODULEINFOENTRY_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDSETTINGS_H
#include "gucefProjectGen_CAndroidSettings.h"
#define GUCEF_PROJECTGEN_CANDROIDSETTINGS_H
#endif /* GUCEF_PROJECTGEN_CANDROIDSETTINGS_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#include "gucefProjectGen_CAndroidGradleProjectGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDGRADLEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#include "gucefProjectGen_CCMakeProjectGenerator.h"
#define GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CCMAKEPROJECTGENERATOR_H ? */

#ifndef GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#include "gucefProjectGen_CAndroidMakefileGenerator.h"
#define GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H
#endif /* GUCEF_PROJECTGEN_CANDROIDMAKEFILEGENERATOR_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestAndroidGradle.h"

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

/**
 *  AppLib: an executable on every platform which is an Android application and a shared library on Android,
 *  and depends on GlueLib, which brings Java sources, a maven dependency, a permission that is requested at run time
 *  and a data directory
 */
static bool
CreateAndroidTestProject( const CORE::CString& rootDir )
{GUCEF_TRACE;

    CORE::CString appDir = CORE::CombinePath( rootDir, "AppLib" );
    CORE::CString glueDir = CORE::CombinePath( rootDir, "GlueLib" );

    return WriteTestFile( appDir, "ModuleInfo.xml",
                          "<ModuleInfoEntry>\n"
                          "    <Module Name=\"AppLib\" Type=\"Executable\" Platform=\"All\" Tags=\"app\" >\n"
                          "        <Dependencies>\n"
                          "            <Dependency Name=\"GlueLib\" />\n"
                          "        </Dependencies>\n"
                          "    </Module>\n"
                          "    <Module Platform=\"android\" Type=\"SharedLibrary\" >\n"
                          "        <Android>\n"
                          "            <App ApplicationId=\"org.example.applib\" Label=\"App &amp; Lib\" VersionCode=\"7\" VersionName=\"1.2.3\" MinSdk=\"28\" Orientation=\"sensorLandscape\" Assets=\"config\" />\n"
                          "            <Permission Name=\"android.permission.INTERNET\" />\n"
                          "        </Android>\n"
                          "    </Module>\n"
                          "</ModuleInfoEntry>\n" ) &&
           WriteTestFile( CORE::CombinePath( appDir, "src" ), "app.cpp", "/* source */\n" ) &&
           WriteTestFile( CORE::CombinePath( appDir, "config" ), "App.ini", "[App]\n" ) &&
           WriteTestFile( glueDir, "ModuleInfo.xml",
                          "<ModuleInfoEntry>\n"
                          "    <Module Name=\"GlueLib\" Type=\"SharedLibrary\" Platform=\"All\" >\n"
                          "    </Module>\n"
                          "    <Module Platform=\"android\" >\n"
                          "        <Android>\n"
                          "            <JavaSources Path=\"java\" />\n"
                          "            <MavenDependency Coordinate=\"androidx.games:games-activity:$gamesActivityVersion$\" />\n"
                          "            <MavenDependency Coordinate=\"androidx.core:core:$coreVersion$\" />\n"
                          "            <Permission Name=\"android.permission.ACCESS_LOCAL_NETWORK\" Runtime=\"true\" />\n"
                          "        </Android>\n"
                          "    </Module>\n"
                          "</ModuleInfoEntry>\n" ) &&
           WriteTestFile( CORE::CombinePath( glueDir, "src" ), "glue.cpp", "/* source */\n" ) &&
           WriteTestFile( CORE::CombinePath( glueDir, "java" ), "Glue.java", "class Glue {}\n" ) &&
           WriteTestFile( CORE::CombinePath( glueDir, "data" ), "font.txt", "font\n" ) &&
           WriteTestFile( rootDir, "versions.properties",
                          "# test versions\n"
                          "ndkVersion=1.2.3\n"
                          "compileSdk=37\n"
                          "targetSdk=37\n"
                          "minSdk=26\n"
                          "cmakeVersion=3.30.4\n"
                          "abis=arm64-v8a,x86_64\n"
                          "agpVersion=9.5.3\n"
                          "gamesActivityVersion=4.4.2\n"
                          "coreVersion=1.19.1\n" );
}

/*-------------------------------------------------------------------------*/

static PROJECTGEN::CProjectInfoPtr
GatherAndroidTestProject( const CORE::CString& rootDir )
{GUCEF_TRACE;

    PROJECTGEN::CProjectInfoPtr projectInfo = PROJECTGEN::CProjectInfo::CreateSharedObj();
    CORE::CValueList params;
    params.Set( "projectName", "AndroidTest" );
    projectInfo->SetSetttings( params );

    CORE::CDataNode config( "ProjectGenerator" );
    CORE::CDataNode* platformDefs = config.AddChild( "PlatformDefinitions" );
    CORE::CDataNode* android32 = platformDefs->AddChild( "android32" );
    android32->SetAttribute( "Aliases", "android;linuxlike" );
    android32->SetAttribute( "PlatformDirs", "android;android32" );
    CORE::CDataNode* android64 = platformDefs->AddChild( "android64" );
    android64->SetAttribute( "Aliases", "android;linuxlike" );
    android64->SetAttribute( "PlatformDirs", "android;android64" );
    CORE::CDataNode* linux64 = platformDefs->AddChild( "linux64" );
    linux64->SetAttribute( "Aliases", "linux;linuxlike" );
    linux64->SetAttribute( "PlatformDirs", "linux64;linux" );
    CORE::CDataNode* win64 = platformDefs->AddChild( "win64" );
    win64->SetAttribute( "Aliases", "mswin;windows" );
    win64->SetAttribute( "PlatformDirs", "win64;mswin;windows" );
    projectInfo->ApplyConfig( config );

    PROJECTGEN::CDirCrawlingProjectInfoGatherer infoGatherer;
    PROJECTGEN::TStringVector rootDirs;
    rootDirs.push_back( rootDir );
    if ( !infoGatherer.GatherInfo( rootDirs, projectInfo, params ) )
        return PROJECTGEN::CProjectInfoPtr();
    return projectInfo;
}

/*-------------------------------------------------------------------------*/

static CORE::CString
LoadFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString content;
    CORE::LoadTextFileAsString( path, content, true, "\n" );
    return content;
}

/*-------------------------------------------------------------------------*/

static bool
Has( const CORE::CString& content, const char* text )
{GUCEF_TRACE;

    return content.HasSubstr( text, true ) >= 0;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAndroidGradleTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AndroidGradle" );

    GUCEF_TESTFW_TESTCASE( "Android settings: written and read back, merged by uniting sets and keeping a run time permission" )
    try
    {
        PROJECTGEN::CAndroidSettings settings;
        settings.hasApp = true;
        settings.applicationId = "org.example.app";
        settings.label = "Example";
        settings.versionCode = "3";
        settings.screenOrientation = "sensorLandscape";
        settings.appAssetsDir = "config";
        settings.javaSourceDirs.insert( "java" );
        settings.mavenDependencies.insert( "androidx.core:core:1.0.0" );
        settings.permissions[ "android.permission.INTERNET" ] = false;
        settings.permissions[ "android.permission.ACCESS_LOCAL_NETWORK" ] = true;

        CORE::CDataNode node( "Module" );
        CORE::CDataNodeSerializableSettings serializableSettings;
        ASSERT_TRUE( settings.Serialize( node, serializableSettings ) );

        PROJECTGEN::CAndroidSettings readBack;
        ASSERT_TRUE( readBack.Deserialize( node, serializableSettings ) );
        ASSERT_TRUE( readBack.hasApp );
        ASSERT_TRUE( readBack.applicationId == "org.example.app" );
        ASSERT_TRUE( readBack.label == "Example" );
        ASSERT_TRUE( readBack.versionCode == "3" );
        ASSERT_TRUE( readBack.screenOrientation == "sensorLandscape" );
        ASSERT_TRUE( readBack.appAssetsDir == "config" );
        ASSERT_TRUE( readBack.javaSourceDirs.size() == 1 );
        ASSERT_TRUE( readBack.mavenDependencies.size() == 1 );
        ASSERT_TRUE( readBack.permissions.size() == 2 );
        ASSERT_FALSE( readBack.permissions[ "android.permission.INTERNET" ] );
        ASSERT_TRUE( readBack.permissions[ "android.permission.ACCESS_LOCAL_NETWORK" ] );

        // merging: sets are united, a permission requested at run time by one stays so, a scalar that is set stays
        PROJECTGEN::CAndroidSettings other;
        other.applicationId = "org.example.other";
        other.label = "Other";
        other.minSdk = "30";
        other.javaSourceDirs.insert( "more" );
        other.permissions[ "android.permission.INTERNET" ] = true;
        ASSERT_TRUE( readBack.Merge( other, true ) );
        ASSERT_TRUE( readBack.applicationId == "org.example.app" );
        ASSERT_TRUE( readBack.minSdk == "30" );
        ASSERT_TRUE( readBack.javaSourceDirs.size() == 2 );
        ASSERT_TRUE( readBack.permissions[ "android.permission.INTERNET" ] );

        // nothing is written for settings that are empty
        PROJECTGEN::CAndroidSettings empty;
        CORE::CDataNode emptyNode( "Module" );
        ASSERT_TRUE( empty.Serialize( emptyNode, serializableSettings ) );
        ASSERT_TRUE( emptyNode.Find( "Android" ) == GUCEF_NULL );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Android settings: read from a ModuleInfo.xml of an application and of a module with Java sources" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_AndroidSettings" );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateAndroidTestProject( rootDir ) );
        PROJECTGEN::CProjectInfoPtr projectInfo = GatherAndroidTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        PROJECTGEN::CModuleInfoEntryPtr appEntry = projectInfo->GetModuleInfoEntry( "AppLib" );
        ASSERT_TRUE( !appEntry.IsNULL() );
        if ( !appEntry.IsNULL() )
        {
            // the application settings are on the android platforms only, not on 'all'
            PROJECTGEN::CModuleInfoPtr android64 = appEntry->FindModuleInfoForPlatform( "android64" );
            ASSERT_TRUE( !android64.IsNULL() );
            if ( !android64.IsNULL() )
            {
                ASSERT_TRUE( android64->androidSettings.hasApp );
                ASSERT_TRUE( android64->androidSettings.applicationId == "org.example.applib" );
                ASSERT_TRUE( android64->androidSettings.label == "App & Lib" );
                ASSERT_TRUE( android64->androidSettings.versionCode == "7" );
                ASSERT_TRUE( android64->androidSettings.minSdk == "28" );
                ASSERT_TRUE( android64->androidSettings.screenOrientation == "sensorLandscape" );
                ASSERT_TRUE( android64->androidSettings.appAssetsDir == "config" );
                ASSERT_TRUE( android64->moduleType == PROJECTGEN::MODULETYPE_SHARED_LIBRARY );
            }
            PROJECTGEN::CModuleInfoPtr allInfo = appEntry->FindModuleInfoForPlatform( PROJECTGEN::KnownPlatforms::AllPlatforms );
            ASSERT_TRUE( !allInfo.IsNULL() );
            if ( !allInfo.IsNULL() )
            {
                ASSERT_FALSE( allInfo->androidSettings.hasApp );
                ASSERT_TRUE( allInfo->moduleType == PROJECTGEN::MODULETYPE_EXECUTABLE );
            }
        }

        PROJECTGEN::CModuleInfoEntryPtr glueEntry = projectInfo->GetModuleInfoEntry( "GlueLib" );
        ASSERT_TRUE( !glueEntry.IsNULL() );
        if ( !glueEntry.IsNULL() )
        {
            PROJECTGEN::CModuleInfoPtr android32 = glueEntry->FindModuleInfoForPlatform( "android32" );
            ASSERT_TRUE( !android32.IsNULL() );
            if ( !android32.IsNULL() )
            {
                ASSERT_FALSE( android32->androidSettings.hasApp );
                ASSERT_TRUE( android32->androidSettings.javaSourceDirs.size() == 1 );
                ASSERT_TRUE( android32->androidSettings.mavenDependencies.size() == 2 );
                ASSERT_TRUE( android32->androidSettings.permissions.size() == 1 );
            }
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "CMake: an executable that is a shared library on Android is a library there and keeps the WinMain entry on windows" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_AndroidCMake" );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateAndroidTestProject( rootDir ) );
        PROJECTGEN::CProjectInfoPtr projectInfo = GatherAndroidTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        CORE::CValueList params;
        params.Set( "cmakegen:TargetsDir", CORE::CombinePath( rootDir, "targets" ) );
        PROJECTGEN::CCMakeProjectGenerator generator;
        ASSERT_TRUE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );

        CORE::CString cmakeLists = LoadFile( CORE::CombinePath( CORE::CombinePath( rootDir, "AppLib" ), "CMakeLists.txt" ) );
        ASSERT_FALSE( cmakeLists.IsNULLOrEmpty() );
        // android: a library
        ASSERT_TRUE( Has( cmakeLists, "if( ANDROID32 )" ) );
        ASSERT_TRUE( Has( cmakeLists, "elseif( ANDROID64 )" ) );
        ASSERT_TRUE( Has( cmakeLists, "add_library( ${MODULE_NAME} ${ALL_FILES} )" ) );
        // everything else: an executable, with the WinMain entry point on windows
        ASSERT_TRUE( Has( cmakeLists, "else()" ) );
        ASSERT_TRUE( Has( cmakeLists, "if ( WIN32 )" ) );
        ASSERT_TRUE( Has( cmakeLists, "add_executable( ${MODULE_NAME} WIN32 ${ALL_FILES} )" ) );
        ASSERT_TRUE( Has( cmakeLists, "add_executable( ${MODULE_NAME} ${ALL_FILES} )" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AndroidGradle: the Gradle project of an application has the Java sources, maven dependencies, permissions and data of its modules" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_AndroidGradle" );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateAndroidTestProject( rootDir ) );
        PROJECTGEN::CProjectInfoPtr projectInfo = GatherAndroidTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        CORE::CValueList params;
        params.Set( "androidgradlegen:OutputDir", CORE::CombinePath( rootDir, "gradle" ) );
        params.Set( "androidgradlegen:BuildDir", CORE::CombinePath( rootDir, "buildout" ) );
        params.Set( "androidgradlegen:VersionsFile", CORE::CombinePath( rootDir, "versions.properties" ) );
        PROJECTGEN::CAndroidGradleProjectGenerator generator;
        ASSERT_TRUE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );

        CORE::CString projectDir = CORE::CombinePath( CORE::CombinePath( rootDir, "gradle" ), "AndroidTest_exe_AppLib" );
        CORE::CString build = LoadFile( CORE::CombinePath( projectDir, "build.gradle.kts" ) );
        CORE::CString settings = LoadFile( CORE::CombinePath( projectDir, "settings.gradle.kts" ) );
        CORE::CString manifest = LoadFile( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( projectDir, "src" ), "main" ), "AndroidManifest.xml" ) );
        ASSERT_FALSE( build.IsNULLOrEmpty() );
        ASSERT_FALSE( settings.IsNULLOrEmpty() );
        ASSERT_FALSE( manifest.IsNULLOrEmpty() );

        // the pinned versions came from the versions file
        ASSERT_TRUE( Has( build, "id(\"com.android.application\") version \"9.5.3\"" ) );
        ASSERT_TRUE( Has( build, "compileSdk = 37" ) );
        ASSERT_TRUE( Has( build, "ndkVersion = \"1.2.3\"" ) );
        ASSERT_TRUE( Has( build, "minSdk = 28" ) );                       // of the application, not of the versions file
        ASSERT_TRUE( Has( build, "versionCode = 7" ) );
        ASSERT_TRUE( Has( build, "versionName = \"1.2.3\"" ) );
        ASSERT_TRUE( Has( build, "\"arm64-v8a\", \"x86_64\"" ) );
        ASSERT_TRUE( Has( build, "-DGUCEF_BUILD_TARGET=AndroidTest_exe_AppLib" ) );
        ASSERT_TRUE( Has( build, "useLegacyPackaging = true" ) );
        // release builds are signed with the key of the environment, else with the debug key
        ASSERT_TRUE( Has( build, "System.getenv(\"GUCEF_ANDROID_KEYSTORE\")" ) );
        ASSERT_TRUE( Has( build, "signingConfigs.getByName(if (hasReleaseKey) \"gucefRelease\" else \"debug\")" ) );
        // the variants of the PC builds
        ASSERT_TRUE( Has( build, "-DCMAKE_BUILD_TYPE=Release" ) );
        ASSERT_TRUE( Has( build, "create(\"relWithDebInfo\")" ) );
        ASSERT_TRUE( Has( build, "-DCMAKE_BUILD_TYPE=RelWithDebInfo" ) );
        ASSERT_TRUE( Has( build, "keepDebugSymbols.add(\"**/*.so\")" ) );
        ASSERT_FALSE( Has( build, "storePassword = \"" ) );               // no secret in the generated file
        ASSERT_TRUE( Has( settings, "rootProject.name = \"AndroidTest_exe_AppLib\"" ) );

        // maven dependencies of the module the application depends on, with the placeholders replaced
        ASSERT_TRUE( Has( build, "implementation(\"androidx.games:games-activity:4.4.2\")" ) );
        ASSERT_TRUE( Has( build, "implementation(\"androidx.core:core:1.19.1\")" ) );
        ASSERT_FALSE( Has( build, "$gamesActivityVersion$" ) );

        // Java sources and data of the modules, the assets of the application
        ASSERT_TRUE( Has( build, "GlueLib/java" ) );
        ASSERT_TRUE( Has( build, "into(\"bin\")" ) );
        ASSERT_TRUE( Has( build, "AppLib/config" ) );
        ASSERT_TRUE( Has( build, "into(\"data/GlueLib\")" ) );

        // permissions of both modules, the one for run time is handed to the activity
        ASSERT_TRUE( Has( manifest, "android.permission.INTERNET" ) );
        ASSERT_TRUE( Has( manifest, "android.permission.ACCESS_LOCAL_NETWORK" ) );
        ASSERT_TRUE( Has( manifest, "android:name=\"gucef.runtime_permissions\" android:value=\"android.permission.ACCESS_LOCAL_NETWORK\"" ) );
        ASSERT_TRUE( Has( manifest, "android:name=\"gucef.app_lib\" android:value=\"AppLib\"" ) );
        ASSERT_TRUE( Has( manifest, "android:name=\"android.app.lib_name\" android:value=\"gucefANDROIDGLUE\"" ) );
        ASSERT_TRUE( Has( manifest, "android:name=\"com.vanvelzensoftware.gucef.GucefActivity\"" ) );
        ASSERT_TRUE( Has( manifest, "android:label=\"App &amp; Lib\"" ) );
        ASSERT_TRUE( Has( manifest, "android:screenOrientation=\"sensorLandscape\"" ) );

        // no path of this machine in what is generated
        CORE::CString tempDir = CORE::TempDir().ReplaceChar( '\\', '/' );
        ASSERT_FALSE( Has( build, tempDir.C_String() ) );
        ASSERT_FALSE( Has( manifest, tempDir.C_String() ) );

        // generating again changes nothing: the second run does not touch the files
        ASSERT_TRUE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );
        ASSERT_TRUE( LoadFile( CORE::CombinePath( projectDir, "build.gradle.kts" ) ) == build );

        // GlueLib is not an application: no project of its own
        ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( rootDir, "gradle" ), "AndroidTest_exe_GlueLib" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AndroidMakefile: a module of Android only gets a makefile, and the targets of the applications and of the whole project list the modules" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_AndroidMakefile" );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateAndroidTestProject( rootDir ) );
        CORE::CString driverDir = CORE::CombinePath( rootDir, "DriverLib" );
        ASSERT_TRUE( WriteTestFile( driverDir, "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"DriverLib\" Type=\"SharedLibrary\" Platform=\"android\" Tags=\"plugin\" >\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( driverDir, "src" ), "android" ), "driver.cpp", "/* source */\n" ) );
        PROJECTGEN::CProjectInfoPtr projectInfo = GatherAndroidTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        CORE::CString targetsDir = CORE::CombinePath( rootDir, "targets" );
        CORE::CValueList params;
        params.Set( "androidmakegen:TargetsDir", targetsDir );
        params.Set( "androidmakegen:SplitTargets", "true" );
        PROJECTGEN::CAndroidMakefileGenerator generator;
        ASSERT_TRUE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );

        // the module of Android only, with its source of the platform directory
        CORE::CString driver = LoadFile( CORE::CombinePath( driverDir, "Android.mk" ) );
        ASSERT_TRUE( Has( driver, "LOCAL_MODULE := DriverLib" ) );
        ASSERT_TRUE( Has( driver, "src/android/driver.cpp" ) );

        // the target of the application lists the modules it depends on, the target of the project all of them
        CORE::CString app = LoadFile( CORE::CombinePath( CORE::CombinePath( targetsDir, "AndroidTest_exe_AppLib" ), "Android.mk" ) );
        ASSERT_TRUE( Has( app, "/GlueLib\n" ) && Has( app, "/AppLib\n" ) );
        CORE::CString project = LoadFile( CORE::CombinePath( CORE::CombinePath( targetsDir, "AndroidTest" ), "Android.mk" ) );
        ASSERT_TRUE( Has( project, "/GlueLib\n" ) && Has( project, "/AppLib\n" ) && Has( project, "/DriverLib\n" ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "AndroidGradle: nothing is generated without the versions file and a missing placeholder value is an error" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_AndroidGradleNoVersions" );
        CORE::DeleteDir( rootDir, true );
        ASSERT_TRUE( CreateAndroidTestProject( rootDir ) );
        PROJECTGEN::CProjectInfoPtr projectInfo = GatherAndroidTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        CORE::CString gradleDir = CORE::CombinePath( rootDir, "gradle" );
        CORE::CValueList params;
        params.Set( "androidgradlegen:OutputDir", gradleDir );

        PROJECTGEN::CAndroidGradleProjectGenerator generator;
        ASSERT_FALSE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );
        ASSERT_FALSE( CORE::DirExists( gradleDir ) );

        // a versions file without the value of a placeholder of a module
        ASSERT_TRUE( WriteTestFile( rootDir, "incomplete.properties",
                                    "ndkVersion=1.2.3\ncompileSdk=37\ntargetSdk=37\nminSdk=26\ncmakeVersion=3.30.4\nagpVersion=9.5.3\n" ) );
        params.Set( "androidgradlegen:VersionsFile", CORE::CombinePath( rootDir, "incomplete.properties" ) );
        ASSERT_FALSE( generator.GenerateProject( *projectInfo, rootDir, false, params ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( gradleDir, "AndroidTest_exe_AppLib" ), "build.gradle.kts" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Generator: instructions for a group of platforms reach the branch of the group, and binary package definitions get no build files" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString rootDir = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_GroupPlatformInstructions" );
        CORE::DeleteDir( rootDir, true );
        CORE::CString loaderDir = CORE::CombinePath( rootDir, "LoaderLib" );
        CORE::CString sharedDir = CORE::CombinePath( CORE::CombinePath( rootDir, "SharedFiles" ), "android" );
        CORE::CString packagesDir = CORE::CombinePath( rootDir, "Packages" );
        // a module that takes files of android from elsewhere: some for every platform, some for android
        ASSERT_TRUE( WriteTestFile( loaderDir, "ModuleInfo.xml",
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"LoaderLib\" Type=\"SharedLibrary\" Platform=\"All\" >\n"
                                    "    </Module>\n"
                                    "    <Module Platform=\"android\" >\n"
                                    "        <Linker>\n"
                                    "            <Dependency Name=\"log\" />\n"
                                    "        </Linker>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( loaderDir, "src" ), "loader.cpp", "/* source */\n" ) );
        ASSERT_TRUE( WriteTestFile( CORE::CombinePath( CORE::CombinePath( loaderDir, "src" ), "android" ), "native.cpp", "/* source */\n" ) );
        ASSERT_TRUE( WriteTestFile( loaderDir, "ProjectGenInstructions.xml",
                                    "<PROJECTGENERATOR>\n"
                                    "    <INCLUDES PLATFORM=\"ALL\">\n"
                                    "        <ITEM NAME=\"../SharedFiles/android/everywhere_android.cpp\" TYPE=\"FILE\" />\n"
                                    "    </INCLUDES>\n"
                                    "    <INCLUDES PLATFORM=\"android\">\n"
                                    "        <ITEM NAME=\"../SharedFiles/android/only_android.cpp\" TYPE=\"FILE\" />\n"
                                    "    </INCLUDES>\n"
                                    "</PROJECTGENERATOR>\n" ) );
        ASSERT_TRUE( WriteTestFile( sharedDir, "everywhere_android.cpp", "/* source */\n" ) );
        ASSERT_TRUE( WriteTestFile( sharedDir, "only_android.cpp", "/* source */\n" ) );
        // two binary package definitions in one dir, which build nothing
        ASSERT_TRUE( WriteTestFile( packagesDir, "ModuleInfo.xml",
                                    "<root>\n"
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"PackageA\" Type=\"BinaryPackage\" Platform=\"win64\" >\n"
                                    "        <Includes Source=\"Self\" >\n"
                                    "            <Include Path=\"include\" />\n"
                                    "        </Includes>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n"
                                    "<ModuleInfoEntry>\n"
                                    "    <Module Name=\"PackageB\" Type=\"BinaryPackage\" Platform=\"android\" >\n"
                                    "        <Includes Source=\"Self\" >\n"
                                    "            <Include Path=\"include\" />\n"
                                    "        </Includes>\n"
                                    "    </Module>\n"
                                    "</ModuleInfoEntry>\n"
                                    "</root>\n" ) );

        PROJECTGEN::CProjectInfoPtr projectInfo = GatherAndroidTestProject( rootDir );
        ASSERT_TRUE( !projectInfo.IsNULL() );
        if ( projectInfo.IsNULL() )
            return;

        CORE::CValueList params;
        params.Set( "cmakegen:TargetsDir", CORE::CombinePath( rootDir, "targets" ) );
        params.Set( "androidmakegen:TargetsDir", CORE::CombinePath( rootDir, "androidtargets" ) );
        PROJECTGEN::CCMakeProjectGenerator cmakeGenerator;
        ASSERT_TRUE( cmakeGenerator.GenerateProject( *projectInfo, rootDir, false, params ) );
        PROJECTGEN::CAndroidMakefileGenerator androidMakeGenerator;
        ASSERT_TRUE( androidMakeGenerator.GenerateProject( *projectInfo, rootDir, false, params ) );

        // a build with the NDK toolchain has ANDROID and ANDROID64 set and takes the first branch of the chain that applies:
        // the branch of the platform comes before the branch of the group, and has the files for every platform and the
        // files for android
        CORE::CString cmakeLists = LoadFile( CORE::CombinePath( loaderDir, "CMakeLists.txt" ) );
        ASSERT_FALSE( cmakeLists.IsNULLOrEmpty() );
        CORE::Int32 android32Branch = cmakeLists.HasSubstr( "if (ANDROID32)\n", true );
        CORE::Int32 android64Branch = cmakeLists.HasSubstr( "elseif (ANDROID64)\n", true );
        CORE::Int32 androidBranch = cmakeLists.HasSubstr( "elseif (ANDROID)\n", true );
        ASSERT_TRUE( android32Branch >= 0 && android64Branch > android32Branch && androidBranch > android64Branch );
        CORE::CString android64Section = cmakeLists.SubstrFromRange( (UInt32) android64Branch, (UInt32) androidBranch );
        ASSERT_TRUE( Has( android64Section, "everywhere_android.cpp" ) );
        ASSERT_TRUE( Has( android64Section, "only_android.cpp" ) );
        ASSERT_TRUE( Has( android64Section, "native.cpp" ) );

        // nothing is built for a binary package, so a dir that holds only their definitions gets no build files
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( packagesDir, "CMakeLists.txt" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( packagesDir, "Android.mk" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( loaderDir, "Android.mk" ) ) );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/
