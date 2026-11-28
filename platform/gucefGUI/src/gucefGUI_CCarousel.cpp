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

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_INPUT_KEYBOARD_H
#include "gucefINPUT_keyboard.h"
#define GUCEF_INPUT_KEYBOARD_H
#endif /* GUCEF_INPUT_KEYBOARD_H ? */

#ifndef GUCEF_GUI_CGUICONTEXT_H
#include "gucefGUI_CGUIContext.h"
#define GUCEF_GUI_CGUICONTEXT_H
#endif /* GUCEF_GUI_CGUICONTEXT_H ? */

#include "gucefGUI_CCarousel.h"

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

const CORE::CEvent CCarousel::SlideChangedEvent = "GUCEF::GUI::CCarousel::SlideChangedEvent";

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

Float32
FloorF( Float32 value )
{
    Float32 truncated = (Float32)(Int32) value;
    return truncated > value ? truncated - 1.0f : truncated;
}

Int32
RoundF( Float32 value )
{
    return (Int32) FloorF( value + 0.5f );
}

Int32
ClampI( Int32 value, Int32 low, Int32 high )
{
    if ( value > high )
        value = high;
    if ( value < low )
        value = low;
    return value;
}

Float32
Absolute( Float32 value )
{
    return value < 0.0f ? -value : value;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
CCarousel::RegisterEvents( void )
{GUCEF_TRACE;

    SlideChangedEvent.Initialize();
}

/*-------------------------------------------------------------------------*/

CCarousel::CCarousel( void )
    : CWidget( "Carousel" )
    , m_model( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_made()
    , m_activeIndex( -1 )
    , m_position( 0.0f )
    , m_transitioning( false )
    , m_animationFrom( 0.0f )
    , m_animationTo( 0.0f )
    , m_animationElapsedMs( 0 )
    , m_fadeFrom( -1 )
    , m_fadeProgress( 0.0f )
    , m_autoElapsedMs( 0 )
    , m_settingActiveSlide( false )
    , m_refreshing( false )
    , m_laidOutWidth( -1 )
    , m_laidOutHeight( -1 )
    , m_pressed( false )
    , m_dragging( false )
    , m_pressX( 0 )
    , m_pressPosition( 0.0f )
    , m_dragDeltaX( 0 )
    , m_swallowClick( false )
{GUCEF_TRACE;

    RegisterEvents();

    // the pointer and the keys of the carousel and of what is below it come through the routed events of the carousel itself
    TEventCallback callback( this, &CCarousel::OnRoutedEvent );
    SubscribeTo( this, CWidget::MouseDownEvent, callback );
    SubscribeTo( this, CWidget::MouseMoveEvent, callback );
    SubscribeTo( this, CWidget::MouseUpEvent, callback );
    SubscribeTo( this, CWidget::MouseClickEvent, callback );
    SubscribeTo( this, CWidget::MouseDoubleClickEvent, callback );
    SubscribeTo( this, CWidget::MouseTripleClickEvent, callback );
    SubscribeTo( this, CWidget::MouseCaptureLostEvent, callback );
    SubscribeTo( this, CWidget::ActivatedEvent, callback );
    SubscribeTo( this, CWidget::KeyDownEvent, callback );
    SubscribeTo( this, CWidget::NavigationEvent, callback );
}

/*-------------------------------------------------------------------------*/

CCarousel::~CCarousel()
{GUCEF_TRACE;

    // the slide widgets go with the carousel: the model is not asked to release what is being destroyed
    UnsubscribeAllFromObserver();
    m_made.clear();
    m_model = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWidget*
CCarousel::Create( void )
{GUCEF_TRACE;

    return GUCEF_NEW CCarousel();
}

/*-------------------------------------------------------------------------*/

CString
CCarousel::TransitionToString( ETransition transition )
{GUCEF_TRACE;

    switch ( transition )
    {
        case TRANSITION_FADE: return "Fade";
        case TRANSITION_NONE: return "None";
        case TRANSITION_SLIDE:
        default: return "Slide";
    }
}

/*-------------------------------------------------------------------------*/

CCarousel::ETransition
CCarousel::StringToTransition( const CString& value, ETransition fallback )
{GUCEF_TRACE;

    if ( value.Equals( "Slide", false ) )
        return TRANSITION_SLIDE;
    if ( value.Equals( "Fade", false ) )
        return TRANSITION_FADE;
    if ( value.Equals( "None", false ) )
        return TRANSITION_NONE;
    return fallback;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::SetModel( CICarouselModel* model )
{GUCEF_TRACE;

    if ( model == m_model )
        return;

    ReleaseAllSlides();
    if ( GUCEF_NULL != m_model )
        UnsubscribeFrom( m_model );
    m_model = model;
    if ( GUCEF_NULL != m_model )
    {
        TEventCallback callback( this, &CCarousel::OnModelChanged );
        SubscribeTo( m_model, CICarouselModel::SlidesChangedEvent, callback );
    }

    m_transitioning = false;
    m_fadeFrom = -1;
    m_autoElapsedMs = 0;
    const Int32 count = (Int32) GetSlideCount();
    m_activeIndex = count > 0 ? ClampI( GetIntProperty( EWidgetProperty_ActiveSlide ), 0, count - 1 ) : -1;
    m_position = m_activeIndex >= 0 ? (Float32) m_activeIndex : 0.0f;
    RefreshSlides();
    InvalidateLayout();
}

/*-------------------------------------------------------------------------*/

CICarouselModel*
CCarousel::GetModel( void ) const
{GUCEF_TRACE;

    return m_model;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::OnModelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    // what the slides show may be different now: they are made again as they are needed
    ReleaseAllSlides();
    const Int32 previous = m_activeIndex;
    const Int32 count = (Int32) GetSlideCount();
    m_activeIndex = count > 0 ? ClampI( m_activeIndex < 0 ? 0 : m_activeIndex, 0, count - 1 ) : -1;
    m_transitioning = false;
    m_fadeFrom = -1;
    m_pressed = false;
    m_dragging = false;
    m_position = m_activeIndex >= 0 ? (Float32) m_activeIndex : 0.0f;
    if ( m_activeIndex >= 0 && GetIntProperty( EWidgetProperty_ActiveSlide ) != m_activeIndex )
    {
        m_settingActiveSlide = true;
        SetIntProperty( EWidgetProperty_ActiveSlide, m_activeIndex );
        m_settingActiveSlide = false;
    }
    RefreshSlides();
    InvalidateLayout();
    if ( m_activeIndex >= 0 && m_activeIndex != previous )
    {
        TSlideChangedEventData data( (UInt32) m_activeIndex );
        NotifyObservers( SlideChangedEvent, &data );
    }
}

/*-------------------------------------------------------------------------*/

UInt32
CCarousel::GetSlideCount( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_model ? m_model->GetSlideCount() : 0;
}

/*-------------------------------------------------------------------------*/

Int32
CCarousel::GetActiveSlide( void ) const
{GUCEF_TRACE;

    return m_activeIndex;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::SetActiveSlide( UInt32 index )
{GUCEF_TRACE;

    return GoToSlide( index, true, false );
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::JumpToSlide( UInt32 index )
{GUCEF_TRACE;

    return GoToSlide( index, false, false );
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::CanGoNext( void ) const
{GUCEF_TRACE;

    const Int32 count = (Int32) GetSlideCount();
    if ( count < 2 || m_activeIndex < 0 )
        return false;
    return GetBoolProperty( EWidgetProperty_Loop ) || m_activeIndex + 1 < count;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::CanGoPrevious( void ) const
{GUCEF_TRACE;

    const Int32 count = (Int32) GetSlideCount();
    if ( count < 2 || m_activeIndex < 0 )
        return false;
    return GetBoolProperty( EWidgetProperty_Loop ) || m_activeIndex > 0;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::Next( void )
{GUCEF_TRACE;

    if ( !CanGoNext() )
        return false;
    const Int32 count = (Int32) GetSlideCount();
    return GoToSlide( (UInt32)( ( m_activeIndex + 1 ) % count ), true, true );
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::Previous( void )
{GUCEF_TRACE;

    if ( !CanGoPrevious() )
        return false;
    const Int32 count = (Int32) GetSlideCount();
    return GoToSlide( (UInt32)( ( m_activeIndex - 1 + count ) % count ), true, true );
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsTransitioning( void ) const
{GUCEF_TRACE;

    return m_transitioning;
}

/*-------------------------------------------------------------------------*/

Float32
CCarousel::GetPosition( void ) const
{GUCEF_TRACE;

    return m_position;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsDragging( void ) const
{GUCEF_TRACE;

    return m_dragging;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsMotionReduced( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_ReducedMotion );
}

/*-------------------------------------------------------------------------*/

CCarousel::ETransition
CCarousel::GetEffectiveTransition( void ) const
{GUCEF_TRACE;

    if ( IsMotionReduced() )
        return TRANSITION_NONE;
    return StringToTransition( GetPropertyRef( EWidgetProperty_Transition ), TRANSITION_SLIDE );
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsPointerOrFocusInside( void ) const
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL == context )
        return false;
    const CWidget* hovered = context->GetHovered();
    for ( const CWidget* w=hovered; GUCEF_NULL != w; w=w->GetParentWidget() )
        if ( w == this )
            return true;
    const CWidget* focus = context->GetFocus();
    for ( const CWidget* w=focus; GUCEF_NULL != w; w=w->GetParentWidget() )
        if ( w == this )
            return true;
    return false;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::CanAdvanceAutomatically( void ) const
{GUCEF_TRACE;

    return GetIntProperty( EWidgetProperty_AdvanceInterval ) > 0 && !IsMotionReduced() && CanGoNext();
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsAutoAdvancePaused( void ) const
{GUCEF_TRACE;

    if ( GetIntProperty( EWidgetProperty_AdvanceInterval ) <= 0 )
        return false;
    return GetBoolProperty( EWidgetProperty_Paused ) || m_transitioning || m_pressed || m_dragging || !IsEffectivelyVisible() || IsPointerOrFocusInside();
}

/*-------------------------------------------------------------------------*/

UInt32
CCarousel::GetAutoAdvanceElapsedMs( void ) const
{GUCEF_TRACE;

    return m_autoElapsedMs;
}

/*-------------------------------------------------------------------------*/

CWidget*
CCarousel::FindMade( UInt32 index ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_made.size(); ++i )
        if ( m_made[ i ].index == index )
            return m_made[ i ].widget;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

CWidget*
CCarousel::GetSlideWidget( UInt32 index ) const
{GUCEF_TRACE;

    return FindMade( index );
}

/*-------------------------------------------------------------------------*/

UInt32
CCarousel::GetMadeSlideCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_made.size();
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsSlideShown( UInt32 index ) const
{GUCEF_TRACE;

    return index < GetSlideCount() && IsOnScreen( index );
}

/*-------------------------------------------------------------------------*/

CString
CCarousel::GetSlideTitle( UInt32 index ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_model || index >= m_model->GetSlideCount() )
        return CString::Empty;
    return m_model->GetSlideTitle( index );
}

/*-------------------------------------------------------------------------*/

CString
CCarousel::GetActiveSlideTitle( void ) const
{GUCEF_TRACE;

    return m_activeIndex >= 0 ? GetSlideTitle( (UInt32) m_activeIndex ) : CString::Empty;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::AreArrowsShown( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_ShowArrows ) && GetIntProperty( EWidgetProperty_ArrowWidth ) > 0 && GetSlideCount() > 1;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::AreDotsShown( void ) const
{GUCEF_TRACE;

    return GetBoolProperty( EWidgetProperty_ShowDots ) && GetIntProperty( EWidgetProperty_DotsHeight ) > 0 && GetSlideCount() > 1;
}

/*-------------------------------------------------------------------------*/

CRect
CCarousel::GetViewportRect( void ) const
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    const Int32 width = rect.width < 0 ? 0 : rect.width;
    const Int32 height = rect.height < 0 ? 0 : rect.height;
    const Int32 arrow = AreArrowsShown() ? ClampI( GetIntProperty( EWidgetProperty_ArrowWidth ), 0, width / 3 ) : 0;
    const Int32 dots = AreDotsShown() ? ClampI( GetIntProperty( EWidgetProperty_DotsHeight ), 0, height / 2 ) : 0;
    return CRect( arrow, 0, width - 2 * arrow, height - dots );
}

/*-------------------------------------------------------------------------*/

CRect
CCarousel::GetPreviousArrowRect( void ) const
{GUCEF_TRACE;

    if ( !AreArrowsShown() )
        return CRect();
    const CRect viewport = GetViewportRect();
    return CRect( 0, 0, viewport.left, viewport.height );
}

/*-------------------------------------------------------------------------*/

CRect
CCarousel::GetNextArrowRect( void ) const
{GUCEF_TRACE;

    if ( !AreArrowsShown() )
        return CRect();
    const CRect viewport = GetViewportRect();
    return CRect( viewport.Right(), 0, viewport.left, viewport.height );
}

/*-------------------------------------------------------------------------*/

CRect
CCarousel::GetDotsRect( void ) const
{GUCEF_TRACE;

    if ( !AreDotsShown() )
        return CRect();
    const CRect viewport = GetViewportRect();
    return CRect( viewport.left, viewport.height, viewport.width, GetRect().height - viewport.height );
}

/*-------------------------------------------------------------------------*/

CRect
CCarousel::GetDotRect( UInt32 index ) const
{GUCEF_TRACE;

    const UInt32 count = GetSlideCount();
    const CRect strip = GetDotsRect();
    if ( strip.IsEmpty() || index >= count )
        return CRect();
    Int32 pitch = DOT_SIZE + DOT_GAP;
    if ( (Int32) count * pitch > strip.width )
        pitch = strip.width / (Int32) count;
    if ( pitch < 1 )
        pitch = 1;
    const Int32 size = pitch < (Int32) DOT_SIZE ? pitch : (Int32) DOT_SIZE;
    const Int32 total = ( (Int32) count - 1 ) * pitch + size;
    const Int32 left = strip.left + ( strip.width - total ) / 2;
    return CRect( left + (Int32) index * pitch, strip.top + ( strip.height - size ) / 2, size, size );
}

/*-------------------------------------------------------------------------*/

Int32
CCarousel::GetDotAt( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    const UInt32 count = GetSlideCount();
    const CRect strip = GetDotsRect();
    if ( strip.IsEmpty() || !strip.Contains( localX, localY ) )
        return -1;
    for ( UInt32 i=0; i<count; ++i )
    {
        // the room to hit is the cell of the dot, the whole height of the strip
        const CRect dot = GetDotRect( i );
        const Int32 pitch = count > 1 ? GetDotRect( 1 ).left - GetDotRect( 0 ).left : dot.width;
        const Int32 cellLeft = dot.left - ( pitch - dot.width ) / 2;
        if ( localX >= cellLeft && localX < cellLeft + ( pitch > dot.width ? pitch : dot.width ) )
            return (Int32) i;
    }
    return -1;
}

/*-------------------------------------------------------------------------*/

Int32
CCarousel::GetSlideWidth( void ) const
{GUCEF_TRACE;

    const CRect viewport = GetViewportRect();
    const Int32 peek = GetIntProperty( EWidgetProperty_Peek );
    const Int32 width = viewport.width - 2 * ( peek > 0 ? peek : 0 );
    return width > 0 ? width : 0;
}

/*-------------------------------------------------------------------------*/

Float32
CCarousel::OffsetOf( UInt32 index ) const
{GUCEF_TRACE;

    Float32 offset = (Float32) index - m_position;
    const UInt32 count = GetSlideCount();
    if ( count > 1 && GetBoolProperty( EWidgetProperty_Loop ) )
    {
        const Float32 span = (Float32) count;
        offset -= span * FloorF( offset / span + 0.5f );
    }
    return offset;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsOnScreen( UInt32 index ) const
{GUCEF_TRACE;

    if ( TRANSITION_FADE == GetEffectiveTransition() )
        return (Int32) index == m_activeIndex || ( m_transitioning && (Int32) index == m_fadeFrom );

    const Float32 offset = Absolute( OffsetOf( index ) );
    const Int32 slideWidth = GetSlideWidth();
    if ( slideWidth <= 0 )
        return offset < 1.0f;
    const Int32 peek = GetIntProperty( EWidgetProperty_Peek );
    const Int32 gap = GetIntProperty( EWidgetProperty_SlideGap );
    const Float32 pitch = (Float32)( slideWidth + ( gap > 0 ? gap : 0 ) );
    return offset * pitch < (Float32)( slideWidth + ( peek > 0 ? peek : 0 ) );
}

/*-------------------------------------------------------------------------*/

CRect
CCarousel::GetSlideRect( UInt32 index ) const
{GUCEF_TRACE;

    if ( index >= GetSlideCount() )
        return CRect();
    const CRect viewport = GetViewportRect();
    const Int32 peek = GetIntProperty( EWidgetProperty_Peek );
    const Int32 slideWidth = GetSlideWidth();
    Int32 left = viewport.left + ( peek > 0 ? peek : 0 );
    if ( TRANSITION_FADE != GetEffectiveTransition() )
    {
        const Int32 gap = GetIntProperty( EWidgetProperty_SlideGap );
        left += RoundF( OffsetOf( index ) * (Float32)( slideWidth + ( gap > 0 ? gap : 0 ) ) );
    }
    return CRect( left, viewport.top, slideWidth, viewport.height );
}

/*-------------------------------------------------------------------------*/

void
CCarousel::OnLaidOut( void )
{GUCEF_TRACE;

    const CRect& rect = GetRect();
    if ( rect.width == m_laidOutWidth && rect.height == m_laidOutHeight )
        return;
    m_laidOutWidth = rect.width;
    m_laidOutHeight = rect.height;
    RefreshSlides();
}

/*-------------------------------------------------------------------------*/

CWidget*
CCarousel::GetViewportWidget( void ) const
{GUCEF_TRACE;

    return m_viewport;
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::GetSlideAreaInContext( const CWidget* child, CRect& area ) const
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_made.size(); ++i )
    {
        if ( m_made[ i ].widget == child )
        {
            const CRect rect = GetSlideRect( m_made[ i ].index );
            const CRect& own = GetRect();
            area = CRect( own.left + rect.left, own.top + rect.top, rect.width, rect.height );
            return true;
        }
    }
    return false;
}

/*-------------------------------------------------------------------------*/

CString
CCarousel::GetTooltipAt( Int32 localX, Int32 localY ) const
{GUCEF_TRACE;

    if ( GetPreviousArrowRect().Contains( localX, localY ) )
        return "Previous slide";
    if ( GetNextArrowRect().Contains( localX, localY ) )
        return "Next slide";
    const Int32 dot = GetDotAt( localX, localY );
    if ( dot >= 0 )
    {
        CString text = "Slide " + CORE::Int32ToString( dot + 1 ) + " of " + CORE::UInt32ToString( GetSlideCount() );
        const CString title = GetSlideTitle( (UInt32) dot );
        if ( !title.IsNULLOrEmpty() )
            text += ": " + title;
        return text;
    }
    return CWidget::GetTooltipAt( localX, localY );
}

/*-------------------------------------------------------------------------*/

void
CCarousel::InvalidateLayout( void )
{GUCEF_TRACE;

    CGUIContext* context = GetContext();
    if ( GUCEF_NULL != context )
        context->InvalidateLayout();
}

/*-------------------------------------------------------------------------*/

void
CCarousel::PruneLostSlides( void )
{GUCEF_TRACE;

    // a viewport or a slide widget that was destroyed by someone else is not in the children any more
    bool viewportFound = false;
    const TWidgetVector& ownChildren = GetChildren();
    for ( UInt32 c=0; c<(UInt32) ownChildren.size() && !viewportFound; ++c )
        viewportFound = ownChildren[ c ] == m_viewport;
    if ( !viewportFound )
    {
        m_viewport = GUCEF_NULL;
        m_made.clear();
        return;
    }
    const TWidgetVector& children = m_viewport->GetChildren();
    for ( Int32 i=(Int32) m_made.size()-1; i>=0; --i )
    {
        bool found = false;
        for ( UInt32 c=0; c<(UInt32) children.size() && !found; ++c )
            found = children[ c ] == m_made[ (UInt32) i ].widget;
        if ( !found )
            m_made.erase( m_made.begin() + i );
    }
}

/*-------------------------------------------------------------------------*/

void
CCarousel::ReleaseAllSlides( void )
{GUCEF_TRACE;

    PruneLostSlides();
    TMadeSlideVector made = m_made;
    m_made.clear();
    for ( UInt32 i=0; i<(UInt32) made.size(); ++i )
    {
        made[ i ].widget->SetVisibility( false );
        if ( GUCEF_NULL != m_model )
            m_model->ReleaseSlideWidget( made[ i ].index, made[ i ].widget );
    }
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::IsNeeded( UInt32 index ) const
{GUCEF_TRACE;

    const Int32 count = (Int32) GetSlideCount();
    const Int32 active = m_activeIndex;

    // what is on screen, what is slid or faded to (made just before it shows) and what a fade leaves
    if ( IsOnScreen( index ) || (Int32) index == active || ( m_transitioning && (Int32) index == m_fadeFrom ) )
        return true;

    // the neighbours of the active slide, made ahead of time unless they are heavy
    if ( active < 0 || count < 2 || m_model->IsSlideHeavy( index ) )
        return false;
    const bool loop = GetBoolProperty( EWidgetProperty_Loop );
    const Int32 next = active + 1 < count ? active + 1 : ( loop ? 0 : -1 );
    const Int32 previous = active > 0 ? active - 1 : ( loop ? count - 1 : -1 );
    return (Int32) index == next || (Int32) index == previous;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::RefreshSlides( void )
{GUCEF_TRACE;

    if ( m_refreshing )
        return;
    m_refreshing = true;

    PruneLostSlides();
    CGUIContext* context = GetContext();
    const Int32 count = (Int32) GetSlideCount();
    if ( 0 == count || GUCEF_NULL == context )
    {
        ReleaseAllSlides();
        m_refreshing = false;
        return;
    }

    // what is not needed any more goes first
    for ( Int32 i=(Int32) m_made.size()-1; i>=0; --i )
    {
        const SMadeSlide made = m_made[ (UInt32) i ];
        if ( made.index >= (UInt32) count || !IsNeeded( made.index ) )
        {
            m_made.erase( m_made.begin() + i );
            made.widget->SetVisibility( false );
            m_model->ReleaseSlideWidget( made.index, made.widget );
        }
    }

    // what is needed and not there yet: the slides around where the carousel is
    typedef GUCEF::vector< Int32 > TIndexVector;
    TIndexVector candidates;
    candidates.push_back( m_activeIndex );
    if ( m_fadeFrom >= 0 )
        candidates.push_back( m_fadeFrom );
    const Int32 nearest = RoundF( m_position );
    const Int32 slideWidth = GetSlideWidth();
    const Int32 peek = GetIntProperty( EWidgetProperty_Peek );
    const Int32 gap = GetIntProperty( EWidgetProperty_SlideGap );
    const Int32 pitch = slideWidth + ( gap > 0 ? gap : 0 );
    Int32 radius = 2;
    if ( pitch > 0 )
        radius += ( slideWidth + ( peek > 0 ? peek : 0 ) ) / pitch;
    if ( radius > count )
        radius = count;
    const bool loop = GetBoolProperty( EWidgetProperty_Loop );
    for ( Int32 k=-radius; k<=radius; ++k )
    {
        Int32 index = nearest + k;
        if ( loop )
            index = ( ( index % count ) + count ) % count;
        if ( index >= 0 && index < count )
            candidates.push_back( index );
    }
    candidates.push_back( m_activeIndex + 1 );
    candidates.push_back( m_activeIndex - 1 );
    if ( loop )
    {
        candidates.push_back( 0 );
        candidates.push_back( count - 1 );
    }

    if ( GUCEF_NULL == m_viewport )
    {
        m_viewport = context->CreateWidget( "Panel", "SlideViewport", this );
        if ( GUCEF_NULL != m_viewport )
            m_viewport->SetBoolProperty( EWidgetProperty_Clip, true );
    }
    for ( UInt32 c=0; c<(UInt32) candidates.size() && GUCEF_NULL != m_viewport; ++c )
    {
        const Int32 index = candidates[ c ];
        if ( index < 0 || index >= count || GUCEF_NULL != FindMade( (UInt32) index ) || !IsNeeded( (UInt32) index ) )
            continue;
        CWidget* widget = m_model->CreateSlideWidget( (UInt32) index, *context );
        if ( GUCEF_NULL == widget )
        {
            GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "Carousel " << GetNamePath() << ": the model made no widget for slide " << index );
            continue;
        }
        widget->SetVisibility( false );
        if ( !widget->SetParentWidget( m_viewport ) )
        {
            m_model->ReleaseSlideWidget( (UInt32) index, widget );
            continue;
        }
        SMadeSlide made;
        made.index = (UInt32) index;
        made.widget = widget;
        m_made.push_back( made );
    }

    // only what is on screen is shown, and so updated
    for ( UInt32 i=0; i<(UInt32) m_made.size(); ++i )
        m_made[ i ].widget->SetVisibility( IsOnScreen( m_made[ i ].index ) );

    m_refreshing = false;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::SetPosition( Float32 position )
{GUCEF_TRACE;

    m_position = position;
    RefreshSlides();
    InvalidateLayout();
}

/*-------------------------------------------------------------------------*/

void
CCarousel::ApplyFade( void )
{GUCEF_TRACE;

    for ( UInt32 i=0; i<(UInt32) m_made.size(); ++i )
    {
        Float32 opacity = 1.0f;
        if ( m_transitioning && m_fadeFrom >= 0 )
        {
            if ( (Int32) m_made[ i ].index == m_activeIndex )
                opacity = m_fadeProgress;
            else
            if ( (Int32) m_made[ i ].index == m_fadeFrom )
                opacity = 1.0f - m_fadeProgress;
        }
        m_made[ i ].widget->SetFloatProperty( EWidgetProperty_Opacity, opacity );
    }
}

/*-------------------------------------------------------------------------*/

void
CCarousel::FinishTransition( void )
{GUCEF_TRACE;

    const bool wasFade = m_fadeFrom >= 0;
    m_transitioning = false;
    m_fadeFrom = -1;
    if ( !wasFade && m_activeIndex >= 0 )
    {
        m_position = m_animationTo;
        const UInt32 count = GetSlideCount();
        if ( count > 1 && GetBoolProperty( EWidgetProperty_Loop ) )
        {
            const Float32 span = (Float32) count;
            m_position -= span * FloorF( m_position / span );
        }
    }
    else
    if ( m_activeIndex >= 0 )
        m_position = (Float32) m_activeIndex;
    ApplyFade();
    RefreshSlides();
    InvalidateLayout();
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::GoToSlide( UInt32 target, bool animate, bool byUser )
{GUCEF_TRACE;

    const UInt32 count = GetSlideCount();
    if ( 0 == count || target >= count )
        return false;
    if ( (Int32) target == m_activeIndex && !m_transitioning )
        return false;
    if ( (Int32) target == m_activeIndex )
    {
        // already on its way there
        if ( !animate )
        {
            FinishTransition();
            return true;
        }
        return false;
    }

    const Int32 previous = m_activeIndex;
    m_activeIndex = (Int32) target;
    m_settingActiveSlide = true;
    if ( byUser )
        ChangeValueByUser( EWidgetProperty_ActiveSlide, CORE::UInt32ToString( target ) );
    else
        SetIntProperty( EWidgetProperty_ActiveSlide, (Int32) target );
    m_settingActiveSlide = false;
    m_autoElapsedMs = 0;

    const ETransition transition = GetEffectiveTransition();
    const Int32 duration = GetIntProperty( EWidgetProperty_TransitionDuration );
    if ( animate && TRANSITION_NONE != transition && duration > 0 && previous >= 0 && GUCEF_NULL != GetContext() )
    {
        if ( TRANSITION_FADE == transition )
        {
            m_fadeFrom = previous;
            m_fadeProgress = 0.0f;
            m_position = (Float32) target;
        }
        else
        {
            // the way there that is the shortest, over the end of the slides with Loop
            Float32 way = (Float32) target - m_position;
            if ( count > 1 && GetBoolProperty( EWidgetProperty_Loop ) )
            {
                const Float32 span = (Float32) count;
                way -= span * FloorF( way / span + 0.5f );
            }
            m_animationFrom = m_position;
            m_animationTo = m_position + way;
            m_fadeFrom = -1;
        }
        m_animationElapsedMs = 0;
        m_transitioning = true;
    }
    else
    {
        m_transitioning = false;
        m_fadeFrom = -1;
        m_position = (Float32) target;
    }
    RefreshSlides();
    ApplyFade();
    InvalidateLayout();

    TSlideChangedEventData data( target );
    NotifyObservers( SlideChangedEvent, &data );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue )
{GUCEF_TRACE;

    CWidget::OnPropertyChanged( property, oldValue, newValue );

    switch ( property )
    {
        case EWidgetProperty_ActiveSlide:
        {
            if ( m_settingActiveSlide || GUCEF_NULL == m_model )
                break;
            const Int32 wanted = GetIntProperty( EWidgetProperty_ActiveSlide );
            if ( wanted < 0 || wanted >= (Int32) GetSlideCount() || !GoToSlide( (UInt32) wanted, true, false ) )
            {
                // not a slide, or the one that is shown: the property says what is shown
                if ( m_activeIndex >= 0 && wanted != m_activeIndex )
                {
                    m_settingActiveSlide = true;
                    SetIntProperty( EWidgetProperty_ActiveSlide, m_activeIndex );
                    m_settingActiveSlide = false;
                }
            }
            break;
        }
        case EWidgetProperty_ReducedMotion:
        case EWidgetProperty_Transition:
        {
            if ( m_transitioning && GetEffectiveTransition() == TRANSITION_NONE )
                FinishTransition();
            break;
        }
        case EWidgetProperty_Peek:
        case EWidgetProperty_SlideGap:
        case EWidgetProperty_Loop:
        case EWidgetProperty_ShowArrows:
        case EWidgetProperty_ShowDots:
        case EWidgetProperty_ArrowWidth:
        case EWidgetProperty_DotsHeight:
        {
            RefreshSlides();
            InvalidateLayout();
            break;
        }
        default:
            break;
    }
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::NeedsUpdate( void ) const
{GUCEF_TRACE;

    return m_transitioning || ( GetIntProperty( EWidgetProperty_AdvanceInterval ) > 0 && !IsMotionReduced() && GetSlideCount() > 1 );
}

/*-------------------------------------------------------------------------*/

void
CCarousel::OnUpdate( UInt32 deltaInMs )
{GUCEF_TRACE;

    // a frame this long was not drawn: the time of it is not the time of the slides
    if ( deltaInMs >= (UInt32) MAX_UPDATE_STEP_MS )
        deltaInMs = 0;

    if ( m_transitioning )
    {
        m_animationElapsedMs += deltaInMs;
        const Int32 duration = GetIntProperty( EWidgetProperty_TransitionDuration );
        if ( duration <= 0 || m_animationElapsedMs >= (UInt32) duration )
        {
            FinishTransition();
        }
        else
        {
            const Float32 t = (Float32) m_animationElapsedMs / (Float32) duration;
            const Float32 eased = t * t * ( 3.0f - 2.0f * t );
            if ( m_fadeFrom >= 0 )
            {
                m_fadeProgress = eased;
                ApplyFade();
                RefreshSlides();
                InvalidateLayout();
            }
            else
            {
                SetPosition( m_animationFrom + ( m_animationTo - m_animationFrom ) * eased );
            }
        }
        return;
    }

    if ( !CanAdvanceAutomatically() || IsAutoAdvancePaused() )
        return;
    m_autoElapsedMs += deltaInMs;
    if ( m_autoElapsedMs >= (UInt32) GetIntProperty( EWidgetProperty_AdvanceInterval ) )
    {
        m_autoElapsedMs = 0;
        const Int32 count = (Int32) GetSlideCount();
        GoToSlide( (UInt32)( ( m_activeIndex + 1 ) % count ), true, false );
    }
}

/*-------------------------------------------------------------------------*/

bool
CCarousel::AllowsUpdateOf( const CWidget& widget ) const
{GUCEF_TRACE;

    // a widget in a slide is updated while the slide is on screen
    for ( const CWidget* w=&widget; GUCEF_NULL != w && w != this; w=w->GetParentWidget() )
        for ( UInt32 i=0; i<(UInt32) m_made.size(); ++i )
            if ( m_made[ i ].widget == w )
                return IsOnScreen( m_made[ i ].index );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::ApplyDragPosition( Int32 dx )
{GUCEF_TRACE;

    const Int32 gap = GetIntProperty( EWidgetProperty_SlideGap );
    const Int32 pitch = GetSlideWidth() + ( gap > 0 ? gap : 0 );
    if ( pitch <= 0 )
        return;
    Float32 position = m_pressPosition - (Float32) dx / (Float32) pitch;
    if ( !GetBoolProperty( EWidgetProperty_Loop ) )
    {
        // the ends give a little: the carousel follows a third of the way
        const Float32 last = (Float32)( GetSlideCount() > 0 ? GetSlideCount() - 1 : 0 );
        if ( position < 0.0f )
            position *= 0.33f;
        else
        if ( position > last )
            position = last + ( position - last ) * 0.33f;
    }
    SetPosition( position );
}

/*-------------------------------------------------------------------------*/

void
CCarousel::HandlePointerDown( CPointerEventData& pointer )
{GUCEF_TRACE;

    m_swallowClick = false;
    if ( MOUSEBUTTON_LEFT != pointer.button || GetSlideCount() < 2 )
        return;
    if ( !GetViewportRect().Contains( pointer.localX, pointer.localY ) )
        return;
    if ( m_transitioning )
        FinishTransition();
    m_pressed = true;
    m_dragging = false;
    m_pressX = pointer.localX;
    m_pressPosition = m_position;
    m_dragDeltaX = 0;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::HandlePointerMove( CPointerEventData& pointer )
{GUCEF_TRACE;

    if ( !m_pressed )
        return;
    if ( 0 == ( pointer.buttonStates & ( 1u << (UInt32) MOUSEBUTTON_LEFT ) ) )
    {
        HandlePointerUp( pointer, true );
        return;
    }
    const Int32 dx = pointer.localX - m_pressX;
    Int32 threshold = GetIntProperty( EWidgetProperty_DragThreshold );
    if ( threshold < 1 )
        threshold = 1;
    if ( !m_dragging )
    {
        if ( dx < threshold && dx > -threshold )
            return;
        m_dragging = true;
    }
    m_dragDeltaX = dx;
    if ( TRANSITION_SLIDE == GetEffectiveTransition() )
        ApplyDragPosition( dx );
    pointer.handled = true;
}

/*-------------------------------------------------------------------------*/

void
CCarousel::HandlePointerUp( CPointerEventData& pointer, bool cancelled )
{GUCEF_TRACE;

    if ( !m_pressed )
        return;
    m_pressed = false;
    if ( !m_dragging )
        return;
    m_dragging = false;
    m_swallowClick = !cancelled;

    // far enough: the next or the previous slide, else back to where it was
    Int32 threshold = GetIntProperty( EWidgetProperty_DragThreshold );
    if ( threshold < 1 )
        threshold = 1;
    const Int32 commit = GetSlideWidth() / 5 > threshold ? GetSlideWidth() / 5 : threshold;
    const Int32 dx = m_dragDeltaX;
    bool moved = false;
    if ( !cancelled && ( dx >= commit || dx <= -commit ) )
    {
        const bool towardsNext = dx < 0;
        const Int32 count = (Int32) GetSlideCount();
        if ( towardsNext ? CanGoNext() : CanGoPrevious() )
        {
            const Int32 target = towardsNext ? ( m_activeIndex + 1 ) % count : ( m_activeIndex - 1 + count ) % count;
            moved = GoToSlide( (UInt32) target, true, true );
        }
    }
    if ( !moved && m_activeIndex >= 0 && TRANSITION_SLIDE == GetEffectiveTransition() )
    {
        // back to the slide that is shown, by the shortest way
        Float32 way = (Float32) m_activeIndex - m_position;
        const UInt32 count = GetSlideCount();
        if ( count > 1 && GetBoolProperty( EWidgetProperty_Loop ) )
        {
            const Float32 span = (Float32) count;
            way -= span * FloorF( way / span + 0.5f );
        }
        if ( Absolute( way ) > 0.0001f )
        {
            if ( GetIntProperty( EWidgetProperty_TransitionDuration ) > 0 )
            {
                m_animationFrom = m_position;
                m_animationTo = m_position + way;
                m_animationElapsedMs = 0;
                m_fadeFrom = -1;
                m_transitioning = true;
            }
            else
            {
                SetPosition( m_position + way );
            }
        }
    }
}

/*-------------------------------------------------------------------------*/

void
CCarousel::HandleClick( const CPointerEventData& pointer )
{GUCEF_TRACE;

    if ( MOUSEBUTTON_LEFT != pointer.button )
        return;
    if ( GetPreviousArrowRect().Contains( pointer.localX, pointer.localY ) )
    {
        Previous();
        return;
    }
    if ( GetNextArrowRect().Contains( pointer.localX, pointer.localY ) )
    {
        Next();
        return;
    }
    const Int32 dot = GetDotAt( pointer.localX, pointer.localY );
    if ( dot >= 0 )
        GoToSlide( (UInt32) dot, true, true );
}

/*-------------------------------------------------------------------------*/

void
CCarousel::OnRoutedEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData )
{GUCEF_TRACE;

    CRoutedEventData* routed = CRoutedEventData::FromCloneable( eventData );
    if ( GUCEF_NULL == routed || routed->handled )
        return;
    const bool below = EVENTPHASE_TUNNEL == routed->phase;                                    // for a widget below the carousel
    const bool here = EVENTPHASE_TARGET == routed->phase && routed->source == this;          // for the carousel itself
    if ( !below && !here )
        return;

    if ( CWidget::MouseDownEvent == eventId )
    {
        HandlePointerDown( *static_cast< CPointerEventData* >( routed ) );
    }
    else
    if ( CWidget::MouseMoveEvent == eventId )
    {
        HandlePointerMove( *static_cast< CPointerEventData* >( routed ) );
    }
    else
    if ( CWidget::MouseUpEvent == eventId )
    {
        HandlePointerUp( *static_cast< CPointerEventData* >( routed ), false );
    }
    else
    if ( CWidget::MouseCaptureLostEvent == eventId )
    {
        HandlePointerUp( *static_cast< CPointerEventData* >( routed ), true );
    }
    else
    if ( CWidget::MouseClickEvent == eventId || CWidget::MouseDoubleClickEvent == eventId || CWidget::MouseTripleClickEvent == eventId || CWidget::ActivatedEvent == eventId )
    {
        // what a swipe ended on is not clicked
        if ( m_swallowClick && below )
        {
            routed->handled = true;
            if ( CWidget::ActivatedEvent == eventId )
                m_swallowClick = false;
            return;
        }
        if ( here && CWidget::MouseClickEvent == eventId )
            HandleClick( *static_cast< CPointerEventData* >( routed ) );
    }
    else
    if ( CWidget::KeyDownEvent == eventId )
    {
        m_swallowClick = false;
        if ( !here )
            return;
        const CKeyEventData* key = static_cast< const CKeyEventData* >( routed );
        const Int32 count = (Int32) GetSlideCount();
        if ( INPUT::KEYCODE_LEFT == key->keyCode )
            routed->handled = Previous();
        else
        if ( INPUT::KEYCODE_RIGHT == key->keyCode )
            routed->handled = Next();
        else
        if ( INPUT::KEYCODE_HOME == key->keyCode && count > 0 )
            routed->handled = GoToSlide( 0, true, true );
        else
        if ( INPUT::KEYCODE_END == key->keyCode && count > 0 )
            routed->handled = GoToSlide( (UInt32)( count - 1 ), true, true );
    }
    else
    if ( CWidget::NavigationEvent == eventId )
    {
        if ( !here )
            return;
        const CNavigationEventData* navigation = static_cast< const CNavigationEventData* >( routed );
        if ( NAVIGATION_LEFT == navigation->direction )
            routed->handled = Previous();
        else
        if ( NAVIGATION_RIGHT == navigation->direction )
            routed->handled = Next();
    }
}

/*-------------------------------------------------------------------------*/

const CString&
CCarousel::GetClassTypeName( void ) const
{GUCEF_TRACE;

    static const CString classTypeName = "GUCEF::GUI::CCarousel";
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
