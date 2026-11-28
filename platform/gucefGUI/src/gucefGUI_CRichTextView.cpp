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

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_CSECRETINPUT_H
#include "gucefGUI_CSecretInput.h"
#define GUCEF_GUI_CSECRETINPUT_H
#endif /* GUCEF_GUI_CSECRETINPUT_H ? */

#include "gucefGUI_CRichTextView.h"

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

const CORE::CEvent CRichTextView::LinkActivatedEvent = "GUCEF::GUI::CRichTextView::LinkActivatedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** The thumb never gets smaller than this, so it can be grabbed */
const Int32 MinThumbHeight = 32;

/** Room kept around a link that is scrolled into view */
const Int32 ScrollIntoViewMargin = 8;

Int32
Clamp( Int32 value, Int32 low, Int32 high )
{
    if ( value > high )
        value = high;
    if ( value < low )
        value = low;
    return value;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CRichTextView::RegisterEvents( void )
{GUCEF_TRACE;

    LinkActivatedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CRichTextView::CRichTextView( void )
    : CWidget( "RichTextView" )
    , m_content()
    , m_layout()
    , m_layoutValid( false )
    , m_layoutWidth( 0 )
    , m_updatingText( false )
    , m_updatingMarkup( false )
    , m_selected( false )
    , m_thumbDragged( false )
    , m_thumbGrabOffset( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CRichTextView::~CRichTextView()
{GUCEF_TRACE;

}

/*-------------------------------------------------------------------------*/

CWidget*
CRichTextView::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CRichTextView();
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::MirrorText( void )
{GUCEF_TRACE;

    m_updatingText = true;
    SetProperty( EWidgetProperty_Text, m_content.ToPlainText() );
    m_updatingText = false;
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::ShowContent( void )
{GUCEF_TRACE;

    m_layoutValid = false;
    m_selected = false;
    if ( GetFocusedLink() >= 0 )
        SetIntProperty( EWidgetProperty_FocusedLink, -1 );
    SetIntProperty( EWidgetProperty_HoverIndex, -1 );
    SetIntProperty( EWidgetProperty_ScrollPosition, 0 );
    MirrorText();
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::SetMarkup( const CString& markup, const CIHelpSource* source )
{GUCEF_TRACE;

    m_updatingMarkup = true;
    SetProperty( EWidgetProperty_Markup, markup );
    m_updatingMarkup = false;
    m_content.SetMarkup( markup, source );
    ShowContent();
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::SetBlocks( const CHelpDocument::TBlockVector& blocks, const CIHelpSource* source )
{GUCEF_TRACE;

    m_content.SetBlocks( blocks, source );
    ShowContent();
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::SetPlainText( const CString& text )
{GUCEF_TRACE;

    m_content.SetPlainText( text );
    ShowContent();
}

/*-------------------------------------------------------------------------*/

const CRichTextContent&
CRichTextView::GetContent( void ) const
{GUCEF_TRACE;

    return m_content;
}

/*-------------------------------------------------------------------------*/

CString
CRichTextView::GetPlainText( void ) const
{GUCEF_TRACE;

    return m_content.ToPlainText();
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetTrackWidth( void ) const
{GUCEF_TRACE;

    Int32 bar = GetIntProperty( EWidgetProperty_ScrollBarWidth );
    if ( bar < 0 )
        bar = 0;
    return bar > GetRect().width ? GetRect().width : bar;
}

/*-------------------------------------------------------------------------*/

CRect
CRichTextView::GetTextRect( void ) const
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    Int32 padding = GetIntProperty( EWidgetProperty_Padding );
    if ( padding < 0 )
        padding = 0;
    const Int32 width = rect.width - GetTrackWidth() - 2 * padding;
    const Int32 height = rect.height - 2 * padding;
    return CRect( padding, padding, width > 0 ? width : 0, height > 0 ? height : 0 );
}

/*-------------------------------------------------------------------------*/

const CRichTextLayout&
CRichTextView::GetLayout( void ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return m_layout;
    const Int32 width = GetTextRect().width;
    if ( m_layoutValid && width == m_layoutWidth )
        return m_layout;

    const CRichTextLayout::CFonts fonts( GetPropertyRef( EWidgetProperty_Font ), GetPropertyRef( EWidgetProperty_BoldFont ), GetPropertyRef( EWidgetProperty_HeadingFont ) );
    m_layout.Build( m_content, *context, fonts, width );
    m_layoutValid = true;
    m_layoutWidth = width;
    return m_layout;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetContentHeight( void ) const
{GUCEF_TRACE;

    const CRect text = GetTextRect();
    return GetLayout().GetContentHeight() + 2 * text.top;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetViewportHeight( void ) const
{GUCEF_TRACE;

    return GetRect().height < 0 ? 0 : GetRect().height;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetMaxScrollPosition( void ) const
{GUCEF_TRACE;

    const Int32 range = GetContentHeight() - GetViewportHeight();
    return range > 0 ? range : 0;
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::IsScrollable( void ) const
{GUCEF_TRACE;

    return GetMaxScrollPosition() > 0;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetScrollPosition( void ) const
{GUCEF_TRACE;

    return Clamp( GetIntProperty( EWidgetProperty_ScrollPosition ), 0, GetMaxScrollPosition() );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::SetScrollPosition( Int32 pixels )
{GUCEF_TRACE;

    return SetIntProperty( EWidgetProperty_ScrollPosition, Clamp( pixels, 0, GetMaxScrollPosition() ) );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::ScrollByUser( Int32 position )
{GUCEF_TRACE;

    position = Clamp( position, 0, GetMaxScrollPosition() );
    if ( position == GetScrollPosition() )
        return false;
    return ChangeValueByUser( EWidgetProperty_ScrollPosition, CORE::Int32ToString( position ) );
}

/*-------------------------------------------------------------------------*/

CRect
CRichTextView::GetTrackRect( void ) const
{GUCEF_TRACE;

    const Int32 bar = GetTrackWidth();
    if ( bar <= 0 )
        return CRect();
    const CRect& rect = GetRect();
    return CRect( rect.width - bar, 0, bar, rect.height );
}

/*-------------------------------------------------------------------------*/

CRect
CRichTextView::GetThumbRect( void ) const
{GUCEF_TRACE;

    const CRect track = GetTrackRect();
    if ( !IsScrollable() || track.IsEmpty() )
        return CRect();
    const Int32 content = GetContentHeight();
    Int32 height = (Int32)( (Int64) track.height * GetViewportHeight() / content );
    if ( height < MinThumbHeight )
        height = MinThumbHeight;
    if ( height > track.height )
        height = track.height;
    const Int32 range = GetMaxScrollPosition();
    const Int32 top = range > 0 ? (Int32)( (Int64)( track.height - height ) * GetScrollPosition() / range ) : 0;
    return CRect( track.left, track.top + top, track.width, height );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::IsThumbDragged( void ) const
{GUCEF_TRACE;

    return m_thumbDragged;
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::DragThumbTo( Int32 localY )
{GUCEF_TRACE;

    const CRect track = GetTrackRect();
    const CRect thumb = GetThumbRect();
    const Int32 travel = track.height - thumb.height;
    if ( travel <= 0 )
        return;
    const Int32 top = Clamp( localY - m_thumbGrabOffset - track.top, 0, travel );
    ScrollByUser( (Int32)( ( (Int64) top * GetMaxScrollPosition() + travel / 2 ) / travel ) );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::ScrollRectIntoView( const CRect& textRect )
{GUCEF_TRACE;

    if ( !IsScrollable() )
        return false;
    const Int32 padding = GetTextRect().top;
    const Int32 top = textRect.top + padding - GetScrollPosition();
    const Int32 bottom = textRect.Bottom() + padding - GetScrollPosition();
    const Int32 viewport = GetViewportHeight();
    Int32 delta = 0;
    if ( textRect.height + 2 * ScrollIntoViewMargin >= viewport || top < ScrollIntoViewMargin )
        delta = top - ScrollIntoViewMargin;
    else
    if ( bottom > viewport - ScrollIntoViewMargin )
        delta = bottom - ( viewport - ScrollIntoViewMargin );
    const Int32 position = Clamp( GetScrollPosition() + delta, 0, GetMaxScrollPosition() );
    if ( position == GetScrollPosition() )
        return false;
    return SetIntProperty( EWidgetProperty_ScrollPosition, position );
}

/*-------------------------------------------------------------------------*/

UInt32
CRichTextView::GetLinkCount( void ) const
{GUCEF_TRACE;

    return m_content.GetLinkCount();
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextView::GetLinkTarget( UInt32 index ) const
{GUCEF_TRACE;

    return GetLayout().GetLinkTarget( index );
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetLinkAt( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    const CRect text = GetTextRect();
    if ( !text.Contains( localX, localY ) )
        return -1;
    return GetLayout().GetLinkAt( localX - text.left, localY - text.top + GetScrollPosition() );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::ActivateLink( UInt32 index )
{GUCEF_TRACE;

    const CRichTextLayout& layout = GetLayout();
    if ( index >= layout.GetLinkCount() )
        return false;
    TLinkActivatedEventData data( layout.GetLinkTarget( index ) );
    NotifyObservers( LinkActivatedEvent, &data );
    return true;
}

/*-------------------------------------------------------------------------*/

Int32
CRichTextView::GetFocusedLink( void ) const
{GUCEF_TRACE;

    return GetIntProperty( EWidgetProperty_FocusedLink );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::SetFocusedLink( Int32 index )
{GUCEF_TRACE;

    const CRichTextLayout& layout = GetLayout();
    if ( index >= (Int32) layout.GetLinkCount() )
        return false;
    if ( index < 0 )
        index = -1;
    SetIntProperty( EWidgetProperty_FocusedLink, index );
    if ( index >= 0 )
    {
        GUCEF::vector< CRect > rects;
        layout.GetLinkRects( (UInt32) index, rects );
        if ( !rects.empty() )
            ScrollRectIntoView( rects.front() );
    }
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::FocusNextLink( void )
{GUCEF_TRACE;

    const Int32 next = GetFocusedLink() + 1;
    if ( next >= (Int32) GetLinkCount() )
        return false;
    return SetFocusedLink( next );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::FocusPreviousLink( void )
{GUCEF_TRACE;

    const Int32 focused = GetFocusedLink();
    const Int32 previous = focused < 0 ? (Int32) GetLinkCount() - 1 : focused - 1;
    if ( previous < 0 )
        return false;
    return SetFocusedLink( previous );
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::SelectAll( void )
{GUCEF_TRACE;

    m_selected = !m_content.IsEmpty();
    Touch( EWidgetProperty_Text );
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::ClearSelection( void )
{GUCEF_TRACE;

    m_selected = false;
    Touch( EWidgetProperty_Text );
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::HasSelection( void ) const
{GUCEF_TRACE;

    return m_selected;
}

/*-------------------------------------------------------------------------*/

CString
CRichTextView::GetSelectedText( void ) const
{GUCEF_TRACE;

    return m_selected ? m_content.ToPlainText() : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::CopySelection( void )
{GUCEF_TRACE;

    if ( !m_selected )
        return false;
    return CSecretInput::WriteClipboardText( m_content.ToPlainText() );
}

/*-------------------------------------------------------------------------*/

void
CRichTextView::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    CWidget::OnPropertyChanged( property, oldValue, newValue );
    switch ( property )
    {
        case EWidgetProperty_Markup:
        {
            if ( !m_updatingMarkup )
            {
                m_content.SetMarkup( newValue, GUCEF_NULL );
                ShowContent();
            }
            break;
        }
        case EWidgetProperty_Text:
        {
            if ( !m_updatingText )
            {
                m_content.SetPlainText( newValue );
                m_layoutValid = false;
                m_selected = false;
            }
            break;
        }
        case EWidgetProperty_Font:
        case EWidgetProperty_BoldFont:
        case EWidgetProperty_HeadingFont:
        case EWidgetProperty_Padding:
        case EWidgetProperty_ScrollBarWidth:
        {
            m_layoutValid = false;
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::HandleKey( INPUT::KeyCode keyCode, UInt32 modifiers )
{GUCEF_TRACE;

    const bool control = 0 != ( modifiers & INPUT::KEYMOD_CTRL );
    if ( control && INPUT::KEYCODE_A == keyCode )
    {
        SelectAll();
        return true;
    }
    if ( control && INPUT::KEYCODE_C == keyCode )
        return CopySelection();
    if ( INPUT::KEYCODE_TAB == keyCode )
    {
        // the links, one by one; after the last one the Tab goes on to the next widget
        return 0 != ( modifiers & INPUT::KEYMOD_SHIFT ) ? FocusPreviousLink() : FocusNextLink();
    }
    if ( INPUT::KEYCODE_RETURN == keyCode && GetFocusedLink() >= 0 )
        return ActivateLink( (UInt32) GetFocusedLink() );

    if ( !IsScrollable() )
        return false;
    const Int32 viewport = GetViewportHeight();
    const Int32 page = viewport - viewport / 10 > 1 ? viewport - viewport / 10 : 1;
    Int32 step = GetIntProperty( EWidgetProperty_ScrollStep );
    if ( step <= 0 )
        step = 48;
    const Int32 position = GetScrollPosition();
    switch ( keyCode )
    {
        case INPUT::KEYCODE_PGUP: ScrollByUser( position - page ); return true;
        case INPUT::KEYCODE_PGDOWN: ScrollByUser( position + page ); return true;
        case INPUT::KEYCODE_HOME: ScrollByUser( 0 ); return true;
        case INPUT::KEYCODE_END: ScrollByUser( GetMaxScrollPosition() ); return true;
        case INPUT::KEYCODE_UP: ScrollByUser( position - step ); return true;
        case INPUT::KEYCODE_DOWN: ScrollByUser( position + step ); return true;
        default: return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
CRichTextView::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( MouseWheelEvent == eventId )
    {
        if ( !IsScrollable() )
            return false;
        const CWheelEventData* wheel = static_cast< const CWheelEventData* >( &eventData );
        Int32 step = GetIntProperty( EWidgetProperty_ScrollStep );
        if ( step <= 0 )
            step = 48;
        // at the end of its range it leaves the wheel to a scrolling widget around it
        return ScrollByUser( GetScrollPosition() - wheel->delta * step );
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
        if ( GetTrackRect().Contains( pointer->localX, pointer->localY ) )
        {
            if ( !IsScrollable() )
                return true;
            const CRect thumb = GetThumbRect();
            if ( thumb.Contains( pointer->localX, pointer->localY ) )
            {
                m_thumbDragged = true;
                m_thumbGrabOffset = pointer->localY - thumb.top;
                SetBoolProperty( EWidgetProperty_ThumbHovered, true );
            }
            else
            {
                const Int32 viewport = GetViewportHeight();
                ScrollByUser( GetScrollPosition() + ( pointer->localY < thumb.top ? -1 : 1 ) * ( viewport - viewport / 10 ) );
            }
            return true;
        }
        if ( m_selected )
            ClearSelection();
        return false;
    }
    if ( MouseMoveEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( m_thumbDragged )
        {
            if ( 0 == ( pointer->buttonStates & ( 1u << (UInt32) MOUSEBUTTON_LEFT ) ) )
                m_thumbDragged = false;
            else
                DragThumbTo( pointer->localY );
            return true;
        }
        SetBoolProperty( EWidgetProperty_ThumbHovered, GetThumbRect().Contains( pointer->localX, pointer->localY ) );
        SetIntProperty( EWidgetProperty_HoverIndex, GetLinkAt( pointer->localX, pointer->localY ) );
        return false;
    }
    if ( MouseUpEvent == eventId || MouseCaptureLostEvent == eventId )
    {
        const bool wasDragged = m_thumbDragged;
        m_thumbDragged = false;
        if ( wasDragged )
            SetBoolProperty( EWidgetProperty_ThumbHovered, false );
        return wasDragged;
    }
    if ( MouseClickEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button )
            return false;
        const Int32 link = GetLinkAt( pointer->localX, pointer->localY );
        if ( link < 0 )
            return false;
        SetIntProperty( EWidgetProperty_FocusedLink, link );
        return ActivateLink( (UInt32) link );
    }
    if ( MouseFocusLostEvent == eventId )
    {
        if ( !m_thumbDragged )
            SetBoolProperty( EWidgetProperty_ThumbHovered, false );
        SetIntProperty( EWidgetProperty_HoverIndex, -1 );
        return false;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CString&
CRichTextView::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CRichTextView";
    return classTypeName;
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
