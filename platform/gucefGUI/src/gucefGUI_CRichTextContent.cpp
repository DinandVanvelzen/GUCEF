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

#ifndef GUCEF_GUI_CHELPMARKUPPARSER_H
#include "gucefGUI_CHelpMarkupParser.h"
#define GUCEF_GUI_CHELPMARKUPPARSER_H
#endif /* GUCEF_GUI_CHELPMARKUPPARSER_H ? */

#ifndef GUCEF_GUI_CIHELPSOURCE_H
#include "gucefGUI_CIHelpSource.h"
#define GUCEF_GUI_CIHELPSOURCE_H
#endif /* GUCEF_GUI_CIHELPSOURCE_H ? */

#include "gucefGUI_CRichTextContent.h"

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

bool
IsListBlock( CHelpDocument::EBlockKind kind )
{
    return CHelpDocument::BLOCK_BULLET == kind || CHelpDocument::BLOCK_DEFINITION == kind || CHelpDocument::BLOCK_TABLE_ROW == kind;
}

/** A blank line at the end of the lines */
void
AddBlankLine( CRichTextContent::TLineVector& lines )
{
    lines.push_back( CRichTextContent::CLine() );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CRichTextContent::CRun::CRun( void )
    : m_style( RUNSTYLE_NORMAL )
    , m_text()
    , m_target()
    , m_level( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextContent::CRun::CRun( ERunStyle style, const CString& text )
    : m_style( style )
    , m_text( text )
    , m_target()
    , m_level( 0 )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextContent::ERunStyle
CRichTextContent::CRun::GetStyle( void ) const
{GUCEF_TRACE;

    return m_style;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextContent::CRun::GetText( void ) const
{GUCEF_TRACE;

    return m_text;
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::CRun::SetText( const CString& text )
{GUCEF_TRACE;

    m_text = text;
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::CRun::AppendText( const CString& text )
{GUCEF_TRACE;

    m_text += text;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextContent::CRun::GetTarget( void ) const
{GUCEF_TRACE;

    return m_target;
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::CRun::SetTarget( const CString& target )
{GUCEF_TRACE;

    m_target = target;
}

/*-------------------------------------------------------------------------*/

UInt32
CRichTextContent::CRun::GetLevel( void ) const
{GUCEF_TRACE;

    return m_level;
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::CRun::SetLevel( UInt32 level )
{GUCEF_TRACE;

    m_level = level;
}

/*-------------------------------------------------------------------------*/

CRichTextContent::CLine::CLine( void )
    : m_runs()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

const CRichTextContent::TRunVector&
CRichTextContent::CLine::GetRuns( void ) const
{GUCEF_TRACE;

    return m_runs;
}

/*-------------------------------------------------------------------------*/

bool
CRichTextContent::CLine::IsBlank( void ) const
{GUCEF_TRACE;

    return m_runs.empty();
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::CLine::AddRun( const CRun& run )
{GUCEF_TRACE;

    if ( run.GetText().IsNULLOrEmpty() )
        return;

    // neighbours of one style are one run (the text of two plain spans that were split on a marker that was not one)
    if ( !m_runs.empty() )
    {
        CRun& last = m_runs.back();
        if ( last.GetStyle() == run.GetStyle() && last.GetTarget() == run.GetTarget() && last.GetLevel() == run.GetLevel() &&
             RUNSTYLE_LINK != run.GetStyle() && RUNSTYLE_MARKER != run.GetStyle() )
        {
            last.AppendText( run.GetText() );
            return;
        }
    }
    m_runs.push_back( run );
}

/*-------------------------------------------------------------------------*/

CString
CRichTextContent::CLine::ToText( void ) const
{GUCEF_TRACE;

    CString text;
    for ( UInt32 i=0; i<(UInt32) m_runs.size(); ++i )
        text += m_runs[ i ].GetText();
    return text;
}

/*-------------------------------------------------------------------------*/

CRichTextContent::CRichTextContent( void )
    : m_lines()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextContent::CRichTextContent( const CRichTextContent& src )
    : m_lines( src.m_lines )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextContent::~CRichTextContent()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CRichTextContent&
CRichTextContent::operator=( const CRichTextContent& src )
{GUCEF_TRACE;

    if ( &src != this )
        m_lines = src.m_lines;
    return *this;
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::Clear( void )
{GUCEF_TRACE;

    m_lines.clear();
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::AddSpans( CLine& line, const CString& text, ERunStyle baseStyle, UInt32 level, const CIHelpSource* source )
{GUCEF_TRACE;

    CHelpMarkupParser::TSpanVector spans;
    CHelpMarkupParser::ParseInline( text, spans );
    for ( UInt32 i=0; i<(UInt32) spans.size(); ++i )
    {
        const CHelpMarkupParser::TSpan& span = spans[ i ];
        CRun run;
        switch ( span.kind )
        {
            case CHelpMarkupParser::SPAN_BOLD:
            {
                run = CRun( RUNSTYLE_HEADING == baseStyle ? RUNSTYLE_HEADING : RUNSTYLE_BOLD, span.text );
                run.SetLevel( level );
                break;
            }
            case CHelpMarkupParser::SPAN_LINK:
            {
                // the label, else the title of the topic, else its id
                CString label = span.text;
                if ( label.IsNULLOrEmpty() )
                    label = GUCEF_NULL != source ? source->GetTopicTitle( span.target ) : span.target;
                run = CRun( RUNSTYLE_LINK, label );
                run.SetTarget( span.target );
                break;
            }
            case CHelpMarkupParser::SPAN_TEXT:
            default:
            {
                run = CRun( baseStyle, span.text );
                run.SetLevel( level );
                break;
            }
        }
        line.AddRun( run );
    }
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::SetBlocks( const CHelpDocument::TBlockVector& blocks, const CIHelpSource* source )
{GUCEF_TRACE;

    m_lines.clear();
    bool inList = false;            // the last block was a bullet, a definition or a table row
    bool blankLineEnded = true;     // the lines so far end with a blank line, or there are none
    for ( UInt32 b=0; b<(UInt32) blocks.size(); ++b )
    {
        const CHelpDocument::TBlock& block = blocks[ b ];
        const bool listBlock = IsListBlock( block.kind );
        if ( inList && !listBlock )
        {
            // a list ends with a blank line
            AddBlankLine( m_lines );
            blankLineEnded = true;
        }
        inList = listBlock;
        switch ( block.kind )
        {
            case CHelpDocument::BLOCK_HEADING:
            {
                if ( !blankLineEnded )
                    AddBlankLine( m_lines );
                CLine line;
                AddSpans( line, block.text, RUNSTYLE_HEADING, block.level, source );
                m_lines.push_back( line );
                blankLineEnded = false;
                break;
            }
            case CHelpDocument::BLOCK_BULLET:
            {
                CLine line;
                line.AddRun( CRun( RUNSTYLE_MARKER, "- " ) );
                AddSpans( line, block.text, RUNSTYLE_NORMAL, 0, source );
                m_lines.push_back( line );
                blankLineEnded = false;
                break;
            }
            case CHelpDocument::BLOCK_DEFINITION:
            {
                CLine line;
                AddSpans( line, block.term, RUNSTYLE_BOLD, 0, source );
                line.AddRun( CRun( RUNSTYLE_NORMAL, ": " ) );
                AddSpans( line, block.text, RUNSTYLE_NORMAL, 0, source );
                m_lines.push_back( line );
                blankLineEnded = false;
                break;
            }
            case CHelpDocument::BLOCK_TABLE_ROW:
            {
                CLine line;
                for ( UInt32 c=0; c<(UInt32) block.cells.size(); ++c )
                {
                    if ( c > 0 )
                        line.AddRun( CRun( RUNSTYLE_NORMAL, " | " ) );
                    AddSpans( line, block.cells[ c ], RUNSTYLE_NORMAL, 0, source );
                }
                m_lines.push_back( line );
                blankLineEnded = false;
                break;
            }
            case CHelpDocument::BLOCK_NOTE:
            {
                CLine line;
                line.AddRun( CRun( RUNSTYLE_MARKER, "Note: " ) );
                AddSpans( line, block.text, RUNSTYLE_NORMAL, 0, source );
                m_lines.push_back( line );
                AddBlankLine( m_lines );
                blankLineEnded = true;
                break;
            }
            case CHelpDocument::BLOCK_PARAGRAPH:
            default:
            {
                CLine line;
                AddSpans( line, block.text, RUNSTYLE_NORMAL, 0, source );
                m_lines.push_back( line );
                AddBlankLine( m_lines );
                blankLineEnded = true;
                break;
            }
        }
    }

    // no blank line after the last line
    while ( !m_lines.empty() && m_lines.back().IsBlank() )
        m_lines.pop_back();
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::SetMarkup( const CString& markup, const CIHelpSource* source )
{GUCEF_TRACE;

    CHelpDocument::TBlockVector blocks;
    CHelpMarkupParser::ParseBlocks( markup, blocks );
    SetBlocks( blocks, source );
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::SetPlainText( const CString& text )
{GUCEF_TRACE;

    m_lines.clear();
    if ( text.IsNULLOrEmpty() )
        return;
    const CString::StringVector parts = text.ParseElements( '\n', true );
    for ( UInt32 i=0; i<(UInt32) parts.size(); ++i )
    {
        CLine line;
        line.AddRun( CRun( RUNSTYLE_NORMAL, parts[ i ] ) );
        m_lines.push_back( line );
    }
}

/*-------------------------------------------------------------------------*/

const CRichTextContent::TLineVector&
CRichTextContent::GetLines( void ) const
{GUCEF_TRACE;

    return m_lines;
}

/*-------------------------------------------------------------------------*/

CString
CRichTextContent::ToPlainText( void ) const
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
CRichTextContent::GetLinkCount( void ) const
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 l=0; l<(UInt32) m_lines.size(); ++l )
        for ( UInt32 r=0; r<(UInt32) m_lines[ l ].GetRuns().size(); ++r )
            if ( RUNSTYLE_LINK == m_lines[ l ].GetRuns()[ r ].GetStyle() )
                ++count;
    return count;
}

/*-------------------------------------------------------------------------*/

void
CRichTextContent::CollectLinkTargets( TStringVector& targets ) const
{GUCEF_TRACE;

    for ( UInt32 l=0; l<(UInt32) m_lines.size(); ++l )
        for ( UInt32 r=0; r<(UInt32) m_lines[ l ].GetRuns().size(); ++r )
            if ( RUNSTYLE_LINK == m_lines[ l ].GetRuns()[ r ].GetStyle() )
                targets.push_back( m_lines[ l ].GetRuns()[ r ].GetTarget() );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextContent::IsEmpty( void ) const
{GUCEF_TRACE;

    return m_lines.empty();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
