/*
 *  AssetWorkbenchStageOGRE_TestApp: tests of the asset workbench and its stage on the Ogre engine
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

#include <Ogre.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_CSTRING_H
#include "gucefCORE_CString.h"
#define GUCEF_CORE_CSTRING_H
#endif /* GUCEF_CORE_CSTRING_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#ifndef GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#include "gucefGEOMETRY_CDebugDrawList.h"
#define GUCEF_GEOMETRY_CDEBUGDRAWLIST_H
#endif /* GUCEF_GEOMETRY_CDEBUGDRAWLIST_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#include "CPluginControl.h"
#include "gucefCORE_CCoreGlobal.h"
#include "CDynamicBuffer.h"
#include "CFileAccess.h"
#include "AssetConverterLib_CTextureEncoder.h"
#include "AssetWorkbenchLib.h"
#include "AssetWorkbenchLib_CWorkbenchMaterials.h"
#include "AssetWorkbenchStageOGRE_COgreWorkbenchMaterials.h"
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#include "AssetWorkbenchStageOGRE_COgreStageLineSet.h"
#include "AssetWorkbenchStageOGRE_COgreStageDebugOverlay.h"
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#include "AssetWorkbenchLib_CStageCaptureScope.h"
#include "AssetWorkbenchLib_CAssetMounter.h"
#include "AssetWorkbenchStageOGRE_COgreStageResourceLocations.h"
#include "AssetWorkbenchStageOGRE_COgreStageImageDecoder.h"
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#include "AssetWorkbenchLib_CTextureView.h"
#include "AssetWorkbenchLib_CMaterialView.h"
#include "AssetWorkbenchStageOGRE_COgreStageMaterialPreview.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#include "AssetWorkbenchStageOGRE_COgreStageCaptureTarget.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H ? */

#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchStageInterface.h"

#ifdef far
#undef far
#endif

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;
using namespace GUCEF::ASSETWORKBENCHSTAGEOGRE;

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

const char* const TestGroup = "AssetWorkbenchStageInterfaceTest";
const UInt32 StageSize = 64;

