/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;



/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

typedef CORE::CString TString;
typedef GUCEF::vector< TString > TStrings;

/** The glyphs of the test font are 6 pixels wide and 9 high */
const Int32 GlyphWidth = 6;
const Int32 GlyphHeight = 9;

/** A body of every kind of block: a heading, a paragraph with a link and bold text, bullets, a definition, a table row, a note */
const char* const SampleMarkup =
    "# Release notes\n"
    "New in this version, see [[notes.old|the old notes]] and **bold** text.\n"
    "- fast\n"
    "- small\n"
    "Size :: 10 **MB**\n"
    "| a | b |\n"
    "> careful here\n"
    "\n"
    "Last paragraph.\n";

/** What the plain text of the help viewer was before the text was composed in CRichTextContent: the blocks, written out as text */
TString
ReferencePlainText( const GUI::CHelpDocument& document, const GUI::CIHelpSource* source )
{
    TString out;
    bool inList = false;
    bool blankLineEnded = true;
    for ( UInt32 b=0; b<(UInt32) document.blocks.size(); ++b )
    {
        const GUI::CHelpDocument::TBlock& block = document.blocks[ b ];
        const bool listBlock = GUI::CHelpDocument::BLOCK_BULLET == block.kind || GUI::CHelpDocument::BLOCK_DEFINITION == block.kind || GUI::CHelpDocument::BLOCK_TABLE_ROW == block.kind;
        if ( inList && !listBlock )
        {
            out += "\n";
            blankLineEnded = true;
        }
        inList = listBlock;
        switch ( block.kind )
        {
            case GUI::CHelpDocument::BLOCK_HEADING:
            {
                if ( !blankLineEnded )
                    out += "\n";
                out += GUI::CHelpMarkupParser::ToPlainText( block.text, source ) + "\n";
                blankLineEnded = false;
                break;
            }
            case GUI::CHelpDocument::BLOCK_BULLET:
            {
                out += "- " + GUI::CHelpMarkupParser::ToPlainText( block.text, source ) + "\n";
                blankLineEnded = false;
                break;
            }
            case GUI::CHelpDocument::BLOCK_DEFINITION:
            {
                out += GUI::CHelpMarkupParser::ToPlainText( block.term, source ) + ": " + GUI::CHelpMarkupParser::ToPlainText( block.text, source ) + "\n";
                blankLineEnded = false;
                break;
            }
            case GUI::CHelpDocument::BLOCK_TABLE_ROW:
            {
                TString row;
                for ( UInt32 c=0; c<(UInt32) block.cells.size(); ++c )
                    row += ( 0 == c ? TString() : TString( " | " ) ) + GUI::CHelpMarkupParser::ToPlainText( block.cells[ c ], source );
                out += row + "\n";
                blankLineEnded = false;
                break;
            }
            case GUI::CHelpDocument::BLOCK_NOTE:
            {
                out += "Note: " + GUI::CHelpMarkupParser::ToPlainText( block.text, source ) + "\n\n";
                blankLineEnded = true;
                break;
            }
            case GUI::CHelpDocument::BLOCK_PARAGRAPH:
            default:
            {
                out += GUI::CHelpMarkupParser::ToPlainText( block.text, source ) + "\n\n";
                blankLineEnded = true;
                break;
            }
        }
    }
    UInt32 length = out.Length();
    while ( length > 0 && '\n' == out[ length - 1 ] )
        --length;
    return out.SubstrFromRange( 0, length );
}

/** The lines a text is broken into when every glyph is 6 pixels wide and a line holds 'perLine' of them: words kept whole */
TStrings
ReferenceWrap( const TString& text, UInt32 perLine )
{
    TStrings lines;
    const TStrings words = text.ParseElements( ' ', false );
    TString line;
    for ( UInt32 i=0; i<(UInt32) words.size(); ++i )
    {
        if ( !line.IsNULLOrEmpty() && line.Length() + 1 + words[ i ].Length() > perLine )
        {
            lines.push_back( line );
            line.Clear();
        }
        line += ( line.IsNULLOrEmpty() ? TString() : TString( " " ) ) + words[ i ];
    }
    if ( !line.IsNULLOrEmpty() )
        lines.push_back( line );
    return lines;
}

TString
Join( const TStrings& lines, const TString& separator )
{
    TString joined;
    for ( UInt32 i=0; i<(UInt32) lines.size(); ++i )
        joined += ( 0 == i ? TString() : separator ) + lines[ i ];
    return joined;
}

/** The text of the lines of a layout */
TStrings
LayoutLines( const GUI::CRichTextLayout& layout )
{
    TStrings lines;
    for ( UInt32 i=0; i<(UInt32) layout.GetLines().size(); ++i )
        lines.push_back( layout.GetLines()[ i ].ToText() );
    return lines;
}

/** The clipboard of the tests */
TString g_clipboard;

bool
WriteTestClipboard( const char* text )
{
    g_clipboard = GUCEF_NULL != text ? text : "";
    return true;
}

