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

#ifndef GUCEF_GUI_CCAROUSEL_H
#define GUCEF_GUI_CCAROUSEL_H

/*-------------------------------------------------------------------------//
//                                                                         //
//      INCLUDES                                                           //
//                                                                         //
//-------------------------------------------------------------------------*/

#ifndef GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#include "gucefCORE_CTEventHandlerFunctor.h"
#define GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H
#endif /* GUCEF_CORE_CTEVENTHANDLERFUNCTOR_H ? */

#ifndef GUCEF_CORE_CLONEABLES_H
#include "cloneables.h"
#define GUCEF_CORE_CLONEABLES_H
#endif /* GUCEF_CORE_CLONEABLES_H ? */

#ifndef GUCEF_GUI_CWIDGET_H
#include "gucefGUI_CWidget.h"
#define GUCEF_GUI_CWIDGET_H
#endif /* GUCEF_GUI_CWIDGET_H ? */

#ifndef GUCEF_GUI_CICAROUSELMODEL_H
#include "gucefGUI_CICarouselModel.h"
#define GUCEF_GUI_CICAROUSELMODEL_H
#endif /* GUCEF_GUI_CICAROUSELMODEL_H ? */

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

/**
 *  One slide at a time out of the slides of a CICarouselModel, with a strip of dots and arrows to go to the others.
 *  Registered as "Carousel". The slides are widgets the model makes on demand (see CICarouselModel for light and heavy
 *  slides); the carousel places them, so the content of a slide is any widget: a picture, a rich text card, a movie, a
 *  scene drawn by the application, a form.
 *
 *  Layout, from the left: the previous arrow (ArrowWidth wide), the viewport and the next arrow; below the viewport the
 *  dots (DotsHeight high). Arrows and dots are shown with ShowArrows and ShowDots, and only when there is more than one
 *  slide; what is hidden gives its room to the viewport. A slide is as large as the viewport less Peek pixels on both sides:
 *  with a Peek the neighbours of the slide show in those margins, SlideGap pixels away from it. An application that wants its
 *  own controls over the slide puts widgets after the carousel and hides the arrows and dots.
 *
 *  Going to another slide: the arrows, a dot, a swipe (press in the viewport and drag), the keys Left, Right, Home and End
 *  while the carousel has the focus, SetActiveSlide(), Next() and Previous(). With Loop the last slide is followed by the
 *  first. The Transition is Slide (the slides move, following a swipe), Fade (the slide fades into the next) or None, and
 *  takes TransitionDuration ms. A swipe starts when the pointer moved DragThreshold pixels, and changes the slide when it went
 *  further than a fifth of the slide (and at least the threshold), else the slide moves back. What a swipe moves is not
 *  clicked: a press that became a swipe does not activate the widget it started on.
 *
 *  AdvanceInterval (ms, 0 for not at all) goes to the next slide by itself. It waits while the pointer is over the carousel or a
 *  slide, while the focus is in the carousel, while it is not visible, while a swipe is going on, while a transition runs,
 *  while Paused is set (an application pauses it when its window is hidden) and for as long as a frame took more than
 *  MAX_UPDATE_STEP_MS (the window was not drawn). ReducedMotion switches the advance and every transition off: a slide
 *  then changes at once and only by what the user asks.
 *
 *  Only what is on screen is updated: a slide that is made ahead of time is hidden and its widgets get no updates until it shows.
 *  The slides are in a panel of their own (GetViewportWidget()) that cuts them off at the viewport, so a slide that slides out does
 *  not cover the arrows.
 *
 *  Properties: ActiveSlide, AdvanceInterval, Transition, TransitionDuration, Loop, Peek, SlideGap, ShowArrows, ShowDots,
 *  ArrowWidth, DotsHeight, DragThreshold, ReducedMotion, Paused, ArrowColour, DotColour, ActiveDotColour, BackgroundColour, Clip.
 *  Events: SlideChangedEvent (the index of the slide that is the active one now; at the start of its transition) and
 *  ValueChangedEvent when the user, not the application, changed the slide.
 *
 *  The model must outlive the carousel or be taken away with SetModel( NULL ) before it goes.
 */