bool
HaveWindow( void )
{
    return !GetMainTestWindow().IsNULL();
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

/** A quad of four vertex colours made as a mesh of the test group: x and y from -1 to 1, in the plane z = 0, facing +z */
Ogre::MeshPtr
MakeQuad( Ogre::SceneManager& sceneManager, const char* name )
{
    Ogre::ManualObject* quad = sceneManager.createManualObject( "InterfaceQuadMaker" );
    quad->begin( COgreWorkbenchMaterials::VertexColoursMaterialName.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->colour( 1.0f, 0.0f, 0.0f, 1.0f );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( name, TestGroup );
    sceneManager.destroyManualObject( quad );
    return mesh;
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
    CIWorkbenchStage& stage = OgreStageOf( capture );
    stage.SetGridVisible( false );
    stage.SetAxesVisible( false );
    stage.SetBackgroundColour( 0.0f, 0.0f, 0.0f, 1.0f );
    FrameFront( stage );
    return true;
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestSurfaceAndCamera( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage interface: the surface, the background colour, the camera state of a view, the pick ray and the content transform are those the stage has when it is driven through CIWorkbenchStage" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( capture.Initialize( StageSize ) );
        CIWorkbenchStage& stage = OgreStageOf( capture );
        ASSERT_TRUE( stage.IsInitialized() && StageSize == stage.GetWidth() && StageSize == stage.GetHeight() );
        ASSERT_TRUE( stage.GetName() == CORE::CString( "Capture" ) );

        // the background reads back and fills the picture
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        ASSERT_FALSE( stage.IsGridVisible() || stage.IsAxesVisible() );
        stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 0.5f );
        Float32 red = 0.0f, green = 0.0f, blue = 0.0f, alpha = 0.0f;
        stage.GetBackgroundColour( red, green, blue, alpha );
        ASSERT_TRUE( Near( 0.2f, red ) && Near( 0.4f, green ) && Near( 0.6f, blue ) && Near( 0.5f, alpha ) );
        // below alpha 1 the stage shows a checker behind the picture: the plain colour is what reads back
        stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( capture.RenderStage( pixels ) && StageSize == pixels->GetWidthInPixels() );
        ASSERT_TRUE( PixelNear( pixels, 1, 1, 51, 102, 153, 3 ) && PixelNear( pixels, (Int32) StageSize - 2, (Int32) StageSize - 2, 51, 102, 153, 3 ) );
        ASSERT_FALSE( stage.IsDirty() );
        stage.MarkDirty();
        ASSERT_TRUE( stage.IsDirty() );

        // another size
        ASSERT_TRUE( stage.Resize( 80, 48 ) && 80 == stage.GetWidth() && 48 == stage.GetHeight() );
        ASSERT_TRUE( capture.RenderStage( pixels ) && 80 == pixels->GetWidthInPixels() && 48 == pixels->GetHeightInPixels() );
        ASSERT_TRUE( stage.Resize( StageSize, StageSize ) );

        // the camera of the only view is the one the controller says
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
        ASSERT_TRUE( Near( controller.GetNearClipDistance(), camera.GetNearClip(), 1e-3f ) && Near( controller.GetFarClipDistance(), camera.GetFarClip(), 1e-1f ) );
        // the camera looks down its own -z: that is towards the target
        const MATH::CTVector3D< Float32 > forward = camera.GetOrientation().Rotate( MATH::CTVector3D< Float32 >( 0.0f, 0.0f, -1.0f ) );
        const Float32 toTargetX = target.x - eye.x, toTargetY = target.y - eye.y, toTargetZ = target.z - eye.z;
        const Float32 toTargetLength = sqrtf( toTargetX * toTargetX + toTargetY * toTargetY + toTargetZ * toTargetZ );
        ASSERT_TRUE( toTargetLength > 1e-3f );
        ASSERT_TRUE( Near( toTargetX / toTargetLength, forward.x, 1e-2f ) && Near( toTargetY / toTargetLength, forward.y, 1e-2f ) && Near( toTargetZ / toTargetLength, forward.z, 1e-2f ) );
        ASSERT_FALSE( stage.GetViewCamera( 1, camera ) );

        // the projection of the main camera
        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC, 3.0f );
        ASSERT_TRUE( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == stage.GetMainProjection() && Near( 3.0f, stage.GetMainOrthoHeight() ) );
        ASSERT_TRUE( stage.GetViewCamera( 0, camera ) && CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == camera.GetProjection() && Near( 3.0f, camera.GetOrthoHeight() ) );
        stage.SetMainProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE, 0.0f );
        ASSERT_TRUE( stage.GetViewCamera( 0, camera ) && CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == camera.GetProjection() );

        // the pick ray of the middle of the surface: from the eye, towards the target; the overload with the view index finds the same ray in view 0
        GEOMETRY::CTRay3D< Float32 > ray, same;
        ASSERT_TRUE( stage.GetPickRay( controller, (Int32) StageSize / 2, (Int32) StageSize / 2, StageSize, StageSize, ray ) );
        UInt32 viewIndex = 99;
        ASSERT_TRUE( OgreStageOf( capture ).GetPickRay( controller, (Int32) StageSize / 2, (Int32) StageSize / 2, StageSize, StageSize, same, &viewIndex ) );
        ASSERT_TRUE( 0 == viewIndex && ray == same );
        ASSERT_TRUE( Near( eye.x, ray.origin.x, 1e-2f ) && Near( eye.y, ray.origin.y, 1e-2f ) && Near( eye.z, ray.origin.z, 1e-2f ) );
        const MATH::CTVector3D< Float32 > rayDirection = ray.direction.AsVector();
        ASSERT_TRUE( rayDirection.x * toTargetX + rayDirection.y * toTargetY + rayDirection.z * toTargetZ > 0.99f * toTargetLength );
        // a point outside of the surface has no ray
        ASSERT_FALSE( stage.GetPickRay( controller, -5, 10, StageSize, StageSize, ray ) );
        ASSERT_FALSE( stage.GetPickRay( controller, 10, 10, 0, StageSize, ray ) );

        // the content node: scaled by 2, turned a quarter about y, moved; the node of the content maps the unit x to -z
        MATH::CTTransform3D< Float32 > content;
        stage.GetContentToWorld( content );
        ASSERT_TRUE( content == MATH::CTTransform3D< Float32 >() );
        const Float32 rotation[ 3 ] = { 0.0f, 90.0f, 0.0f };
        const Float32 offset[ 3 ] = { 1.0f, 2.0f, 3.0f };
        const Float32 pivot[ 3 ] = { 0.0f, 0.0f, 0.0f };
        stage.SetContentTransform( rotation, offset, 2.0f, pivot );
        stage.GetContentToWorld( content );
        ASSERT_TRUE( Near( 2.0f, content.scale.x ) && Near( 2.0f, content.scale.y ) && Near( 2.0f, content.scale.z ) );
        const MATH::CTPoint3D< Float32 > moved = content.TransformPoint( MATH::CTPoint3D< Float32 >( 1.0f, 0.0f, 0.0f ) );
        ASSERT_TRUE( Near( 1.0f, moved.x ) && Near( 2.0f, moved.y ) && Near( 1.0f, moved.z ) );
        stage.ResetContentTransform();
        stage.GetContentToWorld( content );
        ASSERT_TRUE( Near( 0.0f, content.position.x ) && Near( 1.0f, content.scale.x ) && Near( 1.0f, content.rotation.w ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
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

    GUCEF_TESTFW_TESTCASE( "Stage interface: a line set draws its segments, hides, empties, keeps its place over a restart of the stage, and draws the same picture as the line object of the stage" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = OgreStageOf( capture );

        // a stage that was not made has no line sets
        COgreWorkbenchStage idle( "InterfaceIdle" );
        ASSERT_TRUE( GUCEF_NULL == idle.GetLineSet( "Lines" ) );

        IMAGE::TPixelMapPtr empty;
        ASSERT_TRUE( capture.RenderStage( empty ) );
        const Int32 middle = (Int32) StageSize / 2;
        ASSERT_FALSE( ColumnHasPixel( empty, middle, middle - 4, middle + 4, 255, 0, 0, 90 ) );

        // a red line across the middle: the set is made once per name
        CIStageLineSet* set = stage.GetLineSet( "Overlay" );
        ASSERT_TRUE( GUCEF_NULL != set && set == stage.GetLineSet( "Overlay" ) && set != stage.GetLineSet( "Other" ) );
        ASSERT_FALSE( stage.IsDirty() );
        TStageLineVertexVector lines;
        CStageLineBuilder::AddLine( lines, -1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f );
        set->SetLines( lines );
        ASSERT_TRUE( stage.IsDirty() );
        IMAGE::TPixelMapPtr drawn;
        ASSERT_TRUE( capture.RenderStage( drawn ) );
        ASSERT_TRUE( ColumnHasPixel( drawn, middle, middle - 4, middle + 4, 255, 0, 0, 90 ) );
        ASSERT_FALSE( PicturesEqual( empty, drawn ) );

        // hidden, shown again, emptied
        set->SetVisible( false );
        IMAGE::TPixelMapPtr hidden;
        ASSERT_TRUE( capture.RenderStage( hidden ) && PicturesEqual( empty, hidden ) );
        set->SetVisible( true );
        IMAGE::TPixelMapPtr shown;
        ASSERT_TRUE( capture.RenderStage( shown ) && PicturesEqual( drawn, shown ) );
        set->Clear();
        IMAGE::TPixelMapPtr cleared;
        ASSERT_TRUE( capture.RenderStage( cleared ) && PicturesEqual( empty, cleared ) );

        // the kind sets the visibility flags of the object
        COgreStageLineSet* ogreSet = static_cast< COgreStageLineSet* >( set );
        ASSERT_TRUE( GUCEF_NULL != ogreSet->GetManualObject() );
        ASSERT_TRUE( (Ogre::uint32) STAGEVISIBILITY_OVERLAY == ogreSet->GetManualObject()->getVisibilityFlags() );
        set->SetVisibilityKind( STAGEVISIBILITY_BOUNDS );
        ASSERT_TRUE( (Ogre::uint32) STAGEVISIBILITY_BOUNDS == ogreSet->GetManualObject()->getVisibilityFlags() );
        ASSERT_TRUE( (Ogre::uint32) STAGEVISIBILITY_BOUNDS == ( static_cast< COgreStageLineSet* >( stage.GetLineSet( "Bounds" ) )->GetManualObject()->getVisibilityFlags() ) );

        // the box of a bounds line set is the picture of the line object of the stage with the same vertices
        TStageLineVertexVector box;
        CStageLineBuilder::AddBoxLines( box, GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( -0.5f, -0.5f, -0.5f ), MATH::CTPoint3D< Float32 >( 0.5f, 0.5f, 0.5f ) ), 1.0f, 0.85f, 0.2f );
        ASSERT_TRUE( 24 == box.size() );
        CIStageLineSet* bounds = stage.GetLineSet( "Bounds" );
        bounds->SetLines( box );
        IMAGE::TPixelMapPtr byLineSet;
        ASSERT_TRUE( capture.RenderStage( byLineSet ) && !PicturesEqual( empty, byLineSet ) );
        stage.ClearLineSets();
        IMAGE::TPixelMapPtr afterClear;
        ASSERT_TRUE( capture.RenderStage( afterClear ) && PicturesEqual( empty, afterClear ) );
        ASSERT_TRUE( bounds == stage.GetLineSet( "Bounds" ) );
        Ogre::ManualObject* object = OgreStageOf( capture ).GetLineObject( "Bounds" );
        ASSERT_TRUE( object == static_cast< COgreStageLineSet* >( bounds )->GetManualObject() );
        COgreWorkbenchStage::FillLineObject( *object, box );
        OgreStageOf( capture ).MarkDirty();
        IMAGE::TPixelMapPtr byObject;
        ASSERT_TRUE( capture.RenderStage( byObject ) && PicturesEqual( byLineSet, byObject ) );
        stage.ClearLineSets();

        // a restart of the stage: the set is the same object and draws on the new line object
        stage.Shutdown();
        ASSERT_FALSE( stage.IsInitialized() );
        ASSERT_TRUE( GUCEF_NULL == static_cast< COgreStageLineSet* >( set )->GetManualObject() );
        set->SetLines( lines );
        set->SetVisible( true );
        set->Clear();
        ASSERT_TRUE( stage.Initialize( StageSize, StageSize ) );
        stage.SetGridVisible( false );
        stage.SetAxesVisible( false );
        stage.SetBackgroundColour( 0.0f, 0.0f, 0.0f, 1.0f );
        FrameFront( stage );
        ASSERT_TRUE( set == stage.GetLineSet( "Overlay" ) && GUCEF_NULL != static_cast< COgreStageLineSet* >( set )->GetManualObject() );
        set->SetLines( lines );
        IMAGE::TPixelMapPtr again;
        ASSERT_TRUE( capture.RenderStage( again ) );
        ASSERT_TRUE( ColumnHasPixel( again, middle, middle - 4, middle + 4, 255, 0, 0, 90 ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestDebugOverlays( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage interface: a debug overlay draws a list in the content space or in the world, hides, empties, takes the visibility kind of its objects, and is given back" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = OgreStageOf( capture );

        // a stage that was not made makes no overlays
        COgreWorkbenchStage idle( "InterfaceIdle" );
        ASSERT_TRUE( GUCEF_NULL == idle.CreateDebugOverlay( "Idle", true ) );

        // a green triangle round the middle of the view
        GEOMETRY::CDebugDrawList list;
        list.AddTriangle( GEOMETRY::CDebugDrawList::TPoint( -0.5f, -0.5f, 0.0f ), GEOMETRY::CDebugDrawList::TPoint( 0.5f, -0.5f, 0.0f ),
                          GEOMETRY::CDebugDrawList::TPoint( 0.0f, 0.6f, 0.0f ), GEOMETRY::CDebugDrawList::MakeColour( 0, 255, 0, 255 ), 0, GEOMETRY::CDebugDrawList::DRAWFLAG_NONE );
        const Int32 middle = (Int32) StageSize / 2;
        IMAGE::TPixelMapPtr empty;
        ASSERT_TRUE( capture.RenderStage( empty ) );

        CIStageDebugOverlay* inContent = stage.CreateDebugOverlay( "InContent", true );
        CIStageDebugOverlay* inWorld = stage.CreateDebugOverlay( "InWorld", false );
        ASSERT_TRUE( GUCEF_NULL != inContent && GUCEF_NULL != inWorld && inContent != inWorld );
        stage.MarkDirty();
        ASSERT_TRUE( inContent->Render( list ) );
        IMAGE::TPixelMapPtr drawn;
        ASSERT_TRUE( capture.RenderStage( drawn ) && PixelNear( drawn, middle, middle, 0, 255, 0, 12 ) );

        // hidden and shown
        inContent->SetVisible( false );
        IMAGE::TPixelMapPtr hidden;
        ASSERT_TRUE( capture.RenderStage( hidden ) && PicturesEqual( empty, hidden ) );
        inContent->SetVisible( true );
        IMAGE::TPixelMapPtr shown;
        ASSERT_TRUE( capture.RenderStage( shown ) && PicturesEqual( drawn, shown ) );
        inContent->Clear();
        IMAGE::TPixelMapPtr cleared;
        ASSERT_TRUE( capture.RenderStage( cleared ) && PicturesEqual( empty, cleared ) );

        // the overlay in the content space moves with the content, the one in the world does not
        const Float32 rotation[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 offset[ 3 ] = { 40.0f, 0.0f, 0.0f };
        const Float32 pivot[ 3 ] = { 0.0f, 0.0f, 0.0f };
        stage.SetContentTransform( rotation, offset, 1.0f, pivot );
        ASSERT_TRUE( inContent->Render( list ) );
        IMAGE::TPixelMapPtr contentAway;
        ASSERT_TRUE( capture.RenderStage( contentAway ) && PicturesEqual( empty, contentAway ) );
        inContent->Clear();
        ASSERT_TRUE( inWorld->Render( list ) );
        IMAGE::TPixelMapPtr worldStays;
        ASSERT_TRUE( capture.RenderStage( worldStays ) && PixelNear( worldStays, middle, middle, 0, 255, 0, 12 ) );
        stage.ResetContentTransform();
        inWorld->Clear();

        // the visibility kind is on the objects of the layers, also on those made after the call
        ASSERT_TRUE( inContent->Render( list ) );
        COgreStageDebugOverlay* ogreOverlay = static_cast< COgreStageDebugOverlay* >( inContent );
        ASSERT_TRUE( GUCEF_NULL != ogreOverlay->GetRenderer().GetLayerObject( 0 ) );
        inContent->SetVisibilityKind( STAGEVISIBILITY_OVERLAY );
        ASSERT_TRUE( (Ogre::uint32) STAGEVISIBILITY_OVERLAY == ogreOverlay->GetRenderer().GetLayerObject( 0 )->getVisibilityFlags() );
        GEOMETRY::CDebugDrawList onLayerThree;
        onLayerThree.AddSegment( GEOMETRY::CDebugDrawList::TPoint( -0.5f, 0.0f, 0.0f ), GEOMETRY::CDebugDrawList::TPoint( 0.5f, 0.0f, 0.0f ),
                                 GEOMETRY::CDebugDrawList::MakeColour( 255, 255, 0, 255 ), 3, GEOMETRY::CDebugDrawList::DRAWFLAG_NONE );
        ASSERT_TRUE( inContent->Render( onLayerThree ) );
        ASSERT_TRUE( GUCEF_NULL != ogreOverlay->GetRenderer().GetLayerObject( 3 ) );
        ASSERT_TRUE( (Ogre::uint32) STAGEVISIBILITY_OVERLAY == ogreOverlay->GetRenderer().GetLayerObject( 3 )->getVisibilityFlags() );
        inContent->SetXRayEnabled( false );
        inContent->SetLayerXRayAlpha( 3, 1.0f );
        inContent->SetRenderQueueGroup( 90 );
        ASSERT_TRUE( 90 == ogreOverlay->GetRenderer().GetRenderQueueGroup() && !ogreOverlay->GetRenderer().GetXRayEnabled() );

        // given back: it draws no more, and a stage does not destroy what it did not make
        stage.DestroyDebugOverlay( inContent );
        stage.DestroyDebugOverlay( GUCEF_NULL );
        IMAGE::TPixelMapPtr gone;
        ASSERT_TRUE( capture.RenderStage( gone ) && PicturesEqual( empty, gone ) );
        stage.DestroyDebugOverlay( inWorld );

        // an overlay that is left when the stage shuts down is inert: it draws nothing and does not fail
        CIStageDebugOverlay* left = stage.CreateDebugOverlay( "Left", true );
        ASSERT_TRUE( GUCEF_NULL != left && left->Render( list ) );
        stage.Shutdown();
        ASSERT_FALSE( left->Render( list ) );
        left->Clear();
        left->SetVisible( true );
        stage.DestroyDebugOverlay( left );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestContentInfoAndFreeze( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage interface: the bounds and the statistics of the content are those of its entities, the capture target and the freeze of a photo work through the interface, and the object kinds the stage does not make answer NULL" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        Ogre::ResourceGroupManager::getSingleton().createResourceGroup( TestGroup );
        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        COgreWorkbenchStage& concrete = OgreStageOf( capture );
        CIWorkbenchStage& stage = concrete;

        // nothing in the content: no bounds, no mesh
        GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds( MATH::CTPoint3D< Float32 >( 0.0f, 0.0f, 0.0f ), MATH::CTPoint3D< Float32 >( 1.0f, 1.0f, 1.0f ) );
        stage.GetContentBounds( bounds );
        ASSERT_TRUE( bounds.IsEmpty() );
        CStageContentInfo none;
        stage.CollectContentInfo( none );
        ASSERT_TRUE( !none.HasBounds() && 0 == none.GetMeshCount() && 0 == none.GetStatistics().vertexCount );

        // a quad of 4 vertices and 2 triangles, from -1 to 1
        Ogre::MeshPtr quad = MakeQuad( *concrete.GetSceneManager(), "InterfaceQuad" );
        ASSERT_TRUE( (bool) quad );
        Ogre::Entity* entity = concrete.GetSceneManager()->createEntity( quad );
        concrete.GetContentNode()->attachObject( entity );
        stage.GetContentBounds( bounds );
        // the mesh pads its bounds a little: the stage reports what the mesh reports
        const Ogre::AxisAlignedBox meshBox = quad->getBounds();
        ASSERT_TRUE( !bounds.IsEmpty() && bounds.min.x < -0.99f && bounds.max.x > 0.99f && bounds.max.x < 1.1f );
        ASSERT_TRUE( Near( meshBox.getMinimum().x, bounds.min.x ) && Near( meshBox.getMinimum().y, bounds.min.y ) && Near( meshBox.getMinimum().z, bounds.min.z ) &&
                     Near( meshBox.getMaximum().x, bounds.max.x ) && Near( meshBox.getMaximum().y, bounds.max.y ) && Near( meshBox.getMaximum().z, bounds.max.z ) );
        CStageContentInfo info;
        stage.CollectContentInfo( info );
        ASSERT_TRUE( info.HasBounds() && 1 == info.GetMeshCount() && 4 == info.GetStatistics().vertexCount && 2 == info.GetStatistics().triangleCount && 1 == info.GetStatistics().subMeshCount );
        ASSERT_TRUE( info.GetBounds() == bounds );

        // the entities below any node can be listed, and what is there is added to
        CStageContentInfo twice;
        COgreWorkbenchStage::CollectEntityInfo( concrete.GetContentNode(), twice );
        ASSERT_TRUE( twice.HasBounds() && 1 == twice.GetMeshCount() && 4 == twice.GetStatistics().vertexCount );
        ASSERT_TRUE( twice.GetBounds() == bounds );
        COgreWorkbenchStage::CollectEntityInfo( concrete.GetContentNode(), twice );
        ASSERT_TRUE( 2 == twice.GetMeshCount() && 8 == twice.GetStatistics().vertexCount );

        // scaled by 2 the box is twice as large, the statistics are those of the mesh
        const Float32 rotation[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 offset[ 3 ] = { 0.0f, 0.0f, 0.0f };
        const Float32 pivot[ 3 ] = { 0.0f, 0.0f, 0.0f };
        stage.SetContentTransform( rotation, offset, 2.0f, pivot );
        stage.GetContentBounds( bounds );
        ASSERT_TRUE( Near( 2.0f * meshBox.getMinimum().x, bounds.min.x ) && Near( 2.0f * meshBox.getMaximum().y, bounds.max.y ) );
        CStageContentInfo scaled;
        stage.CollectContentInfo( scaled );
        ASSERT_TRUE( 4 == scaled.GetStatistics().vertexCount && scaled.HasBounds() && Near( 2.0f * meshBox.getMaximum().x, scaled.GetBounds().max.x ) );
        stage.ResetContentTransform();

        // the capture target through the interface: sizes, tile and the target of the stage are one
        CIStageCaptureTarget* target = stage.GetCaptureTarget( 100, 60 );
        ASSERT_TRUE( GUCEF_NULL != target && target->IsValid() && target == stage.GetExistingCaptureTarget() );
        ASSERT_TRUE( target->Ensure( 120, 80 ) && target->IsValid() );
        ASSERT_TRUE( target->SetTileRect( 37, 51 ) );
        ASSERT_FALSE( target->SetTileRect( 500, 10 ) );
        ASSERT_TRUE( target == stage.GetCaptureTarget( 100, 60 ) );
        target->SetVisibilityMask( CStageVisibilityMask::GetCaptureMask( false ) );
        ASSERT_TRUE( static_cast< COgreStageCaptureTarget* >( target )->GetVisibilityMask() == CStageVisibilityMask::GetCaptureMask( false ) );
        target->Release();
        ASSERT_FALSE( target->IsValid() );
        ASSERT_TRUE( target->Ensure( 64, 64 ) && target->IsValid() );

        // the freeze: the time of the controllers stops and is given back, the calls nest, a scope is a freeze
        ASSERT_TRUE( GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() );
        Ogre::ControllerManager& controllers = Ogre::ControllerManager::getSingleton();
        const Float32 timeFactor = controllers.getTimeFactor();
        controllers.setTimeFactor( 0.75f );
        ASSERT_FALSE( stage.IsCaptureFrozen() );
        stage.BeginCaptureFreeze();
        ASSERT_TRUE( stage.IsCaptureFrozen() && Near( 0.0f, controllers.getTimeFactor() ) );
        {
            CStageCaptureScope scope( stage );
            stage.BeginCaptureFreeze();
            stage.EndCaptureFreeze();
            ASSERT_TRUE( stage.IsCaptureFrozen() && Near( 0.0f, controllers.getTimeFactor() ) );
        }
        ASSERT_TRUE( stage.IsCaptureFrozen() && Near( 0.0f, controllers.getTimeFactor() ) );
        stage.EndCaptureFreeze();
        ASSERT_FALSE( stage.IsCaptureFrozen() );
        ASSERT_TRUE( Near( 0.75f, controllers.getTimeFactor() ) );
        // a call to end that has no begin changes nothing
        stage.EndCaptureFreeze();
        ASSERT_FALSE( stage.IsCaptureFrozen() && Near( 0.0f, controllers.getTimeFactor() ) );
        ASSERT_TRUE( Near( 0.75f, controllers.getTimeFactor() ) );

        // the time is that of the process: with two stages frozen it runs again when the last of them is released, in any order, also when a frozen stage goes
        {
            COgreWorkbenchStage second( "FreezeSecond" );
            stage.BeginCaptureFreeze();
            second.BeginCaptureFreeze();
            stage.EndCaptureFreeze();
            ASSERT_TRUE( Near( 0.0f, controllers.getTimeFactor() ) );
            second.EndCaptureFreeze();
            ASSERT_TRUE( Near( 0.75f, controllers.getTimeFactor() ) );
            second.BeginCaptureFreeze();
        }
        ASSERT_TRUE( Near( 0.75f, controllers.getTimeFactor() ) );
        controllers.setTimeFactor( timeFactor );

        // the objects the stage makes for its views are given back to it
        CIStageScene* scene = stage.CreateScene();
        ASSERT_TRUE( GUCEF_NULL != scene && !scene->IsLoaded() );
        stage.DestroyObject( scene );
        CIStageModel* model = stage.CreateModel();
        ASSERT_TRUE( GUCEF_NULL != model && !model->IsLoaded() && 0 == model->GetSubMeshCount() );
        stage.DestroyObject( model );
        CIStageMaterialPreview* preview = stage.CreateMaterialPreview();
        ASSERT_TRUE( GUCEF_NULL != preview );
        stage.DestroyObject( preview );
        stage.DestroyObject( GUCEF_NULL );

        concrete.GetContentNode()->detachObject( entity );
        concrete.GetSceneManager()->destroyEntity( entity );
        Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup( TestGroup );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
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

    GUCEF_TESTFW_TESTCASE( "Stage interface: the resource locations of the stage make the group of a mount outside the global pool, find, list and open its files, scope a place to a pack, read the material scripts once and drop the group" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "stageresources" );
        const CORE::CString script = BuildTestMaterialScript();
        ASSERT_TRUE( WriteTestFile( dir + "/scripts/test.material", script ) );
        ASSERT_TRUE( CORE::CreateDirs( dir + "/Textures" ) && WriteTestPng( dir + "/Textures/pic.png", 8, 4 ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avstageres", dir ) );
        CIStageResourceLocations& locations = mounter.GetResourceLocations();
        ASSERT_TRUE( &locations == &GetTestBackend().GetResourceLocations() && locations.IsAvailable() );

        // the group of the mount: the mount and the folder with assets as places, not in the global pool
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avstageres/Textures/pic.png", relative );
        ASSERT_TRUE( "AssetWorkbench/avstageres" == group && "Textures/pic.png" == relative );
        ASSERT_TRUE( locations.GroupExists( group ) && !locations.GroupExists( "AssetWorkbench/avstagenothing" ) );
        ASSERT_FALSE( Ogre::ResourceGroupManager::getSingleton().isResourceGroupInGlobalPool( group.STL_String() ) );

        // what the group holds
        ASSERT_TRUE( locations.Exists( group, "Textures/pic.png" ) && locations.Exists( group, "pic.png" ) );
        ASSERT_FALSE( locations.Exists( group, "Textures/nothing.png" ) );
        CORE::CString::StringVector names;
        locations.List( group, "Textures/*.png", names );
        ASSERT_TRUE( 1 == names.size() && "Textures/pic.png" == names[ 0 ] );
        locations.List( group, "Textures/*.dds", names );
        ASSERT_TRUE( names.empty() );
        CORE::CDynamicBuffer content;
        ASSERT_TRUE( locations.Open( group, "scripts/test.material", content ) );
        ASSERT_TRUE( script.Length() == content.GetDataSize() && 0 == memcmp( content.GetBufferPtr(), script.C_String(), content.GetDataSize() ) );

        // places are not added twice, a scoped place keeps the files of the group
        ASSERT_TRUE( locations.AddLocation( group, "avstageres/Textures", true ) && locations.AddLocation( group, "avstageres/Textures", true ) );
        ASSERT_TRUE( locations.AddScopedLocation( group, "avstageres", "Textures" ) && locations.AddScopedLocation( group, "avstageres", "Textures" ) );
        ASSERT_TRUE( mounter.AddScopedResourceLocation( "avstageres", "Textures" ) && locations.Exists( group, "Textures/pic.png" ) );

        // the material scripts of the folder of a file are read once; a script among cooked files is found by its name below the root
        ASSERT_TRUE( 1 == locations.LoadMaterialScriptsNear( group, "scripts/test.material" ) );
        ASSERT_TRUE( Ogre::MaterialManager::getSingleton().resourceExists( "TestRed", group.STL_String() ) );
        ASSERT_TRUE( 1 == locations.LoadMaterialScriptsNear( group, "scripts/test.material" ) );
        CORE::CString::StringVector cooked;
        cooked.push_back( "avstageres/scripts/test.material" );
        cooked.push_back( "avstageres/Textures/pic.png" );
        ASSERT_TRUE( 1 == locations.LoadCookedMaterialScripts( group, "avstageres", cooked ) );
        ASSERT_TRUE( 0 == locations.LoadCookedMaterialScripts( group, CORE::CString::Empty, cooked ) );
        ASSERT_TRUE( 0 == locations.LoadMaterialScriptsNear( group, "Textures/pic.png" ) );

        // the listings of the places are told to list again, and the group is dropped
        ASSERT_TRUE( locations.InvalidateListings( "avstageres" ) >= 1 );
        locations.RemoveGroup( group );
        ASSERT_FALSE( locations.GroupExists( group ) );
        locations.RemoveGroup( group );
        ASSERT_TRUE( mounter.InvalidateResourceGroup( "avstageres/Textures/pic.png" ) );
        ASSERT_TRUE( group == mounter.GetResourceGroup( "avstageres/Textures/pic.png", relative ) && locations.GroupExists( group ) );
        mounter.UnmountAll();
        ASSERT_FALSE( locations.GroupExists( group ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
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

    GUCEF_TESTFW_TESTCASE( "Stage interface: the image decoder of the stage gives the facts and the pictures of a PNG and of a block compressed DDS, the first picture alone, and refuses what it cannot read" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "stagedecoder" );
        ASSERT_TRUE( WriteTestPng( dir + "/pic.png", 8, 4 ) );
        ASSERT_TRUE( WriteTestDds( dir + "/block.dds", 8, 8, 0xF800 ) );
        ASSERT_TRUE( WriteTestFile( dir + "/broken.png", "this is not a picture" ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avstagedec", dir ) );
        CIStageImageDecoder& decoder = COgreStageImageDecoder::GetDefault();

        CStageDecodedImage image;
        CORE::CString problem;
        ASSERT_TRUE( decoder.Read( "avstagedec/pic.png", image, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( 8 == image.GetWidth() && 4 == image.GetHeight() && 1 == image.GetDepth() && 1 == image.GetFaceCount() && 1 == image.GetMipLevelCount() );
        ASSERT_TRUE( 8 * 4 * 4 == image.GetMemoryBytes() && !image.IsCompressed() && image.HasAlpha() && !image.IsCube() && !image.GetFormatName().IsNULLOrEmpty() );
        ASSERT_TRUE( STAGEBLOCKFORMAT_NONE == image.GetBlockFormat() && image.GetBlocks().empty() );
        ASSERT_TRUE( image.HasFrames() && 1 == image.GetFrames().size() && 1 == image.GetFrames()[ 0 ].size() );
        ASSERT_TRUE( PixelIs( image.GetFrames()[ 0 ][ 0 ], 0, 0, 255, 0, 0, 0 ) && PixelIs( image.GetFrames()[ 0 ][ 0 ], 7, 3, 0, 0, 255, 0 ) );

        // the compressed picture is decoded; the block format is known and the blocks are not kept
        ASSERT_TRUE( decoder.Read( "avstagedec/block.dds", image, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( CORE::CString( "PF_DXT1" ) == image.GetFormatName() && image.IsCompressed() && 8 == image.GetWidth() && 8 == image.GetHeight() && 4 * 8 == image.GetMemoryBytes() );
        ASSERT_TRUE( STAGEBLOCKFORMAT_BC1 == image.GetBlockFormat() && image.GetBlocks().empty() );
        ASSERT_TRUE( image.HasFrames() && PixelIs( image.GetFrames()[ 0 ][ 0 ], 0, 0, 255, 0, 0, 0 ) && PixelIs( image.GetFrames()[ 0 ][ 0 ], 7, 7, 255, 0, 0, 0 ) );

        // the first picture alone, the same one
        CStageDecodedImage first;
        ASSERT_TRUE( decoder.ReadFirstPicture( "avstagedec/block.dds", first, problem ) );
        ASSERT_TRUE( first.HasFrames() && 1 == first.GetFrames().size() && 1 == first.GetFrames()[ 0 ].size() && first.GetMipLevelCount() == image.GetMipLevelCount() );
        ASSERT_TRUE( PicturesEqual( first.GetFrames()[ 0 ][ 0 ], image.GetFrames()[ 0 ][ 0 ] ) );
        IMAGE::TPixelMapPtr pixels;
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( decoder, "avstagedec/block.dds", pixels, problem ) && PixelIs( pixels, 3, 3, 255, 0, 0, 0 ) );
        ASSERT_TRUE( CWorkbenchImageReader::ReadPixelMap( "avstagedec/pic.png", pixels, problem ) && 8 == pixels->GetWidthInPixels() && 4 == pixels->GetHeightInPixels() );

        // what no codec reads, and a file that is not there
        ASSERT_FALSE( decoder.Read( "avstagedec/broken.png", image, problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() && !image.HasFrames() );
        ASSERT_FALSE( decoder.ReadFirstPicture( "avstagedec/broken.png", image, problem ) );
        ASSERT_FALSE( decoder.Read( "avstagedec/nothing.png", image, problem ) );
        ASSERT_FALSE( CWorkbenchImageReader::ReadPixelMap( decoder, "avstagedec/nothing.png", pixels, problem ) || !pixels.IsNULL() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const CookedPictureGroup = "AssetWorkbenchStageOGRE_TestApp_Compressors";
const char* const CookedPictureFormats[] = { "BC1", "BC3", "BC4", "BC5", "BC7", "ETC2_RGB", "ETC2_RGBA", "ASTC_4x4", "ASTC_5x5", "ASTC_6x6" };
const UInt32 CookedPictureFormatCount = (UInt32) ( sizeof( CookedPictureFormats ) / sizeof( CookedPictureFormats[ 0 ] ) );

/** The name of the texture file of a format of the cookers */
CORE::CString
GetCookedPictureName( UInt32 format )
{GUCEF_TRACE;

    const CORE::CString name( CookedPictureFormats[ format ] );
    return name + "." + ASSETCONVERTER::CTextureEncoder::GetContainer( name, "dds" );
}

/** The files the cookers write of one ramp, in every block format, in a folder of the disk */
bool
WriteCookedPictures( const CORE::CString& dir )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const char* const plugins[ 4 ] = { "imgcompresspluginSQUISH", "imgcompresspluginBC7ENC", "imgcompresspluginETCPAK", "imgcompresspluginASTCENC" };
    for ( UInt32 i=0; i<4; ++i )
    {
        const CORE::CString path = CORE::CString( "$MODULEDIR$/" ) + plugins[ i ];
        if ( !pluginControl.AddPluginFromDir( path + "_d", CookedPictureGroup, true ) && !pluginControl.AddPluginFromDir( path, CookedPictureGroup, true ) )
            return false;
    }
    GUCEF::vector< UInt8 > ramp( 32 * 24 * 4, 255 );
    for ( UInt32 i=0; i<32*24; ++i )
        ramp[ i * 4 ] = ramp[ i * 4 + 1 ] = ramp[ i * 4 + 2 ] = (UInt8) ( ( i % 32 ) * 8 );
    const IMAGE::CPixelMap picture( &ramp[ 0 ], 32, 24, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 );
    for ( UInt32 f=0; f<CookedPictureFormatCount; ++f )
    {
        ASSETCONVERTER::CTextureEncodeSettings settings;
        settings.m_format = CookedPictureFormats[ f ];
        settings.m_container = ASSETCONVERTER::CTextureEncoder::GetContainer( settings.m_format, "dds" );
        CORE::CDynamicBuffer file;
        CORE::CString problem;
        bool isWritten = ASSETCONVERTER::CTextureEncoder::Encode( picture, settings, file, problem );
        if ( isWritten )
        {
            CORE::CFileAccess access( dir + "/" + GetCookedPictureName( f ), "wb" );
            isWritten = access.IsValid() && file.GetDataSize() == access.Write( file.GetConstBufferPtr(), 1, file.GetDataSize() );
        }
        if ( !isWritten )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "The texture " << GetCookedPictureName( f ) << " cannot be written: " << problem );
            return false;
        }
    }
    return true;
}

/** Whether the decoder of a stage gives the ramp of each of the files */
bool
AreCookedPicturesRead( CIStageImageDecoder& decoder, const CORE::CString& vfsDir )
{GUCEF_TRACE;

    bool isRead = true;
    for ( UInt32 f=0; f<CookedPictureFormatCount; ++f )
    {
        CStageDecodedImage image;
        CORE::CString problem;
        IMAGE::TPixelMapPtr pixels;
        const CORE::CString path = vfsDir + "/" + GetCookedPictureName( f );
        UInt32 largest = 255;
        if ( decoder.Read( path, image, problem ) && 6 == image.GetMipLevelCount() && CWorkbenchImageReader::ReadPixelMap( decoder, path, pixels, problem ) &&
             !pixels.IsNULL() && 32 == pixels->GetWidthInPixels() && 24 == pixels->GetHeightInPixels() )
        {
            largest = 0;
            const UInt8* texels = static_cast< const UInt8* >( pixels->GetDataPtr() );
            for ( UInt32 i=0; i<32*24; ++i )
            {
                const Int32 difference = (Int32) texels[ i * 4 ] - (Int32) ( ( i % 32 ) * 8 );
                const UInt32 distance = (UInt32) ( difference < 0 ? -difference : difference );
                largest = distance > largest ? distance : largest;
            }
        }
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The texture " << path << " is " << image.GetFormatName() << " with " << image.GetMipLevelCount() << " levels, the largest difference of a texel is " << largest << " " << problem );
        isRead = isRead && largest <= 12;
    }
    return isRead;
}

}

/*-------------------------------------------------------------------------*/

static void
TestImageDecoderReadsCookedTextures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage interface: the image decoder of the stage reads the textures of the cookers in every block format" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "stagecookedtextures" );
        ASSERT_TRUE( WriteCookedPictures( dir ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avstagecooked", dir ) );
        ASSERT_TRUE( AreCookedPicturesRead( COgreStageImageDecoder::GetDefault(), "avstagecooked" ) );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( CookedPictureGroup );
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMaterialPreview( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage interface: the stage makes material previews and takes them back, a preview shows the materials of a script of a group or of a file on each shape, describes and edits its material, places, hides and measures its shape, and clears" )
    try
    {
        if ( !HaveWindow() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        const CORE::CString dir = MakeCleanTestDir( "stagematerialpreview" );
        ASSERT_TRUE( WriteTestFile( dir + "/scripts/test.material", BuildTestMaterialScript() ) );
        ASSERT_TRUE( WriteTestFile( dir + "/scripts/crate.mtl", "newmtl Blue\nKd 0 0 1\nKa 0 0 0.2\nNs 12\n" ) );
        ASSERT_TRUE( WriteTestPng( dir + "/scripts/checker.png", 8, 8 ) );
        CAssetMounter mounter;
        ASSERT_TRUE( mounter.Mount( "avmatprev", dir ) );
        CORE::CString relative;
        const CORE::CString group = mounter.GetResourceGroup( "avmatprev/scripts/test.material", relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() && "scripts/test.material" == relative );

        CAssetCapture capture( GetMainTestWindow(), GetOgreTestBackend() );
        ASSERT_TRUE( PrepareEmptyStage( capture ) );
        CIWorkbenchStage& stage = OgreStageOf( capture );

        // the stage makes one preview per call and takes it back; one that is not given back goes with the stage
        CIStageMaterialPreview* preview = stage.CreateMaterialPreview();
        CIStageMaterialPreview* second = stage.CreateMaterialPreview();
        CIStageMaterialPreview* leftover = stage.CreateMaterialPreview();
        ASSERT_TRUE( GUCEF_NULL != preview && GUCEF_NULL != second && GUCEF_NULL != leftover && preview != second && second != leftover );
        stage.DestroyObject( second );
        ASSERT_TRUE( "ogre-material" == preview->GetAdjustmentKind() );

        // nothing shown: no extent, no material in the inspector
        GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
        ASSERT_FALSE( preview->GetWorldBounds( bounds ) );
        CORE::CDataNode data;
        preview->WriteInspectorData( data );
        ASSERT_TRUE( "Material" == data.GetName() && GUCEF_NULL == data.FindChild( "Pass" ) );
        ASSERT_FALSE( preview->ApplyProperty( "Pass@Diffuse", "0,255,0,255" ) );

        // the script of a group: its materials are named, the first is shown on a sphere of the extent Ogre gives it
        CORE::CString::StringVector names;
        ASSERT_TRUE( preview->ShowScript( group, relative, STAGEPRIMITIVE_SPHERE, names ) );
        ASSERT_TRUE( 2 == names.size() && "TestRed" == names[ 0 ] && "TestTextured" == names[ 1 ] );
        ASSERT_TRUE( preview->GetWorldBounds( bounds ) && !bounds.IsEmpty() );
        const Float32 sphereDepth = bounds.max.z - bounds.min.z;
        ASSERT_TRUE( sphereDepth > 50.0f && Near( bounds.max.x + bounds.min.x, 0.0f, 0.1f ) );
        preview->WriteInspectorData( data = CORE::CDataNode() );
        ASSERT_TRUE( "TestRed" == data.GetAttributeValue( "Name" ).AsString() );
        const CORE::CDataNode* general = data.FindChild( "General" );
        ASSERT_TRUE( GUCEF_NULL != general && "Sphere" == general->GetAttributeValue( "Shape" ).AsString() && "TestRed, TestTextured" == general->GetAttributeValue( "InScript" ).AsString() );
        const CORE::CDataNode* pass = data.FindChild( "Pass" );
        ASSERT_TRUE( GUCEF_NULL != pass && "255,0,0,255" == pass->GetAttributeValue( "Diffuse" ).AsString() && "12.5" == pass->GetAttributeValue( "Shininess" ).AsString() );

        // the shapes: a plane has no depth, a cube is as deep as it is wide
        ASSERT_TRUE( preview->Show( group, "TestRed", STAGEPRIMITIVE_PLANE ) && preview->GetWorldBounds( bounds ) );
        ASSERT_TRUE( bounds.max.z - bounds.min.z < 1.0f && bounds.max.x - bounds.min.x > 50.0f );
        ASSERT_TRUE( preview->Show( group, "TestTextured", STAGEPRIMITIVE_CUBE ) && preview->GetWorldBounds( bounds ) );
        ASSERT_TRUE( Near( bounds.max.z - bounds.min.z, bounds.max.x - bounds.min.x, 0.1f ) && bounds.max.z - bounds.min.z > 50.0f );
        preview->WriteInspectorData( data = CORE::CDataNode() );
        const CORE::CDataNode* textures = data.FindChild( "Textures" );
        ASSERT_TRUE( GUCEF_NULL != textures && "checker.png" == textures->FindChild( "Slot0" )->GetAttributeValue( "Texture" ).AsString() );
        ASSERT_TRUE( "Cube" == data.FindChild( "General" )->GetAttributeValue( "Shape" ).AsString() );
        ASSERT_FALSE( preview->Show( group, "NoSuchMaterial", STAGEPRIMITIVE_SPHERE ) );
        ASSERT_FALSE( preview->Show( group, "TestRed", STAGEPRIMITIVE_COUNT ) );
        ASSERT_FALSE( preview->ShowScript( group, "scripts/nothing.material", STAGEPRIMITIVE_SPHERE, names ) || !names.empty() );

        // the rows the inspector offers and the edits of them, on the material of the engine
        GUI::CPropertyInspectorForm::TDescriptorMap descriptors;
        preview->GetInspectorDescriptors( descriptors );
        ASSERT_TRUE( 8 == descriptors.size() && descriptors.find( "Pass@Culling" ) != descriptors.end() && GUI::CPropertyRowDescriptor::VALUETYPE_COLOUR == descriptors[ "Pass@Diffuse" ].type );
        ASSERT_TRUE( preview->ShowScript( group, relative, STAGEPRIMITIVE_SPHERE, names ) );
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( "TestRed", group.STL_String() );
        ASSERT_TRUE( (bool) material );
        ASSERT_TRUE( preview->ApplyProperty( "Pass@Diffuse", "0,255,0,255" ) && fabsf( material->getTechnique( 0 )->getPass( 0 )->getDiffuse().g - 1.0f ) < 1e-3f );
        ASSERT_TRUE( preview->ApplyProperty( "Pass@Shininess", "64" ) && fabsf( material->getTechnique( 0 )->getPass( 0 )->getShininess() - 64.0f ) < 1e-3f );
        ASSERT_TRUE( preview->ApplyProperty( "Pass@Lighting", "false" ) && !material->getTechnique( 0 )->getPass( 0 )->getLightingEnabled() );
        ASSERT_TRUE( preview->ApplyProperty( "Pass@Culling", "Anticlockwise" ) && Ogre::CULL_ANTICLOCKWISE == material->getTechnique( 0 )->getPass( 0 )->getCullingMode() );
        ASSERT_FALSE( preview->ApplyProperty( "Pass@Nothing", "1" ) );

        // placed, hidden and shown: the shape follows its transform, and a hidden shape draws nothing
        COgreStageMaterialPreview& ogrePreview = *static_cast< COgreStageMaterialPreview* >( preview );
        ASSERT_TRUE( preview->GetWorldBounds( bounds ) );
        const Float32 centreBefore = 0.5f * ( bounds.min.x + bounds.max.x );
        const Float32 widthBefore = bounds.max.x - bounds.min.x;
        MATH::CTTransform3D< Float32 > placed;
        placed.position = MATH::CTVector3D< Float32 >( 30.0f, 0.0f, 0.0f );
        placed.scale = MATH::CTVector3D< Float32 >( 2.0f, 2.0f, 2.0f );
        preview->SetTransform( placed );
        ASSERT_TRUE( preview->GetWorldBounds( bounds ) );
        ASSERT_TRUE( Near( 0.5f * ( bounds.min.x + bounds.max.x ), centreBefore + 30.0f, 0.1f ) && Near( bounds.max.x - bounds.min.x, 2.0f * widthBefore, 0.1f ) );
        preview->SetTransform( MATH::CTTransform3D< Float32 >() );
        ASSERT_TRUE( preview->GetWorldBounds( bounds ) && Near( 0.5f * ( bounds.min.x + bounds.max.x ), centreBefore, 0.1f ) );

        COrbitController controller;
        ogrePreview.GetModelView().FrameInController( controller );
        stage.ApplyController( controller );
        IMAGE::TPixelMapPtr picture;
        ASSERT_TRUE( capture.RenderStage( picture ) );
        ASSERT_FALSE( PixelNear( picture, (Int32) StageSize / 2, (Int32) StageSize / 2, 0, 0, 0, 5 ) );
        preview->SetVisible( false );
        ASSERT_TRUE( capture.RenderStage( picture ) && PixelNear( picture, (Int32) StageSize / 2, (Int32) StageSize / 2, 0, 0, 0, 5 ) );
        preview->SetVisible( true );
        ASSERT_TRUE( capture.RenderStage( picture ) && !PixelNear( picture, (Int32) StageSize / 2, (Int32) StageSize / 2, 0, 0, 0, 5 ) );

        // a file of the VFS: its folder is a group of its own that goes with the next clear
        ASSERT_FALSE( preview->ShowFile( "nofolder.material", STAGEPRIMITIVE_SPHERE ) );
        ASSERT_TRUE( preview->ShowFile( "avmatprev/scripts/test.material", STAGEPRIMITIVE_CUBE ) );
        preview->WriteInspectorData( data = CORE::CDataNode() );
        ASSERT_TRUE( "TestRed" == data.GetAttributeValue( "Name" ).AsString() && "Cube" == data.FindChild( "General" )->GetAttributeValue( "Shape" ).AsString() );
        ASSERT_TRUE( preview->GetWorldBounds( bounds ) );
        ASSERT_TRUE( preview->ShowFile( "avmatprev/scripts/crate.mtl", STAGEPRIMITIVE_PLANE ) );
        preview->WriteInspectorData( data = CORE::CDataNode() );
        ASSERT_TRUE( "crate.mtl/Blue" == data.GetAttributeValue( "Name" ).AsString() );
        ASSERT_FALSE( preview->ShowFile( "avmatprev/scripts/missing.material", STAGEPRIMITIVE_PLANE ) );
        ASSERT_FALSE( preview->GetWorldBounds( bounds ) );
        ASSERT_TRUE( preview->ShowFile( "avmatprev/scripts/test.material", STAGEPRIMITIVE_SPHERE ) );
        UInt32 fileGroups = 0;
        Ogre::StringVector groups = Ogre::ResourceGroupManager::getSingleton().getResourceGroups();
        for ( size_t i=0; i<groups.size(); ++i )
            fileGroups += CORE::CString( groups[ i ] ).HasSubstr( "AssetWorkbench/MaterialFile", true ) >= 0 ? 1 : 0;
        ASSERT_TRUE( 1 == fileGroups );
        preview->Clear();
        ASSERT_FALSE( preview->GetWorldBounds( bounds ) );
        fileGroups = 0;
        groups = Ogre::ResourceGroupManager::getSingleton().getResourceGroups();
        for ( size_t i=0; i<groups.size(); ++i )
            fileGroups += CORE::CString( groups[ i ] ).HasSubstr( "AssetWorkbench/MaterialFile", true ) >= 0 ? 1 : 0;
        ASSERT_TRUE( 0 == fileGroups );

        // the view of the workbench keeps its choices and lets the stage make and release the preview
        {
            CMaterialView view( OgreStageOf( capture ) );
            ASSERT_TRUE( view.LoadScript( group, relative ) && view.GetPreview().IsLoaded() );
            ASSERT_TRUE( &view.GetPreviewObject() != preview && "ogre-material" == view.GetPreviewObject().GetAdjustmentKind() );
            ASSERT_TRUE( view.GetPreviewObject().GetWorldBounds( bounds ) );
            view.SetShape( CMaterialView::SHAPE_PLANE );
            ASSERT_TRUE( view.GetPreviewObject().GetWorldBounds( bounds ) && bounds.max.z - bounds.min.z < 1.0f );
        }
        stage.DestroyObject( preview );
        mounter.UnmountAll();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Stage interface: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestCheckerPicture( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Stage interface: the picture of the UV checker is made on a pixel map without an engine: 256 x 256 RGBA, 8 x 8 cells, dark to light in u, red to green in v" )
    try
    {
        const IMAGE::TPixelMapPtr picture = CWorkbenchMaterials::MakeCheckerPicture();
        ASSERT_TRUE( !picture.IsNULL() && 256 == picture->GetWidthInPixels() && 256 == picture->GetHeightInPixels() );
        ASSERT_TRUE( IMAGE::PSF_RGBA == picture->GetPixelStorageFormat() && DATATYPE_UINT8 == picture->GetPixelComponentDataType() && 256 * 256 * 4 == picture->GetTotalSizeInBytes() );

        // a light cell at the origin, the dark cells beside it, a light cell in the far corner
        ASSERT_TRUE( PixelNear( picture, 0, 0, 89, 89, 114, 1 ) );
        ASSERT_TRUE( PixelNear( picture, 32, 0, 60, 49, 63, 1 ) && PixelNear( picture, 0, 32, 49, 60, 63, 1 ) );
        ASSERT_TRUE( PixelNear( picture, 31, 31, 109, 109, 114, 1 ) && PixelNear( picture, 32, 32, 109, 109, 114, 1 ) );
        ASSERT_TRUE( PixelNear( picture, 128, 64, 172, 130, 114, 1 ) && PixelNear( picture, 255, 255, 254, 254, 114, 1 ) );

        // every pixel is opaque, and a light cell differs from a dark one
        bool opaque = true;
        const UInt8* data = static_cast< const UInt8* >( picture->GetDataPtr() );
        for ( UInt32 i=0; i<256*256; ++i )
            opaque = opaque && 255 == data[ i * 4 + 3 ];
        ASSERT_TRUE( opaque );
        ASSERT_FALSE( PixelNear( picture, 16, 16, 60, 49, 63, 8 ) );

        // two pictures are the same
        ASSERT_TRUE( PicturesEqual( picture, CWorkbenchMaterials::MakeCheckerPicture() ) );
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
PerformAssetWorkbenchStageInterfaceTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.StageInterface" );

    TestSurfaceAndCamera();
    TestLineSets();
    TestDebugOverlays();
    TestContentInfoAndFreeze();
    TestResourceLocations();
    TestImageDecoder();
    TestImageDecoderReadsCookedTextures();
    TestMaterialPreview();
    TestCheckerPicture();
}

/*-------------------------------------------------------------------------*/
