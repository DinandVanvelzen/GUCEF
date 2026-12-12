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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CSECRETINPUT_H
#include "gucefGUI_CSecretInput.h"
#define GUCEF_GUI_CSECRETINPUT_H
#endif /* GUCEF_GUI_CSECRETINPUT_H ? */

#ifndef GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#include "gucefGUI_CWidgetTypeRegistry.h"
#define GUCEF_GUI_CWIDGETTYPEREGISTRY_H
#endif /* GUCEF_GUI_CWIDGETTYPEREGISTRY_H ? */

#ifndef GUCEF_GUI_CWIDGETPAINTER_H
#include "gucefGUI_CWidgetPainter.h"
#define GUCEF_GUI_CWIDGETPAINTER_H
#endif /* GUCEF_GUI_CWIDGETPAINTER_H ? */

#include "gucefGUI_CTextEditor.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace GUI {

/*-------------------------------------------------------------------------//
//                                                                         //
//      GLOBAL VARS                                                        //
//                                                                         //
//-------------------------------------------------------------------------*/

const CORE::CEvent CTextEditor::TextChangedEvent = "GUCEF::GUI::CTextEditor::TextChangedEvent";
const CORE::CEvent CTextEditor::CaretMovedEvent = "GUCEF::GUI::CTextEditor::CaretMovedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Without a context or a font: a guess of the width of a character and of the height of a line */
const Int32 FallbackCharWidth = 8;
const Int32 FallbackLineHeight = 16;

/** The time the caret is shown and then hidden */
const UInt32 BlinkTimeInMs = 500;

typedef CPropertyDescriptor PD;

CColour
ColourOr( const CWidget& widget, EWidgetProperty property, const CColour& fallback )
{
    CColour colour;
    if ( !widget.TryGetColourProperty( property, colour ) )
        return fallback;
    return colour;
}

