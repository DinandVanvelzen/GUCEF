/*
 *  gucefGUI_TestApp: Tests of the diagram canvas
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestAssetFormSupport.h"

#include "gucefVECTORGFX_CBoardChangeOutcome.h"

#include "gucefVECTORGFX_CBoardCommands.h"

#include "gucefVECTORGFX_CBoardPictureRenderer.h"

#include "gucefVECTORGFX_CSceneId.h"

#include "gucefVECTORGFX_CSceneProperties.h"

#include "gucefVECTORGFX_CDrawing.h"

#include "gucefGUI_TestDiagramCanvas.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

using namespace GUCEF;
using namespace GUCEF::VECTORGFX;

CDiagramRig::CDiagramRig( void )
    : document()
    , context()
    , board( GUCEF_NULL )
    , gui( GUCEF_NULL )
    , canvas( GUCEF_NULL )
    , first( 0 )
    , second( 0 )
    , third( 0 )
    , fourth( 0 )
    , fifth( 0 )
    , row( 0 )
    , toSecond( 0 )
    , toThird( 0 )
{
    // the font first: the sizes of the elements come from it
    if ( LoadFreeTypeFontPlugin() )
    {
        GUI::CGuiGlobal::Instance()->MountData();
        context.SetFont( GUI::CDiagramCanvas::GetDefaultFont() );
    }
    context.SetDocument( &document );
    context.GetElementTypes().RegisterBuiltIns();

    CBoardPortType flow;
    flow.SetId( "flow" );
    flow.SetColour( "#60b0f0" );
    flow.SetIsOrdered( true );
    context.GetPortTypes().Register( flow );

    CScenePropertyDescriptor title;
    title.SetName( CSceneProperties::Name );
    title.SetDisplayName( "Name" );
    title.SetType( SCENEVALUETYPE_TEXT );
    title.SetChangesSize( true );
    CScenePropertyDescriptor level;
    level.SetName( "level" );
    level.SetDisplayName( "Level" );
    level.SetType( SCENEVALUETYPE_NUMBER );
    level.SetMaximum( 10.0 );
    level.SetDefaultValue( CSceneValue::FromNumber( 1.0 ) );

    CBoardElementType step;
    step.SetId( "step" );
    step.SetName( "Step" );
    step.SetCategory( "Work" );
    step.GetKeywords().push_back( "action" );
    step.SetColour( "#4078c0" );
    step.SetTitleProperty( CSceneProperties::Name );
    step.SetIsNode( true );
    step.GetProperties().Add( title );
    step.GetProperties().Add( level );
    CBoardPort in;
    in.SetId( "in" );
    in.SetName( "In" );
    in.SetDirection( BOARDDIRECTION_INPUT );
    in.SetTypeId( "flow" );
    in.SetCapacity( 1 );
    step.GetPorts().push_back( in );
    CBoardPort out( in );
    out.SetId( "out" );
    out.SetName( "Out" );
    out.SetDirection( BOARDDIRECTION_OUTPUT );
    out.SetCapacity( 0 );
    step.GetPorts().push_back( out );
    CBoardZone zone;
    zone.SetId( "checks" );
    zone.SetName( "Checks" );
    zone.GetAcceptsTypes().push_back( "check" );
    step.GetZones().push_back( zone );
    context.GetElementTypes().Register( step );

    CBoardElementType check;
    check.SetId( "check" );
    check.SetName( "Check" );
    check.SetCategory( "Rows" );
    check.SetTitleProperty( CSceneProperties::Name );
    check.SetIsAttachment( true );
    check.GetProperties().Add( title );
    context.GetElementTypes().Register( check );

    board = GUCEF_NEW CBoardController( context );
    board->RegisterBuiltInTools();
}

/*-------------------------------------------------------------------------*/

CDiagramRig::~CDiagramRig()
{
    if ( GUCEF_NULL != canvas )
        canvas->SetBoard( GUCEF_NULL );
    GUCEF_DELETE board;
}

