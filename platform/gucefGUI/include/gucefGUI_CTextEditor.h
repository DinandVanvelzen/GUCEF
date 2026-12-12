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

#ifndef GUCEF_GUI_CTEXTEDITOR_H
#define GUCEF_GUI_CTEXTEDITOR_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_GUI_CDRAWSURFACE_H
#include "gucefGUI_CDrawSurface.h"
#define GUCEF_GUI_CDRAWSURFACE_H
#endif /* GUCEF_GUI_CDRAWSURFACE_H ? */

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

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

class CWidgetTypeRegistry;

/**
 *  Several lines of text the user types and edits. Widget type "TextEditor", a draw surface: it draws itself with
 *  commands, so every driver that shows a draw surface shows it.
 *
 *  The text is UTF-8; positions (caret, selection) count code points. Line ends are '\n': "\r\n" and "\r" become '\n',
 *  a tab becomes four spaces and other control characters are left out, both when the text is set and when it is typed
 *  or pasted. With WordWrap (the default) lines wider than the editor break after the last space that fits, a word wider
 *  than a line between its characters; without it the view scrolls sideways to the caret.
 *
 *  Keys: the arrows (Ctrl: by word), Home and End (of the shown line; Ctrl: of the text), PageUp and PageDown, each with
 *  Shift to select; Ctrl+A selects all; Ctrl+C or Ctrl+Insert copies, Ctrl+X or Shift+Delete cuts, Ctrl+V or Shift+Insert
 *  pastes (the clipboard of CSecretInput); Enter starts a new line; Backspace and Delete (Ctrl: a word); Ctrl+Z undoes,
 *  Ctrl+Y and Ctrl+Shift+Z redo. Tab and Escape are left to the context (focus navigation). The pointer places the caret,
 *  drags a selection (Shift+click extends it), a double click selects a word and a triple click a line; the wheel and the
 *  scroll bar on the right scroll.
 *
 *  Properties: Text, Font, TextColour, BackgroundColour, BorderColour, SelectionColour, TrackColour, ThumbColour, Padding,
 *  MaxLength (code points, 0 for no limit), ReadOnly, WordWrap, EmptyText (shown in a dimmed colour while the text is
 *  empty), Focusable. Runtime: CaretVisible, ScrollPosition (pixels scrolled out at the top).
 *
 *  TextChangedEvent follows every change of the text, by the user or by the application; a change by the user also routes
 *  a ValueChangedEvent of Text. CaretMovedEvent follows every move of the caret or change of the selection.
 */
class GUCEF_GUI_PUBLIC_CPP CTextEditor : public CDrawSurface
{
    public:

    static const CORE::CEvent TextChangedEvent;     /**< no data */
    static const CORE::CEvent CaretMovedEvent;      /**< no data */

    static void RegisterEvents( void );

    /** Registers the widget type "TextEditor" (based on "DrawSurface", which must be registered) with its properties */
    static bool RegisterWidgetType( CWidgetTypeRegistry& registry );

    enum ELayout
    {
        SCROLLBAR_WIDTH = 10    ,
        MIN_THUMB_HEIGHT = 16   ,
        WHEEL_LINES = 3         ,
        MAX_UNDO_STEPS = 100    ,
        TAB_SPACES = 4
    };

    /** A line as it is shown: the code points [start, end) of the text; the '\n' that ends a line is not in it */
    struct GUCEF_GUI_PUBLIC_CPP SDisplayLine
    {
        UInt32 start;
        UInt32 end;
        bool softBreak;         /**< the line was broken to the width; the next line goes on with the same paragraph */

        SDisplayLine( void );
    };
    typedef struct SDisplayLine TDisplayLine;
    typedef GUCEF::vector< TDisplayLine > TDisplayLineVector;

    CTextEditor( void );

    virtual ~CTextEditor();

    /*
     *  The text
     */

    /** Sets the text (normalized as described above, cut to MaxLength): the caret goes to the start, the undo steps are forgotten */
    bool SetText( const CString& text );

    CString GetText( void ) const;

    /** The number of code points of the text */
    UInt32 GetLength( void ) const;

    /** The text normalized as the editor keeps it: line ends '\n', tabs as spaces, no other control characters */
    static CString NormalizeText( const CString& text );

    /*
     *  Caret and selection, in code points
     */

    UInt32 GetCaret( void ) const;

    /** Moves the caret; 'extendSelection' keeps the other end of the selection where it is. False for a position past the end */
    bool SetCaret( UInt32 index, bool extendSelection = false );

    /** Selects from 'anchor' to 'caret' (the caret is at 'caret'); false when one is past the end */
    bool Select( UInt32 anchor, UInt32 caret );

    void SelectAll( void );

    void ClearSelection( void );

    bool HasSelection( void ) const;

    UInt32 GetSelectionStart( void ) const;

    UInt32 GetSelectionEnd( void ) const;

    CString GetSelectedText( void ) const;

    /*
     *  Editing as the user does it: refused while ReadOnly, cut to MaxLength, undoable, ValueChangedEvent routed
     */

