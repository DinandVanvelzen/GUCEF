/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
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

#ifndef GUCEF_GUI_CLOCALIZEDSTRINGS_H
#define GUCEF_GUI_CLOCALIZEDSTRINGS_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_CNOTIFIER_H
#include "CNotifier.h"
#define GUCEF_CORE_CNOTIFIER_H
#endif /* GUCEF_CORE_CNOTIFIER_H ? */

#ifndef GUCEF_CORE_CTCLONEABLEOBJ_H
#include "CTCloneableObj.h"
#define GUCEF_CORE_CTCLONEABLEOBJ_H
#endif /* GUCEF_CORE_CTCLONEABLEOBJ_H ? */

#ifndef GUCEF_GUI_MACROS_H
#include "gucefGUI_macros.h"
#define GUCEF_GUI_MACROS_H
#endif /* GUCEF_GUI_MACROS_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/**
 *  The texts an application shows, by key and by language, with a fallback language: the localisation mechanism of
 *  gucefGUI. A form or an application asks Get( "action.play" ) and gets the text of the language of the player.
 *
 *  Languages are codes such as "en", "de" or "pt-BR". A lookup tries, in this order: the current language, its base
 *  language (the part before the '-': "pt" for "pt-BR"), the fallback language, its base language, and when the key is in
 *  none of these Get() returns the key itself, so a missing translation is visible and never an empty button. Find()
 *  says NULL instead.
 *
 *  Two layers per language, so that the order in which things are loaded does not matter:
 *    - the loaded texts (a table or a file given by the application: SetText(), SetTable(), AddTable(), LoadFromVfs()),
 *    - the default texts of the modules that ship their own (RegisterDefaults()).
 *  A loaded text always wins over a default text of the same language, whichever came first, so a file can translate or
 *  override the defaults of a module.
 *
 *  A text can have the places {0} to {3} that Format() fills in.
 *
 *  A file is JSON, one language per file: { "language": "de", "strings": { "action.play": "Spielen", ... } }
 *  and is read through the VFS with the data tree codec of the extension (the JSON codec plugin is loaded by the application).
 *
 *  Events: LanguageChangedEvent when the current or the fallback language changes (the data is the new current language),
 *  TextsChangedEvent when loaded texts were added or replaced, for forms that show texts and have to show them again.
 *
 *  For the thread of the GUI: not locked. The instance of the application is CGuiGlobal::GetLocalizedStrings().
 */
class GUCEF_GUI_PUBLIC_CPP CLocalizedStrings : public CORE::CNotifier
{
    public:

    static const CORE::CEvent LanguageChangedEvent;     /**< TLanguageChangedEventData: the language code that is current now */
    static const CORE::CEvent TextsChangedEvent;        /**< no data */

    static void RegisterEvents( void );

    typedef CORE::CTCloneableObj< CORE::CString >           TLanguageChangedEventData;
    typedef GUCEF::map< CORE::CString, CORE::CString >      TTextMap;
    typedef GUCEF::vector< CORE::CString >                  TStringVector;

    /** The language that is current and the fallback of a new table of strings */
    static const char* const DefaultLanguage;

    /** The most that a file is allowed to hold, in strings: more is refused as malformed */
    static const UInt32 MaxStringsPerFile = 100000;

    CLocalizedStrings( void );

    virtual ~CLocalizedStrings();

    /**
     *  Makes the language current; a language that has no texts is accepted and its lookups go to the fallback.
     *  Raises LanguageChangedEvent when it differs from the current one.
     *  @return false for an empty code
     */
    bool SetLanguage( const CORE::CString& languageCode );

    const CORE::CString& GetLanguage( void ) const;

    /** The language that answers for a text the current language does not have (default "en"); raises LanguageChangedEvent when it changes; false for an empty code */
    bool SetFallbackLanguage( const CORE::CString& languageCode );

    const CORE::CString& GetFallbackLanguage( void ) const;

    /** One loaded text of a language, replacing the one it had; false for an empty language or key */
    bool SetText( const CORE::CString& languageCode, const CORE::CString& key, const CORE::CString& text );

    /** Replaces all loaded texts of the language by the table; false for an empty language */
    bool SetTable( const CORE::CString& languageCode, const TTextMap& table );

