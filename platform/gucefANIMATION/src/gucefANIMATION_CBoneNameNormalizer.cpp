/*
 *  gucefANIMATION: GUCEF module providing skeletal animation: skeletons, poses, clips and retargeting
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

#include "gucefANIMATION_CBoneNameNormalizer.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ANIMATION {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

enum EByteClass
{
    BYTECLASS_SEPARATOR = 0 ,
    BYTECLASS_UPPER         ,
    BYTECLASS_LOWER         ,
    BYTECLASS_DIGIT
};

/*-------------------------------------------------------------------------*/

static EByteClass
ClassOf( char c )
{
    const unsigned char byte = static_cast< unsigned char >( c );
    if ( byte >= '0' && byte <= '9' )
        return BYTECLASS_DIGIT;
    if ( byte >= 'A' && byte <= 'Z' )
        return BYTECLASS_UPPER;
    // the bytes of code points outside ASCII are letters, so such code points are never taken apart
    if ( ( byte >= 'a' && byte <= 'z' ) || byte >= 0x80 )
        return BYTECLASS_LOWER;
    return BYTECLASS_SEPARATOR;
}

/*-------------------------------------------------------------------------*/

static char
LowerAscii( char c )
{
    return ( c >= 'A' && c <= 'Z' ) ? static_cast< char >( c - 'A' + 'a' ) : c;
}

/*-------------------------------------------------------------------------*/

static UInt32
ByteCountOf( const CORE::CString& text )
{
    return text.ByteSize() > 0 ? text.ByteSize() - 1 : 0;
}

/*-------------------------------------------------------------------------*/

/** The text of the bytes [first, end) of a name */
static CORE::CString
TextOf( const char* bytes, UInt32 first, UInt32 end )
{
    GUCEF::vector< char > buffer( bytes + first, bytes + end );
    buffer.push_back( '\0' );
    return CORE::CString( &buffer[ 0 ] );
}

/*-------------------------------------------------------------------------*/

