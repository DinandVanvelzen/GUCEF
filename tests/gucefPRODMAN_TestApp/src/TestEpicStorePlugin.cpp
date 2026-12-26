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

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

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

#ifndef GUCEF_PRODMANPLUGIN_EPIC_H
#include "prodmanpluginEPIC.h"
#define GUCEF_PRODMANPLUGIN_EPIC_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_H ? */

#ifndef GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H
#include "prodmanpluginEPIC_CEpicStoreIntegration.h"
#define GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_CEPICSTOREINTEGRATION_H ? */

#ifndef GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H
#include "prodmanpluginEPIC_CEpicContextHostView.h"
#define GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H
#endif /* GUCEF_PRODMANPLUGIN_EPIC_CEPICCONTEXTHOSTVIEW_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#include "pluginglueEPIC_CEpicLaunchArguments.h"
#define GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_CEPICLAUNCHARGUMENTS_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H
#include "TestStorePluginCommon.h"
#define GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTSTOREPLUGINCOMMON_H ? */

#ifndef GUCEF_PRODMAN_TESTAPP_TESTSCRATCHEPICHOST_H
#include "TestScratchEpicHost.h"
#define GUCEF_PRODMAN_TESTAPP_TESTSCRATCHEPICHOST_H
#endif /* GUCEF_PRODMAN_TESTAPP_TESTSCRATCHEPICHOST_H ? */

#include "TestEpicStorePlugin.h"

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
using namespace GUCEF::PRODMANPLUGIN::EPIC;
using namespace UpdateTest;
using namespace ProductTest;
using namespace StorePluginTest;

typedef CProductStatus TStatus;

namespace {

static const char* EpicPage = "https://store.epicgames.com/en-US/p/mygame";

/** The exchange code of the launcher: what must never be in a text */
static const char* Secret = "EXCHANGECODE-0123456789abcdef";

/*-------------------------------------------------------------------------*/

/**
 *  Made up files of the Epic launcher on the real file system: the home of the user, %ProgramData%, and the folders of games. The
 *  games are in a scratch directory of the world, or in one the test gives (the install base of a product manager, so that the
 *  install of the product is the folder of the app)
 */
class CEpicWorld
{
    public:

    UpdateTest::CScratchDir machine;                    /**< the home directory and %ProgramData% */
    CScratchEpicHostView view;
    UpdateTest::CScratchDir ownGames;
    UpdateTest::CScratchDir* games;

    explicit CEpicWorld( const CORE::CString& name, UpdateTest::CScratchDir* gamesDir = GUCEF_NULL )
        : machine( "EpcMachine" + name )
        , view( machine.DiskPath( "home" ), machine.DiskPath( "ProgramData" ) )
        , ownGames( "EpcGames" + name )
        , games( GUCEF_NULL != gamesDir ? gamesDir : &ownGames )
    {
    }

    CORE::CString GameFolder( const CORE::CString& name ) const
    {
        return games->DiskPath( name );
    }

    /** LauncherInstalled.dat with the apps of the list: "name" and the folder of each */
    bool AddLauncherInstalled( const CORE::CString::StringVector& appNames, const CORE::CString::StringVector& folders )
    {
        CORE::CString text = "{\"InstallationList\":[";
        for ( size_t i=0; i<appNames.size(); ++i )
        {
            if ( i > 0 )
                text += ",";
            text += "{\"InstallLocation\":\"" + folders[ i ] + "\",\"NamespaceId\":\"ns" + CORE::ToString( (UInt32) i ) + "\",\"ItemId\":\"item" + CORE::ToString( (UInt32) i ) +
                    "\",\"ArtifactId\":\"" + appNames[ i ] + "\",\"AppVersion\":\"1.0\",\"AppName\":\"" + appNames[ i ] + "\"}";
        }
        text += "]}";
        return machine.WriteFile( "ProgramData/Epic/UnrealEngineLauncher/LauncherInstalled.dat", text );
    }

    /** The folder of the launcher in a game folder: what the launcher puts in an install */
    bool AddStoreFolder( const CORE::CString& gameFolderRelative, bool staged = false )
    {
        bool ok = games->WriteFile( gameFolderRelative + "/.egstore/0123456789ABCDEF.manifest", "manifest" );
        if ( staged )
            ok = games->WriteFile( gameFolderRelative + "/.egstore/Pending/chunk.bin", "pending" ) && ok;
        return ok;
    }

    private:

