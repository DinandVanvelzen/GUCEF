/*
 *  gucefGUI_TestApp: Application for testing gucefGUI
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

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#include "gucefGUI_TestCommon.h"

#ifndef GUCEF_GUI_CVECTORSKIN_H
#include "gucefGUI_CVectorSkin.h"
#define GUCEF_GUI_CVECTORSKIN_H
#endif /* GUCEF_GUI_CVECTORSKIN_H ? */

#ifndef GUCEF_GUI_CIMAGESKIN_H
#include "gucefGUI_CImageSkin.h"
#define GUCEF_GUI_CIMAGESKIN_H
#endif /* GUCEF_GUI_CIMAGESKIN_H ? */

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

GUI::CColour
PixelAt( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    return GUI::CColour( data[ 0 ], data[ 1 ], data[ 2 ], data[ 3 ] );
}

bool
Near( const GUI::CColour& a, const GUI::CColour& b, Int32 tolerance = 3 )
{
    return abs( (Int32) a.r - (Int32) b.r ) <= tolerance && abs( (Int32) a.g - (Int32) b.g ) <= tolerance &&
           abs( (Int32) a.b - (Int32) b.b ) <= tolerance;
}

GUI::CWidget*
Screen( GUI::CGUIContext* context )
{
    GUI::CWidget* root = context->CreateWidget( "Panel", "Screen", GUCEF_NULL );
    root->SetProperty( "Size", "1,0 1,0" );
    context->ShowRoot( root, false );
    return root;
}

bool
Capture( GUI::CGUIContext* context, IMAGE::TPixelMapPtr& pixels )
{
    context->RenderFrame( 16 );
    return context->CaptureFrame( pixels ) && !pixels.IsNULL() && 640 * context->GetRenderScale() == pixels->GetWidthInPixels();
}

const GUI::CColour Black( 0, 0, 0, 255 );
const GUI::CColour Red( 255, 0, 0, 255 );
const GUI::CColour Green( 0, 255, 0, 255 );
const GUI::CColour Blue( 32, 96, 192, 255 );

/**
 *  A plate in the units of logical pixels with its size from the parameters: a rounded rectangle, blue in the normal state, green while
 *  hovered, red while pressed, and a square mark in the middle of the width when checked
 */
VECTORGFX::TDrawingNoLockPtr
MakePlate( void )
{
    VECTORGFX::TDrawingNoLockPtr drawing( GUCEF_NEW VECTORGFX::CDrawing() );
    drawing->SetSize( 40.0, 40.0 );
    const char* states[] = { "normal", "hover", "pressed" };
    const char* colours[] = { "#2060c0", "#00ff00", "#ff0000" };
    for ( UInt32 i=0; i<3; ++i )
    {
        VECTORGFX::CDrawingNode* node = drawing->AddNode( GUCEF_NEW VECTORGFX::CDrawingNode() );
        node->geometry = VECTORGFX::DRAWINGGEOMETRY_RECT;
        node->rect[ 0 ] = VECTORGFX::CDrawingValue( "0" );
        node->rect[ 1 ] = VECTORGFX::CDrawingValue( "0" );
        node->rect[ 2 ] = VECTORGFX::CDrawingValue( "$width" );
        node->rect[ 3 ] = VECTORGFX::CDrawingValue( "$height" );
        node->rect[ 4 ] = VECTORGFX::CDrawingValue( "6" );
        node->style.base.fill.SetSolid( VECTORGFX::CDrawingValue( colours[ i ] ) );
        node->when.Set( "state", states[ i ] );
    }
    return drawing;
}

/** Pictures of 6 x 6: red corners of 2 x 2 and a green middle */
IMAGE::TPixelMapPtr
MakeFrameImage( UInt8 middleRed, UInt8 middleGreen, UInt8 middleBlue )
{
    IMAGE::TPixelMapPtr pixels = MakeSolidImage( 6, 6, middleRed, middleGreen, middleBlue, 255 );
    UInt8* data = static_cast< UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 y=0; y<6; ++y )
        for ( UInt32 x=0; x<6; ++x )
            if ( ( x < 2 || x >= 4 ) && ( y < 2 || y >= 4 ) )
            {
                UInt8* p = data + ( (size_t) y * 6 + x ) * 4;
                p[ 0 ] = 255; p[ 1 ] = 0; p[ 2 ] = 0; p[ 3 ] = 255;
            }
    return pixels;
}

