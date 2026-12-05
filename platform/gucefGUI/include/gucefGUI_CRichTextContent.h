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

#ifndef GUCEF_GUI_CRICHTEXTCONTENT_H
#define GUCEF_GUI_CRICHTEXTCONTENT_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_GUI_CHELPDOCUMENT_H
#include "gucefGUI_CHelpDocument.h"
#define GUCEF_GUI_CHELPDOCUMENT_H
#endif /* GUCEF_GUI_CHELPDOCUMENT_H ? */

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

class CIHelpSource;

/**
 *  What a rich text shows, as lines of styled runs, before it is broken to a width: the one place where the blocks of a
 *  document (headings, paragraphs, bullets, definitions, table rows, notes) become the text a reader sees. CHelpDocument::ToPlainText()
 *  is the text of these lines, and CRichTextLayout breaks the same lines to the width of a CRichTextView, so the help viewer, the
 *  patch notes and the news of an application show one text, drawn one way.
 *
 *  The lines are in the order of the document. A blank line is a line without runs: headings have one before them (unless the text
 *  starts or a blank line is there already), paragraphs and notes have one after them and a list (bullets, definitions, table
 *  rows) ends with one. A bullet starts with the marker "- " and a note with "Note: " (runs of style RUNSTYLE_MARKER: when a
 *  line is wrapped the lines below it start where the text after the marker starts), a definition is its term (bold), ": " and the
 *  explanation, the cells of a table row are separated by " | ". A link is a run of its own: its text is its label, else the title
 *  of its topic in the help source, else the id of the topic; the target is that id.
 *
 *  The text of a run may contain '\n', which is a line break of the layout.
 */
class GUCEF_GUI_PUBLIC_CPP CRichTextContent
{
    public:

    typedef GUCEF::vector< CString > TStringVector;

    enum ERunStyle
    {
        RUNSTYLE_NORMAL = 0 ,
        RUNSTYLE_BOLD       ,
        RUNSTYLE_LINK       ,
        RUNSTYLE_HEADING    ,
        RUNSTYLE_MARKER         /**< the "- " of a bullet, the "Note: " of a note */
    };

    /** A piece of a line in one style */
    class GUCEF_GUI_PUBLIC_CPP CRun
    {
        public:

        CRun( void );

        CRun( ERunStyle style, const CString& text );

        ERunStyle GetStyle( void ) const;

        const CString& GetText( void ) const;

        void SetText( const CString& text );

        void AppendText( const CString& text );

        /** The topic id of a link run, empty for the other runs */
        const CString& GetTarget( void ) const;

        void SetTarget( const CString& target );

        /** The level of a heading, 1 to 3; 0 for the other runs */
        UInt32 GetLevel( void ) const;

        void SetLevel( UInt32 level );

        private:

        ERunStyle m_style;
        CString m_text;
        CString m_target;
        UInt32 m_level;
    };
    typedef CRun TRun;
    typedef GUCEF::vector< CRun > TRunVector;

    /** A line of the text: its runs, none for a blank line */
    class GUCEF_GUI_PUBLIC_CPP CLine
    {
        public:

        CLine( void );

        const TRunVector& GetRuns( void ) const;

        bool IsBlank( void ) const;

        /** Adds a run at the end; nothing for a run without text, and the text of a run of the same style goes with the run before it (links and markers stay runs of their own) */
        void AddRun( const CRun& run );

        /** The text of the line: its runs one after the other */
        CString ToText( void ) const;

        private:

        TRunVector m_runs;
    };
    typedef CLine TLine;
    typedef GUCEF::vector< CLine > TLineVector;

    CRichTextContent( void );

    CRichTextContent( const CRichTextContent& src );

    ~CRichTextContent();

    CRichTextContent& operator=( const CRichTextContent& src );

    void Clear( void );

    /** The content is the blocks; 'source' gives the title of a link without a label (it is not kept) */
    void SetBlocks( const CHelpDocument::TBlockVector& blocks, const CIHelpSource* source );

    /** The content is a body in the markup-light format of CHelpMarkupParser (without header fields) */
    void SetMarkup( const CString& markup, const CIHelpSource* source );

    /** The content is the text as it is, every line of it a line of normal text; no markup is read */
    void SetPlainText( const CString& text );

    const TLineVector& GetLines( void ) const;

    /** The text a reader sees: the lines one under the other, blank lines kept, no blank line at the end */
    CString ToPlainText( void ) const;

    /** How many links there are, and the targets of them in the order they come (repeats included) */
    UInt32 GetLinkCount( void ) const;

    void CollectLinkTargets( TStringVector& targets ) const;

    bool IsEmpty( void ) const;

    private:

    void AddSpans( CLine& line, const CString& text, ERunStyle baseStyle, UInt32 level, const CIHelpSource* source );

    private:

    TLineVector m_lines;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRICHTEXTCONTENT_H ? */
