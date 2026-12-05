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

#ifndef GUCEF_GUI_CRICHTEXTLAYOUT_H
#define GUCEF_GUI_CRICHTEXTLAYOUT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CRICHTEXTCONTENT_H
#include "gucefGUI_CRichTextContent.h"
#define GUCEF_GUI_CRICHTEXTCONTENT_H
#endif /* GUCEF_GUI_CRICHTEXTCONTENT_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

class CGUIContext;

/**
 *  The lines of a CRichTextContent broken to a width: every line of the content as one or more lines of placed runs, each run
 *  with the font it is drawn in and its place. Words are kept whole; a word wider than the width is broken between two letters.
 *  A bullet or a note that is broken continues below its marker, not below the start of the line. The lines are as high as the
 *  highest font of the three there are (the normal, the bold and the heading font), so a line never overlaps the next one.
 *
 *  Bold has a font of its own (CFonts::GetBold()). Without one the bold runs are drawn in the font of the normal text twice, a pixel
 *  apart, which is wider by that pixel: the run says so (CPlacedRun::IsFaux()) and its width includes it. The same goes for a heading
 *  without a heading font and a bold font.
 */
class GUCEF_GUI_PUBLIC_CPP CRichTextLayout
{
    public:

    /** The names of the fonts the three kinds of text are drawn in; empty for the font the driver has as its default */
    class GUCEF_GUI_PUBLIC_CPP CFonts
    {
        public:

        CFonts( void );

        CFonts( const CString& normal, const CString& bold, const CString& heading );

        const CString& GetNormal( void ) const;

        const CString& GetBold( void ) const;

        const CString& GetHeading( void ) const;

        private:

        CString m_normal;
        CString m_bold;
        CString m_heading;
    };
    typedef CFonts TFonts;

    /** A piece of a line that is drawn in one font at one place */
    class GUCEF_GUI_PUBLIC_CPP CPlacedRun
    {
        public:

        CPlacedRun( void );

        CPlacedRun( CRichTextContent::ERunStyle style, const CString& text, const CString& font, bool faux, Int32 x, Int32 width, Int32 linkIndex, UInt32 level );

        CRichTextContent::ERunStyle GetStyle( void ) const;

        const CString& GetText( void ) const;

        const CString& GetFont( void ) const;

        /** Bold without a font of its own: drawn twice, a pixel apart */
        bool IsFaux( void ) const;

        /** From the left of the text area */
        Int32 GetX( void ) const;

        Int32 GetWidth( void ) const;

        Int32 GetRight( void ) const;

        /** The link the run is a part of, -1 for none; as in CRichTextContent::CollectLinkTargets() */
        Int32 GetLinkIndex( void ) const;

        /** The level of a heading, else 0 */
        UInt32 GetLevel( void ) const;

        /** Puts more text after the text of the run, taking 'width' more room */
        void Extend( const CString& text, Int32 width );

        /** Replaces the text, and with it the width */
        void SetText( const CString& text, Int32 width );

        private:

        CRichTextContent::ERunStyle m_style;
        CString m_text;
        CString m_font;
        bool m_faux;
        Int32 m_x;
        Int32 m_width;
        Int32 m_linkIndex;
        UInt32 m_level;
    };
    typedef CPlacedRun TPlacedRun;
    typedef GUCEF::vector< CPlacedRun > TPlacedRunVector;

    class GUCEF_GUI_PUBLIC_CPP CPlacedLine
    {
        public:

        CPlacedLine( void );

        /** From the top of the text */
        Int32 GetTop( void ) const;

        Int32 GetHeight( void ) const;

        /** The line of the content the line is a part of */
        UInt32 GetContentLine( void ) const;

        /** None for a blank line */
        const TPlacedRunVector& GetRuns( void ) const;

        TPlacedRunVector& GetRuns( void );

        void SetPlace( Int32 top, Int32 height, UInt32 contentLine );

        CString ToText( void ) const;

        private:

        Int32 m_top;
        Int32 m_height;
        UInt32 m_contentLine;
        TPlacedRunVector m_runs;
    };
    typedef CPlacedLine TPlacedLine;
    typedef GUCEF::vector< CPlacedLine > TPlacedLineVector;

    CRichTextLayout( void );

    CRichTextLayout( const CRichTextLayout& src );

    ~CRichTextLayout();

    CRichTextLayout& operator=( const CRichTextLayout& src );

    void Clear( void );

    /** Breaks the lines to 'width' pixels (0 or less: no limit) with the measure of 'context' */
    void Build( const CRichTextContent& content, CGUIContext& context, const CFonts& fonts, Int32 width );

    const TPlacedLineVector& GetLines( void ) const;

    /** The height of all lines */
    Int32 GetContentHeight( void ) const;

    /** The width Build() was given */
    Int32 GetWidth( void ) const;

    /** The width of the widest line */
    Int32 GetUsedWidth( void ) const;

    /** The height of a line */
    Int32 GetLineHeight( void ) const;

    /** The text of the lines, one line of the layout under the other */
    CString ToText( void ) const;

    UInt32 GetLinkCount( void ) const;

    /** The target of a link, empty for an index that is no link */
    const CString& GetLinkTarget( UInt32 index ) const;

    /** The link at a point of the text area, -1 where there is none */
    Int32 GetLinkAt( Int32 x, Int32 y ) const;

    /** Where a link is, a rectangle for every line it is on, from the left of the text area */
    void GetLinkRects( UInt32 index, GUCEF::vector< CRect >& rects ) const;

    /** The index of the line at a height of the text, -1 below the last line */
    Int32 GetLineAt( Int32 y ) const;

    private:

    void EmitLine( CPlacedLine& line, UInt32 contentLine, Int32& y, CGUIContext& context );

    private:

    TPlacedLineVector m_lines;
    GUCEF::vector< CString > m_linkTargets;
    Int32 m_width;
    Int32 m_height;
    Int32 m_usedWidth;
    Int32 m_lineHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRICHTEXTLAYOUT_H ? */
