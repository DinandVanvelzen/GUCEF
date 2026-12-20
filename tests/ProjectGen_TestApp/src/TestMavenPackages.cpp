/*
 *  ProjectGen_TestApp: GUCEF test application for the ProjectGen module
 *  Copyright (C) 2002 - 2026.  Dinand Vanvelzen
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <string>
#include <vector>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#include "gucefProjectGen_CIPackageProvider.h"
#define GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H
#endif /* GUCEF_PROJECTGEN_CIPACKAGEPROVIDER_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#include "gucefProjectGen_CPackageManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#include "gucefProjectGen_CPackageProviderManager.h"
#define GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H
#endif /* GUCEF_PROJECTGEN_CPACKAGEPROVIDERMANAGER_H ? */

#ifndef GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#include "gucefProjectGen_CProjectGenGlobal.h"
#define GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H
#endif /* GUCEF_PROJECTGEN_CPROJECTGENGLOBAL_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "ProjectGenMavenPackages_CMavenPackageProvider.h"

#include "TestMavenPackages.h"
#include "TestZipFixture.h"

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
using namespace GUCEF::PROJECTGEN::MAVENPACKAGES;
using namespace GUCEF::PROJECTGEN::TESTFIXTURE;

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
WriteText( const CORE::CString& path, const CORE::CString& text )
{GUCEF_TRACE;

    return CORE::CreateDirs( CORE::StripFilename( path ) ) && CORE::WriteStringAsTextFile( path, text );
}

static CORE::CString
LoadFile( const CORE::CString& path )
{GUCEF_TRACE;

    CORE::CString content;
    CORE::LoadTextFileAsString( path, content, true, "\n" );
    return content;
}

static bool
Has( const CORE::CString& content, const char* text )
{GUCEF_TRACE;

    return content.HasSubstr( text, true ) >= 0;
}

/*-------------------------------------------------------------------------*/

static const char* ArtifactDir = "androidx/games/games-activity/4.4.2/";

/** A repository with games-activity 4.4.2 as Google Maven has it: an aar with a prefab package for 3 ABIs */
static bool
WriteRepository( const CORE::CString& repoDir, bool withChecksumFile )
{GUCEF_TRACE;

    TFixtureFileVector files;
    files.push_back( File( "AndroidManifest.xml", "<manifest />" ) );
    files.push_back( File( "classes.jar", "jar" ) );
    files.push_back( File( "prefab/prefab.json", "{\"schema_version\":2,\"name\":\"games-activity\",\"version\":\"4.4.2\",\"dependencies\":[]}" ) );
    files.push_back( File( "prefab/modules/game-activity/module.json", "{\"export_libraries\":[]}" ) );
    files.push_back( File( "prefab/modules/game-activity/include/game-activity/GameActivity.h", "/* header */" ) );
    files.push_back( File( "prefab/modules/game-activity/libs/android.arm64-v8a/libgame-activity.a", "arm64" ) );
    files.push_back( File( "prefab/modules/game-activity/libs/android.arm64-v8a/abi.json", "{\"abi\":\"arm64-v8a\"}" ) );
    files.push_back( File( "prefab/modules/game-activity/libs/android.x86_64/libgame-activity.a", "x86" ) );
    files.push_back( File( "prefab/modules/game-activity/libs/android.armeabi-v7a/libgame-activity.a", "arm32" ) );
    files.push_back( File( "prefab/modules/game-text-input/include/game-text-input/gametextinput.h", "/* header */" ) );
    files.push_back( File( "prefab/modules/game-text-input/libs/android.arm64-v8a/libgame-text-input.a", "arm64" ) );
    files.push_back( File( "prefab/modules/game-text-input/libs/android.x86_64/libgame-text-input.a", "x86" ) );

    CORE::CString aarPath = CORE::CombinePath( repoDir, CORE::CString( ArtifactDir ) + "games-activity-4.4.2.aar" );
    if ( !WriteZip( aarPath, files ) )
        return false;
    if ( withChecksumFile )
    {
        CORE::CString digest = PROJECTGEN::CIPackageProvider::Sha256OfFile( aarPath );
        return WriteText( aarPath + ".sha256", digest );
    }
    return true;
}

