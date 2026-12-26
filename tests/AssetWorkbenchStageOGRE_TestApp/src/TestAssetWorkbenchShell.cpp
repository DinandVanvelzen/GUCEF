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
#include <string.h>

#include <Ogre.h>
#include <OgreMeshSerializer.h>
#include <OgreSkeletonSerializer.h>

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef GUCEF_CORE_DVCPPFILEUTILS_H
#include "dvcppfileutils.h"
#define GUCEF_CORE_DVCPPFILEUTILS_H
#endif /* GUCEF_CORE_DVCPPFILEUTILS_H ? */

#include "AssetWorkbenchLib.h"
#include "AssetConverterLib_CAssetConverterGlobal.h"
#include "AssetConverterLib_CAssetPluginRegistry.h"
#include "AssetConverterLib_CIAssetCooker.h"
#include "AssetConverterLib_CAssetScene.h"
#include "AssetConverterLib_CRigEditDocument.h"
#include "gucefGUI_CLayoutLint.h"
#include "gucefANIMATION_CPose.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHSTAGE_H ? */

#include "TestAssetWorkbenchSupport.h"
#include "TestAssetWorkbenchAssets.h"
#include "TestAssetWorkbenchShell.h"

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

/** The mount point of the folder of the fixture: a folder of the Local VFS root, the part of the VFS the browser shows */
static CORE::CString
AvShellMount( void )
{
    return CAssetMounter::LocalStoreRoot + "/avshell";
}

/** The path in the VFS of an entry below the mount of the fixture, with the leading '/' of the paths of the shell */
static CORE::CString
AvShellPath( const CORE::CString& relative )
{
    return "/" + AvShellMount() + ( relative.IsNULLOrEmpty() ? CORE::CString::Empty : "/" + relative );
}

/** The workbench in a window of the tests with a folder of assets mounted: a model, pictures, a scene, a material script and a file that is no asset */
class CShellFixture
{
    public:

    GUI::TGuiContextPtr contextPtr;
    GUI::CGUIContext* context;
    GUIDRIVEROGRE::COgreWindowContext* window;
    CAssetMounter mounter;
    CAssetCapture* capture;
    CWorkbenchShell* shell;
    CORE::CString dir;
    bool ready;

    CShellFixture( const CORE::CString& name )
        : contextPtr()
        , context( GUCEF_NULL )
        , window( GUCEF_NULL )
        , mounter()
        , capture( GUCEF_NULL )
        , shell( GUCEF_NULL )
        , dir()
        , ready( false )
    {
        if ( GetMainTestWindow().IsNULL() )
            return;
        window = AsOgreWindow( GetMainTestWindow() );
        dir = MakeCleanTestDir( name );
        const bool written = WriteTestFile( dir + "/model.gltf", BuildTestGltf() ) && WriteTestPng( dir + "/checker.png", 8, 8 ) &&
                             WriteTestPng( dir + "/pic.png", 8, 4 ) && WriteTestFile( dir + "/level/test.scene", BuildTestScene( "model.gltf" ) ) &&
                             WriteTestFile( dir + "/scripts/test.material", BuildTestMaterialScript() ) && WriteTestFile( dir + "/readme.txt", "not an asset" ) &&
                             WriteTestFile( dir + "/broken.png", "this is not a picture" );
        if ( !written || !mounter.Mount( AvShellMount(), dir ) )
            return;
        contextPtr = CreateWorkbenchContext();
        context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
        if ( GUCEF_NULL == context )
            return;
        capture = GUCEF_NEW CAssetCapture( GetMainTestWindow(), GetOgreTestBackend() );
        if ( !capture->Initialize( 64 ) )
            return;
        shell = GUCEF_NEW CWorkbenchShell( mounter );
        ready = shell->Initialize( *context, capture, MakeCleanTestDir( name + "_cache" ) );
    }

    ~CShellFixture()
    {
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

    /** Frames of the window: the shell has its turn, the GUI is laid out and drawn, the stage is drawn when it changed; the last frame is given back */
    /**
     *  The whole tool bar of the shared 3D view, for the tests of what its toggles do: each mode shows a part of it (the Catalog
     *  viewer the look of the asset, Rigging and Animator the skeleton edits); the toggle set stays until the mode places the view again
     */
    bool FullToolBar( void )
    {
        return shell->GetStageView().SetActiveToggleSet( CORE::CString::Empty );
    }

    IMAGE::TPixelMapPtr Frames( UInt32 count )
    {
        IMAGE::TPixelMapPtr pixels;
        for ( UInt32 i=0; i<count; ++i )
        {
            shell->Update( 5 );
            window->RenderFrame( &pixels );
        }
        return pixels;
    }
};

}

/*-------------------------------------------------------------------------*/

static void
TestShellLayout( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: every panel is one of the asset tool forms, built in the layout, and the render texture of the stage is shown in the surface of the viewport form" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_layout" );
        ASSERT_TRUE( fixture.ready && fixture.shell->IsInitialized() );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( GUCEF_NULL != shell.GetBrowser() && GUCEF_NULL != shell.GetSceneBrowser() && GUCEF_NULL != shell.GetViewport() && GUCEF_NULL != shell.GetTimeline() );
        ASSERT_TRUE( GUCEF_NULL != shell.GetInspector() && GUCEF_NULL != shell.GetImageView() && GUCEF_NULL != shell.GetUvView() && GUCEF_NULL != shell.GetReport() );
        ASSERT_TRUE( GUCEF_NULL != shell.GetThumbnailProvider() );

        IMAGE::TPixelMapPtr pixels = fixture.Frames( 4 );
        DumpPicture( pixels, "shell_empty_" + CORE::CString( GetTestRenderer() ) );
        IMAGE::TPixelMapPtr stagePixels;
        ASSERT_TRUE( shell.GetStage().ReadPixels( stagePixels ) );
        DumpPicture( stagePixels, "shell_stage_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( shell.IsStageBound() );
        UInt32 width = 0, height = 0;
        shell.GetViewport()->GetSurfaceSize( width, height );
        ASSERT_TRUE( width > 100 && height > 100 );
        ASSERT_TRUE( width == shell.GetStage().GetWidth() && height == shell.GetStage().GetHeight() );

        // the surface shows the stage: its background is the colour of the stage, not the colour of the form
        const GUI::CRect rect = shell.GetViewport()->GetSurfaceRect();
        ASSERT_TRUE( !pixels.IsNULL() && rect.width > 100 );
        UInt32 background = 0, samples = 0;
        for ( Int32 sy=rect.top+4; sy<rect.top+rect.height-4; sy+=11 )
        {
            for ( Int32 sx=rect.left+4; sx<rect.left+rect.width-4; sx+=11 )
            {
                UInt8 rgba[ 4 ];
                GetPixel( pixels, sx, sy, rgba );
                ++samples;
                if ( abs( (Int32) rgba[ 0 ] - 43 ) < 8 && abs( (Int32) rgba[ 1 ] - 46 ) < 8 && abs( (Int32) rgba[ 2 ] - 54 ) < 8 )
                    ++background;
            }
        }
        ASSERT_TRUE( samples > 100 && background * 10 > samples * 8 );

        // the browser lists the mount as a folder of the VFS root
        shell.GetBrowser()->NavigateTo( "Local VFS", "/" + CAssetMounter::LocalStoreRoot );
        const CORE::CString::StringVector names = shell.GetBrowser()->GetListedNames();
        bool hasMount = false;
        for ( size_t i=0; i<names.size(); ++i )
            hasMount = hasMount || "avshell/" == names[ i ];
        ASSERT_TRUE( hasMount );
        ASSERT_TRUE( shell.GetBrowser()->NavigateTo( "Local VFS", AvShellPath( CORE::CString::Empty ) ) );
        const CORE::CString::StringVector files = shell.GetBrowser()->GetListedNames();
        ASSERT_TRUE( files.size() >= 7 );

        // the middle shows the 3D view; nothing is open
        ASSERT_TRUE( 0 == shell.GetCenterTab() && ASSETKIND_OTHER == shell.GetShownKind() && shell.GetShownPath().IsNULLOrEmpty() );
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
TestShellModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: a model opens in the 3D view: the toggles, the clips, the statistics in the inspector, the model on the surface, and the toggles change what is drawn" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_model" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        fixture.Frames( 3 );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        ASSERT_TRUE( ASSETKIND_MODEL == shell.GetShownKind() && AvShellMount() + "/model.gltf" == shell.GetShownPath() && 0 == shell.GetCenterTab() );
        ASSERT_TRUE( fixture.FullToolBar() );
        ASSERT_TRUE( shell.GetModelView().IsLoaded() );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 4 );
        DumpPicture( pixels, "shell_model_" + CORE::CString( GetTestRenderer() ) );

        // the toggles of a model, the clip in the time line
        ASSERT_TRUE( shell.GetViewport()->GetToggleWidget( "display" ) && shell.GetViewport()->GetToggleWidget( "lighting" ) && shell.GetViewport()->GetToggleWidget( "view" ) );
        ASSERT_TRUE( shell.GetViewport()->GetToggleWidget( "grid" ) && shell.GetViewport()->GetToggleWidget( "axes" ) && shell.GetViewport()->GetToggleWidget( "bounds" ) );
        ASSERT_TRUE( shell.GetViewport()->GetToggleWidget( "bones" ) && shell.GetViewport()->GetToggleWidget( "uv" ) );
        ASSERT_TRUE( GUCEF_NULL == shell.GetViewport()->GetToggleWidget( "shape" ) );
        // the clip of the model first and selected; procedural motion for its chain follows it in the list
        ASSERT_TRUE( !shell.GetTimeline()->GetClips().empty() && "Wave" == shell.GetTimeline()->GetClips()[ 0 ].name && 0 == shell.GetTimeline()->GetSelectedClip() );
        ASSERT_TRUE( 0 == shell.GetModelView().GetSelectedClip() );

        // the statistics in the inspector
        GUI::CPropertyInspectorForm& inspector = *shell.GetInspector();
        ASSERT_TRUE( CORE::UInt32ToString( TestGltfVertexCount ) == inspector.GetValue( "Statistics@Vertices" ) );
        ASSERT_TRUE( CORE::UInt32ToString( TestGltfTriangleCount ) == inspector.GetValue( "Statistics@Triangles" ) );
        ASSERT_TRUE( CORE::UInt32ToString( TestGltfSubMeshCount ) == inspector.GetValue( "Statistics@Submeshes" ) );
        ASSERT_TRUE( CORE::UInt32ToString( TestGltfSkeletonBoneCount ) == inspector.GetValue( "Statistics@Bones" ) );
        ASSERT_TRUE( inspector.FindRow( "Statistics@TextureMemory" ) >= 0 && inspector.FindRow( "Submeshes/Submesh1@Material" ) >= 0 );

        // the model is on the surface: its middle is not the background
        const GUI::CRect rect = shell.GetViewport()->GetSurfaceRect();
        ASSERT_TRUE( PixelsDiffer( pixels, rect.left + rect.width / 2, rect.top + rect.height / 2, rect.left + rect.width / 2, rect.top + 6, 20 ) );

        // the toggles of the viewport form change the display, the light, the view and the overlays
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "display", (Int32) CModelView::DISPLAYMODE_WIREFRAME ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( CModelView::DISPLAYMODE_WIREFRAME == shell.GetModelView().GetDisplayMode() && shell.GetStage().IsWireframe() );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "display", (Int32) CModelView::DISPLAYMODE_SHADED ) );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "lighting", (Int32) COgreWorkbenchStage::LIGHTPRESET_THREE_POINT ) );
        ASSERT_TRUE( COgreWorkbenchStage::LIGHTPRESET_THREE_POINT == OgreStageOf( shell ).GetLightPreset() );
        // the list names the rigs of the preferences, the choice is kept there, and a rig of the user lights the view
        ASSERT_TRUE( "Three point" == shell.GetPreferences().activeLightRig );
        CStageLightRig mine;
        ASSERT_TRUE( CStageLightRig::MakeSeeded( 0, mine ) );
        mine.name = "Mine";
        static CWorkbenchPreferences lightPreferences;     // the shell must not be left with preferences that are gone
        lightPreferences = CWorkbenchPreferences();
        ASSERT_TRUE( lightPreferences.SetLightRig( mine ) );
        lightPreferences.activeLightRig = "Mine";
        CWorkbenchPreferences& before = shell.GetPreferences();
        shell.SetPreferences( &lightPreferences );
        ASSERT_TRUE( "Mine" == shell.GetStage().GetLightRig().name && (Int32) CStageLightRig::SeededRigCount == shell.GetViewport()->GetToggleChoice( "lighting" ) );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "lighting", 3 ) );
        ASSERT_TRUE( "Dim" == shell.GetStage().GetLightRig().name && "Dim" == lightPreferences.activeLightRig );
        ASSERT_TRUE( shell.ApplyLightRig( "Mine" ) && (Int32) CStageLightRig::SeededRigCount == shell.GetViewport()->GetToggleChoice( "lighting" ) && !shell.ApplyLightRig( "No such rig" ) );
        // a rig that the list does not have (any more) is named by the list
        CStageLightRig other = mine;
        other.name = "Elsewhere";
        shell.GetStage().SetLightRig( other );
        shell.SetPreferences( &before );
        ASSERT_TRUE( "Three point" == shell.GetStage().GetLightRig().name && 1 == shell.GetViewport()->GetToggleChoice( "lighting" ) );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChecked( "grid", false ) && !shell.GetStage().IsGridVisible() );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChecked( "bounds", true ) && shell.GetModelView().IsBoundsVisible() );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "bones", 1 ) && shell.GetModelView().IsSkeletonVisible() );
        // the rig: the Skeleton toggle (Off, On, X-ray, Joints); a joint picked shows in the bone tree and on the Joint page
        {
            GUI::CViewportForm* viewport = shell.GetViewport();
            CSkeletonOverlay& overlay = shell.GetModelView().GetSkeletonOverlay();
            ASSERT_TRUE( 1 == viewport->GetToggleChoice( "bones" ) && !overlay.GetXRay() && !shell.GetJointPickTool().IsActive() );
            ASSERT_TRUE( viewport->SetToggleChoice( "bones", 0 ) && !overlay.IsVisible() );
            ASSERT_TRUE( viewport->SetToggleChoice( "bones", 3 ) && shell.GetJointPickTool().IsActive() && overlay.IsVisible() && overlay.GetXRay() );
            ASSERT_TRUE( viewport->SetToggleChoice( "bones", 1 ) && !shell.GetJointPickTool().IsActive() && !overlay.GetXRay() && overlay.IsVisible() );
            ASSERT_TRUE( viewport->SetToggleChoice( "bones", 2 ) && overlay.GetXRay() );
            ASSERT_TRUE( shell.SetJointSelectMode( true ) && 3 == viewport->GetToggleChoice( "bones" ) );
            shell.GetRigSelection().Select( "Bone1" );
            fixture.Frames( 2 );
            ASSERT_TRUE( "Bone1" == inspector.GetValue( "Joint@Name" ) && "Bone0" == inspector.GetValue( "Joint@Parent" ) );
            // the names and the size of the joints are settings of the inspector
            ASSERT_TRUE( "Selected" == inspector.GetValue( "Skeleton@Names" ) && inspector.FindRow( "Skeleton@JointSize" ) >= 0 );
            ASSERT_TRUE( shell.GetModelView().ApplyProperty( "Skeleton@Names", "All" ) && CSkeletonOverlay::NAMES_ALL == overlay.GetNamesMode() );
            ASSERT_TRUE( shell.GetModelView().ApplyProperty( "Skeleton@Names", "Selected" ) );
            GUI::CContentBrowserForm* tree = shell.GetSceneBrowser();
            ASSERT_TRUE( "Skeleton" == tree->GetCurrentRootName() && 1 == tree->GetSelectedPaths().size() && 0 < tree->GetSelectedPaths()[ 0 ].HasSubstr( "Bone1.joint" ) );
            // the tree selects too: the folder of a joint that is opened
            const CSkeletonOverlay::SJoint& root = overlay.GetJoint( (UInt32) overlay.FindJoint( "Bone0" ) );
            ASSERT_TRUE( tree->NavigateTo( "Skeleton", root.treePath ) );
            fixture.Frames( 1 );
            ASSERT_TRUE( "Bone0" == shell.GetRigSelection().GetPrimary() && "Bone0" == inspector.GetValue( "Joint@Name" ) );
            // Tab in the viewport leaves the Joints mode, the tool bar follows; Off ends it too
            shell.GetJointPickTool().OnKey( INPUT::KEYCODE_TAB, true, 0 );
            ASSERT_TRUE( !shell.GetJointPickTool().IsActive() && 2 == viewport->GetToggleChoice( "bones" ) );
            shell.GetJointPickTool().OnKey( INPUT::KEYCODE_TAB, true, 0 );
            ASSERT_TRUE( shell.GetJointPickTool().IsActive() && 3 == viewport->GetToggleChoice( "bones" ) );
            ASSERT_TRUE( viewport->SetToggleChoice( "bones", 0 ) && !shell.GetJointPickTool().IsActive() && !overlay.IsVisible() );
            ASSERT_TRUE( viewport->SetToggleChoice( "bones", 1 ) );
            shell.GetRigSelection().Clear();
            ASSERT_TRUE( inspector.FindRow( "Joint@Name" ) < 0 );
        }
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "view", 3 ) );       // top
        ASSERT_TRUE( shell.GetController().GetPitch() > 1.5f );
        fixture.Frames( 2 );

        // the UV layout of a sub mesh in the image view of its own
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "uv", 1 ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 2 == shell.GetCenterTab() && GUCEF_NULL != shell.GetUvView()->GetImage() );
        ASSERT_TRUE( shell.GetUvView()->GetImage()->GetFrameCount() > 0 && 1024 == shell.GetUvView()->GetImage()->GetPixelMap( 0, 0 )->GetWidthInPixels() );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "uv", 0 ) );
        ASSERT_TRUE( 0 == shell.GetCenterTab() && GUCEF_NULL == shell.GetUvView()->GetImage() );

        // an edit in the inspector reaches the model
        ASSERT_TRUE( inspector.SetValue( "Submeshes/Submesh1@Visible", "false" ) );
        ASSERT_TRUE( !shell.GetModelView().IsSubMeshVisible( 1 ) );

        // taken away again
        shell.CloseAsset();
        ASSERT_TRUE( ASSETKIND_OTHER == shell.GetShownKind() && !shell.GetModelView().IsLoaded() && shell.GetTimeline()->GetClips().empty() );
        fixture.Frames( 2 );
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

