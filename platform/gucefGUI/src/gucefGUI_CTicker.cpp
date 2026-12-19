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

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CTicker.h"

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

const CORE::CEvent CTicker::LinkActivatedEvent = "GUCEF::GUI::CTicker::LinkActivatedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

/** Pixels between the icon of an item and its text */
const Int32 IconGap = 4;

CTickerStrip::EDirection
ToStripDirection( CTicker::EDirection direction )
{
    switch ( direction )
    {
        case CTicker::DIRECTION_RIGHT: return CTickerStrip::DIRECTION_RIGHT;
        case CTicker::DIRECTION_UP: return CTickerStrip::DIRECTION_UP;
        case CTicker::DIRECTION_DOWN: return CTickerStrip::DIRECTION_DOWN;
        case CTicker::DIRECTION_LEFT:
        default: return CTickerStrip::DIRECTION_LEFT;
    }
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

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CTicker::RegisterEvents( void )
{GUCEF_TRACE;

    LinkActivatedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CTicker::CTicker( void )
    : CWidget( "Ticker" )
    , m_model( GUCEF_NULL )
    , m_items()
    , m_tickerStrip()
    , m_placed()
    , m_lineHeight( 0 )
    , m_metricsValid( false )
{GUCEF_TRACE;

    RegisterEvents();
}

/*-------------------------------------------------------------------------*/

CTicker::~CTicker()
{GUCEF_TRACE;

    UnsubscribeAllFromObserver();
    m_model = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWidget*
CTicker::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CTicker();
}

/*-------------------------------------------------------------------------*/

CString
CTicker::DirectionToString( EDirection direction )
{GUCEF_TRACE;

    switch ( direction )
    {
        case DIRECTION_RIGHT: return "Right";
        case DIRECTION_UP: return "Up";
        case DIRECTION_DOWN: return "Down";
        case DIRECTION_LEFT:
        default: return "Left";
    }
}

/*-------------------------------------------------------------------------*/

CTicker::EDirection
CTicker::StringToDirection( const CString& value, EDirection fallback )
{GUCEF_TRACE;

    if ( value.Equals( "Left", false ) )
        return DIRECTION_LEFT;
    if ( value.Equals( "Right", false ) )
        return DIRECTION_RIGHT;
    if ( value.Equals( "Up", false ) )
        return DIRECTION_UP;
    if ( value.Equals( "Down", false ) )
        return DIRECTION_DOWN;
    return fallback;
}

/*-------------------------------------------------------------------------*/

CTicker::EDirection
CTicker::GetDirection( void ) const
{GUCEF_TRACE;

    return StringToDirection( GetPropertyRef( EWidgetProperty_Direction ), DIRECTION_LEFT );
}

/*-------------------------------------------------------------------------*/

bool
CTicker::IsVertical( void ) const
{GUCEF_TRACE;

    const EDirection direction = GetDirection();
    return DIRECTION_UP == direction || DIRECTION_DOWN == direction;
}

/*-------------------------------------------------------------------------*/

void
CTicker::SetModel( CITickerModel* model )
{GUCEF_TRACE;

    if ( model == m_model )
        return;
    if ( GUCEF_NULL != m_model )
        UnsubscribeFrom( m_model );
    m_model = model;
    if ( GUCEF_NULL != m_model )
    {
        TEventCallback callback( this, &CTicker::OnModelChanged );
        SubscribeTo( m_model, CITickerModel::ItemsChangedEvent, callback );
    }
    m_metricsValid = false;
    m_tickerStrip.SetOffset( 0.0f );
}

/*-------------------------------------------------------------------------*/

CITickerModel*
CTicker::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}

/*-------------------------------------------------------------------------*/

void
CTicker::OnModelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // the strip keeps its place; a strip that got shorter is wrapped or cut to what it can scroll now
    m_metricsValid = false;
    EnsureMetrics();
    NormalizeOffset();
}

/*-------------------------------------------------------------------------*/

UInt32
CTicker::GetItemCount( void ) const
{GUCEF_TRACE;

    EnsureMetrics();
    return (UInt32) m_items.size();
}

/*-------------------------------------------------------------------------*/

bool
CTicker::GetItem( UInt32 index, CTickerItem& item ) const
{GUCEF_TRACE;

    EnsureMetrics();
    if ( index >= (UInt32) m_items.size() )
        return false;
    item = m_items[ index ];
    return true;
}

/*-------------------------------------------------------------------------*/

const CTickerItem*
CTicker::GetItemPtr( UInt32 index ) const
{GUCEF_TRACE;

    EnsureMetrics();
    if ( index >= (UInt32) m_items.size() )
        return GUCEF_NULL;
    return &m_items[ index ];
}

/*-------------------------------------------------------------------------*/