    CEpicWorld( const CEpicWorld& src );
    CEpicWorld& operator=( const CEpicWorld& src );
};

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

/** The arguments with which the launcher starts a game it has an exchange code for */
CORE::CString::StringVector
LauncherArguments( const CORE::CString& appName = "epicgame" )
{
    CORE::CString::StringVector arguments;
    arguments.push_back( "-AUTH_LOGIN=unused" );
    arguments.push_back( CORE::CString( "-AUTH_PASSWORD=" ) + Secret );
    arguments.push_back( "-AUTH_TYPE=exchangecode" );
    arguments.push_back( "-epicapp=" + appName );
    arguments.push_back( "-epicenv=Prod" );
    arguments.push_back( "-EpicPortal" );
    arguments.push_back( "-epicusername=Player One" );
    arguments.push_back( "-epicuserid=0123456789abcdef0123456789abcdef" );
    arguments.push_back( "-epiclocale=en-US" );
    return arguments;
}

/*-------------------------------------------------------------------------*/

CStoreInstallContext
MakeContext( const CORE::CString& nativeRoot, const CORE::CString::StringVector& arguments = CORE::CString::StringVector() )
{
    CStoreInstallContext context;
    context.SetInstallRoot( "installs/mygame" );
    context.SetNativeInstallRoot( nativeRoot );
    context.SetArguments( arguments );
    return context;
}

/*-------------------------------------------------------------------------*/

/** Whether any text that the integration made says anything of the exchange code */
bool
HoldsSecret( const CStoreDetection& detection, const CStoreLaunchPlan& plan, const CStoreInfo& info, const CStorePurchaseAction& action )
{
    return detection.GetDetail().HasSubstr( Secret, true ) >= 0 || detection.GetApplicationId().HasSubstr( Secret, true ) >= 0 ||
           plan.GetDetail().HasSubstr( Secret, true ) >= 0 || plan.GetUri().HasSubstr( Secret, true ) >= 0 ||
           info.GetDetail().HasSubstr( Secret, true ) >= 0 || info.GetUserName().HasSubstr( Secret, true ) >= 0 || info.GetDisplayName().HasSubstr( Secret, true ) >= 0 ||
           action.GetDetail().HasSubstr( Secret, true ) >= 0 || action.GetLabel().HasSubstr( Secret, true ) >= 0;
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
TestIdentityAndTemplate( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The Epic integration is the provider \"epic\", owns what the catalogue marks as owned by a store and only for a product that the Epic launcher sells" )
        try
        {
            CProductRig rig( "EpicIdentity" );
            CEpicWorld world( "Identity" );
            CEpicStoreIntegration epic( &world.view );
            ASSERT_TRUE( "epic" == epic.GetStoreId() && "epic" == CORE::CString( CEpicStoreIntegration::StoreIdText() ) );
            ASSERT_TRUE( &world.view == &epic.GetHostView() );

            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            CORE::CString::StringVector owned;
            owned.push_back( "stale" );
            epic.GetOwnedComponents( product, owned );
            ASSERT_TRUE( 1 == owned.size() && "base" == owned[ 0 ] );
            owned.push_back( "stale" );
            epic.GetOwnedComponents( StoreProduct( rig, "otherstore", "epicgame", EpicPage ), owned );
            ASSERT_TRUE( owned.empty() );

            // the names of the apps that can be put in an address
            ASSERT_TRUE( CEpicStoreIntegration::IsUsableAppName( "epicgame" ) && CEpicStoreIntegration::IsUsableAppName( "Fort.Night_2-x" ) && CEpicStoreIntegration::IsUsableAppName( "b3e1c9f0a1d24e0f9c1a7d6e5f4a3b2c" ) );
            ASSERT_FALSE( CEpicStoreIntegration::IsUsableAppName( "" ) );
            ASSERT_FALSE( CEpicStoreIntegration::IsUsableAppName( "a b" ) || CEpicStoreIntegration::IsUsableAppName( "a/b" ) || CEpicStoreIntegration::IsUsableAppName( "a?b" ) );
            ASSERT_FALSE( CEpicStoreIntegration::IsUsableAppName( "a&b" ) || CEpicStoreIntegration::IsUsableAppName( "a#b" ) || CEpicStoreIntegration::IsUsableAppName( "a%20b" ) );
            ASSERT_FALSE( CEpicStoreIntegration::IsUsableAppName( "\xC3\xBC" ) || CEpicStoreIntegration::IsUsableAppName( "a\nb" ) );
            CORE::CString tooLong;
            for ( UInt32 i=0; i<129; ++i )
                tooLong += "a";
            ASSERT_FALSE( CEpicStoreIntegration::IsUsableAppName( tooLong ) );
            ASSERT_TRUE( CEpicStoreIntegration::IsUsableAppName( tooLong.CutChars( 1, false ) ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The launch URI of the launcher is a template with the AppName in it: configurable, checked, and never made with a name that could change the address" )
        try
        {
            CEpicWorld world( "Template" );
            CEpicStoreIntegration epic( &world.view );
            ASSERT_TRUE( "com.epicgames.launcher://apps/{app}?action=launch&silent=true" == CORE::CString( CEpicStoreIntegration::DefaultLaunchUriTemplate() ) );
            ASSERT_TRUE( CORE::CString( CEpicStoreIntegration::DefaultLaunchUriTemplate() ) == epic.GetLaunchUriTemplate() );

            CORE::CString uri;
            ASSERT_TRUE( CEpicStoreIntegration::MakeLaunchUri( epic.GetLaunchUriTemplate(), "epicgame", uri ) );
            ASSERT_TRUE( "com.epicgames.launcher://apps/epicgame?action=launch&silent=true" == uri );
            ASSERT_TRUE( CEpicStoreIntegration::MakeLaunchUri( "x://{app}", "a", uri ) && "x://a" == uri );
            ASSERT_TRUE( CEpicStoreIntegration::MakeLaunchUri( "x://run?id={app}&go", "a.b-c_D", uri ) && "x://run?id=a.b-c_D&go" == uri );
            ASSERT_FALSE( CEpicStoreIntegration::MakeLaunchUri( "x://run", "a", uri ) );                       // no place for the name
            ASSERT_FALSE( CEpicStoreIntegration::MakeLaunchUri( "x://{app}/{app}", "a", uri ) );               // two places
            ASSERT_FALSE( CEpicStoreIntegration::MakeLaunchUri( "", "a", uri ) );
            ASSERT_FALSE( CEpicStoreIntegration::MakeLaunchUri( "x://{app}", "a/../b", uri ) || !uri.IsNULLOrEmpty() );
            ASSERT_FALSE( CEpicStoreIntegration::MakeLaunchUri( "x://{app}", "a&action=evil", uri ) );
            ASSERT_FALSE( CEpicStoreIntegration::MakeLaunchUri( "x://{app}", "", uri ) );

            // a template that is configured: usable, or refused with the old one staying
            ASSERT_TRUE( epic.SetLaunchUriTemplate( "my-launcher://run/{app}" ) && "my-launcher://run/{app}" == epic.GetLaunchUriTemplate() );
            ASSERT_FALSE( epic.SetLaunchUriTemplate( "my-launcher://run/" ) );
            ASSERT_FALSE( epic.SetLaunchUriTemplate( "my-launcher://{app}/{app}" ) );
            ASSERT_FALSE( epic.SetLaunchUriTemplate( "my-launcher://run/ {app}" ) );
            ASSERT_FALSE( epic.SetLaunchUriTemplate( "my-launcher://run/{app}\n" ) );
            ASSERT_FALSE( epic.SetLaunchUriTemplate( "my-launcher:\\\\run\\{app}" ) );
            ASSERT_FALSE( epic.SetLaunchUriTemplate( "{app}" ) );
            ASSERT_TRUE( "my-launcher://run/{app}" == epic.GetLaunchUriTemplate() );
            // an empty one says that the launcher cannot be asked to start anything
            ASSERT_TRUE( epic.SetLaunchUriTemplate( "" ) && epic.GetLaunchUriTemplate().IsNULLOrEmpty() );
            ASSERT_TRUE( epic.SetLaunchUriTemplate( CEpicStoreIntegration::DefaultLaunchUriTemplate() ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: The Epic launcher owns an install when its store folder or its list of installs says so for this app at the install root, and in no other case" )
        try
        {
            CProductRig rig( "EpicDetect" );
            CEpicWorld world( "Detect" );
            CEpicStoreIntegration epic( &world.view );
            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            const CORE::CString root = world.GameFolder( "mygame" );
            ASSERT_TRUE( world.games->WriteFile( "mygame/game.bin", "the bytes" ) );
            CStoreDetection detection;

            // nothing of the launcher on this machine, and no mark in the folder
            ASSERT_FALSE( epic.Detect( product, MakeContext( root ), detection ) );
            ASSERT_TRUE( !detection.GetManaged() && "epic" == detection.GetStoreId() && "epicgame" == detection.GetApplicationId() && !detection.GetStartedByStore() );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );

            // the .egstore folder of the install
            ASSERT_TRUE( world.AddStoreFolder( "mygame" ) );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root ), detection ) );
            ASSERT_TRUE( detection.GetManaged() && "epic" == detection.GetStoreId() && "epicgame" == detection.GetApplicationId() && !detection.GetStartedByStore() );
            ASSERT_TRUE( 1 == detection.GetOwnedComponents().size() && "base" == detection.GetOwnedComponents()[ 0 ] );
            CORE::CString::StringVector problems;
            detection.Validate( "detection", problems );
            ASSERT_TRUE( problems.empty() );

            // an install with staged files is the launcher's still, and so is a folder inside of the install
            ASSERT_TRUE( world.AddStoreFolder( "staged", true ) && world.games->WriteFile( "staged/game.bin", "x" ) );
            ASSERT_TRUE( epic.Detect( product, MakeContext( world.GameFolder( "staged" ) ), detection ) && detection.GetManaged() );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root + "/" ), detection ) && detection.GetManaged() );

            // not the folder of an install of the launcher
            ASSERT_TRUE( world.games->WriteFile( "mine/game.bin", "x" ) );
            ASSERT_FALSE( epic.Detect( product, MakeContext( world.GameFolder( "mine" ) ), detection ) );
            ASSERT_FALSE( detection.GetManaged() );

            // no directory to look at, an AppName that cannot be one, and what the catalogue lists
            ASSERT_FALSE( epic.Detect( product, MakeContext( "" ), detection ) );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );
            ASSERT_FALSE( epic.Detect( StoreProduct( rig, "epic", "../etc", EpicPage ), MakeContext( root ), detection ) );
            ASSERT_FALSE( epic.Detect( StoreProduct( rig, "epic", "a b", EpicPage ), MakeContext( root ), detection ) );
            ASSERT_FALSE( epic.Detect( StoreProduct( rig, "otherstore", "epicgame", EpicPage ), MakeContext( root ), detection ) );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: LauncherInstalled.dat decides which app the folder is: this one, another one, or this one somewhere else" )
        try
        {
            CProductRig rig( "EpicList" );
            CEpicWorld world( "List" );
            CEpicStoreIntegration epic( &world.view );
            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            const CORE::CString root = world.GameFolder( "mygame" );
            ASSERT_TRUE( world.games->WriteFile( "mygame/game.bin", "x" ) && world.games->WriteFile( "other/game.bin", "x" ) );
            CStoreDetection detection;

            // the list names this app at this folder: the launcher's, with no store folder in it
            ASSERT_TRUE( world.AddLauncherInstalled( List( "epicgame" ), List( root.C_String() ) ) );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root ), detection ) && detection.GetManaged() );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root + "/bin" ), detection ) && detection.GetManaged() );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root + "/" ), detection ) && detection.GetManaged() );

            // the name of the app is not case sensitive
            ASSERT_TRUE( epic.Detect( StoreProduct( rig, "epic", "EpicGame", EpicPage ), MakeContext( root ), detection ) && detection.GetManaged() );

            // the list names this app, and it is installed somewhere else: this folder is not that install
            ASSERT_TRUE( epic.Detect( product, MakeContext( root ), detection ) );
            ASSERT_FALSE( epic.Detect( product, MakeContext( world.GameFolder( "other" ) ), detection ) );
            ASSERT_FALSE( detection.GetManaged() );

            // the list names another app at this folder: it is the install of that app
            ASSERT_TRUE( world.AddLauncherInstalled( List( "otherapp" ), List( root.C_String() ) ) );
            ASSERT_FALSE( epic.Detect( product, MakeContext( root ), detection ) );
            ASSERT_FALSE( detection.GetManaged() );
            ASSERT_FALSE( detection.GetDetail().IsNULLOrEmpty() );

            // both apps in the list, and the folder of this one
            ASSERT_TRUE( world.AddLauncherInstalled( List( "otherapp", "epicgame" ), List( world.GameFolder( "other" ).C_String(), root.C_String() ) ) );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root ), detection ) && detection.GetManaged() );
            ASSERT_FALSE( epic.Detect( product, MakeContext( world.GameFolder( "other" ) ), detection ) );
            ASSERT_FALSE( detection.GetManaged() );

            // an app that the list has at a folder that does not exist is not installed
            ASSERT_TRUE( world.AddLauncherInstalled( List( "epicgame" ), List( world.GameFolder( "gone" ).C_String() ) ) );
            ASSERT_FALSE( epic.Detect( product, MakeContext( world.GameFolder( "gone" ) ), detection ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: A program that the Epic launcher started for the app is a store install without any file, and one it started for another app is not; the arguments of the context and of the machine both count" )
        try
        {
            CProductRig rig( "EpicStarted" );
            CEpicWorld world( "Started" );
            CEpicStoreIntegration epic( &world.view );
            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            const CORE::CString root = world.GameFolder( "mygame" );
            ASSERT_TRUE( world.games->WriteFile( "mygame/game.bin", "x" ) );
            CStoreDetection detection;

            // started for this app, the arguments are those of the context
            ASSERT_TRUE( epic.Detect( product, MakeContext( root, LauncherArguments() ), detection ) );
            ASSERT_TRUE( detection.GetManaged() && detection.GetStartedByStore() );

            // the names of the arguments are not case sensitive, and nor is the app
            ASSERT_TRUE( epic.Detect( product, MakeContext( root, List( "-EPICAPP=EPICGAME" ) ), detection ) && detection.GetManaged() && detection.GetStartedByStore() );

            // started for another app: the launcher started this program, and that does not make this install the launcher's
            ASSERT_FALSE( epic.Detect( product, MakeContext( root, LauncherArguments( "otherapp" ) ), detection ) );
            ASSERT_TRUE( !detection.GetManaged() && detection.GetStartedByStore() );

            // arguments that are not the launcher's
            ASSERT_FALSE( epic.Detect( product, MakeContext( root, List( "--windowed", "-novid" ) ), detection ) );
            ASSERT_FALSE( detection.GetStartedByStore() );

            // the context has no arguments and the command line of the machine has them
            world.view.SetCommandLine( "game.exe -epicapp=epicgame -epicusername=Alice" );
            ASSERT_TRUE( epic.Detect( product, MakeContext( root ), detection ) && detection.GetManaged() && detection.GetStartedByStore() );

            // the arguments of the context win over those of the machine
            ASSERT_FALSE( epic.Detect( product, MakeContext( root, List( "--windowed" ) ), detection ) );
            ASSERT_FALSE( detection.GetStartedByStore() );
            world.view.SetCommandLine( "" );
            ASSERT_FALSE( epic.Detect( product, MakeContext( root ), detection ) );
            ASSERT_FALSE( detection.GetStartedByStore() );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The context host view makes a command line of the arguments of the context that reads back as the same arguments, and leaves the rest to the machine" )
        try
        {
            CEpicWorld world( "ContextView" );
            world.view.environment[ "FROM_MACHINE" ] = "machine";
            world.view.environment[ "BOTH" ] = "machine";
            world.view.SetCommandLine( "machine.exe -epicapp=frommachine" );

            // no arguments in the context: the command line of the machine
            CStoreInstallContext context;
            CORE::CString::StringMap environment;
            environment[ "BOTH" ] = "context";
            environment[ "FROM_CONTEXT" ] = "context";
            context.SetEnvironment( environment );
            {
                CEpicContextHostView view( world.view, context );
                CORE::CString commandLine = view.GetCommandLineText();
                ASSERT_TRUE( "machine.exe -epicapp=frommachine" == commandLine );
                ASSERT_TRUE( "context" == view.GetEnvironmentValue( "BOTH" ) && "context" == view.GetEnvironmentValue( "FROM_CONTEXT" ) && "machine" == view.GetEnvironmentValue( "FROM_MACHINE" ) );
                ASSERT_TRUE( PLUGINGLUE::EPIC::EPICHOST_WINDOWS == view.GetPlatform() && world.machine.DiskPath( "home" ) == view.GetHomeDirectory() );
                ASSERT_TRUE( world.machine.WriteFile( "a/b.txt", "text" ) );
                CORE::CString content;
                ASSERT_TRUE( view.FileExists( world.machine.DiskPath( "a/b.txt" ) ) && view.DirectoryExists( world.machine.DiskPath( "a" ) ) && view.ReadTextFile( world.machine.DiskPath( "a/b.txt" ), 100, content ) && "text" == content );
                CORE::CString::StringVector names;
                ASSERT_TRUE( view.ListDirectory( world.machine.DiskPath( "a" ), names ) && 1 == names.size() && "b.txt" == names[ 0 ] );
            }

            // arguments in the context: they are the command line, with what has a blank or a quote quoted, and they read back as they are
            CORE::CString::StringVector arguments = LauncherArguments();
            arguments.push_back( "-epicnote=say \"hi\" there" );
            arguments.push_back( "" );
            context.SetArguments( arguments );
            CEpicContextHostView view( world.view, context );
            CORE::CString commandLine = view.GetCommandLineText();
            ASSERT_TRUE( commandLine.HasSubstr( "\"-epicusername=Player One\"", true ) >= 0 );
            ASSERT_TRUE( commandLine.HasSubstr( "-AUTH_LOGIN=unused", true ) >= 0 && commandLine.HasSubstr( "frommachine", true ) < 0 );
            PLUGINGLUE::EPIC::CEpicLaunchArguments parsed;
            ASSERT_TRUE( parsed.Parse( commandLine ) );
            ASSERT_TRUE( parsed.IsLaunchedByEpic() && "epicgame" == parsed.appName && "Player One" == parsed.userName && "Prod" == parsed.environment && parsed.epicPortal );
            ASSERT_TRUE( parsed.HasExchangeCode() );
            CORE::SecureWipeString( commandLine );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The registry asks the Epic integration only for a product that the launcher sells, finds the install of a game it owns and leaves every other install direct" )
        try
        {
            CProductRig rig( "EpicRegistry" );
            CEpicWorld world( "Registry" );
            CStoreIntegrationRegistry registry;
            ASSERT_TRUE( registry.RegisterProvider( "direct", CStoreIntegrationPtr( new CDirectStoreIntegration() ) ) );
            ASSERT_TRUE( registry.RegisterProvider( "epic", CStoreIntegrationPtr( new CEpicStoreIntegration( &world.view ) ) ) );
            ASSERT_FALSE( registry.RegisterProvider( "epic", CStoreIntegrationPtr( new CEpicStoreIntegration( &world.view ) ) ) );
            CORE::CString::StringVector names;
            registry.GetProviderNames( names );
            ASSERT_TRUE( 2 == names.size() && "direct" == names[ 0 ] && "epic" == names[ 1 ] );
            CStoreIntegrationPtr found;
            ASSERT_TRUE( registry.TryGetProvider( "epic", found ) && !found.IsNULL() && "epic" == found->GetStoreId() );
            ASSERT_TRUE( "epic" == registry.GetOrDirect( "epic" )->GetStoreId() && "direct" == registry.GetOrDirect( "steam" )->GetStoreId() );

            ASSERT_TRUE( world.games->WriteFile( "mygame/game.bin", "x" ) && world.AddStoreFolder( "mygame" ) );
            const CORE::CString root = world.GameFolder( "mygame" );
            CStoreDetection detection;
            CStoreIntegrationPtr owner;
            UInt32 claimants = 99;
            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            ASSERT_TRUE( registry.DetectOwner( product, MakeContext( root ), detection, &owner, &claimants ) );
            ASSERT_TRUE( 1 == claimants && "epic" == detection.GetStoreId() && "epic" == owner->GetStoreId() && detection.GetManaged() );
            ASSERT_TRUE( 1 == detection.GetOwnedComponents().size() && "base" == detection.GetOwnedComponents()[ 0 ] );

            // a product that the launcher does not sell, in the same folder
            ASSERT_FALSE( registry.DetectOwner( StoreProduct( rig, "otherstore", "epicgame", EpicPage ), MakeContext( root ), detection, &owner, &claimants ) );
            ASSERT_TRUE( 0 == claimants && "direct" == detection.GetStoreId() && "direct" == owner->GetStoreId() );

            // the plugin goes
            ASSERT_TRUE( registry.UnregisterProvider( "epic" ) && !registry.UnregisterProvider( "epic" ) );
            ASSERT_FALSE( registry.DetectOwner( product, MakeContext( root ), detection, &owner, &claimants ) );
            ASSERT_TRUE( "direct" == registry.GetOrDirect( "epic" )->GetStoreId() );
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
TestLaunchPlansAndSecret( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Test: The launch plan goes through the launcher URI when the player started the launcher alone, and is a child process with the arguments of the launcher passed on unchanged when the launcher started it" )
        try
        {
            CProductRig rig( "EpicPlans" );
            CEpicWorld world( "Plans" );
            CEpicStoreIntegration epic( &world.view );
            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            ASSERT_TRUE( world.games->WriteFile( "mygame/game.bin", "x" ) && world.AddStoreFolder( "mygame" ) );
            const CORE::CString root = world.GameFolder( "mygame" );
            CORE::CString::StringVector problems;

            // alone: through the launcher
            CStoreInstallContext alone = MakeContext( root );
            CStoreDetection detection;
            ASSERT_TRUE( epic.Detect( product, alone, detection ) && detection.GetManaged() && !detection.GetStartedByStore() );
            CStoreLaunchPlan plan;
            ASSERT_TRUE( epic.GetLaunchPlan( product, alone, detection, plan ) );
            ASSERT_TRUE( plan.IsStoreUri() && !plan.IsChildProcess() );
            ASSERT_TRUE( "com.epicgames.launcher://apps/epicgame?action=launch&silent=true" == plan.GetUri() && plan.GetArguments().empty() && plan.GetEnvironment().empty() );
            ASSERT_FALSE( plan.GetDetail().IsNULLOrEmpty() );
            plan.Validate( "plan", problems );
            ASSERT_TRUE( problems.empty() );

            // alone, with a launch URI that is configured
            ASSERT_TRUE( epic.SetLaunchUriTemplate( "my-launcher://run/{app}" ) );
            ASSERT_TRUE( epic.GetLaunchPlan( product, alone, detection, plan ) && plan.IsStoreUri() && "my-launcher://run/epicgame" == plan.GetUri() );
            // and with none: the launcher cannot be asked, and there is no plan
            ASSERT_TRUE( epic.SetLaunchUriTemplate( "" ) );
            ASSERT_FALSE( epic.GetLaunchPlan( product, alone, detection, plan ) );
            ASSERT_TRUE( plan.GetKind().IsNULLOrEmpty() && !plan.GetDetail().IsNULLOrEmpty() );
            ASSERT_TRUE( epic.SetLaunchUriTemplate( CEpicStoreIntegration::DefaultLaunchUriTemplate() ) );

            // the launcher started us: a child process, with the arguments as they came
            const CORE::CString::StringVector arguments = LauncherArguments();
            CStoreInstallContext started = MakeContext( root, arguments );
            ASSERT_TRUE( epic.Detect( product, started, detection ) && detection.GetManaged() && detection.GetStartedByStore() );
            ASSERT_TRUE( epic.GetLaunchPlan( product, started, detection, plan ) );
            ASSERT_TRUE( plan.IsChildProcess() && !plan.IsStoreUri() && plan.GetUri().IsNULLOrEmpty() && plan.GetEnvironment().empty() );
            ASSERT_TRUE( arguments == plan.GetArguments() && 9 == plan.GetArguments().size() );
            ASSERT_TRUE( ( CORE::CString( "-AUTH_PASSWORD=" ) + Secret ) == plan.GetArguments()[ 1 ] && "-epicusername=Player One" == plan.GetArguments()[ 6 ] );
            plan.Validate( "plan", problems );
            ASSERT_TRUE( problems.empty() );

            // an install the launcher does not own, or a product it does not sell, or an AppName that cannot be one: no plan
            CStoreDetection notOurs;
            ASSERT_FALSE( epic.GetLaunchPlan( product, started, notOurs, plan ) );
            ASSERT_TRUE( plan.GetKind().IsNULLOrEmpty() && plan.GetArguments().empty() && !plan.GetDetail().IsNULLOrEmpty() );
            ASSERT_FALSE( epic.GetLaunchPlan( StoreProduct( rig, "otherstore", "epicgame", EpicPage ), started, detection, plan ) );
            ASSERT_FALSE( epic.GetLaunchPlan( StoreProduct( rig, "epic", "a b", EpicPage ), started, detection, plan ) && plan.GetArguments().size() > 0 );
            ASSERT_FALSE( epic.GetLaunchPlan( StoreProduct( rig, "epic", "a b", EpicPage ), alone, detection, plan ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The exchange code of the launcher is in the arguments that are passed on and in no log line, detail, URI, store text or error of the integration" )
        try
        {
            CProductRig rig( "EpicSecret" );
            CEpicWorld world( "Secret" );
            CEpicStoreIntegration epic( &world.view );
            CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            ASSERT_TRUE( world.games->WriteFile( "mygame/game.bin", "x" ) && world.AddStoreFolder( "mygame" ) );
            const CORE::CString root = world.GameFolder( "mygame" );

            TESTFW::CLogTextCapture capture;
            CStoreInstallContext started = MakeContext( root, LauncherArguments() );
            CStoreDetection detection;
            CStoreLaunchPlan plan;
            CStoreInfo info;
            CStorePurchaseAction action;
            CORE::CString openUri;
            CORE::CString error;

            // every call of the interface, with the arguments of the launcher in the context
            CStoreDetection other;
            epic.Detect( StoreProduct( rig, "otherstore", "epicgame", EpicPage ), started, other );
            CStoreIntegrationRegistry registry;
            registry.RegisterProvider( "direct", CStoreIntegrationPtr( new CDirectStoreIntegration() ) );
            registry.RegisterProvider( "epic", CStoreIntegrationPtr( new CEpicStoreIntegration( &world.view ) ) );
            ASSERT_TRUE( registry.DetectOwner( product, started, detection ) );
            ASSERT_TRUE( epic.Detect( product, started, detection ) && detection.GetStartedByStore() );
            ASSERT_TRUE( epic.GetLaunchPlan( product, started, detection, plan ) && plan.IsChildProcess() );
            ASSERT_TRUE( plan.GetArguments() == started.GetArguments() );
            epic.GetStoreInfo( info );
            epic.GetPurchaseAction( product, action );
            epic.BeginPurchase( product, openUri, error );
            CStoreDetection notOurs;
            epic.GetLaunchPlan( product, started, notOurs, plan );
            CStoreLaunchPlan noPlan;
            epic.GetLaunchPlan( StoreProduct( rig, "epic", "a b", EpicPage ), started, detection, noPlan );
            epic.Detect( StoreProduct( rig, "epic", "a b", EpicPage ), started, other );
            ASSERT_TRUE( epic.Detect( product, started, detection ) );
            ASSERT_TRUE( epic.GetLaunchPlan( product, started, detection, plan ) );

            ASSERT_FALSE( HoldsSecret( detection, plan, info, action ) );
            ASSERT_FALSE( HoldsSecret( other, noPlan, info, action ) || error.HasSubstr( Secret, true ) >= 0 || openUri.HasSubstr( Secret, true ) >= 0 );
            ASSERT_FALSE( other.GetDetail().HasSubstr( Secret, true ) >= 0 );
            // the arguments themselves are not text of the integration: the plan carries them for the product to log in with
            ASSERT_TRUE( plan.GetArguments()[ 1 ] == CORE::CString( "-AUTH_PASSWORD=" ) + Secret );
            ASSERT_FALSE( capture.Contains( Secret ) );
            ASSERT_FALSE( capture.Contains( "AUTH_PASSWORD" ) );
            // the plugin does log what it decides, without the arguments
            CORE::CString::StringVector problems;
            plan.Validate( "plan", problems );
            ASSERT_TRUE( problems.empty() );

            // the way a command line is made safe for a log
            CORE::CString commandLine = "game.exe -AUTH_LOGIN=unused -AUTH_PASSWORD=" + CORE::CString( Secret ) + " -AUTH_TYPE=exchangecode";
            const CORE::CString redacted = PLUGINGLUE::EPIC::CEpicLaunchArguments::RedactSecrets( commandLine );
            ASSERT_TRUE( redacted.HasSubstr( Secret, true ) < 0 && redacted.HasSubstr( "-AUTH_PASSWORD=***", true ) >= 0 );
            CORE::SecureWipeString( commandLine );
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

    GUCEF_TESTFW_TESTCASE( "Test: The store info says whether the Epic launcher has been used on this machine, whether it started this program, and names the user it gave to the program" )
        try
        {
            CEpicWorld world( "Info" );
            CEpicStoreIntegration epic( &world.view );
            CStoreInfo info;

            // no launcher
            ASSERT_FALSE( epic.GetStoreInfo( info ) );
            ASSERT_TRUE( "epic" == info.GetStoreId() && "Epic Games" == info.GetDisplayName() && !info.GetAvailable() && !info.GetRunning() && info.GetUserName().IsNULLOrEmpty() );
            ASSERT_FALSE( info.GetDetail().IsNULLOrEmpty() );

            // the launcher left its list of installs
            ASSERT_TRUE( world.AddLauncherInstalled( CORE::CString::StringVector(), CORE::CString::StringVector() ) );
            ASSERT_TRUE( epic.GetStoreInfo( info ) );
            ASSERT_TRUE( info.GetAvailable() && !info.GetRunning() && info.GetUserName().IsNULLOrEmpty() );
            CORE::CString::StringVector problems;
            info.Validate( "info", problems );
            ASSERT_TRUE( problems.empty() );

            // the launcher started this program, with the exchange code in the command line of the machine
            world.view.SetCommandLine( "game.exe -epicapp=epicgame \"-epicusername=Player One\" -AUTH_PASSWORD=" + CORE::CString( Secret ) );
            TESTFW::CLogTextCapture capture;
            ASSERT_TRUE( epic.GetStoreInfo( info ) );
            ASSERT_TRUE( info.GetAvailable() && info.GetRunning() && "Player One" == info.GetUserName() );
            ASSERT_TRUE( info.GetDetail().HasSubstr( Secret, true ) < 0 && !capture.Contains( Secret ) );

            // no list of installs and started by the launcher: the launcher is there
            CEpicWorld bare( "InfoBare" );
            CEpicStoreIntegration bareEpic( &bare.view );
            bare.view.SetCommandLine( "game.exe -epicapp=epicgame" );
            ASSERT_TRUE( bareEpic.GetStoreInfo( info ) && !info.GetAvailable() && info.GetRunning() );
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

    GUCEF_TESTFW_TESTCASE( "Test: A purchase target of the Epic integration is a page of the Epic store and nothing else, also when the catalogue names another page" )
        try
        {
            CProductRig rig( "EpicBuy" );
            CEpicStoreIntegration epic;

            ASSERT_TRUE( CEpicStoreIntegration::IsEpicStorePage( "https://store.epicgames.com/en-US/p/mygame" ) );
            ASSERT_TRUE( CEpicStoreIntegration::IsEpicStorePage( "https://store.epicgames.com" ) );
            ASSERT_TRUE( CEpicStoreIntegration::IsEpicStorePage( "HTTPS://Store.EpicGames.com:443/p/mygame?x=1#y" ) );
            ASSERT_TRUE( CEpicStoreIntegration::IsEpicStorePage( "https://www.epicgames.com/store/en-US/p/mygame" ) );
            ASSERT_TRUE( CEpicStoreIntegration::IsEpicStorePage( "https://www.epicgames.com/store" ) );

            const char* refused[] = {
                "", "http://store.epicgames.com/p/mygame", "com.epicgames.launcher://store/p/mygame", "https://store.steampowered.com/app/480", "https://www.gog.com/game/mygame",
                "https://www.paypal.com/checkout", "https://shop.example/mygame", "https://www.epicgames.com/account", "https://www.epicgames.com/storefront/x", "https://www.epicgames.com/",
                "https://www.epicgames.com/id/login", "https://epicgames.com/store/p/mygame", "https://dev.epicgames.com/store", "https://launcher-website.epicgames.com/x",
                "https://sub.store.epicgames.com/p/mygame", "https://store.epicgames.com.evil.example/p/mygame", "https://evilstore.epicgames.com/p/mygame",
                "https://store.epicgames.com@evil.example/p/mygame", "https://store.epicgames.com:pass@evil.example/", "https://evil.example/store.epicgames.com/p/mygame",
                "https://store.epicgames.com:8443/p/mygame", "https://store.epicgames.com\\@evil.example/", "https://store.epicgames.com/p/my game", "https://store.epicgames.com/p/\x01",
                "store.epicgames.com/p/mygame", "//store.epicgames.com/p/mygame", "https://store.epicgames.com./p/mygame", "https://www.epicgames.com./store/x", "https://[::1]/"
            };
            for ( size_t i=0; i<sizeof( refused ) / sizeof( refused[ 0 ] ); ++i )
            {
                if ( CEpicStoreIntegration::IsEpicStorePage( refused[ i ] ) )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "EpicStorePlugin: the address \"" << refused[ i ] << "\" was taken for a page of the Epic store" );
                ASSERT_FALSE( CEpicStoreIntegration::IsEpicStorePage( refused[ i ] ) );
            }

            CStorePurchaseAction action;
            CORE::CString openUri;
            CORE::CString error;
            CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );
            ASSERT_TRUE( epic.GetPurchaseAction( product, action ) );
            ASSERT_TRUE( action.GetPurchasable() && "epic" == action.GetStoreId() && action.GetPriceText().IsNULLOrEmpty() );
            ASSERT_TRUE( epic.BeginPurchase( product, openUri, error ) && EpicPage == openUri && error.IsNULLOrEmpty() );
            CORE::CString::StringVector problems;
            action.Validate( "action", problems );
            ASSERT_TRUE( problems.empty() );

            // another page in the entry of Epic is not offered: not another store, not a payment link, not a page of the Epic site that is not the store
            const char* offered[] = { "https://store.steampowered.com/app/480", "https://www.paypal.com/checkout", "https://www.epicgames.com/account", "https://store.epicgames.com.evil.example/p/x", "", "com.epicgames.launcher://store" };
            for ( size_t i=0; i<sizeof( offered ) / sizeof( offered[ 0 ] ); ++i )
            {
                product = StoreProduct( rig, "epic", "epicgame", offered[ i ] );
                openUri = "stale";
                ASSERT_TRUE( epic.GetPurchaseAction( product, action ) && !action.GetPurchasable() && !action.GetDetail().IsNULLOrEmpty() );
                ASSERT_FALSE( epic.BeginPurchase( product, openUri, error ) );
                ASSERT_TRUE( openUri.IsNULLOrEmpty() && !error.IsNULLOrEmpty() );
            }

            // the publisher offers nothing, or the launcher does not sell it
            ASSERT_TRUE( epic.GetPurchaseAction( StoreProduct( rig, "epic", "epicgame", EpicPage, false ), action ) && !action.GetPurchasable() );
            ASSERT_FALSE( epic.BeginPurchase( StoreProduct( rig, "epic", "epicgame", EpicPage, false ), openUri, error ) || !openUri.IsNULLOrEmpty() );
            ASSERT_TRUE( epic.GetPurchaseAction( StoreProduct( rig, "steam", "480", EpicPage ), action ) && !action.GetPurchasable() );
            ASSERT_FALSE( epic.BeginPurchase( StoreProduct( rig, "steam", "480", "https://store.steampowered.com/app/480" ), openUri, error ) || !openUri.IsNULLOrEmpty() );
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

    GUCEF_TESTFW_TESTCASE( "Test: With the Epic integration of the plugin an install that the launcher owns is patched in the content root only: what the launcher owns is never written, on disk" )
        try
        {
            CProductRig rig( "EpicManaged" );
            CEpicWorld world( "Managed", &rig.installs );
            CORE::CString reason;
            PRODMAN::TProductDefinitionVector products;
            products.push_back( StoreProduct( rig, "epic", "epicgame", EpicPage ) );
            const CProductCatalogue catalogue = MakeCatalogue( products );

            // 1: the player installed it with the launcher of the publisher, the Epic launcher knows nothing of it
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1 ) ) );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );
            CORE::CString text;
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/store/game.bin", text ) && "the game binary of release 1" == text );
            CInstalledProduct record;
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && !record.GetStoreManaged() && "direct" == record.GetStoreId() );

            // 2: the Epic launcher takes the folder over: its store folder and its list of installs say so, and the plugin is loaded
            ASSERT_TRUE( world.AddStoreFolder( "mygame" ) );
            ASSERT_TRUE( world.AddLauncherInstalled( List( "epicgame" ), List( world.GameFolder( "mygame" ).C_String() ) ) );
            ASSERT_TRUE( rig.stores.RegisterProvider( "epic", CStoreIntegrationPtr( new CEpicStoreIntegration( &world.view ) ) ) );
            rig.Restart();
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            CStateIs ready( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.PumpUntil( ready ) );
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) );
            ASSERT_TRUE( record.GetStoreManaged() && "epic" == record.GetStoreId() && "epicgame" == record.GetStoreApplicationId() );
            ASSERT_TRUE( rig.content.GetRoot() + "/mygame" == record.GetContentRoot() );
            TStatus status = rig.StatusOf( "mygame" );
            ASSERT_TRUE( status.IsStoreManaged() && "epic" == status.GetStoreId() );
            CUpdateTarget* target = rig.coordinator->FindTarget( "mygame" );
            ASSERT_TRUE( GUCEF_NULL != target );
            ASSERT_TRUE( target->GetSettings().engine.excludeStoreOwnedComponents );
            ASSERT_TRUE( target->GetSettings().engine.excludedComponents.find( "base" ) != target->GetSettings().engine.excludedComponents.end() );

            // 3: a new release changes what the launcher owns and what the publisher's launcher owns
            GUCEF::map< CORE::CString, CORE::CString > storeBefore;
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeBefore ) );
            ASSERT_TRUE( storeBefore.size() >= 5 );
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 2, Release( 2 ) ) );
            rig.manager->SetCheckIntervalMs( 100 );
            CStateIs available( rig, "mygame", TStatus::PRODUCTSTATE_UPDATE_AVAILABLE );
            ASSERT_TRUE( rig.PumpUntil( available ) );
            ASSERT_TRUE( rig.manager->UpdateProduct( "mygame", reason ) );
            CInstalledSequenceIs seq2( rig, "mygame", 2 );
            ASSERT_TRUE( rig.PumpUntil( seq2 ) );

            // the folder of the Epic launcher is as it was, its own .egstore folder included
            GUCEF::map< CORE::CString, CORE::CString > storeAfter;
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeAfter ) );
            ASSERT_TRUE( storeBefore == storeAfter );
            ASSERT_TRUE( rig.installs.ReadFile( "mygame/store/game.bin", text ) && "the game binary of release 1" == text );
            ASSERT_TRUE( rig.installs.FileExists( "mygame/.egstore/0123456789ABCDEF.manifest" ) );

            // what the publisher's launcher owns is in the content root
            ASSERT_TRUE( rig.content.ReadFile( "mygame/art/pack.json", text ) && "the art pack of release 2" == text );
            ASSERT_TRUE( rig.content.ReadFile( "mygame/launcher/news.txt", text ) && "the news of release 2" == text );
            ASSERT_FALSE( rig.content.FileExists( "mygame/store/game.bin" ) || rig.content.FileExists( "mygame/run.sh" ) || rig.content.FileExists( "mygame/.egstore/0123456789ABCDEF.manifest" ) );
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && 2 == record.GetInstalledSequence() && record.GetStoreManaged() );

            // a repair does not touch the folder of the launcher either
            CStateIs readyAgain( rig, "mygame", TStatus::PRODUCTSTATE_READY );
            ASSERT_TRUE( rig.manager->Repair( "mygame", reason ) );
            rig.PumpFor( 300 );
            ASSERT_TRUE( rig.PumpUntil( readyAgain ) );
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeAfter ) && storeBefore == storeAfter );

            // the launcher started alone: the start goes through the launcher, nothing is started here
            CStoreLaunchPlan plan;
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsStoreUri() && "com.epicgames.launcher://apps/epicgame?action=launch&silent=true" == plan.GetUri() );
            rig.PumpFor( 200 );
            ASSERT_TRUE( TStatus::PRODUCTSTATE_READY == rig.StatusOf( "mygame" ).GetState() );
            ASSERT_TRUE( Snapshot( rig.installs.GetRoot() + "/mygame", storeAfter ) && storeBefore == storeAfter );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX ) || ( GUCEF_PLATFORM == GUCEF_PLATFORM_MACOS )
    GUCEF_TESTFW_TESTCASE( "Test: When the Epic launcher started the launcher the product starts as a child process that gets the exchange-code arguments unchanged, and no log line holds the code" )
        try
        {
            TESTFW::CLogTextCapture capture;
            CProductRig rig( "EpicChild" );
            CScratchDir out( "EpicChildOut" );
            ASSERT_TRUE( out.IsMounted() );
            CEpicWorld world( "Child", &rig.installs );
            CORE::CString reason;
            PRODMAN::TProductDefinitionVector products;
            products.push_back( StoreProduct( rig, "epic", "epicgame", EpicPage ) );
            const CProductCatalogue catalogue = MakeCatalogue( products );
            // the game writes the arguments it was started with where the test can read it
            const CORE::CString script = "#!/bin/sh\necho \"args:$@\" > \"" + out.DiskPath( "started.txt" ) + "\"\n";
            ASSERT_TRUE( rig.source.PublishComponents( "mygame", "stable", 1, Release( 1, script ) ) );
            ASSERT_TRUE( rig.Start( catalogue, reason ) );
            ASSERT_TRUE( rig.manager->Install( "mygame", "", "", reason ) );
            CInstalledSequenceIs seq1( rig, "mygame", 1 );
            ASSERT_TRUE( rig.PumpUntil( seq1 ) );

            // the launcher owns the install, and has started the launcher with the exchange code
            ASSERT_TRUE( world.AddStoreFolder( "mygame" ) );
            ASSERT_TRUE( rig.stores.RegisterProvider( "epic", CStoreIntegrationPtr( new CEpicStoreIntegration( &world.view ) ) ) );
            rig.Restart();
            CStoreInstallContext context;
            context.SetArguments( LauncherArguments() );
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
            ASSERT_TRUE( rig.manager->GetInstalledProduct( "mygame", record ) && record.GetStoreManaged() && "epic" == record.GetStoreId() );

            CStoreLaunchPlan plan;
            ASSERT_TRUE( rig.manager->Play( "mygame", plan, reason ) );
            ASSERT_TRUE( plan.IsChildProcess() && 9 == plan.GetArguments().size() );
            CORE::CString started;
            ASSERT_TRUE( WaitForFile( rig, out, "started.txt", started ) );
            // the product got every argument, in order, the exchange code and the name with a blank in it included
            ASSERT_TRUE( started.HasSubstr( CORE::CString( "args:-AUTH_LOGIN=unused -AUTH_PASSWORD=" ) + Secret + " -AUTH_TYPE=exchangecode -epicapp=epicgame -epicenv=Prod -EpicPortal -epicusername=Player One -epicuserid=0123456789abcdef0123456789abcdef -epiclocale=en-US", true ) >= 0 );
            rig.PumpFor( 100 );

            ASSERT_FALSE( capture.Contains( Secret ) );
            ASSERT_FALSE( capture.Contains( "AUTH_PASSWORD" ) );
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

    GUCEF_TESTFW_TESTCASE( "Test: The Epic plugin registers its integration in the registry of the module global when it loads and takes it away when it unloads" )
        try
        {
            CStoreIntegrationRegistry& registry = CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
            ASSERT_TRUE( registry.IsRegistered( "direct" ) && !registry.IsRegistered( "epic" ) );
            const UInt32 before = registry.GetProviderCount();

            ASSERT_TRUE( LoadPlugin( "prodmanpluginEPIC", "prodEpicTest" ) );
            ASSERT_TRUE( registry.IsRegistered( "epic" ) && before + 1 == registry.GetProviderCount() );
            CStoreIntegrationPtr provider;
            ASSERT_TRUE( registry.TryGetProvider( "epic", provider ) && !provider.IsNULL() && "epic" == provider->GetStoreId() );
            CProductRig rig( "EpicPluginLoad" );
            CStorePurchaseAction action;
            ASSERT_TRUE( provider->GetPurchaseAction( StoreProduct( rig, "epic", "epicgame", EpicPage ), action ) && action.GetPurchasable() );
            CORE::CString::StringVector names;
            registry.GetProviderNames( names );
            ASSERT_TRUE( "direct" == names[ 0 ] && "epic" == names[ names.size() - 1 ] );
            ASSERT_TRUE( "epic" == registry.GetOrDirect( "epic" )->GetStoreId() );
            // the launch URI is the default one
            CStoreInstallContext context;
            context.SetNativeInstallRoot( "/nowhere" );
            CStoreDetection managed;
            managed.SetManaged( true );
            CStoreLaunchPlan plan;
            ASSERT_TRUE( provider->GetLaunchPlan( StoreProduct( rig, "epic", "epicgame", EpicPage ), context, managed, plan ) );
            ASSERT_TRUE( "com.epicgames.launcher://apps/epicgame?action=launch&silent=true" == plan.GetUri() );

            ASSERT_TRUE( UnloadPluginGroup( "prodEpicTest" ) );
            ASSERT_FALSE( registry.IsRegistered( "epic" ) );
            ASSERT_TRUE( before == registry.GetProviderCount() && registry.IsRegistered( "direct" ) );
            ASSERT_TRUE( "direct" == registry.GetOrDirect( "epic" )->GetStoreId() );
            ASSERT_TRUE( "epic" == provider->GetStoreId() );

            // loaded twice: one registration serves
            ASSERT_TRUE( LoadPlugin( "prodmanpluginEPIC", "prodEpicTestA" ) );
            ASSERT_TRUE( LoadPlugin( "prodmanpluginEPIC", "prodEpicTestB" ) );
            ASSERT_TRUE( registry.IsRegistered( "epic" ) && before + 1 == registry.GetProviderCount() );
            ASSERT_TRUE( UnloadPluginGroup( "prodEpicTestA" ) );
            UnloadPluginGroup( "prodEpicTestB" );
            ASSERT_FALSE( registry.IsRegistered( "epic" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The launch URI of the Epic plugin is a parameter of the plugin in the bootstrap ini, and a parameter that is not usable leaves the default" )
        try
        {
            CStoreIntegrationRegistry& registry = CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
            CProductRig rig( "EpicPluginParam" );
            ASSERT_FALSE( registry.IsRegistered( "epic" ) );
            CStoreInstallContext context;
            context.SetNativeInstallRoot( "/nowhere" );
            CStoreDetection managed;
            managed.SetManaged( true );
            CStoreLaunchPlan plan;
            const CProductDefinition product = StoreProduct( rig, "epic", "epicgame", EpicPage );

            CORE::CValueList params;
            params.Set( "LaunchUriTemplate", "my-launcher://run/{app}" );
            ASSERT_TRUE( LoadPlugin( "prodmanpluginEPIC", "prodEpicParam", params ) );
            CStoreIntegrationPtr provider;
            ASSERT_TRUE( registry.TryGetProvider( "epic", provider ) );
            ASSERT_TRUE( provider->GetLaunchPlan( product, context, managed, plan ) && "my-launcher://run/epicgame" == plan.GetUri() );
            ASSERT_TRUE( UnloadPluginGroup( "prodEpicParam" ) );
            ASSERT_FALSE( registry.IsRegistered( "epic" ) );

            CORE::CValueList bad;
            bad.Set( "LaunchUriTemplate", "my-launcher://run/" );
            ASSERT_TRUE( LoadPlugin( "prodmanpluginEPIC", "prodEpicParamBad", bad ) );
            ASSERT_TRUE( registry.TryGetProvider( "epic", provider ) );
            ASSERT_TRUE( provider->GetLaunchPlan( product, context, managed, plan ) && "com.epicgames.launcher://apps/epicgame?action=launch&silent=true" == plan.GetUri() );
            ASSERT_TRUE( UnloadPluginGroup( "prodEpicParamBad" ) );
            provider = CStoreIntegrationPtr();
            ASSERT_FALSE( registry.IsRegistered( "epic" ) );
        }
        catch ( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The Epic plugin does not take a name that is registered already, and the registration functions work on a registry of their own" )
        try
        {
            CStoreIntegrationRegistry& registry = CProdManGlobal::Instance()->GetStoreIntegrationRegistry();
            ASSERT_FALSE( registry.IsRegistered( "epic" ) );
            CFakeStoreIntegration* foreign = new CFakeStoreIntegration( "epic", ".foreign" );
            ASSERT_TRUE( registry.RegisterProvider( "epic", CStoreIntegrationPtr( foreign ) ) );
            ASSERT_FALSE( LoadPlugin( "prodmanpluginEPIC", "prodEpicForeign" ) );
            CStoreIntegrationPtr provider;
            ASSERT_TRUE( registry.TryGetProvider( "epic", provider ) && provider.GetPointerAlways() == foreign );
            UnloadPluginGroup( "prodEpicForeign" );
            ASSERT_TRUE( registry.TryGetProvider( "epic", provider ) && provider.GetPointerAlways() == foreign );
            provider = CStoreIntegrationPtr();
            ASSERT_TRUE( registry.UnregisterProvider( "epic" ) );

            CStoreIntegrationRegistry own;
            ASSERT_TRUE( RegisterEpicStoreIntegration( own ) );
            ASSERT_FALSE( RegisterEpicStoreIntegration( own ) );
            ASSERT_TRUE( own.IsRegistered( "epic" ) && 1 == own.GetProviderCount() );
            ASSERT_TRUE( UnregisterEpicStoreIntegration( own ) );
            ASSERT_FALSE( UnregisterEpicStoreIntegration( own ) );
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
PerformEpicStorePluginTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING Epic Store Plugin TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "EpicStorePlugin" );

    if ( !PrepareProductCodecs() )
        return;
    TestIdentityAndTemplate();
    TestDetection();
    TestLaunchPlansAndSecret();
    TestStoreInfo();
    TestPurchaseFilter();
    TestStoreManagedInstall();
    TestPluginRegistration();
}

/*-------------------------------------------------------------------------*/
