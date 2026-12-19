/*
 *  Launcher_TestApp: GUCEF test application for the Launcher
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#include "CFileAccess.h"
#include "dvcppfileutils.h"
#include "gucefVFS_CVfsGlobal.h"
#include "Launcher_TestCommon.h"
#include "Launcher_CLauncherSettings.h"
#include "TestLauncherSettings.h"

using namespace GUCEF;

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

const char* const KeyA = "1111111111111111111111111111111111111111111111111111111111111111";
const char* const KeyB = "2222222222222222222222222222222222222222222222222222222222222222";

bool
EnsureJson( void )
{
    static bool done = false;
    static bool ok = false;
    if ( !done )
    {
        done = true;
        CORE::CDStoreCodecRegistry::TDStoreCodecPtr codec;
        ok = ( CORE::CCoreGlobal::Instance()->GetDStoreCodecRegistry().TryGetJsonCodec( codec ) && !codec.IsNULL() ) || LoadTestPlugin( "dstorepluginJSONPARSER", "test" );
    }
    return ok;
}

bool
WriteText( const CORE::CString& path, const CORE::CString& text )
{
    CORE::CFileAccess file;
    if ( !file.Open( path, "wb" ) )
        return false;
    const UInt32 size = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    return size == 0 || size == file.Write( text.C_String(), 1, size );
}

/** The default document of the program, found from the place of this source file or, when the compiler got a relative path, of the test program */
CORE::CString
DefaultDocumentPath( void )
{
    CORE::CString path = CORE::StripFilename( __FILE__ );               // .../tests/Launcher_TestApp/src
    path = CORE::RelativePath( CORE::CombinePath( path, "../../../tools/Launcher/config/Launcher_DefaultConfig.json" ) );
    CORE::CString root = CORE::RelativePath( "$MODULEDIR$" );
    for ( UInt32 i=0; i<8 && !CORE::FileExists( path ); ++i )
    {
        root = CORE::RelativePath( CORE::CombinePath( root, ".." ) );
        path = CORE::CombinePath( root, "tools/Launcher/config/Launcher_DefaultConfig.json" );
    }
    return path;
}

PRODMAN::CUpdateRepositorySettings
PatcherRepository( const char* id, const char* pointer )
{
    PRODMAN::CUpdateRepositorySettings repository;
    repository.id = id;
    repository.type = "patcher";
    repository.mountSettings[ "pointerUri" ] = pointer;
    repository.mountSettings[ "product" ] = "launcher";
    repository.mountSettings[ "channel" ] = "stable";
    return repository;
}

}

