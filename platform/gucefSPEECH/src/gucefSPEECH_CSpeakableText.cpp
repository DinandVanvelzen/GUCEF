/*
 *  gucefSPEECH: GUCEF module providing speech recognition and speech synthesis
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

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_SPEECH_CSPEAKABLETEXT_H
#include "gucefSPEECH_CSpeakableText.h"
#define GUCEF_SPEECH_CSPEAKABLETEXT_H
#endif /* GUCEF_SPEECH_CSPEAKABLETEXT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace SPEECH {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

static UInt32
Utf8SequenceLength( unsigned char lead )
{GUCEF_TRACE;

    if ( lead < 0x80 ) return 1;
    if ( ( lead & 0xE0 ) == 0xC0 ) return 2;
    if ( ( lead & 0xF0 ) == 0xE0 ) return 3;
    if ( ( lead & 0xF8 ) == 0xF0 ) return 4;
    return 1;
}

/*-------------------------------------------------------------------------*/

/** Decodes the code point at 'offset'; a byte that does not lead a complete sequence is returned on its own */
static void
DecodeCodePoint( const std::string& text ,
                 const size_t offset  ,
                 UInt32& codePoint    ,
                 size_t& byteLength   )
{GUCEF_TRACE;

    codePoint = 0;
    byteLength = 1;
    if ( offset >= text.size() )
        return;

    const unsigned char lead = (unsigned char) text[ offset ];
    const UInt32 length = Utf8SequenceLength( lead );
    if ( 1 == length || offset + length > text.size() )
    {
        codePoint = lead;
        return;
    }

    UInt32 value = lead & (UInt32) ( 0xFF >> ( length + 1 ) );
    for ( UInt32 i = 1; i < length; ++i )
    {
        const unsigned char next = (unsigned char) text[ offset + i ];
        if ( ( next & 0xC0 ) != 0x80 )
        {
            codePoint = lead;
            return;
        }
        value = ( value << 6 ) | (UInt32) ( next & 0x3F );
    }

    codePoint = value;
    byteLength = length;
}

/*-------------------------------------------------------------------------*/

/** Picture characters, the variation selectors that pick their picture form and the zero width joiner between them */
static bool
IsEmojiCodePoint( const UInt32 codePoint )
{GUCEF_TRACE;

    return ( codePoint >= 0x1F000 && codePoint <= 0x1FFFF ) ||
           ( codePoint >= 0x2600  && codePoint <= 0x27BF )  ||
           ( codePoint >= 0x2B00  && codePoint <= 0x2BFF )  ||
           ( codePoint >= 0xFE00  && codePoint <= 0xFE0F )  ||
           0x200D == codePoint;
}

/*-------------------------------------------------------------------------*/

/** What \s means in JavaScript: the ASCII white space plus the other Unicode ones */
static bool
IsWhitespaceCodePoint( const UInt32 codePoint )
{GUCEF_TRACE;

    switch ( codePoint )
    {
        case ' ' :
        case '\t':
        case '\n':
        case '\v':
        case '\f':
        case '\r':
        case 0x85  :
        case 0xA0  :
        case 0x1680:
        case 0x2028:
        case 0x2029:
        case 0x202F:
        case 0x205F:
        case 0x3000:
        case 0xFEFF:
            return true;
    }
    return ( codePoint >= 0x2000 && codePoint <= 0x200B );
}

/*-------------------------------------------------------------------------*/

static bool
IsAsciiWhitespace( const char c )
{GUCEF_TRACE;

    return ( ' ' == c ) || ( '\t' == c ) || ( '\n' == c ) ||
           ( '\v' == c ) || ( '\f' == c ) || ( '\r' == c );
}

/*-------------------------------------------------------------------------*/