/** Writes the files a cooker leaves for a skinned model: <name>.mesh and <name>.skeleton with the animation "Wave" of the upper bone */
static bool
WriteTestSkinnedOgreFiles( const CORE::CString& folder, const CORE::CString& name )
{GUCEF_TRACE;

    const Ogre::String meshName = ( name + ".mesh" ).STL_String();
    const Ogre::String skeletonName = ( name + ".skeleton" ).STL_String();
    Ogre::SkeletonPtr skeleton = Ogre::SkeletonManager::getSingleton().create( skeletonName, Ogre::RGN_DEFAULT, true );
    Ogre::Bone* root = skeleton->createBone( "Root", 0 );
    Ogre::Bone* top = skeleton->createBone( "Top", 1 );
    root->addChild( top );
    top->setPosition( 0.0f, 1.0f, 0.0f );
    skeleton->setBindingPose();
    Ogre::NodeAnimationTrack* track = skeleton->createAnimation( "Wave", 1.0f )->createNodeTrack( 1, top );
    track->createNodeKeyFrame( 0.0f );
    track->createNodeKeyFrame( 1.0f )->setRotation( Ogre::Quaternion( Ogre::Degree( 90 ), Ogre::Vector3::UNIT_Z ) );

    Ogre::ManualObject builder( "AvSkinBuilder" );
    builder.begin( "BaseWhite", Ogre::RenderOperation::OT_TRIANGLE_LIST, Ogre::RGN_DEFAULT );
    const Ogre::Real corners[ 4 ][ 2 ] = { { -0.5f, 0.0f }, { 0.5f, 0.0f }, { 0.5f, 2.0f }, { -0.5f, 2.0f } };
    for ( int v=0; v<4; ++v )
    {
        builder.position( corners[ v ][ 0 ], corners[ v ][ 1 ], 0.0f );
        builder.normal( 0.0f, 0.0f, 1.0f );
    }
    builder.quad( 0, 1, 2, 3 );
    builder.end();
    Ogre::MeshPtr mesh = builder.convertToMesh( meshName, Ogre::RGN_DEFAULT );
    mesh->_notifySkeleton( skeleton );
    for ( UInt32 v=0; v<4; ++v )
    {
        Ogre::VertexBoneAssignment assignment;
        assignment.vertexIndex = v;
        assignment.boneIndex = (unsigned short) ( v < 2 ? 0 : 1 );
        assignment.weight = 1.0f;
        mesh->getSubMesh( 0 )->addBoneAssignment( assignment );
    }
    mesh->_compileBoneAssignments();

    Ogre::MeshSerializer meshWriter;
    meshWriter.exportMesh( mesh.get(), ( folder + "/" + name + ".mesh" ).STL_String() );
    Ogre::SkeletonSerializer skeletonWriter;
    skeletonWriter.exportSkeleton( skeleton.get(), ( folder + "/" + name + ".skeleton" ).STL_String() );
    Ogre::MeshManager::getSingleton().remove( mesh );
    Ogre::SkeletonManager::getSingleton().remove( skeleton );
    return CORE::FileExists( folder + "/" + name + ".mesh" ) && CORE::FileExists( folder + "/" + name + ".skeleton" );
}

/*-------------------------------------------------------------------------*/

static void
TestShellCookedSkinnedScene( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: a cooked scene of one skinned mesh names that mesh and the mesh plays its skeleton animations; a scene without one such entity does not; a .mtl opens as a material" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_cooked_skin" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( WriteTestSkinnedOgreFiles( fixture.dir, "AvSkin" ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/skin.scene", BuildTestScene( "AvSkin.mesh" ) ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/twice.scene", "<scene formatVersion=\"1.1\"><nodes>"
                                    "<node name=\"A\"><entity name=\"First\" meshFile=\"AvSkin.mesh\" /></node>"
                                    "<node name=\"B\"><entity name=\"Second\" meshFile=\"AvSkin.mesh\" /></node></nodes></scene>\n" ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/scripts/crate.mtl", "newmtl Blue\nKd 0 0 1\n" ) );
        fixture.Frames( 2 );

        CORE::CString meshName;
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "skin.scene" ) ) && ASSETKIND_SCENE == shell.GetShownKind() );
        fixture.Frames( 2 );
        ASSERT_TRUE( shell.GetSceneView().GetSingleSkinnedMesh( meshName ) && "AvSkin.mesh" == meshName );
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "twice.scene" ) ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( shell.GetSceneView().GetSingleSkinnedMesh( meshName ) );
        ASSERT_TRUE( meshName.IsNULLOrEmpty() || "AvSkin.mesh" == meshName );

        // a cooked scene names its mesh beside itself or from the root of the cooked output above it
        CORE::CString::StringVector places;
        CWorkbenchStoreAssetOpen::ListSceneResourcePaths( "store/cooked/disk/Pack/model/model.scene", "disk/Pack/model/body.mesh", places );
        ASSERT_TRUE( 6 == places.size() && "store/cooked/disk/Pack/model/disk/Pack/model/body.mesh" == places[ 0 ] );
        // the place the mesh is in the layout of a store: from the cooked root
        ASSERT_TRUE( "store/cooked/disk/Pack/model/body.mesh" == places[ 3 ] );
        ASSERT_TRUE( "disk/Pack/model/body.mesh" == places[ places.size() - 1 ] );
        CWorkbenchStoreAssetOpen::ListSceneResourcePaths( "model.scene", "body.mesh", places );
        ASSERT_TRUE( 1 == places.size() && "body.mesh" == places[ 0 ] );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "AvSkin.mesh" ) ) && ASSETKIND_MODEL == shell.GetShownKind() );
        fixture.Frames( 3 );
        CModelAnimator& animator = shell.GetModelView().GetAnimator();
        ASSERT_TRUE( animator.IsAttached() );
        const Int32 wave = animator.FindSource( "Wave" );
        ASSERT_TRUE( wave >= 0 && CModelAnimator::SOURCEKIND_MODEL_CLIP == animator.GetSources()[ wave ].kind );
        CORE::CString problem;
        ASSERT_TRUE( animator.Select( wave, problem ) );
        ANIMATION::CPose atStart;
        animator.SetTime( 0.0, false );
        ASSERT_TRUE( animator.ReadDisplayedPose( atStart ) );
        ANIMATION::CPose later;
        animator.SetTime( 0.75, false );
        ASSERT_TRUE( animator.ReadDisplayedPose( later ) );
        ASSERT_TRUE( 2 == atStart.GetBoneCount() && 2 == later.GetBoneCount() );
        ASSERT_TRUE( fabsf( atStart.GetRotation( 1 ).z - later.GetRotation( 1 ).z ) > 0.3f );

        // a sub mesh given another material, as the rig edit view does: the textures counted are those of the new one
        CModelView& model = shell.GetModelView();
        ASSERT_TRUE( 0 == model.GetStatistics().textureCount );
        const Ogre::String group = model.GetGroupName().C_String();
        Ogre::MaterialPtr painted = Ogre::MaterialManager::getSingleton().create( "AvSkinPainted", group );
        painted->getTechnique( 0 )->getPass( 0 )->createTextureUnitState( "checker.png" );
        ASSERT_TRUE( model.SetSubMeshMaterial( 0, "AvSkinPainted", model.GetGroupName() ) );
        model.RefreshMaterialStatistics();
        ASSERT_TRUE( 1 == model.GetStatistics().materialCount && 1 == model.GetStatistics().textureCount && 0 < model.GetStatistics().textureMemory );
        ASSERT_TRUE( "checker.png" == model.GetStatistics().textureNames[ 0 ] && 4 == model.GetStatistics().vertexCount );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "scripts/crate.mtl" ) ) );
        ASSERT_TRUE( ASSETKIND_MATERIAL == shell.GetShownKind() && shell.GetMaterialView().GetPreview().IsLoaded() );
        ASSERT_TRUE( shell.GetMaterialView().GetSelectedMaterial().EndsWith( "crate.mtl/Blue" ) );
        ASSERT_TRUE( "0,0,255,255" == shell.GetInspector()->GetValue( "Pass@Diffuse" ) );
        fixture.Frames( 2 );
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
TestShellTextureMaterialScene( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: a picture shows in the image view form with its size and format in the inspector, a material on a shape with its values, a scene with its node tree in the scene browser" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_assets" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        fixture.Frames( 3 );

        // the picture
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "pic.png" ) ) );
        ASSERT_TRUE( ASSETKIND_IMAGE == shell.GetShownKind() && 1 == shell.GetCenterTab() );
        IMAGE::TPixelMapPtr pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "shell_texture_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( GUCEF_NULL != shell.GetImageView()->GetImage() && 1 == shell.GetImageView()->GetFrameCount() );
        IMAGE::TPixelMapPtr shown = shell.GetImageView()->GetShownPixels();
        ASSERT_TRUE( !shown.IsNULL() && 8 == shown->GetWidthInPixels() && 4 == shown->GetHeightInPixels() );
        ASSERT_TRUE( "8" == shell.GetInspector()->GetValue( "Picture@Width" ) && "4" == shell.GetInspector()->GetValue( "Picture@Height" ) );
        ASSERT_TRUE( "128 B" == shell.GetInspector()->GetValue( "Picture@Memory" ) && !shell.GetInspector()->GetValue( "Picture@Format" ).IsNULLOrEmpty() );
        ASSERT_TRUE( shell.GetInspector()->GetValue( "Picture@MipLevels" ).IsNULLOrEmpty() );     // the mip levels are those of a texture
        // the channels of the form work on it: red only
        shell.GetImageView()->SetChannel( GUI::CImageViewForm::CHANNEL_RED );
        shown = shell.GetImageView()->GetShownPixels();
        UInt8 rgba[ 4 ];
        GetPixel( shown, 6, 1, rgba );
        ASSERT_TRUE( 0 == rgba[ 0 ] );     // the right half is blue: no red
        GetPixel( shown, 1, 1, rgba );
        ASSERT_TRUE( 255 == rgba[ 0 ] );

        // the material
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "scripts/test.material" ) ) );
        ASSERT_TRUE( ASSETKIND_MATERIAL == shell.GetShownKind() && 0 == shell.GetCenterTab() && shell.GetMaterialView().GetPreview().IsLoaded() );
        pixels = fixture.Frames( 4 );
        DumpPicture( pixels, "shell_material_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( GUCEF_NULL != shell.GetViewport()->GetToggleWidget( "shape" ) && GUCEF_NULL == shell.GetViewport()->GetToggleWidget( "bones" ) );
        ASSERT_TRUE( "255,0,0,255" == shell.GetInspector()->GetValue( "Pass@Diffuse" ) && "TestRed" == shell.GetMaterialView().GetSelectedMaterial() );
        ASSERT_TRUE( shell.GetViewport()->SetToggleChoice( "shape", (Int32) CMaterialView::SHAPE_CUBE ) && CMaterialView::SHAPE_CUBE == shell.GetMaterialView().GetShape() );
        ASSERT_TRUE( shell.GetInspector()->SetValue( "Pass@Diffuse", "0,255,0,255" ) );
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( "TestRed", ( "AssetWorkbench/" + AvShellMount() ).C_String() );
        ASSERT_TRUE( (bool) material && fabsf( material->getTechnique( 0 )->getPass( 0 )->getDiffuse().g - 1.0f ) < 1e-3f );
        fixture.Frames( 2 );

        // the scene: the tree in the scene browser, the left tab on it
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "level/test.scene" ) ) );
        ASSERT_TRUE( ASSETKIND_SCENE == shell.GetShownKind() && 0 == shell.GetCenterTab() && shell.GetSceneView().IsLoaded() );
        fixture.Frames( 4 );
        const CORE::CString::StringVector nodes = shell.GetSceneBrowser()->GetListedNames();
        ASSERT_TRUE( 2 == nodes.size() );
        bool hasParent = false, hasLamp = false;
        for ( size_t i=0; i<nodes.size(); ++i )
        {
            hasParent = hasParent || "Parent/" == nodes[ i ];
            hasLamp = hasLamp || "Lamp/" == nodes[ i ];
        }
        ASSERT_TRUE( hasParent && hasLamp );
        ASSERT_TRUE( "2" == shell.GetInspector()->GetValue( "Scene@Objects" ) || "4" == shell.GetInspector()->GetValue( "Scene@Nodes" ) );

        // a node of the tree is selected: highlighted in the view, described in the inspector
        ASSERT_TRUE( shell.GetSceneBrowser()->NavigateTo( "Scene", "/Parent/Child" ) );
        ASSERT_TRUE( "/Parent/Child" == shell.GetSceneView().GetSelectedPath() );
        ASSERT_TRUE( "Child" == shell.GetInspector()->GetValue( "Node@Name" ) && "0, 5, 0" == shell.GetInspector()->GetValue( "Node@Position" ) );
        pixels = fixture.Frames( 3 );
        DumpPicture( pixels, "shell_scene_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( OgreStageOf( shell ).GetLineObject( "Selection" )->getNumSections() > 0 );
        // an object of the node, a file of the tree
        CORE::CString::StringVector pick;
        pick.push_back( "TheCube.entity" );
        ASSERT_TRUE( shell.GetSceneBrowser()->SelectNames( pick ) );
        ASSERT_TRUE( "/Parent/Child/TheCube.entity" == shell.GetSceneView().GetSelectedPath() && "model.gltf" == shell.GetInspector()->GetValue( "Object@Mesh" ) );

        // the next asset takes the scene away
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        ASSERT_FALSE( shell.GetSceneView().IsLoaded() );
        // the browser of the Scene tab shows the bone tree of the model, which has a skeleton; the scene root is empty
        ASSERT_TRUE( "Skeleton" == shell.GetSceneBrowser()->GetCurrentRootName() && shell.GetSceneBrowser()->GetListedCount() > 0 );
        ASSERT_TRUE( shell.GetSceneBrowser()->NavigateTo( "Scene", "/" ) && 0 == shell.GetSceneBrowser()->GetListedCount() );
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
TestShellReportAndThumbnails( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: the load errors and warnings of the workbench are in the report view, files that have no view are refused, and the content browser gets its thumbnails" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_report" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        fixture.Frames( 3 );

        // the report starts with what the workbench says of itself
        ASSERT_TRUE( shell.GetReport()->GetEntryCount() >= 1 );
        const UInt32 errorsBefore = shell.GetReport()->GetEntryCount( GUI::CReportViewForm::SEVERITY_FAILURE );
        const UInt32 warningsBefore = shell.GetReport()->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING );

        // what has no view, and what cannot be read, is refused and reported
        ASSERT_FALSE( shell.OpenAsset( AvShellPath( "readme.txt" ) ) );
        ASSERT_FALSE( shell.OpenAsset( AvShellPath( "broken.png" ) ) );
        ASSERT_FALSE( shell.OpenAsset( AvShellPath( "missing.fbx" ) ) );
        ASSERT_FALSE( shell.OpenAsset( "/nomount/model.gltf" ) );
        ASSERT_TRUE( ASSETKIND_OTHER == shell.GetShownKind() );
        shell.Update( 0 );
        ASSERT_TRUE( shell.GetReport()->GetEntryCount( GUI::CReportViewForm::SEVERITY_FAILURE ) >= errorsBefore + 4 );

        // a warning of any part of the program arrives too
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "shell test: a warning of the workbench" );
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        shell.Update( 0 );
        ASSERT_TRUE( shell.GetReport()->GetEntryCount( GUI::CReportViewForm::SEVERITY_WARNING ) >= warningsBefore + 1 );
        fixture.Frames( 2 );
        DumpPicture( fixture.Frames( 1 ), "shell_report_" + CORE::CString( GetTestRenderer() ) );

        // the thumbnails: the browser asks for those in view, the provider renders them between frames
        ASSERT_TRUE( shell.GetBrowser()->NavigateTo( "Local VFS", AvShellPath( CORE::CString::Empty ) ) );
        shell.GetBrowser()->SetThumbnailSize( 64 );
        shell.GetBrowser()->SetViewMode( GUI::CContentBrowserForm::VIEWMODE_THUMBNAILS );
        bool arrived = false;
        for ( UInt32 i=0; i<40 && !arrived; ++i )
        {
            fixture.Frames( 1 );
            arrived = shell.GetBrowser()->HasThumbnail( AvShellPath( "pic.png" ) ) && shell.GetBrowser()->HasThumbnail( AvShellPath( "model.gltf" ) );
        }
        ASSERT_TRUE( arrived );
        ASSERT_TRUE( shell.GetThumbnailProvider()->GetRenderCount() >= 2 );
        // files that are no asset do not have one
        ASSERT_FALSE( shell.GetBrowser()->HasThumbnail( AvShellPath( "readme.txt" ) ) );
        DumpPicture( fixture.Frames( 2 ), "shell_thumbnails_" + CORE::CString( GetTestRenderer() ) );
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

