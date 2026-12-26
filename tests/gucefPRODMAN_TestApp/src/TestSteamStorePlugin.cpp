/*
 *  gucefPRODMAN_TestApp: Application for testing gucefPRODMAN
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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_PRODMAN_CPRODMANGLOBAL_H
#include "gucefPRODMAN_CProdManGlobal.h"
#define GUCEF_PRODMAN_CPRODMANGLOBAL_H
#endif /* GUCEF_PRODMAN_CPRODMANGLOBAL_H ? */

#ifndef GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#include "gucefPRODMAN_CDirectStoreIntegration.h"
#define GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H
#endif /* GUCEF_PRODMAN_CDIRECTSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_H
#include "prodmanpluginSTEAM.h"
#define GUCEF_PRODMANPLUGIN_STEAM_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#include "prodmanpluginSTEAM_CSteamStoreIntegration.h"
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H
#include "prodmanpluginSTEAM_CSteamContextHostView.h"
#define GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H
#endif /* GUCEF_PRODMANPLUGIN_STEAM_CSTEAMCONTEXTHOSTVIEW_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H
#include "TestStorePluginCommon.h"
#define GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSCRATCHSTEAMHOST_H
#include "TestScratchSteamHost.h"
#define GUCEF_PRODMAN_TESTAPP_TESTSCRATCHSTEAMHOST_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTSCRATCHSTEAMHOST_H ? */

#include "TestSteamStorePlugin.h"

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
using namespace GUCEF::PRODMAN;
using namespace GUCEF::PRODMANPLUGIN::STEAM;
using namespace UpdateTest;
using namespace ProductTest;
using namespace StorePluginTest;

typedef CProductStatus TStatus;

namespace {

static const char* SteamPage = "https://store.steampowered.com/app/480";

/*-------------------------------------------------------------------------*/

/** The text of an appmanifest file */
CORE::CString
MakeManifest( UInt32 appId, const CORE::CString& installDir, UInt32 flags )
{
    return "\"AppState\"\n{\n"
           "\t\"appid\"\t\t\"" + CORE::UInt32ToString( appId ) + "\"\n"
           "\t\"name\"\t\t\"My Game\"\n"
           "\t\"StateFlags\"\t\t\"" + CORE::UInt32ToString( flags ) + "\"\n"
           "\t\"installdir\"\t\t\"" + installDir + "\"\n"
           "\t\"buildid\"\t\t\"1000\"\n"
           "}\n";
}

/*-------------------------------------------------------------------------*/

/**
 *  A made up Steam installation on the real file system: the home of the user, the client folder, a library folder and the
 *  apps in it. The library is a folder of a scratch directory: the one of the world, or one the test gives (the install base of
 *  a product manager, so that the install of the product is the folder of the app)
 */
class CSteamWorld
{
    public:

    UpdateTest::CScratchDir home;
    CScratchSteamHostView view;
    UpdateTest::CScratchDir ownLibrary;
    UpdateTest::CScratchDir* library;
    CORE::CString libraryPrefix;

    explicit CSteamWorld( const CORE::CString& name, UpdateTest::CScratchDir* libraryDir = GUCEF_NULL, const CORE::CString& prefix = "library" )
        : home( "StmHome" + name )
        , view( home.DiskPath() )
        , ownLibrary( "StmLib" + name )
        , library( GUCEF_NULL != libraryDir ? libraryDir : &ownLibrary )
        , libraryPrefix( GUCEF_NULL != libraryDir ? prefix : CORE::CString::Empty )
    {
    }

    CORE::CString ClientFolder( void ) const
    {
        return home.DiskPath( ".steam/steam" );
    }

    CORE::CString LibraryFolder( void ) const
    {
        return library->DiskPath( libraryPrefix );
    }

    CORE::CString AppFolder( const CORE::CString& installDir ) const
    {
        return LibraryFolder() + "/steamapps/common/" + installDir;
    }

    /** The client: its folder, the library it lists and the user that logged in last */
    bool AddClient( bool withUser = true )
    {
        const CORE::CString libraries = "\"libraryfolders\"\n{\n\t\"0\"\n\t{\n\t\t\"path\"\t\t\"" + ClientFolder() + "\"\n\t}\n\t\"1\"\n\t{\n\t\t\"path\"\t\t\"" + LibraryFolder() + "\"\n\t}\n}\n";
        bool ok = home.WriteFile( ".steam/steam/steamapps/libraryfolders.vdf", libraries );
        ok = home.WriteFile( ".steam/steam/config/config.vdf", "\"InstallConfigStore\" { }" ) && ok;
        if ( withUser )
            ok = home.WriteFile( ".steam/steam/config/loginusers.vdf", "\"users\"\n{\n\t\"76561197960266962\"\n\t{\n\t\t\"AccountName\"\t\t\"alice\"\n\t\t\"PersonaName\"\t\t\"Alice P\"\n\t\t\"MostRecent\"\t\t\"1\"\n\t\t\"Timestamp\"\t\t\"1700000000\"\n\t}\n}\n" ) && ok;
        return ok;
    }

    /** An app of the library: its manifest, and the folder of the game with a file in it unless 'populate' is false */
    bool AddApp( UInt32 appId, const CORE::CString& installDir, UInt32 flags, bool populate = true )
    {
        const CORE::CString prefix = libraryPrefix.IsNULLOrEmpty() ? CORE::CString( "steamapps" ) : libraryPrefix + "/steamapps";
        bool ok = library->WriteFile( prefix + "/appmanifest_" + CORE::UInt32ToString( appId ) + ".acf", MakeManifest( appId, installDir, flags ) );
        if ( populate )
            ok = library->WriteFile( prefix + "/common/" + installDir + "/game.bin", "the bytes of the game" ) && ok;
        return ok;
    }

    private:

