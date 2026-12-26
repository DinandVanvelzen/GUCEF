/*
 *  AssetWorkbenchStageConformance_TestApp: tests that the stages of the asset workbench behave the same on every engine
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

#ifndef ASSETCONVERTERLIB_CCANONICALJSON_H
#include "AssetConverterLib_CCanonicalJson.h"
#define ASSETCONVERTERLIB_CCANONICALJSON_H
#endif /* ASSETCONVERTERLIB_CCANONICALJSON_H ? */

#ifndef ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#include "AssetConverterLib_CSimplifyMeshesPostProcessor.h"
#define ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H
#endif /* ASSETCONVERTERLIB_CSIMPLIFYMESHESPOSTPROCESSOR_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchReduction.h"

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

const char* const PluginGroup = "ReductionConverters";

/** The converter plugins a reduction and the view of its result need, loaded for the time of the tests */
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
/** The workbench in the window of the tests with a folder that holds the ball */
class CReductionFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    explicit CReductionFixture( const CORE::CString& name )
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
        if ( !WriteTestFile( dir + "/ball.gltf", BuildTestBallGltf() ) || !WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) || !WriteTestPng( dir + "/checker.png", 8, 8 ) || !mounter.Mount( "avreduce", dir ) )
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

    ~CReductionFixture()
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

    /** Frames until the reduction is over, half a minute at most */
    bool Settle( void )
    {GUCEF_TRACE;

        for ( UInt32 i=0; i<6000 && shell->GetReduction()->IsBusy(); ++i )
        {
            Frame();
            MT::PrecisionDelay( 5 );
        }
        return !shell->GetReduction()->IsBusy();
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

/** Whether the form is a visible part of the host of the 3D view and within its place */
static bool
IsOverView( CReductionFixture& fixture, const CMeshReductionForm& form )
{GUCEF_TRACE;

    const GUI::CWidget* view = fixture.shell->GetStageView().GetHost();
    const GUI::CWidget* host = GUCEF_NULL != form.GetRootWidget() ? form.GetRootWidget()->GetParentWidget() : GUCEF_NULL;
    if ( GUCEF_NULL == view || GUCEF_NULL == host || host->GetParentWidget() != view )
        return false;
    const GUI::CRect& outer = view->GetRect();
    const GUI::CRect& inner = host->GetRect();
    return inner.left >= outer.left && inner.top >= outer.top && inner.left + inner.width <= outer.left + outer.width;
}

/*-------------------------------------------------------------------------*/

static void
TestReduceShownModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Reduction: the form reduces the shown model, switches between the original and the reduced one with the camera as it is, saves a copy and leaves the source as it was" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CReductionFixture fixture( "reduce_shown" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchReduction& reduction = *fixture.shell->GetReduction();
        CORE::CString problem;
        ASSERT_FALSE( reduction.OpenForm( problem ) );
        ASSERT_TRUE( !problem.IsNULLOrEmpty() );
        ASSERT_TRUE( fixture.shell->OpenAsset( "avreduce/ball.gltf" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString hash = vfs.GetFileHash( "avreduce/ball.gltf" );
        ASSERT_TRUE( TestBallTriangleCount == fixture.GetTriangles() );

        ASSERT_TRUE( fixture.shell->ExecuteAction( "ReduceMesh" ) && reduction.IsFormShown() );
        CMeshReductionForm& form = *reduction.GetForm();
        fixture.Frame();
        // the form is over the 3D view, wherever a mode of the workbench has that
        ASSERT_TRUE( IsOverView( fixture, form ) );
        const CORE::CString modes[ 3 ] = { CAnimatorWorkspace::WorkspaceId, CRiggingWorkspace::WorkspaceId, CCatalogWorkspace::WorkspaceId };
        for ( UInt32 m=0; m<3; ++m )
        {
            fixture.shell->GetFrame()->GetWorkspaces().SwitchTo( modes[ m ] );
            fixture.Frame();
            fixture.Frame();
            ASSERT_TRUE( reduction.IsFormShown() && IsOverView( fixture, form ) );
        }
        // the buttons that need a result cannot be pressed yet
        ASSERT_FALSE( form.Press( CMeshReductionForm::ActionToggle ) || form.Press( CMeshReductionForm::ActionSave ) || form.Press( CMeshReductionForm::ActionKeep ) );
        form.SetFields( "nothing", CORE::CString::Empty, "auto" );
        ASSERT_TRUE( form.Press( CMeshReductionForm::ActionReduce ) && !reduction.IsBusy() && !form.GetStatus().IsNULLOrEmpty() );

        COrbitController& controller = fixture.shell->GetController();
        controller.SetAngles( 0.7f, 0.3f );
        controller.SetDistance( 4.0f );
        const COrbitController::SCameraState camera = controller.GetState();
        form.SetFields( "25%", CORE::CString::Empty, "off" );
        ASSERT_TRUE( form.Press( CMeshReductionForm::ActionReduce ) && reduction.IsBusy() );
        ASSERT_FALSE( form.Press( CMeshReductionForm::ActionReduce ) );
        ASSERT_TRUE( fixture.Settle() );
        ASSERT_TRUE( reduction.HasResult() && reduction.IsReducedShown() && reduction.GetProblem().IsNULLOrEmpty() );
        ASSERT_TRUE( TestBallTriangleCount == reduction.GetOriginalTriangles() );
        ASSERT_TRUE( reduction.GetReducedTriangles() <= TestBallTriangleCount / 4 && reduction.GetReducedTriangles() > TestBallTriangleCount / 5 );
        ASSERT_TRUE( reduction.GetReducedTriangles() == fixture.GetTriangles() && !reduction.GetReductions().empty() );
        ASSERT_TRUE( "avreduce/ball.gltf" == CAssetMounter::NormalizePath( fixture.shell->GetShownPath() ) );
        const COrbitController::SCameraState after = controller.GetState();
        ASSERT_TRUE( IsNear( camera.yaw, after.yaw ) && IsNear( camera.pitch, after.pitch ) && IsNear( camera.distance, after.distance ) );

        // the two views; neither reads and imports a file on this thread
        fixture.Frame();
        ASSERT_TRUE( reduction.IsReadAhead( false ) );
        ASSERT_TRUE( reduction.IsReadAhead( true ) || fixture.shell->GetBackend()->GetCapabilities().Has( CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT ) );
        ASSERT_TRUE( form.Press( CMeshReductionForm::ActionToggle ) && !reduction.IsReducedShown() && TestBallTriangleCount == fixture.GetTriangles() );
        fixture.Frame();
        ASSERT_TRUE( form.Press( CMeshReductionForm::ActionToggle ) && reduction.IsReducedShown() && reduction.GetReducedTriangles() == fixture.GetTriangles() );

        // a copy goes into a folder of its own, a second one never over it
        const CORE::CString folder = MakeCleanTestDir( "reduce_saved" );
        ASSERT_TRUE( reduction.SaveCopy( folder, problem ) && fixture.Settle() );
        const CORE::CString saved = reduction.GetSavedFile();
        ASSERT_TRUE( !saved.IsNULLOrEmpty() && CORE::FileExists( saved ) && saved.HasSubstr( "ball_" + CORE::UInt32ToString( reduction.GetReducedTriangles() ), true ) >= 0 );
        ASSERT_FALSE( reduction.SaveCopy( folder, problem ) );
        // a model outside a pack of a store has no import settings to keep it in
        ASSERT_FALSE( reduction.KeepForAsset( problem ) );

        // another reduction starts from the original again
        CORE::CDataNode settings;
        ASSERT_TRUE( CWorkbenchReduction::MakeSettings( "1500", CORE::CString::Empty, CORE::CString::Empty, settings, problem ) && reduction.Reduce( settings, problem ) && fixture.Settle() );
        ASSERT_TRUE( reduction.IsReducedShown() && reduction.GetReducedTriangles() <= 1500 && reduction.GetReducedTriangles() > 1300 && TestBallTriangleCount == reduction.GetOriginalTriangles() );
        ASSERT_TRUE( reduction.IsReadAhead( false ) );

        // the joint edit is one of the model itself
        fixture.shell->StartJointEdit( CRigEditSession::MODE_BIND );
        ASSERT_TRUE( !reduction.IsReducedShown() && !reduction.IsFormShown() && TestBallTriangleCount == fixture.GetTriangles() );
        ASSERT_TRUE( !hash.IsNULLOrEmpty() && hash == vfs.GetFileHash( "avreduce/ball.gltf" ) );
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
TestReduceLetsGo( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Reduction: opening another asset lets go of the reduced model and its folders, closing the form shows the original, a cancelled reduction leaves what is shown" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CReductionFixture fixture( "reduce_goes" );
        ASSERT_TRUE( fixture.ready );
        if ( !fixture.ready )
            return;
        CWorkbenchReduction& reduction = *fixture.shell->GetReduction();
        CORE::CString problem;
        CORE::CDataNode settings;
        ASSERT_TRUE( CWorkbenchReduction::MakeSettings( "0.5", "0.05", "auto", settings, problem ) );
        CORE::CDataNode none;
        ASSERT_FALSE( CWorkbenchReduction::MakeSettings( CORE::CString::Empty, CORE::CString::Empty, "on", none, problem ) );
        ASSERT_FALSE( CWorkbenchReduction::MakeSettings( "50%", CORE::CString::Empty, "perhaps", none, problem ) );

        ASSERT_TRUE( fixture.shell->OpenAsset( "avreduce/ball.gltf" ) );
        ASSERT_TRUE( reduction.OpenForm( problem ) && reduction.Reduce( settings, problem ) && fixture.Settle() && reduction.IsReducedShown() );
        ASSERT_TRUE( fixture.shell->OpenAsset( "avreduce/model.gltf" ) );
        fixture.Frame();
        ASSERT_TRUE( !reduction.HasResult() && !reduction.IsReducedShown() && 0 == reduction.GetReducedTriangles() );
        fixture.Frame();

        ASSERT_TRUE( fixture.shell->OpenAsset( "avreduce/ball.gltf" ) );
        ASSERT_TRUE( reduction.OpenForm( problem ) && reduction.Reduce( settings, problem ) && fixture.Settle() && reduction.IsReducedShown() );
        reduction.CloseForm();
        ASSERT_TRUE( !reduction.IsFormShown() && !reduction.HasResult() && TestBallTriangleCount == fixture.GetTriangles() );

        ASSERT_TRUE( reduction.Reduce( settings, problem ) );
        reduction.CancelWork();
        ASSERT_TRUE( !reduction.IsBusy() && !reduction.IsReducedShown() && TestBallTriangleCount == fixture.GetTriangles() );
        for ( UInt32 i=0; i<20; ++i )
        {
            fixture.Frame();
            MT::PrecisionDelay( 5 );
        }
        ASSERT_TRUE( reduction.Reduce( settings, problem ) && fixture.Settle() && reduction.IsReducedShown() );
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
TestReduceStoreAsset( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Reduction: the reduction of an asset of a store pack is kept in the import settings of its working copy, beside the settings that are there; the files of the pack stay as they are" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CReductionFixture fixture( "reduce_store" );
        const CORE::CString dir = MakeCleanTestDir( "reduce_store_pack" );
        ASSERT_TRUE( WriteTestFile( dir + "/original/site/pack/Models/ball.gltf", BuildTestBallGltf() ) );
        ASSERT_TRUE( WriteTestFile( dir + "/intermediate/site/pack/Models/ball.import.json", "{ \"SimplifyMeshes\": { \"triangles\": 9 }, \"GenerateLods\": { \"levels\": 3 } }" ) );
        ASSERT_TRUE( fixture.ready && fixture.mounter.Mount( CAssetMounter::LocalStoreRoot, dir ) );
        if ( !fixture.ready )
            return;
        CWorkbenchReduction& reduction = *fixture.shell->GetReduction();
        const CORE::CString model = CAssetMounter::LocalStoreRoot + "/original/site/pack/Models/ball.gltf";
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        const CORE::CString hash = vfs.GetFileHash( model );
        ASSERT_TRUE( fixture.shell->OpenAsset( model ) && TestBallTriangleCount == fixture.GetTriangles() );
        const char* const targets[ 2 ] = { "0.5", "0.25" };
        for ( UInt32 t=0; t<2; ++t )
        {
            CORE::CString problem;
            CORE::CDataNode settings;
            ASSERT_TRUE( CWorkbenchReduction::MakeSettings( targets[ t ], CORE::CString::Empty, "off", settings, problem ) );
            ASSERT_TRUE( reduction.Reduce( settings, problem ) && fixture.Settle() && reduction.IsReducedShown() );
            ASSERT_TRUE( fixture.GetTriangles() <= TestBallTriangleCount / ( 0 == t ? 2 : 4 ) );
            ASSERT_TRUE( reduction.KeepForAsset( problem ) );

            CRigEditSession::SPlace place;
            ASSERT_TRUE( fixture.shell->GetRigEditPlace( model, place ) );
            const CORE::CString file = fixture.shell->GetChangeSet()->GetWorkingFilePath( place.serviceKey, place.servicePath, place.assetPath, "conversion-override", CORE::CString::Empty );
            CORE::CDataNode kept;
            ASSERT_TRUE( !file.IsNULLOrEmpty() && ASSETCONVERTER::CCanonicalJson::Load( "/" + file, kept ) );
            const CORE::CDataNode* simplify = kept.FindChild( ASSETCONVERTER::CSimplifyMeshesPostProcessor::TypeName );
            const CORE::CDataNode* other = kept.FindChild( "GenerateLods" );
            ASSERT_TRUE( GUCEF_NULL != simplify && GUCEF_NULL != other );
            if ( GUCEF_NULL != simplify && GUCEF_NULL != other )
            {
                ASSERT_TRUE( IsNear( CORE::StringToFloat( targets[ t ] ), simplify->GetAttributeValueOrChildValueByName( "ratio" ).AsFloat32() ) );
                ASSERT_TRUE( simplify->GetAttributeValueOrChildValueByName( "triangles" ).AsString( CORE::CString::Empty, true ).IsNULLOrEmpty() );
                ASSERT_TRUE( 3 == other->GetAttributeValueOrChildValueByName( "levels" ).AsUInt32() );
            }
        }
        ASSERT_TRUE( 1 == fixture.shell->GetChangeSet()->CountAllChanges() );
        ASSERT_TRUE( !hash.IsNULLOrEmpty() && hash == vfs.GetFileHash( model ) );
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
PerformAssetWorkbenchReductionTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbench.Reduction" );
    if ( !LoadConverterPlugins() )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "The converter plugins of the reduction tests cannot be loaded" );
    }
    TestReduceShownModel();
    TestReduceLetsGo();
    TestReduceStoreAsset();
    CORE::CCoreGlobal::Instance()->GetPluginControl().UnloadPluginGroup( PluginGroup );
}

/*-------------------------------------------------------------------------*/