static bool
WriteDefinitions( const CORE::CString& packagesDir, const CORE::CString& repoDir, const CORE::CString& extraOptions )
{GUCEF_TRACE;

    return WriteText( CORE::CombinePath( packagesDir, "PackageFeeds.xml" ),
                      "<PackageFeeds>\n"
                      "  <Feed Name=\"google-maven\" Type=\"maven\" Url=\"" + repoDir + "\" />\n"
                      "</PackageFeeds>\n" ) &&
           WriteText( CORE::CombinePath( packagesDir, "ModuleInfo.xml" ),
                      "<root>\n"
                      "<ModuleInfoEntry>\n"
                      "    <Module Name=\"GameActivity\" Type=\"BinaryPackage\" Platform=\"android\">\n"
                      "        <Package Feed=\"google-maven\" ExternalPackageName=\"androidx.games:games-activity\" Version=\"4.4.2\" " + extraOptions + " />\n"
                      "    </Module>\n"
                      "</ModuleInfoEntry>\n"
                      "</root>\n" );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformMavenPackagesTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "MavenPackages" );

    GUCEF_TESTFW_TESTCASE( "Maven packages: names, locations and checksum files" )
    try
    {
        CORE::CString group;
        CORE::CString artifact;
        ASSERT_TRUE( CMavenPackageProvider::SplitPackageName( "androidx.games:games-activity", group, artifact ) );
        ASSERT_TRUE( group == "androidx.games" );
        ASSERT_TRUE( artifact == "games-activity" );
        ASSERT_FALSE( CMavenPackageProvider::SplitPackageName( "games-activity", group, artifact ) );
        ASSERT_FALSE( CMavenPackageProvider::SplitPackageName( ":games-activity", group, artifact ) );
        ASSERT_FALSE( CMavenPackageProvider::SplitPackageName( "androidx.games:", group, artifact ) );
        ASSERT_FALSE( CMavenPackageProvider::SplitPackageName( "../x:games-activity", group, artifact ) );
        ASSERT_FALSE( CMavenPackageProvider::SplitPackageName( "androidx.games:a/b", group, artifact ) );

        ASSERT_TRUE( CMavenPackageProvider::IsPlainPart( "4.4.2" ) );
        ASSERT_TRUE( CMavenPackageProvider::IsPlainPart( "1.0.0-rc01" ) );
        ASSERT_FALSE( CMavenPackageProvider::IsPlainPart( "" ) );
        ASSERT_FALSE( CMavenPackageProvider::IsPlainPart( ".hidden" ) );
        ASSERT_FALSE( CMavenPackageProvider::IsPlainPart( "1..2" ) );
        ASSERT_FALSE( CMavenPackageProvider::IsPlainPart( "a b" ) );
        ASSERT_FALSE( CMavenPackageProvider::IsPlainPart( "a\\b" ) );

        ASSERT_TRUE( CMavenPackageProvider::GetArtifactLocation( "androidx.games", "games-activity", "4.4.2", "aar" ) ==
                     "androidx/games/games-activity/4.4.2/games-activity-4.4.2.aar" );

        const CORE::CString digest = "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef";
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( digest ) == digest );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( digest + "\n" ) == digest );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( "  " + digest + "  games-activity-4.4.2.aar\n" ) == digest );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( CORE::CString( digest ).Uppercase() ) == digest );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( "abc" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( "" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( "<html>not a checksum at all, not even close to sixty four</html>" ).IsNULLOrEmpty() );
        ASSERT_TRUE( CMavenPackageProvider::ParseChecksumFile( "zz23456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef" ).IsNULLOrEmpty() );

        PROJECTGEN::CPackageFeed feed;
        std::vector< CORE::CString > abis = CMavenPackageProvider::GetAbis( feed );
        ASSERT_TRUE( abis.size() == 2 );
        if ( abis.size() >= 2 )
        {
            ASSERT_TRUE( abis[ 0 ] == "arm64-v8a" );
            ASSERT_TRUE( abis[ 1 ] == "x86_64" );
        }
        feed.attributes[ "Abis" ] = "x86_64; armeabi-v7a";
        abis = CMavenPackageProvider::GetAbis( feed );
        ASSERT_TRUE( abis.size() == 2 );
        if ( abis.size() >= 2 )
        {
            ASSERT_TRUE( abis[ 0 ] == "x86_64" );
            ASSERT_TRUE( abis[ 1 ] == "armeabi-v7a" );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Maven packages: a definition is locked with the checksum the repository publishes, fetched, and its prefab package unpacked and described" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString root = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_MavenPackages" );
        CORE::DeleteDir( root, true );
        CORE::CString repoDir = CORE::CombinePath( root, "repo" );
        CORE::CString packagesDir = CORE::CombinePath( root, "external" );
        ASSERT_TRUE( WriteRepository( repoDir, true ) );
        ASSERT_TRUE( WriteDefinitions( packagesDir, repoDir, "Prefab=\"game-activity\"" ) );

        CMavenPackageProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        CORE::CStringSet wanted;
        wanted.insert( "GameActivity" );
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );

        CORE::CString aarPath = CORE::CombinePath( repoDir, CORE::CString( ArtifactDir ) + "games-activity-4.4.2.aar" );
        CORE::CString lock = LoadFile( CORE::CombinePath( packagesDir, PROJECTGEN::CPackageManager::LockFileName ) );
        ASSERT_TRUE( Has( lock, "androidx.games:games-activity" ) );
        ASSERT_TRUE( Has( lock, ( "sha256:" + PROJECTGEN::CIPackageProvider::Sha256OfFile( aarPath ) ).C_String() ) );

        CORE::CString packageDir = manager.GetPackageDir( "google-maven", "androidx.games:games-activity" );
        ASSERT_TRUE( packageDir == CORE::CombinePath( CORE::CombinePath( packagesDir, "google-maven" ), "androidx.games_games-activity" ) );
        CORE::CString moduleDir = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( packageDir, "prefab" ), "modules" ), "game-activity" );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( moduleDir, "libs" ), "android.arm64-v8a" ), "libgame-activity.a" ) ) );
        ASSERT_TRUE( CORE::FileExists( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( moduleDir, "libs" ), "android.x86_64" ), "libgame-activity.a" ) ) );

        // the ABIs the feed does not name are not kept, nor what is not prefab
        ASSERT_FALSE( CORE::DirExists( CORE::CombinePath( CORE::CombinePath( moduleDir, "libs" ), "android.armeabi-v7a" ) ) );
        ASSERT_FALSE( CORE::FileExists( CORE::CombinePath( packageDir, "classes.jar" ) ) );

        // what the provider says about the package
        CORE::CString description = LoadFile( CORE::CombinePath( packageDir, "ModuleInfo.xml" ) );
        ASSERT_TRUE( Has( description, "Name=\"GameActivity\"" ) );
        ASSERT_TRUE( Has( description, "Type=\"BinaryPackage\"" ) );
        ASSERT_TRUE( Has( description, "Path=\"prefab/modules/game-activity/include\"" ) );
        ASSERT_TRUE( Has( description, "LibPaths=\"prefab/modules/game-activity/libs/android.#$#TARGETABI#$#\"" ) );
        ASSERT_TRUE( Has( description, "Name=\"game-activity\" Type=\"StaticLibrary\"" ) );
        ASSERT_TRUE( Has( description, "Coordinate=\"androidx.games:games-activity:4.4.2\"" ) );
        // only the prefab module that the definition names
        ASSERT_FALSE( Has( description, "game-text-input" ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Maven packages: without a Prefab option all modules are described, and the ABIs follow the feed" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString root = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_MavenPackagesAll" );
        CORE::DeleteDir( root, true );
        CORE::CString repoDir = CORE::CombinePath( root, "repo" );
        CORE::CString packagesDir = CORE::CombinePath( root, "external" );
        ASSERT_TRUE( WriteRepository( repoDir, true ) );
        ASSERT_TRUE( WriteDefinitions( packagesDir, repoDir, "" ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( packagesDir, "PackageFeeds.xml" ),
                                "<PackageFeeds>\n"
                                "  <Feed Name=\"google-maven\" Type=\"maven\" Url=\"" + repoDir + "\" Abis=\"armeabi-v7a\" />\n"
                                "</PackageFeeds>\n" ) );

        CMavenPackageProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        CORE::CStringSet wanted;
        wanted.insert( "GameActivity" );
        // game-text-input has no libraries for the ABI of the feed, game-activity does
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );
        CORE::CString packageDir = manager.GetPackageDir( "google-maven", "androidx.games:games-activity" );
        CORE::CString description = LoadFile( CORE::CombinePath( packageDir, "ModuleInfo.xml" ) );
        ASSERT_TRUE( Has( description, "prefab/modules/game-activity/include" ) );
        ASSERT_TRUE( Has( description, "prefab/modules/game-text-input/include" ) );
        ASSERT_TRUE( Has( description, "Name=\"game-activity\"" ) );
        CORE::CString arm64Dir = CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( CORE::CombinePath( packageDir, "prefab" ), "modules" ), "game-activity" ), "libs" ), "android.arm64-v8a" );
        ASSERT_FALSE( CORE::DirExists( arm64Dir ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Maven packages: a repository without a published checksum gets the checksum of the file, and a changed file is refused" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString root = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_MavenPackagesNoSum" );
        CORE::DeleteDir( root, true );
        CORE::CString repoDir = CORE::CombinePath( root, "repo" );
        CORE::CString packagesDir = CORE::CombinePath( root, "external" );
        ASSERT_TRUE( WriteRepository( repoDir, false ) );
        ASSERT_TRUE( WriteDefinitions( packagesDir, repoDir, "Prefab=\"game-activity\"" ) );

        CMavenPackageProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );

        PROJECTGEN::CPackageManager manager( packagesDir );
        manager.SetTargetPlatforms( "android" );
        CORE::CStringSet wanted;
        wanted.insert( "GameActivity" );
        ASSERT_TRUE( manager.EnsureDefinitions( wanted, true ) );

        CORE::CString aarPath = CORE::CombinePath( repoDir, CORE::CString( ArtifactDir ) + "games-activity-4.4.2.aar" );
        CORE::CString lock = LoadFile( CORE::CombinePath( packagesDir, PROJECTGEN::CPackageManager::LockFileName ) );
        ASSERT_TRUE( Has( lock, ( "sha256:" + PROJECTGEN::CIPackageProvider::Sha256OfFile( aarPath ) ).C_String() ) );

        // the content in place is lost and the repository now serves another file for the version: it does not match the lock
        CORE::DeleteDir( manager.GetPackageDir( "google-maven", "androidx.games:games-activity" ), true );
        CORE::DeleteFile( CORE::CombinePath( CORE::CombinePath( packagesDir, "google-maven" ), PROJECTGEN::CPackageManager::FeedMarkerFileName ) );
        CORE::DeleteDir( CORE::CombinePath( CORE::CombinePath( packagesDir, "google-maven" ), "downloads" ), true );
        TFixtureFileVector tampered;
        tampered.push_back( File( "prefab/modules/game-activity/libs/android.arm64-v8a/libgame-activity.a", "other" ) );
        ASSERT_TRUE( WriteZip( aarPath, tampered ) );
        ASSERT_FALSE( manager.EnsureDefinitions( wanted, false ) );
        ASSERT_FALSE( CORE::DirExists( manager.GetPackageDir( "google-maven", "androidx.games:games-activity" ) ) );

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Maven packages: an artifact without a prefab package, an unknown prefab module and a version that is not exact are refused" )
    try
    {
        ASSERT_TRUE( EnsureXmlCodecIsAvailable() );

        CORE::CString root = CORE::CombinePath( CORE::TempDir(), "ProjectGen_TestApp_MavenPackagesRefused" );
        CORE::DeleteDir( root, true );
        CORE::CString repoDir = CORE::CombinePath( root, "repo" );
        CORE::CString packagesDir = CORE::CombinePath( root, "external" );
        ASSERT_TRUE( WriteRepository( repoDir, true ) );

        CMavenPackageProvider provider;
        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().RegisterPackageProvider( &provider );
        CORE::CStringSet wanted;
        wanted.insert( "GameActivity" );

        // a module the package does not have
        ASSERT_TRUE( WriteDefinitions( packagesDir, repoDir, "Prefab=\"no-such-module\"" ) );
        {
            PROJECTGEN::CPackageManager manager( packagesDir );
            manager.SetTargetPlatforms( "android" );
            ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );
        }

        // an artifact with no prefab package, such as a library which is only Java
        CORE::CString javaOnlyDir = CORE::CombinePath( repoDir, "androidx/appcompat/appcompat/1.7.0" );
        TFixtureFileVector javaOnly;
        javaOnly.push_back( File( "classes.jar", "jar" ) );
        ASSERT_TRUE( WriteZip( CORE::CombinePath( javaOnlyDir, "appcompat-1.7.0.aar" ), javaOnly ) );
        ASSERT_TRUE( WriteText( CORE::CombinePath( packagesDir, "ModuleInfo.xml" ),
                                "<root>\n"
                                "<ModuleInfoEntry>\n"
                                "    <Module Name=\"GameActivity\" Type=\"BinaryPackage\" Platform=\"android\">\n"
                                "        <Package Feed=\"google-maven\" ExternalPackageName=\"androidx.appcompat:appcompat\" Version=\"1.7.0\" />\n"
                                "    </Module>\n"
                                "</ModuleInfoEntry>\n"
                                "</root>\n" ) );
        {
            PROJECTGEN::CPackageManager manager( packagesDir );
            manager.SetTargetPlatforms( "android" );
            ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );
        }

        // not an exact version
        ASSERT_TRUE( WriteText( CORE::CombinePath( packagesDir, "ModuleInfo.xml" ),
                                "<root>\n"
                                "<ModuleInfoEntry>\n"
                                "    <Module Name=\"GameActivity\" Type=\"BinaryPackage\" Platform=\"android\">\n"
                                "        <Package Feed=\"google-maven\" ExternalPackageName=\"androidx.games:games-activity\" Version=\"../4.4.2\" />\n"
                                "    </Module>\n"
                                "</ModuleInfoEntry>\n"
                                "</root>\n" ) );
        {
            PROJECTGEN::CPackageManager manager( packagesDir );
            manager.SetTargetPlatforms( "android" );
            ASSERT_FALSE( manager.EnsureDefinitions( wanted, true ) );
        }

        PROJECTGEN::CProjectGenGlobal::Instance()->GetPackageProviderManager().UnregisterPackageProvider( &provider );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