/** A view of 224 x 120 at (10, 10): a text area of 200 pixels, 33 glyphs wide, a bar of 16 and 4 pixels of padding */
class CViewScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    GUI::CRichTextView* view;

    CViewScene( bool boldFont = true, Int32 width = 224, Int32 height = 120 )
        : contextPtr( CreateFormContext() ), context( GUCEF_NULL ), screen( GUCEF_NULL ), view( GUCEF_NULL )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        context->RegisterFont( "TestBold", MakeTestFont( GlyphWidth, GlyphHeight ) );
        screen = MakeScreen( context );
        view = static_cast< GUI::CRichTextView* >( context->CreateWidget( "RichTextView", "Notes", screen ) );
        view->SetProperty( "Position", "0,10 0,10" );
        view->SetProperty( "Size", "0," + CORE::Int32ToString( width ) + " 0," + CORE::Int32ToString( height ) );
        if ( boldFont )
            view->SetProperty( "BoldFont", "TestBold" );
        context->FlushChanges();
    }

    /** The point of a rectangle of the text (relative to the text) in the coordinates of the context */
    void Point( const GUI::CRect& rect, Int32& x, Int32& y ) const
    {
        const GUI::CRect text = view->GetTextRect();
        x = view->GetRect().left + text.left + rect.left + rect.width / 2;
        y = view->GetRect().top + text.top + rect.top + rect.height / 2 - view->GetScrollPosition();
    }
};

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