    /** Adds the texts of the table to the loaded texts of the language, replacing those it already had; false for an empty language */
    bool AddTable( const CORE::CString& languageCode, const TTextMap& table );

    /**
     *  The default texts of a module for a language (the table of its own English texts). It never replaces a text that
     *  was loaded, whichever came first, and replaces a default of the same language that was registered before. Does not raise TextsChangedEvent.
     *  @return false for an empty language
     */
    bool RegisterDefaults( const CORE::CString& languageCode, const TTextMap& table );

    /** Whether the language has a default text for the key */
    bool HasDefaultText( const CORE::CString& languageCode, const CORE::CString& key ) const;

    /** Drops every loaded text of every language; the default texts stay */
    void ClearLoadedTexts( void );

    /** Whether the key has a text in the current language, its base language, the fallback language or its base language */
    bool HasText( const CORE::CString& key ) const;

    /** Whether the key has a text in exactly this language (loaded or default) */
    bool HasTextInLanguage( const CORE::CString& languageCode, const CORE::CString& key ) const;

    /** The text of the key as the lookup order says; NULL when there is none. The pointer is valid until the texts are changed */
    const CORE::CString* Find( const CORE::CString& key ) const;

    /** The text of the key as the lookup order says; the key itself when there is none */
    CORE::CString Get( const CORE::CString& key ) const;

    /** The text of the key in exactly this language (loaded, else default), without any fallback; empty when it has none */
    CORE::CString GetInLanguage( const CORE::CString& languageCode, const CORE::CString& key ) const;

    /** The text of the key with {0} to {3} replaced by the arguments */
    CORE::CString Format( const CORE::CString& key                                 ,
                          const CORE::CString& argument0 = CORE::CString::Empty    ,
                          const CORE::CString& argument1 = CORE::CString::Empty    ,
                          const CORE::CString& argument2 = CORE::CString::Empty    ,
                          const CORE::CString& argument3 = CORE::CString::Empty    ) const;

    /** A pattern with {0} to {3} replaced by the arguments in one pass: an argument that holds "{1}" is not replaced again; other braces stay */
    static CORE::CString FormatPattern( const CORE::CString& pattern                          ,
                                        const CORE::CString& argument0 = CORE::CString::Empty ,
                                        const CORE::CString& argument1 = CORE::CString::Empty ,
                                        const CORE::CString& argument2 = CORE::CString::Empty ,
                                        const CORE::CString& argument3 = CORE::CString::Empty );

    /** The codes of the languages that have texts, loaded or default, in order of the codes */
    TStringVector GetAvailableLanguages( void ) const;

    /** The number of texts of the language, loaded and default without counting a key twice */
    UInt32 GetTextCount( const CORE::CString& languageCode ) const;

    /**
     *  Adds the texts of the file to the loaded texts of its language. A file that cannot be read, is not a table of
     *  strings or has no language is logged and refused, and changes nothing.
     *  @param vfsPath the path in the VFS of a JSON file
     *  @return true when the file was read
     */
    bool LoadFromVfs( const CORE::CString& vfsPath );

    /**
     *  LoadFromVfs() for every .json file of a folder of the VFS (the files in order of their names, no sub folders).
     *  A file that is refused does not stop the others.
     *  @return the number of files that were loaded
     */
    UInt32 LoadFolderFromVfs( const CORE::CString& vfsFolder );

    private:

    CLocalizedStrings( const CLocalizedStrings& src );
    CLocalizedStrings& operator=( const CLocalizedStrings& src );

    typedef GUCEF::map< CORE::CString, TTextMap > TLanguageMap;

    static const CORE::CString* FindIn( const TLanguageMap& tables, const CORE::CString& languageCode, const CORE::CString& key );

    const CORE::CString* FindInLanguage( const CORE::CString& languageCode, const CORE::CString& key ) const;

    /** The code before the '-' or '_' of a code that has one; empty when there is none */
    static CORE::CString GetBaseLanguage( const CORE::CString& languageCode );

    void NotifyLanguageChanged( void );

    private:

    CORE::CString m_language;
    CORE::CString m_fallbackLanguage;
    TLanguageMap m_loaded;
    TLanguageMap m_defaults;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CLOCALIZEDSTRINGS_H ? */
