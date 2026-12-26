/*
 *  gucefGUI: GUCEF module providing a uniform interface towards GUI backends
 *  Copyright (C) 2002 - 2007.  Dinand Vanvelzen
 *
 *  This library is free software; you can redistribute it and/or
 *  modify it under the terms of the GNU Lesser General Public
 *  License as published by the Free Software Foundation; either
 *  version 2.1 of the License, or (at your option) any later version.
 *
 *  This library is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU
 *  Lesser General Public License for more details.
 *
 *  You should have received a copy of the GNU Lesser General Public
 *  License along with this library; if not, write to the Free Software
 *  Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA 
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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#ifndef GUCEF_GUI_UTILS_H
#include "gucefGUI_Utils.h"
#define GUCEF_GUI_UTILS_H
#endif /* GUCEF_GUI_UTILS_H ? */

#include "gucefGUI_CTextbox.h"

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

const CORE::CEvent CTextbox::SelectionChangedEvent = "GUCEF::GUI::CTextbox::SelectionChangedEvent";
const CORE::CEvent CTextbox::TextChangedEvent = "GUCEF::GUI::CTextbox::TextChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/


namespace {

/** The height of one row: the RowHeight property, else the line height of the font */
Int32
RowHeightOf( const CWidget& widget )
{
    Int32 rowHeight = widget.GetIntProperty( EWidgetProperty_RowHeight );
    if ( rowHeight > 0 )
        return rowHeight;
    if ( GUCEF_NULL != widget.GetContext() )
        return widget.GetContext()->GetLineHeight( widget.GetProperty( EWidgetProperty_Font ) );
    return 16;
}

}

void
CTextbox::RegisterEvents( void )
{GUCEF_TRACE;

    SelectionChangedEvent.Initialize();
    TextChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTextbox::CTextbox( void )
    : CWidget( "Textbox" )
    , m_thumbDragged( false )
    , m_thumbGrabOffset( 0 )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CTextbox::~CTextbox()
{GUCEF_TRACE;


}

/*-------------------------------------------------------------------------*/

CWidget*
CTextbox::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CTextbox();
}

/*-------------------------------------------------------------------------*/