namespace {

/** The clipboard of the log view test: text in memory, in place of the clipboard of the system */
class CLogViewClipboard
{
    public:

    static CORE::CString& Text( void ) { static CORE::CString text; return text; }

    static bool Write( const char* text )
    {
        Text() = text;
        return true;
    }

    CLogViewClipboard( void )
    {
        Text().Clear();
        GUI::CSecretInput::SetClipboardWriter( &CLogViewClipboard::Write );
    }

    ~CLogViewClipboard()
    {
        GUI::CSecretInput::SetClipboardWriter( GUCEF_NULL );
    }
};

}

/*-------------------------------------------------------------------------*/

static void
TestShellLogViewMenu( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: the log view has a context menu; a right click on a logged message copies it whole, and the export is named after the workbench log" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_logview_menu" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CGUIContext* context = fixture.context;
        CLogViewClipboard clipboard;
        fixture.Frames( 3 );

        const CORE::CString first = "shell test: cannot mount \"Fantasy Kingdom, Complete.zip\": the central directory at offset 104857600 does not agree with the local file headers, so the pack cannot be browsed as a folder";
        const CORE::CString logged = first + "\nthe reader expected 22 bytes and got 3; report this together with the file size and where the pack came from";
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, logged );
        CORE::CCoreGlobal::Instance()->GetLogManager().FlushLogs();
        shell.Update( 0 );
        fixture.Frames( 3 );

        // the log view is on the page Messages of the drawer (Ctrl+M)
        ASSERT_TRUE( shell.ShowDrawer( CWorkbenchFrame::DRAWERPAGE_MESSAGES ) );
        fixture.Frames( 3 );
        GUI::CReportViewForm* report = shell.GetReport();
        ASSERT_TRUE( GUCEF_NULL != report && report->GetRootWidget()->IsEffectivelyVisible() );
        report->Refresh();
        GUI::CGridView* grid = report->GetWidgetAs< GUI::CGridView >( "Entries" );
        ASSERT_TRUE( GUCEF_NULL != grid );
        Int32 row = -1;
        for ( UInt32 r=0; r<report->GetShownCount(); ++r )
            if ( report->GetEntry( (UInt32) report->GetShownEntryIndex( r ) ).message == first )
                row = (Int32) r;
        ASSERT_TRUE( row >= 0 );
        if ( row < 0 )
            return;
        ASSERT_TRUE( grid->IsCellTextCut( 2, (UInt32) row ) );

        // a right click on the cell of the message, as the user does it
        grid->ScrollToRow( row );
        context->FlushChanges();
        GUI::CRect cell;
        ASSERT_TRUE( grid->GetCellRect( row, 2, cell ) );
        const Int32 x = grid->GetRect().left + cell.left + cell.width / 3;
        const Int32 y = grid->GetRect().top + cell.top + cell.height / 2;
        context->InjectMouseMove( x, y );
        context->InjectMouseButton( GUI::MOUSEBUTTON_RIGHT, true );
        context->InjectMouseButton( GUI::MOUSEBUTTON_RIGHT, false );
        ASSERT_TRUE( grid->IsContextMenuOpen() );
        const GUI::TContextMenuItemVector& items = grid->GetContextMenuItems();
        ASSERT_TRUE( 6 == items.size() && "Copy message" == items[ 0 ].text && "Copy row" == items[ 1 ].text && "Copy selected rows" == items[ 2 ].text &&
                     "Copy all shown" == items[ 3 ].text && items[ 4 ].separator && "Export to CSV..." == items[ 5 ].text );
        DumpPicture( fixture.Frames( 2 ), "shell_logview_menu_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( grid->IsContextMenuOpen() && GUCEF_NULL != context->GetPopup() );
        if ( GUCEF_NULL == context->GetPopup() )
            return;
        // the log view is at the bottom of the window: the whole menu is on it all the same
        const GUI::CRect menuRect = context->GetPopup()->GetRect();
        ASSERT_TRUE( menuRect.height > 100 && menuRect.top >= 0 && menuRect.Bottom() <= (Int32) context->GetLogicalHeight() );

        ASSERT_TRUE( grid->ChooseContextMenuItem( GUI::CReportViewForm::ContextMenuCopyMessageId ) );
        ASSERT_TRUE( logged == CLogViewClipboard::Text() );

        ASSERT_TRUE( report->ExportShownEntries() );
        GUI::CGridCsvExportController& controller = grid->GetCsvExportController();
        ASSERT_TRUE( controller.IsDialogOpen() && controller.GetDialog()->GetName().StartsWith( "assetworkbench-log-" ) );
        controller.GetDialog()->Cancel();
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

namespace {

/** Stands in for the engine plugins in the shell tests: declares the extension of a scene and recognises a Unity-like project by its version file */
class CShellPackImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "shelltestpack"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString&, ASSETCONVERTER::CAssetPackContext& ) const { return false; }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene&, ASSETCONVERTER::CConversionReport& ) { return false; }

    virtual void GetFileKinds( ASSETCONVERTER::TAssetFileKindVector& kinds ) const
    {
        kinds.push_back( ASSETCONVERTER::CAssetFileKind( "stscene", ASSETKIND_SCENE ) );
    }

    virtual bool RecognisePack( const ASSETCONVERTER::CAssetPackListing& listing, ASSETCONVERTER::CAssetPackProfile& profile ) const
    {
        CORE::CString path, text;
        if ( !listing.FindFile( "ProjectSettings/ProjectVersion.txt", path ) )
            return false;
        profile.packType = "unity-project";
        profile.packTypeName = "Unity project";
        profile.engine = "Unity";
        profile.confidence = 90;
        if ( listing.ReadText( path, text, 1024 ) && text.HasSubstr( "m_EditorVersion: " ) == 0 )
            profile.engineVersion = ASSETCONVERTER::CAssetPackListing::TrimText( text.SubstrFromRange( 17, text.Length() ) );
        listing.FindFiles( "*.stscene", profile.showcaseCandidates );
        profile.noisePatterns.push_back( "*.meta" );
        return true;
    }
};

bool
Listed( const CORE::CString::StringVector& names, const CORE::CString& name )
{
    for ( size_t i=0; i<names.size(); ++i )
        if ( names[ i ] == name )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------*/

namespace {

/** The importer of the joint edit test: the model of the shell folder is read as the test rig (Bone0, Bone1, Bone2) */
class CRigTestImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    virtual CORE::CString GetName( void ) const { return "rigtest"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& ) const { return 0 <= vfsPath.HasSubstr( "model.gltf", false ); }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& )
    {
        BuildTestRigScene( out );
        return true;
    }
};

/**
 *  The cooker of the joint edit test: the test application has no Ogre cooker plugin, so the "build" is the test glTF as the
 *  Assimp codec reads it (it has Bone0 and Bone1). The scene it is given is counted, not shown
 */
class CRigTestCooker : public ASSETCONVERTER::CIAssetCooker
{
    public:

    CORE::CString group;
    CORE::CString mesh;
    UInt32 builds;
    UInt32 releases;
    UInt32 lastJointCount;

    CRigTestCooker( void ) : group(), mesh(), builds( 0 ), releases( 0 ), lastJointCount( 0 ) {}
    virtual CORE::CString GetTargetName( void ) const { return "ogre"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool Cook( const CORE::CString&, const CORE::CString&, const ASSETCONVERTER::CCookSettings&, ASSETCONVERTER::CConversionReport& ) { return false; }
    virtual bool BuildInMemory( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built, ASSETCONVERTER::CConversionReport& )
    {
        ++builds;
        lastJointCount = scene.m_skins.empty() ? 0 : (UInt32) scene.m_skins[ 0 ].joints.size();
        built.Clear();
        built.SetAttribute( "resourceGroup", group );
        CORE::CDataNode* entry = built.AddChild( "mesh" );
        entry->SetAttribute( "name", mesh );
        entry->SetAttribute( "skin", "0" );
        return !options.GetAttributeValue( "name" ).AsString().IsNULLOrEmpty();
    }
    virtual void ReleaseInMemory( const CORE::CDataNode& ) { ++releases; }
};

bool
BindAt( const CRigEditSession& session, const CORE::CString& bone, Float32& x, Float32& y )
{
    MATH::TFloat32Matrix4D bind;
    MATH::TFloat32Transform3D transform;
    if ( !session.GetBindWorld( bone, bind ) || !ASSETCONVERTER::CRigEditDocument::MatrixToTransform( bind, transform ) )
        return false;
    x = transform.position.x;
    y = transform.position.y;
    return true;
}

}

