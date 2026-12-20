/*
 *  assetpluginUNITY: reads the properties of behavior tree nodes from C# scripts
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

#include "assetpluginUNITY_CUnityScriptTypeReader.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETPLUGIN {
namespace UNITY {

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/*-------------------------------------------------------------------------*/

bool
IsOneOf( const CORE::CString& text, const char* const* words )
{GUCEF_TRACE;

    for ( ; GUCEF_NULL != *words; ++words )
        if ( text == *words )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
IsNameByte( const char c )
{
    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' ) || ( c >= '0' && c <= '9' ) || '_' == c || 0 != ( c & 0x80 );
}

/*-------------------------------------------------------------------------*/

/** The last part of a name with dots */
CORE::CString
LastName( const CORE::CString& name )
{GUCEF_TRACE;

    const CORE::CString::StringVector parts = name.ParseElements( '.', false );
    return parts.empty() ? name : parts.back();
}

} /* anonymous namespace */

/*-------------------------------------------------------------------------*/

void
CUnityScriptTypeReader::Tokenize( const CORE::CString& text, TTokenVector& tokens )
{GUCEF_TRACE;

    // a text literal is one token that starts with a quote and holds the text itself, a name keeps its dots
    tokens.clear();
    const char* c = text.C_String();
    while ( 0 != *c )
    {
        if ( '/' == c[ 0 ] && '/' == c[ 1 ] )
        {
            while ( 0 != *c && '\n' != *c )
                ++c;
        }
        else if ( '/' == c[ 0 ] && '*' == c[ 1 ] )
        {
            c += 2;
            while ( 0 != *c && !( '*' == c[ 0 ] && '/' == c[ 1 ] ) )
                ++c;
            if ( 0 != *c )
                c += 2;
        }
        else if ( '"' == *c || ( ( '@' == *c || '$' == *c ) && '"' == c[ 1 ] ) )
        {
            const bool isVerbatim = '@' == *c;
            if ( '"' != *c )
                ++c;
            ++c;
            GUCEF::vector< char > literal;
            literal.push_back( '"' );
            while ( 0 != *c )
            {
                if ( '"' == *c )
                {
                    if ( !isVerbatim || '"' != c[ 1 ] )
                        break;
                    ++c;
                }
                else if ( '\\' == *c && !isVerbatim && 0 != c[ 1 ] )
                {
                    ++c;
                    literal.push_back( 'n' == *c ? '\n' : ( 't' == *c ? ' ' : *c ) );
                    ++c;
                    continue;
                }
                literal.push_back( *c++ );
            }
            if ( 0 != *c )
                ++c;
            literal.push_back( 0 );
            tokens.push_back( CORE::CString( &literal[ 0 ] ) );
        }
        else if ( '\'' == *c )
        {
            const char* begin = c++;
            while ( 0 != *c && '\'' != *c )
                c += '\\' == *c && 0 != c[ 1 ] ? 2 : 1;
            if ( 0 != *c )
                ++c;
            tokens.push_back( CORE::CString( begin, (UInt32) ( c - begin ) ) );
        }
        else if ( IsNameByte( *c ) || ( '.' == *c && c[ 1 ] >= '0' && c[ 1 ] <= '9' ) )
        {
            const char* begin = c;
            while ( IsNameByte( *c ) || '.' == *c )
                ++c;
            tokens.push_back( CORE::CString( begin, (UInt32) ( c - begin ) ) );
        }
        else
        {
            if ( *c > ' ' )
                tokens.push_back( CORE::CString( c, 1 ) );
            ++c;
        }
    }
}

/*-------------------------------------------------------------------------*/