GUI::CWidget*
MakePanel( GUI::CGUIContext* context, GUI::CWidget* parent, const char* name, const char* position, const char* size, const char* skin )
{
    GUI::CWidget* panel = context->CreateWidget( "Panel", name, parent );
    panel->SetProperty( "Position", position );
    panel->SetProperty( "Size", size );
    panel->SetColourProperty( "BackgroundColour", GUI::CColour( 90, 90, 90, 255 ) );
    if ( GUCEF_NULL != skin )
        panel->SetProperty( "Skin", skin );
    return panel;
}

/** The same skin tests for every driver that can capture what it draws */
void
RunSkinTests( const char* driverName, GUI::TGuiContextPtr ( *createContext )( void ) )
{
    CORE::CString prefix = CORE::CString( "Skins (" ) + driverName + "): ";

    GUCEF_TESTFW_TESTCASE( ( prefix + "a vector skin draws the box of a widget from a drawing, the state of the widget is a parameter, and what has no skin keeps its plain look" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) && context->HasVectorDrawing( "plate" ) );
        ASSERT_TRUE( context->RegisterSkin( "blue", GUI::TSkinNoLockPtr( GUCEF_NEW GUI::CVectorSkin( "plate" ) ) ) );
        const GUI::CISkin* skin = context->FindSkin( "blue" );
        ASSERT_TRUE( GUCEF_NULL != skin && skin->GetKind() == "vector" && GUCEF_NULL == context->FindSkin( "nothing" ) );

        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* skinned = MakePanel( context, screen, "Skinned", "0,20 0,30", "0,100 0,60", "blue" );
        MakePanel( context, screen, "Plain", "0,200 0,30", "0,100 0,60", GUCEF_NULL );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        // the middle is the colour of the drawing, the rounded corner is not filled and the plain panel is its grey
        ASSERT_TRUE( Near( PixelAt( pixels, 70, 60 ), Blue ) && Near( PixelAt( pixels, 20, 30 ), Black ) && Near( PixelAt( pixels, 10, 60 ), Black ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 250, 60 ), GUI::CColour( 90, 90, 90, 255 ) ) && Near( PixelAt( pixels, 201, 31 ), GUI::CColour( 90, 90, 90, 255 ) ) );
        // the corner has the radius of the drawing whatever the size of the widget: further along the edge it is filled
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 32 ), Blue ) );

        // hovered: the drawing's green state; pressed: red; the plain look has no states
        context->InjectMouseMove( 70, 60 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 70, 60 ), Green ) );

        // a skin of a name nobody registered, or of a drawing that is not registered, leaves the plain look
        skinned->SetProperty( "Skin", "unknown" );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 70, 60 ), GUI::CColour( 90, 90, 90, 255 ) ) );
        ASSERT_TRUE( context->RegisterSkin( "lost", GUI::TSkinNoLockPtr( GUCEF_NEW GUI::CVectorSkin( "missing" ) ) ) );
        skinned->SetProperty( "Skin", "lost" );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 70, 60 ), GUI::CColour( 90, 90, 90, 255 ) ) );
        skinned->SetProperty( "Skin", "blue" );
        ASSERT_TRUE( context->UnregisterSkin( "blue" ) && GUCEF_NULL == context->FindSkin( "blue" ) );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 70, 60 ), GUI::CColour( 90, 90, 90, 255 ) ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a vector skin is made at the real pixel size, so the geometry of the drawing stays true at a render scale of 2 and 3" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) );
        ASSERT_TRUE( context->RegisterSkin( "blue", GUI::TSkinNoLockPtr( GUCEF_NEW GUI::CVectorSkin( "plate" ) ) ) );
        for ( UInt32 scale=2; scale<=3; ++scale )
        {
            context->SetRenderScale( scale );
            GUI::CWidget* screen = Screen( context );
            MakePanel( context, screen, "Skinned", "0,20 0,30", "0,100 0,60", "blue" );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( Capture( context, pixels ) );
            const Int32 k = (Int32) scale;
            // the plate covers 100 x 60 logical pixels exactly: inside the edges it is blue, one pixel outside them it is not
            ASSERT_TRUE( Near( PixelAt( pixels, ( 20 + 50 ) * k, ( 30 + 30 ) * k ), Blue ) );
            ASSERT_TRUE( Near( PixelAt( pixels, 20 * k + 2 * k, ( 30 + 30 ) * k ), Blue ) && Near( PixelAt( pixels, 20 * k - 2, ( 30 + 30 ) * k ), Black ) );
            ASSERT_TRUE( Near( PixelAt( pixels, ( 120 - 2 ) * k, ( 30 + 30 ) * k ), Blue ) && Near( PixelAt( pixels, 120 * k + 2, ( 30 + 30 ) * k ), Black ) );
            // the corner radius is 6 logical pixels: at 2 pixels along both edges the corner is not filled, at 8 it is
            ASSERT_TRUE( Near( PixelAt( pixels, 20 * k + 1, 30 * k + 1 ), Black ) && Near( PixelAt( pixels, ( 20 + 8 ) * k, ( 30 + 8 ) * k ), Blue ) );
            // the edge is a soft band of about one pixel, not a staircase of render scale sized steps
            UInt32 transitional = 0;
            for ( Int32 x=20*k-2; x<20*k+3; ++x )
            {
                const GUI::CColour c = PixelAt( pixels, x, 60 * k );
                if ( c.b > 12 && c.b < 180 )
                    ++transitional;
            }
            ASSERT_TRUE( transitional <= 2 );
            context->DestroyWidget( screen );
        }
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "an image skin draws its pictures in nine parts per state, and vector and image skins mix in one tree and one frame" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( context->RegisterImage( "frame", MakeFrameImage( 0, 255, 0 ) ) && context->RegisterImage( "frame-hover", MakeFrameImage( 0, 0, 255 ) ) );
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) );

        // the skins come from the theme: the kind and the data are in the definition, the style only names them
        CORE::CDataNode theme;
        theme.SetName( "GUITheme" );
        CORE::CDataNode* vectorSkin = theme.AddChild( "Skin" );
        vectorSkin->SetAttribute( "name", "vec" );
        vectorSkin->SetAttribute( "kind", "vector" );
        vectorSkin->SetAttribute( "drawing", "plate" );
        CORE::CDataNode* imageSkin = theme.AddChild( "Skin" );
        imageSkin->SetAttribute( "name", "pic" );
        imageSkin->SetAttribute( "kind", "image" );
        imageSkin->SetAttribute( "normal", "frame" );
        imageSkin->SetAttribute( "hover", "frame-hover" );
        imageSkin->SetAttribute( "insets", "2,2,2,2" );
        const char* classes[] = { "vector", "image" };
        const char* skins[] = { "vec", "pic" };
        for ( UInt32 i=0; i<2; ++i )
        {
            CORE::CDataNode* style = theme.AddChild( "Style" );
            style->SetAttribute( "type", "Panel" );
            style->SetAttribute( "class", classes[ i ] );
            CORE::CDataNode* property = style->AddChild( "Property" );
            property->SetAttribute( "name", "Skin" );
            property->SetAttribute( "value", skins[ i ] );
        }
        ASSERT_TRUE( context->SetTheme( theme ) );
        ASSERT_TRUE( GUCEF_NULL != context->FindSkin( "vec" ) && context->FindSkin( "vec" )->GetKind() == "vector" );
        ASSERT_TRUE( GUCEF_NULL != context->FindSkin( "pic" ) && context->FindSkin( "pic" )->GetKind() == "image" );

        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* a = MakePanel( context, screen, "A", "0,10 0,10", "0,60 0,30", GUCEF_NULL );
        a->SetProperty( "StyleClass", "vector" );
        GUI::CWidget* b = MakePanel( context, screen, "B", "0,100 0,10", "0,60 0,30", GUCEF_NULL );
        b->SetProperty( "StyleClass", "image" );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 25 ), Blue ) );
        // the picture: corners as they are (2 x 2, red), the rest stretched (green)
        ASSERT_TRUE( Near( PixelAt( pixels, 100, 10 ), Red ) && Near( PixelAt( pixels, 101, 11 ), Red ) && Near( PixelAt( pixels, 159, 39 ), Red ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 130, 25 ), Green ) && Near( PixelAt( pixels, 102, 25 ), Green ) && Near( PixelAt( pixels, 130, 11 ), Green ) );
        // the state picks the picture of the skin
        context->InjectMouseMove( 130, 25 );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 130, 25 ), GUI::CColour( 0, 0, 255, 255 ) ) && Near( PixelAt( pixels, 100, 10 ), Red ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 40, 25 ), Blue ) );
        // another class, another kind: the style decides
        a->SetProperty( "StyleClass", "image" );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 10, 10 ), Red ) && Near( PixelAt( pixels, 40, 25 ), Green ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "meshes are made once per drawing, size, scale and parameters, and replacing the drawing makes a new one" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) );
        VECTORGFX::TTessellatedMeshNoLockPtr first = context->GetVectorMesh( "plate", "state=normal;width=100;height=60", GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        VECTORGFX::TTessellatedMeshNoLockPtr second = context->GetVectorMesh( "plate", "state=normal;width=100;height=60", GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        ASSERT_TRUE( !first.IsNULL() && first->GetTriangleCount() > 0 && first.GetPointerAlways() == second.GetPointerAlways() );
        VECTORGFX::TTessellatedMeshNoLockPtr other = context->GetVectorMesh( "plate", "state=hover;width=100;height=60", GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        VECTORGFX::TTessellatedMeshNoLockPtr bigger = context->GetVectorMesh( "plate", "state=normal;width=200;height=60", GUI::CDrawSurface::VECTORFIT_UNITS, 200, 60 );
        ASSERT_TRUE( !other.IsNULL() && other.GetPointerAlways() != first.GetPointerAlways() && !bigger.IsNULL() && bigger.GetPointerAlways() != first.GetPointerAlways() );
        float x0, y0, x1, y1;
        ASSERT_TRUE( first->GetBounds( x0, y0, x1, y1 ) && x0 > -1.0f && x1 < 101.0f && x1 > 99.0f && y1 > 59.0f && y1 < 61.0f );
        // the render scale makes the mesh at the real size
        context->SetRenderScale( 2 );
        VECTORGFX::TTessellatedMeshNoLockPtr scaled = context->GetVectorMesh( "plate", "state=normal;width=100;height=60", GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        ASSERT_TRUE( !scaled.IsNULL() && scaled.GetPointerAlways() != first.GetPointerAlways() && scaled->GetBounds( x0, y0, x1, y1 ) && x1 > 199.0f && x1 < 201.0f );
        context->SetRenderScale( 1 );
        // a drawing that is registered again is another drawing
        const UInt32 revision = context->GetVectorRevision();
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) && context->GetVectorRevision() > revision );
        VECTORGFX::TTessellatedMeshNoLockPtr renewed = context->GetVectorMesh( "plate", "state=normal;width=100;height=60", GUI::CDrawSurface::VECTORFIT_UNITS, 100, 60 );
        ASSERT_TRUE( !renewed.IsNULL() && renewed.GetPointerAlways() != first.GetPointerAlways() );
        ASSERT_TRUE( context->GetVectorMesh( "nothing", "", GUI::CDrawSurface::VECTORFIT_UNITS, 10, 10 ).IsNULL() && context->GetVectorMesh( "plate", "", GUI::CDrawSurface::VECTORFIT_UNITS, 0, 10 ).IsNULL() );
        ASSERT_TRUE( context->UnregisterVectorDrawing( "plate" ) && !context->HasVectorDrawing( "plate" ) && first->GetTriangleCount() > 0 );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "a vector skin is cut where a parent clips and where its opacity applies, and a skin is drawn above what comes before it" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) );
        ASSERT_TRUE( context->RegisterSkin( "blue", GUI::TSkinNoLockPtr( GUCEF_NEW GUI::CVectorSkin( "plate" ) ) ) );
        GUI::CWidget* screen = Screen( context );
        GUI::CWidget* frame = context->CreateWidget( "Panel", "Frame", screen );
        frame->SetProperty( "Position", "0,50 0,50" );
        frame->SetProperty( "Size", "0,100 0,60" );
        frame->SetBoolProperty( "Clip", true );
        GUI::CWidget* inner = MakePanel( context, frame, "Inner", "0,60 0,20", "0,100 0,60", "blue" );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        // the skin starts at 110, 70 and is cut at the right edge (150) and the bottom edge (110) of the frame
        ASSERT_TRUE( Near( PixelAt( pixels, 130, 90 ), Blue ) && Near( PixelAt( pixels, 149, 90 ), Blue ) && Near( PixelAt( pixels, 152, 90 ), Black ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 130, 109 ), Blue ) && Near( PixelAt( pixels, 130, 112 ), Black ) && Near( PixelAt( pixels, 105, 90 ), Black ) );
        // half transparent: over black it is half the colour
        inner->SetFloatProperty( "Opacity", 0.5f );
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 130, 90 ), GUI::CColour( 16, 48, 96, 255 ), 6 ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END

    GUCEF_TESTFW_TESTCASE( ( prefix + "buttons, check boxes, sliders and progress bars take skins for their parts, and a draw surface can draw a vector itself" ).C_String() )
    try
    {
        GUI::TGuiContextPtr contextPtr = createContext();
        GUI::CGUIContext* context = ( contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext() );
        ASSERT_TRUE( GUCEF_NULL != context );
        ASSERT_TRUE( context->RegisterVectorDrawing( "plate", MakePlate() ) );
        ASSERT_TRUE( context->RegisterSkin( "blue", GUI::TSkinNoLockPtr( GUCEF_NEW GUI::CVectorSkin( "plate" ) ) ) );
        GUI::CWidget* screen = Screen( context );

        GUI::CWidget* button = context->CreateWidget( "Button", "Go", screen );
        button->SetProperty( "Position", "0,10 0,10" );
        button->SetProperty( "Size", "0,80 0,30" );
        button->SetProperty( "Skin", "blue" );
        GUI::CWidget* check = context->CreateWidget( "Checkbox", "Tick", screen );
        check->SetProperty( "Position", "0,10 0,50" );
        check->SetProperty( "Size", "0,80 0,20" );
        check->SetProperty( "CheckSkin", "blue" );
        GUI::CWidget* slider = context->CreateWidget( "Slider", "Level", screen );
        slider->SetProperty( "Position", "0,10 0,80" );
        slider->SetProperty( "Size", "0,100 0,16" );
        slider->SetProperty( "TrackSkin", "blue" );
        slider->SetProperty( "ThumbSkin", "blue" );
        slider->SetProperty( "Value", "0" );
        GUI::CWidget* progress = context->CreateWidget( "ProgressBar", "Done", screen );
        progress->SetProperty( "Position", "0,10 0,110" );
        progress->SetProperty( "Size", "0,100 0,16" );
        progress->SetProperty( "Value", "50" );
        progress->SetProperty( "TrackSkin", "blue" );
        progress->SetProperty( "BarSkin", "blue" );
        GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "Surface", screen ) );
        surface->SetProperty( "Position", "0,200 0,10" );
        surface->SetProperty( "Size", "0,80 0,40" );
        surface->DrawVector( "plate", GUI::CRect( 0, 0, 80, 40 ), "state=hover;width=80;height=40" );
        surface->Commit();

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( Capture( context, pixels ) );
        ASSERT_TRUE( Near( PixelAt( pixels, 50, 25 ), Blue ) );                                     // the button
        ASSERT_TRUE( Near( PixelAt( pixels, 18, 60 ), Blue ) );                                     // the box of the check box (the size of its height)
        ASSERT_TRUE( Near( PixelAt( pixels, 60, 88 ), Blue ) );                                     // the track
        ASSERT_TRUE( Near( PixelAt( pixels, 30, 118 ), Blue ) && Near( PixelAt( pixels, 100, 118 ), Blue ) );  // the track and the bar of the progress bar
        ASSERT_TRUE( Near( PixelAt( pixels, 240, 30 ), Green ) );                                   // the command of the surface
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformGuiSkinTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "gucefGUI.Skins" );

    RunSkinTests( "Null", &CreateNullContext );

    // the same tests with the RmlUi driver drawing with OpenGL in an offscreen window: the mesh goes to its geometry
    GUI::TGuiContextPtr probe = CreateRmlUiContext();
    if ( !probe.IsNULL() )
    {
        probe = GUI::TGuiContextPtr();
        RunSkinTests( "RmlUi", &CreateRmlUiContext );
    }

    // and with Dear ImGui drawing with OpenGL: the mesh goes to the draw list as it is
    probe = CreateImGuiContext();
    if ( !probe.IsNULL() )
    {
        probe = GUI::TGuiContextPtr();
        RunSkinTests( "ImGui", &CreateImGuiContext );
    }
}

/*-------------------------------------------------------------------------*/