UInt32
CountColour( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect, const GUI::CColour& colour )
{
    UInt32 count = 0;
    for ( Int32 y=rect.top; y<rect.Bottom(); ++y )
        for ( Int32 x=rect.left; x<rect.Right(); ++x )
        {
            const GUI::CColour pixel = PixelAt( pixels, x, y );
            if ( pixel.r == colour.r && pixel.g == colour.g && pixel.b == colour.b )
                ++count;
        }
    return count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiRichTextViewTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.RichTextView" );

    GUCEF_TESTFW_TESTCASE( "RichTextContent: the blocks of a document become lines of runs; their text is what the help viewer showed, for every kind of block, with and without a source for the titles of links" )
    try
    {
        TString error;
        GUI::CHelpCatalogue* catalogue = GUCEF_NEW GUI::CHelpCatalogue();
        GUI::THelpSourcePtr source = catalogue->CreateSharedPtr();
        ASSERT_TRUE( catalogue->AddDocumentText( "@id test.b\n@title Beta\n\nThe second.\n", "b.help", error ) );

        GUI::CHelpDocument::TBlockVector blocks;
        GUI::CHelpMarkupParser::ParseBlocks( SampleMarkup, blocks );
        ASSERT_TRUE( 8 == blocks.size() );
        GUI::CHelpDocument sample;
        sample.id = "sample";
        sample.title = "Sample";
        sample.blocks = blocks;
        const TString golden = "Release notes\nNew in this version, see the old notes and bold text.\n\n- fast\n- small\nSize: 10 MB\na | b\n\nNote: careful here\n\nLast paragraph.";
        ASSERT_TRUE( golden == ReferencePlainText( sample, GUCEF_NULL ) );
        ASSERT_TRUE( golden == sample.ToPlainText( GUCEF_NULL ) );

        GUI::CRichTextContent content;
        content.SetBlocks( blocks, GUCEF_NULL );
        ASSERT_TRUE( golden == content.ToPlainText() && !content.IsEmpty() );
        GUI::CRichTextContent fromMarkup;
        fromMarkup.SetMarkup( SampleMarkup, GUCEF_NULL );
        ASSERT_TRUE( golden == fromMarkup.ToPlainText() );

        // the lines: a heading, a paragraph with a link and bold text, a blank line, bullets with a marker
        const GUI::CRichTextContent::TLineVector& lines = content.GetLines();
        ASSERT_TRUE( 11 == lines.size() );
        ASSERT_TRUE( 1 == lines[ 0 ].GetRuns().size() && GUI::CRichTextContent::RUNSTYLE_HEADING == lines[ 0 ].GetRuns()[ 0 ].GetStyle() && 1 == lines[ 0 ].GetRuns()[ 0 ].GetLevel() );
        const GUI::CRichTextContent::TRunVector& paragraph = lines[ 1 ].GetRuns();
        ASSERT_TRUE( 5 == paragraph.size() && "New in this version, see " == paragraph[ 0 ].GetText() && GUI::CRichTextContent::RUNSTYLE_LINK == paragraph[ 1 ].GetStyle() );
        ASSERT_TRUE( "the old notes" == paragraph[ 1 ].GetText() && "notes.old" == paragraph[ 1 ].GetTarget() && GUI::CRichTextContent::RUNSTYLE_BOLD == paragraph[ 3 ].GetStyle() && "bold" == paragraph[ 3 ].GetText() );
        ASSERT_TRUE( lines[ 2 ].IsBlank() && !lines[ 1 ].IsBlank() );
        ASSERT_TRUE( 2 == lines[ 3 ].GetRuns().size() && GUI::CRichTextContent::RUNSTYLE_MARKER == lines[ 3 ].GetRuns()[ 0 ].GetStyle() && "- " == lines[ 3 ].GetRuns()[ 0 ].GetText() );
        ASSERT_TRUE( GUI::CRichTextContent::RUNSTYLE_BOLD == lines[ 5 ].GetRuns()[ 0 ].GetStyle() && "Size" == lines[ 5 ].GetRuns()[ 0 ].GetText() );
        ASSERT_TRUE( "Note: careful here" == lines[ 8 ].ToText() && GUI::CRichTextContent::RUNSTYLE_MARKER == lines[ 8 ].GetRuns()[ 0 ].GetStyle() );
        ASSERT_TRUE( 1 == content.GetLinkCount() );
        TStrings targets;
        content.CollectLinkTargets( targets );
        ASSERT_TRUE( 1 == targets.size() && "notes.old" == targets[ 0 ] );

        // the titles of links without a label: the source, else the id; the same text as the help document
        const char* const texts[] = {
            "# One\n# Two\nA paragraph [[test.b]] and [[test.z]].\n",
            "- one **bold** item\n- two\n\nAfter the list.\n> a note\n> another note\n# Heading after a note\n",
            "| a | [[test.b|link]] | c |\n| 1 | 2 | 3 |\nText\n",
            "Only a paragraph.\n",
            "Term :: [[test.b]]\nOther term :: plain\n# Heading\n",
            "Caf\xC3\xA9 au lait **cr\xC3\xA8me** [[test.b|\xC3\xA0 la carte]]\n- \xC3\xA9t\xC3\xA9\n" };
        for ( UInt32 i=0; i<sizeof( texts ) / sizeof( texts[ 0 ] ); ++i )
        {
            GUI::CHelpDocument document;
            GUI::CHelpMarkupParser::ParseBlocks( texts[ i ], document.blocks );
            const GUI::CIHelpSource* sources[] = { GUCEF_NULL, source.GetPointerAlways() };
            for ( UInt32 s=0; s<2; ++s )
            {
                GUI::CRichTextContent c;
                c.SetBlocks( document.blocks, sources[ s ] );
                ASSERT_TRUE( ReferencePlainText( document, sources[ s ] ) == document.ToPlainText( sources[ s ] ) );
                ASSERT_TRUE( ReferencePlainText( document, sources[ s ] ) == c.ToPlainText() );
            }
        }
        GUI::CHelpDocument linked;
        GUI::CHelpMarkupParser::ParseBlocks( "A paragraph [[test.b]] and [[test.z]].\n", linked.blocks );
        ASSERT_TRUE( "A paragraph Beta and test.z." == linked.ToPlainText( source.GetPointerAlways() ) && "A paragraph test.b and test.z." == linked.ToPlainText( GUCEF_NULL ) );

        // nothing, and a text without markup
        GUI::CRichTextContent none;
        none.SetBlocks( GUI::CHelpDocument::TBlockVector(), GUCEF_NULL );
        ASSERT_TRUE( none.IsEmpty() && none.ToPlainText().IsNULLOrEmpty() && 0 == none.GetLinkCount() );
        none.SetPlainText( "one **two**\n\nthree" );
        ASSERT_TRUE( 3 == none.GetLines().size() && none.GetLines()[ 1 ].IsBlank() && "one **two**\n\nthree" == none.ToPlainText() && 0 == none.GetLinkCount() );
        none.Clear();
        ASSERT_TRUE( none.IsEmpty() );
        GUI::CRichTextContent copy( content );
        none = copy;
        ASSERT_TRUE( golden == none.ToPlainText() && golden == copy.ToPlainText() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RichTextView: a registered widget type; the text from the markup property, the markup, the blocks of a document and as it is; Text says what the reader sees" )
    try
    {
        GUI::CWidgetTypeRegistry& registry = GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry();
        const char* const properties[] = { "Markup", "Text", "Font", "BoldFont", "HeadingFont", "TextColour", "TitleColour", "LinkColour", "HoverColour", "SelectionColour", "Padding",
                                           "ScrollPosition", "ScrollStep", "ScrollBarWidth", "TrackColour", "ThumbColour", "ThumbHovered", "HoverIndex", "FocusedLink", "Clip", "Focusable" };
        for ( UInt32 i=0; i<sizeof( properties ) / sizeof( properties[ 0 ] ); ++i )
            ASSERT_TRUE( GUCEF_NULL != registry.FindProperty( "RichTextView", properties[ i ] ) );
        ASSERT_TRUE( CORE::CString( "RichTextView" ) == GUI::CRichTextView::GetRegisteredTypeName() );

        CViewScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.view );
        GUI::CRichTextView* view = scene.view;
        ASSERT_TRUE( "RichTextView" == view->GetType() && view->GetBoolProperty( "Focusable" ) && view->GetBoolProperty( "Clip" ) && view->GetPlainText().IsNULLOrEmpty() );
        const TString golden = "Release notes\nNew in this version, see the old notes and bold text.\n\n- fast\n- small\nSize: 10 MB\na | b\n\nNote: careful here\n\nLast paragraph.";

        // the property
        ASSERT_TRUE( view->SetProperty( "Markup", SampleMarkup ) );
        ASSERT_TRUE( golden == view->GetPlainText() && golden == view->GetProperty( "Text" ) && 1 == view->GetLinkCount() && "notes.old" == view->GetLinkTarget( 0 ) );

        // the method; the property says it too
        view->SetPlainText( "x" );
        view->SetMarkup( "# A\nB [[c.d]]\n" );
        ASSERT_TRUE( "A\nB c.d" == view->GetPlainText() && "A\nB c.d" == view->GetProperty( "Text" ) && "# A\nB [[c.d]]\n" == view->GetProperty( "Markup" ) );

        // the blocks of a document, with the titles of the links from the source
        GUI::CHelpCatalogue* catalogue = GUCEF_NEW GUI::CHelpCatalogue();
        GUI::THelpSourcePtr source = catalogue->CreateSharedPtr();
        TString error;
        ASSERT_TRUE( catalogue->AddDocumentText( "@id c.d\n@title The title\n\nText.\n", "cd.help", error ) );
        view->SetMarkup( "# A\nB [[c.d]]\n", source.GetPointerAlways() );
        ASSERT_TRUE( "A\nB The title" == view->GetPlainText() && "The title" == view->GetLayout().GetLines()[ 1 ].GetRuns()[ 1 ].GetText() );
        GUI::CHelpDocument document;
        GUI::CHelpMarkupParser::ParseBlocks( SampleMarkup, document.blocks );
        view->SetBlocks( document.blocks, GUCEF_NULL );
        ASSERT_TRUE( golden == view->GetPlainText() && golden == view->GetProperty( "Text" ) && golden == view->GetContent().ToPlainText() );

        // a text as it is: no markup read; it replaces what was there
        view->SetProperty( "Text", "**not bold** [[nor.link]]\nsecond" );
        ASSERT_TRUE( "**not bold** [[nor.link]]\nsecond" == view->GetPlainText() && 0 == view->GetLinkCount() && 2 == view->GetLayout().GetLines().size() );
        ASSERT_TRUE( "**not bold** [[nor.link]]\nsecond" == view->GetProperty( "Text" ) );
        view->SetPlainText( "" );
        ASSERT_TRUE( view->GetPlainText().IsNULLOrEmpty() && view->GetLayout().GetLines().empty() && !view->IsScrollable() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RichTextView: text is wrapped to the width by words, a long word is broken between letters, a bullet continues below its text, bold and headings have their font, the width changes the lines" )
    try
    {
        CViewScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.view );
        GUI::CRichTextView* view = scene.view;
        ASSERT_TRUE( GUI::CRect( 4, 4, 200, 112 ) == view->GetTextRect() && GUI::CRect( 208, 0, 16, 120 ) == view->GetTrackRect() );

        // words that fit are never split: the same lines as a plain greedy wrap of 33 glyphs
        const TString words = "alpha beta gamma delta epsilon zeta eta theta iota kappa lambda mu nu xi omicron pi rho sigma tau upsilon phi chi psi omega";
        view->SetMarkup( words );
        const TStrings expected = ReferenceWrap( words, 33 );
        const TStrings lines = LayoutLines( view->GetLayout() );
        ASSERT_TRUE( expected.size() > 2 && expected == lines );
        ASSERT_TRUE( (Int32) expected.size() * GlyphHeight == view->GetLayout().GetContentHeight() && GlyphHeight == view->GetLayout().GetLineHeight() );
        for ( UInt32 i=0; i<(UInt32) view->GetLayout().GetLines().size(); ++i )
        {
            const GUI::CRichTextLayout::CPlacedLine& line = view->GetLayout().GetLines()[ i ];
            ASSERT_TRUE( (Int32) i * GlyphHeight == line.GetTop() && 0 == line.GetRuns()[ 0 ].GetX() && line.GetRuns().back().GetRight() <= 200 );
        }
        ASSERT_TRUE( view->GetLayout().GetUsedWidth() <= 200 && view->GetLayout().GetUsedWidth() > 150 );

        // a narrower view: more lines, rebuilt without asking
        view->SetProperty( "Size", "0,124 0,120" );
        scene.context->FlushChanges();
        ASSERT_TRUE( GUI::CRect( 4, 4, 100, 112 ) == view->GetTextRect() );
        const TStrings narrow = LayoutLines( view->GetLayout() );
        ASSERT_TRUE( ReferenceWrap( words, 16 ) == narrow && narrow.size() > expected.size() );
        view->SetProperty( "Size", "0,224 0,120" );
        scene.context->FlushChanges();
        ASSERT_TRUE( expected == LayoutLines( view->GetLayout() ) );

        // a word wider than the line is broken between two letters: 33, 33 and 4 glyphs
        TString longWord;
        for ( UInt32 i=0; i<70; ++i )
            longWord += "x";
        view->SetMarkup( longWord );
        TStrings broken = LayoutLines( view->GetLayout() );
        ASSERT_TRUE( 3 == broken.size() && 33 == broken[ 0 ].Length() && 33 == broken[ 1 ].Length() && 4 == broken[ 2 ].Length() );
        ASSERT_TRUE( Join( broken, "" ) == longWord );
        // after other words: the word goes to a line of its own first
        view->SetMarkup( "ab " + longWord + " cd" );
        broken = LayoutLines( view->GetLayout() );
        ASSERT_TRUE( 4 == broken.size() && "ab" == broken[ 0 ] && 33 == broken[ 1 ].Length() && 33 == broken[ 2 ].Length() && "xxxx cd" == broken[ 3 ] );

        // letters of more than one byte are never cut in two
        TString accents;
        for ( UInt32 i=0; i<40; ++i )
            accents += "\xC3\xA9";
        view->SetPlainText( accents );
        broken = LayoutLines( view->GetLayout() );
        ASSERT_TRUE( 2 == broken.size() && 33 == broken[ 0 ].Length() && 7 == broken[ 1 ].Length() && accents == Join( broken, "" ) );

        // a bullet continues below its text, not below its marker
        view->SetMarkup( "- alpha beta gamma delta epsilon zeta eta theta iota kappa lambda mu nu\n- short\n" );
        const GUI::CRichTextLayout& bullets = view->GetLayout();
        ASSERT_TRUE( 4 == bullets.GetLines().size() && 2 == bullets.GetLines()[ 0 ].GetRuns().size() && 0 == bullets.GetLines()[ 0 ].GetRuns()[ 0 ].GetX() );
        ASSERT_TRUE( 2 * GlyphWidth == bullets.GetLines()[ 0 ].GetRuns()[ 1 ].GetX() && 2 * GlyphWidth == bullets.GetLines()[ 1 ].GetRuns()[ 0 ].GetX() && 2 * GlyphWidth == bullets.GetLines()[ 2 ].GetRuns()[ 0 ].GetX() );
        ASSERT_TRUE( 0 == bullets.GetLines()[ 0 ].GetContentLine() && 0 == bullets.GetLines()[ 2 ].GetContentLine() && 1 == bullets.GetLines()[ 3 ].GetContentLine() && 0 == bullets.GetLines()[ 3 ].GetRuns()[ 0 ].GetX() );
        ASSERT_TRUE( "zeta eta theta iota kappa" == bullets.GetLines()[ 1 ].ToText() && "lambda mu nu" == bullets.GetLines()[ 2 ].ToText() );

        // bold has a font of its own (6 pixels a glyph here); the heading takes the bold font
        view->SetMarkup( "# Head\nplain **bold** plain\n" );
        const GUI::CRichTextLayout::TPlacedRunVector& headRuns = view->GetLayout().GetLines()[ 0 ].GetRuns();
        ASSERT_TRUE( 1 == headRuns.size() && "TestBold" == headRuns[ 0 ].GetFont() && !headRuns[ 0 ].IsFaux() && 24 == headRuns[ 0 ].GetWidth() && 1 == headRuns[ 0 ].GetLevel() );
        const GUI::CRichTextLayout::TPlacedRunVector& mixed = view->GetLayout().GetLines()[ 1 ].GetRuns();
        ASSERT_TRUE( 3 == mixed.size() && "plain " == mixed[ 0 ].GetText() && "bold" == mixed[ 1 ].GetText() && " plain" == mixed[ 2 ].GetText() );
        ASSERT_TRUE( 36 == mixed[ 1 ].GetX() && 24 == mixed[ 1 ].GetWidth() && "TestBold" == mixed[ 1 ].GetFont() && !mixed[ 1 ].IsFaux() && 60 == mixed[ 2 ].GetX() );

        // without a bold font the text is drawn twice, a pixel apart: a pixel wider
        CViewScene faux( false );
        ASSERT_TRUE( GUCEF_NULL != faux.view );
        faux.view->SetMarkup( "# Head\nplain **bold** plain\n" );
        const GUI::CRichTextLayout::TPlacedRunVector& fauxHead = faux.view->GetLayout().GetLines()[ 0 ].GetRuns();
        ASSERT_TRUE( 1 == fauxHead.size() && fauxHead[ 0 ].IsFaux() && 25 == fauxHead[ 0 ].GetWidth() && "Test" == fauxHead[ 0 ].GetFont() );
        const GUI::CRichTextLayout::TPlacedRunVector& fauxMixed = faux.view->GetLayout().GetLines()[ 1 ].GetRuns();
        ASSERT_TRUE( 3 == fauxMixed.size() && fauxMixed[ 1 ].IsFaux() && 25 == fauxMixed[ 1 ].GetWidth() && 61 == fauxMixed[ 2 ].GetX() && !fauxMixed[ 0 ].IsFaux() );

        // a heading font of its own
        faux.view->SetProperty( "HeadingFont", "TestBold" );
        const GUI::CRichTextLayout::TPlacedRunVector& ownHead = faux.view->GetLayout().GetLines()[ 0 ].GetRuns();
        ASSERT_TRUE( 1 == ownHead.size() && !ownHead[ 0 ].IsFaux() && "TestBold" == ownHead[ 0 ].GetFont() && 24 == ownHead[ 0 ].GetWidth() );
        ASSERT_TRUE( faux.view->GetLayout().GetLines()[ 1 ].GetRuns()[ 1 ].IsFaux() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RichTextView: links are found, hovered, activated by a click, reached with Tab and Enter, and raise LinkActivatedEvent with their target" )
    try
    {
        CViewScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.view );
        GUI::CRichTextView* view = scene.view;
        GUI::CGUIContext* context = scene.context;
        view->SetMarkup( "Go to [[a.one|first]] or [[a.two|second]]." );
        CEventRecorder activated( view, GUI::CRichTextView::LinkActivatedEvent );

        // "Go to " is 36 pixels, "first" 30, " or " 24, "second" 36: the links are at 36 and 90 of the text
        const GUI::CRichTextLayout& layout = view->GetLayout();
        ASSERT_TRUE( 2 == layout.GetLinkCount() && "a.one" == layout.GetLinkTarget( 0 ) && "a.two" == layout.GetLinkTarget( 1 ) && layout.GetLinkTarget( 2 ).IsNULLOrEmpty() );
        ASSERT_TRUE( 5 == layout.GetLines()[ 0 ].GetRuns().size() && 36 == layout.GetLines()[ 0 ].GetRuns()[ 1 ].GetX() && 90 == layout.GetLines()[ 0 ].GetRuns()[ 3 ].GetX() );
        ASSERT_TRUE( 0 == view->GetLinkAt( 4 + 36 + 5, 8 ) && 1 == view->GetLinkAt( 4 + 90 + 5, 8 ) && -1 == view->GetLinkAt( 4 + 5, 8 ) && -1 == view->GetLinkAt( 4 + 70, 8 ) );
        ASSERT_TRUE( -1 == view->GetLinkAt( 4 + 40, 60 ) && -1 == view->GetLinkAt( 1, 1 ) );
        GUCEF::vector< GUI::CRect > rects;
        layout.GetLinkRects( 1, rects );
        ASSERT_TRUE( 1 == rects.size() && GUI::CRect( 90, 0, 36, 9 ) == rects[ 0 ] );

        // the pointer over a link
        Int32 x = 0, y = 0;
        scene.Point( rects[ 0 ], x, y );
        context->InjectMouseMove( x, y );
        ASSERT_TRUE( 1 == view->GetIntProperty( "HoverIndex" ) );
        context->InjectMouseMove( 400, 400 );
        ASSERT_TRUE( -1 == view->GetIntProperty( "HoverIndex" ) );

        // a click on a link
        ClickAt( context, x, y );
        ASSERT_TRUE( 1 == activated.count && "a.two" == activated.Last< GUI::CRichTextView::TLinkActivatedEventData >()->GetData() && 1 == view->GetFocusedLink() );
        // a click beside it
        ClickAt( context, 10 + 4 + 5, 10 + 4 + 4 );
        ASSERT_TRUE( 1 == activated.count );

        // the keys, with the focus on the view
        view->SetFocusedLink( -1 );
        context->SetFocus( view );
        PressKey( context, INPUT::KEYCODE_TAB );
        ASSERT_TRUE( 0 == view->GetFocusedLink() && 1 == activated.count );
        PressKey( context, INPUT::KEYCODE_TAB );
        ASSERT_TRUE( 1 == view->GetFocusedLink() );
        PressKey( context, INPUT::KEYCODE_TAB, INPUT::KEYMOD_SHIFT );
        ASSERT_TRUE( 0 == view->GetFocusedLink() );
        PressKey( context, INPUT::KEYCODE_RETURN );
        ASSERT_TRUE( 2 == activated.count && "a.one" == activated.Last< GUI::CRichTextView::TLinkActivatedEventData >()->GetData() );
        ASSERT_TRUE( view->FocusNextLink() && !view->FocusNextLink() && 1 == view->GetFocusedLink() );
        ASSERT_TRUE( view->FocusPreviousLink() && !view->FocusPreviousLink() && 0 == view->GetFocusedLink() );
        ASSERT_TRUE( view->ActivateLink( 1 ) && !view->ActivateLink( 2 ) && 3 == activated.count );
        ASSERT_TRUE( view->SetFocusedLink( -1 ) && -1 == view->GetFocusedLink() && !view->SetFocusedLink( 5 ) );

        // new text: nothing in focus
        view->SetFocusedLink( 1 );
        view->SetMarkup( "Another [[b.one]]" );
        ASSERT_TRUE( -1 == view->GetFocusedLink() && 1 == view->GetLinkCount() );

        // select all and copy: the whole text goes to the clipboard of the program
        GUI::CSecretInput::SetClipboardWriter( &WriteTestClipboard );
        g_clipboard = "untouched";
        view->SetMarkup( "# Head\nSome **text** here\n" );
        ASSERT_FALSE( view->HasSelection() || view->CopySelection() );
        ASSERT_TRUE( view->GetSelectedText().IsNULLOrEmpty() );
        context->SetFocus( view );
        PressKey( context, INPUT::KEYCODE_A, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( view->HasSelection() && "Head\nSome text here" == view->GetSelectedText() );
        PressKey( context, INPUT::KEYCODE_C, INPUT::KEYMOD_CTRL );
        ASSERT_TRUE( "Head\nSome text here" == g_clipboard );
        // a click clears the selection
        ClickAt( context, 10 + 4 + 5, 10 + 4 + 4 );
        ASSERT_FALSE( view->HasSelection() );
        view->SelectAll();
        view->ClearSelection();
        ASSERT_FALSE( view->HasSelection() );
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
    }
    catch ( ... )
    {
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RichTextView: scrolling with the wheel, the keys, the thumb and a click on the track; the position stays in range, a link that is focused is scrolled into view" )
    try
    {
        CViewScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.view );
        GUI::CRichTextView* view = scene.view;
        GUI::CGUIContext* context = scene.context;
        TString markup;
        for ( UInt32 i=0; i<30; ++i )
            markup += "Paragraph " + CORE::UInt32ToString( i ) + " of the notes.\n\n";
        markup += "The [[last.link|last link]] is here.\n";
        view->SetMarkup( markup );

        // 31 paragraphs with a blank line after each but the last: 61 lines of 9 pixels, 4 pixels of padding above and below
        const Int32 content = 61 * GlyphHeight + 8;
        ASSERT_TRUE( 61 == view->GetLayout().GetLines().size() && content == view->GetContentHeight() && 120 == view->GetViewportHeight() );
        const Int32 maxScroll = content - 120;
        ASSERT_TRUE( maxScroll == view->GetMaxScrollPosition() && view->IsScrollable() && 0 == view->GetScrollPosition() );
        CEventRecorder valueChanged( view, GUI::CWidget::ValueChangedEvent );

        // the wheel: 48 pixels a notch, until the ends
        context->InjectMouseMove( 100, 60 );
        context->InjectMouseWheel( -1 );
        ASSERT_TRUE( 48 == view->GetScrollPosition() && 1 == valueChanged.count );
        context->InjectMouseWheel( -2 );
        ASSERT_TRUE( 144 == view->GetScrollPosition() );
        context->InjectMouseWheel( 1 );
        ASSERT_TRUE( 96 == view->GetScrollPosition() );
        context->InjectMouseWheel( 10 );
        ASSERT_TRUE( 0 == view->GetScrollPosition() );
        context->InjectMouseWheel( -100 );
        ASSERT_TRUE( maxScroll == view->GetScrollPosition() );
        ASSERT_TRUE( view->SetScrollPosition( 0 ) && 0 == view->GetScrollPosition() );
        view->SetScrollPosition( 100000 );
        ASSERT_TRUE( maxScroll == view->GetScrollPosition() );
        view->SetScrollPosition( -5 );
        ASSERT_TRUE( 0 == view->GetScrollPosition() );

        // the keys
        context->SetFocus( view );
        PressKey( context, INPUT::KEYCODE_PGDOWN );
        ASSERT_TRUE( 108 == view->GetScrollPosition() );
        PressKey( context, INPUT::KEYCODE_PGUP );
        ASSERT_TRUE( 0 == view->GetScrollPosition() );
        PressKey( context, INPUT::KEYCODE_DOWN );
        PressKey( context, INPUT::KEYCODE_DOWN );
        ASSERT_TRUE( 96 == view->GetScrollPosition() );
        PressKey( context, INPUT::KEYCODE_UP );
        ASSERT_TRUE( 48 == view->GetScrollPosition() );
        PressKey( context, INPUT::KEYCODE_END );
        ASSERT_TRUE( maxScroll == view->GetScrollPosition() );
        PressKey( context, INPUT::KEYCODE_HOME );
        ASSERT_TRUE( 0 == view->GetScrollPosition() );

        // the bar: always there, the thumb as long as the part that shows, never shorter than 32
        ASSERT_TRUE( GUI::CRect( 208, 0, 16, 120 ) == view->GetTrackRect() );
        GUI::CRect thumb = view->GetThumbRect();
        ASSERT_TRUE( GUI::CRect( 208, 0, 16, 32 ) == thumb && !view->IsThumbDragged() );
        // a press on the thumb and a pull down: the text follows in proportion
        context->InjectMouseMove( 10 + 216, 10 + 10 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        ASSERT_TRUE( view->IsThumbDragged() );
        context->InjectMouseMove( 10 + 216, 10 + 54 );
        ASSERT_TRUE( view->GetScrollPosition() > 0 && view->GetScrollPosition() < maxScroll && view->GetThumbRect().top > 0 );
        const Int32 half = view->GetScrollPosition();
        ASSERT_TRUE( half > 100 && half < maxScroll - 100 );
        context->InjectMouseMove( 10 + 216, 10 + 400 );
        ASSERT_TRUE( maxScroll == view->GetScrollPosition() && 120 == view->GetThumbRect().Bottom() );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( !view->IsThumbDragged() );
        // a click on the track above the thumb: a page up
        ClickAt( context, 10 + 216, 10 + 5 );
        ASSERT_TRUE( maxScroll - 108 == view->GetScrollPosition() );
        // ... and below it: a page down
        ClickAt( context, 10 + 216, 10 + 119 );
        ASSERT_TRUE( maxScroll == view->GetScrollPosition() );

        // a link that is focused is scrolled into view
        view->SetScrollPosition( 0 );
        ASSERT_TRUE( view->SetFocusedLink( 0 ) );
        GUCEF::vector< GUI::CRect > rects;
        view->GetLayout().GetLinkRects( 0, rects );
        ASSERT_TRUE( 1 == rects.size() && rects[ 0 ].top == 60 * GlyphHeight );
        const Int32 shown = rects[ 0 ].top + 4 - view->GetScrollPosition();
        ASSERT_TRUE( view->GetScrollPosition() > 0 && shown >= 0 && shown + GlyphHeight <= 120 );

        // text that fits has no range, and the bar is still there
        view->SetMarkup( "Short" );
        ASSERT_TRUE( !view->IsScrollable() && 0 == view->GetMaxScrollPosition() && 0 == view->GetScrollPosition() && view->GetThumbRect().IsEmpty() && !view->GetTrackRect().IsEmpty() );
        context->InjectMouseWheel( -1 );
        ASSERT_TRUE( 0 == view->GetScrollPosition() );

        // new text starts at the top
        view->SetMarkup( markup );
        view->SetScrollPosition( 200 );
        view->SetMarkup( markup );
        ASSERT_TRUE( 0 == view->GetScrollPosition() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RichTextView: drawn with headings, links underlined in their colour, the selection, the scroll bar, and cut off at its edge" )
    try
    {
        CViewScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.view );
        GUI::CRichTextView* view = scene.view;
        view->SetProperty( "BackgroundColour", "0,0,0,255" );
        view->SetProperty( "TextColour", "255,255,255,255" );
        view->SetProperty( "TitleColour", "250,200,0,255" );
        view->SetProperty( "LinkColour", "10,200,250,255" );
        TString markup = "# Head\nbody [[a.b|link]]\n";
        for ( UInt32 i=0; i<30; ++i )
            markup += "\nFiller line " + CORE::UInt32ToString( i ) + "\n";
        view->SetMarkup( markup );
        scene.context->RenderFrame( 16 );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() && 640 == pixels->GetWidthInPixels() );

        const GUI::CRect first( 10 + 4, 10 + 4, 24, 9 );
        ASSERT_TRUE( CountColour( pixels, first, GUI::CColour( 250, 200, 0, 255 ) ) > 100 );
        // the second line: "body " in the text colour, the link in the link colour with its line below
        const GUI::CRect linkLine( 10 + 4 + 30, 10 + 4 + 9, 24, 9 );
        ASSERT_TRUE( CountColour( pixels, linkLine, GUI::CColour( 10, 200, 250, 255 ) ) > 100 );
        ASSERT_TRUE( CountColour( pixels, GUI::CRect( 10 + 4, 10 + 4 + 9, 24, 9 ), GUI::CColour( 255, 255, 255, 255 ) ) > 100 );
        ASSERT_TRUE( CountColour( pixels, GUI::CRect( 10 + 4, 10 + 4 + 9, 24, 9 ), GUI::CColour( 10, 200, 250, 255 ) ) == 0 );

        // cut off at the edge of the view: below and at the right of it is the background of the screen
        const GUI::CColour below = PixelAt( pixels, 10 + 20, 10 + 120 + 2 );
        ASSERT_TRUE( 34 == below.r && 36 == below.g && 44 == below.b );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 10, 10 + 120, 224, 20 ), GUI::CColour( 255, 255, 255, 255 ) ) );

        // the scroll bar: the track and the thumb
        ASSERT_TRUE( CountColour( pixels, GUI::CRect( 10 + 208, 10 + 40, 16, 70 ), view->GetColourProperty( "TrackColour" ) ) > 500 );
        ASSERT_TRUE( CountColour( pixels, GUI::CRect( 10 + 208, 10, 16, 32 ), view->GetColourProperty( "ThumbColour" ) ) > 200 );

        // scrolled: the heading is gone
        view->SetScrollPosition( 40 );
        scene.context->RenderFrame( 16 );
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 10, 10, 208, 112 ), GUI::CColour( 250, 200, 0, 255 ) ) );
        ASSERT_TRUE( view->GetThumbRect().top > 0 && CountColour( pixels, GUI::CRect( 10 + 208, 10, 16, 120 ), view->GetColourProperty( "ThumbColour" ) ) > 200 );

        // the selection is drawn behind the lines (the glyphs of the test font fill their cells, so it is in the commands)
        view->SetScrollPosition( 0 );
        GUI::CDrawSurface::TCommandVector commands;
        GUI::CWidgetPainter::Paint( *view, *scene.context, commands );
        const GUI::CColour selectionColour = view->GetColourProperty( "SelectionColour" );
        UInt32 selectionFills = 0;
        for ( UInt32 i=0; i<(UInt32) commands.size(); ++i )
            if ( GUI::CDrawSurface::COMMAND_FILLRECT == commands[ i ].type && commands[ i ].colour == selectionColour )
                ++selectionFills;
        ASSERT_TRUE( 0 == selectionFills );
        view->SelectAll();
        commands.clear();
        GUI::CWidgetPainter::Paint( *view, *scene.context, commands );
        for ( UInt32 i=0; i<(UInt32) commands.size(); ++i )
            if ( GUI::CDrawSurface::COMMAND_FILLRECT == commands[ i ].type && commands[ i ].colour == selectionColour )
                ++selectionFills;
        ASSERT_TRUE( selectionFills >= 3 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "RichTextView: the help viewer shows its document in one; a link in the text opens the topic, the text is the one the viewer says" )
    try
    {
        GUI::TGuiContextPtr contextPtr = CreateFormContext();
        GUI::CGUIContext* context = static_cast< GUI::CGUIContext* >( contextPtr.GetPointerAlways() );
        ASSERT_TRUE( GUCEF_NULL != context );
        GUI::CHelpCatalogue* catalogue = GUCEF_NEW GUI::CHelpCatalogue();
        GUI::THelpSourcePtr source = catalogue->CreateSharedPtr();
        TString error;
        ASSERT_TRUE( catalogue->AddDocumentText( "@id doc.one\n@title One\n\n# Heading\nSee [[doc.two|the other topic]] for **more**.\n- a bullet\n", "one.help", error ) );
        ASSERT_TRUE( catalogue->AddDocumentText( "@id doc.two\n@title Two\n\nBack to [[doc.one]].\n", "two.help", error ) );

        GUI::CHelpViewerForm viewer( context );
        viewer.SetHelpSource( source );
        ASSERT_TRUE( viewer.Build( "Help" ) && viewer.Open( "doc.one" ) );
        GUI::CRichTextView* document = viewer.GetWidgetAs< GUI::CRichTextView >( "Document" );
        ASSERT_TRUE( GUCEF_NULL != document && "RichTextView" == document->GetType() );
        const TString expected = "Heading\nSee the other topic for more.\n\n- a bullet";
        ASSERT_TRUE( expected == viewer.GetDocumentText() && expected == document->GetPlainText() && expected == document->GetProperty( "Text" ) );
        ASSERT_TRUE( 1 == document->GetLinkCount() && "doc.two" == document->GetLinkTarget( 0 ) );
        ASSERT_TRUE( GUI::CRichTextContent::RUNSTYLE_BOLD == document->GetContent().GetLines()[ 1 ].GetRuns()[ 3 ].GetStyle() );

        // the links the viewer lists beside the text are the ones in it
        ASSERT_TRUE( 1 == viewer.GetLinkTopics().size() && "doc.two" == viewer.GetLinkTopics()[ 0 ] );

        // a click on the link in the text opens the topic
        context->FlushChanges();
        GUCEF::vector< GUI::CRect > rects;
        document->GetLayout().GetLinkRects( 0, rects );
        ASSERT_TRUE( !rects.empty() );
        const GUI::CRect text = document->GetTextRect();
        ClickAt( context, document->GetRect().left + text.left + rects[ 0 ].left + rects[ 0 ].width / 2, document->GetRect().top + text.top + rects[ 0 ].top + rects[ 0 ].height / 2 );
        ASSERT_TRUE( "doc.two" == viewer.GetCurrentTopic() && "Back to One." == viewer.GetDocumentText() && "Back to One." == document->GetPlainText() );
        ASSERT_TRUE( viewer.GoBack() && "doc.one" == viewer.GetCurrentTopic() && expected == document->GetPlainText() );
        ASSERT_TRUE( 0 == document->GetScrollPosition() );

        // a topic that is not there: a message, no links
        ASSERT_FALSE( viewer.ShowTopic( "doc.none" ) );
        ASSERT_TRUE( 0 <= document->GetPlainText().HasSubstr( "doc.none" ) && 0 == document->GetLinkCount() && document->GetPlainText() == viewer.GetDocumentText() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