/** Whether 'text' continues at 'at' with 'token' (lower case), without regard to ASCII case */
static bool
ContinuesWith( const char* text, UInt32 size, UInt32 at, const char* token )
{
    for ( ; '\0' != *token; ++token, ++at )
    {
        if ( at >= size || LowerAscii( text[ at ] ) != *token )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsToolSeparator( char c )
{
    return ' ' == c || '_' == c || '-' == c || '.' == c;
}

/*-------------------------------------------------------------------------*/

/** The length of a known tool prefix at the start of the text, 0 when there is none */
static UInt32
ToolPrefixLength( const char* text, UInt32 size, bool& statesCenter )
{
    if ( ContinuesWith( text, size, 0, "mixamorig" ) )
    {
        UInt32 at = 9;
        while ( at < size && BYTECLASS_DIGIT == ClassOf( text[ at ] ) )
            ++at;
        if ( at < size && IsToolSeparator( text[ at ] ) )
            ++at;
        return at;
    }
    if ( ( ContinuesWith( text, size, 0, "def" ) || ContinuesWith( text, size, 0, "org" ) || ContinuesWith( text, size, 0, "mch" ) ) &&
         size > 3 && ( '-' == text[ 3 ] || '_' == text[ 3 ] ) )
        return 4;
    if ( ContinuesWith( text, size, 0, "j_bip_" ) )
    {
        if ( ContinuesWith( text, size, 6, "c_" ) )
        {
            statesCenter = true;
            return 8;
        }
        return 6;
    }
    if ( ContinuesWith( text, size, 0, "bip" ) )
    {
        UInt32 at = 3;
        while ( at < size && BYTECLASS_DIGIT == ClassOf( text[ at ] ) )
            ++at;
        if ( at < size && IsToolSeparator( text[ at ] ) )
            return at + 1;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

static UInt32
NumberOf( const CORE::CString& token )
{
    UInt32 value = 0;
    const UInt32 size = ByteCountOf( token );
    for ( UInt32 i=0; i<size; ++i )
    {
        // very long digit runs saturate
        if ( value > 100000000U )
            return GUCEF_UINT32MAX;
        value = value * 10 + static_cast< UInt32 >( token.C_String()[ i ] - '0' );
    }
    return value;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

Int32
CBoneNameNormalizer::SBoneName::GetIndex( void ) const
{
    return numbers.empty() ? -1 : static_cast< Int32 >( numbers.back() & 0x7FFFFFFFU );
}

/*-------------------------------------------------------------------------*/

CBoneNameNormalizer::CBoneNameNormalizer( void )
    : m_prefixes()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CBoneNameNormalizer::AddPrefix( const CORE::CString& prefix )
{GUCEF_TRACE;

    if ( !prefix.IsNULLOrEmpty() )
        m_prefixes.push_back( prefix.Lowercase() );
}

/*-------------------------------------------------------------------------*/

void
CBoneNameNormalizer::Tokenize( const CORE::CString& text, TStringVector& tokens )
{GUCEF_TRACE;

    tokens.clear();
    const UInt32 size = ByteCountOf( text );
    const char* bytes = text.C_String();
    GUCEF::vector< char > current;
    for ( UInt32 i=0; i<size; ++i )
    {
        const EByteClass here = ClassOf( bytes[ i ] );
        bool split = BYTECLASS_SEPARATOR == here;
        if ( !split && !current.empty() )
        {
            const EByteClass before = ClassOf( bytes[ i-1 ] );
            if ( ( BYTECLASS_DIGIT == here ) != ( BYTECLASS_DIGIT == before ) )
                split = true;                                   // "Spine1"
            else
            if ( BYTECLASS_LOWER == before && BYTECLASS_UPPER == here )
                split = true;                                   // "UpperArm", "handL"
            else
            if ( BYTECLASS_UPPER == before && BYTECLASS_UPPER == here && i+1 < size && BYTECLASS_LOWER == ClassOf( bytes[ i+1 ] ) )
                split = true;                                   // "LHand", "IKFoot"
        }
        if ( split && !current.empty() )
        {
            current.push_back( '\0' );
            tokens.push_back( CORE::CString( &current[ 0 ] ) );
            current.clear();
        }
        if ( BYTECLASS_SEPARATOR != here )
            current.push_back( LowerAscii( bytes[ i ] ) );
    }
    if ( !current.empty() )
    {
        current.push_back( '\0' );
        tokens.push_back( CORE::CString( &current[ 0 ] ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CBoneNameNormalizer::Normalize( const CORE::CString& name, SBoneName& result ) const
{GUCEF_TRACE;

    result = SBoneName();
    result.original = name;

    const UInt32 size = ByteCountOf( name );
    const char* bytes = name.C_String();

    // the namespace: up to the last ':' or '|' that something follows
    UInt32 start = 0;
    for ( UInt32 i=0; i+1<size; ++i )
    {
        if ( ':' == bytes[ i ] || '|' == bytes[ i ] )
            start = i + 1;
    }

    // the tool prefixes, possibly several, as long as something remains
    bool statesCenter = false;
    while ( start < size )
    {
        UInt32 length = ToolPrefixLength( bytes + start, size - start, statesCenter );
        for ( size_t p=0; p<m_prefixes.size() && 0==length; ++p )
        {
            if ( ContinuesWith( bytes + start, size - start, 0, m_prefixes[ p ].C_String() ) )
                length = ByteCountOf( m_prefixes[ p ] );
        }
        if ( 0 == length || start + length >= size )
            break;
        start += length;
    }
    if ( 0 == size )
        return;
    result.removedPrefix = TextOf( bytes, 0, start );
    result.strippedName = TextOf( bytes, start, size );

    TStringVector tokens;
    Tokenize( result.strippedName, tokens );

    TStringVector words;
    for ( size_t i=0; i<tokens.size(); ++i )
    {
        if ( BYTECLASS_DIGIT == ClassOf( tokens[ i ].C_String()[ 0 ] ) )
        {
            const UInt32 digits = ByteCountOf( tokens[ i ] );
            result.numbers.push_back( NumberOf( tokens[ i ] ) );
            result.paddedWidths.push_back( digits >= 2 && '0' == tokens[ i ].C_String()[ 0 ] ? digits : 0 );
        }
        else
            words.push_back( tokens[ i ] );
    }

    // the side as a word, anywhere in the name
    bool left = false;
    bool right = false;
    bool center = statesCenter;
    TStringVector rest;
    for ( size_t i=0; i<words.size(); ++i )
    {
        if ( words[ i ] == "left" )
            left = true;
        else
        if ( words[ i ] == "right" )
            right = true;
        else
        if ( words[ i ] == "center" || words[ i ] == "centre" )
            center = true;
        else
            rest.push_back( words[ i ] );
    }
    if ( left || right || center )
    {
        if ( left && right )
            result.sideSource = BONESIDESOURCE_CONFLICT;
        else
        {
            result.sideSource = BONESIDESOURCE_WORD;
            result.side = left ? ROLESIDE_LEFT : ( right ? ROLESIDE_RIGHT : ROLESIDE_CENTER );
        }
    }
    else
    if ( rest.size() > 1 )
    {
        // the side as a letter at the start or the end; a name that is only the letter states no side
        const bool prefixLeft = rest.front() == "l";
        const bool prefixRight = rest.front() == "r";
        const bool suffixLeft = rest.back() == "l";
        const bool suffixRight = rest.back() == "r";
        const bool prefix = prefixLeft || prefixRight;
        const bool suffix = suffixLeft || suffixRight;
        if ( prefix || suffix )
        {
            if ( ( prefixLeft || suffixLeft ) && ( prefixRight || suffixRight ) )
                result.sideSource = BONESIDESOURCE_CONFLICT;
            else
            {
                result.sideSource = suffix ? BONESIDESOURCE_SUFFIX : BONESIDESOURCE_PREFIX;
                result.side = ( prefixLeft || suffixLeft ) ? ROLESIDE_LEFT : ROLESIDE_RIGHT;
            }
            if ( suffix )
                rest.erase( rest.end() - 1 );
            if ( prefix )
                rest.erase( rest.begin() );
        }
    }

    result.words = rest;
    result.isGeneric = true;
    for ( size_t i=0; i<rest.size(); ++i )
    {
        result.key += rest[ i ];
        if ( !( rest[ i ] == "bone" || rest[ i ] == "joint" || rest[ i ] == "jnt" || rest[ i ] == "node" ||
                rest[ i ] == "bn" || rest[ i ] == "object" || rest[ i ] == "locator" ) )
            result.isGeneric = false;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}  /* namespace ANIMATION */
}  /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
