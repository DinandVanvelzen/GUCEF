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

#include <string.h>

#ifndef GUCEF_CORE_MACROS_H
#include "gucefCORE_macros.h"
#define GUCEF_CORE_MACROS_H
#endif /* GUCEF_CORE_MACROS_H ? */

#ifndef GUCEF_SPEECH_CSPEAKABLETEXT_H
#include "gucefSPEECH_CSpeakableText.h"
#define GUCEF_SPEECH_CSPEAKABLETEXT_H
#endif /* GUCEF_SPEECH_CSPEAKABLETEXT_H ? */

#include "gucefSPEECH_CSentenceSplitter.h"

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

/** The words after which a dot does not end a sentence; a single letter before a dot is an initial */
static const char* gNotAnEndWords[] =
{
    "mr", "mrs", "ms", "dr", "prof", "st", "vs", "etc", "bv", "bijv",
    "nl", "dhr", "mevr", "ca", "nr", "e.g", "i.e", GUCEF_NULL
};

/** The white space that is not ASCII, as UTF-8 */
static const char* gNonAsciiWhitespace[] =
{
    "\xC2\x85", "\xC2\xA0", "\xE1\x9A\x80", "\xE2\x80\xA8", "\xE2\x80\xA9",
    "\xE2\x80\xAF", "\xE2\x81\x9F", "\xE3\x80\x80", "\xEF\xBB\xBF", GUCEF_NULL
};

/*-------------------------------------------------------------------------*/

static bool
HasBytesAt( const std::string& text ,
            const size_t offset     ,
            const char* bytes       ,
            const size_t byteCount   )
{GUCEF_TRACE;

    if ( offset + byteCount > text.size() )
        return false;

    for ( size_t i = 0; i < byteCount; ++i )
    {
        if ( text[ offset + i ] != bytes[ i ] )
            return false;
    }
    return true;
}

/*-------------------------------------------------------------------------*/

static bool
IsAsciiLetter( const char c )
{GUCEF_TRACE;

    return ( c >= 'a' && c <= 'z' ) || ( c >= 'A' && c <= 'Z' );
}

/*-------------------------------------------------------------------------*/

static bool
IsAsciiDigit( const char c )
{GUCEF_TRACE;

    return c >= '0' && c <= '9';
}

/*-------------------------------------------------------------------------*/

static bool
IsAsciiWhitespace( const char c )
{GUCEF_TRACE;

    return ( ' ' == c ) || ( '\t' == c ) || ( '\n' == c ) ||
           ( '\v' == c ) || ( '\f' == c ) || ( '\r' == c );
}

/*-------------------------------------------------------------------------*/

