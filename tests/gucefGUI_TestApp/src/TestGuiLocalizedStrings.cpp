/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

/**
 *  The localisation mechanism: texts by key and language, the fallback language, the language switch with its event,
 *  the places {0} to {3}, the files in the VFS (also the malformed ones) and the order of default and loaded texts.
 */

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_UNIQUE_H
#include "gucef_test_unique.h"
#define GUCEF_TEST_UNIQUE_H
#endif /* GUCEF_TEST_UNIQUE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefGUI_TestCommon.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

/** Keeps the events of a table of strings */
class CStringsLog : public CORE::CObserver
{
    public:

    GUCEF::vector< CORE::CString > languages;
    UInt32 textsChanged;

    explicit CStringsLog( GUI::CLocalizedStrings* strings )
        : CORE::CObserver(), languages(), textsChanged( 0 )
    {
        SubscribeTo( strings, GUI::CLocalizedStrings::LanguageChangedEvent );
        SubscribeTo( strings, GUI::CLocalizedStrings::TextsChangedEvent );
    }

    virtual ~CStringsLog() GUCEF_VIRTUAL_OVERRIDE { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( GUI::CLocalizedStrings::TextsChangedEvent == eventId )
        {
            ++textsChanged;
            return;
        }
        if ( GUI::CLocalizedStrings::LanguageChangedEvent == eventId && GUCEF_NULL != eventData )
            languages.push_back( static_cast< GUI::CLocalizedStrings::TLanguageChangedEventData* >( eventData )->GetData() );
    }
};

/** A folder in the file system that is mounted in the VFS while the object lives */
class CMountedFolder
{
    public:

    explicit CMountedFolder( const char* name )
        : m_dir( name )
        , m_archiveName( TESTFW::UniqueTestName( "GuiStringsDir" ) )
        , m_root( TESTFW::UniqueTestName( "guistringstest" ) )
        , m_mounted( false )
    {
        m_mounted = VFS::CVfsGlobal::Instance()->GetVfs().AddRoot( m_dir.GetPath(), m_archiveName, true, false, m_root );
    }

    ~CMountedFolder()
    {
        if ( m_mounted )
            VFS::CVfsGlobal::Instance()->GetVfs().UnmountArchiveByName( m_archiveName );
    }

    bool IsMounted( void ) const { return m_mounted; }

    CORE::CString VfsPath( const char* file ) const
    {
        return CORE::CString( m_root ) + '/' + file;
    }

    bool Write( const char* file, const CORE::CString& content )
    {
        const CORE::CString path = CORE::CombinePath( m_dir.GetPath(), file );
        CORE::CFileAccess access;
        if ( !access.Open( path, "wb" ) )
            return false;
        const UInt32 size = content.ByteSize() > 0 ? content.ByteSize() - 1 : 0;
        if ( size > 0 && size != access.Write( content.C_String(), 1, size ) )
            return false;
        access.Close();
        return true;
    }

    CORE::CString GetRoot( void ) const { return m_root; }

    private:

    CMountedFolder( const CMountedFolder& src );
    CMountedFolder& operator=( const CMountedFolder& src );