CString
CTicker::GetItemFont( const CTickerItem& item ) const
{GUCEF_TRACE;

    if ( item.IsBold() && !GetPropertyRef( EWidgetProperty_BoldFont ).IsNULLOrEmpty() )
        return GetPropertyRef( EWidgetProperty_BoldFont );
    return GetPropertyRef( EWidgetProperty_Font );
}

/*-------------------------------------------------------------------------*/

Int32
CTicker::GetLineHeight( void ) const
{GUCEF_TRACE;

    EnsureMetrics();
    return m_lineHeight;
}

/*-------------------------------------------------------------------------*/

void
CTicker::EnsureMetrics( void ) const
{GUCEF_TRACE;

    if ( m_metricsValid )
        return;
    m_items.clear();
    m_tickerStrip.ClearItems();
    m_lineHeight = 1;
    m_metricsValid = true;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return;

    m_lineHeight = context->GetLineHeight( GetPropertyRef( EWidgetProperty_Font ) );
    if ( !GetPropertyRef( EWidgetProperty_BoldFont ).IsNULLOrEmpty() && context->GetLineHeight( GetPropertyRef( EWidgetProperty_BoldFont ) ) > m_lineHeight )
        m_lineHeight = context->GetLineHeight( GetPropertyRef( EWidgetProperty_BoldFont ) );
    if ( m_lineHeight < 1 )
        m_lineHeight = 1;
    if ( GUCEF_NULL == m_model )
        return;

    const bool vertical = IsVertical();
    const UInt32 count = m_model->GetItemCount();
    m_tickerStrip.SetSpacing( GetIntProperty( EWidgetProperty_Spacing ) );
    for ( UInt32 i=0; i<count; ++i )
    {
        CTickerItem item;
        if ( !m_model->GetItem( i, item ) )
            continue;
        Int32 length = m_lineHeight;
        if ( !vertical )
        {
            const bool faux = item.IsBold() && GetPropertyRef( EWidgetProperty_BoldFont ).IsNULLOrEmpty();
            length = MeasureWidth( *context, GetItemFont( item ), item.GetText() ) + ( faux ? 1 : 0 );
            if ( !item.GetIcon().IsNULLOrEmpty() )
                length += m_lineHeight + IconGap;
        }
        m_items.push_back( item );
        m_tickerStrip.AddItem( length );
    }
}

/*-------------------------------------------------------------------------*/

const CTickerStrip&
CTicker::SyncStrip( void ) const
{GUCEF_TRACE;

    EnsureMetrics();
    m_tickerStrip.SetDirection( ToStripDirection( GetDirection() ) );
    m_tickerStrip.SetSpacing( GetIntProperty( EWidgetProperty_Spacing ) );
    m_tickerStrip.SetLoop( GetBoolProperty( EWidgetProperty_Loop ) );
    m_tickerStrip.SetViewport( GetViewportRect() );
    m_tickerStrip.SetLineHeight( m_lineHeight );
    m_tickerStrip.SetScrollStep( GetIntProperty( EWidgetProperty_ScrollStep ) );
    return m_tickerStrip;
}

/*-------------------------------------------------------------------------*/

Int32
CTicker::GetStripLength( void ) const
{GUCEF_TRACE;

    return SyncStrip().GetStripLength();
}

/*-------------------------------------------------------------------------*/

Int32
CTicker::GetCycleLength( void ) const
{GUCEF_TRACE;

    return SyncStrip().GetCycleLength();
}

/*-------------------------------------------------------------------------*/

CRect
CTicker::GetViewportRect( void ) const
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    Int32 padding = GetIntProperty( EWidgetProperty_Padding );
    if ( padding < 0 )
        padding = 0;
    const Int32 width = rect.width - 2 * padding;
    const Int32 height = rect.height - 2 * padding;
    return CRect( padding, padding, width > 0 ? width : 0, height > 0 ? height : 0 );
}

/*-------------------------------------------------------------------------*/

Int32
CTicker::GetViewportLength( void ) const
{GUCEF_TRACE;

    const CRect viewport = GetViewportRect();
    return IsVertical() ? viewport.height : viewport.width;
}

/*-------------------------------------------------------------------------*/

Float32
CTicker::GetOffset( void ) const
{GUCEF_TRACE;

    return m_tickerStrip.GetOffset();
}

/*-------------------------------------------------------------------------*/

void
CTicker::SetOffset( Float32 offset )
{GUCEF_TRACE;

    SyncStrip();
    m_tickerStrip.SetOffset( offset );
}

/*-------------------------------------------------------------------------*/

void
CTicker::NormalizeOffset( void )
{GUCEF_TRACE;

    SyncStrip();
    m_tickerStrip.NormalizeOffset();
}

/*-------------------------------------------------------------------------*/

bool
CTicker::IsMotionReduced( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_ReducedMotion );
}

/*-------------------------------------------------------------------------*/

bool
CTicker::IsFinished( void ) const
{GUCEF_TRACE;

    return SyncStrip().IsFinished();
}

/*-------------------------------------------------------------------------*/

