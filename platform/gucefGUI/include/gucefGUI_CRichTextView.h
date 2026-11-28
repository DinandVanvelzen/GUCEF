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

#ifndef GUCEF_GUI_CRICHTEXTVIEW_H
#define GUCEF_GUI_CRICHTEXTVIEW_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CRICHTEXTCONTENT_H
#include "gucefGUI_CRichTextContent.h"
#define GUCEF_GUI_CRICHTEXTCONTENT_H
#endif /* GUCEF_GUI_CRICHTEXTCONTENT_H ? */

#ifndef GUCEF_GUI_CRICHTEXTLAYOUT_H
#include "gucefGUI_CRichTextLayout.h"
#define GUCEF_GUI_CRICHTEXTLAYOUT_H
#endif /* GUCEF_GUI_CRICHTEXTLAYOUT_H ? */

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
 *  Text that is wrapped to the width of the widget, with emphasis and links, scrolled with a scroll bar: patch notes, news
 *  bodies, credits, help topics. Registered as "RichTextView". It reads the markup-light format of CHelpMarkupParser: the
 *  blocks (a heading with '#', a paragraph, a bullet with '- ', a definition 'Term :: text', a table row '| a | b |', a note
 *  with '> ') and in the text **bold** and links [[target]] or [[target|label]]. The target of a link is a topic id (a-z, 0-9,
 *  '.', '_' and '-'); what a target means is for the application: a help topic, or an id it maps to an address.
 *
 *  The text comes from the property Markup, from SetMarkup(), or from the blocks of a document (SetBlocks(): the help viewer
 *  shows a CHelpDocument this way, so the help viewer and every other text shown with this widget are drawn by the same code).
 *  Text, the property, holds what the reader sees (the text of the lines, CRichTextContent::ToPlainText()); setting it shows
 *  that text as it is, no markup read.
 *
 *  Links: the one under the pointer is underlined in HoverColour; a click on a link raises LinkActivatedEvent with the target
 *  (TCloneableString); the keyboard reaches every link with Tab and Shift+Tab (the view keeps the Tab while there is a next
 *  link in that direction) and Enter activates the one in focus, FocusedLink (-1 for none; drawn in a frame).
 *
 *  Scrolling: the wheel, PageUp, PageDown, Home, End, the arrows, the thumb of the bar on the right and a click on its track.
 *  ScrollPosition is the number of pixels of the text that are scrolled out at the top. Selection: Ctrl+A selects all the text and
 *  Ctrl+C puts it on the clipboard (of CSecretInput); GetSelectedText() gives it.
 *
 *  Properties: Markup, Text, Font, BoldFont, HeadingFont (a font name each; without a bold or heading font the text is drawn
 *  twice a pixel apart), TextColour, TitleColour (headings), LinkColour, HoverColour, SelectionColour, BackgroundColour,
 *  Padding, ScrollPosition, ScrollStep, ScrollBarWidth, TrackColour, TrackEdgeColour, ThumbColour, ThumbHoverColour,
 *  ThumbPressedColour, Focusable. Runtime: HoverIndex (the link under the pointer, -1 for none), FocusedLink, ThumbHovered.
 */
class GUCEF_GUI_PUBLIC_CPP CRichTextView : public CWidget
{
    public:

    static const CORE::CEvent LinkActivatedEvent;       /**< TCloneableString: the target of the link */
    typedef CORE::TCloneableString TLinkActivatedEventData;

    static void RegisterEvents( void );

    public:

    CRichTextView( void );

    virtual ~CRichTextView();

    /** Shows a body in the markup-light format; 'source' gives the title of links that have no label (it is not kept) */
    void SetMarkup( const CString& markup, const CIHelpSource* source = GUCEF_NULL );

    /** Shows the blocks of a document */
    void SetBlocks( const CHelpDocument::TBlockVector& blocks, const CIHelpSource* source );

    /** Shows a text as it is */
    void SetPlainText( const CString& text );

    const CRichTextContent& GetContent( void ) const;

    /** The text the reader sees */
    CString GetPlainText( void ) const;

    /** The lines as they are broken to the width of the widget now (made when asked for, again after a change of the text, the fonts or the width) */
    const CRichTextLayout& GetLayout( void ) const;

    /** The rectangle the lines are drawn in, relative to the widget: the widget without the scroll bar and the padding */
    CRect GetTextRect( void ) const;

    /*
     *  Scrolling
     */

    bool SetScrollPosition( Int32 pixels );

    Int32 GetScrollPosition( void ) const;

    /** The height of the text and its padding */
    Int32 GetContentHeight( void ) const;

    Int32 GetViewportHeight( void ) const;

    Int32 GetMaxScrollPosition( void ) const;

    bool IsScrollable( void ) const;

    /** The scroll bar relative to the widget: the right end, ScrollBarWidth wide, always there so the text does not move when the bar comes */
    CRect GetTrackRect( void ) const;

    /** The thumb relative to the widget, empty when the text fits */
    CRect GetThumbRect( void ) const;

    bool IsThumbDragged( void ) const;

    /** Scrolls the least that shows the rectangle (relative to the text) completely, or its top when it is higher than the widget */
    bool ScrollRectIntoView( const CRect& textRect );

    /*
     *  Links
     */

    UInt32 GetLinkCount( void ) const;

    const CString& GetLinkTarget( UInt32 index ) const;

    /** The link at a point relative to the widget, -1 where there is none */
    Int32 GetLinkAt( Int32 localX, Int32 localY ) const;

    /** Raises LinkActivatedEvent for a link; false for an index that is no link */
    bool ActivateLink( UInt32 index );

    Int32 GetFocusedLink( void ) const;

    /** Puts the link in focus (-1 for none) and scrolls it into view */
    bool SetFocusedLink( Int32 index );

    /** The next or the previous link in focus; false when there is none that way */
    bool FocusNextLink( void );

    bool FocusPreviousLink( void );

    /*
     *  Selection
     */

    void SelectAll( void );

    void ClearSelection( void );

    bool HasSelection( void ) const;

    CString GetSelectedText( void ) const;

    /** Puts the selected text on the clipboard; false without a selection or a clipboard */
    bool CopySelection( void );

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "RichTextView"; }

    static CWidget* Create( void );

    protected:

    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    void ShowContent( void );
    void MirrorText( void );
    Int32 GetTrackWidth( void ) const;
    bool ScrollByUser( Int32 position );
    void DragThumbTo( Int32 localY );
    bool HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers );

    CRichTextView( const CRichTextView& src );
    CRichTextView& operator=( const CRichTextView& src );

    private:

    CRichTextContent m_content;
    mutable CRichTextLayout m_layout;
    mutable bool m_layoutValid;
    mutable Int32 m_layoutWidth;
    bool m_updatingText;
    bool m_updatingMarkup;
    bool m_selected;
    bool m_thumbDragged;
    Int32 m_thumbGrabOffset;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CRICHTEXTVIEW_H ? */