    TESTFW::CScopedTestDir m_dir;
    CORE::CString m_archiveName;
    CORE::CString m_root;
    bool m_mounted;
};

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiLocalizedStringsTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.LocalizedStrings" );

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: a text of the current language, the fallback language, and the key itself for a text nobody has" )
    try
    {
        GUI::CLocalizedStrings strings;
        ASSERT_TRUE( "en" == strings.GetLanguage() && "en" == strings.GetFallbackLanguage() );
        ASSERT_TRUE( "action.play" == strings.Get( "action.play" ) && !strings.HasText( "action.play" ) && GUCEF_NULL == strings.Find( "action.play" ) );

        ASSERT_TRUE( strings.SetText( "en", "action.play", "Play" ) && strings.SetText( "en", "action.stop", "Stop" ) );
        ASSERT_TRUE( strings.SetText( "de", "action.play", "Spielen" ) );
        ASSERT_FALSE( strings.SetText( "", "x", "y" ) || strings.SetText( "de", "", "y" ) );
        ASSERT_TRUE( "Play" == strings.Get( "action.play" ) && strings.HasText( "action.stop" ) );

        ASSERT_TRUE( strings.SetLanguage( "de" ) && "de" == strings.GetLanguage() );
        ASSERT_TRUE( "Spielen" == strings.Get( "action.play" ) );
        // no German text: the fallback language answers
        ASSERT_TRUE( "Stop" == strings.Get( "action.stop" ) && strings.HasText( "action.stop" ) && !strings.HasTextInLanguage( "de", "action.stop" ) );
        ASSERT_TRUE( "action.pause" == strings.Get( "action.pause" ) );
        ASSERT_TRUE( "Spielen" == strings.GetInLanguage( "de", "action.play" ) && strings.GetInLanguage( "de", "action.stop" ).IsNULLOrEmpty() );

        // a language without any text goes to the fallback
        ASSERT_TRUE( strings.SetLanguage( "fr" ) && "Play" == strings.Get( "action.play" ) );

        // a regional language falls back on its base language before the fallback language
        strings.SetText( "pt", "action.play", "Jogar" );
        strings.SetText( "pt-BR", "action.stop", "Parar" );
        ASSERT_TRUE( strings.SetLanguage( "pt-BR" ) );
        ASSERT_TRUE( "Parar" == strings.Get( "action.stop" ) && "Jogar" == strings.Get( "action.play" ) );
        ASSERT_TRUE( strings.SetFallbackLanguage( "de" ) && "de" == strings.GetFallbackLanguage() );
        ASSERT_FALSE( strings.SetFallbackLanguage( "" ) || strings.SetLanguage( "" ) );
        ASSERT_TRUE( "pt-BR" == strings.GetLanguage() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: the switch of language raises the event with the new language, once per change; a table replaces, an added table merges" )
    try
    {
        GUI::CLocalizedStrings strings;
        CStringsLog log( &strings );

        ASSERT_TRUE( strings.SetLanguage( "en" ) && log.languages.empty() );      // no change
        ASSERT_TRUE( strings.SetLanguage( "de" ) && 1 == log.languages.size() && "de" == log.languages[ 0 ] );
        ASSERT_TRUE( strings.SetLanguage( "de" ) && 1 == log.languages.size() );
        ASSERT_TRUE( strings.SetFallbackLanguage( "fr" ) && 2 == log.languages.size() && "de" == log.languages[ 1 ] );

        GUI::CLocalizedStrings::TTextMap table;
        table[ "a" ] = "one";
        table[ "b" ] = "two";
        log.textsChanged = 0;
        ASSERT_TRUE( strings.SetTable( "de", table ) && 1 == log.textsChanged );
        ASSERT_TRUE( "one" == strings.Get( "a" ) && "two" == strings.Get( "b" ) );

        GUI::CLocalizedStrings::TTextMap more;
        more[ "b" ] = "zwei";
        more[ "c" ] = "drei";
        ASSERT_TRUE( strings.AddTable( "de", more ) );
        ASSERT_TRUE( "one" == strings.Get( "a" ) && "zwei" == strings.Get( "b" ) && "drei" == strings.Get( "c" ) );

        ASSERT_TRUE( strings.SetTable( "de", more ) );
        ASSERT_TRUE( "a" == strings.Get( "a" ) && "zwei" == strings.Get( "b" ) );
        ASSERT_FALSE( strings.SetTable( "", more ) || strings.AddTable( "", more ) );

        strings.ClearLoadedTexts();
        ASSERT_TRUE( "b" == strings.Get( "b" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: {0} to {3} are filled in one pass, other braces stay, an argument is not replaced again" )
    try
    {
        GUI::CLocalizedStrings strings;
        strings.SetText( "en", "status.of", "{0} of {1}" );
        strings.SetText( "en", "status.four", "{3}-{2}-{1}-{0}" );
        strings.SetText( "en", "status.braces", "{4} {x} { {0} } {" );
        ASSERT_TRUE( "3 MB of 9 MB" == strings.Format( "status.of", "3 MB", "9 MB" ) );
        ASSERT_TRUE( "d-c-b-a" == strings.Format( "status.four", "a", "b", "c", "d" ) );
        ASSERT_TRUE( "{4} {x} { a } {" == strings.Format( "status.braces", "a" ) );
        // the second argument holds a place: it is not filled in again
        ASSERT_TRUE( "{1} of 9" == strings.Format( "status.of", "{1}", "9" ) );
        // a key without a text is formatted as the key, an empty argument leaves the place empty
        ASSERT_TRUE( "unknown" == strings.Format( "unknown", "x" ) && " of " == strings.Format( "status.of" ) );
        ASSERT_TRUE( "a-b-a" == GUI::CLocalizedStrings::FormatPattern( "{0}-{1}-{0}", "a", "b" ) );
        ASSERT_TRUE( GUI::CLocalizedStrings::FormatPattern( "", "a" ).IsNULLOrEmpty() );
        // UTF-8 stays whole
        ASSERT_TRUE( "Gr\xC3\xBC\xC3\x9F" "e, Dinand" == GUI::CLocalizedStrings::FormatPattern( "Gr\xC3\xBC\xC3\x9F" "e, {0}", "Dinand" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: a loaded text wins over a default text of the language whichever came first, a default fills what is not loaded" )
    try
    {
        GUI::CLocalizedStrings strings;
        GUI::CLocalizedStrings::TTextMap defaults;
        defaults[ "a" ] = "default a";
        defaults[ "b" ] = "default b";

        // defaults first, then loaded
        ASSERT_TRUE( strings.RegisterDefaults( "en", defaults ) && strings.HasDefaultText( "en", "a" ) && !strings.HasDefaultText( "de", "a" ) );
        ASSERT_TRUE( "default a" == strings.Get( "a" ) );
        strings.SetText( "en", "a", "loaded a" );
        ASSERT_TRUE( "loaded a" == strings.Get( "a" ) && "default b" == strings.Get( "b" ) );

        // loaded first, then defaults
        strings.SetText( "en", "c", "loaded c" );
        defaults[ "c" ] = "default c";
        defaults[ "a" ] = "other default a";
        ASSERT_TRUE( strings.RegisterDefaults( "en", defaults ) );
        ASSERT_TRUE( "loaded c" == strings.Get( "c" ) && "loaded a" == strings.Get( "a" ) );
        ASSERT_TRUE( 3 == strings.GetTextCount( "en" ) && 0 == strings.GetTextCount( "de" ) );
        ASSERT_FALSE( strings.RegisterDefaults( "", defaults ) );

        // the language of the player has its own text, the default of the fallback language does not hide it and the other way round
        strings.SetLanguage( "de" );
        ASSERT_TRUE( "loaded a" == strings.Get( "a" ) );
        strings.RegisterDefaults( "de", defaults );
        ASSERT_TRUE( "other default a" == strings.Get( "a" ) && "default c" == strings.Get( "c" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: the available languages are those with texts, loaded or default, in order of the code" )
    try
    {
        GUI::CLocalizedStrings strings;
        ASSERT_TRUE( strings.GetAvailableLanguages().empty() );
        GUI::CLocalizedStrings::TTextMap table;
        table[ "a" ] = "x";
        strings.SetTable( "nl", table );
        strings.RegisterDefaults( "en", table );
        strings.SetTable( "de", table );
        strings.RegisterDefaults( "de", table );
        strings.SetTable( "empty", GUI::CLocalizedStrings::TTextMap() );
        const GUI::CLocalizedStrings::TStringVector languages = strings.GetAvailableLanguages();
        ASSERT_TRUE( 3 == languages.size() && "de" == languages[ 0 ] && "en" == languages[ 1 ] && "nl" == languages[ 2 ] );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: files of the VFS: a language per file, a folder of files, the files that are malformed are refused and the rest is read" )
    try
    {
        ASSERT_TRUE( LoadLayoutCodecs() );
        CMountedFolder folder( "gucefGUI_TestApp_Strings" );
        ASSERT_TRUE( folder.IsMounted() );
        ASSERT_TRUE( folder.Write( "de.json", "{ \"language\": \"de\", \"strings\": { \"action.play\": \"Spielen\", \"status.of\": \"{0} von {1}\", \"empty\": \"\" } }" ) );
        ASSERT_TRUE( folder.Write( "de_more.json", "{ \"language\": \"de\", \"strings\": { \"action.stop\": \"Anhalten\", \"action.play\": \"Los\" } }" ) );
        ASSERT_TRUE( folder.Write( "nl.json", "{ \"language\": \"nl\", \"strings\": { \"action.play\": \"Spelen\" } }" ) );
        ASSERT_TRUE( folder.Write( "bad_syntax.json", "{ \"language\": \"fr\", \"strings\": { \"action.play\": " ) );
        ASSERT_TRUE( folder.Write( "bad_nolanguage.json", "{ \"strings\": { \"action.play\": \"Jouer\" } }" ) );
        ASSERT_TRUE( folder.Write( "bad_nostrings.json", "{ \"language\": \"es\" }" ) );
        ASSERT_TRUE( folder.Write( "readme.txt", "{ \"language\": \"it\", \"strings\": { \"action.play\": \"Gioca\" } }" ) );

        GUI::CLocalizedStrings strings;
        CStringsLog log( &strings );
        ASSERT_TRUE( strings.LoadFromVfs( folder.VfsPath( "nl.json" ) ) && 1 == log.textsChanged );
        ASSERT_TRUE( "Spelen" == strings.GetInLanguage( "nl", "action.play" ) );

        ASSERT_FALSE( strings.LoadFromVfs( folder.VfsPath( "missing.json" ) ) );
        ASSERT_FALSE( strings.LoadFromVfs( folder.VfsPath( "bad_syntax.json" ) ) );
        ASSERT_FALSE( strings.LoadFromVfs( folder.VfsPath( "bad_nolanguage.json" ) ) );
        ASSERT_FALSE( strings.LoadFromVfs( folder.VfsPath( "bad_nostrings.json" ) ) );
        ASSERT_TRUE( 1 == log.textsChanged );
        ASSERT_TRUE( 1 == strings.GetAvailableLanguages().size() );

        strings.ClearLoadedTexts();
        // the folder: only the .json files, in order of the names, the broken ones do not stop the others
        const UInt32 loaded = strings.LoadFolderFromVfs( folder.GetRoot() );
        ASSERT_TRUE( 3 == loaded );
        ASSERT_TRUE( 0 == strings.LoadFolderFromVfs( folder.GetRoot() + "/nothing-here" ) );
        const GUI::CLocalizedStrings::TStringVector languages = strings.GetAvailableLanguages();
        ASSERT_TRUE( 2 == languages.size() && "de" == languages[ 0 ] && "nl" == languages[ 1 ] );

        // de_more.json comes after de.json: its text replaces the earlier one, the others of both files are there
        ASSERT_TRUE( "Los" == strings.GetInLanguage( "de", "action.play" ) && "Anhalten" == strings.GetInLanguage( "de", "action.stop" ) );
        strings.SetLanguage( "de" );
        ASSERT_TRUE( "3 von 9" == strings.Format( "status.of", "3", "9" ) );
        // an empty text is a text
        ASSERT_TRUE( strings.HasText( "empty" ) && strings.Get( "empty" ).IsNULLOrEmpty() );

        // the file overrides a default of the module, also when the defaults come later
        GUI::CLocalizedStrings::TTextMap defaults;
        defaults[ "action.play" ] = "Play";
        defaults[ "action.repair" ] = "Repair";
        strings.RegisterDefaults( "de", defaults );
        ASSERT_TRUE( "Los" == strings.Get( "action.play" ) && "Repair" == strings.Get( "action.repair" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "LocalizedStrings: the module global holds one table; copies of its texts are not shared with another table" )
    try
    {
        GUI::CLocalizedStrings& global = GUI::CGuiGlobal::Instance()->GetLocalizedStrings();
        ASSERT_TRUE( &global == &GUI::CGuiGlobal::Instance()->GetLocalizedStrings() );
        const CORE::CString before = global.GetLanguage();
        CStringsLog log( &global );
        ASSERT_TRUE( global.SetLanguage( "zz" ) && 1 == log.languages.size() && "zz" == log.languages[ 0 ] );
        ASSERT_TRUE( global.SetLanguage( before ) && 2 == log.languages.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
