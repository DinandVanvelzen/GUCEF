/*
 *  gucefAUTH_PluginsTestApp: Application for testing the gucefAUTH plugins and the glue libraries of the stores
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

#include <string.h>

#ifndef GUCEF_PLATFORM_H
#include "gucef_platform.h"
#define GUCEF_PLATFORM_H
#endif /* GUCEF_PLATFORM_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_SECUREMEMORY_H
#include "gucefCORE_SecureMemory.h"
#define GUCEF_CORE_SECUREMEMORY_H
#endif /* GUCEF_CORE_SECUREMEMORY_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_H
#include "pluginglueEPIC.h"
#define GUCEF_PLUGINGLUE_EPIC_H
#endif /* GUCEF_PLUGINGLUE_EPIC_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#include "pluginglueEPIC_TextUtils.h"
#define GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H
#endif /* GUCEF_PLUGINGLUE_EPIC_TEXTUTILS_H ? */

#ifndef GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#include "pluginglueEPIC_EpicJson.h"
#define GUCEF_PLUGINGLUE_EPIC_EPICJSON_H
#endif /* GUCEF_PLUGINGLUE_EPIC_EPICJSON_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "TestPluginsCommon.h"
#include "TestFakeEpicHost.h"
#include "TestEpicGlue.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::PLUGINGLUE::EPIC;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static const CORE::CString LauncherInstalledPath = "C:/ProgramData/Epic/UnrealEngineLauncher/LauncherInstalled.dat";
static const CORE::CString ManifestsFolder = "C:/ProgramData/Epic/EpicGamesLauncher/Data/Manifests";

/** A secret that is easy to find in a log or in memory */
static const char* const SecretCode = "5ecretC0de0123456789abcdef0123456789";

static CORE::CString
Repeated( char c, UInt32 count )
{
    char* buffer = GUCEF_NEW char[ count + 1 ];
    memset( buffer, c, count );
    buffer[ count ] = '\0';
    CORE::CString text( buffer, count );
    delete [] buffer;
    return text;
}

/** One entry of the InstallationList of LauncherInstalled.dat */
static CORE::CString
MakeInstalledEntry( const CORE::CString& location, const CORE::CString& appName, const CORE::CString& ns, const CORE::CString& item, const CORE::CString& version )
{
    return "{\"InstallLocation\":\"" + location + "\",\"NamespaceId\":\"" + ns + "\",\"ItemId\":\"" + item + "\",\"ArtifactId\":\"" + appName +
           "\",\"AppVersion\":\"" + version + "\",\"AppName\":\"" + appName + "\"}";
}

static CORE::CString
MakeLauncherInstalled( const CORE::CString::StringVector& entries )
{
    CORE::CString text = "{\"InstallationList\":[";
    for ( size_t i=0; i<entries.size(); ++i )
        text += ( i > 0 ? "," : "" ) + entries[ i ];
    return text + "]}";
}

/** The text of an .item manifest of the launcher */
static CORE::CString
MakeItemManifest( const CORE::CString& location, const CORE::CString& appName, const CORE::CString& displayName, bool incomplete, const CORE::CString& mainGame )
{
    return "{\"FormatVersion\":0,\"bIsIncompleteInstall\":" + CORE::CString( incomplete ? "true" : "false" ) + ",\"LaunchExecutable\":\"Game.exe\",\"DisplayName\":\"" + displayName +
           "\",\"InstallLocation\":\"" + location + "\",\"AppName\":\"" + appName + "\",\"MainGameAppName\":\"" + mainGame +
           "\",\"CatalogNamespace\":\"ns-" + appName + "\",\"CatalogItemId\":\"item-" + appName + "\",\"AppVersionString\":\"1.2.3\",\"bNeedsValidation\":false}";
}

/** A Windows machine where the launcher has installed 'Fortnite' in two folders' worth of data: the list, the manifest and the store folder */
static void
MakeInstalledGame( CFakeEpicHostView& view, const CORE::CString& location, const CORE::CString& appName )
{
    CORE::CString::StringVector entries;
    entries.push_back( MakeInstalledEntry( location, appName, "ns-" + appName, "item-" + appName, "1.2.3" ) );
    view.AddFile( LauncherInstalledPath, MakeLauncherInstalled( entries ) );
    view.AddFile( ManifestsFolder + "/ABCDEF.item", MakeItemManifest( location, appName, "The Game", false, "" ) );
    view.AddDir( location );
}

/** The command line the launcher gives a game */
static CORE::CString
MakeLauncherCommandLine( const CORE::CString& appName )
{
    return "\"C:\\Program Files\\Epic Games\\Game\\Game.exe\" -AUTH_LOGIN=unused -AUTH_PASSWORD=" + CORE::CString( SecretCode ) + " -AUTH_TYPE=exchangecode -epicapp=" + appName +
           " -epicenv=Prod -EpicPortal -epicusername=\"Test User\" -epicuserid=0123456789abcdef0123456789abcdef -epiclocale=en-US";
}

/** Whether every byte is zero */
static bool
IsAllZero( const UInt8* bytes, UInt32 size )
{
    for ( UInt32 i=0; i<size; ++i )
        if ( 0 != bytes[ i ] )
            return false;
    return true;
}

/** What the secret buffers of the library hand back to their allocator: set while a test checks the wiping */
static bool WipedStoragesWereAllZero = true;
static UInt32 WipedStorageCount = 0;