static void
TestShellJointEdit( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: Joint edit Pose moves bones of the display (the mesh deforms, Reset pose restores), Bind commits setBind rig edits through the gizmo, the console functions and the Joint page; undo, redo and save by key; unsaved changes are asked about; the document of a model outside a pack is in the workbench cache and is read again" )
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    CRigTestCooker* cooker = GUCEF_NEW CRigTestCooker();
    bool registered = false;
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        CShellFixture fixture( "shell_jointedit" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CRigTestImporter() ) ) );
        ASSERT_TRUE( registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) ) );
        registered = true;
        CORE::CString relative;
        cooker->group = fixture.mounter.GetResourceGroup( AvShellPath( "model.gltf" ), relative );
        cooker->mesh = relative;

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        ASSERT_TRUE( fixture.FullToolBar() );
        fixture.Frames( 2 );
        GUI::CViewportForm* viewport = shell.GetViewport();
        CRigEditSession& session = shell.GetRigEditSession();
        CJointEditTool& tool = shell.GetJointEditTool();
        ASSERT_TRUE( 0 == viewport->GetToggleChoice( "bones" ) && !session.IsActive() );

        // the place of the document: a model outside a pack keeps it in the rig edit folder of the cache
        CRigEditSession::SPlace place;
        ASSERT_TRUE( shell.GetRigEditPlace( AvShellPath( "model.gltf" ), place ) && place.quickLook );
        ASSERT_TRUE( place.documentLocation.HasSubstr( "rigedit" ) >= 0 && place.documentLocation.HasSubstr( "model.rigedit.json" ) >= 0 && "model.gltf" == place.assetPath );
        // the cache of an earlier run of the tests holds a document: it starts without one
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );

        // Skeleton Bind: the rig is read on a thread of a pool, then the model is built by the cooker
        ASSERT_TRUE( viewport->SetToggleChoice( "bones", 5 ) );
        ASSERT_TRUE( session.IsLoading() && shell.IsBusy() );
        for ( UInt32 i=0; i<400 && shell.IsBusy(); ++i )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( session.IsActive() && CRigEditSession::MODE_BIND == session.GetMode() && "rigtest" == session.GetImporterName() && !session.HadDocument() );
        ASSERT_TRUE( tool.IsDisplayBuilt() && 1 == cooker->builds && 3 == cooker->lastJointCount && 5 == viewport->GetToggleChoice( "bones" ) );
        ASSERT_TRUE( shell.GetJointPickTool().IsActive() );
        shell.GetRigSelection().Select( "Bone1" );
        fixture.Frames( 2 );
        ASSERT_TRUE( tool.GetGizmo().GetEnabled() && !tool.GetDrawList().IsEmpty() );
        ASSERT_TRUE( shell.GetInspector()->GetValue( "RigEdit@Document" ) == place.documentLocation );
        ASSERT_TRUE( 0 == shell.GetInspector()->GetValue( "RigEdit@Mode" ).HasSubstr( "Bind" ) );
        // the banner over the view says the mode; the layout lint has nothing to say about it
        {
            GUI::CLayoutLintOptions options;
            GUI::TLayoutLintFindingVector findings;
            GUI::CLayoutLint lint;
            lint.Run( *fixture.context, options, findings );
            UInt32 bannerProblems = 0;
            for ( size_t f=0; f<findings.size(); ++f )
            {
                if ( findings[ f ].severity < GUI::LAYOUTLINTSEVERITY_WARNING )
                    continue;
                if ( findings[ f ].widgetPath.HasSubstr( "RigEditBanner" ) >= 0 || findings[ f ].otherPath.HasSubstr( "RigEditBanner" ) >= 0 )
                {
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Rig edit banner lint: " << findings[ f ].widgetPath << " / " << findings[ f ].otherPath << ": " << findings[ f ].detail );
                    ++bannerProblems;
                }
            }
            ASSERT_TRUE( 0 == bannerProblems );
        }

        // a move of Bone1 in its rest pose is a setBind; the display is built again from the scene
        Float32 x = 0.0f, y = 0.0f;
        ASSERT_TRUE( BindAt( session, "Bone1", x, y ) && fabsf( x ) < 1e-4f && fabsf( y - 1.0f ) < 1e-4f );
        CORE::CString message;
        ASSERT_TRUE( tool.MoveJoint( "Bone1", MATH::CTVector3D< Float32 >( 0.5f, 0.0f, 0.0f ), message ) );
        ASSERT_TRUE( 1 == session.GetOperationCount() && session.IsModified() && 2 == cooker->builds && 1 == cooker->releases );
        ASSERT_TRUE( BindAt( session, "Bone1", x, y ) && fabsf( x - 0.5f ) < 1e-4f );
        ASSERT_TRUE( BindAt( session, "Bone2", x, y ) && fabsf( x ) < 1e-4f && fabsf( y - 2.0f ) < 1e-4f );
        ASSERT_FALSE( tool.MoveJoint( "NoSuchBone", MATH::CTVector3D< Float32 >( 1.0f, 0.0f, 0.0f ), message ) );

        // a drag of the gizmo: the disc in the middle moves the joint in the plane of the view
        tool.GetGizmo().SetMode( GUI::CTransformGizmoController::TGizmo::GIZMOMODE_TRANSLATE );
        fixture.Frames( 2 );
        Int32 px = 0, py = 0;
        ASSERT_TRUE( tool.GetGizmoSurfacePoint( px, py ) );
        tool.OnPointerMove( px, py, 0, 0 );
        tool.OnPointerButton( px, py, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
        tool.OnPointerMove( px + 6, py, 1u << GUI::MOUSEBUTTON_LEFT, 0 );
        tool.OnPointerMove( px + 12, py, 1u << GUI::MOUSEBUTTON_LEFT, 0 );
        tool.OnPointerButton( px + 12, py, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
        fixture.Frames( 1 );
        ASSERT_TRUE( 2 == session.GetOperationCount() );
        ASSERT_TRUE( BindAt( session, "Bone1", x, y ) && fabsf( x - 0.5f ) > 1e-3f );

        // the document actions (the keys Ctrl+Z, Ctrl+Y, Ctrl+S of the Rigging mode): undo, redo, save
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionDocumentUndo ) && 1 == session.GetOperationCount() );
        ASSERT_TRUE( BindAt( session, "Bone1", x, y ) && fabsf( x - 0.5f ) < 1e-4f );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionDocumentRedo ) && 2 == session.GetOperationCount() );
        ASSERT_TRUE( session.DescribeState().HasSubstr( "not saved" ) >= 0 );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionDocumentSave ) && !session.IsModified() );
        ASSERT_TRUE( CORE::FileExists( place.documentLocation ) );
        ASSERT_TRUE( session.DescribeState().HasSubstr( "Editing bind pose" ) == 0 && session.DescribeState().HasSubstr( "saved" ) >= 0 );
        // the line of the view has room for it in a window of 1280 pixels
        ASSERT_TRUE( session.DescribeState().Length() <= 90 );

        // the Joint page: the model position of the joint is typed in
        CORE::CString::StringVector editable;
        tool.GetEditableJointProperties( editable );
        ASSERT_TRUE( 3 == editable.size() );
        ASSERT_TRUE( tool.ApplyJointProperty( "Joint/Bind@ModelPosition", "0.25, 1, 0", message ) && 3 == session.GetOperationCount() );
        ASSERT_TRUE( BindAt( session, "Bone1", x, y ) && fabsf( x - 0.25f ) < 1e-3f && fabsf( y - 1.0f ) < 1e-3f );
        ASSERT_FALSE( tool.ApplyJointProperty( "Joint/Bind@ModelPosition", "not numbers", message ) );
        ASSERT_FALSE( tool.ApplyJointProperty( "Joint/Pose@Rotation", "0, 0, 45", message ) );

        // Pose: the bone of the display turns, nothing is recorded; Reset pose puts it back
        ASSERT_TRUE( viewport->SetToggleChoice( "bones", 4 ) && CRigEditSession::MODE_POSE == session.GetMode() );
        MATH::CTVector3D< Float32 > posedBefore, rest;
        ASSERT_TRUE( tool.GetJointModelPosition( "Bone1", posedBefore, rest ) );
        ASSERT_TRUE( tool.RotateJoint( "Bone0", MATH::CTVector3D< Float32 >::UnitZ(), 45.0f, message ) && 1 == tool.GetPosedBoneCount() && 3 == session.GetOperationCount() );
        MATH::CTVector3D< Float32 > posed;
        ASSERT_TRUE( tool.GetJointModelPosition( "Bone1", posed, rest ) && ( posed - posedBefore ).GetLength() > 0.1f );
        tool.ResetPose();
        ASSERT_TRUE( 0 == tool.GetPosedBoneCount() && tool.GetJointModelPosition( "Bone1", posed, rest ) && ( posed - posedBefore ).GetLength() < 1e-3f );

        // the forms that take a position of the model and a rotation relative to the parent
        const MATH::CTQuaternion< Float32 > quarterTurn = MATH::CTQuaternion< Float32 >::FromWXYZ( 0.70710678f, 0.0f, 0.0f, 0.70710678f );
        ASSERT_TRUE( tool.SetJointLocal( "Bone0", GUCEF_NULL, &quarterTurn, message ) && 1 == tool.GetPosedBoneCount() );
        ASSERT_TRUE( tool.GetJointModelPosition( "Bone1", posed, rest ) && ( posed - posedBefore ).GetLength() > 0.1f );
        tool.ResetPose();
        const MATH::CTVector3D< Float32 > target = posedBefore + MATH::CTVector3D< Float32 >( 0.0f, 0.0f, 0.25f );
        ASSERT_TRUE( tool.SetJointModelPosition( "Bone1", target, message ) && 1 == tool.GetPosedBoneCount() );
        ASSERT_TRUE( tool.GetJointModelPosition( "Bone1", posed, rest ) && ( posed - target ).GetLength() < 1e-3f );
        ASSERT_FALSE( tool.RotateJoint( "Bone0", MATH::CTVector3D< Float32 >(), 10.0f, message ) );
        tool.ResetPose();
        ASSERT_TRUE( 0 == tool.GetPosedBoneCount() && 3 == session.GetOperationCount() );

        // Off with a change that is not saved asks; No drops it and the model shows the rig as it was
        ASSERT_TRUE( viewport->SetToggleChoice( "bones", 5 ) );
        ASSERT_FALSE( shell.StopJointEdit( true ) );
        ASSERT_TRUE( GUCEF_NULL != shell.GetRigEditDialog() && shell.GetRigEditDialog()->IsOpen() && session.IsActive() );
        shell.GetRigEditDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_CANCEL );
        ASSERT_TRUE( session.IsActive() && session.IsModified() );
        ASSERT_FALSE( shell.StopJointEdit( true ) );
        shell.GetRigEditDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO );
        ASSERT_TRUE( !session.IsActive() && 3 == viewport->GetToggleChoice( "bones" ) );

        // the saved document is read again: its two edits apply
        ASSERT_TRUE( shell.StartJointEdit( CRigEditSession::MODE_BIND ) );
        for ( UInt32 i=0; i<400 && shell.IsBusy(); ++i )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( session.IsActive() && session.HadDocument() && 2 == session.GetOperationCount() && !session.IsModified() );
        ASSERT_TRUE( BindAt( session, "Bone1", x, y ) && fabsf( x - 0.5f ) > 1e-3f );
        ASSERT_TRUE( shell.StopJointEdit( true ) && !session.IsActive() );
        shell.CloseAsset();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( registered )
    {
        registry.UnregisterImporter( "rigtest" );
        registry.UnregisterCooker( "ogre" );
    }
    else
    {
        GUCEF_DELETE cooker;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShellAnimatorPoseNotKeyed( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Animator: leaving the Animator with a pose of the authored clip that is not keyed asks \"Discard the pose that is not keyed?\": No stays in the mode, Yes puts the joints back and leaves" )
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    CRigTestCooker* cooker = GUCEF_NEW CRigTestCooker();
    bool registered = false;
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        CShellFixture fixture( "shell_posekeyed" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CRigTestImporter() ) ) );
        ASSERT_TRUE( registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) ) );
        registered = true;
        CORE::CString relative;
        cooker->group = fixture.mounter.GetResourceGroup( AvShellPath( "model.gltf" ), relative );
        cooker->mesh = relative;
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CAnimatorWorkspace* animator = shell.GetAnimatorWorkspace();
        CWorkbenchAnimation* animation = shell.GetAnimation();
        CJointEditTool& tool = shell.GetJointEditTool();

        // a clip authored in the Animator, a joint posed and not keyed
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        ASSERT_TRUE( workspaces.SwitchTo( CAnimatorWorkspace::WorkspaceId ) && animator->IsActive() );
        CORE::CString problem;
        ASSERT_TRUE( animation->NewClip( "pose", 1.0f, problem ) && animation->GetAuthoring().IsOpen() );
        ASSERT_TRUE( shell.StartJointEdit( CRigEditSession::MODE_POSE ) );
        for ( UInt32 i=0; i<400 && shell.IsBusy(); ++i )
        {
            fixture.Frames( 1 );
            MT::ThreadDelay( 5 );
        }
        ASSERT_TRUE( CRigEditSession::MODE_POSE == shell.GetRigEditSession().GetMode() );
        ASSERT_TRUE( tool.RotateJoint( "Bone0", MATH::CTVector3D< Float32 >::UnitZ(), 30.0f, problem ) && 1 == tool.GetPosedBoneCount() );

        // leaving asks; No stays in the mode with the pose
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        ASSERT_TRUE( CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() && GUCEF_NULL != animator->GetLeaveDialog() && animator->GetLeaveDialog()->IsOpen() );
        GUI::CMessageBoxForm* dialog = animator->GetLeaveDialog();
        if ( GUCEF_NULL != dialog )
        {
            ASSERT_TRUE( dialog->GetWidget( "Text" )->GetProperty( GUI::EWidgetProperty_Text ).HasSubstr( "Discard the pose that is not keyed?" ) >= 0 );
            DumpPicture( fixture.Frames( 2 ), "animator_pose_not_keyed_" + CORE::CString( GetTestRenderer() ) );
            dialog->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO );
            ASSERT_TRUE( CAnimatorWorkspace::WorkspaceId == workspaces.GetActiveId() && 1 == tool.GetPosedBoneCount() );

            // Yes: the joint goes back to the clip, the Catalog is shown
            ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) && dialog->IsOpen() );
            dialog->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
            ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && 0 == tool.GetPosedBoneCount() );

            // nothing posed: no question
            ASSERT_TRUE( workspaces.SwitchTo( CAnimatorWorkspace::WorkspaceId ) && workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
            ASSERT_TRUE( CCatalogWorkspace::WorkspaceId == workspaces.GetActiveId() && !dialog->IsOpen() );
        }
        if ( shell.GetRigEditSession().IsActive() )
            ASSERT_TRUE( shell.StopJointEdit( false ) );
        animation->CloseClip();
        animation->CloseAuthoringForm();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        if ( registered )
        {
            registry.UnregisterImporter( "rigtest" );
            registry.UnregisterCooker( "ogre" );
        }
        else
        {
            GUCEF_DELETE cooker;
        }
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( registered )
    {
        registry.UnregisterImporter( "rigtest" );
        registry.UnregisterCooker( "ogre" );
    }
    else
    {
        GUCEF_DELETE cooker;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShellKindsAndPacks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: metadata files are hidden in the content browser until asked for, and counted; a recognised pack shows its summary in the inspector" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_pack" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        GUI::CContentBrowserForm* browser = shell.GetBrowser();
        CORE::CreatePathDirectories( fixture.dir + "/proj/Assets/Models/" );
        CORE::CreatePathDirectories( fixture.dir + "/proj/ProjectSettings/" );
        ASSERT_TRUE( WriteTestPng( fixture.dir + "/proj/Assets/Models/rock.png", 4, 4 ) && WriteTestFile( fixture.dir + "/proj/Assets/Models/rock.png.meta", "guid: 1" ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/proj/Assets/Models/hero.gltf", BuildTestGltf() ) && WriteTestFile( fixture.dir + "/proj/Assets/Models/hero.gltf.meta", "guid: 2" ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/proj/Assets/Demo.stscene", "scene" ) && WriteTestFile( fixture.dir + "/proj/Assets/Demo.stscene.meta", "guid: 3" ) );
        ASSERT_TRUE( WriteTestFile( fixture.dir + "/proj/ProjectSettings/ProjectVersion.txt", "m_EditorVersion: 2021.3.5f1\n" ) );
        ASSETCONVERTER::CAssetPluginRegistry& plugins = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
        ASSERT_TRUE( plugins.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CShellPackImporter() ) ) );
        ASSERT_TRUE( ASSETKIND_SCENE == CAssetTypeResolver::GetKind( "x/Demo.stscene" ) );

        // the metadata files are not listed, and the browser knows how many it left out
        ASSERT_TRUE( !browser->GetShowSidecars() );
        ASSERT_TRUE( browser->NavigateTo( "Local VFS", AvShellPath( "proj/Assets/Models" ) ) );
        CORE::CString::StringVector names = browser->GetListedNames();
        ASSERT_TRUE( Listed( names, "rock.png" ) && Listed( names, "hero.gltf" ) && !Listed( names, "rock.png.meta" ) && !Listed( names, "hero.gltf.meta" ) );
        ASSERT_TRUE( 2 == browser->GetHiddenSidecarCount() );
        const CORE::CString::StringVector& typeChoices = browser->GetTypeFilterChoices();
        ASSERT_TRUE( Listed( typeChoices, "Image" ) && Listed( typeChoices, "Model" ) && !Listed( typeChoices, "Metadata" ) && !Listed( typeChoices, "Texture" ) );

        // shown on request, with their own type
        browser->SetShowSidecars( true );
        names = browser->GetListedNames();
        ASSERT_TRUE( Listed( names, "rock.png.meta" ) && Listed( names, "hero.gltf.meta" ) && 0 == browser->GetHiddenSidecarCount() );
        ASSERT_TRUE( Listed( browser->GetTypeFilterChoices(), "Metadata" ) );
        browser->SetShowSidecars( false );
        ASSERT_TRUE( !Listed( browser->GetListedNames(), "rock.png.meta" ) && 2 == browser->GetHiddenSidecarCount() );

        // the pack: selecting its folder shows the engine, the version, the files per kind and the entry points
        ASSERT_TRUE(         browser->NavigateTo( "Local VFS", AvShellPath( CORE::CString::Empty ) ) );
        names = browser->GetListedNames();
        Int32 projIndex = -1;
        for ( size_t i=0; i<names.size(); ++i )
            if ( "proj/" == names[ i ] )
                projIndex = (Int32) i;
        ASSERT_TRUE( projIndex >= 0 );
        GUI::CContentBrowserForm::TInt32Vector selection;
        selection.push_back( projIndex );
        ASSERT_TRUE( browser->SelectItems( selection ) );
        fixture.Frames( 2 );
        const CAssetPackSummary& summary = shell.GetPackSummary();
        ASSERT_TRUE( summary.IsRecognisedPack() && "Unity" == summary.GetProfile().engine && "2021.3.5f1" == summary.GetProfile().engineVersion );
        ASSERT_TRUE( 1 == summary.GetKindCount( ASSETKIND_IMAGE ) && 1 == summary.GetKindCount( ASSETKIND_MODEL ) && 1 == summary.GetKindCount( ASSETKIND_SCENE ) && 1 == summary.GetKindCount( ASSETKIND_DOCUMENT ) );
        ASSERT_TRUE( 3 == summary.GetMetadataCount() && 7 == summary.GetFileCount() && summary.GetTotalSize() > 100 && !summary.IsTruncated() );
        const CORE::CDataNode& shown = shell.GetInspector()->GetData();
        ASSERT_TRUE( "Pack" == shown.GetName() && "Unity project" == shown.GetAttributeValue( "Type" ).AsString() && "Unity" == shown.GetAttributeValue( "Engine" ).AsString() && "2021.3.5f1" == shown.GetAttributeValue( "Version" ).AsString() );
        ASSERT_TRUE( 0 == shown.GetAttributeValue( "Files" ).AsString().HasSubstr( "4" ) && 0 == shown.GetAttributeValue( "Metadata files" ).AsString().HasSubstr( "3" ) );
        const CORE::CDataNode* kinds = shown.FindChild( "Kinds" );
        ASSERT_TRUE( GUCEF_NULL != kinds && "1" == kinds->GetAttributeValue( "Image" ).AsString() && "1" == kinds->GetAttributeValue( "Model" ).AsString() && GUCEF_NULL == kinds->FindChild( "Metadata" ) );
        ASSERT_TRUE( GUCEF_NULL == kinds->GetAttribute( "Metadata" ) );
        const CORE::CDataNode* entries = shown.FindChild( "Entry points" );
        ASSERT_TRUE( GUCEF_NULL != entries && "Assets/Demo.stscene" == entries->GetAttributeValue( "Candidate 1" ).AsString() );

        // a folder that is no pack is summarised only while nothing is open
        ASSERT_TRUE( shell.ShowFolderSummary( AvShellPath( "level" ) ) );
        ASSERT_TRUE( "Folder" == shell.GetInspector()->GetData().GetName() );
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "pic.png" ) ) );
        ASSERT_FALSE( shell.ShowFolderSummary( AvShellPath( "level" ) ) );

        ASSERT_TRUE( plugins.UnregisterImporter( "shelltestpack" ) );
        ASSERT_TRUE( ASSETKIND_OTHER == CAssetTypeResolver::GetKind( "x/Demo.stscene" ) );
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

    GUCEF_TESTFW_TESTCASE( "Shell: a source picture opens as an Image and GPU-ready data as a Texture: the tab and the inspector say so, and only a texture has its mip levels and compression" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_image" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( WriteTestDds( fixture.dir + "/block.dds", 8, 8, 0xF800 ) );
        ASSERT_TRUE( "3D" == shell.GetCenterTabTitle( 0 ) && "Image" == shell.GetCenterTabTitle( 1 ) && "UV layout" == shell.GetCenterTabTitle( 2 ) );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "pic.png" ) ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( ASSETKIND_IMAGE == shell.GetShownKind() && 1 == shell.GetCenterTab() && "Image" == shell.GetCenterTabTitle( 1 ) );
        const CORE::CDataNode& image = shell.GetInspector()->GetData();
        const CORE::CDataNode* picture = image.FindChild( "Picture" );
        ASSERT_TRUE( "Image" == image.GetName() && GUCEF_NULL != picture && "8" == picture->GetAttributeValue( "Width" ).AsString() );
        ASSERT_TRUE( GUCEF_NULL == picture->GetAttribute( "MipLevels" ) && GUCEF_NULL == picture->GetAttribute( "Compressed" ) && GUCEF_NULL == picture->GetAttribute( "Cube" ) );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "block.dds" ) ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( ASSETKIND_TEXTURE == shell.GetShownKind() && 1 == shell.GetCenterTab() && "Texture" == shell.GetCenterTabTitle( 1 ) );
        const CORE::CDataNode& texture = shell.GetInspector()->GetData();
        const CORE::CDataNode* block = texture.FindChild( "Picture" );
        ASSERT_TRUE( "Texture" == texture.GetName() && GUCEF_NULL != block && GUCEF_NULL != block->GetAttribute( "MipLevels" ) && GUCEF_NULL != block->GetAttribute( "Compressed" ) );

        // back to a model: the tab is called Image again
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        ASSERT_TRUE( "Image" == shell.GetCenterTabTitle( 1 ) );
        ASSERT_TRUE( CAssetOpener::Classify( fixture.dir + "/pic.png" ) == CAssetOpener::OPENKIND_FILE && CAssetOpener::Classify( fixture.dir + "/readme.txt" ) == CAssetOpener::OPENKIND_NONE );
        CORE::CString::StringVector patterns;
        CAssetOpener::GetTexturePatterns( patterns );
        ASSERT_TRUE( Listed( patterns, "*.png" ) && Listed( patterns, "*.dds" ) );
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