bool
CTicker::IsPaused( void ) const
{GUCEF_TRACE;

    if ( GetBoolProperty( EWidgetProperty_Paused ) || IsMotionReduced() || !IsEffectivelyVisible() || IsFinished() )
        return true;
    if ( GetBoolProperty( EWidgetProperty_PauseOnHover ) )
    {
        CGUIContext* context = GetContext();
        if ( GUCEF_NULL != context && context->GetHovered() == this )
            return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

void
CTicker::FitIcons( TPlacedItemVector& items ) const
{GUCEF_TRACE;

    const bool vertical = IsVertical();
    for ( UInt32 i=0; i<(UInt32) items.size(); ++i )
    {
        CPlacedItem& placed = items[ i ];
        if ( placed.GetIndex() >= (UInt32) m_items.size() || m_items[ placed.GetIndex() ].GetIcon().IsNULLOrEmpty() )
            continue;
        const CRect& rect = placed.GetRect();
        placed.SetIconRect( CRect( rect.left, rect.top, m_lineHeight, m_lineHeight ) );
        const Int32 textLeft = rect.left + m_lineHeight + IconGap;
        const Int32 textWidth = rect.Right() - textLeft;
        if ( vertical )
            placed.SetTextRect( CRect( textLeft, rect.top, textWidth > 0 ? textWidth : 0, rect.height ) );
        else
            placed.SetTextRect( CRect( textLeft, rect.top, textWidth, m_lineHeight ) );
    }
}

/*-------------------------------------------------------------------------*/

void
CTicker::GetPlacedItems( TPlacedItemVector& items ) const
{GUCEF_TRACE;

    SyncStrip().GetPlacedItems( items );
    FitIcons( items );
}

/*-------------------------------------------------------------------------*/

const CTicker::TPlacedItemVector&
CTicker::PlaceItems( void ) const
{GUCEF_TRACE;

    GetPlacedItems( m_placed );
    return m_placed;
}

/*-------------------------------------------------------------------------*/

Int32
CTicker::GetItemAt( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    return SyncStrip().GetItemAt( localX, localY );
}

/*-------------------------------------------------------------------------*/

void
CTicker::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    CWidget::OnPropertyChanged( property, oldValue, newValue );
    switch ( property )
    {
        case EWidgetProperty_Direction:
        case EWidgetProperty_Spacing:
        case EWidgetProperty_Font:
        case EWidgetProperty_BoldFont:
        case EWidgetProperty_Padding:
        case EWidgetProperty_Loop:
        {
            m_metricsValid = false;
            NormalizeOffset();
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CTicker::NeedsUpdate( void ) const
{GUCEF_TRACE;

    return GetFloatProperty( EWidgetProperty_Speed ) > 0.0f && !IsMotionReduced() && GUCEF_NULL != m_model;
}

/*-------------------------------------------------------------------------*/

void
CTicker::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    // a frame this long was not drawn: the time of it is not the time of the strip
    if ( deltaInMs >= (UInt32) MAX_UPDATE_STEP_MS || IsPaused() )
        return;
    const Float32 speed = GetFloatProperty( EWidgetProperty_Speed );
    if ( speed <= 0.0f )
        return;
    SyncStrip();
    m_tickerStrip.SetSpeed( speed );
    m_tickerStrip.Update( deltaInMs );
}

/*-------------------------------------------------------------------------*/

bool
CTicker::OnDefaultAction( const CORE::CEvent& eventId, CRoutedEventData& eventData )
{GUCEF_TRACE;

    if ( MouseWheelEvent == eventId )
    {
        if ( 0 == GetItemCount() )
            return false;
        const CWheelEventData* wheel = static_cast< const CWheelEventData* >( &eventData );
        // a notch up moves the items back the way they came from
        SyncStrip();
        m_tickerStrip.ScrollByWheel( wheel->delta );
        return true;
    }
    if ( MouseMoveEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        SetIntProperty( EWidgetProperty_HoverIndex, GetItemAt( pointer->localX, pointer->localY ) );
        return false;
    }
    if ( MouseFocusLostEvent == eventId )
    {
        SetIntProperty( EWidgetProperty_HoverIndex, -1 );
        return false;
    }
    if ( MouseClickEvent == eventId )
    {
        const CPointerEventData* pointer = static_cast< const CPointerEventData* >( &eventData );
        if ( MOUSEBUTTON_LEFT != pointer->button )
            return false;
        const Int32 index = GetItemAt( pointer->localX, pointer->localY );
        if ( index < 0 )
            return false;
        CTickerItem item;
        if ( !GetItem( (UInt32) index, item ) )
            return false;
        ActivateItem( index, item.GetText() );
        if ( item.HasLink() )
        {
            TLinkActivatedEventData data( item.GetLink() );
            NotifyObservers( LinkActivatedEvent, &data );
        }
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

const CString&
CTicker::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CTicker";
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