static void
AuditReleasedStorage( const void* storage, UInt32 storageSize )
{
    ++WipedStorageCount;
    if ( !IsAllZero( (const UInt8*) storage, storageSize ) )
        WipedStoragesWereAllZero = false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformEpicGlueTests( void )
{GUCEF_TRACE;

    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "COMMENCING EpicGlue TESTS" );

    GUCEF_TESTFW_SUITE_SCOPE( "EpicGlue" );

    GUCEF_TESTFW_TESTCASE( "Test: LauncherInstalled.dat: several apps, escaped Windows paths, entries without an AppName skipped, texts cleaned, lookups" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );

            CORE::CString::StringVector entries;
            entries.push_back( MakeInstalledEntry( "C:\\\\Program Files\\\\Epic Games\\\\Fortnite", "Fortnite", "fn", "4fe75bbc5a674f4f9b356b5c90567da5", "++Fortnite+Release-1.0" ) );
            entries.push_back( MakeInstalledEntry( "D:/Games/Epic/Rocket League", "Sugar", "9773aa1aa54f4f7b80e44bef04986cea", "item-2", "2.0" ) );
            entries.push_back( "{\"InstallLocation\":\"D:/Nothing\",\"NamespaceId\":\"x\"}" );
            entries.push_back( "{\"InstallLocation\":\"E:/Epic/Ctl\",\"AppName\":\"Na\\tme\\n\",\"NamespaceId\":\"n\"}" );
            CEpicLauncherInstalled installed;
            ASSERT_TRUE( installed.Parse( MakeLauncherInstalled( entries ) ) );
            ASSERT_TRUE( 3 == installed.GetApps().size() );

            CEpicInstalledApp app;
            ASSERT_TRUE( installed.FindByAppName( "Fortnite", app ) );
            ASSERT_TRUE( "C:\\Program Files\\Epic Games\\Fortnite" == app.installLocation && "fn" == app.namespaceId && "4fe75bbc5a674f4f9b356b5c90567da5" == app.itemId );
            ASSERT_TRUE( "++Fortnite+Release-1.0" == app.version && "Fortnite" == app.artifactId && EPICAPPSOURCE_LAUNCHER_INSTALLED == app.source );
            ASSERT_TRUE( installed.FindByAppName( "SUGAR", app ) && "D:/Games/Epic/Rocket League" == app.installLocation );     // not case sensitive
            ASSERT_TRUE( installed.FindByAppName( "Name", app ) && "Name" == app.appName );                                      // control characters are gone
            ASSERT_FALSE( installed.FindByAppName( "Unknown", app ) );
            ASSERT_FALSE( installed.FindByAppName( "", app ) );

            // the folder or a folder below it, with the separators and the case of a Windows machine
            ASSERT_TRUE( installed.FindByInstallLocation( "c:/program files/epic games/fortnite", true, app ) && "Fortnite" == app.appName );
            ASSERT_TRUE( installed.FindByInstallLocation( "C:/Program Files/Epic Games/Fortnite/FortniteGame/Binaries/Win64/", false, app ) && "Fortnite" == app.appName );
            ASSERT_FALSE( installed.FindByInstallLocation( "c:/program files/epic games/fortnite/x", false, app ) );        // case counts when the platform says so
            ASSERT_TRUE( installed.FindByInstallLocation( "C:\\Program Files\\Epic Games\\Fortnite\\FortniteGame\\Binaries", false, app ) && "Fortnite" == app.appName );
            ASSERT_TRUE( installed.FindByInstallLocation( "D:/Games/Epic/Rocket League/Binaries", false, app ) && "Sugar" == app.appName );
            ASSERT_FALSE( installed.FindByInstallLocation( "D:/Games/Epic/Rocket League 2", false, app ) );
            ASSERT_FALSE( installed.FindByInstallLocation( "D:/Games/Epic", false, app ) );
            ASSERT_FALSE( installed.FindByInstallLocation( "", false, app ) );

            installed.Clear();
            ASSERT_TRUE( installed.GetApps().empty() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: LauncherInstalled.dat that is empty, bad json, cut short, the wrong shape, too deep or too large gives no apps and no error" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );
            CEpicLauncherInstalled installed;
            ASSERT_FALSE( installed.Parse( "" ) );
            ASSERT_FALSE( installed.Parse( "   " ) );
            ASSERT_FALSE( installed.Parse( "this is not json" ) );
            ASSERT_FALSE( installed.Parse( "{" ) );
            ASSERT_FALSE( installed.Parse( "{\"InstallationList\":[{\"AppName\":\"a\"" ) );
            ASSERT_FALSE( installed.Parse( "{\"InstallationList\":[{\"AppName\":\"a\"},]}" ) );
            ASSERT_FALSE( installed.Parse( "[]" ) );
            ASSERT_FALSE( installed.Parse( "{}" ) );
            ASSERT_FALSE( installed.Parse( "{\"InstallationList\":\"not a list\"}" ) );
            ASSERT_FALSE( installed.Parse( "{\"Other\":[{\"AppName\":\"a\"}]}" ) );
            ASSERT_TRUE( installed.GetApps().empty() );

            ASSERT_TRUE( installed.Parse( "{\"InstallationList\":[]}" ) && installed.GetApps().empty() );
            ASSERT_TRUE( installed.Parse( "{\"InstallationList\":[1,2,\"x\",null,{\"AppName\":\"a\"},[],{}]}" ) && 1 == installed.GetApps().size() );
            ASSERT_TRUE( installed.Parse( CORE::CString( "\xEF\xBB\xBF" ) + "{\"InstallationList\":[{\"AppName\":\"bom\"}]}\r\n" ) && 1 == installed.GetApps().size() );

            // nesting that goes past the limit never reaches the codec
            ASSERT_FALSE( installed.Parse( "{\"InstallationList\":" + Repeated( '[', 200 ) + Repeated( ']', 200 ) + "}" ) );
            // a file of more than the limit is not read
            ASSERT_FALSE( installed.Parse( "{\"InstallationList\":[],\"Pad\":\"" + Repeated( 'x', CEpicLauncherInstalled::MaxFileBytes ) + "\"}" ) );
            ASSERT_TRUE( installed.GetApps().empty() );

            // more apps than the limit are not all taken
            CORE::CString::StringVector many;
            for ( UInt32 i=0; i<CEpicLauncherInstalled::MaxApps + 10; ++i )
                many.push_back( "{\"AppName\":\"a" + CORE::UInt32ToString( i ) + "\"}" );
            ASSERT_TRUE( installed.Parse( MakeLauncherInstalled( many ) ) && CEpicLauncherInstalled::MaxApps == installed.GetApps().size() );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Launcher data locations per platform, and loading LauncherInstalled.dat through the view" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );
            CORE::CString path;
            {
                CFakeEpicHostView windows;
                CEpicLauncherLocations locations( &windows );
                ASSERT_TRUE( locations.GetLauncherInstalledPath( path ) && LauncherInstalledPath == path );
                ASSERT_TRUE( locations.GetManifestsFolder( path ) && ManifestsFolder == path );
                ASSERT_TRUE( locations.GetEpicDataRoot( path ) && "C:/ProgramData/Epic" == path );
                windows.env[ "ProgramData" ] = "D:\\ProgData\\";
                ASSERT_TRUE( locations.GetLauncherInstalledPath( path ) && "D:\\ProgData/Epic/UnrealEngineLauncher/LauncherInstalled.dat" == path );
                windows.env.clear();
                ASSERT_FALSE( locations.GetLauncherInstalledPath( path ) );
                ASSERT_TRUE( path.IsNULLOrEmpty() );
                ASSERT_FALSE( locations.GetManifestsFolder( path ) );
            }
            {
                CFakeEpicHostView mac( EPICHOST_MACOS, "/Users/test" );
                CEpicLauncherLocations locations( &mac );
                ASSERT_TRUE( locations.GetLauncherInstalledPath( path ) && "/Users/test/Library/Application Support/Epic/UnrealEngineLauncher/LauncherInstalled.dat" == path );
                ASSERT_TRUE( locations.GetManifestsFolder( path ) && "/Users/test/Library/Application Support/Epic/EpicGamesLauncher/Data/Manifests" == path );
                mac.home.Clear();
                ASSERT_FALSE( locations.GetLauncherInstalledPath( path ) );
            }
            {
                // the launcher has no Linux build: nothing is looked for, whatever the environment says
                CFakeEpicHostView linuxView( EPICHOST_LINUX, "/home/test" );
                linuxView.env[ "ProgramData" ] = "/somewhere";
                CEpicLauncherLocations locations( &linuxView );
                ASSERT_FALSE( locations.GetLauncherInstalledPath( path ) );
                ASSERT_FALSE( locations.GetManifestsFolder( path ) );
                ASSERT_FALSE( locations.GetEpicDataRoot( path ) );
                CFakeEpicHostView other( EPICHOST_OTHER, "/" );
                ASSERT_FALSE( CEpicLauncherLocations( &other ).GetLauncherInstalledPath( path ) );
            }
            {
                CFakeEpicHostView view;
                CEpicLauncherInstalled installed;
                ASSERT_FALSE( installed.Load( view ) );
                CORE::CString::StringVector entries;
                entries.push_back( MakeInstalledEntry( "C:/Games/A", "AppA", "n", "i", "1" ) );
                view.AddFile( LauncherInstalledPath, MakeLauncherInstalled( entries ) );
                ASSERT_TRUE( installed.Load( view ) && 1 == installed.GetApps().size() );
                view.AddFile( LauncherInstalledPath, "damaged" );
                ASSERT_FALSE( installed.Load( view ) );
                ASSERT_TRUE( installed.GetApps().empty() );
                CFakeEpicHostView linuxView( EPICHOST_LINUX, "/home/test" );
                linuxView.AddFile( LauncherInstalledPath, MakeLauncherInstalled( entries ) );
                ASSERT_FALSE( installed.Load( linuxView ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: .item manifests: the apps of all of them, the incomplete flag, add ons, files that are no manifests, lookups" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );
            CFakeEpicHostView view;
            view.AddFile( ManifestsFolder + "/AAA.item", MakeItemManifest( "C:/Games/Alpha", "Alpha", "Alpha The Game", false, "" ) );
            view.AddFile( ManifestsFolder + "/BBB.ITEM", MakeItemManifest( "C:/Games/Beta", "Beta", "Beta\\tWith\\nControls", true, "" ) );
            // an add on of Alpha installed in the same folder, listed before the game in the directory
            view.AddFile( ManifestsFolder + "/0DLC.item", MakeItemManifest( "C:/Games/Alpha", "AlphaDlc", "Alpha Expansion", false, "Alpha" ) );
            view.AddFile( ManifestsFolder + "/CCC.item", "this is damaged" );
            view.AddFile( ManifestsFolder + "/DDD.item", "{\"FormatVersion\":0,\"DisplayName\":\"no app name\"}" );
            view.AddFile( ManifestsFolder + "/EEE.txt", MakeItemManifest( "C:/Games/Eee", "Eee", "Not an item", false, "" ) );
            view.AddFile( ManifestsFolder + "/.item", MakeItemManifest( "C:/Games/Nameless", "Nameless", "x", false, "" ) );

            CEpicManifestScanner scanner( &view );
            TEpicInstalledAppVector apps;
            ASSERT_TRUE( scanner.GetApps( apps ) );
            ASSERT_TRUE( 3 == apps.size() );

            CEpicInstalledApp app;
            ASSERT_TRUE( scanner.FindByAppName( "alpha", app ) );
            ASSERT_TRUE( "Alpha" == app.appName && "Alpha The Game" == app.displayName && "C:/Games/Alpha" == app.installLocation && !app.incompleteInstall );
            ASSERT_TRUE( "ns-Alpha" == app.namespaceId && "item-Alpha" == app.itemId && "1.2.3" == app.version && "Game.exe" == app.launchExecutable && EPICAPPSOURCE_ITEM_MANIFEST == app.source );
            ASSERT_TRUE( scanner.FindByAppName( "Beta", app ) && app.incompleteInstall && "BetaWithControls" == app.displayName );
            // the folder of the game is the game, not the add on that is in it
            ASSERT_TRUE( scanner.FindByInstallLocation( "C:/Games/Alpha", app ) && "Alpha" == app.appName );
            ASSERT_TRUE( scanner.FindByInstallLocation( "c:\\games\\alpha\\Binaries", app ) && "Alpha" == app.appName );
            ASSERT_TRUE( scanner.FindByAppName( "AlphaDlc", app ) && "Alpha" == app.mainGameAppName );
            ASSERT_FALSE( scanner.FindByAppName( "Eee", app ) );
            ASSERT_FALSE( scanner.FindByAppName( "", app ) );
            ASSERT_FALSE( scanner.FindByInstallLocation( "C:/Games", app ) );

            CFakeEpicHostView empty;
            ASSERT_FALSE( CEpicManifestScanner( &empty ).GetApps( apps ) );
            ASSERT_TRUE( apps.empty() );
            CFakeEpicHostView linuxView( EPICHOST_LINUX, "/home/test" );
            linuxView.AddFile( ManifestsFolder + "/AAA.item", MakeItemManifest( "C:/Games/Alpha", "Alpha", "x", false, "" ) );
            ASSERT_FALSE( CEpicManifestScanner( &linuxView ).GetApps( apps ) );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The .egstore folder of an install: its manifest files, the identity of its .mancpn, staged files, and installs without it" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );
            CEpicStoreFolder store;
            {
                CFakeEpicHostView view;
                view.AddFile( "D:/Games/G/.egstore/ABCDEF0123.manifest", "binary manifest" );
                view.AddFile( "D:/Games/G/.egstore/ABCDEF0123.mancpn", "{\"FormatVersion\":0,\"AppName\":\"Sugar\",\"CatalogItemId\":\"item-9\",\"CatalogNamespace\":\"ns-9\"}" );
                view.AddFile( "D:/Games/G/.egstore/other.manifest", "binary manifest" );
                view.AddFile( "D:/Games/G/Game.exe", "x" );
                ASSERT_TRUE( store.Examine( view, "D:/Games/G" ) );
                ASSERT_TRUE( store.present && 2 == store.manifestFiles.size() && !store.hasStagedFiles );
                ASSERT_TRUE( store.hasIdentity && "Sugar" == store.identity.appName && "ns-9" == store.identity.namespaceId && "item-9" == store.identity.itemId );
                ASSERT_TRUE( EPICAPPSOURCE_STORE_FOLDER == store.identity.source );

                // the root with a trailing separator is the same root
                ASSERT_TRUE( store.Examine( view, "D:/Games/G/" ) && store.present );

                // staged files of an install or update that is not finished
                view.AddDir( "D:/Games/G/.egstore/Pending" );
                ASSERT_TRUE( store.Examine( view, "D:/Games/G" ) && !store.hasStagedFiles );
                view.AddFile( "D:/Games/G/.egstore/Pending/chunk1", "x" );
                ASSERT_TRUE( store.Examine( view, "D:/Games/G" ) && store.hasStagedFiles );

                // not an install of the launcher
                ASSERT_FALSE( store.Examine( view, "D:/Games/Other" ) );
                ASSERT_TRUE( !store.present && store.manifestFiles.empty() && !store.hasIdentity && !store.hasStagedFiles );
                ASSERT_FALSE( store.Examine( view, "" ) );
                // the folder is looked for in the root only
                ASSERT_FALSE( store.Examine( view, "D:/Games" ) );
                ASSERT_FALSE( store.Examine( view, "D:/Games/G/.egstore" ) );
            }
            {
                // a store folder without a usable identity is still a store folder
                CFakeEpicHostView view;
                view.AddFile( "D:/G/.egstore/a.mancpn", "not json" );
                view.AddFile( "D:/G/.egstore/b.mancpn", "{\"FormatVersion\":0}" );
                ASSERT_TRUE( store.Examine( view, "D:/G" ) && store.present && !store.hasIdentity );
                view.AddFile( "D:/G/.egstore/c.mancpn", "{\"AppName\":\"Third\"}" );
                ASSERT_TRUE( store.Examine( view, "D:/G" ) && store.hasIdentity && "Third" == store.identity.appName );
                // an empty folder, and a file named .egstore
                CFakeEpicHostView empty;
                empty.AddDir( "D:/E/.egstore" );
                ASSERT_TRUE( store.Examine( empty, "D:/E" ) && store.present && !store.hasIdentity );
                empty.AddFile( "D:/F/.egstore", "i am a file" );
                ASSERT_FALSE( store.Examine( empty, "D:/F" ) );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Launch arguments of the launcher: all of them, quoting, case, the first occurrence, flags, and command lines that have none" )
        try
        {
            CEpicLaunchArguments args;
            ASSERT_TRUE( args.Parse( MakeLauncherCommandLine( "Fortnite" ) ) );
            ASSERT_TRUE( args.IsLaunchedByEpic() && "Fortnite" == args.appName && "Prod" == args.environment && "Test User" == args.userName );
            ASSERT_TRUE( "0123456789abcdef0123456789abcdef" == args.userId && "en-US" == args.locale && "exchangecode" == args.authType && "unused" == args.authLogin );
            ASSERT_TRUE( args.epicPortal && args.HasAuthPassword() && args.HasExchangeCode() && !args.IsAuthPasswordRejected() );
            ASSERT_TRUE( args.GetAuthPassword().Equals( SecretCode, (UInt32) strlen( SecretCode ) ) );

            // the way the value is quoted does not matter, nor the case of the name, nor the kind of blank between the arguments
            ASSERT_TRUE( args.Parse( "-epicusername=\"Jane Doe\" -epicapp=A" ) && "Jane Doe" == args.userName );
            ASSERT_TRUE( args.Parse( "\"-epicusername=Jane Doe\" -epicapp=A" ) && "Jane Doe" == args.userName );
            ASSERT_TRUE( args.Parse( "-epicusername=Jane\" \"Doe -epicapp=A" ) && "Jane Doe" == args.userName );
            ASSERT_TRUE( args.Parse( "-EPICAPP=Upper\t-EpicEnv=Ger\r\n-EPICUSERNAME=X" ) && "Upper" == args.appName && "Ger" == args.environment && "X" == args.userName );
            ASSERT_TRUE( args.Parse( "-epicusername=\"Quo\\\"ted\" -epicapp=A" ) && "Quo\"ted" == args.userName );
            ASSERT_TRUE( args.Parse( "-epicusername=\"Say \"\"hi\"\"\" -epicapp=A" ) && "Say \"hi\"" == args.userName );
            ASSERT_TRUE( args.Parse( "-epicusername=\"C:\\dir\\\\\" -epicapp=A" ) && "C:\\dir\\" == args.userName );         // an even number of backslashes before a quote: they are halved and the quote closes
            ASSERT_TRUE( args.Parse( "-epicusername=a\\\\b -epicapp=A" ) && "a\\\\b" == args.userName );                    // backslashes that are not before a quote stay
            ASSERT_TRUE( args.Parse( "   -epicapp=A    -epicenv=B   " ) && "A" == args.appName && "B" == args.environment );

            // the first one counts
            ASSERT_TRUE( args.Parse( "-epicapp=First -epicapp=Second" ) && "First" == args.appName );
            ASSERT_TRUE( args.Parse( "-EpicPortal -epicapp=A" ) && args.epicPortal );
            ASSERT_TRUE( args.Parse( "-epicapp=A -EpicPortal=1" ) && args.epicPortal );
            ASSERT_TRUE( args.Parse( "-epicapp=A" ) && !args.epicPortal );

            // names without a value, an empty value
            ASSERT_TRUE( args.Parse( "-epicapp" ) && !args.IsLaunchedByEpic() );
            ASSERT_TRUE( args.Parse( "-epicapp=" ) && !args.IsLaunchedByEpic() );
            ASSERT_TRUE( args.Parse( "-epicapp=\"\"" ) && !args.IsLaunchedByEpic() );

            // what is no argument of the launcher gives nothing
            ASSERT_FALSE( args.Parse( "" ) );
            ASSERT_FALSE( args.Parse( "   " ) );
            ASSERT_FALSE( args.Parse( "\"C:\\Games\\Game.exe\" -windowed -log -epicappx=1 -epicapp2=2 epicapp=3 --epicapp=4 /epicapp=5 -foo=-epicapp=6" ) );
            ASSERT_TRUE( !args.IsLaunchedByEpic() && args.appName.IsNULLOrEmpty() && !args.HasAuthPassword() );
            ASSERT_FALSE( args.Parse( "-" ) );
            ASSERT_FALSE( args.Parse( "-=" ) );
            ASSERT_FALSE( args.Parse( "\"unterminated -epicapp=A" ) );          // everything after the open quote is one argument
            ASSERT_FALSE( args.IsLaunchedByEpic() );

            // control characters of the values are removed, long values are cut, arguments that do not fit are not taken
            ASSERT_TRUE( args.Parse( "-epicusername=\"A\x01\x07" "B\x7F" "C\" -epicapp=A" ) && "ABC" == args.userName );
            ASSERT_TRUE( args.Parse( "-epicusername=" + Repeated( 'u', 1500 ) + " -epicapp=A" ) && CEpicLaunchArguments::MaxValueBytes == (UInt32) strlen( args.userName.C_String() ) );
            ASSERT_TRUE( args.Parse( "-epicusername=" + Repeated( 'u', 3000 ) + " -epicapp=A" ) && args.userName.IsNULLOrEmpty() && "A" == args.appName );
            ASSERT_FALSE( args.Parse( Repeated( ' ', CEpicLaunchArguments::MaxCommandLineBytes ) + " -epicapp=A" ) );

            // multi byte characters survive
            ASSERT_TRUE( args.Parse( "-epicusername=\"J\xC3\xBC" "rgen\" -epicapp=A" ) && "J\xC3\xBC" "rgen" == args.userName );

            // copies and assignment
            CEpicLaunchArguments source;
            ASSERT_TRUE( source.Parse( MakeLauncherCommandLine( "Copied" ) ) );
            CEpicLaunchArguments copy( source );
            ASSERT_TRUE( "Copied" == copy.appName && copy.HasExchangeCode() && copy.GetAuthPassword().Equals( SecretCode, (UInt32) strlen( SecretCode ) ) );
            CEpicLaunchArguments assigned;
            assigned = source;
            ASSERT_TRUE( "Copied" == assigned.appName && assigned.HasExchangeCode() && assigned.GetAuthPassword().Equals( SecretCode, (UInt32) strlen( SecretCode ) ) );
            source.Clear();
            ASSERT_TRUE( !source.IsLaunchedByEpic() && !source.HasAuthPassword() && copy.HasAuthPassword() && assigned.HasAuthPassword() );
            // a copy can take a new command line with a secret as long as the first one allowed
            ASSERT_TRUE( copy.Parse( "-epicapp=Again -AUTH_PASSWORD=" + Repeated( 'z', CEpicLaunchArguments::MaxSecretBytes ) ) && copy.HasAuthPassword() );
            ASSERT_TRUE( copy.GetAuthPassword().GetSize() == CEpicLaunchArguments::MaxSecretBytes );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The exchange code is held in wiped memory, is no string of the library, is replaced in redacted command lines and is in no log" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );
            const CORE::CString secret = SecretCode;

            // the capture sees what is logged: prove it first
            CLogCapture capture;
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "EpicGlue test marker line" );
            ASSERT_TRUE( capture.Contains( "EpicGlue test marker line" ) );

            // every path of the library that sees the command line, with the log level at its most talkative
            CORE::CCoreGlobal::Instance()->GetLogManager().SetMinLogLevel( CORE::LOGLEVEL_EVERYTHING );
            {
                CFakeEpicHostView view;
                MakeInstalledGame( view, "C:/Games/Fortnite", "Fortnite" );
                view.AddFile( "C:/Games/Fortnite/.egstore/x.mancpn", "{\"AppName\":\"Fortnite\"}" );
                view.commandLine = MakeLauncherCommandLine( "Fortnite" );

                CEpicLaunchArguments args;
                ASSERT_TRUE( args.Parse( view.commandLine ) );
                CEpicLaunchArguments copy( args );
                CEpicLaunchArguments assigned;
                assigned = copy;
                const CORE::CString redacted = CEpicLaunchArguments::RedactSecrets( view.commandLine );
                CEpicLaunchArguments bad;
                bad.Parse( "-epicapp=A -AUTH_PASSWORD=" + Repeated( 's', 700 ) );
                CEpicAppStatus status;
                CEpicAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( "C:/Games/Fortnite", "", status ) );
                ASSERT_TRUE( status.installed && status.running && status.launchedByLauncher && "Fortnite" == status.appId );

                // a command line that is damaged in every way the secret can still be in
                CEpicLaunchArguments::RedactSecrets( "\"-AUTH_PASSWORD=" + secret );
                CEpicLaunchArguments odd;
                odd.Parse( "\"-AUTH_PASSWORD=" + secret + " -epicapp=A" );

                ASSERT_FALSE( capture.Contains( secret ) );
                ASSERT_FALSE( capture.Contains( "5ecretC0de" ) );
                ASSERT_TRUE( redacted.HasSubstr( secret ) < 0 && redacted.HasSubstr( "5ecretC0de" ) < 0 );
            }
            ASSERT_FALSE( capture.Contains( secret ) );

            // the redacted text keeps everything else, and is the same text when there is nothing to redact
            const CORE::CString line = MakeLauncherCommandLine( "Fortnite" );
            const CORE::CString redacted = CEpicLaunchArguments::RedactSecrets( line );
            ASSERT_TRUE( redacted.HasSubstr( "-AUTH_PASSWORD=***" ) >= 0 && redacted.HasSubstr( "-AUTH_TYPE=exchangecode" ) >= 0 && redacted.HasSubstr( "-epicapp=Fortnite" ) >= 0 );
            ASSERT_TRUE( redacted.HasSubstr( "-epicusername=\"Test User\"" ) >= 0 && redacted.HasSubstr( "Game.exe\" -AUTH_LOGIN=unused" ) >= 0 );
            ASSERT_TRUE( "-epicapp=A -foo" == CEpicLaunchArguments::RedactSecrets( "-epicapp=A -foo" ) );
            ASSERT_TRUE( CEpicLaunchArguments::RedactSecrets( "" ).IsNULLOrEmpty() );
            ASSERT_TRUE( "-a -AUTH_PASSWORD=*** -b" == CEpicLaunchArguments::RedactSecrets( "-a -AUTH_PASSWORD=\"has blank\" -b" ) );
            ASSERT_TRUE( "-a -AUTH_PASSWORD=*** -b" == CEpicLaunchArguments::RedactSecrets( "-a \"-auth_password=has blank\" -b" ) );
            ASSERT_TRUE( "-AUTH_PASSWORD=*** -AUTH_PASSWORD=***" == CEpicLaunchArguments::RedactSecrets( "-AUTH_PASSWORD=one -AUTH_PASSWORD=two" ) );
            ASSERT_TRUE( "-AUTH_PASSWORD=***" == CEpicLaunchArguments::RedactSecrets( "-AUTH_PASSWORD" ) );
            ASSERT_TRUE( "-AUTH_PASSWORDX=keep" == CEpicLaunchArguments::RedactSecrets( "-AUTH_PASSWORDX=keep" ) );

            // a secret that is too large is not kept and does not leave a trace
            CEpicLaunchArguments tooLarge;
            ASSERT_TRUE( tooLarge.Parse( "-epicapp=A -AUTH_PASSWORD=" + Repeated( 's', CEpicLaunchArguments::MaxSecretBytes + 1 ) ) );
            ASSERT_TRUE( tooLarge.IsAuthPasswordRejected() && !tooLarge.HasAuthPassword() && !tooLarge.HasExchangeCode() );
            ASSERT_TRUE( IsAllZero( tooLarge.GetAuthPassword().GetRawStorage(), tooLarge.GetAuthPassword().GetRawStorageSize() ) );
            // and one that has no exchange type is a secret that is not an exchange code
            CEpicLaunchArguments noType;
            ASSERT_TRUE( noType.Parse( "-epicapp=A -AUTH_PASSWORD=pw" ) && noType.HasAuthPassword() && !noType.HasExchangeCode() );
            CEpicLaunchArguments empty;
            ASSERT_TRUE( empty.Parse( "-epicapp=A -AUTH_PASSWORD= -AUTH_TYPE=exchangecode" ) && !empty.HasAuthPassword() && !empty.HasExchangeCode() );

            // Clear() wipes the bytes of the secret
            CEpicLaunchArguments held;
            ASSERT_TRUE( held.Parse( line ) && held.HasAuthPassword() );
            const UInt8* raw = held.GetAuthPassword().GetRawStorage();
            const UInt32 rawSize = held.GetAuthPassword().GetRawStorageSize();
            ASSERT_TRUE( !IsAllZero( raw, rawSize ) );
            held.Clear();
            ASSERT_TRUE( !held.HasAuthPassword() && IsAllZero( raw, rawSize ) );

            // every buffer the parsing used is wiped before it is given back, also the one of the argument being split
            WipedStoragesWereAllZero = true;
            WipedStorageCount = 0;
            CORE::CSecureBuffer::SetReleaseAuditor( &AuditReleasedStorage );
            {
                CEpicLaunchArguments scoped;
                scoped.Parse( line );
                CEpicLaunchArguments scopedCopy( scoped );
                CEpicLaunchArguments::RedactSecrets( line );
            }
            CORE::CSecureBuffer::SetReleaseAuditor( GUCEF_NULL );
            ASSERT_TRUE( WipedStorageCount >= 4 && WipedStoragesWereAllZero );

            // the log of everything above is still free of the secret
            ASSERT_FALSE( capture.Contains( secret ) );
            CORE::CCoreGlobal::Instance()->GetLogManager().SetMinLogLevel( CORE::LOGLEVEL_NORMAL );
        }
        catch( ... )
        {
            CORE::CSecureBuffer::SetReleaseAuditor( GUCEF_NULL );
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: Epic app status: installed, incomplete, staged, running, unknown and installs that only the store folder knows" )
        try
        {
            ASSERT_TRUE( JsonCodecAvailable() );
            CEpicAppStatus status;
            {
                CFakeEpicHostView view;
                MakeInstalledGame( view, "C:/Games/Fortnite", "Fortnite" );
                CEpicAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( "", "Fortnite", status ) );
                ASSERT_TRUE( status.installed && !status.running && !status.launchedByLauncher && EPICAPPSTATE_INSTALLED == status.state );
                ASSERT_TRUE( "Fortnite" == status.appId && "ns-Fortnite" == status.namespaceId && "item-Fortnite" == status.itemId && "The Game" == status.name && "1.2.3" == status.version );
                ASSERT_TRUE( "C:/Games/Fortnite" == status.installPath );

                // by the folder, also a folder inside the game, and not for what is not the launcher's
                ASSERT_TRUE( detector.Detect( "C:/Games/Fortnite", "", status ) && "Fortnite" == status.appId && status.installed );
                ASSERT_TRUE( detector.Detect( "C:\\Games\\Fortnite\\Binaries", "", status ) && "Fortnite" == status.appId );
                ASSERT_FALSE( detector.Detect( "C:/Games/Other", "", status ) );
                ASSERT_TRUE( !status.installed && status.appId.IsNULLOrEmpty() && EPICAPPSTATE_NOT_INSTALLED == status.state );
                ASSERT_FALSE( detector.Detect( "", "Unknown", status ) );
                ASSERT_FALSE( detector.Detect( "", "", status ) );

                // the install folder is gone
                CFakeEpicHostView gone;
                MakeInstalledGame( gone, "C:/Games/Gone", "Gone" );
                gone.dirs.erase( "C:/Games/Gone" );
                ASSERT_TRUE( CEpicAppDetector( &gone ).Detect( "", "Gone", status ) && !status.installed && EPICAPPSTATE_NOT_INSTALLED == status.state );
            }
            {
                // the launcher says the install is not complete
                CFakeEpicHostView view;
                CORE::CString::StringVector entries;
                entries.push_back( MakeInstalledEntry( "C:/Games/Half", "Half", "n", "i", "1" ) );
                view.AddFile( LauncherInstalledPath, MakeLauncherInstalled( entries ) );
                view.AddFile( ManifestsFolder + "/H.item", MakeItemManifest( "C:/Games/Half", "Half", "Half Done", true, "" ) );
                view.AddDir( "C:/Games/Half" );
                ASSERT_TRUE( CEpicAppDetector( &view ).Detect( "", "Half", status ) && !status.installed && EPICAPPSTATE_INCOMPLETE == status.state && "Half Done" == status.name );
            }
            {
                // files staged by the launcher
                CFakeEpicHostView view;
                MakeInstalledGame( view, "C:/Games/Fortnite", "Fortnite" );
                view.AddFile( "C:/Games/Fortnite/.egstore/Pending/chunk", "x" );
                ASSERT_TRUE( CEpicAppDetector( &view ).Detect( "C:/Games/Fortnite", "", status ) && status.installed && EPICAPPSTATE_STAGED == status.state );
            }
            {
                // only the folder knows: a store folder is an install of the launcher, with its identity when it has one
                CFakeEpicHostView view;
                view.AddFile( "D:/Copied/G/.egstore/h.mancpn", "{\"AppName\":\"Sugar\",\"CatalogNamespace\":\"ns\",\"CatalogItemId\":\"it\"}" );
                CEpicAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( "D:/Copied/G", "", status ) );
                ASSERT_TRUE( status.installed && "Sugar" == status.appId && "ns" == status.namespaceId && "it" == status.itemId && "D:/Copied/G" == status.installPath );
                ASSERT_TRUE( detector.Detect( "D:/Copied/G", "sugar", status ) && "Sugar" == status.appId );
                // the folder is the install of another app than the one asked for
                ASSERT_FALSE( detector.Detect( "D:/Copied/G", "Other", status ) );
                ASSERT_TRUE( !status.installed && "Other" != status.appId );
                view.AddFile( "D:/Copied/N/.egstore/h.manifest", "x" );
                ASSERT_TRUE( detector.Detect( "D:/Copied/N", "", status ) && status.installed && status.appId.IsNULLOrEmpty() );
            }
            {
                // the launcher started this process
                CFakeEpicHostView view;
                MakeInstalledGame( view, "C:/Games/Fortnite", "Fortnite" );
                view.commandLine = MakeLauncherCommandLine( "Fortnite" );
                CEpicAppDetector detector( &view );
                ASSERT_TRUE( detector.Detect( "C:/Games/Fortnite", "", status ) );
                ASSERT_TRUE( status.launchedByLauncher && status.running && status.installed && "Fortnite" == status.appId );
                ASSERT_TRUE( detector.Detect( "", "", status ) && status.running && "Fortnite" == status.appId );
                // another app than the one that started this process is not running because of it
                MakeInstalledGame( view, "C:/Games/Fortnite", "Fortnite" );
                CORE::CString::StringVector entries;
                entries.push_back( MakeInstalledEntry( "C:/Games/Fortnite", "Fortnite", "n", "i", "1" ) );
                entries.push_back( MakeInstalledEntry( "C:/Games/Second", "Second", "n", "i", "1" ) );
                view.AddFile( LauncherInstalledPath, MakeLauncherInstalled( entries ) );
                view.AddDir( "C:/Games/Second" );
                ASSERT_TRUE( detector.Detect( "", "Second", status ) && status.launchedByLauncher && !status.running && status.installed );

                // the launcher started this process and its files say nothing about the app
                CFakeEpicHostView blank( EPICHOST_LINUX, "/home/test" );
                blank.commandLine = "game -epicapp=Unlisted";
                ASSERT_TRUE( CEpicAppDetector( &blank ).Detect( "/opt/game", "", status ) );
                ASSERT_TRUE( status.launchedByLauncher && status.running && status.installed && "Unlisted" == status.appId && "/opt/game" == status.installPath );
                ASSERT_TRUE( CEpicAppDetector( &blank ).Detect( "", "", status ) && !status.installed && status.running );
            }
            {
                // macOS reads the same files from its own folder
                CFakeEpicHostView mac( EPICHOST_MACOS, "/Users/test" );
                CORE::CString::StringVector entries;
                entries.push_back( MakeInstalledEntry( "/Users/Shared/Epic Games/Game", "MacGame", "n", "i", "1" ) );
                mac.AddFile( "/Users/test/Library/Application Support/Epic/UnrealEngineLauncher/LauncherInstalled.dat", MakeLauncherInstalled( entries ) );
                mac.AddDir( "/Users/Shared/Epic Games/Game" );
                ASSERT_TRUE( CEpicAppDetector( &mac ).Detect( "", "MacGame", status ) && status.installed && "/Users/Shared/Epic Games/Game" == status.installPath );
                ASSERT_TRUE( CEpicAppDetector( &mac ).Detect( "/users/shared/epic games/game", "", status ) && "MacGame" == status.appId );
            }
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Test: The view of the real machine: a command line that is set or the one of the process, folders, files and sizes" )
        try
        {
            CSystemEpicHostView view;
            CORE::CString line = view.GetCommandLineText();
            if ( EPICHOST_WINDOWS == view.GetPlatform() || EPICHOST_LINUX == view.GetPlatform() || EPICHOST_MACOS == view.GetPlatform() )
                ASSERT_TRUE( line.HasSubstr( "gucefAUTH_PluginsTestApp" ) >= 0 );
            CEpicLaunchArguments args;
            ASSERT_FALSE( args.Parse( line ) );      // this test app was not started by the launcher

            view.SetCommandLine( "game.exe -epicapp=Set -AUTH_PASSWORD=pw" );
            ASSERT_TRUE( "game.exe -epicapp=Set -AUTH_PASSWORD=pw" == view.GetCommandLineText() );
            ASSERT_TRUE( args.Parse( view.GetCommandLineText() ) && "Set" == args.appName );
            view.SetCommandLine( "" );
            ASSERT_TRUE( view.GetCommandLineText().IsNULLOrEmpty() );

            const CORE::CString dir = CORE::CombinePath( CORE::CombinePath( CORE::RelativePath( "$CURWORKDIR$" ), "authtemp" ), "epicglue_view" );
            if ( CORE::DirExists( dir ) )
                CORE::DeleteDir( dir, true );
            ASSERT_TRUE( CORE::CreateDirs( dir + "/.egstore/Pending" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( dir + "/.egstore/ab.mancpn", "{\"AppName\":\"RealFolder\",\"CatalogNamespace\":\"n\",\"CatalogItemId\":\"i\"}" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( dir + "/.egstore/ab.manifest", "x" ) );
            ASSERT_TRUE( CORE::WriteStringAsTextFile( dir + "/big.txt", Repeated( 'x', 5000 ) ) );

            CORE::CString content;
            CORE::CString::StringVector listed;
            ASSERT_TRUE( view.ListDirectory( dir + "/.egstore", listed ) && 3 == listed.size() );
            ASSERT_FALSE( view.ListDirectory( dir + "/nothing", listed ) );
            ASSERT_TRUE( listed.empty() );
            ASSERT_TRUE( view.ReadTextFile( dir + "/.egstore/ab.manifest", 100, content ) && "x" == content );
            ASSERT_FALSE( view.ReadTextFile( dir + "/big.txt", 4999, content ) );
            ASSERT_TRUE( content.IsNULLOrEmpty() );
            ASSERT_TRUE( view.ReadTextFile( dir + "/big.txt", 5000, content ) );
            ASSERT_FALSE( view.ReadTextFile( dir + "/missing.txt", 5000, content ) );
            ASSERT_TRUE( view.DirectoryExists( dir ) && !view.DirectoryExists( dir + "/big.txt" ) && view.FileExists( dir + "/big.txt" ) && !view.FileExists( dir ) );

            // the real folder through the detection
            CEpicStoreFolder store;
            ASSERT_TRUE( JsonCodecAvailable() );
            ASSERT_TRUE( store.Examine( view, dir ) && store.present && 1 == store.manifestFiles.size() && !store.hasStagedFiles );
            ASSERT_TRUE( store.hasIdentity && "RealFolder" == store.identity.appName );
            CORE::DeleteDir( dir, true );
        }
        catch( ... )
        {
            ERRORHERE;
        }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