UInt32
CTextbox::GetLineCount( void )
{GUCEF_TRACE;

    return (UInt32) GetText().size();
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::Clear( void )
{GUCEF_TRACE;

    SetIntProperty( EWidgetProperty_ScrollPosition, 0 );
    return SetProperty( EWidgetProperty_Text, CString::Empty );
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::GetLineAtIndex( const UInt32 lineIndex ,
                          CString& lineText      ) const
{GUCEF_TRACE;

    TStringVector lines = GetText();
    if ( lineIndex >= (UInt32) lines.size() )
        return false;
    lineText = lines[ lineIndex ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::InsertLineAtIndex( const UInt32 lineIndex ,
                             const CString& text    )
{GUCEF_TRACE;

    TStringVector lines = GetText();
    if ( lineIndex > (UInt32) lines.size() )
        return false;
    lines.insert( lines.begin() + lineIndex, text );
    return SetProperty( EWidgetProperty_Text, JoinStringList( lines ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::AppendLine( const CString& text )
{GUCEF_TRACE;

    CString current = GetProperty( EWidgetProperty_Text );
    return SetProperty( EWidgetProperty_Text, current.IsNULLOrEmpty() ? text : current + '\n' + text );
}

/*-------------------------------------------------------------------------*/

CString
CTextbox::GetTextAsString( void ) const
{GUCEF_TRACE;

    return GetProperty( EWidgetProperty_Text );
}

/*-------------------------------------------------------------------------*/

CTextbox::TStringVector
CTextbox::GetText( void ) const
{GUCEF_TRACE;

    return SplitStringList( GetProperty( EWidgetProperty_Text ) );
}

/*-------------------------------------------------------------------------*/

CString
CTextbox::GetSelectedText( void ) const
{GUCEF_TRACE;

    return CString::Empty;
}

/*-------------------------------------------------------------------------*/

CTextbox::TStringVector
CTextbox::GetDisplayLines( void ) const
{GUCEF_TRACE;

    CString text = GetProperty( EWidgetProperty_Text );
    CGUIContext* context = GetContext();
    if ( GUCEF_NULL != context )
    {
        TBitmapFontPtr font = context->GetBitmapFont( GetProperty( EWidgetProperty_Font ) );
        if ( !font.IsNULL() )
        {
            CBitmapFont::TStringVector broken = font->BreakLines( text, GetBoolProperty( EWidgetProperty_WordWrap ) ? GetRect().width : 0 );
            return TStringVector( broken.begin(), broken.end() );
        }
    }
    return SplitStringList( text );
}

/*-------------------------------------------------------------------------*/

Int32
CTextbox::GetVisibleLineCount( void ) const
{GUCEF_TRACE;

    Int32 rowHeight = RowHeightOf( *this );
    return rowHeight > 0 ? GetRect().height / rowHeight : 0;
}

/*-------------------------------------------------------------------------*/

void
CTextbox::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    if ( property == EWidgetProperty_Text )
        NotifyObservers( TextChangedEvent );
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::IsScrollable( void ) const
{GUCEF_TRACE;

    const Int32 visible = GetVisibleLineCount();
    return visible > 0 && (Int32) GetDisplayLines().size() > visible;
}

/*-------------------------------------------------------------------------*/

Int32
CTextbox::GetMaxScrollPosition( void ) const
{GUCEF_TRACE;

    const Int32 maxScroll = (Int32) GetDisplayLines().size() - GetVisibleLineCount();
    return maxScroll > 0 ? maxScroll : 0;
}

/*-------------------------------------------------------------------------*/

CRect
CTextbox::GetTrackRect( void ) const
{GUCEF_TRACE;

    if ( !IsScrollable() )
        return CRect();
    const CRect& rect = GetRect();
    Int32 bar = GetIntProperty( EWidgetProperty_ScrollBarWidth );
    if ( bar <= 0 )
        bar = DefaultScrollBarWidth;
    if ( bar > rect.width )
        bar = rect.width;
    return CRect( rect.width - bar, 0, bar, rect.height );
}

/*-------------------------------------------------------------------------*/

CRect
CTextbox::GetThumbRect( void ) const
{GUCEF_TRACE;

    const CRect track = GetTrackRect();
    if ( track.IsEmpty() )
        return CRect();
    const Int32 total = (Int32) GetDisplayLines().size();
    const Int32 visible = GetVisibleLineCount();
    if ( total <= 0 || visible <= 0 || total <= visible )
        return CRect();
    Int32 height = (Int32) ( (Int64) track.height * visible / total );
    if ( height < MinThumbHeight )
        height = MinThumbHeight;
    if ( height > track.height )
        height = track.height;
    const Int32 maxScroll = total - visible;
    Int32 scroll = GetIntProperty( EWidgetProperty_ScrollPosition );
    if ( scroll < 0 ) scroll = 0;
    if ( scroll > maxScroll ) scroll = maxScroll;
    const Int32 top = maxScroll > 0 ? (Int32) ( (Int64) ( track.height - height ) * scroll / maxScroll ) : 0;
    return CRect( track.left, track.top + top, track.width, height );
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::IsThumbDragged( void ) const
{GUCEF_TRACE;

    return m_thumbDragged;
}

/*-------------------------------------------------------------------------*/

void
CTextbox::DragThumbTo( Int32 localY )
{GUCEF_TRACE;

    const CRect track = GetTrackRect();
    const CRect thumb = GetThumbRect();
    const Int32 travel = track.height - thumb.height;
    const Int32 maxScroll = GetMaxScrollPosition();
    if ( travel <= 0 || maxScroll <= 0 )
        return;
    Int32 top = localY - m_thumbGrabOffset - track.top;
    if ( top < 0 ) top = 0;
    if ( top > travel ) top = travel;
    const Int32 target = (Int32) ( (Int64) top * maxScroll / travel );
    if ( target != GetIntProperty( EWidgetProperty_ScrollPosition ) )
        ChangeValueByUser( EWidgetProperty_ScrollPosition, CORE::Int32ToString( target ) );
}

/*-------------------------------------------------------------------------*/

bool
CTextbox::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( MouseWheelEvent == eventId )
    {
        CWheelEventData* wheel = static_cast< CWheelEventData* >( &eventData );
        Int32 maxScroll = GetMaxScrollPosition();
        Int32 scroll = GetIntProperty( EWidgetProperty_ScrollPosition ) - wheel->delta;
        if ( scroll < 0 ) scroll = 0;
        if ( scroll > maxScroll ) scroll = maxScroll;

        // with nothing left to scroll the wheel is for what the text box is in
        if ( scroll == GetIntProperty( EWidgetProperty_ScrollPosition ) )
            return false;
        return ChangeValueByUser( EWidgetProperty_ScrollPosition, CORE::Int32ToString( scroll ) );
    }
    if ( MouseDownEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        const CRect track = GetTrackRect();
        if ( MOUSEBUTTON_LEFT != pointer->button || track.IsEmpty() || !track.Contains( pointer->localX, pointer->localY ) )
            return false;
        const CRect thumb = GetThumbRect();
        if ( thumb.Contains( pointer->localX, pointer->localY ) )
        {
            m_thumbDragged = true;
            m_thumbGrabOffset = pointer->localY - thumb.top;
            SetBoolProperty( EWidgetProperty_ThumbHovered, true );
        }
        else
        {
            const Int32 page = GetVisibleLineCount() > 1 ? GetVisibleLineCount() : 1;
            const Int32 maxScroll = GetMaxScrollPosition();
            Int32 scroll = GetIntProperty( EWidgetProperty_ScrollPosition ) + ( pointer->localY < thumb.top ? -page : page );
            if ( scroll < 0 ) scroll = 0;
            if ( scroll > maxScroll ) scroll = maxScroll;
            if ( scroll != GetIntProperty( EWidgetProperty_ScrollPosition ) )
                ChangeValueByUser( EWidgetProperty_ScrollPosition, CORE::Int32ToString( scroll ) );
        }
        return true;
    }
    if ( MouseMoveEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( m_thumbDragged )
        {
            if ( 0 == ( pointer->buttonStates & ( 1u << (UInt32) MOUSEBUTTON_LEFT ) ) )
            {
                m_thumbDragged = false;
                return true;
            }
            DragThumbTo( pointer->localY );
            return true;
        }
        SetBoolProperty( EWidgetProperty_ThumbHovered, GetThumbRect().Contains( pointer->localX, pointer->localY ) );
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
    if ( MouseFocusLostEvent == eventId )
    {
        if ( !m_thumbDragged )
            SetBoolProperty( EWidgetProperty_ThumbHovered, false );
        return false;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CString&
CTextbox::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CTextbox";
    return classTypeName;
}

/*-------------------------------------------------------------------------*/


/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
