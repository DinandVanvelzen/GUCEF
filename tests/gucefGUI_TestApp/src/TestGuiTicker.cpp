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

/** Items in a list; the model tells when they changed */
class CTestTickerModel : public GUI::CITickerModel
{
    public:

    GUCEF::vector< GUI::CTickerItem > items;

    CTestTickerModel( void ) : GUI::CITickerModel(), items() {}

    virtual UInt32 GetItemCount( void ) const GUCEF_VIRTUAL_OVERRIDE { return (UInt32) items.size(); }

    virtual bool GetItem( UInt32 index, GUI::CTickerItem& item ) const GUCEF_VIRTUAL_OVERRIDE
    {
        if ( index >= (UInt32) items.size() )
            return false;
        item = items[ index ];
        return true;
    }

    void Add( const char* text )
    {
        items.push_back( GUI::CTickerItem( text ) );
    }

    void Changed( void ) { NotifyObservers( ItemsChangedEvent ); }
};

/**
 *  A ticker of 200 x 20 at (10, 10) with 2 pixels of padding: a room of 196 x 16 at (2, 2). The items are 24, 36 and 12 pixels wide
 *  (4, 6 and 2 glyphs of 6 pixels), 10 apart: the strip is 92 long and comes round after 102
 */
class CTickerScene
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUI::CWidget* screen;
    GUI::CTicker* ticker;
    CTestTickerModel model;

    CTickerScene( void )
        : contextPtr( CreateFormContext() ), context( GUCEF_NULL ), screen( GUCEF_NULL ), ticker( GUCEF_NULL ), model()
    {
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        screen = MakeScreen( context );
        ticker = static_cast< GUI::CTicker* >( context->CreateWidget( "Ticker", "Strip", screen ) );
        ticker->SetProperty( "Position", "0,10 0,10" );
        ticker->SetProperty( "Size", "0,200 0,20" );
        model.Add( "AAAA" );
        model.Add( "BBBBBB" );
        model.Add( "CC" );
        ticker->SetIntProperty( "Spacing", 10 );
        ticker->SetModel( &model );
        context->FlushChanges();
    }

    ~CTickerScene()
    {
        if ( GUCEF_NULL != ticker )
            ticker->SetModel( GUCEF_NULL );
    }

    void Step( UInt32 totalInMs, UInt32 stepInMs = 100 )
    {
        for ( UInt32 passed=0; passed<totalInMs; passed+=stepInMs )
            context->RenderFrame( stepInMs );
    }

    /** The left of the placed item with an index (the first one that is on screen), -1 when it is not there */
    Int32 LeftOf( UInt32 index ) const
    {
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        for ( UInt32 i=0; i<(UInt32) placed.size(); ++i )
            if ( placed[ i ].GetIndex() == index )
                return placed[ i ].GetRect().left;
        return -100000;
    }

    /** The top of the placed item with an index (the first one that is on screen) */
    Int32 TopOf( UInt32 index ) const
    {
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        for ( UInt32 i=0; i<(UInt32) placed.size(); ++i )
            if ( placed[ i ].GetIndex() == index )
                return placed[ i ].GetRect().top;
        return -100000;
    }

    UInt32 Count( void ) const
    {
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        return (UInt32) placed.size();
    }
};

bool
Near( Float32 a, Float32 b, Float32 tolerance = 0.01f )
{
    return a - b < tolerance && b - a < tolerance;
}

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