namespace {

bool
Overlaps( const GUI::CRect& a, const GUI::CRect& b )
{
    return a.left < b.left + b.width && b.left < a.left + a.width && a.top < b.top + b.height && b.top < a.top + a.height;
}

/**
 *  Checks the tool bar of the 3D view as it is laid out now: every toggle (its label and its control) is inside the tool bar, none is
 *  drawn over another, the tool bar is inside the 3D page, and the surface starts below it. Returns what is wrong, empty when nothing is.
 */
CORE::CString
CheckViewportToolbar( CWorkbenchShell& shell )
{
    GUI::CViewportForm* viewport = shell.GetViewport();
    GUI::CWidget* toolbar = viewport->GetWidget( "Toolbar" );
    if ( GUCEF_NULL == toolbar || !toolbar->IsVisible() )
        return "the tool bar is not shown";
    const GUI::CRect bar = toolbar->GetRect();
    GUI::CWidget* centre = shell.GetViewport()->GetWidget( "Surface" );
    const GUI::CRect surface = viewport->GetSurfaceRect();
    if ( GUCEF_NULL == centre || surface.top < bar.top + bar.height )
        return "the surface starts inside the tool bar";
    GUI::CRect parts[ 32 ];
    CORE::CString names[ 32 ];
    UInt32 count = 0;
    const GUI::CViewportForm::TToggleVector& toggles = viewport->GetToggles();
    for ( UInt32 i=0; i<(UInt32) toggles.size() && count < 30; ++i )
    {
        GUI::CWidget* widget = viewport->GetToggleWidget( toggles[ i ].id );
        if ( GUCEF_NULL == widget )
            return "toggle " + toggles[ i ].id + " has no widget";
        parts[ count ] = widget->GetRect();
        names[ count++ ] = toggles[ i ].text;
        GUI::CWidget* label = viewport->GetWidget( "ToggleLabel_" + CORE::UInt32ToString( i ) );
        if ( GUCEF_NULL != label )
        {
            parts[ count ] = label->GetRect();
            names[ count++ ] = toggles[ i ].text + " label";
        }
    }
    for ( UInt32 i=0; i<count; ++i )
    {
        if ( parts[ i ].left < bar.left || parts[ i ].left + parts[ i ].width > bar.left + bar.width || parts[ i ].top + parts[ i ].height > bar.top + bar.height )
            return names[ i ] + " is outside the tool bar (" + CORE::Int32ToString( parts[ i ].left + parts[ i ].width - bar.left ) + " of " + CORE::Int32ToString( bar.width ) + ")";
        for ( UInt32 j=i+1; j<count; ++j )
            if ( Overlaps( parts[ i ], parts[ j ] ) )
                return names[ i ] + " overlaps " + names[ j ];
    }
    return CORE::CString::Empty;
}

}

/*-------------------------------------------------------------------------*/