/** What is between two three backticks is code: it is not read aloud */
static std::string
RemoveCodeBlocks( const std::string& text )
{GUCEF_TRACE;

    static const std::string gFence( "```" );

    std::string result;
    size_t offset = 0;
    while ( true )
    {
        const size_t start = text.find( gFence, offset );
        if ( std::string::npos == start )
        {
            result.append( text, offset, std::string::npos );
            break;
        }

        result.append( text, offset, start - offset );
        const size_t end = text.find( gFence, start + gFence.size() );
        if ( std::string::npos == end )
        {
            /* a block that never ends swallows the rest of the text */
            result += ' ';
            break;
        }
        result += ' ';
        offset = end + gFence.size();
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** A link keeps its text, the target and the marks around it go */
static std::string
RemoveLinkTargets( const std::string& text )
{GUCEF_TRACE;

    const size_t size = text.size();
    std::string result;
    size_t offset = 0;
    while ( offset < size )
    {
        size_t open = offset;
        if ( '!' == text[ offset ] )
        {
            if ( offset + 1 >= size || '[' != text[ offset + 1 ] )
            {
                result += text[ offset ];
                ++offset;
                continue;
            }
            open = offset + 1;
        }
        else if ( '[' != text[ offset ] )
        {
            result += text[ offset ];
            ++offset;
            continue;
        }

        const size_t close = text.find( ']', open + 1 );
        if ( std::string::npos == close || close + 1 >= size || '(' != text[ close + 1 ] )
        {
            result += text[ offset ];
            ++offset;
            continue;
        }
        const size_t closeTarget = text.find( ')', close + 2 );
        if ( std::string::npos == closeTarget )
        {
            result += text[ offset ];
            ++offset;
            continue;
        }

        result.append( text, open + 1, close - open - 1 );
        offset = closeTarget + 1;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** The mark at the start of a line: a list item, a heading or a quote */
static std::string
RemoveLineMarks( const std::string& text )
{GUCEF_TRACE;

    const size_t size = text.size();
    std::string result;
    size_t lineStart = 0;
    while ( true )
    {
        size_t lineEnd = text.find( '\n', lineStart );
        if ( std::string::npos == lineEnd ) lineEnd = size;

        size_t markStart = lineStart;
        while ( markStart < lineEnd && IsAsciiWhitespace( text[ markStart ] ) )
            ++markStart;

        size_t markEnd = 0;
        if ( markStart < lineEnd )
        {
            const char c = text[ markStart ];
            if ( '-' == c || '*' == c || '+' == c || '>' == c )
            {
                markEnd = markStart + 1;
            }
            else if ( '#' == c )
            {
                size_t hashes = 0;
                while ( hashes < 6 && markStart + hashes < lineEnd && '#' == text[ markStart + hashes ] )
                    ++hashes;
                if ( markStart + hashes < lineEnd && IsAsciiWhitespace( text[ markStart + hashes ] ) )
                    markEnd = markStart + hashes;
            }
        }

        if ( markEnd > 0 )
        {
            size_t rest = markEnd;
            while ( rest < size && IsAsciiWhitespace( text[ rest ] ) )
                ++rest;
            if ( rest > markEnd )
            {
                /* the mark and the white space behind it are dropped, whatever is left is a new line to look at */
                lineStart = rest;
                continue;
            }
        }

        result.append( text, lineStart, lineEnd - lineStart );
        if ( lineEnd == size ) break;
        result += '\n';
        lineStart = lineEnd + 1;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** The marks that make text stand out and the bars of a table */
static std::string
RemoveMarkupChars( const std::string& text )
{GUCEF_TRACE;

    static const std::string gMarkupChars( "*_`#|~<>" );

    std::string result;
    result.reserve( text.size() );
    for ( size_t i = 0; i < text.size(); ++i )
    {
        if ( std::string::npos == gMarkupChars.find( text[ i ] ) )
            result += text[ i ];
    }
    return result;
}

/*-------------------------------------------------------------------------*/

static std::string
RemoveEmoji( const std::string& text )
{GUCEF_TRACE;

    std::string result;
    result.reserve( text.size() );
    size_t offset = 0;
    while ( offset < text.size() )
    {
        UInt32 codePoint = 0;
        size_t byteLength = 1;
        DecodeCodePoint( text, offset, codePoint, byteLength );
        if ( !IsEmojiCodePoint( codePoint ) )
            result.append( text, offset, byteLength );
        offset += byteLength;
    }
    return result;
}

/*-------------------------------------------------------------------------*/

/** All white space becomes one space, and the start and the end get none */
static std::string
FoldWhitespace( const std::string& text )
{GUCEF_TRACE;

    std::string result;
    result.reserve( text.size() );
    size_t offset = 0;
    while ( offset < text.size() )
    {
        UInt32 codePoint = 0;
        size_t byteLength = 1;
        DecodeCodePoint( text, offset, codePoint, byteLength );
        if ( IsWhitespaceCodePoint( codePoint ) )
        {
            if ( result.empty() || ' ' != result[ result.size() - 1 ] )
                result += ' ';
        }
        else
        {
            result.append( text, offset, byteLength );
        }
        offset += byteLength;
    }

    if ( !result.empty() && ' ' == result[ 0 ] )
        result.erase( 0, 1 );
    if ( !result.empty() && ' ' == result[ result.size() - 1 ] )
        result.erase( result.size() - 1, 1 );
    return result;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CORE::CString
CSpeakableText::Clean( const CORE::CString& text )
{GUCEF_TRACE;

    std::string result = text.STL_String();
    result = RemoveCodeBlocks( result );
    result = RemoveLinkTargets( result );
    result = RemoveLineMarks( result );
    result = RemoveMarkupChars( result );
    result = RemoveEmoji( result );
    result = FoldWhitespace( result );
    return CORE::CString( result );
}

/*-------------------------------------------------------------------------*/

bool
CSpeakableText::HasWords( const CORE::CString& text )
{GUCEF_TRACE;

    const std::string bytes = text.STL_String();
    size_t offset = 0;
    while ( offset < bytes.size() )
    {
        UInt32 codePoint = 0;
        size_t byteLength = 1;
        DecodeCodePoint( bytes, offset, codePoint, byteLength );

        if ( ( codePoint >= 'a' && codePoint <= 'z' ) ||
             ( codePoint >= 'A' && codePoint <= 'Z' ) ||
             ( codePoint >= '0' && codePoint <= '9' ) )
        {
            return true;
        }
        if ( codePoint > 0x7F &&
             !IsEmojiCodePoint( codePoint ) &&
             !( codePoint >= 0x2000 && codePoint <= 0x206F ) )
        {
            return true;
        }
        offset += byteLength;
    }
    return false;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*--------------------------------------------------------------------------*/