size_t
CUnityScriptTypeReader::SkipBlock( const TTokenVector& tokens, size_t index )
{GUCEF_TRACE;

    // from an opening bracket to behind the one that closes it
    const CORE::CString open = tokens[ index ];
    const CORE::CString close = "{" == open ? "}" : ( "(" == open ? ")" : ( "[" == open ? "]" : ">" ) );
    UInt32 depth = 0;
    for ( ; index<tokens.size(); ++index )
    {
        if ( tokens[ index ] == open )
            ++depth;
        else if ( tokens[ index ] == close && 0 == --depth )
            return index + 1;
    }
    return index;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityScriptTypeReader::GetLiteral( const CORE::CString& token )
{GUCEF_TRACE;

    if ( token.StartsWith( "\"" ) )
        return token.SubstrFromRange( 1, token.Length() );
    if ( "true" == token || "false" == token )
        return token;
    const char first = *token.C_String();
    if ( ( first < '0' || first > '9' ) && '.' != first )
        return CORE::CString::Empty;
    CORE::CString number = token.Lowercase();
    if ( number.StartsWith( "0x" ) )
        return number;
    while ( number.EndsWith( "f" ) || number.EndsWith( "d" ) || number.EndsWith( "u" ) || number.EndsWith( "l" ) || number.EndsWith( "m" ) )
        number = number.SubstrFromRange( 0, number.Length() - 1 );
    return number;
}

/*-------------------------------------------------------------------------*/

bool
CUnityScriptTypeReader::ReadAttribute( const TTokenVector& tokens, const size_t begin, const size_t end, const char* name, TTokenVector& arguments )
{GUCEF_TRACE;

    // the arguments as "<name>=<text>" for a named one
    arguments.clear();
    const CORE::CString longName = CORE::CString( name ) + "Attribute";
    for ( size_t i=begin; i<end; ++i )
    {
        const CORE::CString token = LastName( tokens[ i ] );
        if ( ( token != name && token != longName ) || tokens[ i ].StartsWith( "\"" ) || i == begin || ( tokens[ i-1 ] != "[" && tokens[ i-1 ] != "," && tokens[ i-1 ] != ":" ) )
            continue;
        if ( i+1 >= end || "(" != tokens[ i+1 ] )
            return true;
        const size_t last = SkipBlock( tokens, i+1 ) - 1;
        CORE::CString argument, argumentName;
        for ( size_t a=i+2; a<=last && a<end; ++a )
        {
            if ( "," == tokens[ a ] || a == last )
            {
                arguments.push_back( argumentName.IsNULLOrEmpty() ? argument : argumentName + "=" + argument );
                argument.Clear();
                argumentName.Clear();
            }
            else if ( ( ":" == tokens[ a ] || "=" == tokens[ a ] ) && a > i+2 )
            {
                argumentName = tokens[ a-1 ];
                argument.Clear();
            }
            else if ( "-" == tokens[ a ] )
                argument = "-";
            else
                argument += GetLiteral( tokens[ a ] );
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityScriptTypeReader::GetHeldType( const CORE::CString& typeName )
{GUCEF_TRACE;

    static const char* const holders[] = { "BlackboardVariable<", "BBParameter<", "SharedVariable<", "BBObjectParameter<", "NodeProperty<", GUCEF_NULL };
    for ( const char* const* holder = holders; GUCEF_NULL != *holder; ++holder )
        if ( typeName.StartsWith( *holder ) && typeName.EndsWith( ">" ) )
        {
            const UInt32 prefix = CORE::CString( *holder ).Length();
            return typeName.SubstrFromRange( prefix, typeName.Length() - 1 );
        }
    if ( typeName.StartsWith( "Shared" ) && typeName.Length() > 6 )
        return typeName.SubstrFromRange( 6, typeName.Length() );
    return typeName;
}

/*-------------------------------------------------------------------------*/

CORE::CString
CUnityScriptTypeReader::GetValueType( const CORE::CString& typeName )
{GUCEF_TRACE;

    static const char* const numbers[] = { "float", "double", "decimal", "single", GUCEF_NULL };
    static const char* const integers[] = { "int", "uint", "short", "ushort", "long", "ulong", "byte", "sbyte", "int32", "uint32", "int16", "uint16", "int64", "uint64", "layermask", GUCEF_NULL };
    static const char* const vectors[] = { "vector2", "vector3", "vector4", "vector2int", "vector3int", GUCEF_NULL };
    static const char* const trees[] = { "behaviorgraph", "externalbehavior", "externalbehaviortree", "behaviourtree", "behaviortree", GUCEF_NULL };
    const CORE::CString name = LastName( GetHeldType( typeName ) ).Lowercase();
    if ( IsOneOf( name, numbers ) )
        return "float";
    if ( IsOneOf( name, integers ) )
        return "int";
    if ( "bool" == name || "boolean" == name )
        return "bool";
    if ( "string" == name )
        return "text";
    if ( IsOneOf( name, vectors ) )
        return "vector";
    return IsOneOf( name, trees ) ? "tree" : "object";
}

/*-------------------------------------------------------------------------*/

void
CUnityScriptTypeReader::ReadField( const TTokenVector& tokens, const size_t begin, const size_t end, BEHAVETREE::CBehaveTypeDescriptor& type )
{GUCEF_TRACE;

    static const char* const modifiers[] = { "public", "private", "protected", "internal", "new", "volatile", "unsafe", "readonly", GUCEF_NULL };
    static const char* const unserialised[] = { "static", "const", "event", "delegate", "readonly", "override", "abstract", "using", GUCEF_NULL };

    size_t i = begin;
    while ( i < end && "[" == tokens[ i ] )
        i = SkipBlock( tokens, i );
    const size_t attributesEnd = i < end ? i : end;
    TTokenVector arguments;
    bool isShown = ReadAttribute( tokens, begin, attributesEnd, "SerializeField", arguments ) || ReadAttribute( tokens, begin, attributesEnd, "SerializeReference", arguments );
    for ( size_t m=i; m<end && "=" != tokens[ m ]; ++m )
        if ( IsOneOf( tokens[ m ], unserialised ) )
            return;
    for ( ; i<end && IsOneOf( tokens[ i ], modifiers ); ++i )
        isShown = isShown || "public" == tokens[ i ];
    if ( !isShown || i+1 >= end || ReadAttribute( tokens, begin, attributesEnd, "HideInInspector", arguments ) || ReadAttribute( tokens, begin, attributesEnd, "NonSerialized", arguments ) )
        return;

    CORE::CString typeName = tokens[ i++ ];
    if ( i < end && "<" == tokens[ i ] )
    {
        const size_t last = SkipBlock( tokens, i );
        for ( ; i<last && i<end; ++i )
            typeName += tokens[ i ];
    }
    for ( ; i<end && ( "[" == tokens[ i ] || "]" == tokens[ i ] || "?" == tokens[ i ] ); ++i )
        typeName += tokens[ i ];
    if ( i >= end || !IsNameByte( *tokens[ i ].C_String() ) )
        return;

    BEHAVETREE::CBehavePropertyDescriptor property;
    property.SetName( tokens[ i++ ] );
    property.SetSourceType( typeName );
    property.SetValueType( GetValueType( typeName ) );
    if ( ReadAttribute( tokens, begin, attributesEnd, "Tooltip", arguments ) && !arguments.empty() )
        property.SetHelp( arguments[ 0 ] );
    if ( ReadAttribute( tokens, begin, attributesEnd, "Range", arguments ) && 2 == arguments.size() )
    {
        property.SetMinimum( arguments[ 0 ] );
        property.SetMaximum( arguments[ 1 ] );
    }
    if ( ReadAttribute( tokens, begin, attributesEnd, "Min", arguments ) && 1 == arguments.size() )
        property.SetMinimum( arguments[ 0 ] );
    if ( ReadAttribute( tokens, begin, attributesEnd, "RequiredField", arguments ) )
        property.SetRequired( true );

    // the default is a single literal, also within "new Type( literal )", or a value of an enumeration
    if ( i < end && "=" == tokens[ i ] )
    {
        UInt32 literals = 0;
        CORE::CString value;
        for ( size_t v=i+1; v<end; ++v )
        {
            const CORE::CString literal = GetLiteral( tokens[ v ] );
            if ( literal.IsNULLOrEmpty() && !tokens[ v ].StartsWith( "\"" ) )
                continue;
            ++literals;
            value = "-" == tokens[ v-1 ] ? "-" + literal : literal;
        }
        if ( 1 == literals )
            property.SetDefaultValue( value );
        else if ( 0 == literals && i+2 == end && tokens[ i+1 ].HasChar( '.', true ) >= 0 )
            property.SetDefaultValue( LastName( tokens[ i+1 ] ) );
    }
    type.SetProperty( property );
}

/*-------------------------------------------------------------------------*/

void
CUnityScriptTypeReader::ReadChoices( const TTokenVector& tokens, BEHAVETREE::CBehaveTypeDescriptor& type )
{GUCEF_TRACE;

    // the enumerations that the same file declares
    for ( size_t i=0; i+2<tokens.size(); ++i )
    {
        if ( "enum" != tokens[ i ] )
            continue;
        size_t v = i + 2;
        while ( v < tokens.size() && "{" != tokens[ v ] )
            ++v;
        CORE::CString::StringVector choices, assignedValues;
        for ( ++v; v<tokens.size() && "}" != tokens[ v ]; ++v )
        {
            if ( "[" == tokens[ v ] )
                v = SkipBlock( tokens, v ) - 1;
            else if ( "{" == tokens[ v-1 ] || "," == tokens[ v-1 ] || "]" == tokens[ v-1 ] )
            {
                choices.push_back( tokens[ v ] );
                assignedValues.push_back( CORE::CString::Empty );
            }
            else if ( !assignedValues.empty() && "=" != tokens[ v ] && "," != tokens[ v ] )
                assignedValues.back() += tokens[ v ];
        }
        const BEHAVETREE::CBehaveTypeDescriptor::TPropertyVector properties = type.GetProperties();
        for ( size_t p=0; p<properties.size(); ++p )
        {
            if ( LastName( GetHeldType( properties[ p ].GetSourceType() ) ) != tokens[ i+1 ] || choices.empty() )
                continue;
            BEHAVETREE::CBehavePropertyDescriptor property( properties[ p ] );
            property.SetEnumeration( choices, assignedValues );
            type.SetProperty( property );
        }
    }
}

/*-------------------------------------------------------------------------*/

bool
CUnityScriptTypeReader::Read( const CORE::CString& text, const CORE::CString& className, BEHAVETREE::CBehaveTypeDescriptor& type, CORE::CString& baseClass )
{GUCEF_TRACE;

    TTokenVector tokens;
    Tokenize( text, tokens );
    baseClass.Clear();

    size_t declaration = 0;     // where the attributes and modifiers of the declaration at hand start
    size_t i = 0;
    for ( ; i+1<tokens.size(); ++i )
    {
        if ( "class" == tokens[ i ] && className == tokens[ i+1 ] )
            break;
        if ( ";" == tokens[ i ] || "{" == tokens[ i ] || "}" == tokens[ i ] )
            declaration = i + 1;
    }
    if ( i+1 >= tokens.size() )
        return false;

    type.SetClassName( className );
    TTokenVector arguments;
    if ( ReadAttribute( tokens, declaration, i, "NodeDescription", arguments ) )
    {
        // name, story, icon and category by name, or by position
        for ( size_t a=0; a<arguments.size(); ++a )
        {
            const Int32 split = arguments[ a ].HasChar( '=', true );
            const CORE::CString name = split > 0 ? arguments[ a ].SubstrFromRange( 0, (UInt32) split ).Lowercase() : ( 0 == a ? "name" : ( 1 == a ? "description" : "" ) );
            const CORE::CString value = split > 0 ? arguments[ a ].SubstrFromRange( (UInt32) split + 1, arguments[ a ].Length() ) : arguments[ a ];
            if ( "name" == name )
                type.SetTitle( value );
            else if ( "category" == name )
                type.SetCategory( value );
            else if ( "description" == name || ( "story" == name && type.GetHelp().IsNULLOrEmpty() ) )
                type.SetHelp( value );
        }
    }
    static const char* const titles[] = { "TaskName", "Name", GUCEF_NULL };
    static const char* const categories[] = { "TaskCategory", "Category", GUCEF_NULL };
    static const char* const descriptions[] = { "TaskDescription", "Description", GUCEF_NULL };
    for ( UInt32 n=0; n<2; ++n )
    {
        if ( ReadAttribute( tokens, declaration, i, titles[ n ], arguments ) && !arguments.empty() )
            type.SetTitle( arguments[ 0 ] );
        if ( ReadAttribute( tokens, declaration, i, categories[ n ], arguments ) && !arguments.empty() )
            type.SetCategory( arguments[ 0 ] );
        if ( ReadAttribute( tokens, declaration, i, descriptions[ n ], arguments ) && !arguments.empty() )
            type.SetHelp( arguments[ 0 ] );
    }

    i += 2;
    if ( i < tokens.size() && "<" == tokens[ i ] )
        i = SkipBlock( tokens, i );
    if ( i+1 < tokens.size() && ":" == tokens[ i ] )
        baseClass = LastName( tokens[ i+1 ] );
    while ( i < tokens.size() && "{" != tokens[ i ] )
        ++i;

    // the members: a field ends at its ";" before any "(" or "{" outside of its default
    ++i;
    while ( i < tokens.size() && "}" != tokens[ i ] )
    {
        const size_t begin = i;
        while ( i < tokens.size() && "[" == tokens[ i ] )
            i = SkipBlock( tokens, i );
        bool isField = true, isDefault = false;
        while ( i < tokens.size() && ";" != tokens[ i ] && "}" != tokens[ i ] )
        {
            isDefault = isDefault || "=" == tokens[ i ];
            if ( "(" == tokens[ i ] || "{" == tokens[ i ] )
            {
                isField = isField && isDefault;
                const bool isBody = "{" == tokens[ i ] && !isDefault;
                i = SkipBlock( tokens, i );
                if ( isBody )
                    break;
            }
            else
                ++i;
        }
        if ( i < tokens.size() && ";" == tokens[ i ] )
        {
            if ( isField )
                ReadField( tokens, begin, i, type );
            ++i;
        }
        if ( i == begin )
            break;
    }
    ReadChoices( tokens, type );
    return true;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace UNITY */
}  /* namespace ASSETPLUGIN */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
