/*
 *  assetpluginGODOT: the declarations of a GDScript class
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

#include "assetpluginGODOT_CGodotScriptTypeReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace GODOT {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

CORE::CString
TrimBoth( const CORE::CString& text )
{GUCEF_TRACE;

    return text.Trim( true ).Trim( false );
}

/*-------------------------------------------------------------------------*/

/** The characters behind the first ones, empty when there are no more */
CORE::CString
Behind( const CORE::CString& text, const UInt32 count )
{GUCEF_TRACE;

    return count >= text.Length() ? CORE::CString::Empty : text.SubstrFromRange( count, text.Length() );
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
CGodotScriptTypeReader::SplitLines( const CORE::CString& text, CORE::CString::StringVector& lines )
{GUCEF_TRACE;

    const char* begin = text.C_String();
    while ( 0 != *begin )
    {
        const char* end = begin;
        while ( 0 != *end && '\n' != *end )
            ++end;
        const char* last = end;
        if ( last > begin && '\r' == last[ -1 ] )
            --last;
        lines.push_back( last > begin ? CORE::CString( begin, (UInt32) ( last - begin ) ) : CORE::CString::Empty );
        begin = 0 == *end ? end : end + 1;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGodotScriptTypeReader::StripComment( const CORE::CString& line, CORE::CString& documentation )
{GUCEF_TRACE;

    const char* begin = line.C_String();
    char quote = 0;
    for ( const char* c = begin; 0 != *c; ++c )
    {
        if ( 0 != quote )
        {
            if ( '\\' == *c && 0 != c[ 1 ] )
                ++c;
            else if ( *c == quote )
                quote = 0;
        }
        else if ( '"' == *c || '\'' == *c )
            quote = *c;
        else if ( '#' == *c )
        {
            if ( '#' == c[ 1 ] )
                documentation = TrimBoth( CORE::CString( c + 2 ) );
            return c == begin ? CORE::CString::Empty : CORE::CString( begin, (UInt32) ( c - begin ) );
        }
    }
    return line;
}

/*-------------------------------------------------------------------------*/

void
CGodotScriptTypeReader::SplitArguments( const CORE::CString& text, CORE::CString::StringVector& arguments )
{GUCEF_TRACE;

    const char* begin = text.C_String();
    const char* start = begin;
    char quote = 0;
    UInt32 depth = 0;
    for ( const char* c = begin; ; ++c )
    {
        if ( 0 == *c || ( 0 == quote && 0 == depth && ',' == *c ) )
        {
            if ( c > start )
                arguments.push_back( TrimBoth( CORE::CString( start, (UInt32) ( c - start ) ) ) );
            if ( 0 == *c )
                return;
            start = c + 1;
        }
        else if ( 0 != quote )
        {
            if ( '\\' == *c && 0 != c[ 1 ] )
                ++c;
            else if ( *c == quote )
                quote = 0;
        }
        else if ( '"' == *c || '\'' == *c )
            quote = *c;
        else if ( '(' == *c || '[' == *c || '{' == *c )
            ++depth;
        else if ( ( ')' == *c || ']' == *c || '}' == *c ) && depth > 0 )
            --depth;
    }
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGodotScriptTypeReader::GetWord( const CORE::CString& text )
{GUCEF_TRACE;

    const char* begin = text.C_String();
    const char* c = begin;
    while ( ( *c >= 'a' && *c <= 'z' ) || ( *c >= 'A' && *c <= 'Z' ) || ( *c >= '0' && *c <= '9' ) || '_' == *c || '.' == *c || 0 != ( *c & 0x80 ) )
        ++c;
    return c == begin ? CORE::CString::Empty : CORE::CString( begin, (UInt32) ( c - begin ) );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGodotScriptTypeReader::GetLiteral( const CORE::CString& text )
{GUCEF_TRACE;

    CORE::CString value = TrimBoth( text );
    // a name and a node path are quoted texts with a prefix
    if ( value.StartsWith( "&\"" ) || value.StartsWith( "^\"" ) )
        value = Behind( value, 1 );
    if ( value.Length() >= 2 && ( ( value.StartsWith( "\"" ) && value.EndsWith( "\"" ) ) || ( value.StartsWith( "'" ) && value.EndsWith( "'" ) ) ) )
        return 2 == value.Length() ? CORE::CString::Empty : value.SubstrFromRange( 1, value.Length() - 1 );
    return "null" == value ? CORE::CString::Empty : value;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CGodotScriptTypeReader::GetValueType( const CORE::CString& typeName )
{GUCEF_TRACE;

    if ( "float" == typeName || "BBFloat" == typeName )
        return "float";
    if ( "int" == typeName || "BBInt" == typeName )
        return "int";
    if ( "bool" == typeName || "BBBool" == typeName )
        return "bool";
    if ( "String" == typeName || "StringName" == typeName || "NodePath" == typeName || "BBString" == typeName || "BBStringName" == typeName || "BBNode" == typeName )
        return "text";
    if ( typeName.StartsWith( "Vector" ) || typeName.StartsWith( "BBVector" ) )
        return "vector";
    return "object";
}

/*-------------------------------------------------------------------------*/

void
CGodotScriptTypeReader::ReadChoices( const CORE::CString& declaration, TChoiceMap& choices )
{GUCEF_TRACE;

    // enum Name { FIRST, SECOND = 4 }
    const Int32 open = declaration.HasChar( '{', true ), close = declaration.HasChar( '}', false );
    const CORE::CString name = GetWord( TrimBoth( Behind( declaration, 4 ) ) );
    if ( name.IsNULLOrEmpty() || open < 0 || close <= open + 1 )
        return;
    CORE::CString::StringVector values;
    SplitArguments( declaration.SubstrFromRange( (UInt32) open + 1, (UInt32) close ), values );
    for ( size_t v=0; v<values.size(); ++v )
    {
        const CORE::CString value = GetWord( values[ v ] );
        if ( value.IsNULLOrEmpty() )
            continue;
        const Int32 assignment = values[ v ].HasChar( '=', true );
        choices[ name ].first.push_back( value );
        choices[ name ].second.push_back( assignment < 0 ? CORE::CString::Empty : TrimBoth( Behind( values[ v ], (UInt32) assignment + 1 ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CGodotScriptTypeReader::ReadVariable( const CORE::CString& declaration, const CORE::CString& documentation, const TChoiceMap& choices, BEHAVETREE::CBehaveTypeDescriptor& type )
{GUCEF_TRACE;

    // @export_range( 0.0, 10.0 ) var name: Type = value
    const Int32 keyword = declaration.HasSubstr( "var ", true );
    if ( keyword < 0 )
        return;
    const CORE::CString annotation = keyword > 0 ? TrimBoth( declaration.SubstrFromRange( 0, (UInt32) keyword ) ) : CORE::CString::Empty;
    CORE::CString rest = TrimBoth( Behind( declaration, (UInt32) keyword + 4 ) );
    const CORE::CString name = GetWord( rest );
    if ( name.IsNULLOrEmpty() )
        return;
    rest = TrimBoth( Behind( rest, name.Length() ) );
    // the colon at the end starts the accessors
    if ( rest.EndsWith( ":" ) )
        rest = rest.Length() > 1 ? TrimBoth( rest.SubstrFromRange( 0, rest.Length() - 1 ) ) : CORE::CString::Empty;
    CORE::CString typeName, value;
    const Int32 assignment = rest.HasChar( '=', true );
    if ( assignment >= 0 )
        value = TrimBoth( Behind( rest, (UInt32) assignment + 1 ) );
    CORE::CString typePart = assignment > 0 ? rest.SubstrFromRange( 0, (UInt32) assignment ) : ( 0 == assignment ? CORE::CString::Empty : rest );
    if ( typePart.StartsWith( ":" ) )
        typeName = TrimBoth( Behind( typePart, 1 ) );
    if ( typeName.IsNULLOrEmpty() )
    {
        // the type is that of the value
        const char first = value.IsNULLOrEmpty() ? 0 : *value.C_String();
        if ( "true" == value || "false" == value )
            typeName = "bool";
        else if ( '"' == first || '\'' == first )
            typeName = "String";
        else if ( '&' == first )
            typeName = "StringName";
        else if ( ( first >= '0' && first <= '9' ) || '-' == first || '.' == first )
            typeName = value.HasChar( '.', true ) >= 0 ? "float" : "int";
        else if ( value.HasChar( '(', true ) > 0 )
            typeName = GetWord( value );
    }

    BEHAVETREE::CBehavePropertyDescriptor property;
    property.SetName( name );
    property.SetSourceType( typeName );
    property.SetHelp( documentation );
    property.SetDefaultValue( GetLiteral( value ) );
    property.SetValueType( GetValueType( typeName ) );
    // by convention the name of a variable that holds the name of a blackboard variable
    if ( ( "StringName" == typeName || "String" == typeName ) && name.EndsWith( "_var" ) )
        property.SetValueType( "key" );

    CORE::CString::StringVector arguments;
    const Int32 open = annotation.HasChar( '(', true ), close = annotation.HasChar( ')', false );
    if ( open > 0 && close > open + 1 )
        SplitArguments( annotation.SubstrFromRange( (UInt32) open + 1, (UInt32) close ), arguments );
    if ( annotation.StartsWith( "@export_range" ) && arguments.size() >= 2 )
    {
        property.SetMinimum( arguments[ 0 ] );
        property.SetMaximum( arguments[ 1 ] );
        for ( size_t i=2; i<arguments.size(); ++i )
        {
            const CORE::CString hint = GetLiteral( arguments[ i ] );
            if ( hint.StartsWith( "suffix:" ) )
                property.SetUnit( Behind( hint, 7 ) );
            else if ( "or_greater" == hint )
                property.SetMaximum( CORE::CString::Empty );
            else if ( "or_less" == hint )
                property.SetMinimum( CORE::CString::Empty );
        }
    }
    BEHAVETREE::CBehavePropertyDescriptor::TStringVector values, assignedValues;
    const bool isNumbered = "int" == typeName;
    if ( annotation.StartsWith( "@export_enum" ) )
        for ( size_t i=0; i<arguments.size(); ++i )
        {
            // "Name" or "Name:4", a text variable holds the name itself
            const CORE::CString choice = GetLiteral( arguments[ i ] );
            const Int32 colon = isNumbered ? choice.HasChar( ':', false ) : -1;
            values.push_back( colon > 0 ? choice.SubstrFromRange( 0, (UInt32) colon ) : choice );
            if ( isNumbered )
                assignedValues.push_back( colon > 0 ? Behind( choice, (UInt32) colon + 1 ) : CORE::CString::Empty );
        }
    const TChoiceMap::const_iterator named = choices.find( typeName );
    if ( named != choices.end() )
    {
        values = (*named).second.first;
        assignedValues = (*named).second.second;
    }
    if ( !values.empty() )
    {
        // "Name.FIRST"
        const Int32 dot = property.GetDefaultValue().HasChar( '.', false );
        if ( dot > 0 )
            property.SetDefaultValue( Behind( property.GetDefaultValue(), (UInt32) dot + 1 ) );
        property.SetEnumeration( values, assignedValues );
    }
    type.SetProperty( property );
}

/*-------------------------------------------------------------------------*/

void
CGodotScriptTypeReader::Read( const CORE::CString& text, BEHAVETREE::CBehaveTypeDescriptor& type, CORE::CString& baseClass )
{GUCEF_TRACE;

    baseClass.Clear();
    CORE::CString::StringVector lines;
    SplitLines( text, lines );

    // a variable can use an enumeration that is declared behind it
    TChoiceMap choices;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        if ( !lines[ l ].StartsWith( "enum " ) )
            continue;
        CORE::CString unused;
        CORE::CString declaration = StripComment( lines[ l ], unused );
        while ( declaration.HasChar( '}', true ) < 0 && l+1 < lines.size() )
            declaration += " " + StripComment( lines[ ++l ], unused );
        ReadChoices( declaration, choices );
    }

    CORE::CString documentation, annotation;
    bool hasMember = false;
    for ( size_t l=0; l<lines.size(); ++l )
    {
        const CORE::CString& line = lines[ l ];
        if ( line.StartsWith( "##" ) )
        {
            const CORE::CString words = TrimBoth( Behind( line, 2 ) );
            if ( !documentation.IsNULLOrEmpty() && !words.IsNULLOrEmpty() )
                documentation += " ";
            documentation += words;
            continue;
        }
        CORE::CString inlineText;
        const CORE::CString code = TrimBoth( StripComment( line, inlineText ) );
        const bool isIndented = line.StartsWith( " " ) || line.StartsWith( "\t" );
        const bool isClassLine = !isIndented && ( code.StartsWith( "class_name " ) || code.StartsWith( "extends " ) );
        const bool isMember = !isIndented && !isClassLine && !code.IsNULLOrEmpty() && !( code.StartsWith( "@tool" ) || code.StartsWith( "@icon" ) );
        if ( !isMember )
        {
            // a comment that no member follows is that of the class
            if ( !isIndented && !hasMember && type.GetHelp().IsNULLOrEmpty() )
                type.SetHelp( documentation );
            if ( code.IsNULLOrEmpty() || isClassLine )
                documentation.Clear();
        }
        if ( isClassLine )
        {
            if ( code.StartsWith( "class_name " ) )
            {
                const CORE::CString name = GetWord( TrimBoth( Behind( code, 11 ) ) );
                type.SetClassName( name );
                type.SetTitle( name );
            }
            const Int32 extends = code.HasSubstr( "extends ", true );
            if ( extends >= 0 )
            {
                const CORE::CString base = TrimBoth( Behind( code, (UInt32) extends + 8 ) );
                baseClass = base.StartsWith( "\"" ) ? GetLiteral( base ) : GetWord( base );
            }
            continue;
        }
        if ( !isMember )
            continue;

        const CORE::CString declaration = annotation.IsNULLOrEmpty() ? code : annotation + " " + code;
        const bool isGroup = code.StartsWith( "@export_category" ) || code.StartsWith( "@export_group" ) || code.StartsWith( "@export_subgroup" );
        hasMember = true;
        if ( code.StartsWith( "@export" ) && !isGroup && code.HasSubstr( "var ", true ) < 0 )
        {
            // the variable is on the next line
            annotation = declaration;
            continue;
        }
        if ( declaration.StartsWith( "@export" ) && !isGroup )
            ReadVariable( declaration, documentation.IsNULLOrEmpty() ? inlineText : documentation, choices, type );
        annotation.Clear();
        documentation.Clear();
    }
    if ( !hasMember && type.GetHelp().IsNULLOrEmpty() )
        type.SetHelp( documentation );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace GODOT */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