UInt32
CountColour( const IMAGE::TPixelMapPtr& pixels, const GUI::CRect& rect, const GUI::CColour& colour )
{
    UInt32 count = 0;
    for ( Int32 y=rect.top; y<rect.Bottom(); ++y )
        for ( Int32 x=rect.left; x<rect.Right(); ++x )
        {
            const GUI::CColour pixel = PixelAt( pixels, x, y );
            if ( pixel.r == colour.r && pixel.g == colour.g && pixel.b == colour.b )
                ++count;
        }
    return count;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiTickerTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Ticker" );

    GUCEF_TESTFW_TESTCASE( "TickerItem: the text, bold, icon, colour and link; copy, assignment and comparison" )
    try
    {
        GUI::CTickerItem item( "ACME 12.5" );
        ASSERT_TRUE( "ACME 12.5" == item.GetText() && !item.IsBold() && item.GetIcon().IsNULLOrEmpty() && !item.HasColour() && !item.HasLink() );
        item.SetBold( true );
        item.SetIcon( "stock.up" );
        item.SetColour( GUI::CColour( 0, 200, 0, 255 ) );
        item.SetLink( "news.acme" );
        ASSERT_TRUE( item.IsBold() && "stock.up" == item.GetIcon() && item.HasColour() && GUI::CColour( 0, 200, 0, 255 ) == item.GetColour() && item.HasLink() && "news.acme" == item.GetLink() );
        GUI::CTickerItem copy( item );
        ASSERT_TRUE( copy == item && !( copy != item ) );
        GUI::CTickerItem assigned;
        ASSERT_TRUE( assigned != item );
        assigned = item;
        assigned = assigned;
        ASSERT_TRUE( assigned == item );
        copy.ClearColour();
        ASSERT_TRUE( copy != item && !copy.HasColour() && item.HasColour() );
        copy.SetColour( GUI::CColour( 1, 2, 3, 255 ) );
        ASSERT_TRUE( copy != item );
        copy.SetColour( GUI::CColour( 0, 200, 0, 255 ) );
        ASSERT_TRUE( copy == item );
        item.SetText( "other" );
        ASSERT_TRUE( copy != item );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ticker: a registered widget type with its properties; the room of the items, where they are at the start and after some motion" )
    try
    {
        GUI::CWidgetTypeRegistry& registry = GUI::CGuiGlobal::Instance()->GetWidgetTypeRegistry();
        const char* const properties[] = { "Direction", "Speed", "PauseOnHover", "Loop", "Spacing", "ReducedMotion", "Paused", "ScrollStep", "Font", "BoldFont", "TextColour", "LinkColour", "HoverColour", "Padding", "HoverIndex", "Clip" };
        for ( UInt32 i=0; i<sizeof( properties ) / sizeof( properties[ 0 ] ); ++i )
            ASSERT_TRUE( GUCEF_NULL != registry.FindProperty( "Ticker", properties[ i ] ) );

        CTickerScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.ticker );
        GUI::CTicker* ticker = scene.ticker;
        ASSERT_TRUE( "Ticker" == ticker->GetType() && "Left" == ticker->GetProperty( "Direction" ) && 60.0f == ticker->GetFloatProperty( "Speed" ) );
        ASSERT_TRUE( ticker->GetBoolProperty( "Loop" ) && ticker->GetBoolProperty( "PauseOnHover" ) && !ticker->IsVertical() && !ticker->IsMotionReduced() );
        ASSERT_TRUE( 3 == ticker->GetItemCount() && 92 == ticker->GetStripLength() && 102 == ticker->GetCycleLength() && 196 == ticker->GetViewportLength() );
        ASSERT_TRUE( GUI::CRect( 2, 2, 196, 16 ) == ticker->GetViewportRect() && Near( 0.0f, ticker->GetOffset() ) && !ticker->IsFinished() && !ticker->IsPaused() );

        GUI::CTickerItem item;
        ASSERT_TRUE( ticker->GetItem( 1, item ) && "BBBBBB" == item.GetText() && !ticker->GetItem( 3, item ) );

        // the strip, then the same again behind it: A, B, C, A, B, C; the third copy starts past the room
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        ASSERT_TRUE( 6 == placed.size() );
        if ( 6 == placed.size() )
        {
            ASSERT_TRUE( 0 == placed[ 0 ].GetIndex() && GUI::CRect( 2, 5, 24, 9 ) == placed[ 0 ].GetRect() && placed[ 0 ].GetIconRect().IsEmpty() && GUI::CRect( 2, 5, 24, 9 ) == placed[ 0 ].GetTextRect() );
            ASSERT_TRUE( 1 == placed[ 1 ].GetIndex() && 36 == placed[ 1 ].GetRect().left && 36 == placed[ 1 ].GetRect().width && 2 == placed[ 2 ].GetIndex() && 82 == placed[ 2 ].GetRect().left );
            ASSERT_TRUE( 0 == placed[ 3 ].GetIndex() && 104 == placed[ 3 ].GetRect().left && 2 == placed[ 5 ].GetIndex() && 184 == placed[ 5 ].GetRect().left );
        }

        // time: 60 pixels a second, with the clock of the test; at the end of the strip and its gap it comes round
        scene.Step( 1000 );
        ASSERT_TRUE( Near( 60.0f, ticker->GetOffset() ) );
        ASSERT_TRUE( scene.LeftOf( 0 ) == 2 - 60 + 102 && scene.LeftOf( 1 ) == 36 - 60 );
        scene.Step( 500 );
        ASSERT_TRUE( Near( 90.0f, ticker->GetOffset() ) );
        scene.Step( 500 );
        ASSERT_TRUE( Near( 18.0f, ticker->GetOffset() ) );
        ASSERT_TRUE( scene.LeftOf( 0 ) == 2 - 18 && scene.LeftOf( 2 ) == 82 - 18 );

        // the speed is a property; none is not moving
        ticker->SetFloatProperty( "Speed", 120.0f );
        ticker->SetOffset( 0.0f );
        scene.Step( 300 );
        ASSERT_TRUE( Near( 36.0f, ticker->GetOffset() ) );
        ticker->SetFloatProperty( "Speed", 0.0f );
        scene.Step( 1000 );
        ASSERT_TRUE( Near( 36.0f, ticker->GetOffset() ) );

        // an offset is wrapped to the cycle
        ticker->SetOffset( 250.0f );
        ASSERT_TRUE( Near( 46.0f, ticker->GetOffset() ) );
        ticker->SetOffset( -2.0f );
        ASSERT_TRUE( Near( 100.0f, ticker->GetOffset() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ticker: it stands still while the pointer is on it, while paused or hidden, with reduced motion and for a frame that was not drawn" )
    try
    {
        CTickerScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.ticker );
        GUI::CTicker* ticker = scene.ticker;
        scene.Step( 500 );
        ASSERT_TRUE( Near( 30.0f, ticker->GetOffset() ) );

        // the pointer on it
        scene.context->InjectMouseMove( 50, 20 );
        scene.Step( 100 );
        ASSERT_TRUE( ticker->IsPaused() );
        const Float32 held = ticker->GetOffset();
        scene.Step( 2000 );
        ASSERT_TRUE( Near( held, ticker->GetOffset() ) );
        scene.context->InjectMouseMove( 400, 300 );
        scene.Step( 100 );
        ASSERT_TRUE( !ticker->IsPaused() && ticker->GetOffset() > held );

        // not pausing on hover
        ticker->SetBoolProperty( "PauseOnHover", false );
        scene.context->InjectMouseMove( 50, 20 );
        scene.Step( 100 );
        const Float32 moving = ticker->GetOffset();
        scene.Step( 100 );
        ASSERT_TRUE( !ticker->IsPaused() && ticker->GetOffset() > moving );
        scene.context->InjectMouseMove( 400, 300 );

        // paused by the application, hidden
        ticker->SetBoolProperty( "Paused", true );
        const Float32 stopped = ticker->GetOffset();
        scene.Step( 1000 );
        ASSERT_TRUE( ticker->IsPaused() && Near( stopped, ticker->GetOffset() ) );
        ticker->SetBoolProperty( "Paused", false );
        ticker->SetVisibility( false );
        scene.Step( 1000 );
        ASSERT_TRUE( ticker->IsPaused() && Near( stopped, ticker->GetOffset() ) );
        ticker->SetVisibility( true );
        scene.Step( 100 );
        ASSERT_TRUE( !ticker->IsPaused() && ticker->GetOffset() > stopped );

        // a frame of five seconds is a window that was not drawn
        const Float32 before = ticker->GetOffset();
        scene.context->RenderFrame( 5000 );
        ASSERT_TRUE( Near( before, ticker->GetOffset() ) );
        scene.Step( 100 );
        ASSERT_TRUE( ticker->GetOffset() > before );

        // reduced motion: it stands where it is, and the wheel moves it
        ticker->SetBoolProperty( "ReducedMotion", true );
        ticker->SetOffset( 0.0f );
        scene.Step( 1000 );
        ASSERT_TRUE( ticker->IsPaused() && ticker->IsMotionReduced() && Near( 0.0f, ticker->GetOffset() ) && 2 == scene.LeftOf( 0 ) );
        scene.context->InjectMouseMove( 50, 20 );
        scene.context->InjectMouseWheel( -1 );
        ASSERT_TRUE( Near( 48.0f, ticker->GetOffset() ) );
        scene.context->InjectMouseWheel( 2 );
        ASSERT_TRUE( Near( 54.0f, ticker->GetOffset() ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ticker: without Loop the strip comes in from the far edge, goes through once and is done; Right moves it the other way; Up and Down in a column" )
    try
    {
        CTickerScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.ticker );
        GUI::CTicker* ticker = scene.ticker;
        ticker->SetBoolProperty( "Loop", false );

        // at the start the strip is past the right edge
        ASSERT_TRUE( 0 == scene.Count() && !ticker->IsFinished() );
        scene.Step( 1000 );
        ASSERT_TRUE( 2 == scene.Count() && 2 + 196 - 60 == scene.LeftOf( 0 ) && 2 + 196 - 60 + 34 == scene.LeftOf( 1 ) && -100000 == scene.LeftOf( 2 ) );
        scene.Step( 2000 );
        ASSERT_TRUE( 3 == scene.Count() && !ticker->IsFinished() );

        // 196 + 92 pixels in all: 4.8 seconds
        scene.Step( 3000 );
        ASSERT_TRUE( ticker->IsFinished() && ticker->IsPaused() && 0 == scene.Count() && Near( 288.0f, ticker->GetOffset() ) );
        scene.Step( 1000 );
        ASSERT_TRUE( Near( 288.0f, ticker->GetOffset() ) );
        ticker->SetOffset( 0.0f );
        ASSERT_TRUE( !ticker->IsFinished() );

        // to the right: the strip comes in from the left edge
        ticker->SetProperty( "Direction", "Right" );
        ASSERT_TRUE( "Right" == ticker->GetProperty( "Direction" ) && 0 == scene.Count() );
        ticker->SetOffset( 30.0f );
        ASSERT_TRUE( 2 == scene.Count() && 2 + ( -92 + 30 + 80 ) == scene.LeftOf( 2 ) );
        ticker->SetOffset( 288.0f );
        ASSERT_TRUE( ticker->IsFinished() && 0 == scene.Count() );

        // with Loop to the right: the first item starts at the left edge and moves right, the end of the strip before it
        ticker->SetBoolProperty( "Loop", true );
        ticker->SetOffset( 0.0f );
        ASSERT_TRUE( 2 == scene.LeftOf( 0 ) );
        ticker->SetOffset( 30.0f );
        ASSERT_TRUE( 2 + 30 == scene.LeftOf( 0 ) && 2 + 30 + 34 == scene.LeftOf( 1 ) );
        // C of the strip before it comes in from the left edge
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        bool cBefore = false;
        for ( UInt32 i=0; i<(UInt32) placed.size(); ++i )
            if ( 2 == placed[ i ].GetIndex() && placed[ i ].GetRect().left == 2 + ( 30 - 102 + 80 ) )
                cBefore = true;
        ASSERT_TRUE( cBefore );

        // a column: the items are a line high, 10 apart; the strip is 47 long and comes round after 57
        ticker->SetProperty( "Direction", "Up" );
        ticker->SetProperty( "Size", "0,200 0,40" );
        scene.context->FlushChanges();
        ASSERT_TRUE( ticker->IsVertical() && 47 == ticker->GetStripLength() && 57 == ticker->GetCycleLength() && 36 == ticker->GetViewportLength() );
        ticker->SetOffset( 0.0f );
        GUI::CTicker::TPlacedItemVector column;
        ticker->GetPlacedItems( column );
        ASSERT_TRUE( 2 == column.size() );
        if ( 2 == column.size() )
        {
            ASSERT_TRUE( 0 == column[ 0 ].GetIndex() && GUI::CRect( 2, 2, 196, 9 ) == column[ 0 ].GetRect() );
            ASSERT_TRUE( 1 == column[ 1 ].GetIndex() && 2 + 19 == column[ 1 ].GetRect().top );
        }
        scene.Step( 500 );
        ASSERT_TRUE( Near( 30.0f, ticker->GetOffset() ) && 2 + 8 == scene.TopOf( 2 ) && 2 + 27 == scene.TopOf( 0 ) && -100000 == scene.TopOf( 1 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
    GUCEF_TESTFW_TESTCASE( "Ticker: the items are read again when the model says so and the strip keeps its place; an icon, a bold text, a colour and a link of an item" )
    try
    {
        CTickerScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.ticker );
        GUI::CTicker* ticker = scene.ticker;
        ticker->SetOffset( 90.0f );
        ASSERT_TRUE( 3 == ticker->GetItemCount() && 102 == ticker->GetCycleLength() );

        // a shorter strip: the offset is wrapped to the new cycle; nothing else moves
        scene.model.items.clear();
        scene.model.Add( "ZZZZZZZZ" );
        scene.model.Changed();
        ASSERT_TRUE( 1 == ticker->GetItemCount() && 48 == ticker->GetStripLength() && 58 == ticker->GetCycleLength() && Near( 32.0f, ticker->GetOffset() ) );
        scene.Step( 100 );
        ASSERT_TRUE( Near( 38.0f, ticker->GetOffset() ) );

        // an item with an icon (a line high and 4 pixels away from the text), bold without a bold font (a pixel wider), a colour and a link
        GUI::CTickerItem rich( "AB" );
        rich.SetBold( true );
        rich.SetIcon( "stock.up" );
        rich.SetColour( GUI::CColour( 200, 0, 0, 255 ) );
        rich.SetLink( "news.ab" );
        scene.model.items.clear();
        scene.model.items.push_back( rich );
        scene.model.Changed();
        ticker->SetOffset( 0.0f );
        ASSERT_TRUE( 1 == ticker->GetItemCount() && 9 + 4 + 12 + 1 == ticker->GetStripLength() );
        GUI::CTickerItem copy;
        ASSERT_TRUE( ticker->GetItem( 0, copy ) && copy == rich );
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        ASSERT_TRUE( !placed.empty() );
        if ( !placed.empty() )
            ASSERT_TRUE( GUI::CRect( 2, 5, 26, 9 ) == placed[ 0 ].GetRect() && GUI::CRect( 2, 5, 9, 9 ) == placed[ 0 ].GetIconRect() && GUI::CRect( 15, 5, 13, 9 ) == placed[ 0 ].GetTextRect() );

        // with a bold font of its own the text is as wide as its glyphs
        scene.context->RegisterFont( "TestBold", MakeTestFont( 6, 9 ) );
        ticker->SetProperty( "BoldFont", "TestBold" );
        ASSERT_TRUE( 9 + 4 + 12 == ticker->GetStripLength() );

        // no model: no items
        ticker->SetModel( GUCEF_NULL );
        ASSERT_TRUE( 0 == ticker->GetItemCount() && 0 == ticker->GetStripLength() && 0 == scene.Count() && !ticker->IsFinished() );
        ticker->SetBoolProperty( "Loop", false );
        ASSERT_FALSE( ticker->IsFinished() );
        scene.Step( 1000 );
        ticker->SetModel( &scene.model );
        ASSERT_TRUE( 1 == ticker->GetItemCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ticker: a click on an item activates it, with its link raising LinkActivatedEvent; the pointer on an item marks it" )
    try
    {
        CTickerScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.ticker );
        GUI::CTicker* ticker = scene.ticker;
        scene.model.items[ 0 ].SetLink( "go.a" );
        scene.model.Changed();
        ticker->SetBoolProperty( "Paused", true );
        ticker->SetOffset( 0.0f );
        CEventRecorder items( ticker, GUI::CWidget::ItemActivatedEvent );
        CEventRecorder links( ticker, GUI::CTicker::LinkActivatedEvent );

        // A is at (2, 5) of the ticker, 24 x 9: in the context at (12, 15)
        ASSERT_TRUE( 0 == ticker->GetItemAt( 5, 8 ) && 1 == ticker->GetItemAt( 2 + 40, 8 ) && -1 == ticker->GetItemAt( 2 + 28, 8 ) && -1 == ticker->GetItemAt( 2 + 5, 1 ) && -1 == ticker->GetItemAt( 150, 40 ) );
        scene.context->InjectMouseMove( 24, 19 );
        ASSERT_TRUE( 0 == ticker->GetIntProperty( "HoverIndex" ) );
        ClickAt( scene.context, 24, 19 );
        ASSERT_TRUE( 1 == items.count && 1 == links.count );
        ASSERT_TRUE( 0 == items.Last< GUI::CItemEventData >()->index && "AAAA" == items.Last< GUI::CItemEventData >()->item );
        ASSERT_TRUE( "go.a" == links.Last< GUI::CTicker::TLinkActivatedEventData >()->GetData() );

        // an item without a link: activated, no link
        ClickAt( scene.context, 10 + 2 + 50, 19 );
        ASSERT_TRUE( 2 == items.count && 1 == links.count && 1 == items.Last< GUI::CItemEventData >()->index && 1 == ticker->GetIntProperty( "HoverIndex" ) );

        // between two items, and off the ticker
        ClickAt( scene.context, 10 + 2 + 28, 19 );
        ASSERT_TRUE( 2 == items.count && -1 == ticker->GetIntProperty( "HoverIndex" ) );
        scene.context->InjectMouseMove( 400, 300 );
        ASSERT_TRUE( -1 == ticker->GetIntProperty( "HoverIndex" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Ticker: drawn with the icons and the text in the colour of the items, the colour of a link and of the one under the pointer, and cut off at its edge" )
    try
    {
        CTickerScene scene;
        ASSERT_TRUE( GUCEF_NULL != scene.ticker );
        GUI::CTicker* ticker = scene.ticker;
        ticker->SetProperty( "BackgroundColour", "0,0,0,255" );
        ticker->SetProperty( "TextColour", "255,255,255,255" );
        ticker->SetProperty( "LinkColour", "10,200,250,255" );
        ticker->SetProperty( "HoverColour", "250,200,10,255" );
        ticker->SetBoolProperty( "Paused", true );
        ASSERT_TRUE( scene.context->RegisterImage( "icon.test", MakeSolidImage( 9, 9, 0, 255, 0, 255 ) ) );
        scene.model.items[ 0 ].SetColour( GUI::CColour( 200, 0, 0, 255 ) );
        scene.model.items[ 2 ].SetLink( "go.c" );
        scene.model.items[ 1 ].SetIcon( "icon.test" );
        scene.model.Changed();
        ticker->SetOffset( 0.0f );
        scene.context->RenderFrame( 16 );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() && 640 == pixels->GetWidthInPixels() );

        // A in its own colour, B behind its icon in the text colour, C as a link
        GUI::CTicker::TPlacedItemVector placed;
        ticker->GetPlacedItems( placed );
        ASSERT_TRUE( placed.size() >= 3 );
        GUI::CRect a, b, c, icon;
        if ( placed.size() >= 3 )
        {
            a = placed[ 0 ].GetTextRect();
            b = placed[ 1 ].GetTextRect();
            c = placed[ 2 ].GetTextRect();
            icon = placed[ 1 ].GetIconRect();
        }
        ASSERT_TRUE( 24 == a.width && 9 == icon.width && 9 == icon.height && icon.Right() + 4 == b.left );
        ASSERT_TRUE( 24 * 9 == (Int32) CountColour( pixels, GUI::CRect( 10 + a.left, 10 + a.top, a.width, a.height ), GUI::CColour( 200, 0, 0, 255 ) ) );
        ASSERT_TRUE( 6 * 9 * 6 == (Int32) CountColour( pixels, GUI::CRect( 10 + b.left, 10 + b.top, b.width, b.height ), GUI::CColour( 255, 255, 255, 255 ) ) );
        ASSERT_TRUE( 2 * 6 * 9 == (Int32) CountColour( pixels, GUI::CRect( 10 + c.left, 10 + c.top, c.width, c.height ), GUI::CColour( 10, 200, 250, 255 ) ) );
        ASSERT_TRUE( 81 == CountColour( pixels, GUI::CRect( 10 + icon.left, 10 + icon.top, icon.width, icon.height ), GUI::CColour( 0, 255, 0, 255 ) ) );

        // the pointer on the link: its hover colour
        scene.context->InjectMouseMove( 10 + c.left + 3, 10 + c.top + 3 );
        scene.context->RenderFrame( 16 );
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() );
        ASSERT_TRUE( 2 * 6 * 9 == (Int32) CountColour( pixels, GUI::CRect( 10 + c.left, 10 + c.top, c.width, c.height ), GUI::CColour( 250, 200, 10, 255 ) ) );
        scene.context->InjectMouseMove( 400, 300 );

        // nothing outside the room of the ticker: the next copy of the strip starts at 102 and the ticker ends at 200
        const GUI::CColour outside = PixelAt( pixels, 10 + 200 + 3, 10 + 8 );
        ASSERT_TRUE( 34 == outside.r && 36 == outside.g && 44 == outside.b );
        ticker->SetOffset( 90.0f );
        scene.context->RenderFrame( 16 );
        ASSERT_TRUE( scene.context->CaptureFrame( pixels ) && !pixels.IsNULL() );
        ASSERT_TRUE( 0 == CountColour( pixels, GUI::CRect( 10 + 200, 10, 30, 20 ), GUI::CColour( 255, 255, 255, 255 ) ) && 0 == CountColour( pixels, GUI::CRect( 0, 10, 10, 20 ), GUI::CColour( 200, 0, 0, 255 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