class GUCEF_GUI_PUBLIC_CPP CCarousel : public CWidget
{
    public:

    static const CORE::CEvent SlideChangedEvent;
    typedef CORE::TCloneableUInt32 TSlideChangedEventData;

    static void RegisterEvents( void );

    /** A frame that took longer than this was not drawn (the window was hidden or the program was held): it does not count for the timer and the transitions */
    enum ELimits
    {
        MAX_UPDATE_STEP_MS = 2000
    };

    enum ETransition
    {
        TRANSITION_SLIDE = 0    ,
        TRANSITION_FADE         ,
        TRANSITION_NONE
    };

    public:

    CCarousel( void );

    virtual ~CCarousel();

    /** The slides; not owned. The widgets of the old model are released to it */
    void SetModel( CICarouselModel* model );

    CICarouselModel* GetModel( void ) const;

    UInt32 GetSlideCount( void ) const;

    /** The slide that is shown or that is slid or faded to; -1 without slides */
    Int32 GetActiveSlide( void ) const;

    /** Goes to the slide with the transition (at once when there is none); false for an index that is no slide or the slide that is the active one */
    bool SetActiveSlide( UInt32 index );

    /** Goes to the slide at once, without a transition */
    bool JumpToSlide( UInt32 index );

    /** What the right arrow does; false at the last slide without Loop, or with one slide */
    bool Next( void );

    /** What the left arrow does */
    bool Previous( void );

    bool CanGoNext( void ) const;

    bool CanGoPrevious( void ) const;

    /** Whether a transition runs */
    bool IsTransitioning( void ) const;

    /** Where the carousel is between the slides: 2.0 is the slide with index 2, 2.5 half way to the next; goes up to the count and back to 0 with Loop */
    Float32 GetPosition( void ) const;

    /** Whether a swipe is going on */
    bool IsDragging( void ) const;

    /** ReducedMotion */
    bool IsMotionReduced( void ) const;

    /** Whether the timer waits now, and why it would not (see the class text); false without an AdvanceInterval */
    bool IsAutoAdvancePaused( void ) const;

    /** How long the timer counted since the slide changed, in ms */
    UInt32 GetAutoAdvanceElapsedMs( void ) const;

    /** The widget of a slide the carousel made, NULL when it has none now */
    CWidget* GetSlideWidget( UInt32 index ) const;

    /** How many slide widgets the carousel holds now */
    UInt32 GetMadeSlideCount( void ) const;

    /** Whether the slide is on screen now, wholly or partly */
    bool IsSlideShown( UInt32 index ) const;

    /** The name of a slide the model gives; empty without one */
    CString GetSlideTitle( UInt32 index ) const;

    CString GetActiveSlideTitle( void ) const;

    /*
     *  Where things are, relative to the carousel
     */

    bool AreArrowsShown( void ) const;

    bool AreDotsShown( void ) const;

    /** Where the slides are: the carousel less the arrows and the dots */
    CRect GetViewportRect( void ) const;

    CRect GetPreviousArrowRect( void ) const;

    CRect GetNextArrowRect( void ) const;

    CRect GetDotsRect( void ) const;

    /** The dot of a slide: empty when the dots are not shown; the dots share the strip, at most DOT_SIZE + DOT_GAP wide each, centred */
    CRect GetDotRect( UInt32 index ) const;

    /** The slide whose dot is at the point, -1 when there is none */
    Int32 GetDotAt( Int32 localX, Int32 localY ) const;

    /** The room of a slide at the position the carousel has now, empty for an index that is no slide */
    CRect GetSlideRect( UInt32 index ) const;

    /** The layout placed the carousel: when its size changed, the slides on screen are worked out again (with a Peek the neighbours show or not by the width) */
    void OnLaidOut( void );

    /** The widget that holds the slides and cuts them off at the viewport; made with the first slide, NULL before that */
    CWidget* GetViewportWidget( void ) const;

