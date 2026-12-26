/*
 *  AssetWorkbenchStageConformance_TestApp: Tests of the inspection of the surface of a model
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

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_MT_DVMTOSWRAP_H
#include "gucefMT_dvmtoswrap.h"
#define GUCEF_MT_DVMTOSWRAP_H
#endif /* GUCEF_MT_DVMTOSWRAP_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef ASSETWORKBENCHLIB_H
#include "AssetWorkbenchLib.h"
#define ASSETWORKBENCHLIB_H
#endif /* ASSETWORKBENCHLIB_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchSurfaceInspection.h"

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

const char* const PluginGroup = "SurfaceInspectionConverters";

/** The converter plugins that a reduction and the view of its result need, loaded for the time of the tests */
bool
LoadConverterPlugins( void )
{GUCEF_TRACE;

    const char* const plugins[] = { "assetpluginGLTF", "assetcookerOGRE", "assetcookerOGRENEXT" };
    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    for ( UInt32 p=0; p<3; ++p )
        if ( !pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + plugins[ p ] + "_d", PluginGroup, true ) &&
             !pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + plugins[ p ], PluginGroup, true ) )
            return false;
    return true;
}
/*-------------------------------------------------------------------------*/
/** The ball of the tests with the checker as its texture */
CORE::CString
BuildTexturedBallGltf( void )
{GUCEF_TRACE;

    return BuildTestBallGltf().ReplaceSubstr( "\"pbrMetallicRoughness\":{", "\"pbrMetallicRoughness\":{\"baseColorTexture\":{\"index\":0}," )
                              .ReplaceSubstr( "\"accessors\":", "\"textures\":[{\"source\":0}],\"images\":[{\"uri\":\"checker.png\"}],\"accessors\":" );
}
/*-------------------------------------------------------------------------*/
/** How many wide green shapes the picture has beside each other: the models in the view of the importance, not the axis and the legend */
UInt32
CountGreenShapes( const IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    UInt32 shapes = 0;
    UInt32 columns = 0;
    for ( UInt32 x=0; !pixels.IsNULL() && x<=pixels->GetWidthInPixels(); ++x )
    {
        UInt32 green = 0;
        for ( UInt32 y=0; x<pixels->GetWidthInPixels() && y<pixels->GetHeightInPixels(); ++y )
        {
            UInt8 rgba[ 4 ];
            GetPixel( pixels, (Int32) x, (Int32) y, rgba );
            if ( rgba[ 1 ] > rgba[ 0 ] + 50 && rgba[ 1 ] > rgba[ 2 ] + 50 )
                ++green;
        }
        columns = green > 30 ? columns + 1 : 0;
        if ( 20 == columns )
            ++shapes;
    }
    return shapes;
}
/*-------------------------------------------------------------------------*/
/** The workbench in the window of the tests with a folder that holds the ball with a texture */
class CInspectionFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    explicit CInspectionFixture( const CORE::CString& name )
        : contextPtr()
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , ready( false )
    {GUCEF_TRACE;

        if ( GetMainTestWindow().IsNULL() )
            return;
        dir = MakeCleanTestDir( name );
        if ( !WriteTestFile( dir + "/ball.gltf", BuildTexturedBallGltf() ) || !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestPng( dir + "/checker.png", 64, 64 ) || !mounter.Mount( "avinspect", dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter, &GetTestBackend() );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CInspectionFixture()
    {GUCEF_TRACE;

        if ( GUCEF_NULL != shell )
        {
            shell->Shutdown();
            GUCEF_DELETE shell;
        }
        contextPtr.Unlink();
        if ( GUCEF_NULL != capture )
        {
            capture->Shutdown();
            GUCEF_DELETE capture;
        }
        mounter.UnmountAll();
    }

    /** Frames until nothing is under way, half a minute at most */
    bool Settle( void )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<6000 && shell->IsBusy(); ++i )
        {
            Frame();
            MT::PrecisionDelay( 5 );
        }
        return !shell->IsBusy();
    }

    IMAGE::TPixelMapPtr Frame( void )
    {GUCEF_TRACE;

        IMAGE::TPixelMapPtr pixels;
        shell->Update( 5 );
        RenderTestWindowFrame( &pixels );
        return pixels;
    }

    UInt32 GetTriangles( void ) const { return shell->GetModelView().GetStatistics().triangleCount; }
};
/*-------------------------------------------------------------------------*/
bool
IsNear( Float32 a, Float32 b )
{GUCEF_TRACE;

    return fabsf( a - b ) < 0.001f;
}

} // namespace

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                              //
//                                                                         //
//-------------------------------------------------------------------------*/