void
PerformLauncherSettingsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "Launcher.LauncherSettings" );

    GUCEF_TESTFW_TESTCASE( "Settings: the default document is the default of the class and every section of it is read" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        ASSERT_TRUE( CORE::FileExists( DefaultDocumentPath() ) );
        LAUNCHER::CLauncherSettings fromFile;
        CORE::CString reason;
        ASSERT_TRUE( fromFile.LoadFromFiles( DefaultDocumentPath(), CORE::CString::Empty, reason ) );
        ASSERT_TRUE( reason.IsNULLOrEmpty() );
        const LAUNCHER::CLauncherSettings fresh;
        ASSERT_TRUE( fromFile == fresh );

        ASSERT_TRUE( "RmlUi" == fresh.GetGuiDriver() && 1280 == fresh.GetWindowWidth() && 720 == fresh.GetWindowHeight() && 60 == fresh.GetFrameCap() );
        ASSERT_TRUE( "en" == fresh.GetLanguage() && "en" == fresh.GetFallbackLanguage() && fresh.GetCloseAfterLaunch() );
        ASSERT_FALSE( fresh.GetReducedMotion() || fresh.GetReducedData() || fresh.GetFullscreen() );
        ASSERT_TRUE( 100 == fresh.GetTextScalePercent() && 8000 == fresh.GetNewsAdvanceMs() && "manual" == fresh.GetDefaultUpdatePolicy() && fresh.GetGuiUpdate() );
        ASSERT_TRUE( "art/launcher" == fresh.GetArtMount() && "launcher-content.json" == fresh.GetPackFile() && "art/launcher/launcher-content.json" == fresh.GetPackPath() );
        ASSERT_TRUE( "direct" == fresh.GetActiveStore() && fresh.GetStoreArguments().empty() && fresh.GetRepositories().empty() );
        ASSERT_TRUE( fresh.GetSelfUpdateEnabled() && fresh.GetSelfUpdateInstallPath().IsNULLOrEmpty() );
        ASSERT_TRUE( fresh.GetContentUpdate().trustedPackKeys.empty() && 1 == fresh.GetContentUpdate().channel && 1 == fresh.GetContentUpdate().requiredProfile && fresh.GetContentUpdate().useWorkers );
        ASSERT_TRUE( fresh.IsValid( reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the document of the user is merged over the defaults by member" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir dir( "LauncherSettingsMerge" );
        const CORE::CString owner = CORE::CombinePath( dir.GetPath(), "Launcher.json" );
        ASSERT_TRUE( WriteText( owner,
            "{ \"Launcher\": { \"language\": \"de\", \"windowWidth\": 1920, \"closeAfterLaunch\": false },"
            "  \"Catalogue\": { \"location\": \"repositories/main/catalogue.json\" },"
            "  \"Products\": { \"mygame\": { \"installRoot\": \"/games/mygame\", \"updatePolicy\": \"automatic\" } },"
            "  \"Stores\": { \"arguments\": [ \"-epicapp=Foo\", \"a b\" ] } }" ) );

        LAUNCHER::CLauncherSettings settings;
        CORE::CString reason;
        ASSERT_TRUE( settings.LoadFromFiles( DefaultDocumentPath(), owner, reason ) );
        // the members of the user win ...
        ASSERT_TRUE( "de" == settings.GetLanguage() && 1920 == settings.GetWindowWidth() && !settings.GetCloseAfterLaunch() );
        ASSERT_TRUE( "repositories/main/catalogue.json" == settings.GetCatalogueLocation() );
        ASSERT_TRUE( "/games/mygame" == settings.GetProductInstallRoot( "mygame" ) && "automatic" == settings.GetProductUpdatePolicy( "mygame" ) && settings.GetProductChannel( "mygame" ).IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == settings.GetStoreArguments().size() && "-epicapp=Foo" == settings.GetStoreArguments()[ 0 ] && "a b" == settings.GetStoreArguments()[ 1 ] );
        // ... and what the user did not write is the default, also what the defaults gained since the document was made
        ASSERT_TRUE( 720 == settings.GetWindowHeight() && 60 == settings.GetFrameCap() && "en" == settings.GetFallbackLanguage() );
        ASSERT_TRUE( "signed" == settings.GetCatalogueProvider() && "direct" == settings.GetActiveStore() && 8000 == settings.GetNewsAdvanceMs() );

        // a missing document of the user is the defaults
        LAUNCHER::CLauncherSettings alone;
        ASSERT_TRUE( alone.LoadFromFiles( DefaultDocumentPath(), CORE::CombinePath( dir.GetPath(), "missing.json" ), reason ) );
        ASSERT_TRUE( alone == LAUNCHER::CLauncherSettings() );
        // missing defaults are an error that names the file
        ASSERT_FALSE( alone.LoadFromFiles( CORE::CombinePath( dir.GetPath(), "nodefaults.json" ), owner, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "nodefaults.json" ) >= 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: merging nodes: objects merge, named arrays merge by name, other arrays replace, scalars win" )
    try
    {
        CORE::CDataNode defaults;
        CORE::CDataNode* section = defaults.AddChild( "Sec", GUCEF_DATATYPE_OBJECT );
        section->SetAttribute( "keep", "default" );
        section->SetAttribute( "over", "default" );
        CORE::CDataNode* named = section->AddChild( "list", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* e1 = named->AddChild( "", GUCEF_DATATYPE_OBJECT );
        e1->SetAttribute( "name", "one" ); e1->SetAttribute( "value", "d1" ); e1->SetAttribute( "other", "d1o" );
        CORE::CDataNode* e2 = named->AddChild( "", GUCEF_DATATYPE_OBJECT );
        e2->SetAttribute( "name", "two" ); e2->SetAttribute( "value", "d2" );
        CORE::CDataNode* plain = section->AddChild( "plain", GUCEF_DATATYPE_ARRAY );
        plain->AddChild( "", GUCEF_DATATYPE_OBJECT )->SetAttribute( "x", "d" );
        plain->AddChild( "", GUCEF_DATATYPE_OBJECT )->SetAttribute( "x", "d2" );

        CORE::CDataNode owner;
        CORE::CDataNode* osection = owner.AddChild( "Sec", GUCEF_DATATYPE_OBJECT );
        osection->SetAttribute( "over", "owner" );
        CORE::CDataNode* onamed = osection->AddChild( "list", GUCEF_DATATYPE_ARRAY );
        CORE::CDataNode* o1 = onamed->AddChild( "", GUCEF_DATATYPE_OBJECT );
        o1->SetAttribute( "name", "one" ); o1->SetAttribute( "value", "o1" );
        CORE::CDataNode* o3 = onamed->AddChild( "", GUCEF_DATATYPE_OBJECT );
        o3->SetAttribute( "name", "three" ); o3->SetAttribute( "value", "o3" );
        CORE::CDataNode* oplain = osection->AddChild( "plain", GUCEF_DATATYPE_ARRAY );
        oplain->AddChild( "", GUCEF_DATATYPE_OBJECT )->SetAttribute( "x", "o" );

        LAUNCHER::CLauncherSettings::MergeOverDefaults( defaults, owner );
        const CORE::CDataNode* merged = defaults.FindChild( "Sec" );
        ASSERT_TRUE( GUCEF_NULL != merged );
        ASSERT_TRUE( "default" == merged->GetAttributeValueOrChildValueByName( "keep" ).AsString() && "owner" == merged->GetAttributeValueOrChildValueByName( "over" ).AsString() );
        const CORE::CDataNode* list = merged->FindChild( "list" );
        ASSERT_TRUE( GUCEF_NULL != list && 3 == list->GetNrOfDirectChildNodes() );
        UInt32 index = 0;
        for ( CORE::CDataNode::const_iterator i = list->ConstBegin(); i != list->ConstEnd(); ++i, ++index )
        {
            const CORE::CString name = (*i)->GetAttributeValueOrChildValueByName( "name" ).AsString();
            const CORE::CString value = (*i)->GetAttributeValueOrChildValueByName( "value" ).AsString();
            if ( "one" == name )
                ASSERT_TRUE( "o1" == value && "d1o" == (*i)->GetAttributeValueOrChildValueByName( "other" ).AsString() );
            else
            if ( "two" == name )
                ASSERT_TRUE( "d2" == value );
            else
                ASSERT_TRUE( "three" == name && "o3" == value );
        }
        const CORE::CDataNode* replaced = merged->FindChild( "plain" );
        ASSERT_TRUE( GUCEF_NULL != replaced && 1 == replaced->GetNrOfDirectChildNodes() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: a typing error is refused with its name and the settings stay as they were" )
    try
    {
        ASSERT_TRUE( EnsureJson() );
        TESTFW::CScopedTestDir dir( "LauncherSettingsRefuse" );
        LAUNCHER::CLauncherSettings settings;
        settings.SetLanguage( "fr" );
        const LAUNCHER::CLauncherSettings before( settings );
        CORE::CString reason;
        const CORE::CString file = CORE::CombinePath( dir.GetPath(), "bad.json" );

        ASSERT_TRUE( WriteText( file, "{ \"Launcher\": { \"langauge\": \"de\" } }" ) );
        ASSERT_FALSE( settings.LoadFromFiles( DefaultDocumentPath(), file, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "langauge" ) >= 0 && reason.HasSubstr( "Launcher" ) >= 0 && settings == before );
        ASSERT_TRUE( WriteText( file, "{ \"Lancher\": { } }" ) );
        ASSERT_FALSE( settings.LoadFromFiles( DefaultDocumentPath(), file, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "Lancher" ) >= 0 && settings == before );
        ASSERT_TRUE( WriteText( file, "{ \"SelfUpdate\": { \"enabld\": false } }" ) );
        ASSERT_FALSE( settings.LoadFromFiles( DefaultDocumentPath(), file, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "enabld" ) >= 0 );
        ASSERT_TRUE( WriteText( file, "{ \"Products\": { \"bad id\": { } } }" ) );
        ASSERT_FALSE( settings.LoadFromFiles( DefaultDocumentPath(), file, reason ) );
        ASSERT_TRUE( WriteText( file, "{ \"Products\": { \"mygame\": { \"instalRoot\": \"x\" } } }" ) );
        ASSERT_FALSE( settings.LoadFromFiles( DefaultDocumentPath(), file, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "instalRoot" ) >= 0 );
        ASSERT_TRUE( WriteText( file, "{ not json" ) );
        ASSERT_FALSE( settings.LoadFromFiles( DefaultDocumentPath(), file, reason ) );
        ASSERT_TRUE( settings == before );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: values outside their range are refused with the reason" )
    try
    {
        LAUNCHER::CLauncherSettings settings;
        CORE::CString reason;
        ASSERT_TRUE( settings.IsValid( reason ) );

        LAUNCHER::CLauncherSettings bad( settings );
        bad.SetFrameCap( 4 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "frameCap" ) >= 0 );
        bad = settings; bad.SetFrameCap( 241 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetTextScalePercent( 10 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetTextScalePercent( 301 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetWindowSize( 100, 100 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetWindowSize( 99999, 720 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetGuiDriver( "OpenGL" );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetGuiDriver( "Null" );
        ASSERT_TRUE( bad.IsValid( reason ) );
        bad = settings; bad.SetDefaultUpdatePolicy( "sometimes" );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetProductOverride( "mygame", "", "", "whenever" );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetLanguage( "" );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetCheckIntervalMinutes( 0 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.SetActiveStore( "" );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.AddTrustedKey( "not a key", 0, 0 );
        ASSERT_FALSE( bad.IsValid( reason ) );
        bad = settings; bad.AddTrustedKey( KeyA, 100, 50 );
        ASSERT_FALSE( bad.IsValid( reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: every section is written and read back" )
    try
    {
        LAUNCHER::CLauncherSettings settings;
        settings.SetGuiDriver( "Null" );
        settings.SetWindowSize( 2560, 1080 );
        settings.SetFullscreen( true );
        settings.SetFrameCap( 144 );
        settings.SetLanguage( "pt-BR" );
        settings.SetCloseAfterLaunch( false );
        settings.SetReducedMotion( true );
        settings.SetReducedData( true );
        settings.SetTextScalePercent( 150 );
        settings.SetNewsAdvanceMs( 0 );
        settings.SetDefaultUpdatePolicy( "download-only" );
        settings.SetGuiUpdate( false );
        settings.SetDataDirectory( "/var/lib/launcher" );
        settings.SetInstallBase( "D:\\Games" );
        settings.SetCatalogueLocation( "repositories/main/catalogue.json" );
        settings.SetArtDirectory( "/opt/launcher/art" );
        settings.SetBundledPackPath( "bundled/launcher-content.json" );
        settings.SetProductOverride( "mygame", "/games/mygame", "beta", "automatic" );
        settings.SetProductOverride( "other", "", "ptr", "" );
        settings.AddTrustedKey( KeyA, 0, 0 );
        settings.AddTrustedKey( KeyB, 1000, 2000 );
        settings.SetTrustedKeysFile( "keys/trusted.txt" );
        CORE::CString::StringVector storeArguments;
        storeArguments.push_back( "-epicapp=Foo" ); storeArguments.push_back( "x y" );
        settings.SetStoreArguments( storeArguments );
        settings.SetActiveStore( "steam" );
        settings.AddRepository( PatcherRepository( "main", "https://updates.example.org/" ) );
        PATCHER::CGupPackContentUpdateSettings contentUpdate;
        contentUpdate.trustedPackKeys.push_back( KeyA );
        contentUpdate.trustedPackKeys.push_back( KeyB );
        contentUpdate.channel = 3;
        contentUpdate.requiredProfile = 2;
        contentUpdate.useWorkers = false;
        settings.SetContentUpdate( contentUpdate );
        settings.SetSelfUpdateInstallPath( "/opt/launcher" );
        settings.SetSelfUpdateRepository( "main" );
        settings.SetSelfUpdateProduct( "launcher" );
        settings.SetSelfUpdateChannel( "beta" );
        settings.SetSelfUpdateLaunchExecutable( "bin/Launcher" );
        settings.SetSelfUpdateHealthMinimumRunningMs( 4000 );
        settings.SetSelfUpdateKeepCopies( 3 );
        settings.SetSelfUpdateLaunchCommand( "systemd-run" );
        CORE::CString::StringVector options;
        options.push_back( "--user" ); options.push_back( "--quiet" );
        settings.SetSelfUpdateLaunchOptions( options );
        CORE::CDataNode hub;
        hub.SetAttribute( "enabled", "true" );
        hub.AddChild( "addresses", GUCEF_DATATYPE_ARRAY )->AddChild( "", GUCEF_DATATYPE_STRING );
        settings.SetHubSection( hub );
        CORE::CDataNode plugins;
        plugins.AddChild( "prodmanpluginSTEAM", GUCEF_DATATYPE_OBJECT )->SetAttribute( "LaunchUriTemplate", "steam://x/{app}" );
        settings.SetPluginsSection( plugins );
        CORE::CString reason;
        ASSERT_TRUE( settings.IsValid( reason ) );

        CORE::CDataNode document;
        ASSERT_TRUE( settings.SaveConfig( document ) );
        LAUNCHER::CLauncherSettings read;
        ASSERT_TRUE( read.LoadConfig( document, reason ) );
        ASSERT_TRUE( read == settings );
        ASSERT_TRUE( 2 == read.GetTrustedKeyCount() && KeyB == read.GetTrustedKeyHex( 1 ) && 1000 == read.GetTrustedKeyValidFromUtc( 1 ) && 2000 == read.GetTrustedKeyValidToUtc( 1 ) );
        ASSERT_TRUE( "beta" == read.GetProductChannel( "mygame" ) && "ptr" == read.GetProductChannel( "other" ) && read.GetProductInstallRoot( "other" ).IsNULLOrEmpty() );
        ASSERT_TRUE( 2 == read.GetSelfUpdateLaunchOptions().size() && "--quiet" == read.GetSelfUpdateLaunchOptions()[ 1 ] );
        ASSERT_TRUE( 2 == read.GetContentUpdate().trustedPackKeys.size() && KeyB == read.GetContentUpdate().trustedPackKeys[ 1 ] && 3 == read.GetContentUpdate().channel &&
                     2 == read.GetContentUpdate().requiredProfile && !read.GetContentUpdate().useWorkers );
        // a pack key that is not 64 hex digits, and a value that is not one of the section, are refused
        CORE::CDataNode badKey;
        badKey.AddChild( "ContentUpdate", GUCEF_DATATYPE_OBJECT )->SetAttribute( "trustedPackKeys", "xyz" );
        ASSERT_FALSE( LAUNCHER::CLauncherSettings().LoadConfig( badKey, reason ) );
        CORE::CDataNode unknown;
        unknown.AddChild( "ContentUpdate", GUCEF_DATATYPE_OBJECT )->SetAttribute( "signingKeyFile", "/x" );
        ASSERT_FALSE( LAUNCHER::CLauncherSettings().LoadConfig( unknown, reason ) );
        ASSERT_TRUE( reason.HasSubstr( "signingKeyFile", true ) >= 0 );
        ASSERT_TRUE( 1 == read.GetRepositories().size() && "main" == read.GetRepositories()[ 0 ].id && "stable" == read.GetRepositories()[ 0 ].GetChannel() );
        ASSERT_TRUE( "steam://x/{app}" == read.GetPluginsSection().FindChild( "prodmanpluginSTEAM" )->GetAttributeValueOrChildValueByName( "LaunchUriTemplate" ).AsString() );

        // the cloneable form and the copy
        CORE::CICloneable* clone = settings.Clone();
        ASSERT_TRUE( GUCEF_NULL != clone && *static_cast< LAUNCHER::CLauncherSettings* >( clone ) == settings );
        GUCEF_DELETE clone;
        LAUNCHER::CLauncherSettings copy( settings );
        ASSERT_TRUE( copy == settings );
        copy.SetLanguage( "xx" );
        ASSERT_TRUE( copy != settings );

        // the values that the document does not mention stay: a partial document over settings that are changed
        CORE::CDataNode partial;
        partial.AddChild( "Launcher", GUCEF_DATATYPE_OBJECT )->SetAttribute( "language", "nl" );
        ASSERT_TRUE( read.LoadConfig( partial, reason ) && "nl" == read.GetLanguage() && 2560 == read.GetWindowWidth() && "steam" == read.GetActiveStore() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the options of the command line go over the settings" )
    try
    {
        LAUNCHER::CLauncherSettings settings;
        LAUNCHER::CLauncherCommandLine none;
        settings.ApplyCommandLine( none );
        ASSERT_TRUE( settings == LAUNCHER::CLauncherSettings() );

        LAUNCHER::CLauncherCommandLine line;
        CORE::CString::StringVector arguments;
        arguments.push_back( "--language" ); arguments.push_back( "de" );
        arguments.push_back( "--no-gui-update" );
        arguments.push_back( "--size" ); arguments.push_back( "1600x900" );
        CORE::CString error;
        ASSERT_TRUE( line.Parse( arguments, error ) );
        settings.ApplyCommandLine( line );
        ASSERT_TRUE( "de" == settings.GetLanguage() && !settings.GetGuiUpdate() && 1600 == settings.GetWindowWidth() && 900 == settings.GetWindowHeight() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the repositories take the trusted keys of the launcher, and a self update needs a repository and a program" )
    try
    {
        LAUNCHER::CLauncherSettings settings;
        settings.AddRepository( PatcherRepository( "main", "https://updates.example.org/" ) );
        CORE::CString reason;
        // a patcher repository needs keys: none are given anywhere
        ASSERT_FALSE( settings.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "main" ) >= 0 );
        settings.AddTrustedKey( KeyA, 0, 0 );
        settings.AddTrustedKey( KeyB, 0, 0 );
        ASSERT_TRUE( settings.IsValid( reason ) );

        PRODMAN::TUpdateRepositorySettingsVector effective;
        settings.GetEffectiveRepositories( effective );
        ASSERT_TRUE( 1 == effective.size() );
        ASSERT_TRUE( effective[ 0 ].GetMountSetting( "trustedKeys" ) == CORE::CString( KeyA ) + ";" + KeyB );
        // the repository that names keys of its own keeps them
        PRODMAN::CUpdateRepositorySettings own = PatcherRepository( "own", "https://other.example.org/" );
        own.mountSettings[ "trustedKeys" ] = KeyB;
        settings.AddRepository( own );
        settings.GetEffectiveRepositories( effective );
        ASSERT_TRUE( 2 == effective.size() && KeyB == effective[ 1 ].GetMountSetting( "trustedKeys" ) );
        // the same id twice
        settings.AddRepository( PatcherRepository( "main", "https://third.example.org/" ) );
        ASSERT_FALSE( settings.IsValid( reason ) );
        ASSERT_TRUE( reason.HasSubstr( "twice" ) >= 0 );

        LAUNCHER::CLauncherSettings update;
        update.AddTrustedKey( KeyA, 0, 0 );
        update.AddRepository( PatcherRepository( "main", "https://updates.example.org/" ) );
        update.SetSelfUpdateInstallPath( "/opt/launcher" );
        ASSERT_FALSE( update.IsValid( reason ) );                       // no repository named
        update.SetSelfUpdateRepository( "nowhere" );
        ASSERT_FALSE( update.IsValid( reason ) );
        update.SetSelfUpdateRepository( "main" );
        ASSERT_FALSE( update.IsValid( reason ) );                       // no program to start
        ASSERT_TRUE( reason.HasSubstr( "launchExecutable" ) >= 0 );
        update.SetSelfUpdateLaunchExecutable( "bin/Launcher" );
        ASSERT_TRUE( update.IsValid( reason ) );
        update.SetSelfUpdateEnabled( false );                           // switched off: nothing of it is checked
        update.SetSelfUpdateRepository( "nowhere" );
        ASSERT_TRUE( update.IsValid( reason ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Settings: the trusted keys of the list and of the keys file make the set of the verification" )
    try
    {
        TESTFW::CScopedTestDir dir( "LauncherSettingsKeys" );
        ASSERT_TRUE( WriteText( CORE::CombinePath( dir.GetPath(), "trusted.txt" ), CORE::CString( "# the keys of the publisher\r\n" ) + KeyB + "\r\n\r\n" ) );
        const CORE::CString mountName = TESTFW::UniqueTestName( "LauncherKeysMount" );
        const CORE::CString mountPath = TESTFW::UniqueTestName( "launcherkeys" );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir.GetPath(), mountName, false, false, mountPath ) );

        LAUNCHER::CLauncherSettings settings;
        settings.AddTrustedKey( KeyA, 0, 0 );
        settings.SetTrustedKeysFile( mountPath + "/trusted.txt" );
        PATCHER::CTrustedKeySet keys;
        CORE::CString reason;
        ASSERT_TRUE( settings.GetTrustedKeys( keys, &reason ) );
        ASSERT_TRUE( 2 == keys.GetKeyCount() );

        // a key given twice is one key; a key that is no key and a file that is not there are refused with a reason
        settings.AddTrustedKey( KeyA, 0, 0 );
        ASSERT_TRUE( settings.GetTrustedKeys( keys, &reason ) && 2 == keys.GetKeyCount() );
        settings.ClearTrustedKeys();
        settings.SetTrustedKeysFile( mountPath + "/missing.txt" );
        ASSERT_FALSE( settings.GetTrustedKeys( keys, &reason ) );
        ASSERT_TRUE( reason.HasSubstr( "missing.txt" ) >= 0 );
        settings.SetTrustedKeysFile( CORE::CString::Empty );
        settings.AddTrustedKey( "zz", 0, 0 );
        ASSERT_FALSE( settings.GetTrustedKeys( keys, &reason ) );
        ASSERT_FALSE( reason.IsNULLOrEmpty() );

        vfs.UnmountArchiveByName( mountName );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}