static void
TestShellViewportToolbar( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: the tool bar of the 3D view wraps into rows to its width, so that from 1000 pixels wide up nothing is drawn beyond it or over the inspector" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_toolbar" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        fixture.Frames( 4 );
        ASSERT_TRUE( shell.GetViewport()->GetToggles().size() >= 8 );

        GUI::CLayoutLintMatrix matrix;
        matrix.ClearSizes();
        const UInt32 sizes[] = { 1000, 700, 1280, 720, 1600, 900, 1920, 1080, 3440, 1440, 800, 600 };
        for ( UInt32 i=0; i<sizeof( sizes ) / sizeof( sizes[ 0 ] ); i+=2 )
            matrix.AddSize( sizes[ i ], sizes[ i+1 ] );
        UInt32 rowsAt1000 = 0, rowsAt3440 = 0;
        for ( UInt32 c=0; c<matrix.GetCombinationCount(); ++c )
        {
            const GUI::CLayoutLintMatrix::TCombination& combination = matrix.GetCombination( c );
            if ( combination.pseudoLocalized || combination.renderScale != 1 || combination.textScale != 1.0f || combination.lineSpacing != 1.0f )
                continue;
            matrix.ApplyCombination( c, *fixture.context );
            fixture.Frames( 4 );
            const CORE::CString problem = CheckViewportToolbar( shell );
            if ( combination.width >= 1000 )
            {
                if ( !problem.IsNULLOrEmpty() )
                    GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Toolbar at " << matrix.DescribeCombination( c ) << ": " << problem );
                ASSERT_TRUE( problem.IsNULLOrEmpty() );
            }
            else
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Toolbar at " << matrix.DescribeCombination( c ) << ": " << ( problem.IsNULLOrEmpty() ? CORE::CString( "fits" ) : problem ) );
            const UInt32 rows = (UInt32) shell.GetViewport()->GetWidget( "Toolbar" )->GetRect().height / 34;
            if ( 1000 == combination.width && 700 == combination.height )
                rowsAt1000 = rows;
            if ( 3440 == combination.width )
                rowsAt3440 = rows;
            IMAGE::TPixelMapPtr pixels = fixture.Frames( 1 );
            if ( ( 1000 == combination.width && 700 == combination.height ) || ( 1600 == combination.width && 900 == combination.height ) )
                DumpPicture( pixels, "toolbar_" + CORE::UInt32ToString( combination.width ) + "_" + CORE::CString( GetTestRenderer() ) );
        }
        matrix.Restore( *fixture.context );
        fixture.Frames( 4 );
        // a narrow window needs more rows than an ultrawide one, which keeps one
        ASSERT_TRUE( rowsAt1000 >= 2 && 1 == rowsAt3440 );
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

namespace {

/** The importer of the bone tool tests: the model of the shell folder is read as the test tube, with or without its skin */
class CTubeTestImporter : public ASSETCONVERTER::CIAssetImporter
{
    public:

    bool skinned;

    explicit CTubeTestImporter( bool withSkin ) : skinned( withSkin ) {}
    virtual CORE::CString GetName( void ) const { return "tubetest"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool CanImport( const CORE::CString& vfsPath, ASSETCONVERTER::CAssetPackContext& ) const { return 0 <= vfsPath.HasSubstr( "model.gltf", false ); }
    virtual bool Import( const CORE::CString&, ASSETCONVERTER::CAssetPackContext&, ASSETCONVERTER::CAssetScene& out, ASSETCONVERTER::CConversionReport& )
    {
        BuildTestTubeScene( out, skinned );
        return true;
    }
};

/** Frames until the shell is not busy any more (a rig is read, weights are solved); false when it stays busy */
template < class TFixture >
bool
WaitWhileBusy( TFixture& fixture, CWorkbenchShell& shell )
{
    for ( UInt32 i=0; i<800 && shell.IsBusy(); ++i )
    {
        fixture.Frames( 1 );
        MT::ThreadDelay( 5 );
    }
    fixture.Frames( 1 );
    return !shell.IsBusy();
}

/** The point of the surface of the session's model nearest to a point, as a click there gives it */
bool
SurfaceNear( CRigEditSession& session, Float64 x, Float64 y, Float64 z, CRigSurfaceProbe::TPoint& point, CRigSurfaceProbe::TVector& normal )
{
    CRigSurfaceProbe* probe = session.GetSurfaceProbe();
    return GUCEF_NULL != probe && probe->GetNearestSurfacePoint( CRigSurfaceProbe::TPoint( x, y, z ), point, normal );
}

Float64
JointY( const CRigEditSession& session, const CORE::CString& bone )
{
    MATH::TFloat32Matrix4D bind;
    return session.GetBindWorld( bone, bind ) ? (Float64) bind( 1, 3 ) : -1000.0;
}

/** The lint findings of warning and error about a widget whose path holds 'part' */
UInt32
LintProblemsOf( CShellFixture& fixture, const char* part )
{
    GUI::CLayoutLintOptions options;
    GUI::TLayoutLintFindingVector findings;
    GUI::CLayoutLint lint;
    lint.Run( *fixture.context, options, findings );
    UInt32 problems = 0;
    for ( size_t f=0; f<findings.size(); ++f )
    {
        if ( findings[ f ].severity < GUI::LAYOUTLINTSEVERITY_WARNING )
            continue;
        if ( findings[ f ].widgetPath.HasSubstr( part ) >= 0 || findings[ f ].otherPath.HasSubstr( part ) >= 0 )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Lint of " << part << ": " << findings[ f ].widgetPath << " / " << findings[ f ].otherPath << ": " << findings[ f ].detail );
            ++problems;
        }
    }
    return problems;
}

/** Counts the events of a notifier */
class CEventCounter : public CORE::CObserver
{
    public:

    UInt32 count;

    CEventCounter( CORE::CNotifier* notifier, const CORE::CEvent& id ) : CORE::CObserver(), count( 0 ), m_id( id ) { SubscribeTo( notifier, id ); }
    virtual ~CEventCounter() { UnsubscribeAllFromObserver(); }

    virtual void OnNotify( CORE::CNotifier* notifier, const CORE::CEvent& id, CORE::CICloneable* eventData ) GUCEF_VIRTUAL_OVERRIDE
    {
        if ( id == m_id )
            ++count;
    }

    private:

    CORE::CEvent m_id;
};

}

static void
TestShellAddChain( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: Add chain on a rigged tube fits a chain from the selected joint to the clicked tip with the options of the chain panel, replaces the joints below in one step with automatic weights after it, "
                           "fits it again with another count; insert, rename, re-parent and delete bones by the shell and the rig console command; quitting with rig edits that are not saved asks first" )
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    CRigTestCooker* cooker = GUCEF_NEW CRigTestCooker();
    bool registered = false;
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        CShellFixture fixture( "shell_addchain" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CTubeTestImporter( true ) ) ) );
        ASSERT_TRUE( registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) ) );
        registered = true;
        CORE::CString relative;
        cooker->group = fixture.mounter.GetResourceGroup( AvShellPath( "model.gltf" ), relative );
        cooker->mesh = relative;
        CRigEditSession::SPlace place;
        ASSERT_TRUE( shell.GetRigEditPlace( AvShellPath( "model.gltf" ), place ) );
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CRigEditSession& session = shell.GetRigEditSession();
        CAddChainTool& tool = shell.GetAddChainTool();
        CChainOptionsForm* form = shell.GetChainOptionsForm();
        ASSERT_TRUE( GUCEF_NULL != form );

        // Add chain without a session: the session reads the rig in Bind mode, then the tool starts from the selected joint
        shell.GetRigSelection().Select( "Bone1" );
        ASSERT_TRUE( shell.StartBoneTool( CWorkbenchShell::BONETOOL_ADD_CHAIN ) && CWorkbenchShell::BONETOOL_ADD_CHAIN == shell.GetActiveBoneTool() );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( session.IsActive() && CRigEditSession::MODE_BIND == session.GetMode() && GUCEF_NULL != session.GetSurfaceProbe() );
        ASSERT_TRUE( tool.IsActive() && "Bone1" == tool.GetAttach() && !tool.HasPreview() && !shell.GetJointPickTool().IsActive() );
        ASSERT_TRUE( !form->IsCreateEnabled() && tool.GetInstruction().HasSubstr( "tail tip" ) >= 0 );
        // the joint below Bone1 is what Replace would remove
        ASSERT_TRUE( 1 == tool.GetReplacedJoints().size() && "Bone2" == tool.GetReplacedJoints()[ 0 ] );

        // the options of the panel, then the tip: the top of the tube
        ASSERT_TRUE( form->SetOptionValue( "bones", "4" ) && form->SetOptionValue( "replace", "on" ) && form->SetOptionValue( "spacing", "even" ) );
        ASSERT_FALSE( form->SetOptionValue( "bones", "99" ) );
        ASSERT_TRUE( 4 == tool.GetOptions().boneCount && tool.GetOptions().replaceDescendants && !tool.GetOptions().tapered && tool.GetOptions().autoWeights );
        CRigSurfaceProbe::TPoint point;
        CRigSurfaceProbe::TVector normal;
        ASSERT_TRUE( SurfaceNear( session, 0.0, 3.2, 0.0, point, normal ) );
        CORE::CString message;
        ASSERT_TRUE( tool.PickSurface( point, normal, message ) && tool.HasPreview() && 5 == tool.GetFit().joints.size() );
        fixture.Frames( 2 );
        ASSERT_TRUE( form->IsCreateEnabled() && !tool.GetDrawList().IsEmpty() && form->GetStatus().HasSubstr( "Fitted 4 bones" ) == 0 );
        ASSERT_TRUE( 0 == LintProblemsOf( fixture, "ChainOptions" ) );
        // the chain panel from a small window to an ultrawide one: no findings, and the tool bar keeps one row at 3440
        {
            GUI::CLayoutLintMatrix matrix;
            matrix.ClearSizes();
            matrix.AddSize( 1000, 700 );
            matrix.AddSize( 3440, 1440 );
            for ( UInt32 c=0; c<matrix.GetCombinationCount(); ++c )
            {
                const GUI::CLayoutLintMatrix::TCombination& combination = matrix.GetCombination( c );
                if ( combination.pseudoLocalized || combination.renderScale != 1 || combination.textScale != 1.0f || combination.lineSpacing != 1.0f )
                    continue;
                matrix.ApplyCombination( c, *fixture.context );
                fixture.Frames( 4 );
                ASSERT_TRUE( 0 == LintProblemsOf( fixture, "ChainOptions" ) );
                if ( 3440 == combination.width )
                    ASSERT_TRUE( 1 == (UInt32) shell.GetViewport()->GetWidget( "Toolbar" )->GetRect().height / 34 );
            }
            matrix.Restore( *fixture.context );
            fixture.Frames( 4 );
        }
        // a click at the pixel where the tip is seen gives a fit too
        Int32 px = 0, py = 0;
        if ( tool.GetSurfacePoint( CRigSurfaceProbe::TPoint( 0.0, 2.0, 0.25 ), px, py ) )
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Add chain test: the side of the tube at y 2 is seen at " << px << ", " << py );
        ASSERT_TRUE( tool.PickSurface( point, normal, message ) );

        // Create: one step of the history, the old joint gone, then automatic weights with progress as a job
        ASSERT_TRUE( form->Press( "Create" ) );
        ASSERT_TRUE( !tool.IsActive() && 2 == session.GetOperationCount() && "Tail_01" == shell.GetRigSelection().GetPrimary() );
        ASSERT_TRUE( session.GetScene().FindNode( "Bone2" ) < 0 && session.GetScene().FindNode( "Tail_04" ) >= 0 );
        ASSERT_TRUE( fabs( JointY( session, "Tail_04" ) - 3.0 ) < 0.05 && JointY( session, "Tail_01" ) > 1.2 );
        ASSERT_TRUE( session.IsSolvingWeights() && shell.IsBusy() );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( 3 == session.GetOperationCount() && !session.GetWeightSummary().IsNULLOrEmpty() );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpAutoWeights == session.GetHistory()->GetOperation( 2 )->GetAttributeValue( "op" ).AsString() );
        ASSERT_TRUE( shell.GetJointPickTool().IsActive() && !shell.GetChainOptionsForm()->IsCreateEnabled() );

        // undo: the weights, then the chain whole
        ASSERT_TRUE( session.Undo() && 2 == session.GetOperationCount() );
        ASSERT_TRUE( session.Undo() && 0 == session.GetOperationCount() && session.GetScene().FindNode( "Bone2" ) >= 0 && session.GetScene().FindNode( "Tail_01" ) < 0 );
        ASSERT_TRUE( session.Redo() && session.Redo() && 3 == session.GetOperationCount() );

        // fitted again with six bones from the parameters of its addChain: one step, the names stay
        tool.SetOptions( SChainOptions() );
        ASSERT_TRUE( tool.Refit( "Tail_02", 6, message ) && session.GetScene().FindNode( "Tail_06" ) >= 0 && session.GetScene().FindNode( "Tail_07" ) < 0 );
        ASSERT_TRUE( 3 + 4 + 1 == session.GetOperationCount() && fabs( JointY( session, "Tail_06" ) - 3.0 ) < 0.05 );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) && 9 == session.GetOperationCount() );
        ASSERT_FALSE( tool.Refit( "Bone1", 6, message ) );

        // insert, rename, re-parent, delete
        ASSERT_TRUE( shell.InsertBone( "Tail_01", message ) && session.GetScene().FindNode( "Tail_01_split" ) >= 0 && "Tail_01_split" == shell.GetRigSelection().GetPrimary() );
        ASSERT_TRUE( shell.RenameBone( "Tail_01_split", "Mid", message ) && session.GetScene().FindNode( "Mid" ) >= 0 && "Mid" == shell.GetRigSelection().GetPrimary() );
        ASSERT_FALSE( shell.RenameBone( "Mid", "Bone0", message ) );
        ASSERT_TRUE( shell.ReparentBone( "Mid", "Bone0", message ) && "Bone0" == session.GetParentName( "Mid" ) );
        ASSERT_FALSE( shell.ReparentBone( "Bone0", "Mid", message ) );
        CORE::CString::StringVector bones;
        bones.push_back( "Mid" );
        ASSERT_TRUE( shell.DeleteBones( bones, message ) && session.GetScene().FindNode( "Mid" ) < 0 );
        const UInt32 before = session.GetOperationCount();

        // the same by the rig console command; Rename bone by its dialog
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        ASSERT_TRUE( commands.Run( "rig insert Tail_02" ) && session.GetScene().FindNode( "Tail_02_split" ) >= 0 );
        ASSERT_TRUE( commands.Run( "rig rename Tail_02_split Knee" ) && session.GetScene().FindNode( "Knee" ) >= 0 );
        ASSERT_TRUE( commands.Run( "rig reparent Knee none" ) && session.GetParentName( "Knee" ).IsNULLOrEmpty() );
        ASSERT_TRUE( commands.Run( "rig delete Knee" ) && session.GetScene().FindNode( "Knee" ) < 0 && before + 4 == session.GetOperationCount() );
        ASSERT_TRUE( commands.Run( "rig mirror Tail_03" ) );
        ASSERT_TRUE( commands.Run( "rig refit Tail_01 5" ) && session.GetScene().FindNode( "Tail_06" ) < 0 && session.GetScene().FindNode( "Tail_05" ) >= 0 );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( commands.Run( "rig weights Tail_05" ) && session.IsSolvingWeights() && WaitWhileBusy( fixture, shell ) );
        shell.GetRigSelection().Select( "Tail_03" );
        ASSERT_TRUE( shell.AskRenameBone() && GUCEF_NULL != shell.GetRigAskDialog() && shell.GetRigAskDialog()->IsOpen() );
        shell.GetRigAskDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_CANCEL );
        ASSERT_TRUE( session.GetScene().FindNode( "Tail_03" ) >= 0 );
        // the chain by the console: options, start, a point of the model, accept
        shell.GetRigSelection().Select( "Bone0" );
        ASSERT_TRUE( commands.Run( "rig addchain Bone0 bones=3 replace=off weights=off name=Spine" ) && tool.IsActive() && "Bone0" == tool.GetAttach() && 3 == tool.GetOptions().boneCount );
        ASSERT_TRUE( 3 == form->GetOptions().boneCount && "Spine" == form->GetOptions().name );
        ASSERT_TRUE( commands.Run( "rig pickat 0.3 0.9 0" ) && tool.HasPreview() );
        const UInt32 beforeSpine = session.GetOperationCount();
        ASSERT_TRUE( commands.Run( "rig accept" ) && !tool.IsActive() && session.GetScene().FindNode( "Spine_03" ) >= 0 && beforeSpine + 1 == session.GetOperationCount() && !session.IsSolvingWeights() );
        ASSERT_TRUE( commands.Run( "rig addchain Bone0" ) && tool.IsActive() && commands.Run( "rig cancel" ) && !tool.IsActive() );

        // quitting: a dialog asks; Cancel keeps the session and the window; Yes saves and lets the window close
        ASSERT_TRUE( session.IsModified() );
        CEventCounter approvals( &shell, CWorkbenchShell::QuitApprovedEvent );
        ASSERT_FALSE( shell.RequestQuit() );
        ASSERT_TRUE( shell.GetRigEditDialog()->IsOpen() && 0 == approvals.count );
        shell.GetRigEditDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_CANCEL );
        ASSERT_TRUE( session.IsActive() && session.IsModified() && 0 == approvals.count );
        ASSERT_FALSE( shell.RequestQuit() );
        shell.GetRigEditDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
        ASSERT_TRUE( 1 == approvals.count && !session.IsActive() && CORE::FileExists( place.documentLocation ) );
        // nothing left to ask: the window may close at once
        ASSERT_TRUE( shell.RequestQuit() && 1 == approvals.count );

        // the saved document holds the steps; read again they apply
        ASSERT_TRUE( shell.StartJointEdit( CRigEditSession::MODE_BIND ) && WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( session.IsActive() && session.HadDocument() && session.GetScene().FindNode( "Spine_03" ) >= 0 && session.GetScene().FindNode( "Tail_05" ) >= 0 );
        ASSERT_TRUE( shell.StopJointEdit( true ) );
        shell.CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        if ( registered )
        {
            registry.UnregisterImporter( "tubetest" );
            registry.UnregisterCooker( "ogre" );
        }
        else
            GUCEF_DELETE cooker;
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( registered )
    {
        registry.UnregisterImporter( "tubetest" );
        registry.UnregisterCooker( "ogre" );
    }
    else
    {
        GUCEF_DELETE cooker;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestShellAddBoneUnrigged( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: Add bone on a model without a skeleton starts a rig edit session, places the root bone in the volume under the click, offers automatic weights that skin the mesh, and a child bone of it follows; Esc ends the tool" )
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    CRigTestCooker* cooker = GUCEF_NEW CRigTestCooker();
    bool registered = false;
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        CShellFixture fixture( "shell_addbone" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CTubeTestImporter( false ) ) ) );
        ASSERT_TRUE( registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) ) );
        registered = true;
        CORE::CString relative;
        cooker->group = fixture.mounter.GetResourceGroup( AvShellPath( "model.gltf" ), relative );
        cooker->mesh = relative;
        CRigEditSession::SPlace place;
        ASSERT_TRUE( shell.GetRigEditPlace( AvShellPath( "model.gltf" ), place ) );
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );

        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        CRigEditSession& session = shell.GetRigEditSession();
        CAddBoneTool& tool = shell.GetAddBoneTool();
        shell.GetRigSelection().Clear();
        ASSERT_TRUE( shell.ExecuteAction( "RigAddBone" ) );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( session.IsActive() && session.GetScene().m_skins.empty() && tool.IsActive() && tool.GetParent().IsNULLOrEmpty() );
        ASSERT_TRUE( tool.GetInstruction().HasSubstr( "root bone" ) >= 0 );

        // the click on the side of the tube near its base: the joint lies on the axis
        CRigSurfaceProbe::TPoint point;
        CRigSurfaceProbe::TVector normal;
        CORE::CString message;
        ASSERT_FALSE( tool.Accept( message ) );
        ASSERT_TRUE( SurfaceNear( session, 0.0, 0.4, 0.5, point, normal ) );
        ASSERT_TRUE( tool.PickSurface( point, normal, message ) && tool.HasPreview() );
        // the facets of the 24-sided tube tilt the chord a little
        ASSERT_TRUE( fabs( tool.GetPreviewJoint().x ) < 0.05 && fabs( tool.GetPreviewJoint().z ) < 0.05 && fabs( tool.GetPreviewJoint().y - 0.4 ) < 0.02 );
        fixture.Frames( 2 );
        ASSERT_TRUE( !tool.GetDrawList().IsEmpty() );
        ASSERT_TRUE( tool.Accept( message ) && !tool.IsActive() && 1 == session.GetOperationCount() );
        ASSERT_TRUE( 1 == session.GetScene().m_skins.size() && session.GetScene().FindNode( CAddBoneTool::RootBoneName ) >= 0 );
        ASSERT_TRUE( fabs( JointY( session, CAddBoneTool::RootBoneName ) - 0.4 ) < 0.02 );

        // weights are offered: Yes skins the mesh on the joints of the skin
        ASSERT_TRUE( GUCEF_NULL != shell.GetRigAskDialog() && shell.GetRigAskDialog()->IsOpen() );
        ASSERT_FALSE( session.GetScene().m_meshes[ 0 ].subMeshes[ 0 ].IsSkinned() );
        shell.GetRigAskDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_YES );
        ASSERT_TRUE( session.IsSolvingWeights() && WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( 2 == session.GetOperationCount() && session.GetScene().m_meshes[ 0 ].subMeshes[ 0 ].IsSkinned() );

        // a child of the new bone by the console (name given); No to the weights leaves them
        ASSERT_TRUE( CAddBoneTool::RootBoneName == shell.GetRigSelection().GetPrimary() );
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands commands( shell, console );
        ASSERT_TRUE( commands.Run( "rig addbone RootBone name=Upper" ) && tool.IsActive() && CAddBoneTool::RootBoneName == tool.GetParent() );
        ASSERT_TRUE( commands.Run( "rig pickat 0.4 2.0 0" ) && tool.HasPreview() );
        ASSERT_TRUE( commands.Run( "rig accept" ) && session.GetScene().FindNode( "Upper" ) >= 0 && CAddBoneTool::RootBoneName == session.GetParentName( "Upper" ) );
        ASSERT_TRUE( fabs( JointY( session, "Upper" ) - 2.0 ) < 0.03 );
        ASSERT_TRUE( shell.GetRigAskDialog()->IsOpen() );
        shell.GetRigAskDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO );
        ASSERT_TRUE( 3 == session.GetOperationCount() && !session.IsSolvingWeights() );

        // Esc ends the tool without adding anything
        ASSERT_TRUE( shell.StartBoneTool( CWorkbenchShell::BONETOOL_ADD_BONE ) && tool.IsActive() );
        tool.OnKey( INPUT::KEYCODE_ESCAPE, true, 0 );
        ASSERT_TRUE( !tool.IsActive() && 3 == session.GetOperationCount() );
        ASSERT_TRUE( shell.StopJointEdit( false ) );
        shell.CloseAsset();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        if ( registered )
        {
            registry.UnregisterImporter( "tubetest" );
            registry.UnregisterCooker( "ogre" );
        }
        else
            GUCEF_DELETE cooker;
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( registered )
    {
        registry.UnregisterImporter( "tubetest" );
        registry.UnregisterCooker( "ogre" );
    }
    else
    {
        GUCEF_DELETE cooker;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** A textured quad with the material 'materialName', exported as a .mesh at 'diskPath' (the manual mesh is removed again) */
bool
WriteTexturedQuad( COgreWorkbenchStage& stage, const CORE::CString& diskPath, const CORE::CString& materialName )
{
    // the material exists while the mesh is made, so that the mesh names it; it is removed again: the view must find it in the script
    Ogre::MaterialPtr stand = Ogre::MaterialManager::getSingleton().create( materialName.STL_String(), Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::ManualObject* quad = sceneManager->createManualObject( "TexturedQuadMaker" );
    quad->begin( materialName.STL_String(), Ogre::RenderOperation::OT_TRIANGLE_LIST );
    const float xs[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
    const float ys[ 4 ] = { -1.0f, -1.0f, 1.0f, 1.0f };
    for ( UInt32 i=0; i<4; ++i )
    {
        quad->position( xs[ i ], ys[ i ], 0.0f );
        quad->normal( 0.0f, 0.0f, 1.0f );
        quad->textureCoord( xs[ i ] * 0.5f + 0.5f, 0.5f - ys[ i ] * 0.5f );
    }
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    Ogre::MeshPtr mesh = quad->convertToMesh( "TexturedQuadForTheFile", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    sceneManager->destroyManualObject( quad );
    CORE::CreatePathDirectories( diskPath );
    bool written = false;
    try
    {
        FILE* handle = fopen( diskPath.C_String(), "wb" );
        if ( GUCEF_NULL != handle )
        {
            Ogre::DataStreamPtr stream( OGRE_NEW Ogre::FileHandleDataStream( diskPath.STL_String(), handle, Ogre::DataStream::WRITE ) );
            Ogre::MeshSerializer serializer;
            serializer.exportMesh( mesh.get(), stream );
            stream->close();
        }
        written = CORE::FileExists( diskPath );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_IMPORTANT, "Shell test: The textured quad cannot be written: " << e.getFullDescription() );
    }
    Ogre::MeshManager::getSingleton().remove( mesh );
    Ogre::MaterialManager::getSingleton().remove( stand );
    return written;
}

}

static void
TestShellCookedMeshFromItsFolder( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: a cooked mesh opened from its folder (as Apply and cook writes it, out/desktop/<pack>/<asset>/) gets the material script beside it, and the pictures it names from the folder of the cook profile are found: it is not shown white" )
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        CShellFixture fixture( "shell_cookedfolder" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        const CORE::CString profile = fixture.dir + "/cooked/out/desktop";
        ASSERT_TRUE( WriteTexturedQuad( OgreStageOf( shell ), profile + "/wbpack_t/Quad/quad.mesh", "wbpack_t/Quad/Painted" ) );
        ASSERT_TRUE( WriteTestFile( profile + "/wbpack_t/Quad/Quad.material",
                                    "material \"wbpack_t/Quad/Painted\"\n{\n    technique\n    {\n        pass\n        {\n            texture_unit BaseColour\n            {\n"
                                    "                texture \"wbpack_t/textures/paint.png\" gamma\n            }\n        }\n    }\n}\n" ) );
        CORE::CreatePathDirectories( profile + "/wbpack_t/textures/" );
        ASSERT_TRUE( WriteTestPng( profile + "/wbpack_t/textures/paint.png", 8, 8 ) );

        // opened from the disk, the folder the pictures are named from is mounted with it: the profile folder, two above the mesh
        ASSERT_TRUE( profile == CAssetOpener::FindReferenceRoot( profile + "/wbpack_t/Quad/quad.mesh", AvShellPath( "cooked/out/desktop/wbpack_t/Quad" ) ) );
        ASSERT_TRUE( CAssetOpener::FindReferenceRoot( profile + "/wbpack_t/Quad/Quad.material", AvShellPath( "cooked/out/desktop/wbpack_t/Quad" ) ).IsNULLOrEmpty() );
        const CORE::CString meshPath = AvShellPath( "cooked/out/desktop/wbpack_t/Quad/quad.mesh" );
        CORE::CString relative;
        const CORE::CString group = fixture.mounter.GetResourceGroup( meshPath, relative );
        ASSERT_TRUE( !group.IsNULLOrEmpty() );
        ASSERT_TRUE( shell.OpenAsset( meshPath ) );
        fixture.Frames( 2 );
        CModelView& model = shell.GetModelView();
        ASSERT_TRUE( model.IsLoaded() && GUCEF_NULL != OgreEntityOf( model ) && 4 == model.GetStatistics().vertexCount );

        // the material of the script beside the mesh, with its picture found from the profile folder
        Ogre::MaterialPtr material = Ogre::MaterialManager::getSingleton().getByName( "wbpack_t/Quad/Painted", group.STL_String() );
        ASSERT_TRUE( material && 0 < material->getNumTechniques() && 0 < material->getTechnique( 0 )->getNumPasses() && 0 < material->getTechnique( 0 )->getPass( 0 )->getNumTextureUnitStates() );
        ASSERT_TRUE( Ogre::ResourceGroupManager::getSingleton().resourceExists( group.STL_String(), "wbpack_t/textures/paint.png" ) );
        // the entity shows it: its material (or the copy the view makes of it) has the picture, a stand-in has none
        Ogre::MaterialPtr shown = GUCEF_NULL != OgreEntityOf( model ) ? OgreEntityOf( model )->getSubEntity( 0 )->getMaterial() : Ogre::MaterialPtr();
        Ogre::Pass* pass = shown && 0 < shown->getNumTechniques() && 0 < shown->getTechnique( 0 )->getNumPasses() ? shown->getTechnique( 0 )->getPass( 0 ) : GUCEF_NULL;
        ASSERT_TRUE( GUCEF_NULL != pass );
        if ( GUCEF_NULL != pass )
        {
            GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "Cooked folder test: the entity shows " << shown->getName() << " with " << pass->getNumTextureUnitStates() << " texture units"
                << ( pass->getNumTextureUnitStates() > 0 ? ", the first " + CORE::CString( pass->getTextureUnitState( 0 )->getTextureName() ) : CORE::CString::Empty ) );
            ASSERT_TRUE( 0 < pass->getNumTextureUnitStates() && "wbpack_t/textures/paint.png" == CORE::CString( pass->getTextureUnitState( 0 )->getTextureName() ) );
        }
        shell.CloseAsset();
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

namespace {

/**
 *  The cooker of the weight painting test: it builds the skinned mesh and the skeleton of mesh 0 of the scene as an Ogre cooker
 *  does (the vertices in their order, the joints of the skin as bones with their index as handle), so that the skin weight
 *  display can stand in for it and bind it to the scene
 */
class CPaintTestCooker : public ASSETCONVERTER::CIAssetCooker
{
    public:

    UInt32 builds;
    UInt32 releases;

    CPaintTestCooker( void ) : builds( 0 ), releases( 0 ) {}
    virtual CORE::CString GetTargetName( void ) const { return "ogre"; }
    virtual UInt32 GetVersion( void ) const { return 1; }
    virtual bool Cook( const CORE::CString&, const CORE::CString&, const ASSETCONVERTER::CCookSettings&, ASSETCONVERTER::CConversionReport& ) { return false; }
    virtual bool BuildInMemory( const ASSETCONVERTER::CAssetScene& scene, const CORE::CDataNode& options, CORE::CDataNode& built, ASSETCONVERTER::CConversionReport& )
    {
        ++builds;
        return BuildTestOgreModel( scene, "painttest/" + options.GetAttributeValue( "name" ).AsString() + "/" + CORE::UInt32ToString( builds ), built );
    }
    virtual void ReleaseInMemory( const CORE::CDataNode& built )
    {
        ++releases;
        ReleaseTestOgreModel( built );
    }
};

/** The weight of a joint at the vertex of the painted surface nearest to a point */
Float32
PaintedWeight( CWorkbenchShell& shell, const CORE::CString& bone, const CWeightPaintTool::TPoint& at )
{
    CWeightPaintTool& tool = shell.GetWeightPaint()->GetTool();
    CORE::CString problem;
    Float32 weight = -1.0f;
    UInt32 vertex = 0;
    if ( !tool.SetBone( bone, problem ) || !tool.GetWeightAt( at, weight, vertex ) )
        return -1.0f;
    return weight;
}

}

static void
TestShellWeightPaint( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Shell: Skeleton Paint paints skin weights on the heat map: entry by the tool bar (a joint edit starts), a click picks the bone, a drag paints one paintWeights step without building the model again, the display follows, "
                           "Ctrl+Z and Ctrl+Y, a drag beside the model orbits, the brush panel and the test strip (the posed surface is picked), the rig console commands, merging on save, the legend and the layout lint" )
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    CPaintTestCooker* cooker = GUCEF_NEW CPaintTestCooker();
    bool registered = false;
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        CShellFixture fixture( "shell_weightpaint" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CTubeTestImporter( true ) ) ) );
        ASSERT_TRUE( registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) ) );
        registered = true;
        CRigEditSession::SPlace place;
        ASSERT_TRUE( shell.GetRigEditPlace( AvShellPath( "model.gltf" ), place ) );
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        ASSERT_TRUE( fixture.FullToolBar() );
        fixture.Frames( 2 );
        GUI::CViewportForm* viewport = shell.GetViewport();
        CRigEditSession& session = shell.GetRigEditSession();
        CWorkbenchWeightPaint* paint = shell.GetWeightPaint();
        ASSERT_TRUE( GUCEF_NULL != paint );
        CWeightPaintTool& tool = paint->GetTool();

        // the entry: the Paint choice of the Skeleton toggle starts a joint edit, reads the rig and prepares the surface
        ASSERT_TRUE( viewport->SetToggleChoice( "bones", 6 ) );
        ASSERT_TRUE( paint->IsOn() && shell.IsBusy() );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( session.IsActive() && tool.IsReady() && 6 == viewport->GetToggleChoice( "bones" ) );
        CModelView& model = shell.GetModelView();
        ASSERT_TRUE( CModelView::DISPLAYMODE_BONE_WEIGHTS == model.GetDisplayMode() && model.GetWeightDisplay().IsAttached() && model.GetWeightDisplay().IsBound() );
        ASSERT_TRUE( !shell.GetJointPickTool().IsActive() && shell.GetJointEditTool().IsSuspended() && !shell.GetJointEditTool().GetGizmo().GetEnabled() );
        ASSERT_TRUE( paint->IsPanelShown() && paint->IsLegendShown() && paint->GetLegend()->IsRampShown() );
        ASSERT_TRUE( 1 == cooker->builds );
        model.FrameInController( shell.GetController() );
        shell.GetStage().ApplyController( shell.GetController() );
        shell.GetRigSelection().Clear();
        fixture.Frames( 2 );
        ASSERT_TRUE( tool.GetBone().IsNULLOrEmpty() && tool.GetInstruction().HasSubstr( "pick the bone" ) >= 0 );
        GUI::CIViewportController* chain = viewport->GetController();
        ASSERT_TRUE( GUCEF_NULL != chain );

        // a click on the model with no bone picks the bone that owns the spot
        Int32 x = 0, y = 0;
        ASSERT_TRUE( tool.GetSurfacePoint( CWeightPaintTool::TPoint( 0.0f, 0.5f, 0.0f ), x, y ) );
        chain->ClearEventConsumed();
        chain->OnPointerMove( x, y, 0, 0 );
        chain->OnPointerButton( x, y, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
        chain->OnPointerButton( x, y, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
        fixture.Frames( 2 );
        ASSERT_TRUE( "Bone0" == tool.GetBone() && "Bone0" == shell.GetRigSelection().GetPrimary() && 0 == session.GetOperationCount() );
        ASSERT_TRUE( paint->GetLegend()->GetTitle().HasSubstr( "Bone0" ) >= 0 && "Bone0" == paint->GetSettingsForm()->GetBone() );
        ASSERT_TRUE( !tool.GetDrawList().IsEmpty() );

        // a drag on the model paints Bone1 up into the part of Bone0: one step, no new model, the display has the weights
        CORE::CString problem;
        ASSERT_TRUE( tool.SetBone( "Bone1", problem ) );
        SWeightBrushSettings brush = tool.GetSettings();
        brush.radius = 0.3f;
        brush.strength = 0.8f;
        tool.SetSettings( brush );
        // the line of the view has room for it in a window of 1280 pixels
        ASSERT_TRUE( tool.GetInstruction().HasSubstr( "Painting Bone1" ) == 0 && tool.GetInstruction().Length() <= 90 );
        CWeightPaintSurface::SHit hit;
        ASSERT_TRUE( tool.PickModel( x, y, hit ) );
        const CWeightPaintTool::TPoint painted = hit.point;
        ASSERT_TRUE( 0.0f == PaintedWeight( shell, "Bone1", painted ) );
        Int32 x2 = 0, y2 = 0;
        ASSERT_TRUE( tool.GetSurfacePoint( CWeightPaintTool::TPoint( 0.0f, 0.9f, 0.0f ), x2, y2 ) );
        const float yawBefore = shell.GetController().GetEye().x;
        chain->OnPointerButton( x, y, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
        ASSERT_TRUE( tool.IsStroking() );
        chain->OnPointerMove( ( x + x2 ) / 2, ( y + y2 ) / 2, 1u << GUI::MOUSEBUTTON_LEFT, 0 );
        fixture.Frames( 1 );
        chain->OnPointerMove( x2, y2, 1u << GUI::MOUSEBUTTON_LEFT, 0 );
        fixture.Frames( 1 );
        chain->OnPointerButton( x2, y2, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
        fixture.Frames( 2 );
        ASSERT_TRUE( !tool.IsStroking() && 1 == session.GetOperationCount() && 1 == tool.GetStatistics().strokes && tool.GetStatistics().dabs >= 3 );
        ASSERT_TRUE( yawBefore == shell.GetController().GetEye().x && 1 == cooker->builds );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpPaintWeights == session.GetHistory()->GetOperation( 0 )->GetAttributeValueOrChildValueByName( "op" ).AsString() );
        const Float32 weight = PaintedWeight( shell, "Bone1", painted );
        ASSERT_TRUE( weight > 0.5f && weight <= 0.81f );
        Float32 at = 0.0f;
        UInt32 vertex = 0;
        ASSERT_TRUE( tool.GetWeightAt( painted, at, vertex ) );
        ASSERT_TRUE( fabsf( model.GetWeightDisplay().GetShownWeight( vertex ) - at ) < 1e-5f );
        DumpPicture( fixture.Frames( 1 ), "weightpaint_tube_" + CORE::CString( GetTestRenderer() ) );

        // undo and redo (the document actions of the Rigging mode): the weights and the display go and come, the model is not built again
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionDocumentUndo ) );
        fixture.Frames( 1 );
        ASSERT_TRUE( 0 == session.GetOperationCount() && 0.0f == PaintedWeight( shell, "Bone1", painted ) && 0.0f == model.GetWeightDisplay().GetShownWeight( vertex ) );
        ASSERT_TRUE( shell.ExecuteAction( CWorkbenchShell::ActionDocumentRedo ) );
        fixture.Frames( 1 );
        ASSERT_TRUE( 1 == session.GetOperationCount() && fabsf( model.GetWeightDisplay().GetShownWeight( vertex ) - weight ) < 1e-5f && 1 == cooker->builds && tool.IsReady() );

        // beside the model the drag is the camera's
        chain->ClearEventConsumed();
        chain->OnPointerButton( 3, 60, GUI::MOUSEBUTTON_LEFT, true, 1, 0 );
        ASSERT_FALSE( tool.IsStroking() );
        chain->OnPointerMove( 80, 70, 1u << GUI::MOUSEBUTTON_LEFT, 0 );
        chain->OnPointerButton( 80, 70, GUI::MOUSEBUTTON_LEFT, false, 1, 0 );
        ASSERT_TRUE( yawBefore != shell.GetController().GetEye().x && 1 == session.GetOperationCount() );
        model.FrameInController( shell.GetController() );
        shell.GetStage().ApplyController( shell.GetController() );
        fixture.Frames( 2 );

        // keys: Esc drops a stroke under way, [ and ] size the brush, M turns the mode
        ASSERT_TRUE( tool.BeginStrokeAt( x, y, INPUT::KEYMOD_CTRL ) && tool.IsStroking() );
        tool.OnKey( INPUT::KEYCODE_ESCAPE, true, 0 );
        ASSERT_TRUE( !tool.IsStroking() && tool.IsReady() && 1 == session.GetOperationCount() && fabsf( PaintedWeight( shell, "Bone1", painted ) - weight ) < 1e-6f );
        const Float32 radius = tool.GetSettings().radius;
        tool.OnKey( INPUT::KEYCODE_RBRACKET, true, 0 );
        ASSERT_TRUE( tool.GetSettings().radius > radius );
        tool.OnKey( INPUT::KEYCODE_M, true, 0 );
        ASSERT_TRUE( SWeightBrushSettings::MODE_SUBTRACT == tool.GetSettings().mode );

        // the panel changes the brush
        CWeightPaintSettingsForm* form = paint->GetSettingsForm();
        ASSERT_TRUE( form->SetOptionValue( "mode", "smooth" ) && form->SetOptionValue( "strength", "35" ) && form->SetOptionValue( "radius", "0.2" ) );
        ASSERT_TRUE( SWeightBrushSettings::MODE_SMOOTH == tool.GetSettings().mode && fabsf( tool.GetSettings().strength - 0.35f ) < 1e-6f && fabsf( tool.GetSettings().radius - 0.2f ) < 1e-4f );
        ASSERT_TRUE( form->SetOptionValue( "bone", "Bone2" ) && "Bone2" == tool.GetBone() );
        ASSERT_TRUE( form->SetOptionValue( "mode", "add" ) && form->Press( "Undo" ) && 0 == session.GetOperationCount() );
        fixture.Frames( 1 );
        ASSERT_TRUE( form->Press( "Redo" ) && 1 == session.GetOperationCount() );

        // the test strip: the chain from Bone0 bends, the surface is picked where it is seen; reset puts it back
        ASSERT_TRUE( tool.SetBone( "Bone0", problem ) );
        fixture.Frames( 1 );
        CRigTestStripForm* test = paint->GetTestForm();
        ASSERT_TRUE( test->SetOptionValue( "bend", "-60" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( tool.GetTester().IsPosed() && 3 == tool.GetTester().GetBones().size() && OgreEntityOf( model )->getSkeleton()->getBone( "Bone1" )->isManuallyControlled() );
        ASSERT_TRUE( tool.PickModel( x, y, hit ) || !tool.GetSurface()->IsPosed() == false );
        ASSERT_TRUE( tool.GetSurface()->IsPosed() );
        Float32 top = 0.0f;
        for ( UInt32 w=0; w<tool.GetSurface()->GetWeldCount(); ++w )
            top = std::max( top, fabsf( tool.GetSurface()->GetPosition( w ).x ) + fabsf( tool.GetSurface()->GetPosition( w ).z ) );
        ASSERT_TRUE( top > 1.0f );
        DumpPicture( fixture.Frames( 1 ), "weightpaint_tube_bent_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( test->SetOptionValue( "stretch", "1.5" ) && test->SetOptionValue( "twist", "30" ) );
        fixture.Frames( 1 );
        test->PressReset();
        fixture.Frames( 1 );
        ASSERT_TRUE( !tool.GetTester().IsPosed() && !OgreEntityOf( model )->getSkeleton()->getBone( "Bone1" )->isManuallyControlled() );
        ASSERT_TRUE( tool.PickModel( x, y, hit ) && !tool.GetSurface()->IsPosed() && 1 == session.GetOperationCount() );

        // the console says and does the same
        GUI::CDeveloperConsoleForm console( fixture.context );
        ASSERT_TRUE( console.Build() );
        CWorkbenchConsoleCommands consoleCommands( shell, console );
        CWorkbenchConsoleCommands* commands = &consoleCommands;
        ASSERT_TRUE( commands->Run( "rig brush mode add radius 0.25 strength 0.5 falloff linear surface on" ) );
        ASSERT_TRUE( SWeightBrushSettings::FALLOFF_LINEAR == tool.GetSettings().falloff );
        ASSERT_TRUE( commands->Run( "rig bone Bone2" ) && "Bone2" == tool.GetBone() );
        ASSERT_TRUE( commands->Run( "rig dab 0 1.8 0.25" ) && 2 == session.GetOperationCount() );
        ASSERT_TRUE( commands->Run( "rig stroke 0 1.7 0.25 0 1.5 0.25" ) && 3 == session.GetOperationCount() );
        ASSERT_TRUE( PaintedWeight( shell, "Bone2", CWeightPaintTool::TPoint( 0.0f, 1.8f, 0.25f ) ) > 0.2f );
        ASSERT_TRUE( commands->Run( "rig weight 0 1.8 0.25" ) && commands->Run( "rig stats" ) && commands->Run( "rig pickbone 0 2.8 0.25" ) && "Bone2" == tool.GetBone() );
        ASSERT_TRUE( commands->Run( "rig test bend 20 chain off" ) && tool.GetTester().IsPosed() && 1 == tool.GetTester().GetBones().size() );
        ASSERT_TRUE( commands->Run( "rig test reset" ) && !tool.GetTester().IsPosed() );
        ASSERT_TRUE( commands->Run( "rig heat dominant" ) && CModelView::DISPLAYMODE_DOMINANT_BONE == model.GetDisplayMode() );
        fixture.Frames( 2 );
        ASSERT_TRUE( !paint->GetLegend()->IsRampShown() );
        DumpPicture( fixture.Frames( 1 ), "weightpaint_tube_mainbone_" + CORE::CString( GetTestRenderer() ) );
        ASSERT_TRUE( commands->Run( "rig heat on" ) && CModelView::DISPLAYMODE_BONE_WEIGHTS == model.GetDisplayMode() );

        // the panel and the legend from a small window to an ultrawide one: no findings, and the tool bar keeps one row at 3440
        fixture.Frames( 2 );
        ASSERT_TRUE( 0 == LintProblemsOf( fixture, "WeightPaint" ) && 0 == LintProblemsOf( fixture, "WeightLegend" ) );
        {
            GUI::CLayoutLintMatrix matrix;
            matrix.ClearSizes();
            matrix.AddSize( 1000, 700 );
            matrix.AddSize( 1920, 1080 );
            matrix.AddSize( 3440, 1440 );
            for ( UInt32 c=0; c<matrix.GetCombinationCount(); ++c )
            {
                const GUI::CLayoutLintMatrix::TCombination& combination = matrix.GetCombination( c );
                if ( combination.pseudoLocalized || combination.renderScale != 1 || combination.textScale != 1.0f || combination.lineSpacing != 1.0f )
                    continue;
                matrix.ApplyCombination( c, *fixture.context );
                fixture.Frames( 4 );
                ASSERT_TRUE( 0 == LintProblemsOf( fixture, "WeightPaint" ) && 0 == LintProblemsOf( fixture, "WeightLegend" ) && 0 == LintProblemsOf( fixture, "RigEditBanner" ) );
                if ( 3440 == combination.width )
                {
                    ASSERT_TRUE( 1 == (UInt32) viewport->GetWidget( "Toolbar" )->GetRect().height / 34 );
                    DumpPicture( fixture.Frames( 1 ), "weightpaint_tube_3440_" + CORE::CString( GetTestRenderer() ) );
                }
            }
            matrix.Restore( *fixture.context );
            fixture.Frames( 4 );
        }

        // save merges the strokes: three paint steps become one setWeights; the history keeps them
        ASSERT_TRUE( session.GetCompactOnSave() && shell.ExecuteAction( CWorkbenchShell::ActionDocumentSave ) && !session.IsModified() );
        ASSERT_TRUE( 2 == session.GetLastCompacted() && 3 == session.GetOperationCount() );
        ASSETCONVERTER::CRigEditDocument document;
        ASSERT_TRUE( document.Load( place.documentVfsPath, problem ) && 1 == document.GetOperationCount() );
        ASSERT_TRUE( ASSETCONVERTER::CRigEditDocument::OpSetWeights == document.GetOperation( 0 )->GetAttributeValueOrChildValueByName( "op" ).AsString() );
        const Float32 kept = PaintedWeight( shell, "Bone2", CWeightPaintTool::TPoint( 0.0f, 1.8f, 0.25f ) );

        // Done: the view is shaded with the painted weights, the joint edit goes on
        ASSERT_TRUE( form->Press( "Done" ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !paint->IsOn() && !paint->IsPanelShown() && !paint->IsLegendShown() && CModelView::DISPLAYMODE_SHADED == model.GetDisplayMode() );
        ASSERT_TRUE( session.IsActive() && model.GetWeightDisplay().IsAttached() && shell.GetJointPickTool().IsActive() && !shell.GetJointEditTool().IsSuspended() );
        ASSERT_TRUE( 5 == viewport->GetToggleChoice( "bones" ) && 1 == cooker->builds );

        // a bone operation builds the model again; the saved document gives the weights back; Ctrl+Shift+P paints again
        ASSERT_TRUE( shell.StopJointEdit( true ) && !session.IsActive() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_P, INPUT::KEYMOD_CTRL | INPUT::KEYMOD_SHIFT ) && paint->IsOn() );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( tool.IsReady() && session.HadDocument() && 1 == session.GetOperationCount() && 2 == cooker->builds );
        ASSERT_TRUE( fabsf( PaintedWeight( shell, "Bone2", CWeightPaintTool::TPoint( 0.0f, 1.8f, 0.25f ) ) - kept ) < 1e-4f );
        ASSERT_TRUE( shell.RenameBone( "Bone2", "Tip", problem ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 3 == cooker->builds && tool.IsReady() && CModelView::DISPLAYMODE_BONE_WEIGHTS == model.GetDisplayMode() && model.GetWeightDisplay().IsBound() );
        ASSERT_TRUE( fabsf( PaintedWeight( shell, "Tip", CWeightPaintTool::TPoint( 0.0f, 1.8f, 0.25f ) ) - kept ) < 1e-4f );
        // leaving with changes asks; dropped, the painting ends with the session
        ASSERT_TRUE( viewport->SetToggleChoice( "bones", 1 ) );
        ASSERT_TRUE( !paint->IsOn() );
        ASSERT_TRUE( GUCEF_NULL != shell.GetRigEditDialog() && shell.GetRigEditDialog()->IsOpen() );
        shell.GetRigEditDialog()->Choose( GUI::CMessageBoxForm::MESSAGEBOXRESULT_NO );
        fixture.Frames( 2 );
        ASSERT_TRUE( !session.IsActive() && !paint->IsLegendShown() );
        shell.CloseAsset();
        fixture.Frames( 1 );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( registered )
    {
        registry.UnregisterImporter( "tubetest" );
        registry.UnregisterCooker( "ogre" );
    }
    else
    {
        GUCEF_DELETE cooker;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

bool
IsBelowWidget( const GUI::CWidget* widget, const GUI::CWidget* ancestor )
{
    for ( const GUI::CWidget* w=widget; GUCEF_NULL != w; w=w->GetParentWidget() )
        if ( w == ancestor )
            return true;
    return false;
}

}

/*-------------------------------------------------------------------------*/

static void
TestShellRiggingMode( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "Rigging: entering the Rigging mode starts the joint edit of the rest pose; Paint shows the tab Weights with the brush docked, Add chain the tab Tool with the chain options docked, Joint comes back when the tool ends; "
                           "Bind and Pose test are the edit mode control; a rig edit marks the mode, Ctrl+Z, Ctrl+Y and Ctrl+S are the rig's in Rigging and nobody's in the Catalog; the session outlives a switch of the mode" )
    ASSETCONVERTER::CAssetPluginRegistry& registry = ASSETCONVERTER::CAssetConverterGlobal::Instance()->GetPluginRegistry();
    CPaintTestCooker* cooker = GUCEF_NEW CPaintTestCooker();
    bool registered = false;
    try
    {
        if ( GetMainTestWindow().IsNULL() )
            GUCEF_TESTFW_SKIP( GetNoWindowReason().C_String() );
        ASSETCONVERTER::TAssetCookerPtr existing;
        if ( registry.TryGetCooker( "ogre", existing ) )
            GUCEF_TESTFW_SKIP( "an Ogre cooker is registered: this test brings its own" );
        CShellFixture fixture( "shell_rigging" );
        ASSERT_TRUE( fixture.ready );
        CWorkbenchShell& shell = *fixture.shell;
        ASSERT_TRUE( registry.RegisterImporter( ASSETCONVERTER::TAssetImporterPtr( GUCEF_NEW CTubeTestImporter( true ) ) ) );
        ASSERT_TRUE( registry.RegisterCooker( ASSETCONVERTER::TAssetCookerPtr( cooker ) ) );
        registered = true;
        CRigEditSession::SPlace place;
        ASSERT_TRUE( shell.GetRigEditPlace( AvShellPath( "model.gltf" ), place ) );
        if ( CORE::DirExists( CORE::RelativePath( place.cookRequest.cacheFolder ) ) )
            CORE::DeleteDir( CORE::RelativePath( place.cookRequest.cacheFolder ), true );
        ASSERT_TRUE( shell.OpenAsset( AvShellPath( "model.gltf" ) ) );
        fixture.Frames( 2 );
        GUI::CWorkspaceManager& workspaces = shell.GetFrame()->GetWorkspaces();
        CRiggingWorkspace* rigging = shell.GetRiggingWorkspace();
        CRigEditSession& session = shell.GetRigEditSession();
        ASSERT_TRUE( GUCEF_NULL != rigging && !session.IsActive() );

        // entering: joint edit of the rest pose
        ASSERT_TRUE( workspaces.SwitchTo( CRiggingWorkspace::WorkspaceId ) );
        fixture.Frames( 1 );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( session.IsActive() && CRigEditSession::MODE_BIND == session.GetMode() && CRigEditSession::MODE_BIND == rigging->GetEditMode() );
        ASSERT_TRUE( 0 == GUI::CWidget::As< GUI::CTabControl >( rigging->GetEditModeControl() )->GetActiveTab() );
        ASSERT_TRUE( rigging->GetBadge().IsNULLOrEmpty() && CRiggingWorkspace::TAB_JOINT == rigging->GetTab() );
        ASSERT_TRUE( rigging->GetStatusText().HasSubstr( "Bind", false ) >= 0 || rigging->GetStatusText().HasSubstr( "bind", false ) >= 0 );

        // Paint: the tab Weights with the brush docked in it
        shell.GetRigSelection().Select( "Bone1" );
        ASSERT_TRUE( rigging->HandleAction( CRiggingWorkspace::ActionPaint ) );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CRiggingWorkspace::TOOL_PAINT == rigging->GetActiveTool() && CRiggingWorkspace::TAB_WEIGHTS == rigging->GetTab() );
        ASSERT_TRUE( shell.GetWeightPaint()->IsPanelShown() && shell.GetWeightPaint()->GetPanelHost()->IsEffectivelyVisible() );
        ASSERT_TRUE( shell.GetWeightPaint()->GetPanelHost()->GetParentWidget()->GetParentWidget() == rigging->GetTabHost( CRiggingWorkspace::TAB_WEIGHTS ) );
        const GUI::CRect panelRect = shell.GetWeightPaint()->GetPanelHost()->GetRect();
        const GUI::CRect pageRect = rigging->GetTabHost( CRiggingWorkspace::TAB_WEIGHTS )->GetRect();
        ASSERT_TRUE( panelRect.left >= pageRect.left && panelRect.left + panelRect.width <= pageRect.left + pageRect.width + 1 );
        // Select ends it: back to Joint
        ASSERT_TRUE( rigging->StartTool( CRiggingWorkspace::TOOL_SELECT ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( !shell.GetWeightPaint()->IsOn() && CRiggingWorkspace::TAB_JOINT == rigging->GetTab() );

        // Add chain: the tab Tool with the chain options docked
        ASSERT_TRUE( rigging->HandleAction( CRiggingWorkspace::ActionAddChain ) );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        fixture.Frames( 3 );
        ASSERT_TRUE( CRiggingWorkspace::TOOL_ADDCHAIN == rigging->GetActiveTool() && CRiggingWorkspace::TAB_TOOL == rigging->GetTab() );
        ASSERT_TRUE( shell.GetChainFormHost()->IsEffectivelyVisible() && IsBelowWidget( shell.GetChainFormHost(), rigging->GetTabHost( CRiggingWorkspace::TAB_TOOL ) ) );
        // the frames of the shell do not put it back over the view
        fixture.Frames( 3 );
        ASSERT_TRUE( IsBelowWidget( shell.GetChainFormHost(), rigging->GetTabHost( CRiggingWorkspace::TAB_TOOL ) ) && "0,0 0,0" == shell.GetChainFormHost()->GetProperty( GUI::EWidgetProperty_Position ) );
        shell.CancelBoneTool();
        fixture.Frames( 2 );
        ASSERT_TRUE( CRiggingWorkspace::TOOL_SELECT == rigging->GetActiveTool() && CRiggingWorkspace::TAB_JOINT == rigging->GetTab() );

        // a rig edit: the badge; the document keys in Rigging
        CORE::CString message;
        ASSERT_TRUE( shell.GetJointEditTool().MoveJoint( "Bone1", MATH::CTVector3D< Float32 >( 0.05f, 0.0f, 0.0f ), message ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( 1 == session.GetOperationCount() && "*" == rigging->GetBadge() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL ) && 0 == session.GetOperationCount() );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_Y, INPUT::KEYMOD_CTRL ) && 1 == session.GetOperationCount() );

        // in the Catalog the keys are nobody's: the rig edits stay as they are; the session outlives the switch
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_Z, INPUT::KEYMOD_CTRL ) );
        ASSERT_FALSE( shell.HandleKey( INPUT::KEYCODE_S, INPUT::KEYMOD_CTRL ) );
        ASSERT_TRUE( session.IsActive() && 1 == session.GetOperationCount() && session.IsModified() );
        ASSERT_TRUE( workspaces.SwitchTo( CRiggingWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( shell.HandleKey( INPUT::KEYCODE_S, INPUT::KEYMOD_CTRL ) && !session.IsModified() );
        fixture.Frames( 2 );
        ASSERT_TRUE( rigging->GetBadge().IsNULLOrEmpty() );

        // Pose test by the edit mode control
        GUI::CWidget::As< GUI::CTabControl >( rigging->GetEditModeControl() )->SetActiveTab( 1 );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        fixture.Frames( 2 );
        ASSERT_TRUE( session.IsActive() && CRigEditSession::MODE_POSE == session.GetMode() );
        ASSERT_TRUE( rigging->HandleAction( CRiggingWorkspace::ActionBind ) );
        ASSERT_TRUE( WaitWhileBusy( fixture, shell ) );
        ASSERT_TRUE( CRigEditSession::MODE_BIND == session.GetMode() );

        // the menu of the mode
        GUI::TContextMenuItemVector items;
        rigging->GetMenuItems( items );
        ASSERT_TRUE( items.size() > 10 );
        ASSERT_TRUE( shell.StopJointEdit( false ) );
        ASSERT_TRUE( workspaces.SwitchTo( CCatalogWorkspace::WorkspaceId ) );
        fixture.Frames( 2 );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    if ( registered )
    {
        registry.UnregisterImporter( "tubetest" );
        registry.UnregisterCooker( "ogre" );
    }
    else
    {
        GUCEF_DELETE cooker;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchBoneToolShellTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.BoneTools" );

    TestShellAddChain();
    TestShellAddBoneUnrigged();
    TestShellCookedMeshFromItsFolder();
    TestShellWeightPaint();
    TestShellRiggingMode();
}

/*-------------------------------------------------------------------------*/


void
PerformAssetWorkbenchShellTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchLib.Shell" );

    TestShellLayout();
    TestShellModel();
    TestShellTextureMaterialScene();
    TestShellCookedSkinnedScene();
    TestShellReportAndThumbnails();
    TestShellLogViewMenu();
    TestShellKindsAndPacks();
    TestShellJointEdit();
    TestShellAnimatorPoseNotKeyed();
    TestShellViewportToolbar();
    PerformAssetWorkbenchBoneToolShellTests();
}

/*-------------------------------------------------------------------------*/