bool
HasModifier( UInt32 modifiers, UInt32 modifier )
{
    return 0 != ( modifiers & modifier );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

CTextEditor::SDisplayLine::SDisplayLine( void )
    : start( 0 )
    , end( 0 )
    , softBreak( false )
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

void
CTextEditor::RegisterEvents( void )
{GUCEF_TRACE;

    TextChangedEvent.Initialize();
    CaretMovedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::RegisterWidgetType( CWidgetTypeRegistry& registry )
{GUCEF_TRACE;

    const UInt32 defaultFlags = PD::FLAG_DEFAULT;
    const UInt32 layoutFlags = PD::FLAG_DEFAULT | PD::FLAG_AFFECTSLAYOUT;
    const UInt32 runtimeFlags = PD::FLAG_RUNTIME;

    CWidgetTypeInfo info;
    info.typeName = GetRegisteredTypeName();
    info.baseTypeName = "DrawSurface";
    info.category = "Common";
    info.creator = &CTextEditor::Create;
    info.description = "Several lines of text the user types and edits, wrapped to the width, with selection, the clipboard, undo and scrolling";
    info.AddProperty( PD( EWidgetProperty_Text, PD::VALUETYPE_STRING, "", defaultFlags, "Text", "The text, '\\n' breaks a line" ) );
    info.AddProperty( PD( EWidgetProperty_Font, PD::VALUETYPE_FONT, "", layoutFlags, "Text", "The font, a name registered with the context or known to the driver; empty for the driver's default" ) );
    info.AddProperty( PD( EWidgetProperty_TextColour, PD::VALUETYPE_COLOUR, "235,235,235,255", defaultFlags, "Text", "The colour of the text" ) );
    info.AddProperty( PD( EWidgetProperty_BorderColour, PD::VALUETYPE_COLOUR, "120,120,128,255", defaultFlags, "Look", "The frame while the editor does not have the focus" ) );
    info.AddProperty( PD( EWidgetProperty_SelectionColour, PD::VALUETYPE_COLOUR, "60,90,160,255", defaultFlags, "Look", "Behind the selected text" ) );
    info.AddProperty( PD( EWidgetProperty_TrackColour, PD::VALUETYPE_COLOUR, "40,40,46,255", defaultFlags, "Look", "The track of the scroll bar" ) );
    info.AddProperty( PD( EWidgetProperty_ThumbColour, PD::VALUETYPE_COLOUR, "110,110,122,255", defaultFlags, "Look", "The thumb of the scroll bar" ) );
    info.AddProperty( PD( EWidgetProperty_Padding, PD::VALUETYPE_INT, "4", layoutFlags, "Layout", "Pixels between the frame and the text" ) );
    info.AddProperty( PD( EWidgetProperty_MaxLength, PD::VALUETYPE_INT, "0", defaultFlags, "Text", "Most characters the text may have; 0 for no limit" ) );
    info.AddProperty( PD( EWidgetProperty_ReadOnly, PD::VALUETYPE_BOOL, "false", defaultFlags, "Text", "The user can select and copy the text but not change it" ) );
    info.AddProperty( PD( EWidgetProperty_WordWrap, PD::VALUETYPE_BOOL, "true", layoutFlags, "Text", "Lines too wide are broken between words; off: the view scrolls sideways" ) );
    info.AddProperty( PD( EWidgetProperty_EmptyText, PD::VALUETYPE_STRING, "", defaultFlags, "Text", "Shown in a dimmed colour while the text is empty; '\\n' breaks a line" ) );
    info.AddProperty( PD( EWidgetProperty_Focusable, PD::VALUETYPE_BOOL, "true", defaultFlags, "Input", "Whether the widget can get the keyboard focus" ) );
    info.AddProperty( PD( EWidgetProperty_CaretVisible, PD::VALUETYPE_BOOL, "false", runtimeFlags, "State", "Whether the blinking caret is shown now" ) );
    info.AddProperty( PD( EWidgetProperty_ScrollPosition, PD::VALUETYPE_INT, "0", runtimeFlags, "State", "The pixels of the text scrolled out at the top" ) );
    return registry.RegisterType( info );
}

/*-------------------------------------------------------------------------*/

CTextEditor::CTextEditor( void )
    : CDrawSurface( GetRegisteredTypeName() )
    , m_text()
    , m_caret( 0 )
    , m_anchor( 0 )
    , m_preferredX( -1 )
    , m_scroll( 0 )
    , m_scrollX( 0 )
    , m_lines()
    , m_layoutValid( false )
    , m_layoutWidth( -1 )
    , m_widths()
    , m_undo()
    , m_redo()
    , m_lastEditTyping( false )
    , m_updatingText( false )
    , m_dragging( false )
    , m_thumbDragged( false )
    , m_thumbGrabOffset( 0 )
    , m_blinkTime( 0 )
    , m_caretOn( false )
    , m_dirty( true )
    , m_drawnFocus( false )
    , m_builtWidth( -1 )
    , m_builtHeight( -1 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CTextEditor::~CTextEditor()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CTextEditor::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CTextEditor();
}

/*-------------------------------------------------------------------------*/

const CString&
CTextEditor::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CTextEditor";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::Normalize( const TCodePointVector& in, TCodePointVector& out )
{GUCEF_TRACE;

    out.clear();
    out.reserve( in.size() );
    for ( UInt32 i=0; i<(UInt32)in.size(); ++i )
    {
        const UInt32 c = in[ i ];
        if ( '\r' == c )
        {
            out.push_back( '\n' );
            if ( i + 1 < (UInt32)in.size() && '\n' == in[ i + 1 ] )
                ++i;
            continue;
        }
        if ( '\n' == c )
        {
            out.push_back( '\n' );
            continue;
        }
        if ( '\t' == c )
        {
            for ( UInt32 s=0; s<(UInt32)TAB_SPACES; ++s )
                out.push_back( ' ' );
            continue;
        }
        if ( c < 32 || 127 == c )
            continue;
        out.push_back( c );
    }
}

/*-------------------------------------------------------------------------*/

CString
CTextEditor::Encode( const TCodePointVector& codePoints, UInt32 first, UInt32 last )
{GUCEF_TRACE;

    CString text;
    if ( last > (UInt32) codePoints.size() )
        last = (UInt32) codePoints.size();
    for ( UInt32 i=first; i<last; ++i )
        text.Append( codePoints[ i ] );
    return text;
}

/*-------------------------------------------------------------------------*/

CString
CTextEditor::NormalizeText( const CString& text )
{GUCEF_TRACE;

    TCodePointVector in, out;
    DecodeUtf8( text, in );
    Normalize( in, out );
    return Encode( out, 0, (UInt32) out.size() );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::IsWordCharacter( UInt32 codePoint )
{GUCEF_TRACE;

    return ( codePoint >= '0' && codePoint <= '9' ) || ( codePoint >= 'a' && codePoint <= 'z' ) || ( codePoint >= 'A' && codePoint <= 'Z' ) ||
           '_' == codePoint || codePoint >= 128;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::SetText( const CString& text )
{GUCEF_TRACE;

    TCodePointVector decoded, normalized;
    DecodeUtf8( text, decoded );
    Normalize( decoded, normalized );
    const Int32 maxLength = GetIntProperty( EWidgetProperty_MaxLength );
    if ( maxLength > 0 && (Int32) normalized.size() > maxLength )
        normalized.resize( (size_t) maxLength );
    m_text = normalized;
    m_caret = 0;
    m_anchor = 0;
    m_preferredX = -1;
    m_scroll = 0;
    m_scrollX = 0;
    m_undo.clear();
    m_redo.clear();
    m_lastEditTyping = false;
    InvalidateLayout();
    PublishText( false );
    NotifyObservers( CaretMovedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

CString
CTextEditor::GetText( void ) const
{GUCEF_TRACE;

    return Encode( m_text, 0, (UInt32) m_text.size() );
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetLength( void ) const
{GUCEF_TRACE;

    return (UInt32) m_text.size();
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetCaret( void ) const
{GUCEF_TRACE;

    return m_caret;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::SetCaret( UInt32 index, bool extendSelection )
{GUCEF_TRACE;

    if ( index > (UInt32) m_text.size() )
        return false;
    MoveCaret( index, extendSelection, false );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::Select( UInt32 anchor, UInt32 caret )
{GUCEF_TRACE;

    if ( anchor > (UInt32) m_text.size() || caret > (UInt32) m_text.size() )
        return false;
    m_anchor = anchor;
    MoveCaret( caret, true, false );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::SelectAll( void )
{GUCEF_TRACE;

    Select( 0, (UInt32) m_text.size() );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::ClearSelection( void )
{GUCEF_TRACE;

    if ( m_anchor == m_caret )
        return;
    m_anchor = m_caret;
    MarkDirty();
    NotifyObservers( CaretMovedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::HasSelection( void ) const
{GUCEF_TRACE;

    return m_anchor != m_caret;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetSelectionStart( void ) const
{GUCEF_TRACE;

    return m_anchor < m_caret ? m_anchor : m_caret;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetSelectionEnd( void ) const
{GUCEF_TRACE;

    return m_anchor < m_caret ? m_caret : m_anchor;
}

/*-------------------------------------------------------------------------*/

CString
CTextEditor::GetSelectedText( void ) const
{GUCEF_TRACE;

    return Encode( m_text, GetSelectionStart(), GetSelectionEnd() );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::PushUndo( EEditKind kind )
{GUCEF_TRACE;

    // typing goes into one step until something else happens
    if ( EDIT_TYPING == kind && m_lastEditTyping && !m_undo.empty() )
        return;
    SUndoStep step;
    step.text = m_text;
    step.caret = m_caret;
    step.anchor = m_anchor;
    m_undo.push_back( step );
    if ( m_undo.size() > (size_t) MAX_UNDO_STEPS )
        m_undo.erase( m_undo.begin() );
    m_redo.clear();
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::ApplyEdit( UInt32 first, UInt32 last, const TCodePointVector& insert, EEditKind kind )
{GUCEF_TRACE;

    if ( GetBoolProperty( EWidgetProperty_ReadOnly ) || first > last || last > (UInt32) m_text.size() )
        return false;
    TCodePointVector added = insert;
    const Int32 maxLength = GetIntProperty( EWidgetProperty_MaxLength );
    if ( maxLength > 0 )
    {
        const Int32 room = maxLength - ( (Int32) m_text.size() - (Int32) ( last - first ) );
        if ( room <= 0 )
            added.clear();
        else
        if ( (Int32) added.size() > room )
            added.resize( (size_t) room );
    }
    if ( first == last && added.empty() )
        return false;
    PushUndo( kind );
    m_text.erase( m_text.begin() + first, m_text.begin() + last );
    m_text.insert( m_text.begin() + first, added.begin(), added.end() );
    m_caret = first + (UInt32) added.size();
    m_anchor = m_caret;
    m_preferredX = -1;
    m_lastEditTyping = EDIT_TYPING == kind;
    InvalidateLayout();
    ScrollCaretIntoView();
    PublishText( true );
    NotifyObservers( CaretMovedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::PublishText( bool byUser )
{GUCEF_TRACE;

    m_updatingText = true;
    const CString text = GetText();
    if ( byUser )
        ChangeValueByUser( EWidgetProperty_Text, text );
    else
        SetProperty( EWidgetProperty_Text, text );
    SetIntProperty( EWidgetProperty_ScrollPosition, m_scroll );
    m_updatingText = false;
    MarkDirty();
    NotifyObservers( TextChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::ReplaceSelection( const CString& text )
{GUCEF_TRACE;

    TCodePointVector decoded, normalized;
    DecodeUtf8( text, decoded );
    Normalize( decoded, normalized );
    const bool typing = 1 == normalized.size() && ' ' != normalized[ 0 ] && '\n' != normalized[ 0 ] && !HasSelection();
    return ApplyEdit( GetSelectionStart(), GetSelectionEnd(), normalized, typing ? EDIT_TYPING : EDIT_OTHER );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::DeleteSelection( void )
{GUCEF_TRACE;

    if ( !HasSelection() )
        return false;
    return ApplyEdit( GetSelectionStart(), GetSelectionEnd(), TCodePointVector(), EDIT_OTHER );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::Copy( void )
{GUCEF_TRACE;

    if ( !HasSelection() )
        return false;
    return CSecretInput::WriteClipboardText( GetSelectedText() );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::Cut( void )
{GUCEF_TRACE;

    if ( !HasSelection() || GetBoolProperty( EWidgetProperty_ReadOnly ) )
        return false;
    if ( !Copy() )
        return false;
    return DeleteSelection();
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::Paste( void )
{GUCEF_TRACE;

    if ( GetBoolProperty( EWidgetProperty_ReadOnly ) )
        return false;
    CString text;
    if ( !CSecretInput::ReadClipboardText( text ) || text.IsNULLOrEmpty() )
        return false;
    TCodePointVector decoded, normalized;
    DecodeUtf8( text, decoded );
    Normalize( decoded, normalized );
    return ApplyEdit( GetSelectionStart(), GetSelectionEnd(), normalized, EDIT_OTHER );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::CanUndo( void ) const
{GUCEF_TRACE;

    return !m_undo.empty() && !GetBoolProperty( EWidgetProperty_ReadOnly );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::CanRedo( void ) const
{GUCEF_TRACE;

    return !m_redo.empty() && !GetBoolProperty( EWidgetProperty_ReadOnly );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::Undo( void )
{GUCEF_TRACE;

    if ( !CanUndo() )
        return false;
    SUndoStep now;
    now.text = m_text;
    now.caret = m_caret;
    now.anchor = m_anchor;
    m_redo.push_back( now );
    const SUndoStep& step = m_undo.back();
    m_text = step.text;
    m_caret = step.caret;
    m_anchor = step.anchor;
    m_undo.pop_back();
    m_lastEditTyping = false;
    m_preferredX = -1;
    InvalidateLayout();
    ScrollCaretIntoView();
    PublishText( true );
    NotifyObservers( CaretMovedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::Redo( void )
{GUCEF_TRACE;

    if ( !CanRedo() )
        return false;
    SUndoStep now;
    now.text = m_text;
    now.caret = m_caret;
    now.anchor = m_anchor;
    m_undo.push_back( now );
    const SUndoStep& step = m_redo.back();
    m_text = step.text;
    m_caret = step.caret;
    m_anchor = step.anchor;
    m_redo.pop_back();
    m_lastEditTyping = false;
    m_preferredX = -1;
    InvalidateLayout();
    ScrollCaretIntoView();
    PublishText( true );
    NotifyObservers( CaretMovedEvent );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::CharWidth( UInt32 codePoint ) const
{GUCEF_TRACE;

    TWidthMap::const_iterator i = m_widths.find( codePoint );
    if ( i != m_widths.end() )
        return (*i).second;
    Int32 width = FallbackCharWidth;
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL != context )
    {
        CString text;
        text.Append( codePoint );
        Int32 measured = 0, height = 0;
        if ( context->MeasureText( GetPropertyRef( EWidgetProperty_Font ), text, 0, measured, height ) )
            width = measured;
    }
    m_widths[ codePoint ] = width;
    return width;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::RangeWidth( UInt32 first, UInt32 last ) const
{GUCEF_TRACE;

    Int32 width = 0;
    for ( UInt32 i=first; i<last && i<(UInt32)m_text.size(); ++i )
        width += CharWidth( m_text[ i ] );
    return width;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::GetLineHeight( void ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return FallbackLineHeight;
    const Int32 height = context->GetLineHeight( GetPropertyRef( EWidgetProperty_Font ) );
    return height > 0 ? height : FallbackLineHeight;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::GetPadding( void ) const
{GUCEF_TRACE;

    const Int32 padding = GetIntProperty( EWidgetProperty_Padding );
    return padding < 0 ? 0 : padding;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::IsWrapping( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_WordWrap );
}

/*-------------------------------------------------------------------------*/

CRect
CTextEditor::GetTextRect( void ) const
{GUCEF_TRACE;

    // the room of the scroll bar is always kept, so the lines do not break again when it comes
    const CRect& rect = GetRect();
    const Int32 inset = 1 + GetPadding();
    const Int32 width = rect.width - 2 * inset - (Int32) SCROLLBAR_WIDTH;
    const Int32 height = rect.height - 2 * inset;
    return CRect( inset, inset, width > 0 ? width : 0, height > 0 ? height : 0 );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::InvalidateLayout( void )
{GUCEF_TRACE;

    m_layoutValid = false;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::EnsureLayout( void ) const
{GUCEF_TRACE;

    const Int32 width = GetTextRect().width;
    if ( m_layoutValid && width == m_layoutWidth )
        return;
    m_layoutValid = true;
    m_layoutWidth = width;
    m_lines.clear();
    const bool wrap = IsWrapping() && width > 0;
    const UInt32 count = (UInt32) m_text.size();
    UInt32 paragraph = 0;
    while ( true )
    {
        UInt32 paragraphEnd = paragraph;
        while ( paragraphEnd < count && '\n' != m_text[ paragraphEnd ] )
            ++paragraphEnd;

        UInt32 start = paragraph;
        if ( wrap )
        {
            Int32 lineWidth = 0;
            UInt32 breakAfter = start;      // the position after the last space of the line, 'start' for none
            UInt32 i = start;
            while ( i < paragraphEnd )
            {
                const UInt32 c = m_text[ i ];
                const Int32 w = CharWidth( c );
                // spaces may hang over the edge; another character that does not fit starts the next line
                if ( ' ' != c && lineWidth + w > width && i > start )
                {
                    TDisplayLine line;
                    line.start = start;
                    line.end = breakAfter > start ? breakAfter : i;
                    line.softBreak = true;
                    m_lines.push_back( line );
                    start = line.end;
                    breakAfter = start;
                    lineWidth = RangeWidth( start, i );
                    continue;
                }
                lineWidth += w;
                ++i;
                if ( ' ' == c )
                    breakAfter = i;
            }
        }
        TDisplayLine line;
        line.start = start;
        line.end = paragraphEnd;
        line.softBreak = false;
        m_lines.push_back( line );
        if ( paragraphEnd >= count )
            break;
        paragraph = paragraphEnd + 1;
    }
}

/*-------------------------------------------------------------------------*/

const CTextEditor::TDisplayLineVector&
CTextEditor::GetDisplayLines( void ) const
{GUCEF_TRACE;

    EnsureLayout();
    return m_lines;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetDisplayLineCount( void ) const
{GUCEF_TRACE;

    EnsureLayout();
    return (UInt32) m_lines.size();
}

/*-------------------------------------------------------------------------*/

CString
CTextEditor::GetDisplayLineText( UInt32 line ) const
{GUCEF_TRACE;

    EnsureLayout();
    if ( line >= (UInt32) m_lines.size() )
        return CString::Empty;
    return Encode( m_text, m_lines[ line ].start, m_lines[ line ].end );
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetLineOfIndex( UInt32 index ) const
{GUCEF_TRACE;

    EnsureLayout();
    UInt32 low = 0, high = (UInt32) m_lines.size();
    // the last line that starts at or before the index
    while ( high - low > 1 )
    {
        const UInt32 middle = ( low + high ) / 2;
        if ( m_lines[ middle ].start <= index )
            low = middle;
        else
            high = middle;
    }
    return low;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::LineX( const TDisplayLine& line, UInt32 index ) const
{GUCEF_TRACE;

    return RangeWidth( line.start, index < line.end ? index : line.end );
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::LineEndForCaret( UInt32 line ) const
{GUCEF_TRACE;

    // the end of a broken line is the start of the next one: the caret stays before the last character of it
    const TDisplayLine& shown = m_lines[ line ];
    if ( shown.softBreak && shown.end > shown.start )
        return shown.end - 1;
    return shown.end;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::IndexAtX( const TDisplayLine& line, Int32 x ) const
{GUCEF_TRACE;

    Int32 left = 0;
    for ( UInt32 i=line.start; i<line.end; ++i )
    {
        const Int32 w = CharWidth( m_text[ i ] );
        if ( x < left + ( w + 1 ) / 2 )
            return i;
        left += w;
    }
    if ( line.softBreak && line.end > line.start )
        return line.end - 1;
    return line.end;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetIndexAt( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    EnsureLayout();
    const CRect text = GetTextRect();
    const Int32 lineHeight = GetLineHeight();
    Int32 line = ( localY - text.top + m_scroll ) / lineHeight;
    if ( localY - text.top + m_scroll < 0 )
        line = -1;
    if ( line < 0 )
        return 0;
    if ( line >= (Int32) m_lines.size() )
        return (UInt32) m_text.size();
    return IndexAtX( m_lines[ (UInt32) line ], localX - text.left + m_scrollX );
}

/*-------------------------------------------------------------------------*/

CRect
CTextEditor::GetCaretRect( void ) const
{GUCEF_TRACE;

    EnsureLayout();
    const CRect text = GetTextRect();
    const Int32 lineHeight = GetLineHeight();
    const UInt32 line = GetLineOfIndex( m_caret );
    const Int32 x = text.left + LineX( m_lines[ line ], m_caret ) - m_scrollX;
    const Int32 y = text.top + (Int32) line * lineHeight - m_scroll;
    return CRect( x, y, 1, lineHeight );
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::GetVisibleLineCount( void ) const
{GUCEF_TRACE;

    const Int32 lines = GetTextRect().height / GetLineHeight();
    return lines > 0 ? (UInt32) lines : 1;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::GetContentHeight( void ) const
{GUCEF_TRACE;

    EnsureLayout();
    return (Int32) m_lines.size() * GetLineHeight();
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::GetMaxScrollPosition( void ) const
{GUCEF_TRACE;

    const Int32 range = GetContentHeight() - GetTextRect().height;
    return range > 0 ? range : 0;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::IsScrollable( void ) const
{GUCEF_TRACE;

    return GetMaxScrollPosition() > 0;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::GetScrollPosition( void ) const
{GUCEF_TRACE;

    return m_scroll;
}

/*-------------------------------------------------------------------------*/

Int32
CTextEditor::GetHorizontalScrollPosition( void ) const
{GUCEF_TRACE;

    return m_scrollX;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::ClampScroll( void )
{GUCEF_TRACE;

    const Int32 maximum = GetMaxScrollPosition();
    if ( m_scroll > maximum )
        m_scroll = maximum;
    if ( m_scroll < 0 )
        m_scroll = 0;
    if ( IsWrapping() || m_scrollX < 0 )
        m_scrollX = 0;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::SetScrollPosition( Int32 pixels )
{GUCEF_TRACE;

    const Int32 before = m_scroll;
    m_scroll = pixels;
    ClampScroll();
    if ( before == m_scroll )
        return false;
    SetIntProperty( EWidgetProperty_ScrollPosition, m_scroll );
    MarkDirty();
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::ScrollCaretIntoView( void )
{GUCEF_TRACE;

    EnsureLayout();
    const CRect text = GetTextRect();
    const Int32 lineHeight = GetLineHeight();
    const UInt32 line = GetLineOfIndex( m_caret );
    const Int32 top = (Int32) line * lineHeight;
    Int32 scroll = m_scroll;
    if ( top < scroll )
        scroll = top;
    else
    if ( top + lineHeight > scroll + text.height )
        scroll = top + lineHeight - text.height;
    if ( !IsWrapping() && text.width > 0 )
    {
        const Int32 x = LineX( m_lines[ line ], m_caret );
        if ( x < m_scrollX )
            m_scrollX = x;
        else
        if ( x + 1 > m_scrollX + text.width )
            m_scrollX = x + 1 - text.width;
    }
    m_scroll = scroll;
    ClampScroll();
    SetIntProperty( EWidgetProperty_ScrollPosition, m_scroll );
    MarkDirty();
}

/*-------------------------------------------------------------------------*/

CRect
CTextEditor::GetTrackRect( void ) const
{GUCEF_TRACE;

    if ( !IsScrollable() )
        return CRect();
    const CRect& rect = GetRect();
    return CRect( rect.width - 1 - (Int32) SCROLLBAR_WIDTH, 1, (Int32) SCROLLBAR_WIDTH, rect.height - 2 > 0 ? rect.height - 2 : 0 );
}

/*-------------------------------------------------------------------------*/

CRect
CTextEditor::GetThumbRect( void ) const
{GUCEF_TRACE;

    const CRect track = GetTrackRect();
    if ( track.IsEmpty() )
        return CRect();
    const Int32 content = GetContentHeight();
    const Int32 view = GetTextRect().height;
    Int32 height = content > 0 ? (Int32) ( (Int64) track.height * view / content ) : track.height;
    if ( height < (Int32) MIN_THUMB_HEIGHT )
        height = (Int32) MIN_THUMB_HEIGHT;
    if ( height > track.height )
        height = track.height;
    const Int32 range = GetMaxScrollPosition();
    const Int32 top = range > 0 ? (Int32) ( (Int64) ( track.height - height ) * m_scroll / range ) : 0;
    return CRect( track.left, track.top + top, track.width, height );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::DragThumbTo( Int32 localY )
{GUCEF_TRACE;

    const CRect track = GetTrackRect();
    const CRect thumb = GetThumbRect();
    const Int32 room = track.height - thumb.height;
    if ( room <= 0 )
        return;
    const Int32 top = localY - m_thumbGrabOffset - track.top;
    SetScrollPosition( (Int32) ( (Int64) GetMaxScrollPosition() * top / room ) );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::MoveCaret( UInt32 index, bool extend, bool keepPreferredX )
{GUCEF_TRACE;

    if ( index > (UInt32) m_text.size() )
        index = (UInt32) m_text.size();
    const bool changed = index != m_caret || ( !extend && m_anchor != m_caret );
    m_caret = index;
    if ( !extend )
        m_anchor = index;
    if ( !keepPreferredX )
        m_preferredX = -1;
    m_lastEditTyping = false;
    m_blinkTime = 0;
    m_caretOn = HasFocus();
    ScrollCaretIntoView();
    if ( changed )
        NotifyObservers( CaretMovedEvent );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::MoveVertically( Int32 lines, bool extend )
{GUCEF_TRACE;

    EnsureLayout();
    const Int32 line = (Int32) GetLineOfIndex( m_caret );
    if ( m_preferredX < 0 )
        m_preferredX = LineX( m_lines[ (UInt32) line ], m_caret );
    const Int32 target = line + lines;
    if ( target < 0 )
    {
        MoveCaret( 0, extend, true );
        return;
    }
    if ( target >= (Int32) m_lines.size() )
    {
        MoveCaret( (UInt32) m_text.size(), extend, true );
        return;
    }
    MoveCaret( IndexAtX( m_lines[ (UInt32) target ], m_preferredX ), extend, true );
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::WordStartBefore( UInt32 index ) const
{GUCEF_TRACE;

    UInt32 i = index;
    while ( i > 0 && !IsWordCharacter( m_text[ i - 1 ] ) )
        --i;
    while ( i > 0 && IsWordCharacter( m_text[ i - 1 ] ) )
        --i;
    return i;
}

/*-------------------------------------------------------------------------*/

UInt32
CTextEditor::WordEndAfter( UInt32 index ) const
{GUCEF_TRACE;

    const UInt32 count = (UInt32) m_text.size();
    UInt32 i = index;
    while ( i < count && IsWordCharacter( m_text[ i ] ) )
        ++i;
    while ( i < count && !IsWordCharacter( m_text[ i ] ) && '\n' != m_text[ i ] )
        ++i;
    return i;
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    const bool shift = HasModifier( modifiers, INPUT::KEYMOD_SHIFT );
    const bool ctrl = HasModifier( modifiers, INPUT::KEYMOD_CTRL );
    if ( HasModifier( modifiers, INPUT::KEYMOD_ALT ) )
        return false;
    EnsureLayout();
    switch ( keyCode )
    {
        case INPUT::KEYCODE_LEFT:
        {
            if ( HasSelection() && !shift && !ctrl )
                MoveCaret( GetSelectionStart(), false, false );
            else
                MoveCaret( ctrl ? WordStartBefore( m_caret ) : ( m_caret > 0 ? m_caret - 1 : 0 ), shift, false );
            return true;
        }
        case INPUT::KEYCODE_RIGHT:
        {
            if ( HasSelection() && !shift && !ctrl )
                MoveCaret( GetSelectionEnd(), false, false );
            else
                MoveCaret( ctrl ? WordEndAfter( m_caret ) : m_caret + 1, shift, false );
            return true;
        }
        case INPUT::KEYCODE_UP:
        {
            MoveVertically( -1, shift );
            return true;
        }
        case INPUT::KEYCODE_DOWN:
        {
            MoveVertically( 1, shift );
            return true;
        }
        case INPUT::KEYCODE_PGUP:
        case INPUT::KEYCODE_PGDOWN:
        {
            const Int32 page = (Int32) GetVisibleLineCount() > 1 ? (Int32) GetVisibleLineCount() - 1 : 1;
            const Int32 lines = INPUT::KEYCODE_PGUP == keyCode ? -page : page;
            // the view moves with the caret, so the caret stays at its place on the screen
            SetScrollPosition( m_scroll + lines * GetLineHeight() );
            MoveVertically( lines, shift );
            return true;
        }
        case INPUT::KEYCODE_HOME:
        {
            MoveCaret( ctrl ? 0 : m_lines[ GetLineOfIndex( m_caret ) ].start, shift, false );
            return true;
        }
        case INPUT::KEYCODE_END:
        {
            MoveCaret( ctrl ? (UInt32) m_text.size() : LineEndForCaret( GetLineOfIndex( m_caret ) ), shift, false );
            return true;
        }
        case INPUT::KEYCODE_RETURN:
        case INPUT::KEYCODE_NUMPADENTER:
        {
            if ( GetBoolProperty( EWidgetProperty_ReadOnly ) )
                return false;
            TCodePointVector line( 1, '\n' );
            ApplyEdit( GetSelectionStart(), GetSelectionEnd(), line, EDIT_OTHER );
            return true;
        }
        case INPUT::KEYCODE_BACK:
        {
            if ( HasSelection() )
                DeleteSelection();
            else
            if ( m_caret > 0 )
                ApplyEdit( ctrl ? WordStartBefore( m_caret ) : m_caret - 1, m_caret, TCodePointVector(), EDIT_OTHER );
            return true;
        }
        case INPUT::KEYCODE_DELETE:
        {
            if ( shift && !ctrl )
            {
                Cut();
                return true;
            }
            if ( HasSelection() )
                DeleteSelection();
            else
            if ( m_caret < (UInt32) m_text.size() )
                ApplyEdit( m_caret, ctrl ? WordEndAfter( m_caret ) : m_caret + 1, TCodePointVector(), EDIT_OTHER );
            return true;
        }
        case INPUT::KEYCODE_INSERT:
        {
            if ( ctrl && !shift )
            {
                Copy();
                return true;
            }
            if ( shift && !ctrl )
            {
                Paste();
                return true;
            }
            return false;
        }
        default:
            break;
    }
    if ( !ctrl )
        return false;
    switch ( keyCode )
    {
        case INPUT::KEYCODE_A: SelectAll(); return true;
        case INPUT::KEYCODE_C: Copy(); return true;
        case INPUT::KEYCODE_X: Cut(); return true;
        case INPUT::KEYCODE_V: Paste(); return true;
        case INPUT::KEYCODE_Z:
        {
            if ( shift )
                Redo();
            else
                Undo();
            return true;
        }
        case INPUT::KEYCODE_Y: Redo(); return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::IsReadOnly( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_ReadOnly );
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( KeyboardFocusReceivedEvent == eventId )
    {
        m_blinkTime = 0;
        m_caretOn = true;
        SetBoolProperty( EWidgetProperty_CaretVisible, true );
        MarkDirty();
        return true;
    }
    if ( KeyboardFocusLostEvent == eventId )
    {
        m_caretOn = false;
        m_dragging = false;
        SetBoolProperty( EWidgetProperty_CaretVisible, false );
        MarkDirty();
        return true;
    }
    if ( TextInputEvent == eventId )
    {
        if ( GetBoolProperty( EWidgetProperty_ReadOnly ) )
            return false;
        const CTextEventData* textData = static_cast< const CTextEventData* >( &eventData );
        TCodePointVector codePoints;
        DecodeUtf8( textData->text, codePoints );
        CString typed;
        for ( UInt32 i=0; i<(UInt32)codePoints.size(); ++i )
            if ( codePoints[ i ] >= 32 && 127 != codePoints[ i ] )
                typed.Append( codePoints[ i ] );
        if ( typed.IsNULLOrEmpty() )
            return false;
        ReplaceSelection( typed );
        return true;
    }
    if ( KeyDownEvent == eventId )
    {
        const CKeyEventData* key = static_cast< const CKeyEventData* >( &eventData );
        return HandleKey( key->keyCode, key->modifiers );
    }
    if ( MouseDownEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button )
            return false;
        const CRect track = GetTrackRect();
        if ( !track.IsEmpty() && track.Contains( pointer->localX, pointer->localY ) )
        {
            const CRect thumb = GetThumbRect();
            if ( thumb.Contains( pointer->localX, pointer->localY ) )
            {
                m_thumbDragged = true;
                m_thumbGrabOffset = pointer->localY - thumb.top;
            }
            else
            {
                // a press on the track pages towards it
                const Int32 page = (Int32) GetVisibleLineCount() * GetLineHeight();
                SetScrollPosition( m_scroll + ( pointer->localY < thumb.top ? -page : page ) );
            }
            return true;
        }
        m_dragging = true;
        MoveCaret( GetIndexAt( pointer->localX, pointer->localY ), HasModifier( pointer->modifiers, INPUT::KEYMOD_SHIFT ), false );
        return true;
    }
    if ( MouseMoveEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( m_thumbDragged )
        {
            DragThumbTo( pointer->localY );
            return true;
        }
        if ( m_dragging && 0 != ( pointer->buttonStates & ( 1u << MOUSEBUTTON_LEFT ) ) )
        {
            MoveCaret( GetIndexAt( pointer->localX, pointer->localY ), true, false );
            return true;
        }
        return false;
    }
    if ( MouseUpEvent == eventId || MouseCaptureLostEvent == eventId )
    {
        m_dragging = false;
        m_thumbDragged = false;
        return MouseUpEvent == eventId;
    }
    if ( MouseDoubleClickEvent == eventId || MouseTripleClickEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button || GetTrackRect().Contains( pointer->localX, pointer->localY ) )
            return false;
        const UInt32 index = GetIndexAt( pointer->localX, pointer->localY );
        const UInt32 count = (UInt32) m_text.size();
        UInt32 first = index, last = index;
        if ( MouseTripleClickEvent == eventId )
        {
            // the paragraph: from the line end before to the one after
            while ( first > 0 && '\n' != m_text[ first - 1 ] )
                --first;
            while ( last < count && '\n' != m_text[ last ] )
                ++last;
        }
        else
        {
            const bool word = index < count && IsWordCharacter( m_text[ index ] );
            while ( first > 0 && IsWordCharacter( m_text[ first - 1 ] ) == word && '\n' != m_text[ first - 1 ] )
                --first;
            while ( last < count && IsWordCharacter( m_text[ last ] ) == word && '\n' != m_text[ last ] )
                ++last;
        }
        m_dragging = false;
        Select( first, last );
        return true;
    }
    if ( MouseWheelEvent == eventId )
    {
        const CWheelEventData* wheel = static_cast< const CWheelEventData* >( &eventData );
        if ( !IsScrollable() )
            return false;
        SetScrollPosition( m_scroll - wheel->delta * (Int32) WHEEL_LINES * GetLineHeight() );
        return true;
    }
    return CDrawSurface::OnDefaultAction( eventId, eventData );
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    CDrawSurface::OnPropertyChanged( property, oldValue, newValue );
    switch ( property )
    {
        case EWidgetProperty_Text:
        {
            // a text set from outside: taken as SetText() takes it
            if ( !m_updatingText && newValue != GetText() )
                SetText( newValue );
            break;
        }
        case EWidgetProperty_Font:
        {
            m_widths.clear();
            InvalidateLayout();
            MarkDirty();
            break;
        }
        case EWidgetProperty_WordWrap:
        case EWidgetProperty_Padding:
        {
            InvalidateLayout();
            m_scrollX = 0;
            MarkDirty();
            break;
        }
        case EWidgetProperty_MaxLength:
        {
            const Int32 maxLength = GetIntProperty( EWidgetProperty_MaxLength );
            if ( maxLength > 0 && (Int32) m_text.size() > maxLength )
            {
                m_text.resize( (size_t) maxLength );
                if ( m_caret > (UInt32) maxLength )
                    m_caret = (UInt32) maxLength;
                if ( m_anchor > (UInt32) maxLength )
                    m_anchor = (UInt32) maxLength;
                InvalidateLayout();
                PublishText( false );
            }
            break;
        }
        case EWidgetProperty_EmptyText:
        case EWidgetProperty_TextColour:
        case EWidgetProperty_BackgroundColour:
        case EWidgetProperty_BorderColour:
        case EWidgetProperty_SelectionColour:
        case EWidgetProperty_TrackColour:
        case EWidgetProperty_ThumbColour:
        case EWidgetProperty_ReadOnly:
        case EWidgetProperty_Enabled:
        {
            MarkDirty();
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::GetNaturalSize( Int32& width, Int32& height ) const
{GUCEF_TRACE;

    // room for about 40 characters on 4 lines
    const Int32 inset = 2 * ( 1 + GetPadding() );
    width = 40 * CharWidth( 'M' ) + inset + (Int32) SCROLLBAR_WIDTH;
    height = 4 * GetLineHeight() + inset;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::MarkDirty( void )
{GUCEF_TRACE;

    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::Redraw( void )
{GUCEF_TRACE;

    Draw();
}

/*-------------------------------------------------------------------------*/

bool
CTextEditor::NeedsUpdate( void ) const
{GUCEF_TRACE;

    return IsEffectivelyVisible();
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    CDrawSurface::OnUpdate( deltaInMs );
    if ( HasFocus() )
    {
        m_blinkTime += deltaInMs;
        if ( m_blinkTime >= BlinkTimeInMs )
        {
            m_blinkTime %= BlinkTimeInMs;
            m_caretOn = !m_caretOn;
            SetBoolProperty( EWidgetProperty_CaretVisible, m_caretOn );
            m_dirty = true;
        }
    }
    else
    if ( m_caretOn )
    {
        m_caretOn = false;
        SetBoolProperty( EWidgetProperty_CaretVisible, false );
        m_dirty = true;
    }
    const CRect& rect = GetRect();
    if ( rect.IsEmpty() )
        return;
    if ( m_dirty || rect.width != m_builtWidth || rect.height != m_builtHeight || HasFocus() != m_drawnFocus )
        Draw();
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::AdjustPlacement( CRect& rect, const CRect& area, bool sizeFromArea )
{GUCEF_TRACE;

    CDrawSurface::AdjustPlacement( rect, area, sizeFromArea );
    // a new size is laid out in the same pass, before the frame shows the old drawing
    if ( !rect.IsEmpty() && ( rect.width != m_builtWidth || rect.height != m_builtHeight ) )
        m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
CTextEditor::Draw( void )
{GUCEF_TRACE;

    m_dirty = false;
    const CRect& rect = GetRect();
    m_builtWidth = rect.width;
    m_builtHeight = rect.height;
    m_drawnFocus = HasFocus();
    Clear();
    if ( rect.IsEmpty() )
    {
        Commit();
        return;
    }
    EnsureLayout();
    ClampScroll();

    const CRect area( 0, 0, rect.width, rect.height );
    const bool enabled = IsEffectivelyEnabled();
    FillRect( area, ColourOr( *this, EWidgetProperty_BackgroundColour, CColour( 20, 20, 24, 255 ) ) );
    const CColour border = m_drawnFocus ? CColour( 200, 200, 90, 255 ) : ColourOr( *this, EWidgetProperty_BorderColour, CColour( 120, 120, 128, 255 ) );
    StrokeRect( area, border, 1 );

    const CString& font = GetPropertyRef( EWidgetProperty_Font );
    CColour textColour = ColourOr( *this, EWidgetProperty_TextColour, CColour( 235, 235, 235, 255 ) );
    if ( !enabled )
        textColour = CColour( 128, 128, 128, 255 );
    const CColour selectionColour = ColourOr( *this, EWidgetProperty_SelectionColour, CColour( 60, 90, 160, 255 ) );
    const CRect text = GetTextRect();
    const Int32 lineHeight = GetLineHeight();
    PushClip( text );

    if ( m_text.empty() )
    {
        const CString& placeholder = GetPropertyRef( EWidgetProperty_EmptyText );
        if ( !placeholder.IsNULLOrEmpty() )
        {
            // between the text and the field, closer to the text, so it stays readable
            const CColour field = ColourOr( *this, EWidgetProperty_BackgroundColour, CColour( 20, 20, 24, 255 ) );
            CColour dimmed = textColour;
            dimmed.r = (UInt8) ( ( (Int32) field.r * 35 + (Int32) textColour.r * 65 ) / 100 );
            dimmed.g = (UInt8) ( ( (Int32) field.g * 35 + (Int32) textColour.g * 65 ) / 100 );
            dimmed.b = (UInt8) ( ( (Int32) field.b * 35 + (Int32) textColour.b * 65 ) / 100 );
            const CString::StringVector lines = placeholder.ParseElements( '\n', true );
            CGUIContext* context = GetContext();
            for ( UInt32 l=0; l<(UInt32)lines.size(); ++l )
            {
                // shortened with "..." to the width, so it is never cut at the edge
                bool cut = false;
                const CString shown = GUCEF_NULL != context ? CWidgetPainter::FitText( *context, font, lines[ l ], text.width, cut ) : lines[ l ];
                if ( !shown.IsNULLOrEmpty() && ( (Int32) l + 1 ) * lineHeight <= text.height )
                    DrawString( font, shown, text.left, text.top + (Int32) l * lineHeight, dimmed );
            }
        }
    }

    const UInt32 selectionStart = GetSelectionStart();
    const UInt32 selectionEnd = GetSelectionEnd();
    const Int32 firstLine = m_scroll / lineHeight;
    const Int32 lastLine = ( m_scroll + text.height - 1 ) / lineHeight;
    for ( Int32 l=firstLine; l<=lastLine && l<(Int32)m_lines.size(); ++l )
    {
        const TDisplayLine& line = m_lines[ (UInt32) l ];
        const Int32 y = text.top + l * lineHeight - m_scroll;
        if ( selectionStart < selectionEnd && selectionStart <= line.end && selectionEnd >= line.start )
        {
            const UInt32 from = selectionStart > line.start ? selectionStart : line.start;
            const UInt32 to = selectionEnd < line.end ? selectionEnd : line.end;
            Int32 left = text.left + LineX( line, from ) - m_scrollX;
            Int32 width = RangeWidth( from, to );
            // the line end inside the selection is shown as a little room after the text
            if ( selectionEnd > line.end && !line.softBreak )
                width += CharWidth( ' ' ) > 0 ? CharWidth( ' ' ) : 4;
            if ( width > 0 )
                FillRect( CRect( left, y, width, lineHeight ), selectionColour );
        }
        // spaces at the end of a line draw nothing and may hang over the edge: they are left out
        UInt32 drawStart = line.start;
        UInt32 drawEnd = line.end;
        while ( drawEnd > drawStart && ' ' == m_text[ drawEnd - 1 ] )
            --drawEnd;
        Int32 left = 0;
        if ( !IsWrapping() )
        {
            // a line scrolled sideways: the characters that are wholly in view
            while ( drawStart < drawEnd && left < m_scrollX )
                left += CharWidth( m_text[ drawStart++ ] );
            Int32 right = left;
            UInt32 last = drawStart;
            while ( last < drawEnd && right + CharWidth( m_text[ last ] ) <= m_scrollX + text.width )
                right += CharWidth( m_text[ last++ ] );
            drawEnd = last;
        }
        if ( drawEnd > drawStart )
            DrawString( font, Encode( m_text, drawStart, drawEnd ), text.left + left - m_scrollX, y, textColour );
    }

    if ( m_drawnFocus && m_caretOn )
    {
        const CRect caret = GetCaretRect();
        FillRect( CRect( caret.left, caret.top, 1, caret.height ), textColour );
    }
    PopClip();

    const CRect track = GetTrackRect();
    if ( !track.IsEmpty() )
    {
        FillRect( track, ColourOr( *this, EWidgetProperty_TrackColour, CColour( 40, 40, 46, 255 ) ) );
        FillRect( GetThumbRect(), ColourOr( *this, EWidgetProperty_ThumbColour, CColour( 110, 110, 122, 255 ) ) );
    }
    Commit();
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
