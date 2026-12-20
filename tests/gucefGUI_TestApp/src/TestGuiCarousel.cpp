/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;



/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

namespace {

using namespace GUITEST;

typedef CORE::CString TString;
typedef GUCEF::map< TString, UInt32 > TCountMap;
typedef GUCEF::map< UInt32, UInt32 > TIndexCountMap;

/** The updates every counting slide got, by the name of the widget */
TCountMap g_updates;

/** A slide with something that moves: it wants an update every frame and counts them */
class CCountingSlide : public GUI::CWidget
{
    public:

    CCountingSlide( void ) : GUI::CWidget( "CarouselTestCounter" ) {}

    virtual ~CCountingSlide() {}

    static GUI::CWidget* Create( void ) { return GUCEF_NEW CCountingSlide(); }

    protected:

    virtual bool NeedsUpdate( void ) const GUCEF_VIRTUAL_OVERRIDE { return true; }

    virtual void OnUpdate( UInt32 deltaInMs ) GUCEF_VIRTUAL_OVERRIDE { ++g_updates[ GetName() ]; }
};

/** Slides of plain panels, buttons or counting widgets; it counts what the carousel makes and releases */
class CTestCarouselModel : public GUI::CICarouselModel
{
    public:

    UInt32 count;
    GUCEF::vector< UInt32 > heavy;
    TIndexCountMap created;
    TIndexCountMap released;
    bool buttons;
    bool counting;
    bool titled;

    CTestCarouselModel( UInt32 slideCount ) : GUI::CICarouselModel(), count( slideCount ), heavy(), created(), released(), buttons( false ), counting( false ), titled( false ) {}

    virtual UInt32 GetSlideCount( void ) const GUCEF_VIRTUAL_OVERRIDE { return count; }

    virtual GUI::CWidget* CreateSlideWidget( UInt32 index, GUI::CGUIContext& context ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++created[ index ];
        const char* type = buttons ? "Button" : ( counting ? "CarouselTestCounter" : "Panel" );
        GUI::CWidget* slide = context.CreateWidget( type, "Slide" + CORE::UInt32ToString( index ), GUCEF_NULL );
        static const GUI::CColour colours[] = { GUI::CColour( 200, 0, 0, 255 ), GUI::CColour( 0, 200, 0, 255 ), GUI::CColour( 0, 0, 200, 255 ),
                                                GUI::CColour( 200, 200, 0, 255 ), GUI::CColour( 200, 0, 200, 255 ) };
        if ( GUCEF_NULL != slide )
            slide->SetColourProperty( "BackgroundColour", colours[ index % 5 ] );
        return slide;
    }

    virtual void ReleaseSlideWidget( UInt32 index, GUI::CWidget* widget ) GUCEF_VIRTUAL_OVERRIDE
    {
        ++released[ index ];
        GUI::CICarouselModel::ReleaseSlideWidget( index, widget );
    }

    virtual bool IsSlideHeavy( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE
    {
        for ( UInt32 i=0; i<(UInt32) heavy.size(); ++i )
            if ( heavy[ i ] == index )
                return true;
        return false;
    }

    virtual TString GetSlideTitle( UInt32 index ) const GUCEF_VIRTUAL_OVERRIDE
    {
        return titled ? "Title " + CORE::UInt32ToString( index ) : TString();
    }

    void Changed( void ) { NotifyObservers( SlidesChangedEvent ); }

    UInt32 Created( UInt32 index ) const { TIndexCountMap::const_iterator i = created.find( index ); return i == created.end() ? 0 : (*i).second; }
    UInt32 Released( UInt32 index ) const { TIndexCountMap::const_iterator i = released.find( index ); return i == released.end() ? 0 : (*i).second; }
};

/** A carousel of 400 x 300 at (20, 10) with arrows of 40 and dots of 20: the viewport is 320 x 280 at (60, 10) */
class CCarouselScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    GUI::CCarousel* carousel;
    CTestCarouselModel model;

    explicit CCarouselScene( UInt32 slideCount, bool buttons = false, bool counting = false )
        : contextPtr( CreateFormContext() ), context( GUCEF_NULL ), screen( GUCEF_NULL ), carousel( GUCEF_NULL ), model( slideCount )
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        model.buttons = buttons;
        model.counting = counting;
        if ( GUCEF_NULL == context )
            return;
        screen = MakeScreen( context );
        carousel = static_cast< GUI::CCarousel* >( context->CreateWidget( "Carousel", "Hero", screen ) );
        carousel->SetProperty( "Position", "0,20 0,10" );
        carousel->SetProperty( "Size", "0,400 0,300" );
        carousel->SetIntProperty( "ArrowWidth", 40 );
        carousel->SetIntProperty( "DotsHeight", 20 );
        carousel->SetIntProperty( "TransitionDuration", 400 );
    }

    ~CCarouselScene()
    {
        if ( GUCEF_NULL != carousel )
            carousel->SetModel( GUCEF_NULL );
    }

    void Start( void )
    {
        carousel->SetModel( &model );
        context->FlushChanges();
    }

    /** Frames of 'stepInMs' until 'totalInMs' passed */
    void Step( UInt32 totalInMs, UInt32 stepInMs = 100 )
    {
        for ( UInt32 passed=0; passed<totalInMs; passed+=stepInMs )
            context->RenderFrame( stepInMs );
    }

