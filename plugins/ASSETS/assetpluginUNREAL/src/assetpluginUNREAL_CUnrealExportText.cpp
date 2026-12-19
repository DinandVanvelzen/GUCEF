/*
 *  assetpluginUNREAL: Parser of the text form in which the engine exports property values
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

#ifndef GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#include "assetpluginUNREAL_CUnrealExportText.h"
#define GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H
#endif /* GUCEF_ASSETPLUGIN_UNREAL_CUNREALEXPORTTEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNREAL {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The cursor of the parser over the bytes of the text */
struct SCursor
{
    const char* text;
    UInt32 size;
    UInt32 at;

    SCursor( const char* bytes, UInt32 byteCount ) : text( bytes ), size( byteCount ), at( 0 ) {}

    bool IsAtEnd( void ) const { return at >= size; }
    char Peek( void ) const { return at < size ? text[ at ] : '\0'; }
    void SkipSpace( void ) { while ( at < size && ( ' ' == text[ at ] || '\t' == text[ at ] || '\r' == text[ at ] || '\n' == text[ at ] ) ) ++at; }
};

/*-------------------------------------------------------------------------*/

/** A word: everything up to a separator; a quote inside the word (an object path in quotes) is kept with its content */
CORE::CString
ReadWord( SCursor& cursor )
{GUCEF_TRACE;

    const UInt32 start = cursor.at;
    while ( !cursor.IsAtEnd() )
    {
        const char c = cursor.Peek();
        if ( ',' == c || ')' == c || '=' == c )
            break;
        if ( '\'' == c )
        {
            // Class'/Game/Path.Object': the content is part of the word
            ++cursor.at;
            while ( !cursor.IsAtEnd() && '\'' != cursor.Peek() )
                ++cursor.at;
            if ( !cursor.IsAtEnd() )
                ++cursor.at;
            continue;
        }
        ++cursor.at;
    }
    UInt32 end = cursor.at;
    while ( end > start && ( ' ' == cursor.text[ end - 1 ] || '\t' == cursor.text[ end - 1 ] || '\r' == cursor.text[ end - 1 ] || '\n' == cursor.text[ end - 1 ] ) )
        --end;
    return end > start ? CORE::CString( cursor.text + start, end - start ) : CORE::CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool ParseValue( SCursor& cursor, CORE::CDataNode& node, UInt32 depth );

/*-------------------------------------------------------------------------*/

/** A quoted string with the escapes \" and \\ resolved */
bool
ReadQuoted( SCursor& cursor, CORE::CString& text )
{GUCEF_TRACE;

    ++cursor.at;        // the opening quote
    CORE::CString result;
    UInt32 runStart = cursor.at;
    while ( !cursor.IsAtEnd() )
    {
        const char c = cursor.Peek();
        if ( '"' == c )
        {
            if ( cursor.at > runStart )
                result += CORE::CString( cursor.text + runStart, cursor.at - runStart );
            ++cursor.at;
            text = result;
            return true;
        }
        if ( '\\' == c && cursor.at + 1 < cursor.size )
        {
            if ( cursor.at > runStart )
                result += CORE::CString( cursor.text + runStart, cursor.at - runStart );
            result += CORE::CString( cursor.text + cursor.at + 1, 1 );
            cursor.at += 2;
            runStart = cursor.at;
            continue;
        }
        ++cursor.at;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
ParseList( SCursor& cursor, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    if ( depth > CUnrealExportText::MaxDepth )
        return false;
    ++cursor.at;        // the opening parenthesis
    node.SetAttribute( "list", true );
    cursor.SkipSpace();
    if ( ')' == cursor.Peek() )
    {
        ++cursor.at;
        return true;
    }
    while ( true )
    {
        cursor.SkipSpace();
        if ( cursor.IsAtEnd() )
            return false;

        // a member is "Name=Value" or a value; a word followed by '=' is a name
        const UInt32 memberStart = cursor.at;
        CORE::CString name;
        bool named = false;
        if ( '"' != cursor.Peek() && '(' != cursor.Peek() )
        {
            const CORE::CString word = ReadWord( cursor );
            cursor.SkipSpace();
            if ( '=' == cursor.Peek() )
            {
                ++cursor.at;
                name = word;
                named = true;
            }
            else
                cursor.at = memberStart;
        }
        CORE::CDataNode* member = node.AddChild( name, GUCEF_DATATYPE_OBJECT );
        if ( GUCEF_NULL == member )
            return false;
        if ( !named )
            member->SetAttribute( "positional", true );
        cursor.SkipSpace();
        if ( !ParseValue( cursor, *member, depth + 1 ) )
            return false;
        cursor.SkipSpace();
        const char c = cursor.Peek();
        if ( ',' == c )
        {
            ++cursor.at;
            continue;
        }
        if ( ')' == c )
        {
            ++cursor.at;
            return true;
        }
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
ParseValue( SCursor& cursor, CORE::CDataNode& node, UInt32 depth )
{GUCEF_TRACE;

    const char c = cursor.Peek();
    if ( '(' == c )
        return ParseList( cursor, node, depth );
    if ( '"' == c )
    {
        CORE::CString text;
        if ( !ReadQuoted( cursor, text ) )
            return false;
        node.SetValue( CORE::CVariant( text ) );
        node.SetAttribute( "quoted", true );
        return true;
    }
    node.SetValue( CORE::CVariant( ReadWord( cursor ) ) );
    return true;
}

}

/*-------------------------------------------------------------------------*/

bool
CUnrealExportText::Parse( const CORE::CString& text, CORE::CDataNode& root )
{GUCEF_TRACE;

    root = CORE::CDataNode( "value", GUCEF_DATATYPE_OBJECT );
    const UInt32 byteSize = text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
    SCursor cursor( text.C_String(), byteSize );
    cursor.SkipSpace();
    if ( cursor.IsAtEnd() )
        return false;
    if ( !ParseValue( cursor, root, 0 ) )
    {
        root = CORE::CDataNode( "value", GUCEF_DATATYPE_OBJECT );
        return false;
    }
    cursor.SkipSpace();
    if ( !cursor.IsAtEnd() )
    {
        root = CORE::CDataNode( "value", GUCEF_DATATYPE_OBJECT );
        return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnrealExportText::StripObjectPrefix( const CORE::CString& text )
{GUCEF_TRACE;

    const Int32 quote = text.HasChar( '\'', true );
    if ( quote < 0 || !text.EndsWith( "'" ) || text.Length() < (UInt32) quote + 2 )
        return text;
    return text.SubstrFromRange( (UInt32) quote + 1, text.Length() - 1 );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace UNREAL */
}; /* namespace ASSETPLUGIN */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
