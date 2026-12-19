/*
 *  AssetWorkbenchStageConformance_TestApp: Test application for what every stage backend of the asset workbench has to do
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

#include <math.h>
#include <stdlib.h>
#include <string.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CAssetMounter.h"
#include "AssetWorkbenchLib_CIWorkbenchStage.h"
#include "AssetWorkbenchLib_CIStageLineSet.h"
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#include "AssetWorkbenchLib_COrbitController.h"
#include "AssetWorkbenchLib_CStageCapabilities.h"
#include "AssetWorkbenchLib_CStageCameraState.h"
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"

#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchConformanceHost.h"
#include "TestStageConformanceExpectations.h"
#include "TestAssetWorkbenchConformance.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 StageSize = 64;

/** The name of a case of the conformance suite: the target is in it */
CORE::CString
CaseName( const char* text )
{
    return CORE::CString( "Conformance [" ) + GetTestTarget() + "]: " + text;
}

bool
Near( Float32 a, Float32 b, Float32 tolerance = 1e-3f )
{
    return fabsf( a - b ) <= tolerance;
}

/** Whether the pixel is within the tolerance of the colour; nothing is logged */
bool
PixelNear( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{
    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    UInt8 rgba[ 4 ];
    GetPixel( pixels, x, y, rgba );
    return abs( (Int32) rgba[ 0 ] - r ) <= tolerance && abs( (Int32) rgba[ 1 ] - g ) <= tolerance && abs( (Int32) rgba[ 2 ] - b ) <= tolerance;
}

/** Whether some pixel of the column, from row 'top' to row 'bottom', is within the tolerance of the colour */
bool
ColumnHasPixel( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 top, Int32 bottom, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{
    for ( Int32 y=top; y<=bottom; ++y )
        if ( PixelNear( pixels, x, y, r, g, b, tolerance ) )
            return true;
    return false;
}

bool
PicturesEqual( const IMAGE::TPixelMapPtr& a, const IMAGE::TPixelMapPtr& b )
{
    if ( a.IsNULL() || b.IsNULL() || a->GetWidthInPixels() != b->GetWidthInPixels() || a->GetHeightInPixels() != b->GetHeightInPixels() )
        return false;
    for ( UInt32 y=0; y<a->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<a->GetWidthInPixels(); ++x )
        {
            UInt8 pa[ 4 ], pb[ 4 ];
            GetPixel( a, (Int32) x, (Int32) y, pa );
            GetPixel( b, (Int32) x, (Int32) y, pb );
            if ( pa[ 0 ] != pb[ 0 ] || pa[ 1 ] != pb[ 1 ] || pa[ 2 ] != pb[ 2 ] )
                return false;
        }
    }
    return true;
}

/** The front view of a sphere of radius 1 at the origin, through the interface */
void
FrameFront( CIWorkbenchStage& stage )
{
    COrbitController controller;
    controller.SetAspectRatio( (Float32) stage.GetWidth() / (Float32) stage.GetHeight() );
    controller.SetBounds( COrbitController::SVector3(), 1.0f );
    controller.ApplyPreset( COrbitController::VIEWPRESET_FRONT );
    stage.ApplyController( controller );
}

/** A stage of the capture that shows nothing but its background */
bool
PrepareEmptyStage( CAssetCapture& capture )
{
    if ( !capture.Initialize( StageSize ) )
        return false;
    CIWorkbenchStage& stage = capture.GetStage();
    stage.SetGridVisible( false );
    stage.SetAxesVisible( false );
    stage.SetBackgroundColour( 0.0f, 0.0f, 0.0f, 1.0f );
    FrameFront( stage );
    return true;
}

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestInitialiseAndClearColour( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "a stage initialises with its size, resizes, and reads back the clear colour at the corners of the picture" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CStageConformanceExpectations expectations( GetTestTarget() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( capture.Initialize( StageSize ) );
        CIWorkbenchStage& stage = capture.GetStage();
        ASSERT_TRUE( stage.IsInitialized() && StageSize == stage.GetWidth() && StageSize == stage.GetHeight() );
        ASSERT_TRUE( stage.GetName() == CORE::CString( "Capture" ) );

        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
        Float32 red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 0.0f;
        stage.GetBackgroundColour( red, green, blue, alpha );
        ASSERT_TRUE( Near( 0.2f, red ) && Near( 0.4f, green ) && Near( 0.6f, blue ) && Near( 1.0f, alpha ) );

        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) && StageSize == pixels->GetWidthInPixels() && StageSize == pixels->GetHeightInPixels() );
        const Int32 tolerance = expectations.GetColourTolerance();
        ASSERT_TRUE( PixelNear( pixels, 1, 1, 51, 102, 153, tolerance ) && PixelNear( pixels, (Int32) StageSize - 2, (Int32) StageSize - 2, 51, 102, 153, tolerance ) );
        ASSERT_TRUE( PixelNear( pixels, 1, (Int32) StageSize - 2, 51, 102, 153, tolerance ) && PixelNear( pixels, (Int32) StageSize - 2, 1, 51, 102, 153, tolerance ) );
        ASSERT_FALSE( stage.IsDirty() );
        stage.MarkDirty();
        ASSERT_TRUE( stage.IsDirty() );

        // another size and back
        ASSERT_TRUE( stage.Resize( 80, 48 ) && 80 == stage.GetWidth() && 48 == stage.GetHeight() );
        ASSERT_TRUE( capture.RenderStage( pixels ) && 80 == pixels->GetWidthInPixels() && 48 == pixels->GetHeightInPixels() );
        ASSERT_TRUE( PixelNear( pixels, 40, 24, 51, 102, 153, tolerance ) );
        ASSERT_TRUE( stage.Resize( StageSize, StageSize ) );

        // a restart of the stage keeps its settings that are not tied to the engine objects
        stage.Shutdown();
        ASSERT_FALSE( stage.IsInitialized() );
        ASSERT_TRUE( stage.Initialize( StageSize, StageSize ) && stage.IsInitialized() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCameraAndPickRay( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "the camera of a view is the one of the controller, the main projection switches, and the pick ray of the middle of the surface goes from the eye to the target" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = capture.GetStage();

        COrbitController controller;
        controller.SetAspectRatio( 1.0f );
        controller.SetBounds( COrbitController::SVector3( 1.0f, 2.0f, 3.0f ), 2.0f );
        controller.ApplyPreset( COrbitController::VIEWPRESET_FRONT );
        stage.ApplyController( controller );
        ASSERT_TRUE( 1 == stage.GetViewCount() );
        CStageCameraState camera;
        ASSERT_TRUE( stage.GetViewCamera( 0, camera ) );
        const COrbitController::SVector3 eye = controller.GetEye();
        const COrbitController::SVector3& target = controller.GetTarget();
        ASSERT_TRUE( Near( eye.x, camera.GetPosition().x, 1e-2f ) && Near( eye.y, camera.GetPosition().y, 1e-2f ) && Near( eye.z, camera.GetPosition().z, 1e-2f ) );
        ASSERT_TRUE( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == camera.GetProjection() );
        ASSERT_TRUE( Near( controller.GetFieldOfView(), camera.GetFieldOfViewDegrees(), 1e-2f ) );
        ASSERT_FALSE( stage.GetViewCamera( 1, camera ) );

        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC, 3.0f );
        ASSERT_TRUE( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == stage.GetMainProjection() && Near( 3.0f, stage.GetMainOrthoHeight() ) );
        ASSERT_TRUE( stage.GetViewCamera( 0, camera ) && CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == camera.GetProjection() && Near( 3.0f, camera.GetOrthoHeight() ) );
        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE, 0.0f );

        GEOMETRY::CTRay3D< Float32 > ray;
        ASSERT_TRUE( stage.GetPickRay( controller, (Int32) StageSize / 2, (Int32) StageSize / 2, StageSize, StageSize, ray ) );
        ASSERT_TRUE( Near( eye.x, ray.origin.x, 1e-2f ) && Near( eye.y, ray.origin.y, 1e-2f ) && Near( eye.z, ray.origin.z, 1e-2f ) );
        const Float32 toTargetX = target.x - eye.x, toTargetY = target.y - eye.y, toTargetZ = target.z - eye.z;
        const Float32 toTargetLength = sqrtf( toTargetX * toTargetX + toTargetY * toTargetY + toTargetZ * toTargetZ );
        const MATH::CTVector3D< Float32 > rayDirection = ray.direction.AsVector();
        ASSERT_TRUE( toTargetLength > 1e-3f && rayDirection.x * toTargetX + rayDirection.y * toTargetY + rayDirection.z * toTargetZ > 0.99f * toTargetLength );
        ASSERT_FALSE( stage.GetPickRay( controller, -5, 10, StageSize, StageSize, ray ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLineSets( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "a line set draws a red line at a known pixel, hides, shows again and empties, and the box lines of the neutral builder show" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CStageConformanceExpectations expectations( GetTestTarget() );
        if ( !expectations.HasLineSets() )
            GUCEF_TESTFW_SKIP( "the stage of this target has no line sets yet" );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = capture.GetStage();

        IMAGE::TPixelMapPtr empty;
        ASSERT_TRUE( capture.RenderStage( empty ) );
        const Int32 middle = (Int32) StageSize / 2;
        ASSERT_FALSE( ColumnHasPixel( empty, middle, middle - 4, middle + 4, 255, 0, 0, expectations.GetLineTolerance() ) );

        CIStageLineSet* set = stage.GetLineSet( "Overlay" );
        ASSERT_TRUE( GUCEF_NULL != set && set == stage.GetLineSet( "Overlay" ) && set != stage.GetLineSet( "Other" ) );
        TStageLineVertexVector lines;
        CStageLineBuilder::AddLine( lines, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f );
        set->SetLines( lines );
        ASSERT_TRUE( stage.IsDirty() );
        IMAGE::TPixelMapPtr drawn;
        ASSERT_TRUE( capture.RenderStage( drawn ) );
        ASSERT_TRUE( ColumnHasPixel( drawn, middle, middle - 4, middle + 4, 255, 0, 0, expectations.GetLineTolerance() ) );
        ASSERT_FALSE( PicturesEqual( empty, drawn ) );

        set->SetVisible( false );
        IMAGE::TPixelMapPtr hidden;
        ASSERT_TRUE( capture.RenderStage( hidden ) && PicturesEqual( empty, hidden ) );
        set->SetVisible( true );
        IMAGE::TPixelMapPtr shown;
        ASSERT_TRUE( capture.RenderStage( shown ) && PicturesEqual( drawn, shown ) );
        set->Clear();
        IMAGE::TPixelMapPtr cleared;
        ASSERT_TRUE( capture.RenderStage( cleared ) && PicturesEqual( empty, cleared ) );

        // the box of the neutral line builder
        TStageLineVertexVector box;
        CStageLineBuilder::AddBoxLines( box, GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( -0.5f, -0.5f, -0.5f ), MATH::CTPoint3D< Float32 >( 0.5f, 0.5f, 0.5f ) ), 1.0f, 0.85f, 0.2f );
        ASSERT_TRUE( 24 == box.size() );
        stage.GetLineSet( "Bounds" )->SetLines( box );
        IMAGE::TPixelMapPtr withBox;
        ASSERT_TRUE( capture.RenderStage( withBox ) && !PicturesEqual( empty, withBox ) );
        stage.ClearLineSets();
        IMAGE::TPixelMapPtr afterClear;
        ASSERT_TRUE( capture.RenderStage( afterClear ) && PicturesEqual( empty, afterClear ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestViewRectangles( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "two views have their rectangles, the colour of the gap between them and the background in each, and one view takes the whole surface again" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( !GetTestBackend().GetCapabilities().Has( CStageCapabilities::CAPABILITY_MULTIVIEW ) )
            GUCEF_TESTFW_SKIP( "the stage of this target has no views" );
        const CStageConformanceExpectations expectations( GetTestTarget() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = capture.GetStage();
        stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
        ASSERT_TRUE( stage.Resize( 160, 120 ) );

        CWorkbenchViewLayout layout;
        CWorkbenchViewLayout::SCell cell;
        cell.left = 0.0f; cell.top = 0.0f; cell.width = 0.5f; cell.height = 1.0f;
        layout.AddCell( cell );
        cell.left = 0.5f;
        layout.AddCell( cell );
        ASSERT_TRUE( stage.SetViewLayout( layout ) && 2 == stage.GetViewCount() );
        UInt32 left = 0, top = 0, width = 0, height = 0;
        ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) && 0 == left && 0 == top && 79 == width && 120 == height );
        ASSERT_TRUE( stage.GetViewRect( 1, left, top, width, height ) && 81 == left && 0 == top && 79 == width && 120 == height );
        ASSERT_FALSE( stage.GetViewRect( 2, left, top, width, height ) );
        CStageCameraState camera;
        ASSERT_TRUE( stage.GetViewCamera( 0, camera ) && stage.GetViewCamera( 1, camera ) && !stage.GetViewCamera( 2, camera ) );

        const Int32 tolerance = expectations.GetColourTolerance();
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) && 160 == pixels->GetWidthInPixels() && 120 == pixels->GetHeightInPixels() );
        ASSERT_TRUE( PixelNear( pixels, 3, 3, 51, 102, 153, tolerance ) && PixelNear( pixels, 75, 116, 51, 102, 153, tolerance ) );
        ASSERT_TRUE( PixelNear( pixels, 85, 3, 51, 102, 153, tolerance ) && PixelNear( pixels, 156, 116, 51, 102, 153, tolerance ) );
        ASSERT_TRUE( PixelNear( pixels, 79, 60, 18, 19, 23, tolerance ) && PixelNear( pixels, 80, 60, 18, 19, 23, tolerance ) );

        ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) && 1 == stage.GetViewCount() );
        ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) && 0 == left && 0 == top && 160 == width && 120 == height );
        ASSERT_TRUE( capture.RenderStage( pixels ) && PixelNear( pixels, 80, 60, 51, 102, 153, tolerance ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestBackgroundPicture( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "a background picture has the corners of the surface and every texel of it in its place, and taking it away shows the colour" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        if ( !GetTestBackend().GetCapabilities().Has( CStageCapabilities::CAPABILITY_BACKGROUNDIMAGE ) )
            GUCEF_TESTFW_SKIP( "the stage of this target shows no background picture" );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = capture.GetStage();
        stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
        ASSERT_FALSE( stage.HasBackgroundImage() );

        // red and green above, blue and white below
        IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
        const UInt8 texels[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,   0, 0, 255, 255,   255, 255, 255, 255 };
        memcpy( picture->GetDataPtr(), texels, sizeof( texels ) );
        stage.SetBackgroundOutputSize( StageSize, StageSize );
        ASSERT_TRUE( stage.SetBackgroundImage( picture, CPhotoBackgroundCompositor::IMAGEFIT_STRETCH ) && stage.HasBackgroundImage() );
        Float32 left = 0, top = 0, right = 0, bottom = 0;
        ASSERT_TRUE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
        ASSERT_TRUE( Near( left, -1.0f ) && Near( top, 1.0f ) && Near( right, 1.0f ) && Near( bottom, -1.0f ) );

        // outside the middle, where the filter mixes the texels: in linear light on a stage with an sRGB surface
        const Int32 nearTexel = (Int32) StageSize / 8;
        const Int32 farTexel = (Int32) StageSize * 7 / 8;
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) );
        ASSERT_TRUE( PixelNear( pixels, nearTexel, nearTexel, 255, 0, 0, 24 ) && PixelNear( pixels, farTexel, nearTexel, 0, 255, 0, 24 ) );
        ASSERT_TRUE( PixelNear( pixels, nearTexel, farTexel, 0, 0, 255, 24 ) && PixelNear( pixels, farTexel, farTexel, 255, 255, 255, 24 ) );

        ASSERT_TRUE( stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), CPhotoBackgroundCompositor::IMAGEFIT_FILL ) && !stage.HasBackgroundImage() );
        ASSERT_FALSE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
        ASSERT_TRUE( capture.RenderStage( pixels ) && PixelNear( pixels, nearTexel, nearTexel, 51, 102, 153, CStageConformanceExpectations( GetTestTarget() ).GetColourTolerance() ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestResourceLocations( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "the resource locations of the backend make the group of a mount, find, list and open its files, scope a place to a pack and drop the group" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "conformance_resources" );
        ASSERT_TRUE( WriteTestFile( dir + "/scripts/test.txt", "content of the script" ) );
        ASSERT_TRUE( CORE::CreateDirs( dir + "/Textures" ) && WriteTestPng( dir + "/Textures/pic.png", 8, 4 ) );
        CAssetMounter mounter( GetTestBackend().GetResourceLocations() );
        ASSERT_TRUE( mounter.Mount( "avconformres", dir ) );
        CIStageResourceLocations& locations = mounter.GetResourceLocations();
        ASSERT_TRUE( &locations == &GetTestBackend().GetResourceLocations() && locations.IsAvailable() );

        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avconformres/Textures/pic.png", relative );
        ASSERT_TRUE( "AssetWorkbench/avconformres" == group && "Textures/pic.png" == relative );
        ASSERT_TRUE( locations.GroupExists( group ) && !locations.GroupExists( "AssetWorkbench/avconformnothing" ) );

        ASSERT_TRUE( locations.Exists( group, "Textures/pic.png" ) && locations.Exists( group, "pic.png" ) );
        ASSERT_FALSE( locations.Exists( group, "Textures/nothing.png" ) );
        CORE::CString::StringVector names;
        locations.List( group, "Textures/*.png", names );
        ASSERT_TRUE( 1 == names.size() && "Textures/pic.png" == names[ 0 ] );
        locations.List( group, "Textures/*.dds", names );
        ASSERT_TRUE( names.empty() );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( locations.Open( group, "scripts/test.txt", content ) );
        ASSERT_TRUE( 21 == content.GetDataSize() && 0 == memcmp( content.GetBufferPtr(), "content of the script", 21 ) );

        ASSERT_TRUE( locations.AddLocation( group, "avconformres/Textures", true ) && locations.AddLocation( group, "avconformres/Textures", true ) );
        ASSERT_TRUE( locations.AddScopedLocation( group, "avconformres", "Textures" ) && locations.AddScopedLocation( group, "avconformres", "Textures" ) );
        ASSERT_TRUE( mounter.AddScopedResourceLocation( "avconformres", "Textures" ) && locations.Exists( group, "Textures/pic.png" ) );

        ASSERT_TRUE( locations.InvalidateListings( "avconformres" ) >= 1 );
        locations.RemoveGroup( group );
        ASSERT_FALSE( locations.GroupExists( group ) );
        locations.RemoveGroup( group );
        mounter.UnmountAll();
        ASSERT_FALSE( locations.GroupExists( group ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestImageDecoder( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "the image decoder of the backend gives the facts and the pictures of a PNG and of a block compressed DDS, the first picture alone, and refuses what it cannot read" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const CORE::CString dir = MakeCleanTestDir( "conformance_decoder" );
        ASSERT_TRUE( WriteTestPng( dir + "/pic.png", 8, 4 ) );
        ASSERT_TRUE( WriteTestDds( dir + "/block.dds", 8, 8, 0xF800 ) );
        ASSERT_TRUE( WriteTestFile( dir + "/broken.png", "this is not a picture" ) );
        CAssetMounter mounter( GetTestBackend().GetResourceLocations() );
        ASSERT_TRUE( mounter.Mount( "avconformdec", dir ) );
        CIStageImageDecoder& decoder = GetTestBackend().GetImageDecoder();

        CStageDecodedImage image;
        CORE::CString problem;
        ASSERT_TRUE( decoder.Read( "avconformdec/pic.png", image, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( 8 == image.GetWidth() && 4 == image.GetHeight() && 1 == image.GetDepth() && 1 == image.GetFaceCount() && 1 == image.GetMipLevelCount() );
        ASSERT_TRUE( 8 * 4 * 4 == image.GetMemoryBytes() && !image.IsCompressed() && image.HasAlpha() && !image.IsCube() );
        ASSERT_TRUE( image.HasFrames() && 1 == image.GetFrames().size() && 1 == image.GetFrames()[ 0 ].size() );
        ASSERT_TRUE( PixelNear( image.GetFrames()[ 0 ][ 0 ], 0, 0, 255, 0, 0, 0 ) && PixelNear( image.GetFrames()[ 0 ][ 0 ], 7, 3, 0, 0, 255, 0 ) );

        ASSERT_TRUE( decoder.Read( "avconformdec/block.dds", image, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( image.IsCompressed() && 8 == image.GetWidth() && 8 == image.GetHeight() && STAGEBLOCKFORMAT_BC1 == image.GetBlockFormat() );
        ASSERT_TRUE( image.HasFrames() && PixelNear( image.GetFrames()[ 0 ][ 0 ], 0, 0, 255, 0, 0, 0 ) && PixelNear( image.GetFrames()[ 0 ][ 0 ], 7, 7, 255, 0, 0, 0 ) );

        CStageDecodedImage first;
        ASSERT_TRUE( decoder.ReadFirstPicture( "avconformdec/block.dds", first, problem ) );
        ASSERT_TRUE( first.HasFrames() && 1 == first.GetFrames().size() && 1 == first.GetFrames()[ 0 ].size() && PicturesEqual( first.GetFrames()[ 0 ][ 0 ], image.GetFrames()[ 0 ][ 0 ] ) );

        ASSERT_FALSE( decoder.Read( "avconformdec/broken.png", image, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && !image.HasFrames() );
        ASSERT_FALSE( decoder.Read( "avconformdec/nothing.png", image, problem ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

static void
TestBloomSwitch( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "the bloom of a stage is off by default, a stage with a bloom compositor switches it on and off, and a stage without one keeps it off" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CStageConformanceExpectations expectations( GetTestTarget() );
        CAssetCapture capture( GetMainTestWindow(), GetTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = capture.GetStage();

        ASSERT_FALSE( stage.IsBloomEnabled() );
        stage.SetBloomEnabled( true );
        ASSERT_TRUE( expectations.HasBloom() == stage.IsBloomEnabled() );
        stage.SetBloomEnabled( false );
        ASSERT_FALSE( stage.IsBloomEnabled() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestWindowCapture( void )
{GUCEF_TRACE;

    const CORE::CString name = CaseName( "a frame of the window is read back as the picture of the whole window, and no window has no picture" );
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CIWorkbenchStageBackend& backend = GetTestBackend();
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( backend.CaptureWindowFrame( GetMainTestWindow(), pixels ) );
        ASSERT_TRUE( !pixels.IsNULL() && pixels->GetWidthInPixels() == GetMainTestWindow()->GetWidth() && pixels->GetHeightInPixels() == GetMainTestWindow()->GetHeight() );
        ASSERT_FALSE( backend.CaptureWindowFrame( GUI::TWindowContextPtr(), pixels ) );
        ASSERT_TRUE( pixels.IsNULL() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchConformanceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( ( CORE::CString( "AssetWorkbenchStage.Conformance." ) + GetTestTarget() ).C_String() );

    TestInitialiseAndClearColour();
    TestCameraAndPickRay();
    TestLineSets();
    TestViewRectangles();
    TestBackgroundPicture();
    TestResourceLocations();
    TestImageDecoder();
    TestBloomSwitch();
    TestWindowCapture();
}

/*-------------------------------------------------------------------------*/