    /** The point in the middle of a rectangle given relative to the carousel */
    void Centre( const GUI::CRect& rect, Int32& x, Int32& y ) const
    {
        x = carousel->GetRect().left + rect.left + rect.width / 2;
        y = carousel->GetRect().top + rect.top + rect.height / 2;
    }

    void ClickRect( const GUI::CRect& rect )
    {
        Int32 x = 0, y = 0;
        Centre( rect, x, y );
        context->FlushChanges();
        ClickAt( context, x, y );
    }
};

bool
Near( Float32 a, Float32 b, Float32 tolerance = 0.02f )
{
    return a - b < tolerance && b - a < tolerance;
}

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

bool
IsColour( const GUI::CColour& pixel, UInt8 r, UInt8 g, UInt8 b )
{
    return pixel.r == r && pixel.g == g && pixel.b == b;
}

UInt32
CountColour( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect, UInt8 r, UInt8 g, UInt8 b )
{
    UInt32 count = 0;
    for ( Int32 y=rect.top; y<rect.Bottom(); ++y )
        for ( Int32 x=rect.left; x<rect.Right(); ++x )
            if ( IsColour( PixelAt( pixels, x, y ), r, g, b ) )
                ++count;
    return count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiCarouselTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Carousel" );

    // the slide that counts its updates is a widget type of this test
    {
        GUI::CWidgetTypeInfo counting;
        counting.typeName = "CarouselTestCounter";
        counting.baseTypeName = "Panel";
        counting.category = "Test";
        counting.creator = &CCountingSlide::Create;
        GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry().RegisterType( counting );
    }

    GUCEF_TESTFW_TESTCASE( "Carousel: a registered widget type with its properties, the room of the viewport, arrows and dots, the slide that is made and its neighbours ahead of time, never a heavy one" )
    try
    {
        GUI::CWidgetTypeRegistry& registry = GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry();
        ASSERT_TRUE( registry.IsA( "Carousel", "Widget" ) && registry.IsA( "RichTextView", "Widget" ) && registry.IsA( "Ticker", "Widget" ) );
        const char* const carouselProperties[] = { "ActiveSlide", "AdvanceInterval", "Transition", "TransitionDuration", "Loop", "Peek", "SlideGap", "ShowArrows", "ShowDots",
                                                   "ArrowWidth", "DotsHeight", "DragThreshold", "ReducedMotion", "Paused", "ArrowColour", "DotColour", "ActiveDotColour", "Clip", "Focusable" };
        for ( UInt32 i=0; i<sizeof( carouselProperties ) / sizeof( carouselProperties[ 0 ] ); ++i )
            ASSERT_TRUE( GUCEF_NULL != registry.FindProperty( "Carousel", carouselProperties[ i ] ) );
        ASSERT_TRUE( GUCEF_NULL != registry.GetTypeInfo( "Carousel" ) && CORE::CString( "Carousel" ) == GUI::CCarousel::GetRegisteredTypeName() );

        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.context && GUCEF_NULL != scene.carousel );
        scene.model.heavy.push_back( 2 );
        scene.model.heavy.push_back( 4 );
        GUI::CCarousel* carousel = scene.carousel;
        ASSERT_TRUE( "Carousel" == carousel->GetType() && carousel->GetBoolProperty( "Loop" ) && carousel->GetBoolProperty( "Focusable" ) && carousel->GetBoolProperty( "Clip" ) );
        ASSERT_TRUE( 0 == carousel->GetSlideCount() && -1 == carousel->GetActiveSlide() && !carousel->AreArrowsShown() && !carousel->AreDotsShown() );
        scene.Start();

        ASSERT_TRUE( 5 == carousel->GetSlideCount() && 0 == carousel->GetActiveSlide() && Near( 0.0f, carousel->GetPosition() ) && !carousel->IsTransitioning() );

        // the room of the parts
        ASSERT_TRUE( carousel->AreArrowsShown() && carousel->AreDotsShown() );
        ASSERT_TRUE( GUI::CRect( 40, 0, 320, 280 ) == carousel->GetViewportRect() );
        ASSERT_TRUE( GUI::CRect( 0, 0, 40, 280 ) == carousel->GetPreviousArrowRect() && GUI::CRect( 360, 0, 40, 280 ) == carousel->GetNextArrowRect() );
        ASSERT_TRUE( GUI::CRect( 40, 280, 320, 20 ) == carousel->GetDotsRect() );
        ASSERT_TRUE( GUI::CRect( 164, 286, 8, 8 ) == carousel->GetDotRect( 0 ) && GUI::CRect( 180, 286, 8, 8 ) == carousel->GetDotRect( 1 ) && carousel->GetDotRect( 5 ).IsEmpty() );
        ASSERT_TRUE( 0 == carousel->GetDotAt( 168, 290 ) && 3 == carousel->GetDotAt( 168 + 48, 285 ) && 4 == carousel->GetDotAt( 168 + 64, 299 ) );
        ASSERT_TRUE( -1 == carousel->GetDotAt( 5, 5 ) && -1 == carousel->GetDotAt( 168, 100 ) );

        // slide 0 shows, slide 1 is made ahead of time and hidden; slide 4 is heavy: not made; slide 2 neither
        ASSERT_TRUE( 2 == carousel->GetMadeSlideCount() && GUCEF_NULL != carousel->GetSlideWidget( 0 ) && GUCEF_NULL != carousel->GetSlideWidget( 1 ) );
        ASSERT_TRUE( GUCEF_NULL == carousel->GetSlideWidget( 2 ) && GUCEF_NULL == carousel->GetSlideWidget( 3 ) && GUCEF_NULL == carousel->GetSlideWidget( 4 ) );
        ASSERT_TRUE( carousel->GetSlideWidget( 0 )->IsVisible() && !carousel->GetSlideWidget( 1 )->IsVisible() );
        ASSERT_TRUE( carousel->IsSlideShown( 0 ) && !carousel->IsSlideShown( 1 ) && !carousel->IsSlideShown( 4 ) && !carousel->IsSlideShown( 9 ) );
        ASSERT_TRUE( GUI::CRect( 60, 10, 320, 280 ) == carousel->GetSlideWidget( 0 )->GetRect() );
        ASSERT_TRUE( 1 == scene.model.Created( 0 ) && 1 == scene.model.Created( 1 ) && 0 == scene.model.Created( 2 ) && 0 == scene.model.Created( 4 ) );
        ASSERT_TRUE( GUCEF_NULL != carousel->GetViewportWidget() && carousel->GetViewportWidget()->GetBoolProperty( "Clip" ) && carousel->GetSlideWidget( 0 )->GetParentWidget() == carousel->GetViewportWidget() );
        ASSERT_TRUE( GUI::CRect( 60, 10, 320, 280 ) == carousel->GetViewportWidget()->GetRect() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: the timer advances after the interval and the slide moves over the duration, wraps at the end with Loop and stops at the end without" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        carousel->SetIntProperty( "AdvanceInterval", 1000 );
        scene.Start();
        CEventRecorder changed( carousel, GUI::CCarousel::SlideChangedEvent );
        CEventRecorder valueChanged( carousel, GUI::CWidget::ValueChangedEvent );

        scene.Step( 900 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && 900 == carousel->GetAutoAdvanceElapsedMs() && !carousel->IsAutoAdvancePaused() && 0 == changed.count );
        scene.Step( 100 );
        ASSERT_TRUE( 1 == carousel->GetActiveSlide() && 1 == changed.count && carousel->IsTransitioning() );
        ASSERT_TRUE( 1 == changed.Last< GUI::CCarousel::TSlideChangedEventData >()->GetData() && 0 == valueChanged.count );
        ASSERT_TRUE( 1 == carousel->GetIntProperty( "ActiveSlide" ) );

        // sliding: between the two slides, and moving on
        scene.Step( 100 );
        ASSERT_TRUE( carousel->GetPosition() > 0.0f && carousel->GetPosition() < 1.0f && carousel->IsSlideShown( 0 ) && carousel->IsSlideShown( 1 ) );
        const Float32 early = carousel->GetPosition();
        scene.Step( 100 );
        ASSERT_TRUE( carousel->GetPosition() > early && carousel->IsTransitioning() );
        ASSERT_TRUE( carousel->GetSlideWidget( 1 )->GetRect().left > 60 && carousel->GetSlideWidget( 1 )->GetRect().left < 60 + 328 && carousel->GetSlideWidget( 0 )->GetRect().left < 60 );
        scene.Step( 200 );
        ASSERT_TRUE( Near( 1.0f, carousel->GetPosition(), 0.0001f ) && !carousel->IsTransitioning() && !carousel->IsSlideShown( 0 ) && carousel->IsSlideShown( 1 ) );
        ASSERT_TRUE( GUI::CRect( 60, 10, 320, 280 ) == carousel->GetSlideWidget( 1 )->GetRect() );

        // the timer starts again from the new slide; the end of the slides wraps
        scene.Step( 1000 );
        ASSERT_TRUE( 2 == carousel->GetActiveSlide() );
        ASSERT_TRUE( carousel->JumpToSlide( 4 ) && Near( 4.0f, carousel->GetPosition(), 0.0001f ) && !carousel->IsTransitioning() );
        ASSERT_TRUE( 0 == carousel->GetAutoAdvanceElapsedMs() );
        scene.Step( 1100 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && carousel->IsTransitioning() && carousel->GetPosition() > 4.0f );
        ASSERT_TRUE( carousel->IsSlideShown( 4 ) && carousel->IsSlideShown( 0 ) );
        scene.Step( 300 );
        ASSERT_TRUE( Near( 0.0f, carousel->GetPosition(), 0.0001f ) && !carousel->IsTransitioning() && carousel->IsSlideShown( 0 ) && !carousel->IsSlideShown( 4 ) );

        // without Loop the last slide is the end
        carousel->SetBoolProperty( "Loop", false );
        ASSERT_TRUE( carousel->JumpToSlide( 4 ) && !carousel->CanGoNext() && carousel->CanGoPrevious() );
        scene.Step( 3000 );
        ASSERT_TRUE( 4 == carousel->GetActiveSlide() && !carousel->IsTransitioning() );
        ASSERT_TRUE( carousel->JumpToSlide( 0 ) && !carousel->CanGoPrevious() && carousel->CanGoNext() );
        ASSERT_FALSE( carousel->Previous() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: the timer waits while the pointer or the focus is in it, while it is paused or hidden, and for a frame that was not drawn" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        carousel->SetIntProperty( "AdvanceInterval", 1000 );
        scene.Start();

        // the pointer over a slide
        scene.context->InjectMouseMove( 200, 150 );
        scene.Step( 100 );
        ASSERT_TRUE( carousel->IsAutoAdvancePaused() );
        scene.Step( 5000 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && 0 == carousel->GetAutoAdvanceElapsedMs() );
        scene.context->InjectMouseMove( 600, 400 );
        scene.Step( 100 );
        ASSERT_FALSE( carousel->IsAutoAdvancePaused() );

        // the focus
        ASSERT_TRUE( scene.context->SetFocus( carousel ) );
        ASSERT_TRUE( carousel->IsAutoAdvancePaused() );
        scene.Step( 3000 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() );
        scene.context->SetFocus( GUCEF_NULL );
        ASSERT_FALSE( carousel->IsAutoAdvancePaused() );

        // paused by the application, hidden
        carousel->SetBoolProperty( "Paused", true );
        ASSERT_TRUE( carousel->IsAutoAdvancePaused() );
        scene.Step( 3000 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() );
        carousel->SetBoolProperty( "Paused", false );
        carousel->SetVisibility( false );
        ASSERT_TRUE( carousel->IsAutoAdvancePaused() );
        scene.Step( 3000 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() );
        carousel->SetVisibility( true );
        ASSERT_FALSE( carousel->IsAutoAdvancePaused() );

        // a frame of five seconds is a window that was not drawn: it counts for nothing
        scene.Step( 500 );
        const UInt32 before = carousel->GetAutoAdvanceElapsedMs();
        ASSERT_TRUE( 0 < before && before < 1000 );
        scene.context->RenderFrame( 5000 );
        ASSERT_TRUE( before == carousel->GetAutoAdvanceElapsedMs() && 0 == carousel->GetActiveSlide() );
        scene.Step( 500 );
        ASSERT_TRUE( 1 == carousel->GetActiveSlide() );

        // no interval: nothing to wait for
        carousel->SetIntProperty( "AdvanceInterval", 0 );
        ASSERT_FALSE( carousel->IsAutoAdvancePaused() );
        scene.Step( 5000 );
        ASSERT_TRUE( 1 == carousel->GetActiveSlide() || 2 == carousel->GetActiveSlide() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: the arrows, the dots and the keys change the slide as the user, with the tooltips and the titles; the controls hide and give their room to the slides" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        scene.model.titled = true;
        GUI::CCarousel* carousel = scene.carousel;
        scene.Start();
        CEventRecorder changed( carousel, GUI::CCarousel::SlideChangedEvent );
        CEventRecorder valueChanged( carousel, GUI::CWidget::ValueChangedEvent );

        // the left arrow of the first slide goes to the last one
        scene.ClickRect( carousel->GetPreviousArrowRect() );
        ASSERT_TRUE( 4 == carousel->GetActiveSlide() && 1 == changed.count && 1 == valueChanged.count );
        scene.Step( 500 );
        scene.ClickRect( carousel->GetNextArrowRect() );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && 2 == valueChanged.count );
        scene.Step( 500 );
        scene.ClickRect( carousel->GetDotRect( 3 ) );
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() && 3 == valueChanged.count && "Title 3" == carousel->GetActiveSlideTitle() );
        scene.Step( 500 );

        // tooltips: the arrows, the dots with the title of the slide
        ASSERT_TRUE( "Previous slide" == carousel->GetTooltipAt( 20, 150 ) && "Next slide" == carousel->GetTooltipAt( 380, 150 ) );
        ASSERT_TRUE( "Slide 2 of 5: Title 1" == carousel->GetTooltipAt( 184, 290 ) && carousel->GetTooltipAt( 200, 100 ).IsNULLOrEmpty() );
        ASSERT_TRUE( "Title 2" == carousel->GetSlideTitle( 2 ) && carousel->GetSlideTitle( 9 ).IsNULLOrEmpty() );

        // the keys, with the focus on the carousel
        scene.context->SetFocus( carousel );
        PressKey( scene.context, INPUT::KEYCODE_RIGHT );
        scene.Step( 500 );
        ASSERT_TRUE( 4 == carousel->GetActiveSlide() );
        PressKey( scene.context, INPUT::KEYCODE_LEFT );
        scene.Step( 500 );
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() );
        PressKey( scene.context, INPUT::KEYCODE_HOME );
        scene.Step( 500 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() );
        PressKey( scene.context, INPUT::KEYCODE_END );
        scene.Step( 500 );
        ASSERT_TRUE( 4 == carousel->GetActiveSlide() && 7 == valueChanged.count );

        // without Loop the arrows at the ends do nothing
        carousel->SetBoolProperty( "Loop", false );
        ASSERT_FALSE( carousel->Next() );
        ASSERT_TRUE( carousel->JumpToSlide( 0 ) );
        scene.ClickRect( carousel->GetPreviousArrowRect() );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() );
        const UInt32 valueChangesBefore = valueChanged.count;
        ASSERT_FALSE( carousel->SetActiveSlide( 0 ) || carousel->SetActiveSlide( 5 ) );
        ASSERT_TRUE( valueChangesBefore == valueChanged.count );

        // hiding the controls gives their room to the slides
        carousel->SetBoolProperty( "ShowArrows", false );
        ASSERT_TRUE( !carousel->AreArrowsShown() && carousel->GetPreviousArrowRect().IsEmpty() && GUI::CRect( 0, 0, 400, 280 ) == carousel->GetViewportRect() );
        carousel->SetBoolProperty( "ShowDots", false );
        ASSERT_TRUE( !carousel->AreDotsShown() && carousel->GetDotsRect().IsEmpty() && carousel->GetDotRect( 0 ).IsEmpty() && GUI::CRect( 0, 0, 400, 300 ) == carousel->GetViewportRect() );
        scene.context->FlushChanges();
        ASSERT_TRUE( GUI::CRect( 20, 10, 400, 300 ) == carousel->GetSlideWidget( 0 )->GetRect() );
        carousel->SetBoolProperty( "ShowArrows", true );
        carousel->SetBoolProperty( "ShowDots", true );

        // one slide: no arrows, no dots, nothing to go to
        scene.model.count = 1;
        scene.model.Changed();
        ASSERT_TRUE( !carousel->AreArrowsShown() && !carousel->AreDotsShown() && !carousel->CanGoNext() && !carousel->Next() && GUI::CRect( 0, 0, 400, 300 ) == carousel->GetViewportRect() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: a press that moves less than the threshold is a click for the slide; a swipe follows the pointer, goes on far enough or comes back, and is no click" )
    try
    {
        CCarouselScene scene( 5, true );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        carousel->SetIntProperty( "DragThreshold", 8 );
        scene.Start();
        CEventRecorder valueChanged( carousel, GUI::CWidget::ValueChangedEvent );
        GUI::CWidget* first = carousel->GetSlideWidget( 0 );
        CEventRecorder clicks( first, GUI::CWidget::ActivatedEvent );
        GUI::CGUIContext* context = scene.context;

        // a click
        ClickAt( context, 220, 150 );
        ASSERT_TRUE( 1 == clicks.count && !carousel->IsDragging() );

        // a press that moves 4 pixels is still a click
        context->InjectMouseMove( 220, 150 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( 224, 150 );
        ASSERT_FALSE( carousel->IsDragging() );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 2 == clicks.count && 0 == carousel->GetActiveSlide() && 0 == valueChanged.count );

        // a swipe to the left: the slides follow; far enough goes to the next slide and nothing is clicked
        context->InjectMouseMove( 220, 150 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( 180, 150 );
        ASSERT_TRUE( carousel->IsDragging() && carousel->GetPosition() > 0.1f && carousel->GetPosition() < 0.2f );
        context->InjectMouseMove( 120, 150 );
        ASSERT_TRUE( carousel->GetPosition() > 0.29f && carousel->GetPosition() < 0.32f && carousel->IsSlideShown( 1 ) );
        context->FlushChanges();
        ASSERT_TRUE( carousel->GetSlideWidget( 0 )->GetRect().left < 60 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( !carousel->IsDragging() && 1 == carousel->GetActiveSlide() && 1 == valueChanged.count && 2 == clicks.count );
        scene.Step( 500 );
        ASSERT_TRUE( Near( 1.0f, carousel->GetPosition(), 0.0001f ) && !carousel->IsTransitioning() );

        // past the threshold and short of a fifth of the slide: back to where it was, and no click
        GUI::CWidget* second = carousel->GetSlideWidget( 1 );
        CEventRecorder secondClicks( second, GUI::CWidget::ActivatedEvent );
        context->InjectMouseMove( 220, 150 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( 190, 150 );
        ASSERT_TRUE( carousel->IsDragging() && carousel->GetPosition() > 1.05f );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( !carousel->IsDragging() && 1 == carousel->GetActiveSlide() && 1 == valueChanged.count && 0 == secondClicks.count );
        ASSERT_TRUE( carousel->IsTransitioning() );
        scene.Step( 500 );
        ASSERT_TRUE( Near( 1.0f, carousel->GetPosition(), 0.0001f ) && !carousel->IsTransitioning() );

        // to the right: the previous slide
        context->InjectMouseMove( 150, 150 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( 250, 150 );
        ASSERT_TRUE( carousel->IsDragging() && carousel->GetPosition() < 1.0f );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && 2 == valueChanged.count );
        scene.Step( 500 );

        // the click after that works again
        const UInt32 clicksBefore = clicks.count;
        ClickAt( context, 220, 150 );
        ASSERT_TRUE( clicksBefore + 1 == clicks.count );

        // without Loop the first slide does not go back: it comes back to where it was
        carousel->SetBoolProperty( "Loop", false );
        context->InjectMouseMove( 150, 150 );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( 250, 150 );
        ASSERT_TRUE( carousel->IsDragging() && carousel->GetPosition() < 0.0f && carousel->GetPosition() > -0.2f );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        scene.Step( 500 );
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && Near( 0.0f, carousel->GetPosition(), 0.0001f ) );

        // a press on an arrow is no swipe
        carousel->SetBoolProperty( "Loop", true );
        Int32 arrowX = 0, arrowY = 0;
        scene.Centre( carousel->GetNextArrowRect(), arrowX, arrowY );
        context->InjectMouseMove( arrowX, arrowY );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        context->InjectMouseMove( arrowX - 150, arrowY );
        ASSERT_FALSE( carousel->IsDragging() );
        context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: Fade makes both slides show while the one fades into the other; ReducedMotion and Transition None change at once and stop the timer" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        carousel->SetProperty( "Transition", "Fade" );
        scene.Start();

        ASSERT_TRUE( carousel->SetActiveSlide( 2 ) && carousel->IsTransitioning() && 2 == carousel->GetActiveSlide() );
        ASSERT_TRUE( carousel->IsSlideShown( 0 ) && carousel->IsSlideShown( 2 ) && !carousel->IsSlideShown( 1 ) );
        ASSERT_TRUE( Near( 0.0f, carousel->GetSlideWidget( 2 )->GetFloatProperty( "Opacity" ) ) && Near( 1.0f, carousel->GetSlideWidget( 0 )->GetFloatProperty( "Opacity" ) ) );
        scene.context->FlushChanges();
        ASSERT_TRUE( carousel->GetSlideWidget( 0 )->GetRect() == carousel->GetSlideWidget( 2 )->GetRect() && GUI::CRect( 60, 10, 320, 280 ) == carousel->GetSlideWidget( 2 )->GetRect() );
        scene.Step( 200 );
        ASSERT_TRUE( Near( 0.5f, carousel->GetSlideWidget( 2 )->GetFloatProperty( "Opacity" ) ) && Near( 0.5f, carousel->GetSlideWidget( 0 )->GetFloatProperty( "Opacity" ) ) );
        scene.Step( 200 );
        ASSERT_TRUE( !carousel->IsTransitioning() && Near( 1.0f, carousel->GetSlideWidget( 2 )->GetFloatProperty( "Opacity" ) ) );
        ASSERT_TRUE( !carousel->IsSlideShown( 0 ) && carousel->IsSlideShown( 2 ) && Near( 2.0f, carousel->GetPosition(), 0.0001f ) );

        // reduced motion: the slide is there at once
        carousel->SetProperty( "Transition", "Slide" );
        carousel->SetBoolProperty( "ReducedMotion", true );
        ASSERT_TRUE( carousel->IsMotionReduced() && carousel->Next() );
        ASSERT_TRUE( !carousel->IsTransitioning() && 3 == carousel->GetActiveSlide() && Near( 3.0f, carousel->GetPosition(), 0.0001f ) );
        carousel->SetIntProperty( "AdvanceInterval", 500 );
        ASSERT_FALSE( carousel->IsAutoAdvancePaused() );
        scene.Step( 5000 );
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() );

        // a swipe still changes the slide, the slides do not follow the pointer
        scene.context->InjectMouseMove( 220, 150 );
        scene.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        scene.context->InjectMouseMove( 100, 150 );
        ASSERT_TRUE( carousel->IsDragging() && Near( 3.0f, carousel->GetPosition(), 0.0001f ) );
        scene.context->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        ASSERT_TRUE( 4 == carousel->GetActiveSlide() && !carousel->IsTransitioning() && Near( 4.0f, carousel->GetPosition(), 0.0001f ) );

        // Transition None
        carousel->SetBoolProperty( "ReducedMotion", false );
        carousel->SetIntProperty( "AdvanceInterval", 0 );
        carousel->SetProperty( "Transition", "None" );
        ASSERT_TRUE( carousel->SetActiveSlide( 1 ) && !carousel->IsTransitioning() && Near( 1.0f, carousel->GetPosition(), 0.0001f ) );

        // reduced motion in the middle of a transition ends it
        carousel->SetProperty( "Transition", "Slide" );
        ASSERT_TRUE( carousel->SetActiveSlide( 3 ) && carousel->IsTransitioning() );
        scene.Step( 100 );
        carousel->SetBoolProperty( "ReducedMotion", true );
        ASSERT_TRUE( !carousel->IsTransitioning() && Near( 3.0f, carousel->GetPosition(), 0.0001f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: a heavy slide is made when the carousel starts to show it and released when it is not on screen, a light one is made ahead and kept while it is next to the active one" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        scene.model.heavy.push_back( 2 );
        GUI::CCarousel* carousel = scene.carousel;
        scene.Start();
        CTestCarouselModel& model = scene.model;

        // at the start: 0 and the neighbours 1 and 4 (light); the heavy 2 is not there
        ASSERT_TRUE( 3 == carousel->GetMadeSlideCount() && 1 == model.Created( 0 ) && 1 == model.Created( 1 ) && 1 == model.Created( 4 ) && 0 == model.Created( 2 ) );

        // 1: slide 2 is a neighbour but heavy, slide 4 is no neighbour any more
        ASSERT_TRUE( carousel->SetActiveSlide( 1 ) );
        scene.Step( 500 );
        ASSERT_TRUE( 1 == carousel->GetActiveSlide() && 0 == model.Created( 2 ) && 1 == model.Released( 4 ) && GUCEF_NULL == carousel->GetSlideWidget( 4 ) );
        ASSERT_TRUE( GUCEF_NULL != carousel->GetSlideWidget( 0 ) && 2 == carousel->GetMadeSlideCount() );

        // 2: the heavy slide is made when the transition starts, hidden until it comes into view
        ASSERT_TRUE( carousel->SetActiveSlide( 2 ) );
        ASSERT_TRUE( 1 == model.Created( 2 ) && GUCEF_NULL != carousel->GetSlideWidget( 2 ) && !carousel->GetSlideWidget( 2 )->IsVisible() && 0 == model.Released( 2 ) );
        scene.Step( 100 );
        ASSERT_TRUE( carousel->GetSlideWidget( 2 )->IsVisible() );
        scene.Step( 400 );
        ASSERT_TRUE( 1 == model.Created( 2 ) && 0 == model.Released( 2 ) && carousel->IsSlideShown( 2 ) );

        // 3: the heavy slide goes when it is out of the view, once; 3 is there now and 4 ahead of time
        ASSERT_TRUE( carousel->SetActiveSlide( 3 ) );
        ASSERT_TRUE( 0 == model.Released( 2 ) && 1 == model.Created( 3 ) );
        scene.Step( 100 );
        ASSERT_TRUE( 0 == model.Released( 2 ) );
        scene.Step( 400 );
        ASSERT_TRUE( 1 == model.Released( 2 ) && GUCEF_NULL == carousel->GetSlideWidget( 2 ) && 1 == model.Created( 2 ) );
        ASSERT_TRUE( GUCEF_NULL != carousel->GetSlideWidget( 3 ) && GUCEF_NULL != carousel->GetSlideWidget( 4 ) && 2 == model.Created( 4 ) );

        // back to the heavy one: made again
        ASSERT_TRUE( carousel->JumpToSlide( 2 ) );
        ASSERT_TRUE( 2 == model.Created( 2 ) && carousel->IsSlideShown( 2 ) && carousel->GetSlideWidget( 2 )->IsVisible() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: only the slide that is on screen is updated, the slides that wait are not" )
    try
    {
        CCarouselScene scene( 4, false, true );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        scene.Start();
        g_updates.clear();

        scene.Step( 500 );
        ASSERT_TRUE( 5 == g_updates[ "Slide0" ] && 0 == g_updates[ "Slide1" ] && 0 == g_updates[ "Slide3" ] );
        ASSERT_TRUE( GUCEF_NULL != carousel->GetSlideWidget( 1 ) && GUCEF_NULL != carousel->GetSlideWidget( 3 ) );

        // during the move both slides are on screen; afterwards only the new one
        ASSERT_TRUE( carousel->SetActiveSlide( 1 ) );
        scene.Step( 500 );
        ASSERT_TRUE( g_updates[ "Slide0" ] > 5 && g_updates[ "Slide1" ] > 0 );
        const UInt32 slideZero = g_updates[ "Slide0" ];
        const UInt32 slideOne = g_updates[ "Slide1" ];
        scene.Step( 500 );
        ASSERT_TRUE( slideZero == g_updates[ "Slide0" ] && slideOne + 5 == g_updates[ "Slide1" ] && 0 == g_updates[ "Slide2" ] );
        ASSERT_TRUE( GUCEF_NULL != carousel->GetSlideWidget( 0 ) && GUCEF_NULL != carousel->GetSlideWidget( 2 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: the slides change while it runs: more, fewer, none, another model; the widgets are released to the model and made again" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        scene.Start();
        CTestCarouselModel& model = scene.model;
        CEventRecorder changed( carousel, GUI::CCarousel::SlideChangedEvent );
        ASSERT_TRUE( carousel->JumpToSlide( 3 ) );
        const UInt32 made = carousel->GetMadeSlideCount();
        ASSERT_TRUE( made >= 2 && 1 == changed.count );

        // more slides: everything is made again, the active slide stays
        model.count = 7;
        model.Changed();
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() && 7 == carousel->GetSlideCount() && 1 == changed.count && made == carousel->GetMadeSlideCount() );
        ASSERT_TRUE( 2 == model.Created( 3 ) && 1 == model.Released( 3 ) );
        ASSERT_TRUE( GUI::CRect( 164 - 16, 286, 8, 8 ) == carousel->GetDotRect( 0 ) && 6 == carousel->GetDotAt( 164 - 16 + 6 * 16 + 4, 290 ) );

        // fewer than the active index: the last one is active, said so
        model.count = 2;
        model.Changed();
        ASSERT_TRUE( 1 == carousel->GetActiveSlide() && 2 == carousel->GetSlideCount() && 2 == changed.count && 1 == carousel->GetIntProperty( "ActiveSlide" ) );
        ASSERT_TRUE( GUCEF_NULL != carousel->GetSlideWidget( 1 ) && GUCEF_NULL == carousel->GetSlideWidget( 3 ) );

        // none
        model.count = 0;
        model.Changed();
        ASSERT_TRUE( -1 == carousel->GetActiveSlide() && 0 == carousel->GetMadeSlideCount() && !carousel->AreArrowsShown() && !carousel->AreDotsShown() && !carousel->Next() );
        const UInt32 created = model.Created( 0 );
        model.count = 3;
        model.Changed();
        ASSERT_TRUE( 0 == carousel->GetActiveSlide() && 3 == carousel->GetSlideCount() && model.Created( 0 ) == created + 1 );
        scene.context->FlushChanges();
        ASSERT_TRUE( GUI::CRect( 60, 10, 320, 280 ) == carousel->GetSlideWidget( 0 )->GetRect() );

        // another model: the widgets go back to the one that made them
        CTestCarouselModel other( 2 );
        const UInt32 releasedBefore = model.Released( 0 ) + model.Released( 1 ) + model.Released( 2 );
        carousel->SetModel( &other );
        ASSERT_TRUE( releasedBefore < model.Released( 0 ) + model.Released( 1 ) + model.Released( 2 ) && 2 == carousel->GetSlideCount() && 1 == other.Created( 0 ) );
        carousel->SetModel( GUCEF_NULL );
        ASSERT_TRUE( 0 == carousel->GetSlideCount() && 0 == carousel->GetMadeSlideCount() && -1 == carousel->GetActiveSlide() && 1 == other.Released( 0 ) );
        // a model that goes before the carousel is taken away first: nothing is called on it any more
        model.Changed();
        ASSERT_TRUE( 0 == carousel->GetSlideCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: with a Peek the neighbours show in the margins, away from the slide by the gap; the ActiveSlide property sets the slide, a value that is no slide is put back" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        carousel->SetIntProperty( "Peek", 40 );
        carousel->SetIntProperty( "SlideGap", 10 );
        scene.Start();

        // 320 less 40 on both sides: slides of 240, 250 apart; the neighbours show in the margins
        ASSERT_TRUE( GUI::CRect( 80, 0, 240, 280 ) == carousel->GetSlideRect( 0 ) );
        ASSERT_TRUE( carousel->IsSlideShown( 0 ) && carousel->IsSlideShown( 1 ) && carousel->IsSlideShown( 4 ) && !carousel->IsSlideShown( 2 ) && !carousel->IsSlideShown( 3 ) );
        ASSERT_TRUE( carousel->GetSlideWidget( 1 )->IsVisible() && carousel->GetSlideWidget( 4 )->IsVisible() );
        ASSERT_TRUE( GUI::CRect( 60 + 40, 10, 240, 280 ) == carousel->GetSlideWidget( 0 )->GetRect() );
        ASSERT_TRUE( 100 + 250 == carousel->GetSlideWidget( 1 )->GetRect().left && 100 - 250 == carousel->GetSlideWidget( 4 )->GetRect().left );

        // a gap that is as wide as the margin leaves the neighbours out
        carousel->SetIntProperty( "SlideGap", 40 );
        ASSERT_TRUE( !carousel->IsSlideShown( 1 ) && !carousel->IsSlideShown( 4 ) && carousel->IsSlideShown( 0 ) );
        carousel->SetIntProperty( "SlideGap", 8 );
        carousel->SetIntProperty( "Peek", 0 );
        ASSERT_TRUE( !carousel->IsSlideShown( 1 ) && !carousel->IsSlideShown( 4 ) && GUI::CRect( 40, 0, 320, 280 ) == carousel->GetSlideRect( 0 ) );

        // the property
        CEventRecorder changed( carousel, GUI::CCarousel::SlideChangedEvent );
        CEventRecorder valueChanged( carousel, GUI::CWidget::ValueChangedEvent );
        ASSERT_TRUE( carousel->SetIntProperty( "ActiveSlide", 3 ) );
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() && 1 == changed.count && 0 == valueChanged.count );
        ASSERT_TRUE( carousel->SetIntProperty( "ActiveSlide", 9 ) );
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() && 3 == carousel->GetIntProperty( "ActiveSlide" ) && 1 == changed.count );
        ASSERT_TRUE( carousel->SetIntProperty( "ActiveSlide", -2 ) );
        ASSERT_TRUE( 3 == carousel->GetActiveSlide() && 3 == carousel->GetIntProperty( "ActiveSlide" ) );
        scene.Step( 500 );
        ASSERT_TRUE( Near( 3.0f, carousel->GetPosition(), 0.0001f ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Carousel: drawn with the slide, the arrows, the dots with the active one lit; the slides move and are cut off at the viewport" )
    try
    {
        CCarouselScene scene( 5 );
        ASSERT_TRUE( GUCEF_NULL != scene.carousel );
        GUI::CCarousel* carousel = scene.carousel;
        scene.Start();
        scene.context->RenderFrame( 16 );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() && 640 == pixels->GetWidthInPixels() );

        // slide 0 is red; the arrows are where they are said to be; the first dot is lit, the second is not
        ASSERT_TRUE( IsColour( PixelAt( pixels, 220, 150 ), 200, 0, 0 ) && IsColour( PixelAt( pixels, 62, 12 ), 200, 0, 0 ) && !IsColour( PixelAt( pixels, 58, 150 ), 200, 0, 0 ) );
        ASSERT_TRUE( CountColour( pixels, GUI::CRect( 20, 10, 40, 280 ), 220, 224, 234 ) > 8 && CountColour( pixels, GUI::CRect( 420 - 40, 10, 40, 280 ), 220, 224, 234 ) > 8 );
        ASSERT_TRUE( IsColour( PixelAt( pixels, 20 + 168, 10 + 290 ), 255, 255, 255 ) && IsColour( PixelAt( pixels, 20 + 184, 10 + 290 ), 120, 126, 142 ) );

        // halfway: red on the left, green on the right, nothing of either over the arrows
        ASSERT_TRUE( carousel->SetActiveSlide( 1 ) );
        scene.Step( 200 );
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() );
        ASSERT_TRUE( IsColour( PixelAt( pixels, 100, 150 ), 200, 0, 0 ) && IsColour( PixelAt( pixels, 370, 150 ), 0, 200, 0 ) );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 20, 10, 40, 280 ), 200, 0, 0 ) && 0 == CountColour( pixels, GUI::CRect( 380, 10, 40, 280 ), 0, 200, 0 ) );

        // arrived: green, the second dot is lit
        scene.Step( 400 );
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() );
        ASSERT_TRUE( IsColour( PixelAt( pixels, 220, 150 ), 0, 200, 0 ) && IsColour( PixelAt( pixels, 20 + 184, 10 + 290 ), 255, 255, 255 ) && IsColour( PixelAt( pixels, 20 + 168, 10 + 290 ), 120, 126, 142 ) );

        // hidden arrows are not drawn
        carousel->SetBoolProperty( "ShowArrows", false );
        scene.context->RenderFrame( 16 );
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 380, 10, 40, 280 ), 220, 224, 234 ) && IsColour( PixelAt( pixels, 30, 150 ), 0, 200, 0 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry().UnregisterType( "CarouselTestCounter" );
}

/*-------------------------------------------------------------------------*/