    /** Puts the text in the place of the selection (at the caret without one); false when nothing changed */
    bool ReplaceSelection( const CString& text );

    bool DeleteSelection( void );

    bool Copy( void );

    bool Cut( void );

    bool Paste( void );

    bool Undo( void );

    bool Redo( void );

    bool CanUndo( void ) const;

    bool CanRedo( void ) const;

    /*
     *  Lines as shown
     */

    /** The lines as they are broken to the width of the editor now */
    const TDisplayLineVector& GetDisplayLines( void ) const;

    UInt32 GetDisplayLineCount( void ) const;

    /** The text of a shown line, empty for a line that is not there */
    CString GetDisplayLineText( UInt32 line ) const;

    /** The shown line a position is on: at the place a line is broken, the start of the next line */
    UInt32 GetLineOfIndex( UInt32 index ) const;

    /** The position nearest to a point relative to the editor */
    UInt32 GetIndexAt( Int32 localX, Int32 localY ) const;

    /** Where the caret is drawn, relative to the editor (scrolling included) */
    CRect GetCaretRect( void ) const;

    /** The rectangle the lines are drawn in, relative to the editor: without the border, the padding and the scroll bar */
    CRect GetTextRect( void ) const;

    Int32 GetLineHeight( void ) const;

    /** How many whole lines fit in the text rectangle, at least 1 */
    UInt32 GetVisibleLineCount( void ) const;

    /*
     *  Scrolling
     */

    Int32 GetScrollPosition( void ) const;

    bool SetScrollPosition( Int32 pixels );

    Int32 GetMaxScrollPosition( void ) const;

    /** The pixels the text is scrolled to the left when WordWrap is off */
    Int32 GetHorizontalScrollPosition( void ) const;

    Int32 GetContentHeight( void ) const;

    bool IsScrollable( void ) const;

    /** The scroll bar relative to the editor, empty while the text fits */
    CRect GetTrackRect( void ) const;

    /** The thumb relative to the editor, empty while the text fits */
    CRect GetThumbRect( void ) const;

    /** Scrolls the least that shows the caret */
    void ScrollCaretIntoView( void );

    /** Draws the editor now; it does so itself when its text, state or size changed */
    void Redraw( void );

    virtual bool GetNaturalSize( Int32& width, Int32& height ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "TextEditor"; }

    static CWidget* Create( void );

    protected:

    virtual bool OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool IsReadOnly( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual void AdjustPlacement( CRect& rect, const CRect& area, bool sizeFromArea ) GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef GUCEF::map< UInt32, Int32 > TWidthMap;

    struct SUndoStep
    {
        TCodePointVector text;
        UInt32 caret;
        UInt32 anchor;
    };
    typedef GUCEF::vector< SUndoStep > TUndoVector;

    enum EEditKind
    {
        EDIT_TYPING = 0     ,
        EDIT_OTHER
    };

    CTextEditor( const CTextEditor& src );
    CTextEditor& operator=( const CTextEditor& src );

    static void Normalize( const TCodePointVector& in, TCodePointVector& out );
    static CString Encode( const TCodePointVector& codePoints, UInt32 first, UInt32 last );
    static bool IsWordCharacter( UInt32 codePoint );

    Int32 CharWidth( UInt32 codePoint ) const;
    Int32 RangeWidth( UInt32 first, UInt32 last ) const;
    Int32 GetPadding( void ) const;
    bool IsWrapping( void ) const;
    void EnsureLayout( void ) const;
    void InvalidateLayout( void );
    Int32 LineX( const TDisplayLine& line, UInt32 index ) const;
    UInt32 IndexAtX( const TDisplayLine& line, Int32 x ) const;
    UInt32 LineEndForCaret( UInt32 line ) const;
    UInt32 WordStartBefore( UInt32 index ) const;
    UInt32 WordEndAfter( UInt32 index ) const;
    void MoveCaret( UInt32 index, bool extend, bool keepPreferredX );
    void MoveVertically( Int32 lines, bool extend );
    void ClampScroll( void );
    bool ApplyEdit( UInt32 first, UInt32 last, const TCodePointVector& insert, EEditKind kind );
    void PushUndo( EEditKind kind );
    void PublishText( bool byUser );
    bool HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers );
    void DragThumbTo( Int32 localY );
    void MarkDirty( void );
    void Draw( void );

    private:

    TCodePointVector m_text;
    UInt32 m_caret;
    UInt32 m_anchor;
    Int32 m_preferredX;
    Int32 m_scroll;
    Int32 m_scrollX;
    mutable TDisplayLineVector m_lines;
    mutable bool m_layoutValid;
    mutable Int32 m_layoutWidth;
    mutable TWidthMap m_widths;
    TUndoVector m_undo;
    TUndoVector m_redo;
    bool m_lastEditTyping;
    bool m_updatingText;
    bool m_dragging;
    bool m_thumbDragged;
    Int32 m_thumbGrabOffset;
    UInt32 m_blinkTime;
    bool m_caretOn;
    bool m_dirty;
    bool m_drawnFocus;
    Int32 m_builtWidth;
    Int32 m_builtHeight;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CTEXTEDITOR_H ? */