/*-------------------------------------------------------------------------*/

UInt64
CDiagramRig::Add( const char* typeId, Float64 x, Float64 y, const char* title )
{
    CBoardPlace place;
    place.SetKind( BOARDPLACEKIND_EMPTY );
    place.SetX( x );
    place.SetY( y );
    CSceneOperation batch;
    UInt64 id = 0;
    if ( !CBoardCommands::MakeCreate( *board, typeId, place, id, batch ) )
        return 0;
    CSceneElement& element = batch.GetOperations().front().GetElements()[ 0 ];
    const CBoardElementType* type = context.GetElementTypes().Find( typeId );
    element.SetProperty( type->GetTitleProperty(), CSceneValue::FromText( title ) );
    CORE::CString reason;
    return board->ApplyFromApplication( batch, reason ) ? id : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDiagramRig::AddRow( UInt64 nodeId, const char* title )
{
    CSceneElement element( document.MakeElementId(), "check" );
    element.SetProperty( CSceneProperties::Parent, CSceneValue::FromText( CSceneId::ToText( nodeId ) ) );
    element.SetProperty( CSceneProperties::Order, CSceneValue::FromText( document.MakeOrderAtEnd( nodeId ) ) );
    element.SetProperty( CSceneProperties::Zone, CSceneValue::FromText( "checks" ) );
    element.SetProperty( CSceneProperties::Name, CSceneValue::FromText( title ) );
    CORE::CString reason;
    return board->ApplyFromApplication( CSceneOperation::MakeCreate( element ), reason ) ? element.GetId() : 0;
}

/*-------------------------------------------------------------------------*/

UInt64
CDiagramRig::Connect( UInt64 sourceId, UInt64 targetId, const char* routeStyle )
{
    CSceneOperation batch;
    if ( !CBoardCommands::MakeConnect( *board, CBoardConnectorEnd::AtPort( sourceId, "out" ), CBoardConnectorEnd::AtPort( targetId, "in" ), batch ) )
        return 0;
    CSceneElement& element = batch.GetOperations().front().GetElements()[ 0 ];
    if ( 0 != routeStyle[ 0 ] )
        element.SetProperty( CSceneProperties::RouteStyle, CSceneValue::FromText( routeStyle ) );
    CORE::CString reason;
    return board->ApplyFromApplication( batch, reason ) ? element.GetId() : 0;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramRig::Set( UInt64 id, const CORE::CString& property, const CSceneValue& value )
{
    CORE::CString reason;
    return board->ApplyFromApplication( CSceneOperation::MakeSet( id, property, value ), reason );
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::AddSample( void )
{
    const UInt64 frame = Add( "frame", 260.0, 30.0, "Second stage" );
    Set( frame, CSceneProperties::Size, CSceneValue::FromPair( 200.0, 240.0 ) );
    first = Add( "step", 40.0, 120.0, "Collect" );
    second = Add( "step", 290.0, 70.0, "Sort" );
    third = Add( "step", 290.0, 200.0, "Count" );
    fourth = Add( "step", 500.0, 60.0, "Write" );
    fifth = Add( "step", 500.0, 180.0, "Send" );
    row = AddRow( second, "By name" );
    AddRow( second, "By size" );
    toSecond = Connect( first, second );
    toThird = Connect( first, third, "curve" );
    Connect( second, fourth, "straight" );
    Connect( second, fifth );
    Add( "note", 40.0, 300.0, "A note with a longer text on two lines" );
    const UInt64 ellipse = Add( CBoardElementType::ShapeEllipse.C_String(), 260.0, 320.0, "Ellipse" );
    Set( ellipse, CSceneProperties::Size, CSceneValue::FromPair( 120.0, 70.0 ) );
    const UInt64 diamond = Add( CBoardElementType::ShapeDiamond.C_String(), 440.0, 320.0, "Which?" );
    Set( diamond, CSceneProperties::Size, CSceneValue::FromPair( 120.0, 80.0 ) );
}

/*-------------------------------------------------------------------------*/

bool
CDiagramRig::ShowCanvas( GUI::CGUIContext* guiContext )
{
    gui = guiContext;
    if ( GUCEF_NULL == gui || context.GetFont().IsNULL() )
        return false;
    GUI::CWidget* screen = GUITEST::MakeScreen( gui );
    canvas = GUI::CWidget::As< GUI::CDiagramCanvas >( gui->CreateWidget( "DiagramCanvas", "Canvas", screen ) );
    if ( GUCEF_NULL == canvas )
        return false;
    canvas->SetProperty( "Size", "1,0 1,0" );
    canvas->SetBoard( board );
    gui->SetFocus( canvas );
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::Frames( UInt32 count )
{
    for ( UInt32 i=0; i<count; ++i )
        gui->RenderFrame( 16 );
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::GetPixel( UInt64 id, Float64 partX, Float64 partY, Int32& x, Int32& y ) const
{
    CSceneRect bounds;
    board->GetMeasure().GetBounds( context, id, bounds );
    Float64 viewX = 0.0;
    Float64 viewY = 0.0;
    board->GetView().GetViewport().ToView( bounds.GetX() + bounds.GetWidth() * partX, bounds.GetY() + bounds.GetHeight() * partY, viewX, viewY );
    x = canvas->GetRect().left + (Int32) viewX;
    y = canvas->GetRect().top + (Int32) viewY;
}

/*-------------------------------------------------------------------------*/

bool
CDiagramRig::GetPortPixel( UInt64 id, const char* portId, Int32& x, Int32& y ) const
{
    CVector2D position;
    EBoardSide side = BOARDSIDE_AUTO;
    if ( !board->GetMeasure().GetPortPosition( context, CBoardConnectorEnd::AtPort( id, portId ), position, side ) )
        return false;
    Float64 viewX = 0.0;
    Float64 viewY = 0.0;
    board->GetView().GetViewport().ToView( position.x, position.y, viewX, viewY );
    x = canvas->GetRect().left + (Int32) viewX;
    y = canvas->GetRect().top + (Int32) viewY;
    return true;
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::Click( Int32 x, Int32 y )
{
    gui->RenderFrame( 600 );   // past the time of a double click
    GUITEST::ClickAt( gui, x, y );
    gui->RenderFrame( 16 );
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::ClickOn( UInt64 id )
{
    Int32 x = 0;
    Int32 y = 0;
    GetPixel( id, 0.5, 0.2, x, y );
    Click( x, y );
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::Drag( Int32 fromX, Int32 fromY, Int32 toX, Int32 toY, UInt32 modifiers )
{
    const INPUT::KeyCode key = 0 != ( modifiers & INPUT::KEYMOD_SHIFT ) ? INPUT::KEYCODE_LSHIFT : ( 0 != ( modifiers & INPUT::KEYMOD_ALT ) ? INPUT::KEYCODE_LMENU : INPUT::KEYCODE_LCONTROL );
    gui->RenderFrame( 600 );
    if ( 0 != modifiers )
        gui->InjectKey( key, true, modifiers );
    gui->InjectMouseMove( fromX, fromY );
    gui->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
    for ( Int32 i=1; i<=4; ++i )
    {
        gui->InjectMouseMove( fromX + ( toX - fromX ) * i / 4, fromY + ( toY - fromY ) * i / 4 );
        gui->RenderFrame( 16 );
    }
    gui->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
    if ( 0 != modifiers )
        gui->InjectKey( key, false, 0 );
    gui->RenderFrame( 16 );
}

/*-------------------------------------------------------------------------*/

void
CDiagramRig::Key( INPUT::KeyCode key, UInt32 modifiers )
{
    GUITEST::PressKey( gui, key, modifiers );
    gui->RenderFrame( 16 );
}

/*-------------------------------------------------------------------------*/

CORE::CString
CDiagramRig::GetText( UInt64 id, const CORE::CString& property ) const
{
    const CSceneElement* element = document.FindElement( id );
    const CSceneValue* value = GUCEF_NULL != element ? element->FindProperty( property ) : GUCEF_NULL;
    return GUCEF_NULL != value ? value->ToText() : CORE::CString();
}

/*-------------------------------------------------------------------------*/

bool
CDiagramRig::HasPosition( UInt64 id, Float64 x, Float64 y ) const
{
    Float64 elementX = 0.0;
    Float64 elementY = 0.0;
    return document.GetAbsolutePosition( id, elementX, elementY ) && elementX == x && elementY == y;
}

/*-------------------------------------------------------------------------*/

UInt32
CDiagramRig::CountOf( const char* typeId ) const
{
    GUCEF::vector< UInt64 > ids;
    document.GetElementIds( ids );
    UInt32 count = 0;
    for ( size_t i=0; i<ids.size(); ++i )
        count += document.FindElement( ids[ i ] )->GetTypeId() == typeId ? 1 : 0;
    return count;
}

/*-------------------------------------------------------------------------*/

namespace {

const UInt8*
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    return static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( y * (Int32) pixels->GetWidthInPixels() + x ) * (Int32) pixels->GetSizeOfPixelInBytes();
}

/*-------------------------------------------------------------------------*/

/** The canvas with the sample, for the comparison of the drivers */
class CDiagramCanvasScene : public GUITEST::CFormScene
{
    public:

    CDiagramCanvasScene( void ) : GUITEST::CFormScene(), rig() {}

    CDiagramRig rig;
};

GUITEST::CFormScene*
BuildCanvasScene( GUI::CGUIContext* context )
{
    CDiagramCanvasScene* scene = GUCEF_NEW CDiagramCanvasScene();
    scene->rig.AddSample();
    if ( scene->rig.ShowCanvas( context ) )
    {
        scene->rig.board->GetView().GetSelection().Set( scene->rig.fourth );
        return scene;
    }
    GUCEF_DELETE scene;
    return GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

/** The milliseconds of a frame, on average */
Float64
TimeFrames( GUI::CGUIContext* context, UInt32 count )
{
    const CORE::CTimestamp start = CORE::CTimestamp::NowUTCTime();
    for ( UInt32 i=0; i<count; ++i )
        context->RenderFrame( 16 );
    return (Float64) ( CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch() - start.ToMillisecondsSinceEpoch() ) / count;
}

/*-------------------------------------------------------------------------*/

/** The times of the first picture, a frame while the view moves, one after a zoom, one while an element is dragged, and an idle one */
void
TimeBoard( CDiagramRig& rig, UInt64 dragged, const char* name )
{
    const CORE::CTimestamp start = CORE::CTimestamp::NowUTCTime();
    UInt32 frames = 0;
    do
    {
        rig.Frames( 1 );
        ++frames;
    }
    while ( rig.canvas->HasPendingDrawings() && frames < 500 );
    const Float64 firstTime = (Float64) ( CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch() - start.ToMillisecondsSinceEpoch() );
    ASSERT_FALSE( rig.canvas->HasPendingDrawings() );

    CSceneViewport& viewport = rig.board->GetView().GetViewport();
    CORE::CTimestamp from = CORE::CTimestamp::NowUTCTime();
    for ( UInt32 i=0; i<20; ++i )
    {
        viewport.PanByPixels( i % 2 ? 3.0 : -3.0, 0.0 );
        rig.Frames( 1 );
    }
    const Float64 panTime = (Float64) ( CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch() - from.ToMillisecondsSinceEpoch() ) / 20.0;

    from = CORE::CTimestamp::NowUTCTime();
    viewport.ZoomAround( 320.0, 240.0, 2 );
    UInt32 zoomFrames = 0;
    do
    {
        rig.Frames( 1 );
        ++zoomFrames;
    }
    while ( rig.canvas->HasPendingDrawings() && zoomFrames < 500 );
    const Float64 zoomTime = (Float64) ( CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch() - from.ToMillisecondsSinceEpoch() );

    from = CORE::CTimestamp::NowUTCTime();
    for ( UInt32 i=0; i<20; ++i )
    {
        TBoardOffsetMap offsets;
        offsets[ dragged ] = CVector2D( i * 2.0, 0.0 );
        rig.board->SetPreviewOffsets( offsets );
        rig.Frames( 1 );
    }
    const Float64 dragTime = (Float64) ( CORE::CTimestamp::NowUTCTime().ToMillisecondsSinceEpoch() - from.ToMillisecondsSinceEpoch() ) / 20.0;
    rig.board->ClearPreview();
    rig.Frames( 3 );
    const UInt32 paints = rig.canvas->GetPaintCount();
    const Float64 idleTime = TimeFrames( rig.gui, 20 );
    ASSERT_TRUE( rig.canvas->GetPaintCount() == paints );
    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Diagram canvas, " << name << ": first picture " << firstTime << " ms in " << frames << " frames, a frame while panning " << panTime << " ms, a zoom " << zoomTime << " ms in " << zoomFrames
            << " frames, a frame while dragging " << dragTime << " ms, an idle frame " << idleTime << " ms" );
    ASSERT_TRUE( firstTime < 60000.0 && panTime < 2000.0 && dragTime < 2000.0 );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiDiagramCanvasTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.DiagramCanvas" );

    GUCEF_TESTFW_TESTCASE( "Diagram canvas: The board is drawn, and nothing is drawn again while nothing changes" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        rig.Frames( 5 );
        ASSERT_FALSE( rig.canvas->HasPendingDrawings() );
        const UInt32 paints = rig.canvas->GetPaintCount();
        const UInt32 overlays = rig.canvas->GetOverlayPaintCount();
        const UInt64 revision = rig.board->GetRevision();
        const UInt64 surface = rig.canvas->GetRevision();
        rig.Frames( 50 );
        ASSERT_TRUE( paints > 0 && rig.canvas->GetPaintCount() == paints && rig.canvas->GetOverlayPaintCount() == overlays );
        ASSERT_TRUE( rig.board->GetRevision() == revision && rig.canvas->GetRevision() == surface );

        // a change of one element is one picture
        ASSERT_TRUE( rig.Set( rig.first, CSceneProperties::Name, CSceneValue::FromText( "Gather" ) ) );
        rig.Frames( 5 );
        ASSERT_TRUE( rig.canvas->GetPaintCount() == paints + 1 );

        // the pointer over the canvas without a button changes nothing
        const UInt32 before = rig.canvas->GetPaintCount();
        for ( Int32 x=100; x<200; x+=10 )
        {
            rig.gui->InjectMouseMove( x, 400 );
            rig.Frames( 1 );
        }
        ASSERT_TRUE( rig.canvas->GetPaintCount() == before );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram canvas: The picture is the one of the exporter" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        rig.canvas->SetGridVisible( false );
        rig.Frames( 5 );
        IMAGE::TPixelMapPtr shown;
        ASSERT_TRUE( rig.gui->CaptureFrame( shown ) && !shown.IsNULL() );
        IMAGE::CImage picture;
        ASSERT_TRUE( CBoardPictureRenderer::Render( *rig.board, rig.board->GetView().GetViewport().GetVisibleRect(), 640, 480, rig.canvas->GetDrawingOptions(), picture ) );
        IMAGE::TPixelMapPtr expected = picture.GetPixelMap();
        ASSERT_TRUE( !expected.IsNULL() && 640 == expected->GetWidthInPixels() );
        UInt32 different = 0;
        UInt32 notBackground = 0;
        for ( UInt32 y=0; y<480; ++y )
        {
            for ( UInt32 x=0; x<640; ++x )
            {
                const UInt8* a = PixelAt( shown, (Int32) x, (Int32) y );
                const UInt8* b = PixelAt( expected, (Int32) x, (Int32) y );
                const UInt8* corner = PixelAt( expected, 0, 0 );
                bool isDifferent = false;
                bool isDrawn = false;
                for ( int c=0; c<3; ++c )
                {
                    isDifferent = isDifferent || abs( (Int32) a[ c ] - (Int32) b[ c ] ) > 70;
                    isDrawn = isDrawn || abs( (Int32) b[ c ] - (Int32) corner[ c ] ) > 8;
                }
                different += isDifferent ? 1 : 0;
                notBackground += isDrawn ? 1 : 0;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Diagram canvas: " << different << " of " << notBackground << " drawn pixels differ from the exported picture" );
        ASSERT_TRUE( notBackground > 40000 );
        ASSERT_TRUE( different < notBackground / 50 );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    RunFormRenderTests( "diagram canvas", &BuildCanvasScene, 60 );

    GUCEF_TESTFW_TESTCASE( "Diagram canvas: The wheel zooms around the pointer, the middle button pans, and fit shows everything" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        rig.Frames();
        CSceneViewport& viewport = rig.board->GetView().GetViewport();
        ASSERT_TRUE( 640 == viewport.GetViewWidth() && 480 == viewport.GetViewHeight() && 1.0 == viewport.GetZoom() );
        rig.gui->InjectMouseMove( 200, 100 );
        rig.gui->InjectMouseWheel( 2 );
        rig.Frames( 1 );
        Float64 x = 0.0;
        Float64 y = 0.0;
        viewport.ToScene( 200.0, 100.0, x, y );
        ASSERT_TRUE( viewport.GetZoom() > 1.0 && fabs( x - 200.0 ) < 0.001 && fabs( y - 100.0 ) < 0.001 );
        rig.gui->InjectMouseWheel( -2 );
        ASSERT_TRUE( fabs( viewport.GetZoom() - 1.0 ) < 0.001 );

        rig.gui->InjectMouseButton( GUI::MOUSEBUTTON_MIDDLE, true );
        rig.gui->InjectMouseMove( 260, 130 );
        rig.gui->InjectMouseButton( GUI::MOUSEBUTTON_MIDDLE, false );
        ASSERT_TRUE( fabs( viewport.GetOriginX() + 60.0 ) < 0.001 && fabs( viewport.GetOriginY() + 30.0 ) < 0.001 );

        // the space key as a middle button; the canvas has the focus
        rig.gui->InjectKey( INPUT::KEYCODE_SPACE, true, 0 );
        rig.gui->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, true );
        rig.gui->InjectMouseMove( 200, 100 );
        rig.gui->InjectMouseButton( GUI::MOUSEBUTTON_LEFT, false );
        rig.gui->InjectKey( INPUT::KEYCODE_SPACE, false, 0 );
        ASSERT_TRUE( fabs( viewport.GetOriginX() ) < 0.001 && fabs( viewport.GetOriginY() ) < 0.001 );

        viewport.SetOrigin( 5000.0, 5000.0 );
        ASSERT_TRUE( rig.canvas->RunAction( "fitAll" ) );
        CSceneRect bounds;
        ASSERT_TRUE( rig.board->GetContentBounds( false, bounds ) );
        const CSceneRect visible = viewport.GetVisibleRect();
        ASSERT_TRUE( visible.GetX() <= bounds.GetX() && visible.GetY() <= bounds.GetY() && visible.GetX() + visible.GetWidth() >= bounds.GetX() + bounds.GetWidth() && visible.GetY() + visible.GetHeight() >= bounds.GetY() + bounds.GetHeight() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram canvas: Panning makes no mesh, and one changed row makes one drawing" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        CDiagramRig rig;
        rig.AddSample();
        ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
        rig.Frames( 5 );
        const UInt64 routes = rig.board->GetRoutes().GetComputedCount();
        const UInt32 made = rig.canvas->GetMadeDrawingCount();
        rig.board->GetView().GetViewport().PanByPixels( 20.0, 10.0 );
        rig.Frames( 3 );
        ASSERT_TRUE( rig.canvas->GetMadeDrawingCount() == made && rig.board->GetRoutes().GetComputedCount() == routes );
        ASSERT_TRUE( rig.Set( rig.row, CSceneProperties::Name, CSceneValue::FromText( "By date" ) ) );
        rig.Frames( 3 );
        ASSERT_TRUE( rig.canvas->GetMadeDrawingCount() == made + 1 );

        // a dragged element takes its own connections along and no others
        TBoardOffsetMap offsets;
        offsets[ rig.fourth ] = CVector2D( 10.0, 20.0 );
        rig.board->SetPreviewOffsets( offsets );
        rig.Frames( 1 );
        const UInt64 afterDrag = rig.board->GetRoutes().GetComputedCount();
        ASSERT_TRUE( afterDrag <= routes + 5 );
        rig.board->ClearPreview();
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram canvas: 2,000 free elements, and 1,000 nodes with 3 rows and their connections" )
    try
    {
        {
            GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
            CDiagramRig rig;
            const CORE::CString typeIds[] = { CBoardElementType::ShapeRectangle, CBoardElementType::ShapeRounded, CBoardElementType::ShapeEllipse, CBoardElementType::Note };
            UInt64 last = 0;
            for ( UInt32 i=0; i<2000; ++i )
                last = rig.Add( typeIds[ i % 4 ].C_String(), ( i % 50 ) * 180.0, ( i / 50 ) * 130.0, "Element" );
            ASSERT_TRUE( 0 != last && !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
            rig.Frames( 1 );
            rig.canvas->FitAll();
            TimeBoard( rig, last, "2,000 free elements, all in view" );
        }
        {
            GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
            CDiagramRig rig;
            GUCEF::vector< UInt64 > nodes;
            for ( UInt32 i=0; i<1000; ++i )
            {
                nodes.push_back( rig.Add( "step", ( i % 40 ) * 220.0, ( i / 40 ) * 160.0, "Node" ) );
                rig.AddRow( nodes[ i ], "One" );
                rig.AddRow( nodes[ i ], "Two" );
                rig.AddRow( nodes[ i ], "Three" );
                if ( i > 0 )
                    rig.Connect( nodes[ ( i - 1 ) / 3 ], nodes[ i ] );
            }
            ASSERT_TRUE( 999 == rig.CountOf( CBoardElementType::Connector.C_String() ) );
            ASSERT_TRUE( !contextPtr.IsNULL() && rig.ShowCanvas( contextPtr->AsGUIContext() ) );
            rig.Frames( 1 );
            rig.canvas->FitAll();
            TimeBoard( rig, nodes[ 0 ], "1,000 nodes with 3 rows and 999 connections, all in view" );
        }
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( "Diagram canvas: A private drawing leaves the other widgets as they are, and the budget of the meshes can be set" )
    try
    {
        GUI::TGuiContextPtr contextPtr = GUITEST::CreateFormContext();
        ASSERT_TRUE( !contextPtr.IsNULL() );
        GUI::CGUIContext* gui = contextPtr->AsGUIContext();
        TDrawingNoLockPtr drawing( GUCEF_NEW CDrawing() );
        const UInt32 revision = gui->GetVectorRevision();
        ASSERT_TRUE( gui->RegisterVectorDrawing( "private", drawing, true ) );
        ASSERT_TRUE( gui->GetVectorRevision() == revision );
        ASSERT_TRUE( gui->UnregisterVectorDrawing( "private", true ) && gui->GetVectorRevision() == revision );
        ASSERT_TRUE( gui->RegisterVectorDrawing( "shared", drawing ) );
        ASSERT_TRUE( gui->GetVectorRevision() != revision );
        gui->SetVectorMeshBudget( 123456 );
        ASSERT_TRUE( 123456 == gui->GetVectorMeshBudget() );
    }
    catch( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/