    CSteamWorld( const CSteamWorld& src );
    CSteamWorld& operator=( const CSteamWorld& src );
};

/*-------------------------------------------------------------------------*/

CStoreInstallContext
MakeContext( const CORE::CString& nativeRoot )
{
    CStoreInstallContext context;
    context.SetInstallRoot( "installs/mygame" );
    context.SetNativeInstallRoot( nativeRoot );
    return context;
}

/*-------------------------------------------------------------------------*/

CORE::CString::StringVector
List( const char* a, const char* b = GUCEF_NULL, const char* c = GUCEF_NULL )
{
    CORE::CString::StringVector values;
    values.push_back( a );
    if ( GUCEF_NULL != b )
        values.push_back( b );
    if ( GUCEF_NULL != c )
        values.push_back( c );
    return values;
}

/*-------------------------------------------------------------------------*/

bool
WaitForFile( CProductRig& rig, CScratchDir& dir, const CORE::CString& path, CORE::CString& content )
{
    const UInt64 end = MonotonicMs() + 20000;
    while ( MonotonicMs() < end )
    {
        rig.Pump();
        if ( dir.ReadFile( path, content ) && !content.IsNULLOrEmpty() )
            return true;
        MT::ThreadDelay( 1 );
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
TestIdentityAndOwnedComponents( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The Steam integration is the provider \"steam\", owns what the catalogue marks as owned by a store and only for a product that Steam sells" )
        try
        {
            CProductRig rig( "SteamIdentity" );
            CSteamWorld world( "Identity" );
            CSteamStoreIntegration steam( &world.view );
            ASSERT_TRUE( "steam" == steam.GetStoreId() && "steam" == CORE::CString( CSteamStoreIntegration::StoreIdText() ) );
            ASSERT_TRUE( &world.view == &steam.GetHostView() );

            const CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            CORE::CString::StringVector owned;
            owned.push_back( "stale" );
            steam.GetOwnedComponents( product, owned );
            ASSERT_TRUE( 1 == owned.size() && "base" == owned[ 0 ] );

            // a product that Steam does not sell has nothing that Steam owns
            const CProductDefinition elsewhere = StoreProduct( rig, "otherstore", "480", "https://shop.example/480" );
            owned.push_back( "stale" );
            steam.GetOwnedComponents( elsewhere, owned );
            ASSERT_TRUE( owned.empty() );

            // a product with no component that a store owns
            CProductDefinition plain = MakeProduct( rig, "mygame", "My Game" );
            CProductStoreEntry entry;
            entry.SetStoreId( "steam" );
            entry.SetApplicationId( "480" );
            plain.AddStore( entry );
            steam.GetOwnedComponents( plain, owned );
            ASSERT_TRUE( owned.empty() );

            // the application ids and the run URI
            UInt32 appId = 7;
            ASSERT_TRUE( CSteamStoreIntegration::ParseApplicationId( "480", appId ) && 480 == appId );
            ASSERT_TRUE( CSteamStoreIntegration::ParseApplicationId( "4294967295", appId ) && 4294967295U == appId );
            ASSERT_FALSE( CSteamStoreIntegration::ParseApplicationId( "0", appId ) || 0 != appId );
            ASSERT_FALSE( CSteamStoreIntegration::ParseApplicationId( "4294967296", appId ) );
            ASSERT_FALSE( CSteamStoreIntegration::ParseApplicationId( "", appId ) );
            ASSERT_FALSE( CSteamStoreIntegration::ParseApplicationId( "48a", appId ) );
            ASSERT_FALSE( CSteamStoreIntegration::ParseApplicationId( "-480", appId ) );
            ASSERT_FALSE( CSteamStoreIntegration::ParseApplicationId( "480 ", appId ) );
            ASSERT_TRUE( "steam://rungameid/480" == CSteamStoreIntegration::MakeRunUri( 480 ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestDetection( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: Steam owns an install when the manifest of its app is in a library of the client at the install root, whatever state the app is in, and in no other case" )
        try
        {
            CProductRig rig( "SteamDetect" );
            CSteamWorld world( "Detect" );
            CSteamStoreIntegration steam( &world.view );
            const CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            const CORE::CString root = world.AppFolder( "MyGame" );
            CStoreDetection detection;

            // no Steam on this machine at all
            ASSERT_FALSE( steam.Detect( product, MakeContext( root ), detection ) );
            ASSERT_TRUE( !detection.GetManaged() && "steam" == detection.GetStoreId() && "480" == detection.GetApplicationId() && !detection.GetStartedByStore() );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );

            // a client and a library, the app is not in it
            ASSERT_TRUE( world.AddClient() );
            ASSERT_TRUE( world.home.WriteFile( "elsewhere/readme.txt", "x" ) );
            ASSERT_FALSE( steam.Detect( product, MakeContext( root ), detection ) );
            ASSERT_FALSE( detection.GetManaged() );

            // the app is installed in the library, and the install root is its folder
            ASSERT_TRUE( world.AddApp( 480, "MyGame", 4 ) );
            ASSERT_TRUE( steam.Detect( product, MakeContext( root ), detection ) );
            ASSERT_TRUE( detection.GetManaged() && "steam" == detection.GetStoreId() && "480" == detection.GetApplicationId() );
            ASSERT_TRUE( 1 == detection.GetOwnedComponents().size() && "base" == detection.GetOwnedComponents()[ 0 ] );
            ASSERT_FALSE( detection.GetStartedByStore() );
            CORE::CString::StringVector problems;
            detection.Validate( "detection", problems );
            ASSERT_TRUE( problems.empty() );

            // the same install root written with a trailing separator, and a folder inside of the game folder
            ASSERT_TRUE( steam.Detect( product, MakeContext( root + "/" ), detection ) && detection.GetManaged() );
            ASSERT_TRUE( steam.Detect( product, MakeContext( root + "/bin/x64" ), detection ) && detection.GetManaged() );

            // an install root of another folder, also one whose name only starts like the folder of the game
            ASSERT_FALSE( steam.Detect( product, MakeContext( world.home.DiskPath( "elsewhere" ) ), detection ) );
            ASSERT_FALSE( detection.GetManaged() );
            ASSERT_FALSE( steam.Detect( product, MakeContext( root + "Two" ), detection ) );
            ASSERT_FALSE( steam.Detect( product, MakeContext( world.AppFolder( "Other" ) ), detection ) );

            // an install that has no directory on the file system cannot be looked up
            ASSERT_FALSE( steam.Detect( product, MakeContext( "" ), detection ) );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );

            // what the catalogue lists decides which app is looked for
            ASSERT_FALSE( steam.Detect( StoreProduct( rig, "steam", "481", SteamPage ), MakeContext( root ), detection ) );
            ASSERT_FALSE( steam.Detect( StoreProduct( rig, "steam", "abc", SteamPage ), MakeContext( root ), detection ) );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );
            ASSERT_FALSE( steam.Detect( StoreProduct( rig, "otherstore", "480", SteamPage ), MakeContext( root ), detection ) );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A folder that Steam installs, updates, repairs or has found corrupt is Steam's, one that Steam has uninstalled is not" )
        try
        {
            CProductRig rig( "SteamStates" );
            const CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            struct SState { UInt32 flags; bool owned; const char* what; };
            // the StateFlags of the manifest: 4 installed, 1028 installed and updating, 1024 first install under way, 132 files corrupt, 2052 uninstalling, 0 and 1 no app
            const SState states[] = { { 4, true, "installed" }, { 1028, true, "updating" }, { 1024, true, "installing" }, { 132, true, "corrupt" }, { 6, true, "update required" },
                                      { 2052, true, "uninstalling" }, { 0, false, "no state" }, { 1, false, "uninstalled" } };
            for ( size_t i=0; i<sizeof( states ) / sizeof( states[ 0 ] ); ++i )
            {
                CSteamWorld world( "States" + CORE::ToString( (UInt32) i ) );
                ASSERT_TRUE( world.AddClient() && world.AddApp( 480, "MyGame", states[ i ].flags ) );
                CSteamStoreIntegration steam( &world.view );
                CStoreDetection detection;
                const bool owned = steam.Detect( product, MakeContext( world.AppFolder( "MyGame" ) ), detection );
                if ( owned != states[ i ].owned )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SteamStorePlugin: the state \"" << states[ i ].what << "\" gives owned=" << owned );
                ASSERT_TRUE( owned == states[ i ].owned && detection.GetManaged() == states[ i ].owned );
            }
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A program that Steam started for the app is a store install without a manifest, and Steam started it for another app is not; the environment of the context and of the machine both count" )
        try
        {
            CProductRig rig( "SteamStarted" );
            CSteamWorld world( "Started" );
            CSteamStoreIntegration steam( &world.view );
            const CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            const CORE::CString root = world.home.DiskPath( "games/mygame" );
            ASSERT_TRUE( world.home.WriteFile( "games/mygame/game.bin", "x" ) );
            CStoreDetection detection;

            // started by Steam for this app: the context says so
            CStoreInstallContext context = MakeContext( root );
            CORE::CString::StringMap environment;
            environment[ "SteamAppId" ] = "480";
            context.SetEnvironment( environment );
            ASSERT_TRUE( steam.Detect( product, context, detection ) );
            ASSERT_TRUE( detection.GetManaged() && detection.GetStartedByStore() );

            // SteamGameId alone is enough
            environment.clear();
            environment[ "SteamGameId" ] = "480";
            context.SetEnvironment( environment );
            ASSERT_TRUE( steam.Detect( product, context, detection ) && detection.GetStartedByStore() );

            // started for another app: Steam started the program, and that does not make this install Steam's
            environment.clear();
            environment[ "SteamAppId" ] = "999";
            context.SetEnvironment( environment );
            ASSERT_FALSE( steam.Detect( product, context, detection ) );
            ASSERT_TRUE( !detection.GetManaged() && detection.GetStartedByStore() );

            // the context says nothing and the environment of the machine does
            context.SetEnvironment( CORE::CString::StringMap() );
            ASSERT_FALSE( steam.Detect( product, context, detection ) );
            ASSERT_FALSE( detection.GetStartedByStore() );
            world.view.environment[ "SteamAppId" ] = "480";
            ASSERT_TRUE( steam.Detect( product, context, detection ) && detection.GetManaged() && detection.GetStartedByStore() );

            // the context wins over the machine
            environment.clear();
            environment[ "SteamAppId" ] = "999";
            context.SetEnvironment( environment );
            ASSERT_FALSE( steam.Detect( product, context, detection ) );
            world.view.environment.clear();

            // text that is not an id is not an environment of Steam
            environment.clear();
            environment[ "SteamAppId" ] = "480; rm -rf";
            context.SetEnvironment( environment );
            ASSERT_FALSE( steam.Detect( product, context, detection ) || detection.GetStartedByStore() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The context host view answers an environment variable of the context first and the machine for the rest" )
        try
        {
            CSteamWorld world( "ContextView" );
            world.view.environment[ "FROM_MACHINE" ] = "machine";
            world.view.environment[ "BOTH" ] = "machine";
            CStoreInstallContext context;
            CORE::CString::StringMap environment;
            environment[ "FROM_CONTEXT" ] = "context";
            environment[ "BOTH" ] = "context";
            environment[ "EMPTY_IN_CONTEXT" ] = "";
            world.view.environment[ "EMPTY_IN_CONTEXT" ] = "machine";
            context.SetEnvironment( environment );
            CSteamContextHostView view( world.view, context );
            ASSERT_TRUE( "context" == view.GetEnvironmentValue( "FROM_CONTEXT" ) );
            ASSERT_TRUE( "machine" == view.GetEnvironmentValue( "FROM_MACHINE" ) );
            ASSERT_TRUE( "context" == view.GetEnvironmentValue( "BOTH" ) );
            ASSERT_TRUE( "machine" == view.GetEnvironmentValue( "EMPTY_IN_CONTEXT" ) );
            ASSERT_TRUE( view.GetEnvironmentValue( "NOTHING" ).IsNULLOrEmpty() );
            ASSERT_TRUE( AUTHPLUGIN::STEAM::STEAMHOST_LINUX == view.GetPlatform() && world.home.DiskPath() == view.GetHomeDirectory() );
            ASSERT_TRUE( world.home.WriteFile( "a/b.txt", "text" ) );
            CORE::CString content;
            ASSERT_TRUE( view.FileExists( world.home.DiskPath( "a/b.txt" ) ) && view.DirectoryExists( world.home.DiskPath( "a" ) ) );
            ASSERT_TRUE( view.ReadTextFile( world.home.DiskPath( "a/b.txt" ), 100, content ) && "text" == content );
            ASSERT_FALSE( view.ReadTextFile( world.home.DiskPath( "a/b.txt" ), 2, content ) );
            CORE::CString::StringVector names;
            ASSERT_TRUE( view.ListDirectory( world.home.DiskPath( "a" ), names ) && 1 == names.size() && "b.txt" == names[ 0 ] );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The registry asks the Steam integration only for a product that Steam sells, finds the install of a game that Steam owns and leaves every other install direct" )
        try
        {
            CProductRig rig( "SteamRegistry" );
            CSteamWorld world( "Registry" );
            CStoreIntegrationRegistry registry;
            ASSERT_TRUE( registry.RegisterProvider( "direct", CStoreIntegrationPtr( new CDirectStoreIntegration() ) ) );
            ASSERT_TRUE( registry.RegisterProvider( "steam", CStoreIntegrationPtr( new CSteamStoreIntegration( &world.view ) ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "steam", CStoreIntegrationPtr( new CSteamStoreIntegration( &world.view ) ) ) );
            CORE::CString::StringVector names;
            registry.GetProviderNames( names );
            ASSERT_TRUE( 2 == names.size() && "direct" == names[ 0 ] && "steam" == names[ 1 ] );
            CStoreIntegrationPtr found;
            ASSERT_TRUE( registry.TryGetProvider( "steam", found ) && !found.IsNULL() && "steam" == found->GetStoreId() );
            ASSERT_TRUE( "steam" == registry.GetOrDirect( "steam" )->GetStoreId() && "direct" == registry.GetOrDirect( "gog" )->GetStoreId() );

            ASSERT_TRUE( world.AddClient() && world.AddApp( 480, "MyGame", 4 ) );
            const CORE::CString root = world.AppFolder( "MyGame" );
            CStoreDetection detection;
            CStoreIntegrationPtr owner;
            UInt32 claimants = 99;

            // the product that Steam sells, in the folder of the app
            const CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            ASSERT_TRUE( registry.DetectOwner( product, MakeContext( root ), detection, &owner, &claimants ) );
            ASSERT_TRUE( 1 == claimants && "steam" == detection.GetStoreId() && "steam" == owner->GetStoreId() && detection.GetManaged() );
            ASSERT_TRUE( 1 == detection.GetOwnedComponents().size() && "base" == detection.GetOwnedComponents()[ 0 ] );

            // the same folder, a product that Steam does not sell: Steam is not asked
            ASSERT_FALSE( registry.DetectOwner( StoreProduct( rig, "otherstore", "480", SteamPage ), MakeContext( root ), detection, &owner, &claimants ) );
            ASSERT_TRUE( 0 == claimants && "direct" == detection.GetStoreId() && !detection.GetManaged() && "direct" == owner->GetStoreId() );

            // the product that Steam sells in a folder that is not the app: a direct install
            ASSERT_FALSE( registry.DetectOwner( product, MakeContext( world.home.DiskPath( "mine" ) ), detection, &owner, &claimants ) );
            ASSERT_TRUE( 0 == claimants && "direct" == detection.GetStoreId() );

            // the plugin goes: the install is direct again
            ASSERT_TRUE( registry.UnregisterProvider( "steam" ) && !registry.UnregisterProvider( "steam" ) );
            ASSERT_FALSE( registry.DetectOwner( product, MakeContext( root ), detection, &owner, &claimants ) );
            ASSERT_TRUE( "direct" == registry.GetOrDirect( "steam" )->GetStoreId() );
            registry.UnregisterAll();
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestLaunchPlanVariants( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The launch plan goes through Steam when the player started the launcher alone, and is a child process with everything passed on unchanged when Steam started the launcher" )
        try
        {
            CProductRig rig( "SteamPlans" );
            CSteamWorld world( "Plans" );
            CSteamStoreIntegration steam( &world.view );
            const CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            ASSERT_TRUE( world.AddClient() && world.AddApp( 480, "MyGame", 4 ) );
            const CORE::CString root = world.AppFolder( "MyGame" );

            // the player started the launcher alone: through Steam
            CStoreInstallContext alone = MakeContext( root );
            CStoreDetection detection;
            ASSERT_TRUE( steam.Detect( product, alone, detection ) && detection.GetManaged() && !detection.GetStartedByStore() );
            CStoreLaunchPlan plan;
            ASSERT_TRUE( steam.GetLaunchPlan( product, alone, detection, plan ) );
            ASSERT_TRUE( plan.IsStoreUri() && !plan.IsChildProcess() && !plan.IsDirect() );
            ASSERT_TRUE( "steam://rungameid/480" == plan.GetUri() && plan.GetArguments().empty() && plan.GetEnvironment().empty() );
            ASSERT_FALSE( plan.GetDetail().IsNULLOrEmpty() );
            CORE::CString::StringVector problems;
            plan.Validate( "plan", problems );
            ASSERT_TRUE( problems.empty() );

            // arguments of the program do not change the way the product starts through Steam: they stay out of the URI
            alone.SetArguments( List( "--windowed", "-novid" ) );
            ASSERT_TRUE( steam.Detect( product, alone, detection ) && !detection.GetStartedByStore() );
            ASSERT_TRUE( steam.GetLaunchPlan( product, alone, detection, plan ) && plan.IsStoreUri() && "steam://rungameid/480" == plan.GetUri() && plan.GetArguments().empty() );

            // Steam started the launcher: the product is a child process of it, with the arguments exactly as they came, in order
            CStoreInstallContext started = MakeContext( root );
            started.SetArguments( List( "-novid", "--connect=10.0.0.1:27015", "with space" ) );
            CORE::CString::StringMap environment;
            environment[ "SteamAppId" ] = "480";
            environment[ "SteamGameId" ] = "480";
            environment[ "HOME" ] = "/home/someone";
            environment[ "LD_PRELOAD" ] = "gameoverlayrenderer.so";
            started.SetEnvironment( environment );
            ASSERT_TRUE( steam.Detect( product, started, detection ) && detection.GetManaged() && detection.GetStartedByStore() );
            ASSERT_TRUE( steam.GetLaunchPlan( product, started, detection, plan ) );
            ASSERT_TRUE( plan.IsChildProcess() && !plan.IsStoreUri() && plan.GetUri().IsNULLOrEmpty() );
            ASSERT_TRUE( started.GetArguments() == plan.GetArguments() && 3 == plan.GetArguments().size() && "with space" == plan.GetArguments()[ 2 ] );
            ASSERT_TRUE( 2 == plan.GetEnvironment().size() && "480" == plan.GetEnvironment().find( "SteamAppId" )->second && "480" == plan.GetEnvironment().find( "SteamGameId" )->second );
            plan.Validate( "plan", problems );
            ASSERT_TRUE( problems.empty() );

            // an install that Steam does not own has no plan from Steam, and nor does a product that Steam does not sell
            CStoreDetection notOurs;
            ASSERT_FALSE( steam.GetLaunchPlan( product, alone, notOurs, plan ) );
            ASSERT_TRUE( plan.GetKind().IsNULLOrEmpty() && !plan.GetDetail().IsNULLOrEmpty() );
            ASSERT_FALSE( steam.GetLaunchPlan( StoreProduct( rig, "otherstore", "480", SteamPage ), alone, detection, plan ) );
            ASSERT_FALSE( steam.GetLaunchPlan( StoreProduct( rig, "steam", "zero", SteamPage ), alone, detection, plan ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestStoreInfo( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The store info says whether the Steam client is there and runs, and names the user the client has logged in, as a hint" )
        try
        {
            CSteamWorld world( "Info" );
            CSteamStoreIntegration steam( &world.view );
            CStoreInfo info;

            // no client
            ASSERT_FALSE( steam.GetStoreInfo( info ) );
            ASSERT_TRUE( "steam" == info.GetStoreId() && "Steam" == info.GetDisplayName() && !info.GetAvailable() && !info.GetRunning() && info.GetUserName().IsNULLOrEmpty() );
            ASSERT_FALSE( info.GetDetail().IsNULLOrEmpty() );

            // a client without a user, not running
            ASSERT_TRUE( world.AddClient( false ) );
            ASSERT_TRUE( steam.GetStoreInfo( info ) );
            ASSERT_TRUE( info.GetAvailable() && !info.GetRunning() && info.GetUserName().IsNULLOrEmpty() );

            // with the user that logged in
            ASSERT_TRUE( world.AddClient( true ) );
            ASSERT_TRUE( steam.GetStoreInfo( info ) );
            ASSERT_TRUE( info.GetAvailable() && !info.GetRunning() && "Alice P" == info.GetUserName() );
            CORE::CString::StringVector problems;
            info.Validate( "info", problems );
            ASSERT_TRUE( problems.empty() );

            // and the client runs
            ASSERT_TRUE( world.home.WriteFile( ".steam/steam.pid", "4242\n" ) );
            world.view.runningProcessId = 4242;
            ASSERT_TRUE( steam.GetStoreInfo( info ) );
            ASSERT_TRUE( info.GetAvailable() && info.GetRunning() );
            world.view.runningProcessId = 0;
            ASSERT_TRUE( steam.GetStoreInfo( info ) && !info.GetRunning() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestPurchaseFilter( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: A purchase target of the Steam integration is a page of the Steam store and nothing else: no other store, no payment link, no trick with the address" )
        try
        {
            CProductRig rig( "SteamBuy" );
            CSteamStoreIntegration steam;

            // the pages of the Steam store
            ASSERT_TRUE( CSteamStoreIntegration::IsSteamStorePage( "https://store.steampowered.com/app/480" ) );
            ASSERT_TRUE( CSteamStoreIntegration::IsSteamStorePage( "https://store.steampowered.com/app/480/My_Game/?curator_clanid=1#reviews" ) );
            ASSERT_TRUE( CSteamStoreIntegration::IsSteamStorePage( "HTTPS://Store.SteamPowered.com:443/app/480" ) );
            ASSERT_TRUE( CSteamStoreIntegration::IsSteamStorePage( "https://store.steampowered.com" ) );

            // what is not
            const char* refused[] = {
                "", "http://store.steampowered.com/app/480", "ftp://store.steampowered.com/app/480", "steam://store/480", "steam://openurl/https://example.com",
                "https://store.epicgames.com/en-US/p/mygame", "https://www.gog.com/game/mygame", "https://www.paypal.com/checkout?item=480", "https://shop.example/480",
                "https://steampowered.com/app/480", "https://help.steampowered.com/en/", "https://steamcommunity.com/app/480", "https://api.steampowered.com/x",
                "https://sub.store.steampowered.com/app/480", "https://store.steampowered.com.evil.example/app/480", "https://evilstore.steampowered.com/app/480",
                "https://store.steampowered.com@evil.example/app/480", "https://store.steampowered.com:pass@evil.example/", "https://evil.example/store.steampowered.com/app/480",
                "https://evil.example\\@store.steampowered.com/app/480", "https://store.steampowered.com:8443/app/480", "https://store.steampowered.com\\@evil.example/",
                "https://store.steampowered.com/app/480 evil", " https://store.steampowered.com/app/480", "https://store.steampowered.com/app/480\n", "https://store.steampowered.com/app/\x01",
                "store.steampowered.com/app/480", "//store.steampowered.com/app/480", "javascript:https://store.steampowered.com/", "data:text/html,https://store.steampowered.com/",
                "https://store.steampowered.com./app/480", "https://[::1]/", "https://127.0.0.1/store.steampowered.com"
            };
            for ( size_t i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
            {
                if ( CSteamStoreIntegration::IsSteamStorePage( refused[ i ] ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "SteamStorePlugin: the address \"" << refused[ i ] << "\" was taken for a page of the Steam store" );
                ASSERT_FALSE( CSteamStoreIntegration::IsSteamStorePage( refused[ i ] ) );
            }

            // the offer of a product that Steam sells with a page of the Steam store
            CStorePurchaseAction action;
            CORE::CString openUri;
            CORE::CString error;
            CProductDefinition product = StoreProduct( rig, "steam", "480", SteamPage );
            ASSERT_TRUE( steam.GetPurchaseAction( product, action ) );
            ASSERT_TRUE( action.GetPurchasable() && "steam" == action.GetStoreId() && action.GetPriceText().IsNULLOrEmpty() && !action.GetDetail().IsNULLOrEmpty() );
            ASSERT_TRUE( steam.BeginPurchase( product, openUri, error ) && SteamPage == openUri && error.IsNULLOrEmpty() );
            CORE::CString::StringVector problems;
            action.Validate( "action", problems );
            ASSERT_TRUE( problems.empty() );

            // a page of anything else in the entry of Steam is never offered: not a store, not a payment link
            const char* offered[] = { "https://store.epicgames.com/en-US/p/mygame", "https://www.paypal.com/checkout", "https://shop.example/480", "https://store.steampowered.com.evil.example/app/480", "", "steam://store/480" };
            for ( size_t i=0; i<sizeof( offered ) / sizeof( offered[ 0 ] ); ++i )
            {
                product = StoreProduct( rig, "steam", "480", offered[ i ] );
                openUri = "stale";
                ASSERT_TRUE( steam.GetPurchaseAction( product, action ) );
                ASSERT_FALSE( action.GetPurchasable() );
                ASSERT_FALSE( action.GetDetail().IsNULLOrEmpty() );
                ASSERT_FALSE( steam.BeginPurchase( product, openUri, error ) );
                ASSERT_TRUE( openUri.IsNULLOrEmpty() && !error.IsNULLOrEmpty() );
            }

            // the publisher does not offer the product, or Steam does not sell it: the page of another store is not a Steam page either
            ASSERT_TRUE( steam.GetPurchaseAction( StoreProduct( rig, "steam", "480", SteamPage, false ), action ) && !action.GetPurchasable() );
            ASSERT_FALSE( steam.BeginPurchase( StoreProduct( rig, "steam", "480", SteamPage, false ), openUri, error ) || !openUri.IsNULLOrEmpty() );
            ASSERT_TRUE( steam.GetPurchaseAction( StoreProduct( rig, "epic", "mygame", SteamPage ), action ) && !action.GetPurchasable() );
            ASSERT_FALSE( steam.BeginPurchase( StoreProduct( rig, "epic", "mygame", "https://store.epicgames.com/p/mygame" ), openUri, error ) || !openUri.IsNULLOrEmpty() );

            // a product that has the entry of Steam and the Epic page in the entry of Epic: only the entry of Steam is read
            product = StoreProduct( rig, "steam", "480", SteamPage );
            CProductStoreEntry epicEntry;
            epicEntry.SetStoreId( "epic" );
            epicEntry.SetApplicationId( "mygame" );
            epicEntry.SetPageUrl( "https://store.epicgames.com/p/mygame" );
            product.AddStore( epicEntry );
            ASSERT_TRUE( steam.BeginPurchase( product, openUri, error ) && SteamPage == openUri );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
TestStoreManagedInstall( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: With the Steam integration of the plugin an install that Steam owns is patched in the content root only: what Steam owns is never written, on disk" )
        try
        {
            CProductRig rig( "SteamManaged" );
            // the library of Steam is the install base of the manager: the install of the product is the folder of the Steam app
            CSteamWorld world( "Managed", &rig.installs, "steamlib" );
            const CORE::CString installBase = rig.installs.GetRoot() + "/steamlib/steamapps/common";
            rig.manager->SetInstallBase( installBase );
            CORE::CString reason;
            PRODMAN::TProductDefinitionVector products;
            products.push_back( StoreProduct( rig, "steam", "480", SteamPage ) );
            const CProductCatalogue catalogue = MakeCatalogue( products );

            // 1: the player installed it with the launcher, there is no Steam yet: everything is installed, the components of the store too
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1 ) ) );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            CORE::CString text;
            ASSERT_TRUE( rig.installs.ReadFile( "steamlib/steamapps/common/mygame/store/game.bin", text ) && "the game binary of release 1" == text );
            ASSERT_TRUE( rig.installs.FileExists( "steamlib/steamapps/common/mygame/art/pack.json" ) );
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && !record.GetStoreManaged() && "direct" == record.GetStoreId() );

            // 2: Steam takes the folder over: its client and the manifest of the app are there, and the plugin is loaded
            ASSERT_TRUE( world.AddClient() && world.AddApp( 480, "mygame", 4, false ) );
            ASSERT_TRUE( rig.stores.RegisterProvider( "steam", CStoreIntegrationPtr( new CSteamStoreIntegration( &world.view ) ) ) );
            rig.Restart();
            rig.manager->SetInstallBase( installBase );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) );
            ASSERT_TRUE( record.GetStoreManaged() && "steam" == record.GetStoreId() && "480" == record.GetStoreApplicationId() );
            ASSERT_TRUE( rig.content.GetRoot() + "/mygame" == record.GetContentRoot() );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( status.IsStoreManaged() && "steam" == status.GetStoreId() );
            CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target );
            ASSERT_TRUE( target->GetSettings().engine.excludeStoreOwnedComponents );
            ASSERT_TRUE( target->GetSettings().engine.excludedComponents.find( "base" ) != target->GetSettings().engine.excludedComponents.end() );

            // 3: a new release changes what Steam owns and what the launcher owns
            GUCEF::map< CORE::CString, CORE::CString > storeBefore;
            ASSERT_TRUE( Snapshot( installBase + "/mygame", storeBefore ) );
            ASSERT_TRUE( storeBefore.size() >= 4 );
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 2, Release( 2 ) ) );
            rig.manager->SetCheckIntervalMs( 100 );
            CStateIs available( rig, "mygame", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( available ) );
            ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
            CInstalledSequenceIs seq2( rig, "mygame", 2 );
            ASSERT_TRUE( rig.PumpUntil( seq2 ) );

            // the folder of Steam is as it was: not a byte written, nothing added, nothing deleted, not even a state directory of the engine
            GUCEF::map< CORE::CString, CORE::CString > storeAfter;
            ASSERT_TRUE( Snapshot( installBase + "/mygame", storeAfter ) );
            ASSERT_TRUE( storeBefore == storeAfter );
            ASSERT_TRUE( rig.installs.ReadFile( "steamlib/steamapps/common/mygame/store/game.bin", text ) && "the game binary of release 1" == text );

            // what the launcher owns is in the content root, of the new release, and nothing of Steam's
            ASSERT_TRUE( rig.content.ReadFile( "mygame/art/pack.json", text ) && "the art pack of release 2" == text );
            ASSERT_TRUE( rig.content.ReadFile( "mygame/launcher/news.txt", text ) && "the news of release 2" == text );
            ASSERT_FALSE( rig.content.FileExists( "mygame/store/game.bin" ) || rig.content.FileExists( "mygame/run.sh" ) );
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && 2 == record.GetInstalledSequence() && record.GetStoreManaged() );

            // the manifest of Steam is untouched as well
            ASSERT_TRUE( rig.installs.ReadFile( "steamlib/steamapps/appmanifest_480.acf", text ) && text == MakeManifest( 480, "mygame", 4 ) );

            // a repair does not touch the folder of Steam either
            CStateIs readyAgain( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.manager->Repair( "mygame", reason ) );
            rig.PumpFor( 300 );
            ASSERT_TRUE( rig.PumpUntil( readyAgain ) );
            ASSERT_TRUE( Snapshot( installBase + "/mygame", storeAfter ) && storeBefore == storeAfter );

            // and the launcher plans its start through Steam: nothing is started here, the plan goes to the caller
            CStoreLaunchPlan plan;
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsStoreUri() && "steam://rungameid/480" == plan.GetUri() );
            rig.PumpFor( 200 );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == rig.StatusOf( "mygame" ).GetState() );
            ASSERT_TRUE( Snapshot( installBase + "/mygame", storeAfter ) && storeBefore == storeAfter );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    GUCEF_TESTFW_TESTCASE( "Test: When Steam started the launcher the product starts as a child process that gets the arguments and the environment of Steam" )
        try
        {
            CProductRig rig( "SteamChild" );
            CScratchDir out( "SteamChildOut" );
            ASSERT_TRUE( out.IsMounted() );
            CSteamWorld world( "Child", &rig.installs, "steamlib" );
            const CORE::CString installBase = rig.installs.GetRoot() + "/steamlib/steamapps/common";
            rig.manager->SetInstallBase( installBase );
            CORE::CString reason;
            PRODMAN::TProductDefinitionVector products;
            products.push_back( StoreProduct( rig, "steam", "480", SteamPage ) );
            const CProductCatalogue catalogue = MakeCatalogue( products );
            // the game writes what it was started with where the test can read it
            const CORE::CString script = "#!/bin/sh\necho \"args:$@ env:$SteamAppId\" > \"" + out.DiskPath( "started.txt" ) + "\"\n";
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1, script ) ) );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );

            // Steam owns the install, and has started the launcher with arguments and its environment
            ASSERT_TRUE( world.AddClient() && world.AddApp( 480, "mygame", 4, false ) );
            ASSERT_TRUE( rig.stores.RegisterProvider( "steam", CStoreIntegrationPtr( new CSteamStoreIntegration( &world.view ) ) ) );
            rig.Restart();
            rig.manager->SetInstallBase( installBase );
            CStoreInstallContext context;
            context.SetArguments( List( "--steam-arg=abc", "second" ) );
            CORE::CString::StringMap environment;
            environment[ "SteamAppId" ] = "480";
            environment[ "SteamGameId" ] = "480";
            context.SetEnvironment( environment );
            rig.manager->SetStoreContext( context );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            rig.PumpFor( 300 );
            if ( TStatus::PRODUCTSTATE_UPDATE_AVAILABLE == rig.StatusOf( "mygame" ).GetState() )
            {
                ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
                ASSERT_TRUE( rig.PumpUntil( ready ) );
            }
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && record.GetStoreManaged() && "steam" == record.GetStoreId() );

            CStoreLaunchPlan plan;
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsChildProcess() && 2 == plan.GetArguments().size() );
            CORE::CString started;
            ASSERT_TRUE( WaitForFile( rig, out, "started.txt", started ) );
            ASSERT_TRUE( started.HasSubstr( "args:--steam-arg=abc second env:480", true ) >= 0 );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
    #endif
}

/*-------------------------------------------------------------------------*/

void
TestPluginRegistration( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The Steam plugin registers its integration in the registry of the module global when it loads and takes it away when it unloads" )
        try
        {
            CStoreIntegrationRegistry& registry = CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
            ASSERT_TRUE( registry.IsRegistered( "direct" ) && !registry.IsRegistered( "steam" ) );
            const UInt32 before = registry.GetProviderCount();

            ASSERT_TRUE( LoadPlugin( "prodmanpluginSTEAM", "prodSteamTest" ) );
            ASSERT_TRUE( registry.IsRegistered( "steam" ) && before + 1 == registry.GetProviderCount() );
            CStoreIntegrationPtr provider;
            ASSERT_TRUE( registry.TryGetProvider( "steam", provider ) && !provider.IsNULL() && "steam" == provider->GetStoreId() );
            // the integration of the plugin is the one that looks at the real machine, and answers for a product of the catalogue
            CProductRig rig( "SteamPluginLoad" );
            CStorePurchaseAction action;
            ASSERT_TRUE( provider->GetPurchaseAction( StoreProduct( rig, "steam", "480", SteamPage ), action ) && action.GetPurchasable() );
            CStoreInfo info;
            provider->GetStoreInfo( info );
            ASSERT_TRUE( "steam" == info.GetStoreId() );
            // the order of registration is the order of loading: direct stays first
            CORE::CString::StringVector names;
            registry.GetProviderNames( names );
            ASSERT_TRUE( "direct" == names[ 0 ] && "steam" == names[ names.size() - 1 ] );
            ASSERT_TRUE( "steam" == registry.GetOrDirect( "steam" )->GetStoreId() );

            // it unloads: the install is direct again for the application that asks the registry
            ASSERT_TRUE( UnloadPluginGroup( "prodSteamTest" ) );
            ASSERT_FALSE( registry.IsRegistered( "steam" ) );
            ASSERT_TRUE( before == registry.GetProviderCount() && registry.IsRegistered( "direct" ) );
            ASSERT_TRUE( "direct" == registry.GetOrDirect( "steam" )->GetStoreId() );
            // a caller that still holds the integration has a working one
            ASSERT_TRUE( "steam" == provider->GetStoreId() );

            // and it loads again, also twice: one registration serves
            ASSERT_TRUE( LoadPlugin( "prodmanpluginSTEAM", "prodSteamTestA" ) );
            ASSERT_TRUE( LoadPlugin( "prodmanpluginSTEAM", "prodSteamTestB" ) );
            ASSERT_TRUE( registry.IsRegistered( "steam" ) && before + 1 == registry.GetProviderCount() );
            ASSERT_TRUE( UnloadPluginGroup( "prodSteamTestA" ) );
            UnloadPluginGroup( "prodSteamTestB" );
            ASSERT_FALSE( registry.IsRegistered( "steam" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The Steam plugin does not take a name that is registered already, and what is not its own stays when it cannot load" )
        try
        {
            CStoreIntegrationRegistry& registry = CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
            CProductRig rig( "SteamPluginForeign" );
            ASSERT_FALSE( registry.IsRegistered( "steam" ) );

            // somebody else has the name "steam": the plugin does not load, and does not take the foreign one away when it gives up
            CFakeStoreIntegration* foreign = new CFakeStoreIntegration( "steam", ".foreign" );
            ASSERT_TRUE( registry.RegisterProvider( "steam", CStoreIntegrationPtr( foreign ) ) );
            ASSERT_FALSE( LoadPlugin( "prodmanpluginSTEAM", "prodSteamForeign" ) );
            ASSERT_TRUE( registry.IsRegistered( "steam" ) );
            CStoreIntegrationPtr provider;
            ASSERT_TRUE( registry.TryGetProvider( "steam", provider ) && provider.GetPointerAlways() == foreign );
            UnloadPluginGroup( "prodSteamForeign" );
            ASSERT_TRUE( registry.TryGetProvider( "steam", provider ) && provider.GetPointerAlways() == foreign );
            provider = CStoreIntegrationPtr();
            ASSERT_TRUE( registry.UnregisterProvider( "steam" ) );
            ASSERT_FALSE( registry.IsRegistered( "steam" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_LONG_TESTCASE( "Test: The registration functions of the plugin work on a registry of their own, and logs hold nothing of an install" )
        try
        {
            TESTFW::CLogTextCapture capture;
            CStoreIntegrationRegistry registry;
            ASSERT_TRUE( RegisterSteamStoreIntegration( registry ) );
            ASSERT_FALSE( RegisterSteamStoreIntegration( registry ) );
            ASSERT_TRUE( capture.Contains( "registered already" ) );
            ASSERT_TRUE( registry.IsRegistered( "steam" ) && 1 == registry.GetProviderCount() );
            ASSERT_TRUE( UnregisterSteamStoreIntegration( registry ) );
            ASSERT_FALSE( UnregisterSteamStoreIntegration( registry ) );
            ASSERT_TRUE( 0 == registry.GetProviderCount() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformSteamStorePluginTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Steam Store Plugin TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "SteamStorePlugin" );

    if ( !PrepareProductCodecs() )
        return;
    TestIdentityAndOwnedComponents();
    TestDetection();
    TestLaunchPlanVariants();
    TestStoreInfo();
    TestPurchaseFilter();
    TestStoreManagedInstall();
    TestPluginRegistration();
}

/*-------------------------------------------------------------------------*/
