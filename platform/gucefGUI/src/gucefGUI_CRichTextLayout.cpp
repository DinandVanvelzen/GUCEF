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

#include <string.h>

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_CORE_CUTF8STRING_H
#include "gucefCORE_CUtf8String.h"
#define GUCEF_CORE_CUTF8STRING_H
#endif /* GUCEF_CORE_CUTF8STRING_H ? */

#include "gucefGUI_CRichTextLayout.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The room of a text no width limit is set for */
const Int32 NoLimit = 1000000000;

CString
FromBytes( const char* bytes, UInt32 byteCount )
{
    CORE::CUtf8String utf8;
    if ( GUCEF_NULL != bytes && byteCount > 0 )
        utf8.Set( bytes, byteCount );
    return CORE::ToString( utf8 );
}

/** The byte count of the UTF-8 code point that starts with the byte */
UInt32
CodePointBytes( unsigned char lead )
{
    const UInt32 size = CORE::CUtf8String::CodepointByteSizeOfLeadByte( (char) lead );
    return 0 != size ? size : 1;
}

Int32
MeasureWidth( CGUIContext& context, const CString& font, const CString& text )
{
    if ( text.IsNULLOrEmpty() )
        return 0;
    Int32 width = 0, height = 0;
    context.MeasureText( font, text, 0, width, height );
    return width < 0 ? 0 : width;
}

/** The fonts of the three kinds of text and what a style draws in */
struct SStyleFont
{
    CString font;
    bool faux;
};