    /** The room of a slide widget in the coordinates of the context, for the layout; false for a widget that is no slide the carousel made */
    bool GetSlideAreaInContext( const CWidget* child, CRect& area ) const;

    enum EDotLayout
    {
        DOT_SIZE = 8    ,
        DOT_GAP = 8
    };

    /** The arrow's and the dot's tooltip, else the Tooltip property */
    virtual CString GetTooltipAt( Int32 localX, Int32 localY ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual const CString& GetClassTypeName( void ) const GUCEF_VIRTUAL_OVERRIDE;

    /** The name this widget type is registered under: what GetType() of the widgets of this class says */
    static const char* GetRegisteredTypeName( void ) { return "Carousel"; }

    static CWidget* Create( void );

    static CString TransitionToString( ETransition transition );

    static ETransition StringToTransition( const CString& value, ETransition fallback );

    protected:

    virtual void OnPropertyChanged( EWidgetProperty property, const CString& oldValue, const CString& newValue ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE;

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE;

    virtual bool AllowsUpdateOf( const CWidget& widget ) const GUCEF_VIRTUAL_OVERRIDE;

    private:

    typedef CORE::CTEventHandlerFunctor< CCarousel > TEventCallback;

    struct SMadeSlide
    {
        UInt32 index;
        CWidget* widget;
    };
    typedef GUCEF::vector< SMadeSlide > TMadeSlideVector;

    /** Every routed event of the carousel and what is below it: swipes, clicks on the arrows and dots, keys */
    void OnRoutedEvent( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void OnModelChanged( CORE::CNotifier* notifier, const CORE::CEvent& eventId, CORE::CICloneable* eventData );

    void HandlePointerDown( CPointerEventData& pointer );
    void HandlePointerMove( CPointerEventData& pointer );
    void HandlePointerUp( CPointerEventData& pointer, bool cancelled );
    void HandleClick( const CPointerEventData& pointer );

    /** The whole of going to a slide: 'byUser' makes it a ValueChangedEvent too, 'animate' lets the transition run */
    bool GoToSlide( UInt32 target, bool animate, bool byUser );

    void FinishTransition( void );
    void SetPosition( Float32 position );
    void ApplyFade( void );
    void ApplyDragPosition( Int32 dx );

    ETransition GetEffectiveTransition( void ) const;
    Float32 OffsetOf( UInt32 index ) const;
    bool IsOnScreen( UInt32 index ) const;
    Int32 GetSlideWidth( void ) const;
    bool CanAdvanceAutomatically( void ) const;
    bool IsPointerOrFocusInside( void ) const;

    /** Makes the slides that are needed now, releases the ones that are not, shows what is on screen */
    void RefreshSlides( void );
    void ReleaseAllSlides( void );
    void PruneLostSlides( void );
    CWidget* FindMade( UInt32 index ) const;
    bool IsNeeded( UInt32 index ) const;
    void InvalidateLayout( void );

    CCarousel( const CCarousel& src );
    CCarousel& operator=( const CCarousel& src );

    private:

    CICarouselModel* m_model;
    CWidget* m_viewport;
    TMadeSlideVector m_made;
    Int32 m_activeIndex;
    Float32 m_position;
    bool m_transitioning;
    Float32 m_animationFrom;
    Float32 m_animationTo;
    UInt32 m_animationElapsedMs;
    Int32 m_fadeFrom;                   /**< the slide that fades out during a Fade, -1 when none */
    Float32 m_fadeProgress;             /**< 0 .. 1, how far the fade of the slide that comes in is */
    UInt32 m_autoElapsedMs;
    bool m_settingActiveSlide;
    bool m_refreshing;
    Int32 m_laidOutWidth;
    Int32 m_laidOutHeight;

    bool m_pressed;
    bool m_dragging;
    Int32 m_pressX;
    Float32 m_pressPosition;
    Int32 m_dragDeltaX;
    bool m_swallowClick;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace GUI */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/

#endif /* GUCEF_GUI_CCAROUSEL_H ? */