static void
TestInspectReducedModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Surface: the source stands beside the reduced model, every view is painted for both, and closing the form shows the model as it was" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CInspectionFixture fixture( "surface_reduced" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchShell& shell = *fixture.shell;
        CWorkbenchSurfaceInspection& inspection = *shell.GetSurfaceInspection();
        CWorkbenchReduction& reduction = *shell.GetReduction();
        CORE::CString problem;
        ASSERT_FALSE( inspection.OpenForm( problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        ASSERT_TRUE( shell.OpenAsset( "avinspect/ball.gltf" ) );

        // without a result the source alone
        ASSERT_TRUE( shell.ExecuteAction( "InspectSurface" ) && fixture.Settle() );
        ASSERT_TRUE( inspection.IsFormShown() && inspection.IsActive() && inspection.GetProblem().IsNULLOrEmpty() );
        const CSurfaceInspectionView& models = inspection.GetStageModels();
        ASSERT_TRUE( models.HasModel( CSurfaceInspectionJob::SIDE_SOURCE ) && !models.HasModel( CSurfaceInspectionJob::SIDE_RESULT ) && !models.IsSideBySide() );

        // a reduction is taken up while the form is open
        CORE::CDataNode settings;
        CORE::CDataNode transfer;
        ASSERT_TRUE( CWorkbenchReduction::MakeSettings( "10%", CORE::CString::Empty, "off", settings, problem ) );
        ASSERT_TRUE( CWorkbenchReduction::MakeTransferSettings( "newLayout", "256", "0.02", transfer, problem ) );
        ASSERT_TRUE( reduction.Reduce( settings, transfer, problem ) && fixture.Settle() && reduction.HasResult() );
        ASSERT_TRUE( 1 == reduction.GetTransferReport().GetTextureSets().size() );
        if ( !reduction.GetTransferReport().GetTextureSets().empty() )
        {
            const CSurfaceTransferReport::CTextureSet& set = reduction.GetTransferReport().GetTextureSets()[ 0 ];
            ASSERT_TRUE( "newLayout" == set.GetMethod() && 256 == set.GetTextureSize() && set.GetIslands() > 0 );
        }
        ASSERT_TRUE( models.IsSideBySide() && inspection.GetProblem().IsNULLOrEmpty() );
        Float32 left[ 3 ], right[ 3 ];
        models.GetOffset( CSurfaceInspectionJob::SIDE_SOURCE, left[ 0 ], left[ 1 ], left[ 2 ] );
        models.GetOffset( CSurfaceInspectionJob::SIDE_RESULT, right[ 0 ], right[ 1 ], right[ 2 ] );
        const Float32 yaw = shell.GetController().GetYaw();
        const Float32 across = ( right[ 0 ] - left[ 0 ] ) * cosf( yaw ) - ( right[ 2 ] - left[ 2 ] ) * sinf( yaw );
        ASSERT_TRUE( across > 2.0f );

        const CSurfacePainter::EView views[ 4 ] = { CSurfacePainter::VIEW_DENSITY, CSurfacePainter::VIEW_ISLANDS, CSurfacePainter::VIEW_MISSED, CSurfacePainter::VIEW_IMPORTANCE };
        for ( UInt32 v=0; v<4; ++v )
        {
            ASSERT_TRUE( inspection.SetView( views[ v ], problem ) && fixture.Settle() );
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "SurfaceInspection: " << CSurfacePainter::GetViewName( views[ v ] ) << ": " << inspection.GetReport() );
            ASSERT_TRUE( inspection.GetProblem().IsNULLOrEmpty() && models.IsSideBySide() );
            const CSurfacePainter::CFacts* const source = inspection.GetFacts( CSurfaceInspectionJob::SIDE_SOURCE );
            const CSurfacePainter::CFacts* const result = inspection.GetFacts( CSurfaceInspectionJob::SIDE_RESULT );
            ASSERT_TRUE( GUCEF_NULL != source && GUCEF_NULL != result && source->triangles > 5 * result->triangles );
            if ( GUCEF_NULL != result && CSurfacePainter::VIEW_DENSITY == views[ v ] )
                ASSERT_TRUE( result->medianDensity > source->medianDensity && IsNear( result->usedDensity, source->usedDensity ) );
            if ( GUCEF_NULL != result && CSurfacePainter::VIEW_ISLANDS == views[ v ] )
                ASSERT_TRUE( 1 == source->islands && result->islands > 1 );
            const IMAGE::TPixelMapPtr pixels = fixture.Frame();
            if ( CSurfacePainter::VIEW_IMPORTANCE == views[ v ] )
                ASSERT_TRUE( 2 == CountGreenShapes( pixels ) );
        }

        // the cameras of the comparison
        const Float32 distance = inspection.GetPlaces().distances[ 1 ];
        ASSERT_TRUE( inspection.LookFrom( 1, 0, 2, problem ) );
        fixture.Frame();
        ASSERT_TRUE( IsNear( shell.GetController().GetDistance(), distance ) && 1 == inspection.GetDistance() && 2 == inspection.GetDirection() );
        ASSERT_FALSE( inspection.LookFrom( 99, 0, 0, problem ) );
        shell.GetController().SetDistance( 5.0f );
        fixture.Frame();
        fixture.Frame();
        ASSERT_TRUE( -1 == inspection.GetDistance() );

        // a model alone, and a part that is picked; the model is no item of a project
        inspection.SetShown( CSurfaceInspectionView::SHOWN_RESULT );
        ASSERT_TRUE( !models.IsSideBySide() );
        ASSERT_TRUE( !inspection.GetParts().empty() && inspection.PickPart( 0, problem ) && fixture.Settle() );
        ASSERT_TRUE( 0 == inspection.GetPickedPart() && !inspection.CanSetParts() );
        ASSERT_FALSE( inspection.SetPartImportance( CModelPartImportance::CPart::KIND_NODE, "Ball", 2.0f, problem ) );

        CSurfaceInspectionForm& form = *inspection.GetForm();
        ASSERT_TRUE( form.Press( CSurfaceInspectionForm::ActionTurn ) );
        ASSERT_FALSE( form.Press( CSurfaceInspectionForm::ActionSetPart ) );
        ASSERT_TRUE( form.Press( CSurfaceInspectionForm::ActionClose ) );
        fixture.Frame();
        ASSERT_TRUE( !inspection.IsFormShown() && !inspection.IsActive() && !models.IsLoaded() && reduction.IsReducedShown() );

        // another asset takes the inspection to itself
        ASSERT_TRUE( inspection.OpenForm( problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( fixture.Settle() && inspection.IsFormShown() && inspection.IsActive() );
        ASSERT_TRUE( shell.OpenAsset( "avinspect/model.gltf" ) && fixture.Settle() );
        fixture.Frame();
        ASSERT_TRUE( inspection.IsActive() && "avinspect/model.gltf" == inspection.GetSubject().GetSource() && !models.HasModel( CSurfaceInspectionJob::SIDE_RESULT ) );
        shell.StartJointEdit( CRigEditSession::MODE_BIND );
        ASSERT_TRUE( !inspection.IsFormShown() );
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
void
PerformAssetWorkbenchSurfaceInspectionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.SurfaceInspection" );
    if ( !LoadConverterPlugins() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "The converter plugins of the surface inspection tests cannot be loaded" );
    }
    TestInspectReducedModel();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PluginGroup );
}

/*-------------------------------------------------------------------------*/