SStyleFont
FontOf( CRichTextContent::ERunStyle style, const CRichTextLayout::CFonts& fonts )
{
    SStyleFont result;
    result.font = fonts.GetNormal();
    result.faux = false;
    if ( CRichTextContent::RUNSTYLE_HEADING == style )
    {
        if ( !fonts.GetHeading().IsNULLOrEmpty() )
            result.font = fonts.GetHeading();
        else
        if ( !fonts.GetBold().IsNULLOrEmpty() )
            result.font = fonts.GetBold();
        else
            result.faux = true;
    }
    else
    if ( CRichTextContent::RUNSTYLE_BOLD == style )
    {
        if ( !fonts.GetBold().IsNULLOrEmpty() )
            result.font = fonts.GetBold();
        else
            result.faux = true;
    }
    return result;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRichTextLayout::CFonts::CFonts( void )
    : m_normal()
    , m_bold()
    , m_heading()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextLayout::CFonts::CFonts( const CString& normal, const CString& bold, const CString& heading )
    : m_normal( normal )
    , m_bold( bold )
    , m_heading( heading )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextLayout::CFonts::GetNormal( void ) const
{GUCEF_TRACE;

    return m_normal;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextLayout::CFonts::GetBold( void ) const
{GUCEF_TRACE;

    return m_bold;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextLayout::CFonts::GetHeading( void ) const
{GUCEF_TRACE;

    return m_heading;
}

/*-------------------------------------------------------------------------*/

CRichTextLayout::CPlacedRun::CPlacedRun( void )
    : m_style( CRichTextContent::RUNSTYLE_NORMAL )
    , m_text()
    , m_font()
    , m_faux( false )
    , m_x( 0 )
    , m_width( 0 )
    , m_linkIndex( -1 )
    , m_level( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextLayout::CPlacedRun::CPlacedRun( CRichTextContent::ERunStyle style, const CString& text, const CString& font, bool faux, Int32 x, Int32 width, Int32 linkIndex, UInt32 level )
    : m_style( style )
    , m_text( text )
    , m_font( font )
    , m_faux( faux )
    , m_x( x )
    , m_width( width )
    , m_linkIndex( linkIndex )
    , m_level( level )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextContent::ERunStyle
CRichTextLayout::CPlacedRun::GetStyle( void ) const
{GUCEF_TRACE;

    return m_style;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextLayout::CPlacedRun::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextLayout::CPlacedRun::GetFont( void ) const
{GUCEF_TRACE;

    return m_font;
}

/*-------------------------------------------------------------------------*/

bool
CRichTextLayout::CPlacedRun::IsFaux( void ) const
{GUCEF_TRACE;

    return m_faux;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::CPlacedRun::GetX( void ) const
{GUCEF_TRACE;

    return m_x;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::CPlacedRun::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::CPlacedRun::GetRight( void ) const
{GUCEF_TRACE;

    return m_x + m_width;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::CPlacedRun::GetLinkIndex( void ) const
{GUCEF_TRACE;

    return m_linkIndex;
}

/*-------------------------------------------------------------------------*/

UInt32
CRichTextLayout::CPlacedRun::GetLevel( void ) const
{GUCEF_TRACE;

    return m_level;
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::CPlacedRun::Extend( const CString& text, Int32 width )
{GUCEF_TRACE;

    m_text += text;
    m_width += width;
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::CPlacedRun::SetText( const CString& text, Int32 width )
{GUCEF_TRACE;

    m_text = text;
    m_width = width;
}

/*-------------------------------------------------------------------------*/

CRichTextLayout::CPlacedLine::CPlacedLine( void )
    : m_top( 0 )
    , m_height( 0 )
    , m_contentLine( 0 )
    , m_runs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::CPlacedLine::GetTop( void ) const
{GUCEF_TRACE;

    return m_top;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::CPlacedLine::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

UInt32
CRichTextLayout::CPlacedLine::GetContentLine( void ) const
{GUCEF_TRACE;

    return m_contentLine;
}

/*-------------------------------------------------------------------------*/

const CRichTextLayout::TPlacedRunVector&
CRichTextLayout::CPlacedLine::GetRuns( void ) const
{GUCEF_TRACE;

    return m_runs;
}

/*-------------------------------------------------------------------------*/

CRichTextLayout::TPlacedRunVector&
CRichTextLayout::CPlacedLine::GetRuns( void )
{GUCEF_TRACE;

    return m_runs;
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::CPlacedLine::SetPlace( Int32 top, Int32 height, UInt32 contentLine )
{GUCEF_TRACE;

    m_top = top;
    m_height = height;
    m_contentLine = contentLine;
}

/*-------------------------------------------------------------------------*/

CString
CRichTextLayout::CPlacedLine::ToText( void ) const
{GUCEF_TRACE;

    CString text;
    for ( UInt32 i=0; i<(UInt32) m_runs.size(); ++i )
        text += m_runs[ i ].GetText();
    return text;
}

/*-------------------------------------------------------------------------*/

CRichTextLayout::CRichTextLayout( void )
    : m_lines()
    , m_linkTargets()
    , m_width( 0 )
    , m_height( 0 )
    , m_usedWidth( 0 )
    , m_lineHeight( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextLayout::CRichTextLayout( const CRichTextLayout& src )
    : m_lines( src.m_lines )
    , m_linkTargets( src.m_linkTargets )
    , m_width( src.m_width )
    , m_height( src.m_height )
    , m_usedWidth( src.m_usedWidth )
    , m_lineHeight( src.m_lineHeight )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextLayout::~CRichTextLayout()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextLayout&
CRichTextLayout::operator=( const CRichTextLayout& src )
{GUCEF_TRACE;

    if ( &src != this )
    {
        m_lines = src.m_lines;
        m_linkTargets = src.m_linkTargets;
        m_width = src.m_width;
        m_height = src.m_height;
        m_usedWidth = src.m_usedWidth;
        m_lineHeight = src.m_lineHeight;
    }
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::Clear( void )
{GUCEF_TRACE;

    m_lines.clear();
    m_linkTargets.clear();
    m_width = 0;
    m_height = 0;
    m_usedWidth = 0;
    m_lineHeight = 0;
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::EmitLine( CPlacedLine& line, UInt32 contentLine, Int32& y, CGUIContext& context )
{GUCEF_TRACE;

    // the spaces at the end of a broken line are not drawn
    TPlacedRunVector& runs = line.GetRuns();
    while ( !runs.empty() )
    {
        CPlacedRun& last = runs.back();
        CORE::CUtf8String holder = CORE::ToUtf8String( last.GetText() );
        const char* bytes = holder.C_String();
        UInt32 count = GUCEF_NULL != bytes ? (UInt32) strlen( bytes ) : 0;
        UInt32 trimmed = count;
        while ( trimmed > 0 && ' ' == bytes[ trimmed - 1 ] )
            --trimmed;
        if ( trimmed == count )
            break;
        if ( 0 == trimmed )
        {
            runs.pop_back();
            continue;
        }
        const CString shortened = FromBytes( bytes, trimmed );
        last.SetText( shortened, MeasureWidth( context, last.GetFont(), shortened ) + ( last.IsFaux() ? 1 : 0 ) );
        break;
    }
    line.SetPlace( y, m_lineHeight, contentLine );
    if ( !runs.empty() )
    {
        const Int32 right = runs.back().GetRight();
        if ( right > m_usedWidth )
            m_usedWidth = right;
    }
    m_lines.push_back( line );
    y += m_lineHeight;
    line = CPlacedLine();
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::Build( const CRichTextContent& content, CGUIContext& context, const CFonts& fonts, Int32 width )
{GUCEF_TRACE;

    Clear();
    m_width = width;
    const Int32 maxWidth = width > 0 ? width : NoLimit;

    // a line is as high as the highest of the fonts
    m_lineHeight = context.GetLineHeight( fonts.GetNormal() );
    const CString* others[] = { &fonts.GetBold(), &fonts.GetHeading() };
    for ( UInt32 f=0; f<2; ++f )
        if ( !others[ f ]->IsNULLOrEmpty() && context.GetLineHeight( *others[ f ] ) > m_lineHeight )
            m_lineHeight = context.GetLineHeight( *others[ f ] );
    if ( m_lineHeight < 1 )
        m_lineHeight = 1;

    Int32 y = 0;
    const CRichTextContent::TLineVector& lines = content.GetLines();
    for ( UInt32 l=0; l<(UInt32) lines.size(); ++l )
    {
        const CRichTextContent::TRunVector& runs = lines[ l ].GetRuns();
        CPlacedLine line;
        if ( runs.empty() )
        {
            EmitLine( line, l, y, context );
            continue;
        }

        // below a marker the broken lines start where the text after it starts
        Int32 hang = 0;
        if ( CRichTextContent::RUNSTYLE_MARKER == runs[ 0 ].GetStyle() )
            hang = MeasureWidth( context, FontOf( runs[ 0 ].GetStyle(), fonts ).font, runs[ 0 ].GetText() );
        Int32 x = 0;
        bool hasContent = false;

        for ( UInt32 r=0; r<(UInt32) runs.size(); ++r )
        {
            const CRichTextContent::CRun& run = runs[ r ];
            const SStyleFont styleFont = FontOf( run.GetStyle(), fonts );
            Int32 linkIndex = -1;
            if ( CRichTextContent::RUNSTYLE_LINK == run.GetStyle() )
            {
                linkIndex = (Int32) m_linkTargets.size();
                m_linkTargets.push_back( run.GetTarget() );
            }
            const Int32 fauxWidth = styleFont.faux ? 1 : 0;

            CORE::CUtf8String holder = CORE::ToUtf8String( run.GetText() );
            const char* bytes = holder.C_String();
            const UInt32 byteCount = GUCEF_NULL != bytes ? (UInt32) strlen( bytes ) : 0;
            UInt32 at = 0;
            while ( at < byteCount )
            {
                // a token: a word and the spaces after it, or a line break
                UInt32 end = at;
                const bool lineBreak = '\n' == bytes[ at ];
                UInt32 wordEnd = at;
                if ( lineBreak )
                {
                    end = at + 1;
                }
                else
                {
                    while ( end < byteCount && ' ' != bytes[ end ] && '\n' != bytes[ end ] )
                        ++end;
                    wordEnd = end;
                    while ( end < byteCount && ' ' == bytes[ end ] )
                        ++end;
                }
                if ( lineBreak )
                {
                    EmitLine( line, l, y, context );
                    x = hang;
                    hasContent = false;
                    at = end;
                    continue;
                }

                CString token = FromBytes( bytes + at, end - at );
                CString word = wordEnd == end ? token : FromBytes( bytes + at, wordEnd - at );
                Int32 wordWidth = MeasureWidth( context, styleFont.font, word ) + fauxWidth;

                if ( hasContent && x + wordWidth > maxWidth )
                {
                    EmitLine( line, l, y, context );
                    x = hang;
                    hasContent = false;
                }

                // a word wider than a whole line is broken between two letters
                while ( wordWidth > maxWidth - x && wordEnd > at )
                {
                    // the longest start of the word, in whole code points, that fits; one code point at least
                    const Int32 room = maxWidth - x;
                    UInt32 fitEnd = at;
                    UInt32 position = at;
                    while ( position < wordEnd )
                    {
                        UInt32 next = position + CodePointBytes( (unsigned char) bytes[ position ] );
                        if ( next > wordEnd )
                            next = wordEnd;
                        const Int32 candidateWidth = MeasureWidth( context, styleFont.font, FromBytes( bytes + at, next - at ) ) + fauxWidth;
                        if ( candidateWidth > room && fitEnd > at )
                            break;
                        fitEnd = next;
                        position = next;
                        if ( candidateWidth > room )
                            break;
                    }
                    if ( fitEnd >= wordEnd )
                        break;
                    const CString pieceText = FromBytes( bytes + at, fitEnd - at );
                    line.GetRuns().push_back( CPlacedRun( run.GetStyle(), pieceText, styleFont.font, styleFont.faux, x,
                                                          MeasureWidth( context, styleFont.font, pieceText ) + fauxWidth, linkIndex, run.GetLevel() ) );
                    EmitLine( line, l, y, context );
                    x = hang;
                    hasContent = false;
                    at = fitEnd;
                    token = FromBytes( bytes + at, end - at );
                    word = wordEnd == end ? token : FromBytes( bytes + at, wordEnd - at );
                    wordWidth = MeasureWidth( context, styleFont.font, word ) + fauxWidth;
                }

                const Int32 tokenWidth = ( wordEnd == end ? wordWidth : MeasureWidth( context, styleFont.font, token ) + fauxWidth );
                TPlacedRunVector& placedRuns = line.GetRuns();
                if ( !placedRuns.empty() )
                {
                    CPlacedRun& last = placedRuns.back();
                    if ( last.GetStyle() == run.GetStyle() && last.GetLinkIndex() == linkIndex && last.GetLevel() == run.GetLevel() && last.GetFont() == styleFont.font &&
                         last.GetRight() == x )
                    {
                        last.Extend( token, tokenWidth );
                        x += tokenWidth;
                        hasContent = true;
                        at = end;
                        continue;
                    }
                }
                placedRuns.push_back( CPlacedRun( run.GetStyle(), token, styleFont.font, styleFont.faux, x, tokenWidth, linkIndex, run.GetLevel() ) );
                x += tokenWidth;
                hasContent = true;
                at = end;
            }
        }
        EmitLine( line, l, y, context );
    }
    m_height = y;
}

/*-------------------------------------------------------------------------*/

const CRichTextLayout::TPlacedLineVector&
CRichTextLayout::GetLines( void ) const
{GUCEF_TRACE;

    return m_lines;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::GetContentHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::GetUsedWidth( void ) const
{GUCEF_TRACE;

    return m_usedWidth;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::GetLineHeight( void ) const
{GUCEF_TRACE;

    return m_lineHeight;
}

/*-------------------------------------------------------------------------*/

CString
CRichTextLayout::ToText( void ) const
{GUCEF_TRACE;

    CString text;
    for ( UInt32 i=0; i<(UInt32) m_lines.size(); ++i )
    {
        if ( i > 0 )
            text += "\n";
        text += m_lines[ i ].ToText();
    }
    return text;
}

/*-------------------------------------------------------------------------*/

UInt32
CRichTextLayout::GetLinkCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_linkTargets.size();
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextLayout::GetLinkTarget( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_linkTargets.size() ? m_linkTargets[ index ] : CString::Empty;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::GetLineAt( Int32 y ) const
{GUCEF_TRACE;

    if ( y < 0 || m_lineHeight <= 0 )
        return -1;
    const Int32 index = y / m_lineHeight;
    return index < (Int32) m_lines.size() ? index : -1;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextLayout::GetLinkAt( Int32 x, Int32 y ) const
{GUCEF_TRACE;

    const Int32 lineIndex = GetLineAt( y );
    if ( lineIndex < 0 )
        return -1;
    const TPlacedRunVector& runs = m_lines[ (UInt32) lineIndex ].GetRuns();
    for ( UInt32 r=0; r<(UInt32) runs.size(); ++r )
        if ( runs[ r ].GetLinkIndex() >= 0 && x >= runs[ r ].GetX() && x < runs[ r ].GetRight() )
            return runs[ r ].GetLinkIndex();
    return -1;
}

/*-------------------------------------------------------------------------*/

void
CRichTextLayout::GetLinkRects( UInt32 index, GUCEF::vector< CRect >& rects ) const
{GUCEF_TRACE;

    for ( UInt32 l=0; l<(UInt32) m_lines.size(); ++l )
    {
        const CPlacedLine& line = m_lines[ l ];
        for ( UInt32 r=0; r<(UInt32) line.GetRuns().size(); ++r )
            if ( line.GetRuns()[ r ].GetLinkIndex() == (Int32) index )
                rects.push_back( CRect( line.GetRuns()[ r ].GetX(), line.GetTop(), line.GetRuns()[ r ].GetWidth(), line.GetHeight() ) );
    }
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