/** The character at 'offset' that ends a sentence, as the number of bytes it takes: 0 when there is none */
static UInt32
SentenceEndPunctuationLength( const std::string& text ,
                              const size_t offset      )
{GUCEF_TRACE;

    if ( offset >= text.size() )
        return 0;

    const char c = text[ offset ];
    if ( '.' == c || '!' == c || '?' == c )
        return 1;
    if ( HasBytesAt( text, offset, "\xE2\x80\xA6", 3 ) )     /* the ellipsis */
        return 3;
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The character at 'offset' that may stand between the punctuation of an end of a sentence and its white space */
static UInt32
SentenceClosingLength( const std::string& text ,
                       const size_t offset      )
{GUCEF_TRACE;

    if ( offset >= text.size() )
        return 0;

    const char c = text[ offset ];
    if ( '"' == c || '\'' == c || ')' == c || ']' == c )
        return 1;
    if ( HasBytesAt( text, offset, "\xE2\x80\x9D", 3 ) ||    /* a closing double quote */
         HasBytesAt( text, offset, "\xE2\x80\x99", 3 ) )     /* a closing single quote */
        return 3;
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The character at 'offset' that ends a clause of a first piece */
static UInt32
ClauseEndPunctuationLength( const std::string& text ,
                            const size_t offset      )
{GUCEF_TRACE;

    if ( offset >= text.size() )
        return 0;

    const char c = text[ offset ];
    if ( ',' == c || ';' == c || ':' == c )
        return 1;
    if ( HasBytesAt( text, offset, "\xE2\x80\x94", 3 ) ||    /* an em dash */
         HasBytesAt( text, offset, "\xE2\x80\x93", 3 ) )     /* an en dash */
        return 3;
    return 0;
}

/*-------------------------------------------------------------------------*/

/** The white space at 'offset', as the number of bytes it takes: 0 when there is none */
static UInt32
WhitespaceLength( const std::string& text ,
                  const size_t offset      )
{GUCEF_TRACE;

    if ( offset >= text.size() )
        return 0;

    if ( IsAsciiWhitespace( text[ offset ] ) )
        return 1;

    for ( UInt32 i = 0; GUCEF_NULL != gNonAsciiWhitespace[ i ]; ++i )
    {
        const size_t length = strlen( gNonAsciiWhitespace[ i ] );
        if ( HasBytesAt( text, offset, gNonAsciiWhitespace[ i ], length ) )
            return (UInt32) length;
    }

    /* U+2000 - U+200B, the spaces and the zero width space next to them */
    if ( '\xE2' == text[ offset ] && offset + 2 < text.size() && '\x80' == text[ offset + 1 ] )
    {
        const unsigned char last = (unsigned char) text[ offset + 2 ];
        if ( last >= 0x80 && last <= 0x8B )
            return 3;
    }
    return 0;
}

/*-------------------------------------------------------------------------*/

/** Whether the dot at 'dotOffset' follows an initial or one of the abbreviations, so it does not end a sentence */
static bool
IsDotInsideWord( const std::string& text ,
                 const size_t dotOffset   )
{GUCEF_TRACE;

    if ( 0 == dotOffset || !IsAsciiLetter( text[ dotOffset - 1 ] ) )
        return false;

    size_t wordStart = dotOffset - 1;
    while ( wordStart > 0 && ( IsAsciiLetter( text[ wordStart - 1 ] ) || '.' == text[ wordStart - 1 ] ) )
        --wordStart;

    if ( !IsAsciiLetter( text[ wordStart ] ) )
        return false;
    if ( wordStart > 0 && !IsAsciiWhitespace( text[ wordStart - 1 ] ) )
        return false;

    if ( 1 == dotOffset - wordStart )
        return true;                                        /* an initial */

    std::string word;
    word.reserve( dotOffset - wordStart );
    for ( size_t i = wordStart; i < dotOffset; ++i )
    {
        const char c = text[ i ];
        word += ( ( c >= 'A' && c <= 'Z' ) ? char( c - 'A' + 'a' ) : c );
    }

    for ( UInt32 i = 0; GUCEF_NULL != gNotAnEndWords[ i ]; ++i )
    {
        if ( word == gNotAnEndWords[ i ] )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

/** Whether only white space and digits stand before the dot at 'dotOffset' on its line: the number of a list item or a decimal */
static bool
IsDotAfterNumber( const std::string& text ,
                  const size_t dotOffset   )
{GUCEF_TRACE;

    if ( 0 == dotOffset || !IsAsciiDigit( text[ dotOffset - 1 ] ) )
        return false;

    size_t lineStart = 0;
    const size_t newline = text.rfind( '\n', dotOffset - 1 );
    if ( std::string::npos != newline )
        lineStart = newline + 1;

    size_t digitsStart = dotOffset - 1;
    while ( digitsStart > lineStart && IsAsciiDigit( text[ digitsStart - 1 ] ) )
        --digitsStart;

    size_t before = digitsStart;
    while ( before > lineStart && IsAsciiWhitespace( text[ before - 1 ] ) )
        --before;

    return before == lineStart;
}

/*-------------------------------------------------------------------------*/

/**
 *  The start of the punctuation at the end of 'text' that more text can still turn into an end of a sentence, so that
 *  how far the text has come is not yet the whole story; the length of the text when its end decides for itself.
 */
static size_t
PendingTailStart( const std::string& text )
{GUCEF_TRACE;

    size_t start = text.size();

    /* the bytes of a character that is only partly here: an ellipsis, a dash or a quote may still come of them */
    if ( start >= 2 && '\xE2' == text[ start - 2 ] && '\x80' == text[ start - 1 ] )
        start -= 2;
    else if ( start >= 1 && '\xE2' == text[ start - 1 ] )
        start -= 1;

    while ( start > 0 )
    {
        if ( start >= 3 &&
             ( HasBytesAt( text, start - 3, "\xE2\x80\xA6", 3 ) ||   /* the ellipsis */
               HasBytesAt( text, start - 3, "\xE2\x80\x9D", 3 ) ||   /* a closing double quote */
               HasBytesAt( text, start - 3, "\xE2\x80\x99", 3 ) ||   /* a closing single quote */
               HasBytesAt( text, start - 3, "\xE2\x80\x94", 3 ) ||   /* an em dash */
               HasBytesAt( text, start - 3, "\xE2\x80\x93", 3 ) ) )  /* an en dash */
        {
            start -= 3;
            continue;
        }

        const char c = text[ start - 1 ];
        if ( '.' == c || '!' == c || '?' == c || ',' == c || ';' == c || ':' == c ||
             '"' == c || '\'' == c || ')' == c || ']' == c )
        {
            start -= 1;
            continue;
        }
        break;
    }
    return start;
}

/*-------------------------------------------------------------------------*/

/** The place in 'pending' where the next piece ends, or -1 when no piece is complete yet */
static Int32
FindCut( const std::string& pending      ,
         const UInt32 firstClauseChars   ,
         const UInt32 maximumChars       ,
         const UInt32 piecesGiven         )
{GUCEF_TRACE;

    const size_t size = pending.size();
    if ( 0 == size )
        return -1;

    /* text without an end of a sentence is cut at the last space before its maximum length */
    size_t maximumCut = 0;
    if ( size > maximumChars )
    {
        const size_t space = pending.find_last_of( ' ', maximumChars );
        maximumCut = ( std::string::npos != space && space > 0 ) ? space + 1 : maximumChars;
        while ( maximumCut > 1 && maximumCut < size &&
                (unsigned char) pending[ maximumCut ] >= 0x80 && (unsigned char) pending[ maximumCut ] < 0xC0 )
        {
            --maximumCut;                                   /* never cut a UTF-8 character in two */
        }

        if ( PendingTailStart( pending ) < maximumCut )
            maximumCut = 0;                                 /* an end of a sentence may still come before it */
    }

    /* the earliest piece that is complete, an end of a sentence before a clause of the same text */
    const size_t scanLimit = ( 0 != maximumCut ) ? maximumCut : size;
    size_t offset = 0;
    while ( offset < scanLimit )
    {
        if ( '\n' == pending[ offset ] )
        {
            size_t end = offset;
            while ( end < size && '\n' == pending[ end ] )
                ++end;
            return (Int32) end;
        }

        const UInt32 punctuationLength = SentenceEndPunctuationLength( pending, offset );
        if ( 0 != punctuationLength )
        {
            size_t end = offset + punctuationLength;
            UInt32 closingLength = 0;
            while ( 0 != ( closingLength = SentenceClosingLength( pending, end ) ) )
                end += closingLength;
            const bool closed = end > offset + punctuationLength;

            size_t after = end;
            UInt32 whitespaceLength = 0;
            while ( 0 != ( whitespaceLength = WhitespaceLength( pending, after ) ) )
                after += whitespaceLength;

            if ( after > end )
            {
                if ( !closed && 1 == punctuationLength && '.' == pending[ offset ] &&
                     ( IsDotInsideWord( pending, offset ) || IsDotAfterNumber( pending, offset ) ) )
                {
                    offset = after;                         /* not an end of a sentence: look after it */
                    continue;
                }
                return (Int32) ( ( 0 != maximumCut && after > maximumCut ) ? maximumCut : after );
            }

            offset = end;                                   /* the white space that belongs to it has not arrived */
            continue;
        }

        if ( 0 == piecesGiven && offset >= firstClauseChars )
        {
            const UInt32 clauseLength = ClauseEndPunctuationLength( pending, offset );
            if ( 0 != clauseLength )
            {
                size_t after = offset + clauseLength;
                UInt32 whitespaceLength = 0;
                while ( 0 != ( whitespaceLength = WhitespaceLength( pending, after ) ) )
                    after += whitespaceLength;

                if ( after > offset + clauseLength )
                    return (Int32) ( ( 0 != maximumCut && after > maximumCut ) ? maximumCut : after );
            }
        }

        ++offset;
    }

    if ( 0 != maximumCut )
        return (Int32) maximumCut;

    return -1;
}

/*-------------------------------------------------------------------------*/

/** What is left of 'pending' after its first piece; the piece is appended to 'ready' when it has words to speak */
static void
TakePiece( std::string& pending                ,
           const size_t cut                    ,
           CORE::CString::StringVector& ready  ,
           UInt32& piecesGiven                  )
{GUCEF_TRACE;

    const CORE::CString piece = CSpeakableText::Clean( CORE::CString( pending.substr( 0, cut ) ) );
    pending.erase( 0, cut );

    if ( CSpeakableText::HasWords( piece ) )
    {
        ready.push_back( piece );
        ++piecesGiven;
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

CSentenceSplitter::CSentenceSplitter( UInt32 firstClauseChars /* = 30 */ ,
                                      UInt32 maximumChars /* = 280 */     )
    : m_pending()
    , m_firstClauseChars( firstClauseChars )
    , m_maximumChars( maximumChars )
    , m_piecesGiven( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CSentenceSplitter::~CSentenceSplitter()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CSentenceSplitter::Reset( void )
{GUCEF_TRACE;

    m_pending = CORE::CString();
    m_piecesGiven = 0;
}

/*-------------------------------------------------------------------------*/

void
CSentenceSplitter::Push( const CORE::CString& part        ,
                         CORE::CString::StringVector& ready )
{GUCEF_TRACE;

    m_pending += part;
    std::string pending = m_pending.STL_String();

    for (;;)
    {
        const Int32 cut = FindCut( pending, m_firstClauseChars, m_maximumChars, m_piecesGiven );
        if ( cut < 0 )
            break;

        TakePiece( pending, (size_t) cut, ready, m_piecesGiven );
    }

    m_pending = CORE::CString( pending );
}

/*-------------------------------------------------------------------------*/

void
CSentenceSplitter::Flush( CORE::CString::StringVector& ready )
{GUCEF_TRACE;

    std::string pending = m_pending.STL_String();
    if ( !pending.empty() )
        TakePiece( pending, pending.size(), ready, m_piecesGiven );

    m_pending = CORE::CString( pending );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace SPEECH */
}; /* namespace GUCEF */

/*--------------------------------------------------------------------------*/
