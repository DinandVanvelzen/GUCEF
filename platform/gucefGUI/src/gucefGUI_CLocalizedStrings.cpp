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

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <algorithm>

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_CDATANODE_H
#include "CDataNode.h"
#define GUCEF_CORE_CDATANODE_H
#endif /* GUCEF_CORE_CDATANODE_H ? */

#ifndef GUCEF_VFS_CVFSGLOBAL_H
#include "gucefVFS_CVfsGlobal.h"
#define GUCEF_VFS_CVFSGLOBAL_H
#endif /* GUCEF_VFS_CVFSGLOBAL_H ? */

#ifndef GUCEF_VFS_CVFS_H
#include "gucefVFS_CVFS.h"
#define GUCEF_VFS_CVFS_H
#endif /* GUCEF_VFS_CVFS_H ? */

#include "gucefGUI_CLocalizedStrings.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CLocalizedStrings::LanguageChangedEvent = "GUCEF::GUI::CLocalizedStrings::LanguageChangedEvent";
const CORE::CEvent CLocalizedStrings::TextsChangedEvent = "GUCEF::GUI::CLocalizedStrings::TextsChangedEvent";
const char* const CLocalizedStrings::DefaultLanguage = "en";
const UInt32 CLocalizedStrings::MaxStringsPerFile;

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CLocalizedStrings::RegisterEvents( void )
{GUCEF_TRACE;

    LanguageChangedEvent.Initialize();
    TextsChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CLocalizedStrings::CLocalizedStrings( void )
    : CORE::CNotifier()
    , m_language( DefaultLanguage )
    , m_fallbackLanguage( DefaultLanguage )
    , m_loaded()
    , m_defaults()
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CLocalizedStrings::~CLocalizedStrings()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CLocalizedStrings::NotifyLanguageChanged( void )
{GUCEF_TRACE;

    TLanguageChangedEventData data( m_language );
    NotifyObservers( LanguageChangedEvent, &data );
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::SetLanguage( const CORE::CString& languageCode )
{GUCEF_TRACE;

    if ( languageCode.IsNULLOrEmpty() )
        return false;
    if ( m_language == languageCode )
        return true;

    m_language = languageCode;
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: The language is now " << m_language );
    NotifyLanguageChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLocalizedStrings::GetLanguage( void ) const
{GUCEF_TRACE;

    return m_language;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::SetFallbackLanguage( const CORE::CString& languageCode )
{GUCEF_TRACE;

    if ( languageCode.IsNULLOrEmpty() )
        return false;
    if ( m_fallbackLanguage == languageCode )
        return true;

    m_fallbackLanguage = languageCode;
    NotifyLanguageChanged();
    return true;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
CLocalizedStrings::GetFallbackLanguage( void ) const
{GUCEF_TRACE;

    return m_fallbackLanguage;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::SetText( const CORE::CString& languageCode, const CORE::CString& key, const CORE::CString& text )
{GUCEF_TRACE;

    if ( languageCode.IsNULLOrEmpty() || key.IsNULLOrEmpty() )
        return false;

    m_loaded[ languageCode ][ key ] = text;
    NotifyObservers( TextsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::SetTable( const CORE::CString& languageCode, const TTextMap& table )
{GUCEF_TRACE;

    if ( languageCode.IsNULLOrEmpty() )
        return false;

    TTextMap& loaded = m_loaded[ languageCode ];
    loaded.clear();
    for ( TTextMap::const_iterator i = table.begin(); i != table.end(); ++i )
    {
        if ( !i->first.IsNULLOrEmpty() )
            loaded[ i->first ] = i->second;
    }
    NotifyObservers( TextsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::AddTable( const CORE::CString& languageCode, const TTextMap& table )
{GUCEF_TRACE;

    if ( languageCode.IsNULLOrEmpty() )
        return false;

    TTextMap& loaded = m_loaded[ languageCode ];
    for ( TTextMap::const_iterator i = table.begin(); i != table.end(); ++i )
    {
        if ( !i->first.IsNULLOrEmpty() )
            loaded[ i->first ] = i->second;
    }
    NotifyObservers( TextsChangedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::RegisterDefaults( const CORE::CString& languageCode, const TTextMap& table )
{GUCEF_TRACE;

    if ( languageCode.IsNULLOrEmpty() )
        return false;

    TTextMap& defaults = m_defaults[ languageCode ];
    for ( TTextMap::const_iterator i = table.begin(); i != table.end(); ++i )
    {
        if ( !i->first.IsNULLOrEmpty() )
            defaults[ i->first ] = i->second;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::HasDefaultText( const CORE::CString& languageCode, const CORE::CString& key ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindIn( m_defaults, languageCode, key );
}

/*-------------------------------------------------------------------------*/

void
CLocalizedStrings::ClearLoadedTexts( void )
{GUCEF_TRACE;

    m_loaded.clear();
    NotifyObservers( TextsChangedEvent );
}

/*-------------------------------------------------------------------------*/

const CORE::CString*
CLocalizedStrings::FindIn( const TLanguageMap& tables, const CORE::CString& languageCode, const CORE::CString& key )
{GUCEF_TRACE;

    TLanguageMap::const_iterator table = tables.find( languageCode );
    if ( table == tables.end() )
        return GUCEF_NULL;
    TTextMap::const_iterator text = table->second.find( key );
    if ( text == table->second.end() )
        return GUCEF_NULL;
    return &text->second;
}

/*-------------------------------------------------------------------------*/

const CORE::CString*
CLocalizedStrings::FindInLanguage( const CORE::CString& languageCode, const CORE::CString& key ) const
{GUCEF_TRACE;

    const CORE::CString* text = FindIn( m_loaded, languageCode, key );
    if ( GUCEF_NULL == text )
        text = FindIn( m_defaults, languageCode, key );
    return text;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalizedStrings::GetBaseLanguage( const CORE::CString& languageCode )
{GUCEF_TRACE;

    const UInt32 bytes = languageCode.ByteSize() > 0 ? languageCode.ByteSize() - 1 : 0;
    const char* code = languageCode.C_String();
    for ( UInt32 i=1; i<bytes; ++i )
    {
        if ( '-' == code[ i ] || '_' == code[ i ] )
        {
            CORE::CString base;
            base.Set( code, i );
            return base;
        }
    }
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

const CORE::CString*
CLocalizedStrings::Find( const CORE::CString& key ) const
{GUCEF_TRACE;

    if ( key.IsNULLOrEmpty() )
        return GUCEF_NULL;

    const CORE::CString* text = FindInLanguage( m_language, key );
    if ( GUCEF_NULL != text )
        return text;

    CORE::CString base = GetBaseLanguage( m_language );
    if ( !base.IsNULLOrEmpty() )
    {
        text = FindInLanguage( base, key );
        if ( GUCEF_NULL != text )
            return text;
    }

    text = FindInLanguage( m_fallbackLanguage, key );
    if ( GUCEF_NULL != text )
        return text;

    base = GetBaseLanguage( m_fallbackLanguage );
    if ( !base.IsNULLOrEmpty() )
        return FindInLanguage( base, key );
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::HasText( const CORE::CString& key ) const
{GUCEF_TRACE;

    return GUCEF_NULL != Find( key );
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::HasTextInLanguage( const CORE::CString& languageCode, const CORE::CString& key ) const
{GUCEF_TRACE;

    return GUCEF_NULL != FindInLanguage( languageCode, key );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalizedStrings::Get( const CORE::CString& key ) const
{GUCEF_TRACE;

    const CORE::CString* text = Find( key );
    if ( GUCEF_NULL != text )
        return *text;
    return key;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalizedStrings::GetInLanguage( const CORE::CString& languageCode, const CORE::CString& key ) const
{GUCEF_TRACE;

    const CORE::CString* text = FindInLanguage( languageCode, key );
    if ( GUCEF_NULL != text )
        return *text;
    return CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalizedStrings::Format( const CORE::CString& key       ,
                           const CORE::CString& argument0 ,
                           const CORE::CString& argument1 ,
                           const CORE::CString& argument2 ,
                           const CORE::CString& argument3 ) const
{GUCEF_TRACE;

    return FormatPattern( Get( key ), argument0, argument1, argument2, argument3 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CLocalizedStrings::FormatPattern( const CORE::CString& pattern   ,
                                  const CORE::CString& argument0 ,
                                  const CORE::CString& argument1 ,
                                  const CORE::CString& argument2 ,
                                  const CORE::CString& argument3 )
{GUCEF_TRACE;

    const CORE::CString* arguments[ 4 ] = { &argument0, &argument1, &argument2, &argument3 };

    const UInt32 bytes = pattern.ByteSize() > 0 ? pattern.ByteSize() - 1 : 0;
    const char* text = pattern.C_String();
    CORE::CString result;
    UInt32 runStart = 0;
    UInt32 i = 0;
    while ( i < bytes )
    {
        if ( '{' == text[ i ] && i + 2 < bytes && text[ i + 1 ] >= '0' && text[ i + 1 ] <= '3' && '}' == text[ i + 2 ] )
        {
            if ( i > runStart )
                result.Append( text + runStart, i - runStart );
            result += *arguments[ text[ i + 1 ] - '0' ];
            i += 3;
            runStart = i;
        }
        else
        {
            ++i;
        }
    }
    if ( bytes > runStart )
        result.Append( text + runStart, bytes - runStart );
    return result;
}

/*-------------------------------------------------------------------------*/

CLocalizedStrings::TStringVector
CLocalizedStrings::GetAvailableLanguages( void ) const
{GUCEF_TRACE;

    TStringVector languages;
    for ( TLanguageMap::const_iterator i = m_loaded.begin(); i != m_loaded.end(); ++i )
    {
        if ( !i->second.empty() )
            languages.push_back( i->first );
    }
    for ( TLanguageMap::const_iterator i = m_defaults.begin(); i != m_defaults.end(); ++i )
    {
        if ( !i->second.empty() && std::find( languages.begin(), languages.end(), i->first ) == languages.end() )
            languages.push_back( i->first );
    }
    std::sort( languages.begin(), languages.end() );
    return languages;
}

/*-------------------------------------------------------------------------*/

UInt32
CLocalizedStrings::GetTextCount( const CORE::CString& languageCode ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    TLanguageMap::const_iterator loaded = m_loaded.find( languageCode );
    if ( loaded != m_loaded.end() )
        count = (UInt32) loaded->second.size();

    TLanguageMap::const_iterator defaults = m_defaults.find( languageCode );
    if ( defaults != m_defaults.end() )
    {
        for ( TTextMap::const_iterator i = defaults->second.begin(); i != defaults->second.end(); ++i )
        {
            if ( loaded == m_loaded.end() || loaded->second.find( i->first ) == loaded->second.end() )
                ++count;
        }
    }
    return count;
}

/*-------------------------------------------------------------------------*/

bool
CLocalizedStrings::LoadFromVfs( const CORE::CString& vfsPath )
{GUCEF_TRACE;

    CORE::CDataNode tree;
    if ( !VFS::CVfsGlobal::Instance()->GetVfs().LoadFile( tree, vfsPath, "json" ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: The file " << vfsPath << " cannot be read as JSON" );
        return false;
    }

    const CORE::CString language = tree.GetAttributeValueOrChildValueByName( "language" ).AsString();
    if ( language.IsNULLOrEmpty() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: The file " << vfsPath << " names no language" );
        return false;
    }

    const CORE::CDataNode* strings = tree.FindChild( "strings" );
    if ( GUCEF_NULL == strings )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: The file " << vfsPath << " has no \"strings\" object" );
        return false;
    }
    if ( strings->GetNrOfDirectChildNodes() + (UInt32) std::distance( strings->AttributeBegin(), strings->AttributeEnd() ) > MaxStringsPerFile )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: The file " << vfsPath << " has more than " << MaxStringsPerFile << " strings and is refused" );
        return false;
    }

    // the members of the object: the data tree of the JSON codec has the members with a plain value as attributes of the node
    TTextMap table;
    for ( CORE::CDataNode::TAttributeMap::const_iterator a = strings->AttributeBegin(); a != strings->AttributeEnd(); ++a )
    {
        if ( !a->first.IsNULLOrEmpty() )
            table[ a->first ] = a->second.AsString();
    }
    CORE::CDataNode::const_iterator i = strings->ConstBegin();
    while ( i != strings->ConstEnd() )
    {
        const CORE::CDataNode* entry = (*i);
        ++i;
        if ( !entry->GetName().IsNULLOrEmpty() )
            table[ entry->GetName() ] = entry->GetValue().AsString();
    }

    AddTable( language, table );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: " << (UInt32) table.size() << " texts of the language " << language << " read from " << vfsPath );
    return true;
}

/*-------------------------------------------------------------------------*/

UInt32
CLocalizedStrings::LoadFolderFromVfs( const CORE::CString& vfsFolder )
{GUCEF_TRACE;

    VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
    if ( !vfs.DirExists( vfsFolder ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "LocalizedStrings: The folder " << vfsFolder << " does not exist" );
        return 0;
    }

    VFS::CVFS::TStringVector names;
    vfs.GetFileList( names, vfsFolder, false, false, CORE::CString::Empty );
    std::sort( names.begin(), names.end() );

    const UInt32 folderBytes = vfsFolder.ByteSize() > 0 ? vfsFolder.ByteSize() - 1 : 0;
    const bool endsWithSlash = folderBytes > 0 && '/' == vfsFolder.C_String()[ folderBytes - 1 ];

    UInt32 loaded = 0;
    for ( UInt32 i=0; i<(UInt32) names.size(); ++i )
    {
        const CORE::CString& name = names[ i ];
        if ( CORE::ExtractFileExtention( name ).Lowercase() != "json" )
            continue;

        const CORE::CString path = endsWithSlash ? vfsFolder + name : vfsFolder + "/" + name;
        if ( LoadFromVfs( path ) )
            ++loaded;
    }
    return loaded;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
