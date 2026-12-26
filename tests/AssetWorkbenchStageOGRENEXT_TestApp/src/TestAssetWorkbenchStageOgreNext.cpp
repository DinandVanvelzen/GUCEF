/*
 *  AssetWorkbenchStageOGRENEXT_TestApp: Test application for the stage backend of the OgreNext line of the asset workbench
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
//      INCLUDES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

#include <OgreRoot.h>
#include <OgreControllerManager.h>
#include <OgreRenderSystem.h>
#include <OgreHlmsManager.h>
#include <OgreHlms.h>
#include <OgreHlmsDatablock.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>
#include <OgreCamera.h>
#include <OgreManualObject2.h>
#include <OgreItem.h>
#include <OgreSubItem.h>
#include <OgreMesh.h>
#include <OgreSubMesh.h>
#include <OgreMesh2.h>
#include <OgreMeshManager.h>
#include <OgreMeshManager2.h>
#include <OgreHlmsPbsDatablock.h>
#include <OgreMeshSerializer.h>
#include <OgreSkeletonSerializer.h>
#include <OgreSkeleton.h>
#include <OgreOldSkeletonManager.h>
#include <OgreOldBone.h>
#include <OgreKeyFrame.h>
#include <OgreAnimationTrack.h>
#include <OgrePose.h>
#include <OgreAnimation.h>
#include <OgreMesh2Serializer.h>
#include <OgreHardwareBufferManager.h>
#include <OgreVertexIndexData.h>
#include <OgreParticleSystem.h>
#include <OgreForwardPlusBase.h>
#include <OgreImage2.h>
#include <OgreTextureGpuManager.h>

#ifndef GUCEF_CORE_H
#include "gucefCORE.h"
#define GUCEF_CORE_H
#endif /* GUCEF_CORE_H ? */

#ifndef GUCEF_TEST_FRAMEWORK_H
#include "gucef_test_framework.h"
#define GUCEF_TEST_FRAMEWORK_H
#endif /* GUCEF_TEST_FRAMEWORK_H ? */

#ifndef GUCEF_TEST_LOG_CAPTURE_H
#include "gucef_test_log_capture.h"
#define GUCEF_TEST_LOG_CAPTURE_H
#endif /* GUCEF_TEST_LOG_CAPTURE_H ? */

#ifndef GUCEF_VFS_H
#include "gucefVFS.h"
#define GUCEF_VFS_H
#endif /* GUCEF_VFS_H ? */

#ifndef GUCEFIMAGE_H
#include "gucefIMAGE.h"
#define GUCEFIMAGE_H
#endif /* GUCEFIMAGE_H ? */

#ifndef GUCEF_IMAGE_CPNGIMAGECODEC_H
#include "gucefIMAGE_CPngImageCodec.h"
#define GUCEF_IMAGE_CPNGIMAGECODEC_H
#endif /* GUCEF_IMAGE_CPNGIMAGECODEC_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#include "AssetWorkbenchLib_CIStageEffectsFeature.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTSFEATURE_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#include "AssetWorkbenchLib_CIStageEffectPreview.h"
#define ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEEFFECTPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#include "AssetWorkbenchLib_CIStageParticlePreview.h"
#define ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H
#endif /* ASSETWORKBENCHLIB_CISTAGEPARTICLEPREVIEW_H ? */

#ifndef ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#include "AssetWorkbenchLib_CIStageCaptureEffects.h"
#define ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H
#endif /* ASSETWORKBENCHLIB_CISTAGECAPTUREEFFECTS_H ? */

#ifndef GUCEF_SFX_CEFFECTLIBRARY_H
#include "gucefSFX_CEffectLibrary.h"
#define GUCEF_SFX_CEFFECTLIBRARY_H
#endif /* GUCEF_SFX_CEFFECTLIBRARY_H ? */

#include "pluginglueOGRENEXT_COgreNextGlobal.h"
#include "pluginglueOGRENEXT_COgreNextRootSetup.h"
#include "AssetWorkbenchLib_CIStageFrameCallback.h"
#include "AssetWorkbenchLib_CIStageResourceLocations.h"
#include "AssetWorkbenchLib_CIStageLineSet.h"
#include "AssetWorkbenchLib_CIStageDebugOverlay.h"
#include "AssetWorkbenchLib_CStageLineBuilder.h"
#include "gucefGEOMETRY_CDebugDrawList.h"
#include "AssetWorkbenchLib_CIStageModel.h"
#include "AssetWorkbenchLib_CIStageMorphWeights.h"
#include "AssetWorkbenchLib_CIStageSocketAttachment.h"
#ifndef GUCEF_CORE_DVCPPOSWRAP_H
#include "DVCPPOSWRAP.h"
#define GUCEF_CORE_DVCPPOSWRAP_H
#endif /* GUCEF_CORE_DVCPPOSWRAP_H ? */

#ifndef GUCEF_MATH_COLOURFUNCTIONS_H
#include "gucefMATH_ColourFunctions.h"
#define GUCEF_MATH_COLOURFUNCTIONS_H
#endif /* GUCEF_MATH_COLOURFUNCTIONS_H ? */

#include "AssetWorkbenchLib_CIStageScene.h"
#include "AssetWorkbenchLib_CIStageMaterialPreview.h"
#include "AssetWorkbenchLib_CModelView.h"
#include "AssetWorkbenchLib_CStageSceneTree.h"
#include "AssetWorkbenchLib_CIStagePreparedModel.h"
#include "AssetWorkbenchLib_CStageContentInfo.h"
#include "AssetWorkbenchLib_CStageCapabilities.h"
#include "AssetWorkbenchLib_COrbitController.h"
#include "AssetWorkbenchLib_CStageLightRig.h"
#include "AssetWorkbenchLib_CStageCameraState.h"
#include "AssetWorkbenchLib_CWorkbenchViewLayout.h"
#include "AssetWorkbenchLib_CAssetCapture.h"
#include "AssetWorkbenchLib_SMeshStatistics.h"
#include "AssetWorkbenchLib_SSubMeshGeometry.h"
#include "CPluginControl.h"
#include "gucefCORE_CCoreGlobal.h"
#include "CDynamicBuffer.h"
#include "CFileAccess.h"
#include "AssetConverterLib_CTextureEncoder.h"
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#include "AssetWorkbenchLib_CIStageImageDecoder.h"
#include "AssetWorkbenchLib_CWorkbenchGlobal.h"
#include "AssetWorkbenchLib_CWorkbenchStageBackendRegistry.h"
#include "AssetWorkbenchLib_CWorkbenchStartTargetResolver.h"
#include "AssetWorkbenchLib_CWorkbenchCapabilityGate.h"
#include "AssetWorkbenchLib_CStageDecodedImage.h"
#include "AssetWorkbenchStageOGRENEXT.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageBackend.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchStage.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageModel.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageScene.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageMaterialPreview.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextSkinWeightDisplay.h"
#include "AssetWorkbenchLib_CStageBoneAssignments.h"
#include "gucefANIMATION.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageLineSet.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageCaptureTarget.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageShadows.h"
#include "AssetWorkbenchLib_CIStageCaptureTarget.h"
#include "AssetWorkbenchLib_CStageCaptureScope.h"
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStageDebugOverlay.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextStagePreparedModel.h"
#include "AssetWorkbenchStageOGRENEXT_COgreNextWorkbenchDatablocks.h"
#include "gucefGUI.h"
#include "guidriverImGuiOgreNext_CImGuiOgreNextDriver.h"
#include "guidriverImGuiOgreNext_CImGuiOgreNextRenderContext.h"

#ifndef ASSETCONVERTERLIB_CASSETSCENE_H
#include "AssetConverterLib_CAssetScene.h"
#define ASSETCONVERTERLIB_CASSETSCENE_H
#endif /* ASSETCONVERTERLIB_CASSETSCENE_H ? */

#ifndef ASSETCONVERTERLIB_CDATAFILECODEC_H
#include "AssetConverterLib_CDataFileCodec.h"
#define ASSETCONVERTERLIB_CDATAFILECODEC_H
#endif /* ASSETCONVERTERLIB_CDATAFILECODEC_H ? */

#ifndef ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#include "AssetWorkbenchLib_CModelRigFeatures.h"
#define ASSETWORKBENCHLIB_CMODELRIGFEATURES_H
#endif /* ASSETWORKBENCHLIB_CMODELRIGFEATURES_H ? */

#ifndef ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#include "AssetWorkbenchLib_CSourceModelReader.h"
#define ASSETWORKBENCHLIB_CSOURCEMODELREADER_H
#endif /* ASSETWORKBENCHLIB_CSOURCEMODELREADER_H ? */

#include "TestAssetWorkbenchStageOgreNext.h"

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                         //
//                                                                         //
//-------------------------------------------------------------------------*/

using namespace GUCEF;
using namespace GUCEF::ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      MACROS                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

#define ERRORHERE       GUCEF_TESTFW_ERRORHERE
#define ASSERT_TRUE(t)  GUCEF_TESTFW_ASSERT_TRUE(t)
#define ASSERT_FALSE(t) GUCEF_TESTFW_ASSERT_FALSE(t)

/*-------------------------------------------------------------------------//
//                                                                         //
//      TESTS                                                             //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Counts the frames it is told of */
class CTestFrameCallback : public CIStageFrameCallback
{
    public:

    CTestFrameCallback( void ) : CIStageFrameCallback(), frames( 0 ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE { ++frames; }

    UInt32 frames;
};

/*-------------------------------------------------------------------------*/

/**
 *  Loads one plugin module as the plugin control of an application does, so its plugin entry is the one of that module: both stage
 *  backends and the support libraries of both lines export plugin entries of the same names
 */
static bool
LoadPlugin( const CORE::CString& groupName, const CORE::CString& pluginName, const CORE::CString& pluginType )
{GUCEF_TRACE;

    CORE::CDataNode config;
    CORE::CDataNode* group = config.AddChild( "PluginGroup" );
    group->SetAttribute( "GroupName", groupName );
    group->SetAttribute( "LoadImmediately", true );
    CORE::CDataNode* entry = group->AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", pluginType );
    entry->SetAttribute( "LoadFailAllowed", false );
    return CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );
}

/*-------------------------------------------------------------------------*/

static bool
UnloadPlugin( const CORE::CString& groupName )
{GUCEF_TRACE;

    CORE::CPluginControl& control = CORE::CCoreGlobal::Instance()->GetPluginControl();
    const bool unloaded = control.UnloadPluginGroup( groupName );
    control.ClearMetaDataFromGroup( groupName );
    return unloaded;
}

/*-------------------------------------------------------------------------*/

static CWorkbenchStageBackendRegistry&
Registry( void )
{GUCEF_TRACE;

    return CWorkbenchGlobal::Instance()->GetStageBackendRegistry();
}

/*-------------------------------------------------------------------------*/

static void
TestBackendRegistersWithItsNames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage backend: it registers under the cook target ogrenext with the window backend OgreNext and the GUI driver ImGuiOgreNext, once, and has every capability but directSourceImport" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL == Registry().TryGet( "ogrenext" ) );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        ASSERT_TRUE( 1 == Registry().GetBackendCount() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        ASSERT_TRUE( "ogrenext" == backend->GetCookTarget() && "Ogre-Next" == backend->GetDisplayName() );
        ASSERT_TRUE( "OgreNext" == backend->GetWindowBackendName() && "ImGuiOgreNext" == backend->GetGuiDriverName() );
        CORE::CValueList offscreen;
        backend->GetOffscreenWindowParameters( offscreen );

        // a source is built in memory by the cooker, not imported by the backend
        ASSERT_TRUE( CStageCapabilities::CAPABILITY_COUNT - 1 == (Int32) backend->GetCapabilities().GetCount() );
        for ( Int32 i=0; i<(Int32) CStageCapabilities::CAPABILITY_COUNT; ++i )
        {
            const CStageCapabilities::ECapability capability = static_cast< CStageCapabilities::ECapability >( i );
            const bool expected = CStageCapabilities::CAPABILITY_DIRECTSOURCEIMPORT != capability;
            ASSERT_TRUE( expected == backend->GetCapabilities().Has( capability ) );
        }

        CORE::CString::StringSet extensions;
        backend->GetDirectModelExtensions( extensions );
        ASSERT_TRUE( extensions.end() != extensions.find( "mesh" ) );
        backend->GetDirectSceneExtensions( extensions );
        ASSERT_TRUE( 1 == extensions.size() && extensions.end() != extensions.find( "json" ) );
        backend->GetMaterialExtensions( extensions );
        ASSERT_TRUE( 1 == extensions.size() && extensions.end() != extensions.find( "material.json" ) );

        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        ASSERT_TRUE( GUCEF_NULL == Registry().TryGet( "ogrenext" ) && 0 == Registry().GetBackendCount() );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestPluginEntryRegisters( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage backend: the plugin registers the backend when it loads and takes it out when it unloads" )
    try
    {
        ASSERT_TRUE( GUCEF_NULL == Registry().TryGet( "ogrenext" ) );
        ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-stage", "AssetWorkbenchStageOGRENEXT", "GucefGenericPlugin" ) );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend && "ogrenext" == backend->GetCookTarget() );

        // taken out by the unload, and made again by a load
        ASSERT_TRUE( UnloadPlugin( "ogrenextstagetest-stage" ) );
        ASSERT_TRUE( GUCEF_NULL == Registry().TryGet( "ogrenext" ) );
        ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-stage", "AssetWorkbenchStageOGRENEXT", "GucefGenericPlugin" ) );
        ASSERT_TRUE( GUCEF_NULL != Registry().TryGet( "ogrenext" ) );
        ASSERT_TRUE( UnloadPlugin( "ogrenextstagetest-stage" ) );
        ASSERT_TRUE( GUCEF_NULL == Registry().TryGet( "ogrenext" ) );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestUsabilityNamesWhatIsMissing( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage backend: without the window backend, the GUI driver and a render system it is not usable for windows or captures and says what is missing; with a Root on the NULL render system it is usable for captures" )
    try
    {
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        CORE::CString problem;

        // no OgreNext at all
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        ASSERT_FALSE( backend->CheckUsable( STAGEUSE_WINDOWS, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "window backend OgreNext" ) >= 0 && problem.HasSubstr( "guidriverOgreNext" ) >= 0 );
        ASSERT_FALSE( backend->CheckUsable( STAGEUSE_CAPTURES, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "guidriverOgreNext" ) >= 0 );
        ASSERT_TRUE( backend->GetActiveRendererName().IsNULLOrEmpty() );

        // a Root without a render system
        ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-glue", "pluginglueOGRENEXT", "GucefGenericPlugin" ) );
        ASSERT_TRUE( GUCEF_NULL != Ogre::Root::getSingletonPtr() );
        ASSERT_FALSE( backend->CheckUsable( STAGEUSE_CAPTURES, problem ) );
        ASSERT_FALSE( problem.IsNULLOrEmpty() );

        // the NULL render system, which makes the Root usable for captures without a window
        ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-render", "OgreNextRenderSystem_NULL", "OgreNextPlugin" ) );
        ASSERT_TRUE( PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().InitialiseRoot( "null" ) );
        ASSERT_TRUE( backend->CheckUsable( STAGEUSE_CAPTURES, problem ) && problem.IsNULLOrEmpty() );
        ASSERT_TRUE( backend->GetActiveRendererName().HasSubstr( "NULL" ) >= 0 );
        // windows still need the window backend and the GUI driver
        ASSERT_FALSE( backend->CheckUsable( STAGEUSE_WINDOWS, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "guidriverOgreNext" ) >= 0 );

        // a target that is not usable for windows is not chosen as the start target
        CWorkbenchStartTargetResolver resolver;
        ASSERT_FALSE( resolver.Resolve( Registry(), "ogrenext", "" ) );
        ASSERT_TRUE( !resolver.GetProblem().IsNULLOrEmpty() );
        ASSERT_TRUE( resolver.Resolve( Registry(), "ogrenext", "", STAGEUSE_CAPTURES, false ) && "ogrenext" == resolver.GetTarget() );

        ASSERT_TRUE( UnloadPlugin( "ogrenextstagetest-render" ) );
        ASSERT_TRUE( UnloadPlugin( "ogrenextstagetest-glue" ) );
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestNothingIsMadeYet( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage backend: without a Root a stage is made but does not initialise and says why, a stage of another backend is refused, it prepares no valid model, draws no frame, binds nothing, and without a Root its resource locations answer no and its image decoder reads no file" )
    try
    {
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        {
            TESTFW::CLogTextCapture capture;
            CIWorkbenchStage* stage = backend->CreateStage( "test" );
            ASSERT_TRUE( GUCEF_NULL != stage );
            ASSERT_FALSE( stage->IsInitialized() );
            ASSERT_FALSE( stage->Initialize( 64, 64 ) );
            ASSERT_FALSE( stage->IsInitialized() );
            backend->DestroyStage( stage );
            ASSERT_TRUE( capture.Contains( "COgreNextWorkbenchStage" ) );
        }
        {
            TESTFW::CLogTextCapture capture;
            backend->DestroyStage( reinterpret_cast< CIWorkbenchStage* >( backend ) );
            ASSERT_TRUE( capture.Contains( "did not make" ) );
        }
        CIStagePreparedModel* notPrepared = backend->PrepareModel( "group", "model.mesh", GUCEF_NULL );
        ASSERT_TRUE( GUCEF_NULL == notPrepared || !notPrepared->IsValid() );
        if ( GUCEF_NULL != notPrepared )
            backend->DiscardPrepared( notPrepared );
        CORE::CDataNode skeletonFacts;
        CORE::CString skeletonProblem;
        ASSERT_FALSE( backend->DescribeSkeleton( "group", "rig.skeleton", "rig", skeletonFacts, skeletonProblem ) );
        ASSERT_FALSE( skeletonProblem.IsNULLOrEmpty() );
        CTestFrameCallback callback;
        ASSERT_FALSE( backend->DrawFrame( GUI::TWindowContextPtr(), callback ) );
        ASSERT_TRUE( 0 == callback.frames );
        ASSERT_TRUE( 77 == backend->ProbeMaxRenderTile( 77 ) );
        {
            // a surface of a context of another driver and a stage without a render texture are not bound
            GUI::TGuiContextPtr softwarePtr = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( "Null", GUI::TWindowContextPtr() );
            GUI::CGUIContext* software = softwarePtr.IsNULL() ? GUCEF_NULL : softwarePtr->AsGUIContext();
            if ( GUCEF_NULL != software )
            {
                GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( software->CreateWidget( "DrawSurface", "View", GUCEF_NULL ) );
                ASSERT_TRUE( GUCEF_NULL != surface );
                CIWorkbenchStage* unbound = backend->CreateStage( "NotBound" );
                ASSERT_TRUE( GUCEF_NULL != unbound );
                TESTFW::CLogTextCapture capture;
                ASSERT_FALSE( backend->BindStageToSurface( *surface, *unbound, GUI::CRect( 0, 0, 10, 10 ) ) );
                ASSERT_TRUE( capture.Contains( "no render texture" ) );
                ASSERT_FALSE( backend->UnbindSurface( *surface ) );
                backend->DestroyStage( unbound );
            }
        }

        CIStageResourceLocations& locations = backend->GetResourceLocations();
        ASSERT_FALSE( locations.IsAvailable() || locations.AddLocation( "group", "/vfs/path", true ) || locations.GroupExists( "group" ) || locations.InitialiseGroup( "group" ) || locations.Exists( "group", "name" ) );
        CORE::CString::StringVector names;
        names.push_back( "left over" );
        locations.List( "group", "*", names );
        ASSERT_TRUE( names.empty() );
        CORE::CDynamicBuffer content;
        ASSERT_FALSE( locations.Open( "group", "name", content ) );
        ASSERT_TRUE( 0 == locations.InvalidateListings( "/vfs/path" ) && 0 == locations.LoadMaterialScriptsNear( "group", "file" ) );
        CORE::CString::StringVector scripts;
        scripts.push_back( "/vfs/path/one.material.json" );
        ASSERT_TRUE( 0 == locations.LoadCookedMaterialScripts( "group", "/vfs/path", scripts ) );

        CStageDecodedImage image;
        CORE::CString problem;
        ASSERT_FALSE( backend->GetImageDecoder().Read( "/vfs/picture.png", image, problem ) );
        ASSERT_TRUE( problem.HasSubstr( "/vfs/picture.png" ) >= 0 );
        ASSERT_FALSE( backend->GetImageDecoder().ReadFirstPicture( "/vfs/picture.dds", image, problem ) );

        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}


/*-------------------------------------------------------------------------*/

namespace {

const CORE::CString ResourceTestMount = "/ogrenext_stage_resources_test";
const CORE::CString ResourceTestArchive = "ogrenext_stage_resources_test_archive";
const CORE::CString ResourceTestGroup = "ogrenextstageresources";

/** The directory the resource tests make their files in, below the working directory */
CORE::CString
GetResourceTestDir( void )
{GUCEF_TRACE;

    CORE::CString dir = CORE::RelativePath( "$CURWORKDIR$" );
    CORE::AppendToPath( dir, "AssetWorkbenchStageOGRENEXT_TestApp_Work" );
    return dir;
}

/*-------------------------------------------------------------------------*/

void
RemoveResourceTestDir( void )
{GUCEF_TRACE;

    const CORE::CString dir = GetResourceTestDir();
    if ( CORE::DirExists( dir ) )
        CORE::DeleteDir( dir, true );
}

/*-------------------------------------------------------------------------*/

/** Writes a file of the file system with the given bytes, making the folders above it */
bool
WriteResourceTestFile( const CORE::CString& path, const void* bytes, UInt32 size )
{GUCEF_TRACE;

    CORE::CreatePathDirectories( path.SubstrToChar( '/', false ) );
    CORE::CFileAccess file( path, "wb" );
    if ( !file.IsValid() )
        return false;
    return size == 0 || 1 == file.Write( bytes, size, 1 );
}

/*-------------------------------------------------------------------------*/

bool
WriteResourceTestText( const CORE::CString& path, const CORE::CString& text )
{GUCEF_TRACE;

    return WriteResourceTestFile( path, text.C_String(), text.ByteSize() - 1 );
}

/*-------------------------------------------------------------------------*/

/** Adds a plugin module of the folder of the modules to a plugin group; false when it is not there */
bool
AddModulePlugin( const CORE::CString& groupName, const CORE::CString& name )
{GUCEF_TRACE;

    CORE::CPluginControl& control = CORE::CCoreGlobal::Instance()->GetPluginControl();
    return control.AddPluginFromDir( "$MODULEDIR$/" + name + "_d", groupName, true ) || control.AddPluginFromDir( "$MODULEDIR$/" + name, groupName, true );
}

/*-------------------------------------------------------------------------*/

/**
 *  Brings up what a window of the line has: the OgreNext Root on the NULL render system with its first window, the archive types
 *  of the VFS and the image codecs, and the Hlms registered. The plugins of gucefIMAGE for the file formats are loaded as well
 */
bool
StartEngine( void )
{GUCEF_TRACE;

    if ( !LoadPlugin( "ogrenextstagetest-glue", "pluginglueOGRENEXT", "GucefGenericPlugin" ) )
        return false;
    AddModulePlugin( "ogrenextstagetest-image", "codecspluginZLIB" );
    AddModulePlugin( "ogrenextstagetest-image", "imgpluginFreeImage" );
    if ( !LoadPlugin( "ogrenextstagetest-render", "OgreNextRenderSystem_NULL", "OgreNextPlugin" ) ||
         !LoadPlugin( "ogrenextstagetest-vfs", "OgreNextPlugin_GucefVFS", "OgreNextPlugin" ) ||
         !LoadPlugin( "ogrenextstagetest-codec", "OgreNextCodec_GucefIMAGE", "OgreNextPlugin" ) )
        return false;
    PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
    if ( !rootSetup.InitialiseRoot( "null" ) || GUCEF_NULL == Ogre::Root::getSingletonPtr() )
        return false;
    if ( GUCEF_NULL == Ogre::Root::getSingleton().createRenderWindow( "StageTestWindow", 64, 64, false ) )
        return false;
    return rootSetup.RegisterHlms();
}

/*-------------------------------------------------------------------------*/

void
StopEngine( void )
{GUCEF_TRACE;

    UnloadPlugin( "ogrenextstagetest-codec" );
    UnloadPlugin( "ogrenextstagetest-vfs" );
    UnloadPlugin( "ogrenextstagetest-render" );
    UnloadPlugin( "ogrenextstagetest-image" );
    UnloadPlugin( "ogrenextstagetest-glue" );
}

/*-------------------------------------------------------------------------*/

/** The scripts of the material tests: one datablock each, with a roughness that tells them apart */
CORE::CString
MakeMaterialScript( const CORE::CString& datablockName, const CORE::CString& roughness )
{GUCEF_TRACE;

    return "{ \"pbs\" : { \"" + datablockName + "\" : { \"roughness\" : { \"value\" : " + roughness + " } } } }\n";
}

/*-------------------------------------------------------------------------*/

bool
HasDatablock( const char* name )
{GUCEF_TRACE;

    return GUCEF_NULL != Ogre::Root::getSingleton().getHlmsManager()->getDatablockNoDefault( name );
}

}

/*-------------------------------------------------------------------------*/

static void
TestResourceLocationsOverTheVfs( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage resource locations: a VFS folder is a location of a group that lists, finds and opens its files, the .material.json scripts of the group are datablocks after InitialiseGroup, and scripts that arrive later are read once" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteResourceTestText( dir + "/models/alpha.txt", "alpha" ) );
        ASSERT_TRUE( WriteResourceTestText( dir + "/mat/one.material.json", MakeMaterialScript( "StageTestOne", "0.5" ) ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            CIStageResourceLocations& locations = backend->GetResourceLocations();
            ASSERT_TRUE( locations.IsAvailable() );
            ASSERT_FALSE( locations.GroupExists( ResourceTestGroup ) );

            // a place is added once, and the group lists and opens what the folder holds
            ASSERT_TRUE( locations.AddLocation( ResourceTestGroup, ResourceTestMount, true ) );
            ASSERT_TRUE( locations.AddLocation( ResourceTestGroup, ResourceTestMount, true ) );
            ASSERT_TRUE( locations.GroupExists( ResourceTestGroup ) );
            ASSERT_TRUE( locations.Exists( ResourceTestGroup, "models/alpha.txt" ) );
            ASSERT_FALSE( locations.Exists( ResourceTestGroup, "models/missing.txt" ) );
            CORE::CString::StringVector names;
            locations.List( ResourceTestGroup, "models/*.txt", names );
            ASSERT_TRUE( 1 == names.size() && "models/alpha.txt" == names[ 0 ] );
            CORE::CDynamicBuffer content;
            ASSERT_TRUE( locations.Open( ResourceTestGroup, "models/alpha.txt", content ) );
            ASSERT_TRUE( 5 == content.GetDataSize() && 0 == memcmp( content.GetConstBufferPtr(), "alpha", 5 ) );
            ASSERT_FALSE( locations.Open( ResourceTestGroup, "models/missing.txt", content ) && content.GetDataSize() > 0 );

            // the script of the folder is a datablock after the group is initialised
            ASSERT_FALSE( HasDatablock( "StageTestOne" ) );
            ASSERT_TRUE( locations.InitialiseGroup( ResourceTestGroup ) );
            ASSERT_TRUE( HasDatablock( "StageTestOne" ) );

            // a script that arrives after the listing was made is found after the listings are made again, and read once
            ASSERT_TRUE( WriteResourceTestText( dir + "/mat/two.material.json", MakeMaterialScript( "StageTestTwo", "0.25" ) ) );
            ASSERT_TRUE( locations.InvalidateListings( ResourceTestMount ) >= 1 );
            {
                TESTFW::CLogTextCapture capture;
                ASSERT_TRUE( 2 == locations.LoadMaterialScriptsNear( ResourceTestGroup, "mat/two.material.json" ) );
                ASSERT_TRUE( HasDatablock( "StageTestTwo" ) );
                ASSERT_TRUE( 2 == locations.LoadMaterialScriptsNear( ResourceTestGroup, "mat/two.material.json" ) );
                ASSERT_FALSE( capture.Contains( "cannot be read" ) );
            }

            // cooked files by their VFS paths, the scripts among them only
            ASSERT_TRUE( WriteResourceTestText( dir + "/cooked/three.material.json", MakeMaterialScript( "StageTestThree", "0.75" ) ) );
            ASSERT_TRUE( WriteResourceTestText( dir + "/cooked/notes.txt", "notes" ) );
            locations.InvalidateListings( ResourceTestMount );
            CORE::CString::StringVector cooked;
            cooked.push_back( ResourceTestMount + "/cooked/three.material.json" );
            cooked.push_back( ResourceTestMount + "/cooked/notes.txt" );
            ASSERT_TRUE( 1 == locations.LoadCookedMaterialScripts( ResourceTestGroup, ResourceTestMount, cooked ) );
            ASSERT_TRUE( HasDatablock( "StageTestThree" ) );

            // a scoped place lists only the files below its folder
            ASSERT_TRUE( locations.AddScopedLocation( ResourceTestGroup + "Scoped", ResourceTestMount, "models" ) );
            locations.List( ResourceTestGroup + "Scoped", "*.txt", names );
            ASSERT_TRUE( 1 == names.size() );
            locations.RemoveGroup( ResourceTestGroup + "Scoped" );

            locations.RemoveGroup( ResourceTestGroup );
            ASSERT_FALSE( locations.GroupExists( ResourceTestGroup ) );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

/** A DDS file of one 4 x 4 block of BC1 in one colour (R5G6B5 as given), with the header of a plain texture */
void
MakeBc1Dds( UInt16 colour, CORE::CDynamicBuffer& file )
{GUCEF_TRACE;

    UInt32 header[ 32 ];
    memset( header, 0, sizeof( header ) );
    header[ 0 ] = 0x20534444;                   // "DDS "
    header[ 1 ] = 124;                          // size of the header
    header[ 2 ] = 0x1 | 0x2 | 0x4 | 0x1000 | 0x80000;   // caps, height, width, pixel format, linear size
    header[ 3 ] = 4;                            // height
    header[ 4 ] = 4;                            // width
    header[ 5 ] = 8;                            // linear size: one block
    header[ 7 ] = 1;                            // mip levels
    header[ 19 ] = 32;                          // size of the pixel format
    header[ 20 ] = 0x4;                         // four character code
    header[ 21 ] = 0x31545844;                  // "DXT1"
    header[ 27 ] = 0x1000;                      // caps: texture
    UInt8 block[ 8 ];
    memset( block, 0, sizeof( block ) );
    block[ 0 ] = (UInt8) ( colour & 0xFF );
    block[ 1 ] = (UInt8) ( colour >> 8 );
    file.Clear( true );
    file.Append( header, sizeof( header ) );
    file.Append( block, sizeof( block ) );
}

}

/*-------------------------------------------------------------------------*/

static void
TestImageDecoderReadsPictures( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage image decoder: a PNG and a block compressed DDS of the VFS are read with their facts and pixels, a damaged or missing file fails with a reason" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();

        // a 6 x 4 picture of 8 bit RGBA, every pixel different
        {
            GUCEF::vector< UInt8 > pixels( 6 * 4 * 4 );
            for ( UInt32 i=0; i<pixels.size(); ++i )
                pixels[ i ] = (UInt8) ( 11 + i * 3 );
            IMAGE::CPixelMap map( &pixels[ 0 ], 6, 4, IMAGE::PSF_RGBA, DATATYPE_UINT8 );
            CORE::CString writeProblem;
            ASSERT_TRUE( CORE::CreatePathDirectories( dir + "/" ) );
            ASSERT_TRUE( IMAGE::CPngImageCodec::WritePixelMapToFile( map, dir + "/picture.png", writeProblem ) );
        }
        CORE::CDynamicBuffer dds;
        MakeBc1Dds( 0xF800, dds );
        ASSERT_TRUE( WriteResourceTestFile( dir + "/block.dds", dds.GetConstBufferPtr(), dds.GetDataSize() ) );
        ASSERT_TRUE( WriteResourceTestText( dir + "/damaged.png", "this is not a picture" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            CIStageImageDecoder& decoder = backend->GetImageDecoder();
            CStageDecodedImage image;
            CORE::CString problem;

            // the PNG: the file was written with these pixels, in any case of codec that reads it
            ASSERT_TRUE( decoder.Read( ResourceTestMount + "/picture.png", image, problem ) );
            ASSERT_TRUE( 6 == image.GetWidth() && 4 == image.GetHeight() );
            ASSERT_FALSE( image.IsCompressed() );
            ASSERT_TRUE( image.HasFrames() );
            IMAGE::CImage pngImage;
            ASSERT_TRUE( image.MakeImage( pngImage ) );
            IMAGE::TPixelMapPtr first = pngImage.GetPixelMap( 0, 0 );
            ASSERT_TRUE( !first.IsNULL() && 6 == first->GetWidthInPixels() && 4 == first->GetHeightInPixels() );
            if ( !first.IsNULL() && IMAGE::PSF_RGBA == first->GetPixelStorageFormat() && 6 == first->GetWidthInPixels() )
            {
                // the pixel at (1,2) starts at byte 52 of the picture
                const UInt8* pixel = static_cast< const UInt8* >( first->GetDataPtr() ) + ( 2 * 6 + 1 ) * 4;
                ASSERT_TRUE( pixel[ 0 ] == (UInt8) ( 11 + 52 * 3 ) && pixel[ 1 ] == (UInt8) ( 11 + 53 * 3 ) && pixel[ 2 ] == (UInt8) ( 11 + 54 * 3 ) );
            }
            CStageDecodedImage firstOnly;
            ASSERT_TRUE( decoder.ReadFirstPicture( ResourceTestMount + "/picture.png", firstOnly, problem ) );
            ASSERT_TRUE( 6 == firstOnly.GetWidth() && firstOnly.HasFrames() );

            // the DDS: BC1 blocks with the facts of the block format, and the pixels of the colour of the block
            ASSERT_TRUE( decoder.Read( ResourceTestMount + "/block.dds", image, problem ) );
            ASSERT_TRUE( 4 == image.GetWidth() && 4 == image.GetHeight() && 1 == image.GetMipLevelCount() && 1 == image.GetFaceCount() );
            ASSERT_TRUE( image.IsCompressed() && !image.IsCube() );
            ASSERT_TRUE( STAGEBLOCKFORMAT_BC1 == image.GetBlockFormat() && 4 == image.GetBlockWidth() && 4 == image.GetBlockHeight() );
            ASSERT_TRUE( 8 == image.GetBlocks().size() && 0x00 == image.GetBlocks()[ 0 ] && 0xF8 == image.GetBlocks()[ 1 ] );
            ASSERT_TRUE( image.GetFormatName().HasSubstr( "BC1" ) >= 0 );
            ASSERT_TRUE( 8 == image.GetMemoryBytes() );
            ASSERT_TRUE( image.HasFrames() );
            IMAGE::CImage ddsImage;
            ASSERT_TRUE( image.MakeImage( ddsImage ) );
            first = ddsImage.GetPixelMap( 0, 0 );
            ASSERT_TRUE( !first.IsNULL() && 4 == first->GetWidthInPixels() );
            if ( !first.IsNULL() && 4 == first->GetWidthInPixels() )
            {
                const UInt8* pixel = static_cast< const UInt8* >( first->GetDataPtr() );
                ASSERT_TRUE( 255 == pixel[ 0 ] && 0 == pixel[ 1 ] && 0 == pixel[ 2 ] && 255 == pixel[ 3 ] );
            }
            ASSERT_TRUE( decoder.ReadFirstPicture( ResourceTestMount + "/block.dds", firstOnly, problem ) && firstOnly.HasFrames() );

            // a file that is not there, and one that no codec reads
            ASSERT_FALSE( decoder.Read( ResourceTestMount + "/missing.png", image, problem ) );
            ASSERT_TRUE( problem.HasSubstr( "missing.png" ) >= 0 );
            ASSERT_FALSE( decoder.Read( ResourceTestMount + "/damaged.png", image, problem ) );
            ASSERT_FALSE( problem.IsNULLOrEmpty() );
            ASSERT_FALSE( decoder.ReadFirstPicture( ResourceTestMount + "/damaged.png", image, problem ) );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const CookedPictureGroup = "AssetWorkbenchStageOGRENEXT_TestApp_Compressors";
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
        settings.format = CookedPictureFormats[ f ];
        settings.container = ASSETCONVERTER::CTextureEncoder::GetContainer( settings.format, "dds" );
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

    GUCEF_TESTFW_TESTCASE( "OgreNext stage image decoder: the textures of the cookers are read in every block format" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( CORE::CreatePathDirectories( dir + "/" ) );
        ASSERT_TRUE( WriteCookedPictures( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
            ASSERT_TRUE( AreCookedPicturesRead( backend->GetImageDecoder(), ResourceTestMount ) );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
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
TestGateWithTheRealBackend( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage backend: the modes Animator, Rigging and Effects are offered, Effects is not when the effects are switched off, the weight display mode is offered and the tools that pose or play are allowed" )
    try
    {
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        CORE::CString message;
        const char* const offered[] = { "catalog", "import", "photobooth" };
        for ( UInt32 i=0; i<3; ++i )
            ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( backend, offered[ i ], message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( backend, "animator", message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( backend, "rigging", message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( backend, "effects", message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::IsDisplayModeAvailable( backend, STAGEDISPLAYMODE_WEIGHT_COLOURS, "Bone weights", message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::IsDisplayModeAvailable( backend, STAGEDISPLAYMODE_WIREFRAME, "Wireframe", message ) );

        CORE::CDataNode arguments( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
        ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( backend, &Registry(), "rig_edit", arguments, message ) );
        ASSERT_TRUE( CWorkbenchCapabilityGate::CheckToolCall( backend, &Registry(), "session_info", arguments, message ) );
        arguments.SetAttribute( "cookTarget", "ogre" );
        ASSERT_FALSE( CWorkbenchCapabilityGate::CheckToolCall( backend, &Registry(), "view_capture", arguments, message ) );
        ASSERT_TRUE( "target ogre is not loaded in this workbench" == message );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();

        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_EFFECTS", "off" );
        const bool registered = ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend();
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_EFFECTS", "" );
        ASSERT_TRUE( registered );
        backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend && GUCEF_NULL == backend->GetEffectsFeature() );
        ASSERT_FALSE( CWorkbenchCapabilityGate::IsWorkspaceAvailable( backend, "effects", message ) );
        ASSERT_TRUE( message.HasSubstr( "not available for target ogrenext" ) >= 0 );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const char* const RenderWindowPluginGroup = "ogrenextstagerender-window";
const char* const RenderOgreNextPluginGroup = "ogrenextstagerender-ogrenext";

/** Window modes of the render tests: X11 windows on the display of the test X server, an offscreen platform without a display, or none */
enum ERenderWindowMode
{
    RENDERWINDOWMODE_NONE       ,
    RENDERWINDOWMODE_X11        ,
    RENDERWINDOWMODE_OFFSCREEN
};

bool
EnvIs( const char* name, char value )
{GUCEF_TRACE;

    const char* text = ::getenv( name );
    return GUCEF_NULL != text && value == text[ 0 ];
}

ERenderWindowMode
GetRenderWindowMode( void )
{GUCEF_TRACE;

    #if ( GUCEF_PLATFORM == GUCEF_PLATFORM_LINUX )
    if ( EnvIs( "GUCEF_TEST_RENDER_GPU", '0' ) )
        return RENDERWINDOWMODE_NONE;
    const char* display = ::getenv( "DISPLAY" );
    if ( GUCEF_NULL != display && '\0' != display[ 0 ] )
        return EnvIs( "GUCEF_TEST_X11_WINDOWS", '1' ) ? RENDERWINDOWMODE_X11 : RENDERWINDOWMODE_NONE;
    return RENDERWINDOWMODE_OFFSCREEN;
    #else
    return RENDERWINDOWMODE_NONE;
    #endif
}

void
AddRenderPluginEntry( CORE::CDataNode& group, const CORE::CString& pluginName )
{GUCEF_TRACE;

    CORE::CDataNode* entry = group.AddChild( "PluginMetaData" );
    entry->SetAttribute( "Description", pluginName );
    entry->SetAttribute( "Path", "$MODULEDIR$" );
    entry->SetAttribute( "Filename", pluginName );
    entry->SetAttribute( "AltFilename", pluginName + "_d" );
    entry->SetAttribute( "Type", "OgreNextPlugin" );
    entry->SetAttribute( "LoadFailAllowed", true );
}

bool
LoadBesideApplication( const char* moduleName, const char* group )
{GUCEF_TRACE;

    CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
    if ( pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName, group, true ) )
        return true;
    return pluginControl.AddPluginFromDir( CORE::CString( "$MODULEDIR$/" ) + moduleName + "_d", group, true );
}

/** The systems a window of the line needs: the support library, one render system plugin, the window plugins and the Root */
class CRenderSystems
{
    public:

    CRenderSystems( void ) : m_loaded( false ) {}
    ~CRenderSystems() { TearDown(); }

    bool SetUp( const char* rendererName, const char* renderSystemPlugin, ERenderWindowMode mode, CORE::CString& reason )
    {GUCEF_TRACE;

        if ( !LoadPlugin( "ogrenextstagerender-glue", "pluginglueOGRENEXT", "GucefGenericPlugin" ) )
        {
            reason = "the support library of the OgreNext line did not load";
            return false;
        }
        m_loaded = true;
        CORE::CDataNode config;
        CORE::CDataNode* group = config.AddChild( "PluginGroup" );
        group->SetAttribute( "GroupName", RenderOgreNextPluginGroup );
        group->SetAttribute( "LoadImmediately", true );
        AddRenderPluginEntry( *group, renderSystemPlugin );
        AddRenderPluginEntry( *group, "OgreNextPlugin_GucefVFS" );
        AddRenderPluginEntry( *group, "OgreNextCodec_GucefIMAGE" );
        AddRenderPluginEntry( *group, "OgreNextPlugin_ParticleFX" );
        AddRenderPluginEntry( *group, "OgreNextPlugin_GucefTerrain" );
        CORE::CCoreGlobal::Instance()->GetPluginControl().LoadConfig( config );

        PLUGINGLUE::OGRENEXT::COgreNextRootSetup& rootSetup = PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup();
        CORE::CString::StringVector renderSystems;
        renderSystems.push_back( rendererName );
        rootSetup.SetRenderSystems( renderSystems );
        if ( !rootSetup.CreateRoot() )
        {
            reason = "no OgreNext Root";
            return false;
        }
        CORE::CString::StringVector available;
        rootSetup.GetAvailableRenderers( available );
        bool found = false;
        for ( size_t i=0; i<available.size(); ++i )
            found = found || available[ i ].Equals( rendererName, false );
        if ( !found )
        {
            reason = CORE::CString( "the renderer " ) + rendererName + " is not available on this system";
            return false;
        }
        if ( !LoadBesideApplication( "guidriverOgreNext", RenderWindowPluginGroup ) )
        {
            reason = "the plugin guidriverOgreNext is not beside the test application";
            return false;
        }
        if ( RENDERWINDOWMODE_X11 == mode && !LoadBesideApplication( "guidriverXWinGL", RenderWindowPluginGroup ) )
        {
            reason = "the plugin guidriverXWinGL is not beside the test application";
            return false;
        }
        if ( GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" ).IsNULL() )
        {
            reason = "the window backend OgreNext did not register";
            return false;
        }
        return true;
    }

    void TearDown( void )
    {GUCEF_TRACE;

        if ( !m_loaded )
            return;
        m_loaded = false;
        CORE::CPluginControl& pluginControl = CORE::CCoreGlobal::Instance()->GetPluginControl();
        pluginControl.UnloadPluginGroup( RenderWindowPluginGroup );
        PLUGINGLUE::OGRENEXT::COgreNextGlobal::Instance()->GetRootSetup().DestroyRoot();
        pluginControl.UnloadPluginGroup( RenderOgreNextPluginGroup );
        pluginControl.ClearMetaDataFromGroup( RenderOgreNextPluginGroup );
        UnloadPlugin( "ogrenextstagerender-glue" );
    }

    private:

    bool m_loaded;
};

GUI::TWindowContextPtr
MakeRenderWindow( const char* rendererName, ERenderWindowMode mode )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( backend.IsNULL() )
        return GUI::TWindowContextPtr();
    GUI::CVideoSettings settings;
    settings.SetResolution( 256, 256, 32 );
    settings.SetFullscreenState( false );
    settings.SetVSyncState( false );
    settings.SetRenderer( rendererName );
    settings.SetFrequency( 0 );
    CORE::CValueList params;
    params.Set( "PlatformBackend", RENDERWINDOWMODE_OFFSCREEN == mode ? "Offscreen" : "XWinGL" );
    return backend->CreateWindowContext( "OgreNextStageTest", settings, &params );
}

void
DestroyRenderWindow( GUI::TWindowContextPtr& window )
{GUCEF_TRACE;

    GUI::TWindowManagerBackendPtr backend = GUI::CGuiGlobal::Instance()->GetWindowManager().GetBackend( "OgreNext" );
    if ( !backend.IsNULL() && !window.IsNULL() )
        backend->DestroyWindowContext( window );
    window.Unlink();
}

bool
PixelIs( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    const bool same = abs( (Int32) data[ 0 ] - r ) <= tolerance && abs( (Int32) data[ 1 ] - g ) <= tolerance && abs( (Int32) data[ 2 ] - b ) <= tolerance;
    if ( !same )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "PixelIs: pixel " << x << "," << y << " is " << (UInt32) data[ 0 ] << "," << (UInt32) data[ 1 ] << ","
            << (UInt32) data[ 2 ] << ", expected " << (UInt32) r << "," << (UInt32) g << "," << (UInt32) b );
    }
    return same;
}

/** Draws the stage in the frame the backend runs for it and reads the picture back */
class CStageRenderCallback : public CIStageFrameCallback
{
    public:

    CStageRenderCallback( CIWorkbenchStage& stage ) : CIStageFrameCallback(), m_stage( stage ), m_rendered( false ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE { m_rendered = m_stage.Render(); }

    bool Capture( CIWorkbenchStageBackend& backend, const GUI::TWindowContextPtr& window, IMAGE::TPixelMapPtr& pixels )
    {GUCEF_TRACE;

        m_rendered = false;
        return backend.DrawFrame( window, *this ) && m_rendered && m_stage.ReadPixels( pixels );
    }

    private:

    CIWorkbenchStage& m_stage;
    bool m_rendered;
};

/** Puts a red quad of the content into the upper half of what the camera of the stage sees */

bool
AddUpperHalfQuad( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage, Ogre::ManualObject** quadOut = GUCEF_NULL )
{GUCEF_TRACE;

    Ogre::SceneManager* sceneManager = stage.GetSceneManager();
    Ogre::Root* root = Ogre::Root::getSingletonPtr();
    if ( GUCEF_NULL == sceneManager || GUCEF_NULL == root || GUCEF_NULL == stage.GetContentNode() || GUCEF_NULL == stage.GetCamera() )
        return false;
    Ogre::Hlms* unlit = root->getHlmsManager()->getHlms( Ogre::HLMS_UNLIT );
    if ( GUCEF_NULL == unlit )
        return false;
    Ogre::HlmsParamVec params;
    params.push_back( std::pair< Ogre::IdString, Ogre::String >( "diffuse", "1 0 0 1" ) );
    unlit->createDatablock( "StageTestRed", "StageTestRed", Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), params );

    Ogre::ManualObject* quad = sceneManager->createManualObject();
    quad->begin( "StageTestRed", Ogre::OT_TRIANGLE_LIST );
    quad->position( -3.0f, 1.5f, 0.0f );
    quad->position( 3.0f, 1.5f, 0.0f );
    quad->position( 3.0f, 3.5f, 0.0f );
    quad->position( -3.0f, 3.5f, 0.0f );
    quad->quad( 0, 1, 2, 3 );
    quad->end();
    stage.GetContentNode()->attachObject( quad );
    if ( GUCEF_NULL != quadOut )
        *quadOut = quad;

    stage.GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
    stage.GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );
    return true;
}

/** The stage on a real window of one render system: initialise, resize, clear colour, and a quad in the upper half of the view in the upper half of the picture */
void
TestRealWindowRendering( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage on a " ) + rendererName + " window: it initialises, resizes, reads back its clear colour, and shows a quad of the upper half of the view in the upper half of the picture";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        {
            CRenderSystems systems;
            CORE::CString reason;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, reason ) )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            GUI::TWindowContextPtr window = MakeRenderWindow( rendererName, mode );
            if ( window.IsNULL() )
                GUCEF_TESTFW_SKIP( "the window cannot be made on this system" );
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                CIWorkbenchStage* madeStage = backend->CreateStage( "Test" );
                ASSERT_TRUE( GUCEF_NULL != madeStage );
                CIWorkbenchStage& stage = *madeStage;
                CStageRenderCallback capture( stage );
                ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                ASSERT_TRUE( stage.IsInitialized() && 128 == stage.GetWidth() && 128 == stage.GetHeight() );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );

                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) && 128 == pixels->GetWidthInPixels() && 128 == pixels->GetHeightInPixels() );
                ASSERT_TRUE( PixelIs( pixels, 1, 1, 51, 102, 153, 3 ) && PixelIs( pixels, 126, 126, 51, 102, 153, 3 ) );
                ASSERT_TRUE( PixelIs( pixels, 1, 126, 51, 102, 153, 3 ) && PixelIs( pixels, 126, 1, 51, 102, 153, 3 ) );

                ASSERT_TRUE( stage.Resize( 96, 64 ) && 96 == stage.GetWidth() && 64 == stage.GetHeight() );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) && 96 == pixels->GetWidthInPixels() && 64 == pixels->GetHeightInPixels() );
                ASSERT_TRUE( PixelIs( pixels, 48, 32, 51, 102, 153, 3 ) );
                ASSERT_TRUE( stage.Resize( 128, 128 ) );

                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                ASSERT_TRUE( AddUpperHalfQuad( *ogreStage ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                // the quad is in the upper half of the view: red in the upper half of the picture, the background in the lower half
                ASSERT_TRUE( PixelIs( pixels, 64, 32, 255, 0, 0, 3 ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 96, 51, 102, 153, 3 ) );
                backend->DestroyStage( madeStage );
            }
            DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The stage bound to a DrawSurface of a GUI context of ImGuiOgreNext: the window shows the render target of the stage in the rectangle of the surface and nothing after the surface is unbound */
void
TestInteractiveViewportOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage viewport on a " ) + rendererName + " window: a stage bound to a DrawSurface of ImGuiOgreNext shows in the surface, follows a resize, and an unbound surface shows its own drawing";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        {
            CRenderSystems systems;
            CORE::CString reason;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, reason ) )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            if ( !LoadBesideApplication( "guidriverImGuiOgreNext", RenderWindowPluginGroup ) || !LoadBesideApplication( "fontpluginFREETYPE", RenderWindowPluginGroup ) )
                GUCEF_TESTFW_SKIP( "the plugins guidriverImGuiOgreNext and fontpluginFREETYPE are not beside the test application" );
            GUI::TWindowContextPtr window = MakeRenderWindow( rendererName, mode );
            if ( window.IsNULL() )
                GUCEF_TESTFW_SKIP( "the window cannot be made on this system" );
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                ASSERT_TRUE( backend->GetGuiDriverName() == GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextDriver::RegistrationName );
                CIWorkbenchStage* madeStage = backend->CreateStage( "Viewport" );
                ASSERT_TRUE( GUCEF_NULL != madeStage );
                CIWorkbenchStage& stage = *madeStage;
                CStageRenderCallback capture( stage );
                ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                ASSERT_TRUE( AddUpperHalfQuad( *static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage ) ) );

                GUI::TGuiContextPtr contextPtr = GUI::CGuiGlobal::Instance()->GetGuiManager().CreateGUIContext( backend->GetGuiDriverName(), window );
                GUI::CGUIContext* context = contextPtr.IsNULL() ? GUCEF_NULL : contextPtr->AsGUIContext();
                ASSERT_TRUE( GUCEF_NULL != context );
                if ( GUCEF_NULL != context )
                {
                    context->SetLogicalResolution( 256, 256 );
                    GUI::CDrawSurface* surface = static_cast< GUI::CDrawSurface* >( context->CreateWidget( "DrawSurface", "View", GUCEF_NULL ) );
                    ASSERT_TRUE( GUCEF_NULL != surface );
                    surface->SetProperty( "Position", "0,64 0,32" );
                    surface->SetProperty( "Size", "0,128 0,128" );
                    surface->FillRect( GUI::CRect( 0, 0, 128, 128 ), GUI::CColour( 0, 255, 0, 255 ) );
                    surface->Commit();
                    context->ShowRoot( surface, false );

                    // bound: the surface shows the render target of the stage
                    ASSERT_TRUE( backend->BindStageToSurface( *surface, stage, GUI::CRect( 0, 0, 128, 128 ) ) );
                    ASSERT_TRUE( GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextRenderContext::GetOgreNextTexture( *surface ) == static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage )->GetRenderTexture() );
                    IMAGE::TPixelMapPtr stagePixels;
                    ASSERT_TRUE( capture.Capture( *backend, window, stagePixels ) );
                    context->RenderFrame( 16 );
                    IMAGE::TPixelMapPtr pixels;
                    ASSERT_TRUE( context->CaptureFrame( pixels ) && !pixels.IsNULL() && 256 == pixels->GetWidthInPixels() && 256 == pixels->GetHeightInPixels() );
                    // surface at 64,32 to 192,160: the quad is red in its upper half and the background colour is in its lower half
                    ASSERT_TRUE( PixelIs( pixels, 128, 64, 255, 0, 0, 3 ) );
                    ASSERT_TRUE( PixelIs( pixels, 128, 128, 51, 102, 153, 3 ) );

                    // a resize of the stage gives a new render target that the surface is bound to again
                    ASSERT_TRUE( stage.Resize( 96, 96 ) );
                    ASSERT_TRUE( backend->BindStageToSurface( *surface, stage, GUI::CRect( 0, 0, 128, 128 ) ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, stagePixels ) );
                    context->RenderFrame( 16 );
                    ASSERT_TRUE( context->CaptureFrame( pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 128, 64, 255, 0, 0, 3 ) );
                    ASSERT_TRUE( PixelIs( pixels, 128, 128, 51, 102, 153, 3 ) );

                    // unbound: the own drawing of the surface is shown again
                    ASSERT_TRUE( backend->UnbindSurface( *surface ) );
                    ASSERT_TRUE( GUCEF_NULL == GUIDRIVERIMGUIOGRENEXT::CImGuiOgreNextRenderContext::GetOgreNextTexture( *surface ) );
                    surface->FillRect( GUI::CRect( 0, 0, 128, 128 ), GUI::CColour( 0, 255, 0, 255 ) );
                    surface->Commit();
                    context->RenderFrame( 16 );
                    ASSERT_TRUE( context->CaptureFrame( pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 128, 96, 0, 255, 0, 3 ) );

                }
                contextPtr.Unlink();
                backend->DestroyStage( madeStage );
            }
            DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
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

const CORE::CString ModelTestGroup = "ogrenextstagemodels";
const CORE::CString ModelTestRed = "StageModelTestRed";
const CORE::CString ModelTestGreen = "StageModelTestGreen";

bool
Near( Float32 a, Float32 b, Float32 epsilon )
{GUCEF_TRACE;

    return fabsf( a - b ) <= epsilon;
}

/** A sub mesh of the test mesh: position, normal and one set of texture coordinates per vertex (eight floats) and 16 bit indices */
void
AddV1TestSubMesh( Ogre::v1::Mesh& mesh, const char* name, const char* material, const Float32* vertices, UInt32 vertexCount, const UInt16* indices, UInt32 indexCount )
{GUCEF_TRACE;

    Ogre::v1::SubMesh* sub = mesh.createSubMesh( name );
    sub->useSharedVertices = false;
    sub->setMaterialName( material );
    Ogre::v1::HardwareBufferManager& buffers = Ogre::v1::HardwareBufferManager::getSingleton();

    Ogre::v1::VertexData* vertexData = OGRE_NEW Ogre::v1::VertexData( &buffers );
    vertexData->vertexStart = 0;
    vertexData->vertexCount = vertexCount;
    vertexData->vertexDeclaration->addElement( 0, 0, Ogre::VET_FLOAT3, Ogre::VES_POSITION );
    vertexData->vertexDeclaration->addElement( 0, 12, Ogre::VET_FLOAT3, Ogre::VES_NORMAL );
    vertexData->vertexDeclaration->addElement( 0, 24, Ogre::VET_FLOAT2, Ogre::VES_TEXTURE_COORDINATES );
    Ogre::v1::HardwareVertexBufferSharedPtr vertexBuffer = buffers.createVertexBuffer( 32, vertexCount, Ogre::v1::HardwareBuffer::HBU_STATIC, true );
    vertexBuffer->writeData( 0, vertexBuffer->getSizeInBytes(), vertices, true );
    vertexData->vertexBufferBinding->setBinding( 0, vertexBuffer );
    sub->vertexData[ Ogre::VpNormal ] = vertexData;
    sub->vertexData[ Ogre::VpShadow ] = vertexData;

    Ogre::v1::IndexData* indexData = sub->indexData[ Ogre::VpNormal ];
    indexData->indexStart = 0;
    indexData->indexCount = indexCount;
    indexData->indexBuffer = buffers.createIndexBuffer( Ogre::v1::HardwareIndexBuffer::IT_16BIT, indexCount, Ogre::v1::HardwareBuffer::HBU_STATIC, true );
    indexData->indexBuffer->writeData( 0, indexData->indexBuffer->getSizeInBytes(), indices, true );
    sub->indexData[ Ogre::VpShadow ] = indexData;
}

/**
 *  The test mesh: a quad (x -1 to 1, y -1 to 1, z -0.5 to 0.5) and a triangle (x 1 to 2.5, y -1 to 0.5, z 0) beside it
 */
Ogre::v1::MeshPtr
MakeV1TestMesh( const char* name )
{GUCEF_TRACE;

    Ogre::v1::MeshPtr mesh = Ogre::v1::MeshManager::getSingleton().createManual( name, Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
    const Float32 quad[ 32 ] = {
        -1.0f, -1.0f, -0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,
         1.0f, -1.0f,  0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
         1.0f,  1.0f, -0.5f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f,
        -1.0f,  1.0f,  0.5f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f };
    const UInt16 quadIndices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
    const Float32 triangle[ 24 ] = {
        1.0f, -1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,
        2.5f, -1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
        1.0f,  0.5f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 0.0f };
    const UInt16 triangleIndices[ 3 ] = { 0, 1, 2 };
    AddV1TestSubMesh( *mesh, "plane", ModelTestRed.C_String(), quad, 4, quadIndices, 6 );
    AddV1TestSubMesh( *mesh, "wing", ModelTestGreen.C_String(), triangle, 3, triangleIndices, 3 );
    mesh->_setBounds( Ogre::AxisAlignedBox( -1.0f, -1.0f, -0.5f, 2.5f, 1.0f, 0.5f ), true );
    mesh->_setBoundingSphereRadius( 2.1f );
    return mesh;
}

/** Makes the unlit datablock of a colour when it is not there yet */
bool
MakeUnlitColour( const CORE::CString& name, const char* colour )
{GUCEF_TRACE;

    Ogre::HlmsManager* manager = Ogre::Root::getSingleton().getHlmsManager();
    if ( GUCEF_NULL != manager->getDatablockNoDefault( name.C_String() ) )
        return true;
    Ogre::Hlms* unlit = manager->getHlms( Ogre::HLMS_UNLIT );
    if ( GUCEF_NULL == unlit )
        return false;
    Ogre::HlmsParamVec params;
    params.push_back( std::pair< Ogre::IdString, Ogre::String >( "diffuse", colour ) );
    return GUCEF_NULL != unlit->createDatablock( name.C_String(), name.C_String(), Ogre::HlmsMacroblock(), Ogre::HlmsBlendblock(), params );
}

/**
 *  Writes the test mesh as a v2 mesh file (two.mesh: a v1 mesh imported with createByImportingV1 and written with the v2 serializer)
 *  and as a v1 mesh file (legacy.mesh) into the directory, on the NULL render system
 */
bool
WriteModelTestFiles( const CORE::CString& dir )
{GUCEF_TRACE;

    if ( !CORE::CreatePathDirectories( dir + "/" ) || !StartEngine() )
        return false;
    bool written = false;
    try
    {
        Ogre::v1::MeshPtr source = MakeV1TestMesh( "ModelTestSourceV1" );
        Ogre::v1::MeshSerializer v1Serializer;
        v1Serializer.exportMesh( source.get(), ( dir + "/legacy.mesh" ).STL_String(), Ogre::v1::MESH_VERSION_1_10 );

        Ogre::MeshPtr imported = Ogre::MeshManager::getSingleton().createByImportingV1( "ModelTestSourceV2", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
                                                                                         source.get(), false, false, false );
        imported->setVertexBufferPolicy( Ogre::BT_DEFAULT, true );
        imported->setIndexBufferPolicy( Ogre::BT_DEFAULT, true );
        imported->load();
        Ogre::MeshSerializer v2Serializer( Ogre::Root::getSingleton().getRenderSystem()->getVaoManager() );
        v2Serializer.exportMesh( imported.get(), ( dir + "/two.mesh" ).STL_String() );
        imported.reset();
        Ogre::MeshManager::getSingleton().remove( "ModelTestSourceV2" );
        source.reset();
        Ogre::v1::MeshManager::getSingleton().remove( "ModelTestSourceV1" );
        written = true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteModelTestFiles: " << e.what() );
    }
    StopEngine();
    return written && CORE::FileExists( dir + "/two.mesh" ) && CORE::FileExists( dir + "/legacy.mesh" );
}

const Ogre::HlmsDatablock*
GetSubItemDatablock( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel& model, size_t index )
{GUCEF_TRACE;

    Ogre::Item* item = model.GetItem();
    return GUCEF_NULL == item || index >= item->getNumSubItems() ? GUCEF_NULL : item->getSubItem( index )->getDatablock();
}

}

/*-------------------------------------------------------------------------*/


namespace {

const CORE::CString ViewTestGroup = "ogrenextstageviews";

/** The colour of a pixel of the picture; false when the pixel is not in it */
bool
ReadRgb( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, UInt8* rgb )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    rgb[ 0 ] = data[ 0 ];
    rgb[ 1 ] = data[ 1 ];
    rgb[ 2 ] = data[ 2 ];
    return true;
}

/** The brightest channel of a pixel, 0 for a pixel that is not there */
Int32
BrightnessOf( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{GUCEF_TRACE;

    UInt8 rgb[ 3 ];
    if ( !ReadRgb( pixels, x, y, rgb ) )
        return 0;
    Int32 brightest = rgb[ 0 ];
    brightest = (Int32) rgb[ 1 ] > brightest ? (Int32) rgb[ 1 ] : brightest;
    return (Int32) rgb[ 2 ] > brightest ? (Int32) rgb[ 2 ] : brightest;
}

/** A picture of 2 by 2 texels: red and green above, blue and white below */
IMAGE::TPixelMapPtr
MakeFourTexelPicture( void )
{GUCEF_TRACE;

    IMAGE::TPixelMapPtr picture( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 2, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
    const UInt8 texels[ 16 ] = { 255, 0, 0, 255,   0, 255, 0, 255,   0, 0, 255, 255,   255, 255, 255, 255 };
    memcpy( picture->GetDataPtr(), texels, sizeof( texels ) );
    return picture;
}

/** Puts a camera on a circle around the origin, looking at it, turned by the angle about the vertical axis */
void
PlaceCameraOnCircle( Ogre::Camera* camera, Float32 yawDegrees, Float32 radius )
{GUCEF_TRACE;

    const Float32 angleRadians = yawDegrees * 0.01745329252f;
    Ogre::SceneNode* node = camera->getParentSceneNode();
    node->setPosition( radius * sinf( angleRadians ), 0.0f, radius * cosf( angleRadians ) );
    node->setOrientation( Ogre::Quaternion( Ogre::Degree( yawDegrees ), Ogre::Vector3::UNIT_Y ) );
}

/**
 *  Sets up a window of a render system and a stage of the backend, and hands them to the body of a test. Skips the test case when
 *  there is no window or no render system.
 */
class CViewTestWindow
{
    public:

    CViewTestWindow( const char* rendererName, const char* renderSystemPlugin )
        : m_rendererName( rendererName ), m_plugin( renderSystemPlugin ), m_systems( GUCEF_NULL ), m_window(), m_backend( GUCEF_NULL ), m_stage( GUCEF_NULL ), m_registered( false )
    {GUCEF_TRACE;
    }

    ~CViewTestWindow()
    {GUCEF_TRACE;

        Release();
    }

    /** False and a reason when the window cannot be made on this system */
    bool Open( UInt32 stageWidth, UInt32 stageHeight, CORE::CString& skipReason )
    {GUCEF_TRACE;

        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
        {
            skipReason = "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display";
            return false;
        }
        m_registered = ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend();
        m_systems = GUCEF_NEW CRenderSystems();
        if ( !m_systems->SetUp( m_rendererName, m_plugin, mode, skipReason ) )
            return false;
        m_window = MakeRenderWindow( m_rendererName, mode );
        if ( m_window.IsNULL() )
        {
            skipReason = "the window cannot be made on this system";
            return false;
        }
        m_backend = Registry().TryGet( "ogrenext" );
        if ( GUCEF_NULL == m_backend )
            return false;
        m_stage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( m_backend->CreateStage( "ViewTest" ) );
        return GUCEF_NULL != m_stage && m_stage->Initialize( stageWidth, stageHeight );
    }

    void Release( void )
    {GUCEF_TRACE;

        if ( GUCEF_NULL != m_stage && GUCEF_NULL != m_backend )
            m_backend->DestroyStage( m_stage );
        m_stage = GUCEF_NULL;
        if ( !m_window.IsNULL() )
            DestroyRenderWindow( m_window );
        m_window = GUI::TWindowContextPtr();
        GUCEF_DELETE m_systems;
        m_systems = GUCEF_NULL;
        if ( m_registered )
            ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        m_registered = false;
    }

    bool Capture( IMAGE::TPixelMapPtr& pixels )
    {GUCEF_TRACE;

        CStageRenderCallback callback( *m_stage );
        return callback.Capture( *m_backend, m_window, pixels );
    }

    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& GetStage( void ) { return *m_stage; }
    CIWorkbenchStageBackend& GetBackend( void ) { return *m_backend; }
    const GUI::TWindowContextPtr& GetWindow( void ) const { return m_window; }

    private:

    CViewTestWindow( const CViewTestWindow& src );
    CViewTestWindow& operator=( const CViewTestWindow& src );

    const char* m_rendererName;
    const char* m_plugin;
    CRenderSystems* m_systems;
    GUI::TWindowContextPtr m_window;
    CIWorkbenchStageBackend* m_backend;
    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* m_stage;
    bool m_registered;
};

}

/*-------------------------------------------------------------------------*/

static void
TestViewsNeedAnInitialisedStage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage views: a stage that is not initialised refuses a view layout, has no view and no camera, and keeps the light rig and the background colour it was given" )
    try
    {
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        CIWorkbenchStage* stage = backend->CreateStage( "NoViews" );
        ASSERT_TRUE( GUCEF_NULL != stage );
        ASSERT_FALSE( stage->IsInitialized() );
        ASSERT_FALSE( stage->SetViewLayout( CWorkbenchViewLayout::MakeFourViews() ) );
        UInt32 left = 0, top = 0, width = 0, height = 0;
        ASSERT_FALSE( stage->GetViewRect( 0, left, top, width, height ) );
        CStageCameraState camera;
        ASSERT_FALSE( stage->GetViewCamera( 0, camera ) );
        ASSERT_FALSE( stage->HasBackgroundImage() );
        Float32 cornerLeft = 0, cornerTop = 0, cornerRight = 0, cornerBottom = 0;
        ASSERT_FALSE( stage->GetBackgroundImageCorners( cornerLeft, cornerTop, cornerRight, cornerBottom ) );
        ASSERT_TRUE( 0 == stage->GetLightCount() );

        CStageLightRig rig;
        ASSERT_TRUE( CStageLightRig::MakeSeeded( 0, rig ) );
        stage->SetLightRig( rig );
        ASSERT_TRUE( rig == stage->GetLightRig() );
        stage->SetBackgroundColour( 0.1f, 0.2f, 0.3f, 1.0f );
        Float32 red = 0, green = 0, blue = 0, alpha = 0;
        stage->GetBackgroundColour( red, green, blue, alpha );
        ASSERT_TRUE( Near( red, 0.1f, 1e-6f ) && Near( green, 0.2f, 1e-6f ) && Near( blue, 0.3f, 1e-6f ) );
        backend->DestroyStage( stage );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  Two views of one surface: the rectangles of the views, the colour between them, the background in each view, the same content
 *  seen from a perspective camera and an orthographic one, and the cameras that the stage reports.
 */
static void
TestViewsOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage views on a " ) + rendererName + " window: two views have their rectangles with a gap of two pixels in the colour of the gap, the background and the content in each view, a perspective and an orthographic camera, and a view layout that starts with an orthographic cell is refused";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        CViewTestWindow window( rendererName, renderSystemPlugin );
        CORE::CString skipReason;
        if ( !window.Open( 160, 120, skipReason ) )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
        {
            ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage = window.GetStage();
            stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
            stage.SetGridVisible( false );
            stage.SetAxesVisible( false );
            ASSERT_TRUE( AddUpperHalfQuad( stage ) );

            CWorkbenchViewLayout layout;
            layout.SetName( "Two" );
            CWorkbenchViewLayout::SCell cell;
            cell.name = "perspective";
            cell.left = 0.0f; cell.top = 0.0f; cell.width = 0.5f; cell.height = 1.0f;
            ASSERT_TRUE( 0 == layout.AddCell( cell ) );
            cell.name = "front";
            cell.left = 0.5f;
            cell.projection = CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC;
            cell.direction = CWorkbenchViewLayout::DIRECTION_FRONT;
            ASSERT_TRUE( 1 == layout.AddCell( cell ) );

            // an orthographic first cell has no controller to follow
            CWorkbenchViewLayout orthographicFirst;
            orthographicFirst.AddCell( cell );
            ASSERT_FALSE( stage.SetViewLayout( orthographicFirst ) );
            ASSERT_TRUE( 1 == stage.GetViewCount() );

            ASSERT_TRUE( stage.SetViewLayout( layout ) );
            ASSERT_TRUE( 2 == stage.GetViewCount() && layout == stage.GetViewLayout() );
            UInt32 left = 0, top = 0, width = 0, height = 0;
            ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) );
            ASSERT_TRUE( 0 == left && 0 == top && 79 == width && 120 == height );
            ASSERT_TRUE( stage.GetViewRect( 1, left, top, width, height ) );
            ASSERT_TRUE( 81 == left && 0 == top && 79 == width && 120 == height );
            ASSERT_FALSE( stage.GetViewRect( 2, left, top, width, height ) );

            COrbitController controller;
            controller.SetBounds( COrbitController::SVector3( 0.0f, 2.5f, 0.0f ), 3.5f );
            controller.SetTarget( COrbitController::SVector3( 0.0f, 2.5f, 0.0f ) );
            controller.SetDistance( 10.0f );
            controller.SetAspectRatio( 79.0f / 120.0f );
            stage.ApplyController( controller );

            CStageCameraState state;
            ASSERT_TRUE( stage.GetViewCamera( 0, state ) && CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == state.GetProjection() );

            // the view and its far clip plane stay when the layout changes and nothing moves the controller
            controller.SetMinimumFarClip( 5000.0f );
            stage.ApplyController( controller );
            CStageCameraState before;
            ASSERT_TRUE( stage.GetViewCamera( 0, before ) && Near( 5000.0f, before.GetFarClip(), 0.5f ) );
            ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) && stage.SetViewLayout( layout ) );
            ASSERT_TRUE( stage.GetViewCamera( 0, state ) && Near( 5000.0f, state.GetFarClip(), 0.5f ) );
            ASSERT_TRUE( Near( before.GetPosition().x, state.GetPosition().x, 1e-3f ) && Near( before.GetPosition().y, state.GetPosition().y, 1e-3f ) && Near( before.GetPosition().z, state.GetPosition().z, 1e-3f ) );
            ASSERT_TRUE( Near( 45.0f, state.GetFieldOfViewDegrees(), 1e-3f ) );
            ASSERT_TRUE( stage.GetViewCamera( 1, state ) && CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == state.GetProjection() );
            ASSERT_TRUE( state.GetOrthoHeight() > 1.0f && state.GetFarClip() > state.GetNearClip() );
            ASSERT_FALSE( stage.GetViewCamera( 2, state ) );
            ASSERT_TRUE( GUCEF_NULL != stage.GetViewCamera( 1 ) && Ogre::PT_ORTHOGRAPHIC == stage.GetViewCamera( 1 )->getProjectionType() );
            ASSERT_TRUE( Ogre::PT_PERSPECTIVE == stage.GetViewCamera( 0 )->getProjectionType() );

            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( window.Capture( pixels ) && 160 == pixels->GetWidthInPixels() && 120 == pixels->GetHeightInPixels() );
            // the background in the corners of both views, the content in the middle of both, the colour of the gap between them
            ASSERT_TRUE( PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) && PixelIs( pixels, 75, 116, 51, 102, 153, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 85, 3, 51, 102, 153, 3 ) && PixelIs( pixels, 156, 116, 51, 102, 153, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 39, 60, 255, 0, 0, 3 ) && PixelIs( pixels, 120, 60, 255, 0, 0, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 79, 3, 18, 19, 23, 3 ) && PixelIs( pixels, 80, 60, 18, 19, 23, 3 ) && PixelIs( pixels, 79, 116, 18, 19, 23, 3 ) );

            // one view again: no gap, the background over the whole surface
            ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) && 1 == stage.GetViewCount() );
            ASSERT_TRUE( stage.GetViewRect( 0, left, top, width, height ) && 0 == left && 0 == top && 160 == width && 120 == height );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 80, 3, 51, 102, 153, 3 ) && PixelIs( pixels, 3, 116, 51, 102, 153, 3 ) );
            ASSERT_TRUE( PixelIs( pixels, 80, 60, 255, 0, 0, 3 ) );
        }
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

/**
 *  A lit plane in two views: the light of the rig follows the camera of the view that draws, so a view that looks at the plane
 *  from the front has the plane lit fully and a view that looks at it at an angle has the shading of that angle, whatever the
 *  other view is. The picture of a view of a surface of two views is the picture of the same view alone.
 */
static void
TestLightsPerViewOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage lights on a " ) + rendererName + " window: the light of the camera follows the camera of every view, so a lit plane is shaded in each of two views as it is in a single view, and the shading differs between the views";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteModelTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CViewTestWindow window( rendererName, renderSystemPlugin );
            if ( !window.Open( 160, 120, skipReason ) )
                skipped = true;
            else
            {
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage = window.GetStage();
                ASSERT_TRUE( window.GetBackend().GetResourceLocations().AddLocation( ViewTestGroup, ResourceTestMount, true ) );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );

                // one light that comes from the camera, no ambient light: the plane is lit by the angle between it and the camera
                CStageLightRig rig;
                rig.name = "Headlight";
                rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = 0.0f;
                SStageLight light;
                light.name = "Head";
                light.type = SStageLight::LIGHTTYPE_DIRECTIONAL;
                light.space = SStageLight::LIGHTSPACE_CAMERA;
                light.azimuthDegrees = 0.0f;
                light.elevationDegrees = 0.0f;
                light.specularFactor = 0.0f;
                light.castShadows = false;
                ASSERT_TRUE( rig.AddLight( light ) );
                stage.SetLightRig( rig );
                ASSERT_TRUE( 1 == stage.GetLightCount() );

                CIStageModel* model = stage.CreateModel();
                ASSERT_TRUE( GUCEF_NULL != model );
                CORE::CString problem;
                ASSERT_TRUE( model->Load( ViewTestGroup, "two.mesh", GUCEF_NULL, problem ) );

                // the plane alone: seen from the front and at an angle of 60 degrees
                IMAGE::TPixelMapPtr pixels;
                PlaceCameraOnCircle( stage.GetCamera(), 0.0f, 6.0f );
                ASSERT_TRUE( window.Capture( pixels ) );
                const Int32 frontAlone = BrightnessOf( pixels, 80, 60 );
                PlaceCameraOnCircle( stage.GetCamera(), 60.0f, 6.0f );
                ASSERT_TRUE( window.Capture( pixels ) );
                const Int32 angledAlone = BrightnessOf( pixels, 80, 60 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext lights per view: the plane alone is " << frontAlone << " from the front and " << angledAlone << " at 60 degrees" );
                ASSERT_TRUE( angledAlone > 8 && frontAlone > angledAlone + 20 );

                // two views, the front camera in the left one and the angled camera in the right one
                CWorkbenchViewLayout two;
                CWorkbenchViewLayout::SCell cell;
                cell.left = 0.0f; cell.top = 0.0f; cell.width = 0.5f; cell.height = 1.0f;
                two.AddCell( cell );
                cell.left = 0.5f;
                two.AddCell( cell );
                ASSERT_TRUE( stage.SetViewLayout( two ) );
                PlaceCameraOnCircle( stage.GetViewCamera( 0 ), 0.0f, 6.0f );
                PlaceCameraOnCircle( stage.GetViewCamera( 1 ), 60.0f, 6.0f );
                ASSERT_TRUE( window.Capture( pixels ) );
                const Int32 frontInTwo = BrightnessOf( pixels, 39, 60 );
                const Int32 angledInTwo = BrightnessOf( pixels, 120, 60 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext lights per view: in two views the plane is " << frontInTwo << " on the left and " << angledInTwo << " on the right" );
                ASSERT_TRUE( abs( frontInTwo - frontAlone ) <= 4 );
                ASSERT_TRUE( abs( angledInTwo - angledAlone ) <= 4 );
                ASSERT_TRUE( frontInTwo > angledInTwo + 20 );

                // the other way round: the views swap their cameras and so their shading
                PlaceCameraOnCircle( stage.GetViewCamera( 0 ), 60.0f, 6.0f );
                PlaceCameraOnCircle( stage.GetViewCamera( 1 ), 0.0f, 6.0f );
                stage.MarkDirty();
                ASSERT_TRUE( window.Capture( pixels ) );
                ASSERT_TRUE( abs( BrightnessOf( pixels, 39, 60 ) - angledAlone ) <= 4 && abs( BrightnessOf( pixels, 120, 60 ) - frontAlone ) <= 4 );

                // a light of the world does not follow the cameras: both views are lit alike (the plane faces the light)
                CStageLightRig worldRig = rig;
                worldRig.lights[ 0 ].space = SStageLight::LIGHTSPACE_WORLD;
                stage.SetLightRig( worldRig );
                ASSERT_TRUE( window.Capture( pixels ) );
                // both are as bright as the plane seen from the front, the small rest is the view angle in the lighting model
                ASSERT_TRUE( abs( BrightnessOf( pixels, 39, 60 ) - BrightnessOf( pixels, 120, 60 ) ) <= 10 );
                ASSERT_TRUE( abs( BrightnessOf( pixels, 39, 60 ) - frontAlone ) <= 10 && abs( BrightnessOf( pixels, 120, 60 ) - frontAlone ) <= 10 );

                // a point light of the camera with a short range lights what is near it in every view, also where the other view has it far away
                CStageLightRig pointRig = rig;
                pointRig.lights[ 0 ].type = SStageLight::LIGHTTYPE_POINT;
                pointRig.lights[ 0 ].azimuthDegrees = 60.0f;
                pointRig.lights[ 0 ].distance = 5.0f;
                pointRig.lights[ 0 ].range = 4.0f;
                stage.SetLightRig( pointRig );
                Float32 fromX = 0.0f, fromY = 0.0f, fromZ = 0.0f;
                pointRig.lights[ 0 ].GetFromVector( fromX, fromY, fromZ );
                const Float32 noRotation[ 3 ] = { 0.0f, 0.0f, 0.0f };
                const Float32 besides[ 3 ] = { 5.0f * fromX, 0.0f, 0.0f };
                const Float32 pivot[ 3 ] = { 0.0f, 0.0f, 0.0f };
                stage.SetContentTransform( noRotation, besides, 1.0f, pivot );
                ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) );
                stage.GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );
                stage.GetCamera()->getParentSceneNode()->setPosition( besides[ 0 ], 0.0f, 6.0f );
                ASSERT_TRUE( window.Capture( pixels ) );
                const Int32 nearAlone = BrightnessOf( pixels, 80, 60 );
                ASSERT_TRUE( nearAlone > 40 );
                ASSERT_TRUE( stage.SetViewLayout( two ) );
                PlaceCameraOnCircle( stage.GetViewCamera( 0 ), 180.0f, 6.0f );
                stage.GetViewCamera( 1 )->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );
                stage.GetViewCamera( 1 )->getParentSceneNode()->setPosition( besides[ 0 ], 0.0f, 6.0f );
                ASSERT_TRUE( window.Capture( pixels ) );
                const Int32 nearInTwo = BrightnessOf( pixels, 120, 60 );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext lights per view: with a point light the plane is " << nearAlone << " alone and " << nearInTwo << " in the second view" );
                ASSERT_TRUE( abs( nearInTwo - nearAlone ) <= 4 );
                stage.ResetContentTransform();
                stage.DestroyObject( model );
            }
        }
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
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

/**
 *  The background: the corners of a picture of four texels and the place of each texel (the top left of the picture is the top left
 *  of the view), the squares of two greys where the photo is transparent, and the colour of the surface around a framed view.
 */
static void
TestBackgroundOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage background on a " ) + rendererName + " window: a picture has its corners and each of its texels in the place of the picture, squares of two greys of 12 pixels show where the photo is transparent, the colour of the gap surrounds a framed view, and several views show neither";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        CViewTestWindow window( rendererName, renderSystemPlugin );
        CORE::CString skipReason;
        if ( !window.Open( 128, 128, skipReason ) )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
        {
            ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage = window.GetStage();
            stage.SetGridVisible( false );
            stage.SetAxesVisible( false );
            stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
            ASSERT_FALSE( stage.HasBackgroundImage() );
            ASSERT_FALSE( stage.IsTransparencyBackdropVisible() );

            // a picture stretched over the surface: the corners are those of the view and every texel is in its quarter
            stage.SetBackgroundOutputSize( 128, 128 );
            ASSERT_TRUE( stage.SetBackgroundImage( MakeFourTexelPicture(), CPhotoBackgroundCompositor::IMAGEFIT_STRETCH ) && stage.HasBackgroundImage() );
            Float32 left = 0, top = 0, right = 0, bottom = 0;
            ASSERT_TRUE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
            ASSERT_TRUE( Near( left, -1.0f, 1e-3f ) && Near( top, 1.0f, 1e-3f ) && Near( right, 1.0f, 1e-3f ) && Near( bottom, -1.0f, 1e-3f ) );
            IMAGE::TPixelMapPtr pixels;
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 32, 255, 0, 0, 24 ) && PixelIs( pixels, 96, 32, 0, 255, 0, 24 ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 96, 0, 0, 255, 24 ) && PixelIs( pixels, 96, 96, 255, 255, 255, 24 ) );
            ASSERT_FALSE( stage.IsTransparencyBackdropVisible() );

            // a picture that is centred leaves the colour of the background around it
            stage.SetBackgroundOutputSize( 128, 128 );
            ASSERT_TRUE( stage.SetBackgroundImage( MakeFourTexelPicture(), CPhotoBackgroundCompositor::IMAGEFIT_FIT ) );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 32, 255, 0, 0, 24 ) && PixelIs( pixels, 96, 96, 255, 255, 255, 24 ) );

            // taking the picture away shows the colour again
            ASSERT_TRUE( stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), CPhotoBackgroundCompositor::IMAGEFIT_FILL ) && !stage.HasBackgroundImage() );
            ASSERT_FALSE( stage.GetBackgroundImageCorners( left, top, right, bottom ) );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 32, 32, 51, 102, 153, 3 ) && PixelIs( pixels, 96, 96, 51, 102, 153, 3 ) );

            // a transparent background shows squares of two greys of 12 pixels, from the top left
            stage.SetBackgroundColour( 0.9f, 0.1f, 0.1f, 0.0f );
            ASSERT_TRUE( stage.IsTransparencyBackdropVisible() );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 6, 6, 204, 204, 204, 1 ) && PixelIs( pixels, 18, 6, 153, 153, 153, 1 ) );
            ASSERT_TRUE( PixelIs( pixels, 6, 18, 153, 153, 153, 1 ) && PixelIs( pixels, 18, 18, 204, 204, 204, 1 ) );
            ASSERT_TRUE( PixelIs( pixels, 126, 126, 204, 204, 204, 1 ) || PixelIs( pixels, 126, 126, 153, 153, 153, 1 ) );

            // a picture with a transparent texel has the squares behind it
            IMAGE::TPixelMapPtr clear( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 2, 1, IMAGE::PSF_RGBA, DATATYPE_UINT8 ) );
            const UInt8 texels[ 8 ] = { 255, 0, 0, 255,   0, 255, 0, 0 };
            memcpy( clear->GetDataPtr(), texels, sizeof( texels ) );
            ASSERT_TRUE( stage.SetBackgroundImage( clear, CPhotoBackgroundCompositor::IMAGEFIT_STRETCH ) );
            ASSERT_TRUE( stage.IsTransparencyBackdropVisible() );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 64, 255, 0, 0, 12 ) );
            ASSERT_TRUE( ( PixelIs( pixels, 108, 66, 204, 204, 204, 12 ) || PixelIs( pixels, 108, 66, 153, 153, 153, 12 ) ) );
            ASSERT_TRUE( stage.SetBackgroundImage( IMAGE::TPixelMapPtr(), CPhotoBackgroundCompositor::IMAGEFIT_FILL ) );
            stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );

            // the frame of a photo: the view is the largest rectangle of the shape of the photo, the surface around it has the colour of the gap
            ASSERT_TRUE( stage.Resize( 200, 100 ) );
            stage.SetViewFrameAspect( 1.0f );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 50, 18, 19, 23, 3 ) && PixelIs( pixels, 180, 50, 18, 19, 23, 3 ) && PixelIs( pixels, 100, 50, 51, 102, 153, 3 ) );
            UInt32 viewLeft = 0, viewTop = 0, viewWidth = 0, viewHeight = 0;
            ASSERT_TRUE( stage.GetViewRect( 0, viewLeft, viewTop, viewWidth, viewHeight ) && 50 == viewLeft && 0 == viewTop && 100 == viewWidth && 100 == viewHeight );
            stage.SetViewFrameAspect( 0.0f );
            ASSERT_TRUE( stage.GetViewRect( 0, viewLeft, viewTop, viewWidth, viewHeight ) && 0 == viewLeft && 200 == viewWidth && 100 == viewHeight );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 50, 51, 102, 153, 3 ) );

            // several views show no picture: the background colour is what shows in each
            ASSERT_TRUE( stage.SetBackgroundImage( MakeFourTexelPicture(), CPhotoBackgroundCompositor::IMAGEFIT_STRETCH ) );
            ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeFourViews() ) );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 20, 51, 102, 153, 3 ) && PixelIs( pixels, 180, 80, 51, 102, 153, 3 ) );
            ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) );
            ASSERT_TRUE( window.Capture( pixels ) );
            ASSERT_TRUE( PixelIs( pixels, 20, 20, 255, 0, 0, 24 ) );
        }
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

/**
 *  The meshes of a stage on the NULL render system: statistics, geometry, sub meshes and datablocks of a v2 mesh file and of a
 *  v1 mesh file
 */
static void
TestModelsOfMeshFiles( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage models: a v2 mesh and a v1 mesh of a resource group are prepared and loaded, with the statistics and the geometry without padding, sub meshes that hide, datablocks that swap, a default PBS datablock for the v1 import, wireframe, and a missing mesh refused with a reason" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteModelTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            ASSERT_TRUE( backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_FORCEDLOD ) );
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( ModelTestGroup, ResourceTestMount, true ) );
            ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) && MakeUnlitColour( ModelTestGreen, "0 1 0 1" ) );

            CIWorkbenchStage* stage = backend->CreateStage( "ModelTest" );
            ASSERT_TRUE( GUCEF_NULL != stage );
            if ( GUCEF_NULL != stage )
            {
                ASSERT_TRUE( stage->Initialize( 64, 64 ) );
                CIStageModel* made = stage->CreateModel();
                ASSERT_TRUE( GUCEF_NULL != made );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel& model = *static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* >( made );
                CORE::CString problem;
                ASSERT_FALSE( model.IsLoaded() || model.HasSkeleton() );

                // a mesh that is not there
                CIStagePreparedModel* missing = backend->PrepareModel( ModelTestGroup, "missing.mesh", GUCEF_NULL );
                ASSERT_TRUE( GUCEF_NULL == missing || !missing->IsValid() );
                if ( GUCEF_NULL != missing )
                    backend->DiscardPrepared( missing );
                ASSERT_FALSE( model.Load( ModelTestGroup, "missing.mesh", GUCEF_NULL, problem ) );
                ASSERT_FALSE( problem.IsNULLOrEmpty() );
                ASSERT_FALSE( model.IsLoaded() );

                // the v2 mesh, prepared first
                CIStagePreparedModel* prepared = backend->PrepareModel( ModelTestGroup, "two.mesh", GUCEF_NULL );
                ASSERT_TRUE( GUCEF_NULL != prepared && prepared->IsValid() );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStagePreparedModel* preparedMesh = dynamic_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStagePreparedModel* >( prepared );
                ASSERT_TRUE( GUCEF_NULL != preparedMesh && !preparedMesh->IsV1() );
                ASSERT_TRUE( model.Load( ModelTestGroup, "two.mesh", prepared, problem ) );
                backend->DiscardPrepared( prepared );
                ASSERT_TRUE( model.IsLoaded() && !model.IsImportedFromV1() && !model.HasSkeleton() && 2 == model.GetSubMeshCount() );
                ASSERT_TRUE( model.GetSourceDescription().HasSubstr( "v2 mesh" ) >= 0 );

                SMeshStatistics statistics;
                model.GetStatistics( statistics );
                ASSERT_TRUE( 2 == statistics.subMeshCount && 7 == statistics.vertexCount && 3 == statistics.triangleCount );
                ASSERT_TRUE( 2 == statistics.subMeshVertexCounts.size() && 4 == statistics.subMeshVertexCounts[ 0 ] && 3 == statistics.subMeshVertexCounts[ 1 ] );
                ASSERT_TRUE( 2 == statistics.subMeshTriangleCounts.size() && 2 == statistics.subMeshTriangleCounts[ 0 ] && 1 == statistics.subMeshTriangleCounts[ 1 ] );
                ASSERT_TRUE( statistics.hasNormals && !statistics.hasTangents && !statistics.hasVertexColours && !statistics.hasSkeleton );
                ASSERT_TRUE( 1 == statistics.uvSetCount && 0 == statistics.boneCount && 2 == statistics.materialCount );
                ASSERT_TRUE( 2 == statistics.materialNames.size() );
                ASSERT_TRUE( Near( statistics.boundsMin[ 0 ], -1.0f, 0.0001f ) && Near( statistics.boundsMin[ 1 ], -1.0f, 0.0001f ) && Near( statistics.boundsMin[ 2 ], -0.5f, 0.0001f ) );
                ASSERT_TRUE( Near( statistics.boundsMax[ 0 ], 2.5f, 0.0001f ) && Near( statistics.boundsMax[ 1 ], 1.0f, 0.0001f ) && Near( statistics.boundsMax[ 2 ], 0.5f, 0.0001f ) );
                ASSERT_TRUE( statistics.boundingRadius > 0.0f );

                // the bounds of the vertices are not the bounds of the mesh, which OgreNext pads
                GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
                GUCEF::vector< GEOMETRY::CTAxisAlignedBox3D< Float32 > > partBounds;
                CORE::CString::StringVector partNames;
                ASSERT_TRUE( model.GetGeometryBounds( bounds, &partBounds, &partNames ) );
                ASSERT_TRUE( Near( bounds.min.x, -1.0f, 0.0001f ) && Near( bounds.max.x, 2.5f, 0.0001f ) && Near( bounds.min.z, -0.5f, 0.0001f ) && Near( bounds.max.z, 0.5f, 0.0001f ) );
                ASSERT_TRUE( 2 == partBounds.size() && 2 == partNames.size() && "plane" == partNames[ 0 ] && "wing" == partNames[ 1 ] );
                ASSERT_TRUE( Near( partBounds[ 0 ].max.x, 1.0f, 0.0001f ) && Near( partBounds[ 1 ].min.x, 1.0f, 0.0001f ) && Near( partBounds[ 1 ].max.y, 0.5f, 0.0001f ) );
                const Ogre::Aabb& padded = model.GetMesh()->getAabb();
                ASSERT_TRUE( padded.getMinimum().x < -1.0f - 0.0001f && padded.getMaximum().x > 2.5f + 0.0001f );

                // the geometry of the sub meshes
                SSubMeshGeometry geometry;
                ASSERT_TRUE( model.ReadSubMesh( 0, geometry ) );
                ASSERT_TRUE( 4 == geometry.vertexCount && 2 == geometry.triangleCount && 12 == geometry.positions.size() && 12 == geometry.normals.size() );
                ASSERT_TRUE( 8 == geometry.texCoords.size() && geometry.tangents.empty() && 6 == geometry.indices.size() );
                ASSERT_TRUE( Near( geometry.positions[ 0 ], -1.0f, 0.0001f ) && Near( geometry.positions[ 5 ], 0.5f, 0.0001f ) && Near( geometry.positions[ 7 ], 1.0f, 0.0001f ) );
                ASSERT_TRUE( Near( geometry.normals[ 2 ], 1.0f, 0.001f ) && Near( geometry.texCoords[ 3 ], 1.0f, 0.001f ) );
                ASSERT_TRUE( 0 == geometry.indices[ 0 ] && 1 == geometry.indices[ 1 ] && 2 == geometry.indices[ 2 ] && 0 == geometry.indices[ 3 ] && 2 == geometry.indices[ 4 ] && 3 == geometry.indices[ 5 ] );
                ASSERT_TRUE( model.ReadSubMesh( 1, geometry ) );
                ASSERT_TRUE( 3 == geometry.vertexCount && 1 == geometry.triangleCount && 9 == geometry.positions.size() && 3 == geometry.indices.size() );
                ASSERT_TRUE( Near( geometry.positions[ 3 ], 2.5f, 0.0001f ) );
                ASSERT_FALSE( model.ReadSubMesh( 2, geometry ) );

                // the materials of the mesh are the datablocks of its sub meshes
                ASSERT_TRUE( ModelTestRed == model.GetSubMeshMaterial( 0 ) && ModelTestGreen == model.GetSubMeshMaterial( 1 ) );
                const Ogre::HlmsDatablock* red = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::Find( ModelTestRed );
                const Ogre::HlmsDatablock* green = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::Find( ModelTestGreen );
                ASSERT_TRUE( GUCEF_NULL != red && GUCEF_NULL != green );
                ASSERT_TRUE( red == GetSubItemDatablock( model, 0 ) && green == GetSubItemDatablock( model, 1 ) );

                // a sub mesh that is hidden is drawn with nothing, and comes back
                model.SetSubMeshVisible( 1, false );
                const Ogre::HlmsDatablock* hidden = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::Find( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::HiddenDatablockName );
                ASSERT_TRUE( GUCEF_NULL != hidden && hidden == GetSubItemDatablock( model, 1 ) && red == GetSubItemDatablock( model, 0 ) );
                model.SetSubMeshVisible( 1, true );
                ASSERT_TRUE( green == GetSubItemDatablock( model, 1 ) );

                // a datablock swap
                ASSERT_TRUE( model.SetSubMeshMaterial( 0, ModelTestGreen, ModelTestGroup ) );
                ASSERT_TRUE( ModelTestGreen == model.GetSubMeshMaterial( 0 ) && green == GetSubItemDatablock( model, 0 ) );
                ASSERT_FALSE( model.SetSubMeshMaterial( 0, "StageModelTestNotThere", ModelTestGroup ) );
                ASSERT_TRUE( green == GetSubItemDatablock( model, 0 ) );
                ASSERT_FALSE( model.SetSubMeshMaterial( 2, ModelTestRed, ModelTestGroup ) );
                CORE::CString::StringVector choices;
                model.GetMaterialChoices( choices );
                bool offersRed = false;
                for ( size_t i=0; i<choices.size(); ++i )
                    offersRed = offersRed || ModelTestRed == choices[ i ];
                ASSERT_TRUE( offersRed );

                // wireframe is a state of the stage: a datablock draws lines only while a workspace of the stage draws
                ASSERT_TRUE( model.SetDisplayMode( STAGEDISPLAYMODE_WIREFRAME, problem ) );
                ASSERT_TRUE( stage->IsWireframe() && green == GetSubItemDatablock( model, 0 ) && Ogre::PM_SOLID == green->getMacroblock()->mPolygonMode );
                {
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* wireStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( stage );
                    const Ogre::HlmsMacroblock* shaded = green->getMacroblock();
                    wireStage->OnWorkspaceDrawing();
                    ASSERT_TRUE( Ogre::PM_WIREFRAME == green->getMacroblock()->mPolygonMode );
                    wireStage->OnWorkspaceDrawn();
                    ASSERT_TRUE( shaded == green->getMacroblock() && Ogre::PM_SOLID == shaded->mPolygonMode );
                }
                ASSERT_TRUE( model.SetDisplayMode( STAGEDISPLAYMODE_SHADED, problem ) );
                ASSERT_TRUE( !stage->IsWireframe() && green == GetSubItemDatablock( model, 0 ) );
                ASSERT_FALSE( model.SetDisplayMode( STAGEDISPLAYMODE_WEIGHT_COLOURS, problem ) );
                ASSERT_FALSE( problem.IsNULLOrEmpty() );

                // the mesh has one level of detail: a level that is not there is the last one
                ASSERT_TRUE( 1 == model.GetLodLevelCount() );
                model.SetForcedLod( 1 );
                ASSERT_TRUE( 0 == model.GetCurrentLod() );
                model.SetForcedLod( -1 );

                // what the stage knows of its content
                GEOMETRY::CTAxisAlignedBox3D< Float32 > worldBounds;
                stage->GetContentBounds( worldBounds );
                ASSERT_TRUE( worldBounds.max.x >= 2.5f - 0.001f && worldBounds.min.x <= -1.0f + 0.001f );
                CStageContentInfo info;
                stage->CollectContentInfo( info );
                ASSERT_TRUE( 1 == info.GetMeshCount() && 2 == info.GetStatistics().subMeshCount && 7 == info.GetStatistics().vertexCount && info.HasBounds() );

                // unloading takes the item away
                model.Unload();
                ASSERT_TRUE( !model.IsLoaded() && GUCEF_NULL == model.GetItem() && 0 == model.GetSubMeshCount() );
                CStageContentInfo emptyInfo;
                stage->CollectContentInfo( emptyInfo );
                ASSERT_TRUE( 0 == emptyInfo.GetMeshCount() );

                // the v1 mesh: imported, with the default datablock of the physically based HLMS until a datablock is chosen
                prepared = backend->PrepareModel( ModelTestGroup, "legacy.mesh", GUCEF_NULL );
                ASSERT_TRUE( GUCEF_NULL != prepared && prepared->IsValid() );
                preparedMesh = dynamic_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStagePreparedModel* >( prepared );
                ASSERT_TRUE( GUCEF_NULL != preparedMesh && preparedMesh->IsV1() );
                ASSERT_TRUE( model.Load( ModelTestGroup, "legacy.mesh", prepared, problem ) );
                backend->DiscardPrepared( prepared );
                ASSERT_TRUE( model.IsLoaded() && model.IsImportedFromV1() && 2 == model.GetSubMeshCount() );
                ASSERT_TRUE( model.GetSourceDescription().HasSubstr( "default datablock" ) >= 0 );
                const Ogre::HlmsDatablock* defaultPbs = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::GetDefaultPbs();
                ASSERT_TRUE( GUCEF_NULL != defaultPbs && defaultPbs == GetSubItemDatablock( model, 0 ) && defaultPbs == GetSubItemDatablock( model, 1 ) );
                model.GetStatistics( statistics );
                ASSERT_TRUE( 2 == statistics.subMeshCount && 7 == statistics.vertexCount && 3 == statistics.triangleCount );
                ASSERT_TRUE( Near( statistics.boundsMin[ 0 ], -1.0f, 0.0001f ) && Near( statistics.boundsMax[ 0 ], 2.5f, 0.0001f ) );
                ASSERT_TRUE( model.SetSubMeshMaterial( 1, ModelTestRed, ModelTestGroup ) );
                ASSERT_TRUE( red == GetSubItemDatablock( model, 1 ) && defaultPbs == GetSubItemDatablock( model, 0 ) );
                model.SetSubMeshVisible( 0, false );
                ASSERT_TRUE( hidden == GetSubItemDatablock( model, 0 ) );
                model.SetSubMeshVisible( 0, true );
                ASSERT_TRUE( defaultPbs == GetSubItemDatablock( model, 0 ) );

                // the same mesh without the preparation, and the stage taking its model away
                model.Unload();
                ASSERT_TRUE( model.Load( ModelTestGroup, "legacy.mesh", GUCEF_NULL, problem ) && model.IsLoaded() );
                stage->DestroyObject( made );
                backend->DestroyStage( stage );
            }
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  Writes a skinned v1 mesh and its v1 skeleton as files of the directory: a rig of Root and Arm (Arm at x 2 under Root) and a
 *  triangle with one vertex on Root, one on Arm and one shared half and half
 */
bool
WriteRiggedTestFiles( const CORE::CString& dir )
{GUCEF_TRACE;

    if ( !CORE::CreatePathDirectories( dir + "/" ) || !StartEngine() )
        return false;
    bool written = false;
    try
    {
        Ogre::v1::SkeletonPtr skeleton = Ogre::v1::OldSkeletonManager::getSingleton().create( "RiggedTestSkeleton", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME, true );
        Ogre::v1::OldBone* root = skeleton->createBone( "Root", 0 );
        Ogre::v1::OldBone* arm = skeleton->createBone( "Arm", 1 );
        arm->setPosition( Ogre::Vector3( 2.0f, 0.0f, 0.0f ) );
        root->addChild( arm );
        skeleton->setBindingPose();
        Ogre::v1::SkeletonSerializer skeletonSerializer;
        skeletonSerializer.exportSkeleton( skeleton.get(), ( dir + "/rigged.skeleton" ).STL_String(), Ogre::v1::SKELETON_VERSION_LATEST );

        Ogre::v1::MeshPtr mesh = Ogre::v1::MeshManager::getSingleton().createManual( "RiggedTestSourceV1", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
        const Float32 vertices[ 24 ] = {
            0.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   0.0f, 1.0f,
            2.0f, 0.0f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 1.0f,
            2.0f, 1.0f, 0.0f,   0.0f, 0.0f, 1.0f,   1.0f, 0.0f };
        const UInt16 indices[ 3 ] = { 0, 1, 2 };
        AddV1TestSubMesh( *mesh, "rigged", ModelTestRed.C_String(), vertices, 3, indices, 3 );
        mesh->_setBounds( Ogre::AxisAlignedBox( 0.0f, 0.0f, -0.5f, 2.0f, 1.0f, 0.5f ), true );
        mesh->_setBoundingSphereRadius( 2.5f );
        mesh->setSkeletonName( "rigged.skeleton" );
        Ogre::v1::VertexBoneAssignment assignment;
        assignment.vertexIndex = 0; assignment.boneIndex = 0; assignment.weight = 1.0f;
        mesh->getSubMesh( 0 )->addBoneAssignment( assignment );
        assignment.vertexIndex = 1; assignment.boneIndex = 1; assignment.weight = 1.0f;
        mesh->getSubMesh( 0 )->addBoneAssignment( assignment );
        assignment.vertexIndex = 2; assignment.boneIndex = 1; assignment.weight = 0.75f;
        mesh->getSubMesh( 0 )->addBoneAssignment( assignment );
        assignment.vertexIndex = 2; assignment.boneIndex = 0; assignment.weight = 0.25f;
        mesh->getSubMesh( 0 )->addBoneAssignment( assignment );
        Ogre::v1::MeshSerializer v1Serializer;
        v1Serializer.exportMesh( mesh.get(), ( dir + "/rigged.mesh" ).STL_String(), Ogre::v1::MESH_VERSION_1_10 );
        mesh.reset();
        Ogre::v1::MeshManager::getSingleton().remove( "RiggedTestSourceV1" );

        // the triangle without the skeleton, with two morph targets and a clip of a second that brings the first one up
        mesh = Ogre::v1::MeshManager::getSingleton().createManual( "MorphTestSourceV1", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
        AddV1TestSubMesh( *mesh, "morph", ModelTestRed.C_String(), vertices, 3, indices, 3 );
        mesh->_setBounds( Ogre::AxisAlignedBox( 0.0f, 0.0f, -0.5f, 2.0f, 3.0f, 0.5f ), true );
        mesh->_setBoundingSphereRadius( 4.0f );
        Ogre::v1::Pose* raise = mesh->createPose( 1, "Raise" );
        for ( size_t v=0; v<3; ++v )
            raise->addVertex( v, Ogre::Vector3( 0.0f, 2.0f, 0.0f ) );
        mesh->createPose( 1, "Stretch" )->addVertex( 1, Ogre::Vector3( 1.0f, 0.0f, 0.0f ) );
        Ogre::v1::VertexAnimationTrack* track = mesh->createAnimation( "Lift", 1.0f )->createVertexTrack( 1, Ogre::v1::VAT_POSE );
        track->createVertexPoseKeyFrame( 0.0f )->addPoseReference( 0, 0.0f );
        track->createVertexPoseKeyFrame( 1.0f )->addPoseReference( 0, 1.0f );
        v1Serializer.exportMesh( mesh.get(), ( dir + "/morph.mesh" ).STL_String(), Ogre::v1::MESH_VERSION_1_10 );
        mesh.reset();
        Ogre::v1::MeshManager::getSingleton().remove( "MorphTestSourceV1" );
        skeleton.reset();
        Ogre::v1::OldSkeletonManager::getSingleton().remove( "RiggedTestSkeleton" );
        written = true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteRiggedTestFiles: " << e.what() );
    }
    StopEngine();
    return written && CORE::FileExists( dir + "/rigged.mesh" ) && CORE::FileExists( dir + "/rigged.skeleton" ) && CORE::FileExists( dir + "/morph.mesh" );
}

/*-------------------------------------------------------------------------*/

/** The position of a point of the rig after the skinning matrices of the model, with the weights of its bones */
static MATH::CTVector3D< Float32 >
SkinPoint( const GUCEF::vector< MATH::CTMatrix4D< Float32 > >& matrices, const MATH::CTVector3D< Float32 >& point, UInt32 boneA, Float32 weightA, UInt32 boneB, Float32 weightB )
{GUCEF_TRACE;

    const MATH::CTMatrix4D< Float32 >::TPoint p( point.x, point.y, point.z );
    const MATH::CTMatrix4D< Float32 >::TPoint a = matrices[ boneA ] * p;
    const MATH::CTMatrix4D< Float32 >::TPoint c = matrices[ boneB ] * p;
    return MATH::CTVector3D< Float32 >( a.x * weightA + c.x * weightB, a.y * weightA + c.y * weightB, a.z * weightA + c.z * weightB );
}

/*-------------------------------------------------------------------------*/

/** A skinned mesh on the NULL render system: the skeleton and the weights, the pose that moves a vertex, the joints, the weight display */
static void
TestSkinnedModel( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage models: a skinned mesh has its skeleton definition, bone assignments, bound pose that moves a vertex through the skinning matrices, joints that read back what was set, sockets that follow its bones, joints posed by hand and a weight display with the blend indices and colours of its vertices; a mesh with poses has morph weights by name and a clip that drives them" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteRiggedTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( ModelTestGroup, ResourceTestMount, true ) );
            ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) );
            CIWorkbenchStage* stage = backend->CreateStage( "SkinTest" );
            ASSERT_TRUE( GUCEF_NULL != stage );
            if ( GUCEF_NULL != stage )
            {
                ASSERT_TRUE( stage->Initialize( 64, 64 ) );
                CIStageModel* made = stage->CreateModel();
                ASSERT_TRUE( GUCEF_NULL != made );
                CORE::CString problem;

                // no mesh: no skeleton, nothing to pose
                ASSERT_FALSE( made->HasSkeleton() );
                ASSERT_FALSE( made->BindPose( problem ) );
                ASSERT_TRUE( made->GetSkeletonDefinition().IsNULL() );
                MATH::CTTransform3D< Float32 > transform;
                ASSERT_FALSE( made->GetJointTransform( 0, STAGEJOINTSPACE_POSED_LOCAL, transform ) );

                ASSERT_TRUE( made->Load( ModelTestGroup, "rigged.mesh", GUCEF_NULL, problem ) );
                ASSERT_TRUE( made->HasSkeleton() );
                ASSERT_TRUE( made->IsLoaded() && 1 == made->GetSubMeshCount() );

                // the skeleton as a definition
                ANIMATION::TSkeletonDefinitionPtr definition = made->GetSkeletonDefinition();
                ASSERT_FALSE( definition.IsNULL() );
                ASSERT_TRUE( 2 == definition->GetBoneCount() );
                ASSERT_TRUE( 0 == definition->FindBone( "Root" ) && 1 == definition->FindBone( "Arm" ) );
                ASSERT_TRUE( -1 == definition->GetBone( 0 ).parent && 0 == definition->GetBone( 1 ).parent );
                ASSERT_TRUE( Near( definition->GetBone( 1 ).bindLocal.position.x, 2.0f, 0.0001f ) );
                SMeshStatistics statistics;
                made->GetStatistics( statistics );
                ASSERT_TRUE( statistics.hasSkeleton && 2 == statistics.boneCount );

                // the weights of the vertices
                CStageBoneAssignments assignments;
                ASSERT_TRUE( made->ReadBoneAssignments( 0, assignments ) );
                ASSERT_FALSE( made->ReadBoneAssignments( 1, assignments ) );

                // the pose moves a vertex: before it the skinning matrices keep everything in place
                ASSERT_TRUE( made->BindPose( problem ) );
                GUCEF::vector< MATH::CTMatrix4D< Float32 > > matrices;
                ASSERT_TRUE( made->GetSkinningMatrices( matrices ) );
                ASSERT_TRUE( 2 == matrices.size() );
                MATH::CTVector3D< Float32 > moved = SkinPoint( matrices, MATH::CTVector3D< Float32 >( 2.0f, 1.0f, 0.0f ), 1, 0.75f, 0, 0.25f );
                ASSERT_TRUE( Near( moved.x, 2.0f, 0.0001f ) && Near( moved.y, 1.0f, 0.0001f ) );

                ANIMATION::CPose pose;
                pose.Reserve( 2 );
                definition->GetBindPose( pose );
                MATH::TFloat32Transform3D arm = pose.GetTransform( 1 );
                arm.position = MATH::TFloat32Transform3D::TPositionVector( 2.0f, 1.0f, 0.0f );
                pose.SetTransform( 1, arm );
                ASSERT_TRUE( made->ApplyPose( pose ) );
                ASSERT_TRUE( made->GetSkinningMatrices( matrices ) );
                moved = SkinPoint( matrices, MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f ), 1, 1.0f, 0, 0.0f );
                ASSERT_TRUE( Near( moved.x, 2.0f, 0.0001f ) && Near( moved.y, 1.0f, 0.0001f ) );
                moved = SkinPoint( matrices, MATH::CTVector3D< Float32 >( 2.0f, 1.0f, 0.0f ), 1, 0.75f, 0, 0.25f );
                ASSERT_TRUE( Near( moved.x, 2.0f, 0.0001f ) && Near( moved.y, 1.75f, 0.0001f ) );

                // the joints read back what the pose put there, in both posed spaces
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_POSED_LOCAL, transform ) );
                ASSERT_TRUE( Near( transform.position.y, 1.0f, 0.0001f ) && Near( transform.position.x, 2.0f, 0.0001f ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_POSED_MODEL, transform ) );
                ASSERT_TRUE( Near( transform.position.y, 1.0f, 0.0001f ) && Near( transform.position.x, 2.0f, 0.0001f ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_BIND_MODEL, transform ) );
                ASSERT_TRUE( Near( transform.position.y, 0.0f, 0.0001f ) && Near( transform.position.x, 2.0f, 0.0001f ) );
                ASSERT_FALSE( made->GetJointTransform( 2, STAGEJOINTSPACE_POSED_LOCAL, transform ) );

                // sockets: on the bones they follow the pose, off the bones they are on the model origin
                {
                    ANIMATION::CSocketSet sockets;
                    ANIMATION::CSocketSet::SSocket socket;
                    socket.name = "tip";
                    socket.bone = "Arm";
                    socket.offset.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.0f, 1.0f );
                    sockets.SetSocket( socket );
                    socket.name = "origin";
                    socket.bone.Clear();
                    socket.offset.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 0.5f, 0.0f );
                    sockets.SetSocket( socket );
                    CIStageSocketAttachment& attachment = made->GetSocketAttachment();
                    ASSERT_TRUE( !attachment.IsBound() && 0 == attachment.GetSocketCount() && !attachment.HasEffectTarget() );
                    ASSERT_TRUE( attachment.Bind( sockets, GUCEF_NULL, true, &pose ) );
                    ASSERT_TRUE( attachment.IsBound() && attachment.AreSocketsOnBones() && 2 == attachment.GetSocketCount() && 2 == attachment.GetResolvedSockets().size() );
                    const UInt32 tip = attachment.FindSocket( "tip" );
                    ASSERT_TRUE( tip < 2 && attachment.FindSocket( "none" ) >= attachment.GetSocketCount() );
                    MATH::CTVector3D< Float32 > place;
                    MATH::CTQuaternion< Float32 > turn;
                    ASSERT_TRUE( attachment.GetSocketWorldTransform( tip, place, turn ) );
                    ASSERT_TRUE( Near( place.x, 2.0f, 0.0001f ) && Near( place.y, 1.0f, 0.0001f ) && Near( place.z, 1.0f, 0.0001f ) );
                    ASSERT_FALSE( attachment.GetSocketWorldTransform( attachment.GetSocketCount(), place, turn ) );

                    ANIMATION::CPose raised( pose );
                    MATH::TFloat32Transform3D raisedArm = raised.GetTransform( 1 );
                    raisedArm.position = MATH::TFloat32Transform3D::TPositionVector( 2.0f, 4.0f, 0.0f );
                    raised.SetTransform( 1, raisedArm );
                    attachment.UpdatePose( raised );
                    ASSERT_TRUE( attachment.GetSocketWorldTransform( tip, place, turn ) && Near( place.y, 4.0f, 0.0001f ) && Near( place.z, 1.0f, 0.0001f ) );

                    attachment.UnbindBoneSockets();
                    ASSERT_FALSE( attachment.IsBound() || attachment.AreSocketsOnBones() );
                    ASSERT_TRUE( attachment.Bind( sockets, GUCEF_NULL, false, GUCEF_NULL ) && attachment.IsBound() && !attachment.AreSocketsOnBones() );
                    // of the sockets only the one on the model origin is there
                    const UInt32 origin = attachment.FindSocket( "origin" );
                    ASSERT_TRUE( 1 == attachment.GetSocketCount() && 0 == origin && attachment.FindSocket( "tip" ) >= attachment.GetSocketCount() );
                    ASSERT_TRUE( attachment.GetSocketWorldTransform( origin, place, turn ) && Near( place.y, 0.5f, 0.0001f ) );
                    attachment.UpdatePose( raised );
                    MATH::CTVector3D< Float32 > still;
                    ASSERT_TRUE( attachment.GetSocketWorldTransform( origin, still, turn ) );
                    ASSERT_TRUE( Near( place.x, still.x, 0.0001f ) && Near( place.y, still.y, 0.0001f ) && Near( place.z, still.z, 0.0001f ) );
                    attachment.Unbind();
                    ASSERT_FALSE( attachment.IsBound() );
                }

                // a joint set in the local space and in the model space comes back, and the root carries the arm along
                transform.position = MATH::TFloat32Transform3D::TPositionVector( 2.0f, 0.5f, 0.0f );
                transform.rotation = MATH::TFloat32Quaternion();
                transform.scale = MATH::TFloat32Vector3D( 1.0f, 1.0f, 1.0f );
                ASSERT_TRUE( made->SetJointTransform( 1, STAGEJOINTSPACE_POSED_LOCAL, transform ) );
                MATH::CTTransform3D< Float32 > readBack;
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_POSED_LOCAL, readBack ) );
                ASSERT_TRUE( Near( readBack.position.y, 0.5f, 0.0001f ) );
                transform.position = MATH::TFloat32Transform3D::TPositionVector( 0.0f, 3.0f, 0.0f );
                ASSERT_TRUE( made->SetJointTransform( 0, STAGEJOINTSPACE_POSED_MODEL, transform ) );
                ASSERT_TRUE( made->GetJointTransform( 0, STAGEJOINTSPACE_POSED_MODEL, readBack ) );
                ASSERT_TRUE( Near( readBack.position.y, 3.0f, 0.0001f ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_POSED_MODEL, readBack ) );
                ASSERT_TRUE( Near( readBack.position.x, 2.0f, 0.0001f ) && Near( readBack.position.y, 3.5f, 0.0001f ) );

                // a new rest pose of a joint: the joints read as it, the mesh keeps the shape it has at rest, and a pose moves it from there
                MATH::CTTransform3D< Float32 > rest;
                rest.position = MATH::TFloat32Transform3D::TPositionVector( 2.0f, 0.75f, 0.0f );
                ASSERT_TRUE( made->SetJointTransform( 1, STAGEJOINTSPACE_BIND_LOCAL, rest ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_BIND_LOCAL, readBack ) && Near( readBack.position.y, 0.75f, 0.0001f ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_POSED_LOCAL, readBack ) && Near( readBack.position.y, 0.75f, 0.0001f ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_BIND_MODEL, readBack ) && Near( readBack.position.y, 3.75f, 0.0001f ) );
                ASSERT_TRUE( made->GetSkinningMatrices( matrices ) );
                moved = SkinPoint( matrices, MATH::CTVector3D< Float32 >( 2.0f, 1.0f, 0.0f ), 1, 0.75f, 0, 0.25f );
                ASSERT_TRUE( Near( moved.x, 2.0f, 0.0001f ) && Near( moved.y, 1.0f, 0.0001f ) );
                rest.position.y = 1.75f;
                ASSERT_TRUE( made->SetJointTransform( 1, STAGEJOINTSPACE_POSED_LOCAL, rest ) );
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_BIND_LOCAL, readBack ) && Near( readBack.position.y, 0.75f, 0.0001f ) );
                ASSERT_TRUE( made->GetSkinningMatrices( matrices ) );
                moved = SkinPoint( matrices, MATH::CTVector3D< Float32 >( 2.0f, 0.0f, 0.0f ), 1, 1.0f, 0, 0.0f );
                ASSERT_TRUE( Near( moved.x, 2.0f, 0.0001f ) && Near( moved.y, 1.0f, 0.0001f ) );
                made->ResetJoints();
                ASSERT_TRUE( made->GetJointTransform( 1, STAGEJOINTSPACE_POSED_LOCAL, readBack ) && Near( readBack.position.y, 0.75f, 0.0001f ) );
                ASSERT_TRUE( made->GetSkinningMatrices( matrices ) );
                moved = SkinPoint( matrices, MATH::CTVector3D< Float32 >( 2.0f, 1.0f, 0.0f ), 1, 0.75f, 0, 0.25f );
                ASSERT_TRUE( Near( moved.x, 2.0f, 0.0001f ) && Near( moved.y, 1.0f, 0.0001f ) );

                // another model of the same mesh has the rest pose of the skeleton
                CIStageModel* twin = stage->CreateModel();
                ASSERT_TRUE( twin->Load( ModelTestGroup, "rigged.mesh", GUCEF_NULL, problem ) );
                ASSERT_TRUE( twin->GetJointTransform( 1, STAGEJOINTSPACE_BIND_LOCAL, readBack ) && Near( readBack.position.y, 0.0f, 0.0001f ) );
                stage->DestroyObject( twin );

                // the facts of the skeleton file, which leave the skeleton of the model alone
                CORE::CDataNode facts;
                ASSERT_TRUE( backend->DescribeSkeleton( ModelTestGroup, "rigged.skeleton", "Rig", facts, problem ) );
                const CORE::CDataNode* boneFacts = facts.FindChild( "Bones" );
                ASSERT_TRUE( "Skeleton" == facts.GetName() && "Rig" == facts.GetAttributeValue( "Name" ).AsString() && GUCEF_NULL != boneFacts );
                ASSERT_TRUE( "root" == boneFacts->GetAttributeValue( "Root" ).AsString() && "child of Root" == boneFacts->GetAttributeValue( "Arm" ).AsString() );
                ASSERT_TRUE( GUCEF_NULL != facts.FindChild( "Clips" ) && GUCEF_NULL != facts.FindChild( "Statistics" ) );
                CORE::CString::StringVector clipNames;
                GUCEF::vector< ANIMATION::TAnimationClipPtr > clips;
                ASSERT_TRUE( made->ImportClips( clips, clipNames, problem ) );

                ASSERT_TRUE( made->BindPose( problem ) );

                // joints posed by hand: binding the pose takes every joint over, a joint handed back is driven by the skeleton again
                made->SetJointPosedByHand( 0, true );
                ASSERT_TRUE( made->IsJointPosedByHand( 0 ) && made->IsJointPosedByHand( 1 ) );
                made->SetJointPosedByHand( 0, false );
                ASSERT_TRUE( !made->IsJointPosedByHand( 0 ) && made->IsJointPosedByHand( 1 ) );

                // the weight display: a stand-in with the blend indices and weights, the colours of the heat, and a way back
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* model = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* >( made );
                ASSERT_FALSE( model->GetWeightDisplay().IsAttached() );
                ASSERT_TRUE( model->EnsureWeightDisplay( problem ) );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextSkinWeightDisplay& display = model->GetWeightDisplay();
                ASSERT_TRUE( display.IsAttached() && 3 == display.GetVertexCount() );
                ASSERT_TRUE( 0 == display.GetBones( 0 )[ 0 ] && Near( display.GetWeights( 0 )[ 0 ], 1.0f, 0.0001f ) );
                ASSERT_TRUE( 1 == display.GetBones( 1 )[ 0 ] && Near( display.GetWeights( 1 )[ 0 ], 1.0f, 0.0001f ) );
                display.SetShownBones( CORE::CString::StringVector() );
                ASSERT_TRUE( display.Flush() >= 0 );
                UInt8 indices[ 4 ];
                Float32 weights[ 4 ];
                ASSERT_TRUE( display.ReadVertexBlend( 2, indices, weights ) );
                ASSERT_TRUE( Near( weights[ 0 ] + weights[ 1 ], 1.0f, 0.01f ) );
                UInt8 colour[ 4 ];
                ASSERT_TRUE( display.ReadVertexColour( 1, colour ) );
                ASSERT_FALSE( display.ReadVertexColour( 3, colour ) );
                model->DetachWeightDisplay();
                ASSERT_FALSE( model->GetWeightDisplay().IsAttached() );

                // unloading takes the skeleton instance and the definition away
                made->Unload();
                ASSERT_TRUE( !made->HasSkeleton() && made->GetSkeletonDefinition().IsNULL() );

                // the morph targets: their weights by name, a clip that drives them, and nothing left after the model goes
                CIStageMorphWeights& weightsOfMorph = made->GetMorphWeights();
                ASSERT_FALSE( weightsOfMorph.Attach() || weightsOfMorph.IsAttached() );
                ASSERT_TRUE( made->Load( ModelTestGroup, "morph.mesh", GUCEF_NULL, problem ) && !made->HasSkeleton() );
                ASSERT_TRUE( weightsOfMorph.Attach() && weightsOfMorph.IsAttached() && 2 == weightsOfMorph.GetWeightCount() );
                const Int32 raise = weightsOfMorph.FindWeight( "Raise" );
                const Int32 stretch = weightsOfMorph.FindWeight( "Stretch" );
                ASSERT_TRUE( raise >= 0 && stretch >= 0 && raise != stretch && -1 == weightsOfMorph.FindWeight( "Frown" ) );
                ASSERT_TRUE( "Raise" == weightsOfMorph.GetWeightName( (UInt32) raise ) );
                ASSERT_TRUE( weightsOfMorph.SetWeight( (UInt32) stretch, 0.25f ) && Near( weightsOfMorph.GetWeight( (UInt32) stretch ), 0.25f, 0.0001f ) );
                ASSERT_FALSE( weightsOfMorph.SetWeight( 2, 1.0f ) );
                CORE::CString::StringVector morphClips;
                GUCEF::vector< UInt32 > morphLengths;
                weightsOfMorph.GetPoseAnimations( morphClips, morphLengths );
                ASSERT_TRUE( 1 == morphClips.size() && "Lift" == morphClips[ 0 ] && 1 == morphLengths.size() && 1000 == morphLengths[ 0 ] );
                ASSERT_TRUE( weightsOfMorph.SampleMeshAnimation( "Lift", 0.5f ) && Near( weightsOfMorph.GetWeight( (UInt32) raise ), 0.5f, 0.0001f ) );
                ASSERT_TRUE( Near( weightsOfMorph.GetWeight( (UInt32) stretch ), 0.0f, 0.0001f ) );
                ASSERT_FALSE( weightsOfMorph.SampleMeshAnimation( "None", 0.5f ) );
                weightsOfMorph.Apply();
                weightsOfMorph.Detach();
                ASSERT_TRUE( !weightsOfMorph.IsAttached() && 0 == weightsOfMorph.GetWeightCount() );
                made->Unload();
                stage->DestroyObject( made );
                backend->DestroyStage( stage );
            }
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** The number of pixels that are not the background of the stage and their mean row; the colour tolerance is 8 */
static UInt32
CountShownPixels( const IMAGE::TPixelMapPtr& pixels, Float32& meanRow )
{GUCEF_TRACE;

    UInt32 count = 0;
    Float64 rows = 0.0;
    meanRow = 0.0f;
    if ( pixels.IsNULL() )
        return 0;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() );
    for ( UInt32 y=0; y<pixels->GetHeightInPixels(); ++y )
    {
        for ( UInt32 x=0; x<pixels->GetWidthInPixels(); ++x )
        {
            const UInt8* pixel = data + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
            if ( abs( (Int32) pixel[ 0 ] - 51 ) > 8 || abs( (Int32) pixel[ 1 ] - 102 ) > 8 || abs( (Int32) pixel[ 2 ] - 153 ) > 8 )
            {
                ++count;
                rows += y;
            }
        }
    }
    if ( count > 0 )
        meanRow = (Float32) ( rows / count );
    return count;
}

/*-------------------------------------------------------------------------*/

/** A skinned mesh on a real window: a pose that moves the drawn triangle, and the weight display that draws a stand-in with vertex colours */
static void
TestSkinnedModelOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage models on a " ) + rendererName + " window: a skinned mesh is drawn, a pose moves what is drawn, the weight display draws the stand-in in place of the mesh and gives the mesh back, a morph weight moves what is drawn";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteRiggedTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CRenderSystems systems;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, skipReason ) )
                skipped = true;
            GUI::TWindowContextPtr window;
            if ( !skipped )
            {
                window = MakeRenderWindow( rendererName, mode );
                if ( window.IsNULL() )
                {
                    skipped = true;
                    skipReason = "the window cannot be made on this system";
                }
            }
            if ( !skipped )
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                ASSERT_TRUE( backend->GetResourceLocations().AddLocation( ModelTestGroup, ResourceTestMount, true ) );
                ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) );
                {
                    CIWorkbenchStage* madeStage = backend->CreateStage( "SkinRenderTest" );
                    ASSERT_TRUE( GUCEF_NULL != madeStage );
                    CIWorkbenchStage& stage = *madeStage;
                    CStageRenderCallback capture( stage );
                    ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                    stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                    stage.SetGridVisible( false );
                    stage.SetAxesVisible( false );
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                    ASSERT_TRUE( GUCEF_NULL != ogreStage->GetCamera() );
                    ogreStage->GetCamera()->getParentSceneNode()->setPosition( 1.0f, 0.5f, 10.0f );
                    ogreStage->GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                    CIStageModel* model = stage.CreateModel();
                    ASSERT_TRUE( GUCEF_NULL != model );
                    CORE::CString problem;
                    ASSERT_TRUE( model->Load( ModelTestGroup, "rigged.mesh", GUCEF_NULL, problem ) && model->HasSkeleton() );

                    // the triangle in its bind pose
                    IMAGE::TPixelMapPtr pixels;
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    Float32 bindRow = 0.0f, posedRow = 0.0f, displayRow = 0.0f;
                    const UInt32 bindCount = CountShownPixels( pixels, bindRow );
                    ASSERT_TRUE( bindCount > 50 );

                    // the arm moves up by two: the far end of the triangle goes with it and the picture moves up
                    ASSERT_TRUE( model->BindPose( problem ) );
                    ANIMATION::TSkeletonDefinitionPtr definition = model->GetSkeletonDefinition();
                    ASSERT_FALSE( definition.IsNULL() );
                    ANIMATION::CPose pose;
                    pose.Reserve( 2 );
                    definition->GetBindPose( pose );
                    MATH::TFloat32Transform3D arm = pose.GetTransform( 1 );
                    arm.position = MATH::TFloat32Transform3D::TPositionVector( 2.0f, 2.0f, 0.0f );
                    pose.SetTransform( 1, arm );
                    ASSERT_TRUE( model->ApplyPose( pose ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    const UInt32 posedCount = CountShownPixels( pixels, posedRow );
                    ASSERT_TRUE( posedCount > 50 && posedRow < bindRow - 3.0f );

                    // the weight display draws a stand-in with the same pose, the mesh itself is hidden
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* ogreModel = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* >( model );
                    ASSERT_TRUE( ogreModel->EnsureWeightDisplay( problem ) );
                    ogreModel->GetWeightDisplay().Flush();
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    const UInt32 displayCount = CountShownPixels( pixels, displayRow );
                    ASSERT_TRUE( displayCount > 50 && Near( displayRow, posedRow, 3.0f ) );
                    ASSERT_FALSE( PixelIs( pixels, 0, 0, 0, 0, 0, 0 ) );
                    bool anyPureRed = false;
                    for ( UInt32 y=0; y<128 && !anyPureRed; ++y )
                        for ( UInt32 x=0; x<128 && !anyPureRed; ++x )
                        {
                            const UInt8* pixel = static_cast< const UInt8* >( pixels->GetDataPtr() ) + ( (size_t) y * 128 + x ) * 4;
                            anyPureRed = pixel[ 0 ] > 250 && pixel[ 1 ] < 5 && pixel[ 2 ] < 5;
                        }
                    ASSERT_FALSE( anyPureRed );

                    // the mesh comes back where the stand-in was
                    ogreModel->DetachWeightDisplay();
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( CountShownPixels( pixels, displayRow ) > 50 && Near( displayRow, posedRow, 1.0f ) );

                    // a morph target that raises the triangle by two moves what is drawn, half its weight by half
                    ASSERT_TRUE( model->Load( ModelTestGroup, "morph.mesh", GUCEF_NULL, problem ) );
                    ASSERT_TRUE( model->GetMorphWeights().Attach() );
                    const Int32 raise = model->GetMorphWeights().FindWeight( "Raise" );
                    ASSERT_TRUE( raise >= 0 );
                    Float32 rows[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    for ( UInt32 w=0; w<3; ++w )
                    {
                        ASSERT_TRUE( model->GetMorphWeights().SetWeight( (UInt32) raise, 0.5f * (Float32) w ) );
                        model->GetMorphWeights().Apply();
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) && CountShownPixels( pixels, rows[ w ] ) > 50 );
                    }
                    ASSERT_TRUE( rows[ 1 ] < rows[ 0 ] - 3.0f && rows[ 2 ] < rows[ 1 ] - 3.0f && Near( rows[ 0 ] - rows[ 1 ], rows[ 1 ] - rows[ 2 ], 1.5f ) );
                    backend->DestroyStage( madeStage );
                }
            }
            if ( !window.IsNULL() )
                DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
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

/** A triangle on two nodes, of which the second is moved by 2 along X and is twice the size */
const char* const BuiltTestGltf =
    "{ \"asset\" : { \"version\" : \"2.0\" }, \"scene\" : 0, \"scenes\" : [ { \"nodes\" : [ 0, 1 ] } ],\n"
    "  \"nodes\" : [ { \"name\" : \"Near\", \"mesh\" : 0 }, { \"name\" : \"Far\", \"mesh\" : 0, \"translation\" : [ 2.0, 0.0, 0.0 ], \"scale\" : [ 2.0, 2.0, 2.0 ] } ],\n"
    "  \"materials\" : [ { \"name\" : \"Paint\", \"pbrMetallicRoughness\" : { \"baseColorFactor\" : [ 1.0, 0.0, 0.0, 1.0 ], \"metallicFactor\" : 0.0 } } ],\n"
    "  \"meshes\" : [ { \"name\" : \"Triangle\", \"primitives\" : [ { \"attributes\" : { \"POSITION\" : 1 }, \"indices\" : 0, \"material\" : 0 } ] } ],\n"
    "  \"buffers\" : [ { \"uri\" : \"data:application/octet-stream;base64,AAABAAIAAAAAAAAAAAAAAAAAAAAAAIA/AAAAAAAAAAAAAAAAAACAPwAAAAA=\", \"byteLength\" : 44 } ],\n"
    "  \"bufferViews\" : [ { \"buffer\" : 0, \"byteOffset\" : 0, \"byteLength\" : 6, \"target\" : 34963 }, { \"buffer\" : 0, \"byteOffset\" : 8, \"byteLength\" : 36, \"target\" : 34962 } ],\n"
    "  \"accessors\" : [ { \"bufferView\" : 0, \"componentType\" : 5123, \"count\" : 3, \"type\" : \"SCALAR\", \"max\" : [ 2 ], \"min\" : [ 0 ] },\n"
    "                  { \"bufferView\" : 1, \"componentType\" : 5126, \"count\" : 3, \"type\" : \"VEC3\", \"max\" : [ 1.0, 1.0, 0.0 ], \"min\" : [ 0.0, 0.0, 0.0 ] } ] }\n";

/** A triangle with a green picture that is inside the file, and a level of detail of a tenth of its size */
const char* const BuiltTestTexturedGltf =
    "{ \"asset\" : { \"version\" : \"2.0\" }, \"scene\" : 0, \"scenes\" : [ { \"nodes\" : [ 0 ] } ], \"extensionsUsed\" : [ \"MSFT_lod\" ],\n"
    "  \"nodes\" : [ { \"name\" : \"Near\", \"mesh\" : 0, \"extensions\" : { \"MSFT_lod\" : { \"ids\" : [ 1 ] } }, \"extras\" : { \"MSFT_screencoverage\" : [ 0.5, 0.01 ] } },\n"
    "              { \"name\" : \"Far\", \"mesh\" : 0, \"scale\" : [ 0.1, 0.1, 0.1 ] } ],\n"
    "  \"images\" : [ { \"name\" : \"leaf\", \"mimeType\" : \"image/png\", \"uri\" : \"data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAgAAAAICAIAAABLbSncAAAAEElEQVR42mNg+M+AHQ0tCQDpMD/BHYHcAQAAAABJRU5ErkJggg==\" } ],\n"
    "  \"textures\" : [ { \"source\" : 0 } ],\n"
    "  \"materials\" : [ { \"name\" : \"Leaf\", \"pbrMetallicRoughness\" : { \"baseColorTexture\" : { \"index\" : 0 }, \"metallicFactor\" : 0.0 } } ],\n"
    "  \"meshes\" : [ { \"name\" : \"Triangle\", \"primitives\" : [ { \"attributes\" : { \"POSITION\" : 1, \"TEXCOORD_0\" : 2 }, \"indices\" : 0, \"material\" : 0 } ] } ],\n"
    "  \"buffers\" : [ { \"uri\" : \"data:application/octet-stream;base64,AAABAAIAAAAAAAAAAAAAAAAAAAAAAIA/AAAAAAAAAAAAAAAAAACAPwAAAAAAAAA/AAAAPwAAAD8AAAA/AAAAPwAAAD8=\", \"byteLength\" : 68 } ],\n"
    "  \"bufferViews\" : [ { \"buffer\" : 0, \"byteOffset\" : 0, \"byteLength\" : 6, \"target\" : 34963 }, { \"buffer\" : 0, \"byteOffset\" : 8, \"byteLength\" : 36, \"target\" : 34962 },\n"
    "                    { \"buffer\" : 0, \"byteOffset\" : 44, \"byteLength\" : 24, \"target\" : 34962 } ],\n"
    "  \"accessors\" : [ { \"bufferView\" : 0, \"componentType\" : 5123, \"count\" : 3, \"type\" : \"SCALAR\", \"max\" : [ 2 ], \"min\" : [ 0 ] },\n"
    "                  { \"bufferView\" : 1, \"componentType\" : 5126, \"count\" : 3, \"type\" : \"VEC3\", \"max\" : [ 1.0, 1.0, 0.0 ], \"min\" : [ 0.0, 0.0, 0.0 ] },\n"
    "                  { \"bufferView\" : 2, \"componentType\" : 5126, \"count\" : 3, \"type\" : \"VEC2\" } ] }\n";

/** Whether green is the strongest colour of the pixel by far */
bool
IsGreener( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{GUCEF_TRACE;

    UInt8 rgb[ 3 ] = { 0, 0, 0 };
    return ReadRgb( pixels, x, y, rgb ) && rgb[ 1 ] > 60 && rgb[ 1 ] > 2 * rgb[ 0 ] && rgb[ 1 ] > 2 * rgb[ 2 ];
}

/** Whether red is the strongest colour of the pixel by far */
bool
IsRedder( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y )
{GUCEF_TRACE;

    UInt8 rgb[ 3 ] = { 0, 0, 0 };
    return ReadRgb( pixels, x, y, rgb ) && rgb[ 0 ] > 60 && rgb[ 0 ] > 2 * rgb[ 1 ] && rgb[ 0 ] > 2 * rgb[ 2 ];
}

}

/*-------------------------------------------------------------------------*/

/** The model of a v2 mesh file on a real window: what the sub meshes draw, hidden, swapped and as wireframe, and a contact sheet of it */
static void
TestModelsOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage models on a " ) + rendererName + " window: the sub meshes of a v2 mesh are drawn in the colours of their datablocks, a hidden one is not drawn, a swap changes the colour, wireframe leaves the inside of a face empty, a model that the cooker builds in memory is drawn with the picture inside its file and has its level of detail, and a contact sheet of the mesh shows it";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteModelTestFiles( dir ) && WriteResourceTestText( dir + "/pair.gltf", BuiltTestGltf ) && WriteResourceTestText( dir + "/leaf.gltf", BuiltTestTexturedGltf ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CRenderSystems systems;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, skipReason ) )
                skipped = true;
            GUI::TWindowContextPtr window;
            if ( !skipped )
            {
                window = MakeRenderWindow( rendererName, mode );
                if ( window.IsNULL() )
                {
                    skipped = true;
                    skipReason = "the window cannot be made on this system";
                }
            }
            if ( !skipped )
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                ASSERT_TRUE( backend->GetResourceLocations().AddLocation( ModelTestGroup, ResourceTestMount, true ) );
                ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) && MakeUnlitColour( ModelTestGreen, "0 1 0 1" ) );
                {
                    CIWorkbenchStage* madeStage = backend->CreateStage( "ModelTest" );
                    ASSERT_TRUE( GUCEF_NULL != madeStage );
                    CIWorkbenchStage& stage = *madeStage;
                    CStageRenderCallback capture( stage );
                    ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                    stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                    stage.SetGridVisible( false );
                    stage.SetAxesVisible( false );
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                    ASSERT_TRUE( GUCEF_NULL != ogreStage->GetCamera() );
                    ogreStage->GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
                    ogreStage->GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                    CIStageModel* model = stage.CreateModel();
                    ASSERT_TRUE( GUCEF_NULL != model );
                    CORE::CString problem;
                    ASSERT_TRUE( model->Load( ModelTestGroup, "two.mesh", GUCEF_NULL, problem ) );

                    // the quad is in the middle of the picture, the triangle at the lower right of it
                    IMAGE::TPixelMapPtr pixels;
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 255, 0, 0, 3 ) && PixelIs( pixels, 86, 75, 0, 255, 0, 3 ) && PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );

                    // a hidden sub mesh is not drawn
                    model->SetSubMeshVisible( 0, false );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) && PixelIs( pixels, 86, 75, 0, 255, 0, 3 ) );
                    model->SetSubMeshVisible( 0, true );

                    // a swap
                    ASSERT_TRUE( model->SetSubMeshMaterial( 0, ModelTestGreen, ModelTestGroup ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 0, 255, 0, 3 ) );

                    // wireframe: the inside of a face is the background, the shaded mode brings the colour back
                    ASSERT_TRUE( model->SetDisplayMode( STAGEDISPLAYMODE_WIREFRAME, problem ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 72, 69, 51, 102, 153, 3 ) );
                    ASSERT_TRUE( model->SetDisplayMode( STAGEDISPLAYMODE_SHADED, problem ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 72, 69, 0, 255, 0, 3 ) );

                    stage.DestroyObject( model );

                    // a source model that the cooker builds in memory: both of its triangles are drawn in the red of its material
                    // the importer reads the extensions of the source (its levels of detail) with the JSON codec
                    ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-json", "dstorepluginJSONPARSER", "GucefDataStoreCodecPlugin" ) );
                    ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-image", "imgpluginFreeImage", "GucefStandardCodecPlugin" ) );
                    ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-gltf", "assetpluginGLTF", "GucefGenericPlugin" ) && LoadPlugin( "ogrenextstagetest-cooker", "assetcookerOGRENEXT", "GucefGenericPlugin" ) );
                    {
                        CStageLightRig rig;
                        ASSERT_TRUE( CStageLightRig::MakeSeeded( 0, rig ) );
                        stage.SetLightRig( rig );
                        CModelView view( stage );
                        ASSERT_TRUE( CAssetCapture::LoadModelSource( view, *backend, ResourceTestMount + "/pair.gltf", ModelTestGroup, "pair.gltf", problem ) );
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( IsRedder( pixels, 68, 60 ) && IsRedder( pixels, 104, 55 ) && PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );
                        view.Unload();
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 68, 60, 51, 102, 153, 3 ) );

                        // the picture inside the file is on it, and its level of detail is in the mesh; opened twice, nothing stays
                        for ( UInt32 round=0; round<2; ++round )
                        {
                            const Ogre::TextureGpuManager* textures = Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager();
                            const size_t textureCount = textures->getEntries().size();
                            ASSERT_TRUE( CAssetCapture::LoadModelSource( view, *backend, ResourceTestMount + "/leaf.gltf", ModelTestGroup, "leaf.gltf", problem ) );
                            ASSERT_TRUE( textures->getEntries().size() == textureCount + 1 );
                            ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                            ASSERT_TRUE( IsGreener( pixels, 68, 60 ) );
                            ASSERT_TRUE( 2 == view.GetStageModel().GetLodLevelCount() );
                            view.GetStageModel().SetForcedLod( 1 );
                            ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                            ASSERT_TRUE( PixelIs( pixels, 68, 60, 51, 102, 153, 3 ) && IsGreener( pixels, 64, 63 ) );
                            view.Unload();
                            ASSERT_TRUE( textures->getEntries().size() == textureCount );
                        }
                    }
                    UnloadPlugin( "ogrenextstagetest-cooker" );
                    UnloadPlugin( "ogrenextstagetest-gltf" );
                    UnloadPlugin( "ogrenextstagetest-image" );
                    UnloadPlugin( "ogrenextstagetest-json" );
                    backend->DestroyStage( madeStage );
                }

                // the contact sheet of the mesh: the model is in the middle of its tiles
                {
                    CAssetCapture sheetCapture( window, *backend );
                    ASSERT_TRUE( sheetCapture.Initialize( 96 ) );
                    IMAGE::TPixelMapPtr sheet;
                    ASSERT_TRUE( sheetCapture.CaptureMeshSheet( ModelTestGroup, "two.mesh", sheet ) );
                    const UInt32 sheetSize = CAssetCapture::GetSheetSize( 96 );
                    ASSERT_TRUE( !sheet.IsNULL() && sheetSize == sheet->GetWidthInPixels() && sheetSize == sheet->GetHeightInPixels() );
                    UInt32 x = 0, y = 0;
                    CAssetCapture::GetTileOrigin( 96, 0, x, y );
                    UInt8 sheetRed = 0, sheetGreen = 0, sheetBlue = 0;
                    CAssetCapture::GetSheetColour( sheetRed, sheetGreen, sheetBlue );
                    ASSERT_TRUE( PixelIs( sheet, 0, 0, sheetRed, sheetGreen, sheetBlue, 2 ) );
                    ASSERT_TRUE( PixelIs( sheet, (Int32) x + 48, (Int32) y + 48, 255, 0, 0, 8 ) );
                    sheetCapture.Shutdown();
                }
            }
            if ( !window.IsNULL() )
                DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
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

/** How many pixels of the picture are of the colour, within the tolerance of every channel */
UInt32
CountPixels( const IMAGE::TPixelMapPtr& pixels, UInt8 r, UInt8 g, UInt8 b, Int32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() )
        return 0;
    UInt32 count = 0;
    const UInt8* data = static_cast< const UInt8* >( pixels->GetDataPtr() );
    const size_t total = (size_t) pixels->GetWidthInPixels() * pixels->GetHeightInPixels();
    for ( size_t i=0; i<total; ++i )
    {
        if ( abs( (Int32) data[ i * 4 ] - r ) <= tolerance && abs( (Int32) data[ i * 4 + 1 ] - g ) <= tolerance && abs( (Int32) data[ i * 4 + 2 ] - b ) <= tolerance )
            ++count;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** Puts the camera above the grid and looks down at it at 45 degrees */
void
LookDownAtTheGrid( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage )
{GUCEF_TRACE;

    Ogre::SceneNode* node = stage.GetCamera()->getParentSceneNode();
    node->setPosition( 0.0f, 6.0f, 6.0f );
    node->setOrientation( Ogre::Quaternion( Ogre::Degree( -45.0f ), Ogre::Vector3::UNIT_X ) );
}

/*-------------------------------------------------------------------------*/

static void
TestLineSetsNeedAnInitialisedStage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage line sets and overlays: a stage that is not initialised makes no line set and no debug overlay, clearing the sets and giving back what was never made do no harm" )
    try
    {
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        {
            CIWorkbenchStage* stage = backend->CreateStage( "NoLines" );
            ASSERT_TRUE( GUCEF_NULL != stage );
            ASSERT_FALSE( stage->IsInitialized() );
            ASSERT_TRUE( GUCEF_NULL == stage->GetLineSet( "Normals" ) );
            ASSERT_TRUE( GUCEF_NULL == stage->CreateDebugOverlay( "Tool", true ) );
            stage->ClearLineSets();
            stage->DestroyDebugOverlay( GUCEF_NULL );
            backend->DestroyStage( stage );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestLineSetsOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage line sets on a " ) + rendererName + " window: lines are drawn in their vertex colours, the same number of vertices reuses the buffers, a hidden set and a cleared set draw nothing, and the grid and the axes are drawn, follow their switches and are left out of a view that hides them";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        {
            CRenderSystems systems;
            CORE::CString reason;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, reason ) )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            GUI::TWindowContextPtr window = MakeRenderWindow( rendererName, mode );
            if ( window.IsNULL() )
                GUCEF_TESTFW_SKIP( "the window cannot be made on this system" );
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                CIWorkbenchStage* madeStage = backend->CreateStage( "LineTest" );
                ASSERT_TRUE( GUCEF_NULL != madeStage );
                CIWorkbenchStage& stage = *madeStage;
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                CStageRenderCallback capture( stage );
                ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                ASSERT_TRUE( GUCEF_NULL != ogreStage->GetGridLineSet() && GUCEF_NULL != ogreStage->GetAxesLineSet() );
                ASSERT_TRUE( stage.IsGridVisible() && stage.IsAxesVisible() );

                // lines of the content: a green one up and a red one across, 4 units long, seen from the front
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                ogreStage->GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
                ogreStage->GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                CIStageLineSet* lines = stage.GetLineSet( "TestLines" );
                ASSERT_TRUE( GUCEF_NULL != lines );
                ASSERT_TRUE( lines == stage.GetLineSet( "TestLines" ) );
                ASSERT_TRUE( lines != stage.GetLineSet( "OtherLines" ) );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageLineSet* ogreLines = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageLineSet* >( lines );
                ASSERT_TRUE( STAGEVISIBILITY_OVERLAY == ogreLines->GetVisibilityKind() );
                ASSERT_TRUE( STAGEVISIBILITY_BOUNDS == static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageLineSet* >( stage.GetLineSet( "Bounds" ) )->GetVisibilityKind() );

                TStageLineVertexVector vertices;
                CStageLineBuilder::AddLine( vertices, 0.0f, -2.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 1.0f, 0.0f );
                CStageLineBuilder::AddLine( vertices, -2.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f );
                lines->SetLines( vertices );
                ASSERT_TRUE( 4 == ogreLines->GetVertexCount() );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 0, 255, 0, 3 ) >= 20 && CountPixels( pixels, 255, 0, 0, 3 ) >= 20 );
                ASSERT_TRUE( PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );
                const UInt32 buffersAfterFirst = ogreLines->GetBufferCreationCount();
                ASSERT_TRUE( buffersAfterFirst >= 1 );

                // the same number of vertices in another colour: nothing is made again
                vertices.clear();
                CStageLineBuilder::AddLine( vertices, 0.0f, -2.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 0.0f, 1.0f );
                CStageLineBuilder::AddLine( vertices, -2.0f, 0.0f, 0.0f, 2.0f, 0.0f, 0.0f, 1.0f, 1.0f, 0.0f );
                lines->SetLines( vertices );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( buffersAfterFirst == ogreLines->GetBufferCreationCount() );
                ASSERT_TRUE( CountPixels( pixels, 0, 0, 255, 3 ) >= 20 && CountPixels( pixels, 255, 255, 0, 3 ) >= 20 );
                ASSERT_TRUE( 0 == CountPixels( pixels, 0, 255, 0, 3 ) && 0 == CountPixels( pixels, 255, 0, 0, 3 ) );

                // another number of vertices
                CStageLineBuilder::AddLine( vertices, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 1.0f );
                lines->SetLines( vertices );
                ASSERT_TRUE( 6 == ogreLines->GetVertexCount() && buffersAfterFirst < ogreLines->GetBufferCreationCount() );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 255, 255, 255, 3 ) >= 10 );

                // hidden, shown, cleared
                lines->SetVisible( false );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( 0 == CountPixels( pixels, 0, 0, 255, 3 ) );
                lines->SetVisible( true );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 0, 0, 255, 3 ) >= 20 );
                stage.ClearLineSets();
                ASSERT_TRUE( 0 == ogreLines->GetVertexCount() );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( 0 == CountPixels( pixels, 0, 0, 255, 3 ) && 0 == CountPixels( pixels, 255, 255, 0, 3 ) );

                // a set of the bounds kind is left out by a view that hides the bounds, one of the overlay kind is not
                CIStageLineSet* bounds = stage.GetLineSet( "Bounds" );
                ASSERT_TRUE( GUCEF_NULL != bounds );
                bounds->SetLines( vertices );
                lines->SetLines( vertices );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 0, 0, 255, 3 ) >= 20 );
                ASSERT_TRUE( stage.SetViewDisplay( 0, true, true, false ) );
                bounds->SetLines( vertices );
                lines->Clear();
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( 0 == CountPixels( pixels, 0, 0, 255, 3 ) );
                ASSERT_TRUE( stage.SetViewDisplay( 0, true, true, true ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 0, 0, 255, 3 ) >= 20 );
                bounds->Clear();

                // the grid and the axes, seen from above: the axis of x is red, the lines of the grid are grey
                LookDownAtTheGrid( *ogreStage );
                stage.SetGridVisible( true );
                stage.SetAxesVisible( true );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 191, 51, 51, 3 ) >= 10 && CountPixels( pixels, 77, 77, 77, 3 ) >= 20 );
                ASSERT_TRUE( CountPixels( pixels, 64, 204, 64, 3 ) >= 3 );

                stage.SetGridVisible( false );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 191, 51, 51, 3 ) >= 10 && 0 == CountPixels( pixels, 77, 77, 77, 3 ) );
                stage.SetGridVisible( true );
                stage.SetAxesVisible( false );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( 0 == CountPixels( pixels, 191, 51, 51, 3 ) && CountPixels( pixels, 77, 77, 77, 3 ) >= 20 );
                stage.SetAxesVisible( true );

                // the view that hides the grid and the axes shows neither, and shows them again
                ASSERT_TRUE( stage.SetViewDisplay( 0, false, false, true ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( 0 == CountPixels( pixels, 191, 51, 51, 3 ) && 0 == CountPixels( pixels, 77, 77, 77, 3 ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) );
                ASSERT_TRUE( stage.SetViewDisplay( 0, true, true, true ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 191, 51, 51, 3 ) >= 10 && CountPixels( pixels, 77, 77, 77, 3 ) >= 20 );

                // a wider grid unit draws further out: the lines of the grid are further apart
                const UInt32 cellsBefore = CountPixels( pixels, 77, 77, 77, 3 );
                stage.SetGridUnit( 0.5f );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( CountPixels( pixels, 77, 77, 77, 3 ) != cellsBefore && CountPixels( pixels, 77, 77, 77, 3 ) > 0 );

                backend->DestroyStage( madeStage );
            }
            DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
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
TestDebugOverlaysOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage debug overlays on a " ) + rendererName + " window: a list is drawn in its colours with alpha, a second render of a list that fits makes no buffers, a hidden or cleared overlay draws nothing, a view that hides the kind of the overlay leaves it out, and the overlay of the content space follows the content";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        {
            CRenderSystems systems;
            CORE::CString reason;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, reason ) )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            GUI::TWindowContextPtr window = MakeRenderWindow( rendererName, mode );
            if ( window.IsNULL() )
                GUCEF_TESTFW_SKIP( "the window cannot be made on this system" );
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                CIWorkbenchStage* madeStage = backend->CreateStage( "OverlayTest" );
                ASSERT_TRUE( GUCEF_NULL != madeStage );
                CIWorkbenchStage& stage = *madeStage;
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                CStageRenderCallback capture( stage );
                ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                ogreStage->GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
                ogreStage->GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                CIStageDebugOverlay* overlay = stage.CreateDebugOverlay( "Tool", true );
                ASSERT_TRUE( GUCEF_NULL != overlay );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageDebugOverlay* ogreOverlay = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageDebugOverlay* >( overlay );
                ASSERT_TRUE( ogreOverlay->IsInitialized() );

                // an opaque orange triangle across the middle and a green segment above it, both in layer 0
                GEOMETRY::CDebugDrawList list;
                list.AddTriangle( GEOMETRY::CDebugDrawList::TPoint( -2.0f, -2.0f, 0.0f ), GEOMETRY::CDebugDrawList::TPoint( 2.0f, -2.0f, 0.0f ),
                                  GEOMETRY::CDebugDrawList::TPoint( 0.0f, 2.0f, 0.0f ), 0xFF8000FF, 0, GEOMETRY::CDebugDrawList::DRAWFLAG_NONE );
                list.AddSegment( GEOMETRY::CDebugDrawList::TPoint( -3.0f, 2.5f, 0.0f ), GEOMETRY::CDebugDrawList::TPoint( 3.0f, 2.5f, 0.0f ),
                                 0x00FF00FF, 0, GEOMETRY::CDebugDrawList::DRAWFLAG_NONE );
                ASSERT_TRUE( overlay->Render( list ) );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 255, 128, 0, 4 ) && PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );
                ASSERT_TRUE( CountPixels( pixels, 0, 255, 0, 3 ) >= 20 );

                // the same list again, in another frame: nothing is allocated
                const UInt32 buffers = ogreOverlay->GetRenderer().GetBufferCreationCount();
                ASSERT_TRUE( buffers > 0 );
                ASSERT_TRUE( overlay->Render( list ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( buffers == ogreOverlay->GetRenderer().GetBufferCreationCount() );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 255, 128, 0, 4 ) );

                // hidden and shown
                overlay->SetVisible( false );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 51, 102, 153, 3 ) );
                overlay->SetVisible( true );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 255, 128, 0, 4 ) );

                // the kind of the bounds is left out by a view that hides the bounds
                overlay->SetVisibilityKind( STAGEVISIBILITY_BOUNDS );
                ASSERT_TRUE( stage.SetViewDisplay( 0, true, true, false ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 51, 102, 153, 3 ) );
                ASSERT_TRUE( stage.SetViewDisplay( 0, true, true, true ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 255, 128, 0, 4 ) );

                // the overlay of the content space moves with the content
                const Float32 rotation[ 3 ] = { 0.0f, 0.0f, 0.0f };
                const Float32 offset[ 3 ] = { 3.0f, 0.0f, 0.0f };
                const Float32 pivot[ 3 ] = { 0.0f, 0.0f, 0.0f };
                stage.SetContentTransform( rotation, offset, 1.0f, pivot );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 51, 102, 153, 3 ) && PixelIs( pixels, 90, 80, 255, 128, 0, 4 ) );
                stage.ResetContentTransform();

                // cleared
                overlay->Clear();
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 51, 102, 153, 3 ) );

                // an overlay in the world and the one of the content are two overlays; both go back to the stage
                CIStageDebugOverlay* worldOverlay = stage.CreateDebugOverlay( "World", false );
                ASSERT_TRUE( GUCEF_NULL != worldOverlay && worldOverlay != overlay );
                stage.DestroyDebugOverlay( overlay );
                ASSERT_TRUE( worldOverlay->Render( list ) );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 255, 128, 0, 4 ) );
                stage.DestroyDebugOverlay( worldOverlay );
                ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 64, 80, 51, 102, 153, 3 ) );

                // an overlay that the stage still holds when it goes is taken out with it
                ASSERT_TRUE( GUCEF_NULL != stage.CreateDebugOverlay( "Left", true ) );
                ASSERT_TRUE( GUCEF_NULL != stage.GetLineSet( "Left" ) );
                backend->DestroyStage( madeStage );
            }
            DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        throw;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

}


/*-------------------------------------------------------------------------*/

namespace {

const CORE::CString PreviewTestGroup = "ogrenextstagepreview";
const CORE::CString SceneTestGroup = "ogrenextstagescene";
const CORE::CString SecondSceneTestGroup = "ogrenextstagescenesecond";

/** Two physically based datablocks: one with the metallic workflow, one with the default one */
const char* const PreviewTestScript =
    "{ \"pbs\" : {\n"
    "  \"StagePreviewA\" : { \"workflow\" : \"metallic\", \"diffuse\" : { \"value\" : [ 1.0, 0.0, 0.0 ] }, \"roughness\" : { \"value\" : 0.3 }, \"metalness\" : { \"value\" : 0.6 } },\n"
    "  \"StagePreviewB\" : { \"diffuse\" : { \"value\" : [ 0.0, 0.0, 1.0 ] }, \"roughness\" : { \"value\" : 0.7 } } } }\n";

/** A scene of three nodes (a crate with the test mesh at x 3 at twice the size and a lamp node below it) and a point light */
const char* const SceneTestJson =
    "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
    "  \"scene_nodes\" : [\n"
    "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"SceneRoot\", \"parent_id\" : 0 } },\n"
    "    { \"node\" : { \"name\" : \"Crate\", \"parent_id\" : 0, \"position\" : [ 3.0, 0.0, 0.0 ], \"scale\" : [ 2.0, 2.0, 2.0 ] } },\n"
    "    { \"node\" : { \"name\" : \"Lamp\", \"parent_id\" : 1, \"position\" : [ 0.0, 5.0, 0.0 ] } } ],\n"
    "  \"items\" : [ { \"mesh\" : \"two.mesh\", \"movable_object\" : { \"name\" : \"CrateItem\", \"parent_node_id\" : 1 } } ],\n"
    "  \"lights\" : [ { \"type\" : \"point\", \"diffuse\" : [ 1.0, 0.5, 0.25, 1.0 ], \"attenuation\" : [ 10.0, 1.0, 0.0, 0.0 ],\n"
    "                 \"movable_object\" : { \"name\" : \"LampLight\", \"parent_node_id\" : 2 } } ] }\n";

/** A scene of one node with the test mesh in the middle at its own size */
const char* const SecondSceneTestJson =
    "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
    "  \"scene_nodes\" : [\n"
    "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"OtherRoot\", \"parent_id\" : 0 } },\n"
    "    { \"node\" : { \"name\" : \"Box\", \"parent_id\" : 0 } } ],\n"
    "  \"items\" : [ { \"mesh\" : \"two.mesh\", \"movable_object\" : { \"name\" : \"BoxItem\", \"parent_node_id\" : 1 } } ] }\n";

/* the same box in the static part of the scene */
const char* const StaticSceneTestJson =
    "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
    "  \"scene_nodes\" : [\n"
    "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"StaticRoot\", \"parent_id\" : 0, \"is_static\" : true } },\n"
    "    { \"node\" : { \"name\" : \"StaticBox\", \"parent_id\" : 0, \"is_static\" : true } } ],\n"
    "  \"items\" : [ { \"mesh\" : \"two.mesh\", \"movable_object\" : { \"name\" : \"StaticBoxItem\", \"parent_node_id\" : 1, \"is_static\" : true } } ] }\n";

/** Writes the files of the scene tests: the scenes with their meshes in the v2 folders next to them, and the material script */
bool
WriteSceneTestFiles( const CORE::CString& dir )
{GUCEF_TRACE;

    return WriteModelTestFiles( dir + "/scene/v2" ) && WriteModelTestFiles( dir + "/second/v2" ) &&
           WriteResourceTestText( dir + "/scene/scene.json", SceneTestJson ) && WriteResourceTestText( dir + "/second/other.json", SecondSceneTestJson ) &&
           WriteResourceTestText( dir + "/second/static.json", StaticSceneTestJson ) &&
           WriteResourceTestText( dir + "/materials/preview.material.json", PreviewTestScript ) && WriteResourceTestText( dir + "/materials/notes.txt", "not a material" );
}

const CORE::CString&
AttributeOf( const CORE::CDataNode& root, const char* child, const char* attribute )
{GUCEF_TRACE;

    static CORE::CString value;
    const CORE::CDataNode* node = root.FindChild( child );
    value = GUCEF_NULL == node ? CORE::CString( "<no node>" ) : node->GetAttributeValue( attribute ).AsString();
    return value;
}

}

/*-------------------------------------------------------------------------*/

static void
TestMaterialScriptNames( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage material preview: the datablock names of a .material.json text are the keys of its HLMS sections in script order, without the samplers, macroblocks and blendblocks, and text that is no JSON object gives none" )
    try
    {
        CORE::CString::StringVector names;
        const CORE::CString text = "{ \"samplers\" : { \"Sampler_0\" : { \"min\" : \"linear\" } }, \"macroblocks\" : { \"Macroblock_0\" : { \"cull_mode\" : \"none\" } },\n"
                                   "  \"blendblocks\" : { \"Blendblock_0\" : {} }, \"pbs\" : { \"First\\\"Quoted\" : { \"roughness\" : { \"value\" : 0.3 }, \"list\" : [ { \"inner\" : 1 } ] }, \"Second\" : {} },\n"
                                   "  \"unlit\" : { \"Third\" : { \"diffuse\" : \"a : b\" } } }";
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageMaterialPreview::ReadDatablockNames( text, names ) );
        ASSERT_TRUE( 3 == names.size() && "First\"Quoted" == names[ 0 ] && "Second" == names[ 1 ] && "Third" == names[ 2 ] );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageMaterialPreview::ReadDatablockNames( "{ }", names ) && names.empty() );
        ASSERT_FALSE( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageMaterialPreview::ReadDatablockNames( "no json at all", names ) );
        ASSERT_FALSE( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageMaterialPreview::ReadDatablockNames( "[ 1, 2 ]", names ) );
        ASSERT_FALSE( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageMaterialPreview::ReadDatablockNames( "{ \"pbs\" : { \"Open\" : {} ", names ) );
        ASSERT_TRUE( names.empty() || 1 == names.size() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestMaterialPreviewOfDatablocks( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage material preview: the datablocks of a .material.json script are read into the HLMS and shown on a sphere, a plane or a cube with the inspector rows of the physically based datablock, edits of its parameters change the datablock, another datablock replaces the first, a missing one and a script that is not JSON are refused, and the edit kind is ogrenext-hlms" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteSceneTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( PreviewTestGroup, ResourceTestMount + "/materials", false ) );
            CIWorkbenchStage* stage = backend->CreateStage( "PreviewTest" );
            ASSERT_TRUE( GUCEF_NULL != stage );
            if ( GUCEF_NULL != stage )
            {
                ASSERT_TRUE( stage->Initialize( 64, 64 ) );
                CIStageMaterialPreview* preview = stage->CreateMaterialPreview();
                ASSERT_TRUE( GUCEF_NULL != preview );
                if ( GUCEF_NULL != preview )
                {
                    ASSERT_TRUE( "ogrenext-hlms" == preview->GetAdjustmentKind() );
                    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
                    ASSERT_FALSE( preview->GetWorldBounds( bounds ) );
                    ASSERT_FALSE( HasDatablock( "StagePreviewA" ) );

                    // a script that is no material script, and a datablock that is not there
                    CORE::CString::StringVector names;
                    ASSERT_FALSE( preview->ShowScript( PreviewTestGroup, "notes.txt", STAGEPRIMITIVE_SPHERE, names ) );
                    ASSERT_FALSE( preview->ShowScript( PreviewTestGroup, "missing.material.json", STAGEPRIMITIVE_SPHERE, names ) );
                    ASSERT_FALSE( preview->Show( PreviewTestGroup, "StagePreviewNotThere", STAGEPRIMITIVE_SPHERE ) );
                    ASSERT_FALSE( preview->GetModelView().IsLoaded() );

                    // the script: both datablocks are in the HLMS and the first one is on a sphere
                    ASSERT_TRUE( preview->ShowScript( PreviewTestGroup, "preview.material.json", STAGEPRIMITIVE_SPHERE, names ) );
                    ASSERT_TRUE( 2 == names.size() && "StagePreviewA" == names[ 0 ] && "StagePreviewB" == names[ 1 ] );
                    ASSERT_TRUE( HasDatablock( "StagePreviewA" ) && HasDatablock( "StagePreviewB" ) );
                    ASSERT_TRUE( preview->GetModelView().IsLoaded() );
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* shape = dynamic_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* >( &preview->GetModelView().GetStageModel() );
                    ASSERT_TRUE( GUCEF_NULL != shape && 1 == shape->GetSubMeshCount() );
                    const Ogre::HlmsDatablock* blockA = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::Find( "StagePreviewA" );
                    const Ogre::HlmsDatablock* blockB = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::Find( "StagePreviewB" );
                    ASSERT_TRUE( GUCEF_NULL != shape && GUCEF_NULL != blockA && GUCEF_NULL != blockB && blockA == GetSubItemDatablock( *shape, 0 ) );
                    ASSERT_TRUE( preview->GetModelView().GetStatistics().vertexCount > 8 );
                    ASSERT_TRUE( preview->GetWorldBounds( bounds ) && ( bounds.max.z - bounds.min.z ) > 90.0f && ( bounds.max.x - bounds.min.x ) > 90.0f );

                    // the inspector rows and the edits of the physically based datablock
                    CORE::CDataNode root( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    preview->WriteInspectorData( root );
                    ASSERT_TRUE( "StagePreviewA" == root.GetAttributeValue( "Name" ).AsString() );
                    ASSERT_TRUE( "pbs" == AttributeOf( root, "General", "Hlms" ) && "Sphere" == AttributeOf( root, "General", "Shape" ) && "StagePreviewA, StagePreviewB" == AttributeOf( root, "General", "InScript" ) );
                    ASSERT_TRUE( "Metallic" == AttributeOf( root, "Pbs", "Workflow" ) && "255,0,0,255" == AttributeOf( root, "Pbs", "Diffuse" ) );
                    ASSERT_TRUE( "0.3" == AttributeOf( root, "Pbs", "Roughness" ) && "0.6" == AttributeOf( root, "Pbs", "Metalness" ) && "false" == AttributeOf( root, "Pbs", "TwoSided" ) );
                    ASSERT_TRUE( GUCEF_NULL != root.FindChild( "Textures" ) && !root.FindChild( "Textures" )->HasChildren() );

                    GUI::CPropertyInspectorForm::TDescriptorMap descriptors;
                    preview->GetInspectorDescriptors( descriptors );
                    ASSERT_TRUE( descriptors.end() != descriptors.find( "Pbs@Diffuse" ) && descriptors.end() != descriptors.find( "Pbs@Roughness" ) && descriptors.end() != descriptors.find( "Pbs@TwoSided" ) );

                    Ogre::HlmsPbsDatablock* pbs = dynamic_cast< Ogre::HlmsPbsDatablock* >( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchDatablocks::Find( "StagePreviewA" ) );
                    ASSERT_TRUE( GUCEF_NULL != pbs && Near( pbs->getRoughness(), 0.3f, 0.001f ) && Near( pbs->getMetalness(), 0.6f, 0.001f ) );
                    if ( GUCEF_NULL != pbs )
                    {
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@Roughness", "0.8" ) && Near( pbs->getRoughness(), 0.8f, 0.001f ) );
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@Metalness", "0.25" ) && Near( pbs->getMetalness(), 0.25f, 0.001f ) );
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@Diffuse", "0,255,0,255" ) && Near( pbs->getDiffuse().x, 0.0f, 0.001f ) && Near( pbs->getDiffuse().y, 1.0f, 0.001f ) );
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@Emissive", "51,0,0,255" ) && Near( pbs->getEmissive().x, 0.2f, 0.001f ) );
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@Transparency", "0.5" ) && Near( pbs->getTransparency(), 0.5f, 0.001f ) && Ogre::HlmsPbsDatablock::None != pbs->getTransparencyMode() );
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@NormalMapWeight", "0.5" ) && Near( pbs->getNormalMapWeight(), 0.5f, 0.001f ) );
                        ASSERT_TRUE( preview->ApplyProperty( "Pbs@TwoSided", "true" ) && pbs->getTwoSidedLighting() );
                        ASSERT_FALSE( preview->ApplyProperty( "Pbs@Unknown", "1" ) );
                        ASSERT_FALSE( preview->ApplyProperty( "Pbs@Diffuse", "not a colour" ) );
                        CORE::CDataNode edited( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                        preview->WriteInspectorData( edited );
                        ASSERT_TRUE( "0,255,0,255" == AttributeOf( edited, "Pbs", "Diffuse" ) && "0.8" == AttributeOf( edited, "Pbs", "Roughness" ) && "true" == AttributeOf( edited, "Pbs", "TwoSided" ) );
                    }

                    // the second datablock replaces the first, on another shape
                    ASSERT_TRUE( preview->Show( PreviewTestGroup, "StagePreviewB", STAGEPRIMITIVE_PLANE ) );
                    shape = dynamic_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageModel* >( &preview->GetModelView().GetStageModel() );
                    ASSERT_TRUE( GUCEF_NULL != shape && blockB == GetSubItemDatablock( *shape, 0 ) );
                    ASSERT_TRUE( preview->GetWorldBounds( bounds ) && ( bounds.max.z - bounds.min.z ) < 1.0f && ( bounds.max.x - bounds.min.x ) > 100.0f );
                    CORE::CDataNode second( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    preview->WriteInspectorData( second );
                    ASSERT_TRUE( "StagePreviewB" == second.GetAttributeValue( "Name" ).AsString() && "Plane" == AttributeOf( second, "General", "Shape" ) && "Specular" == AttributeOf( second, "Pbs", "Workflow" ) );
                    ASSERT_TRUE( preview->Show( PreviewTestGroup, "StagePreviewA", STAGEPRIMITIVE_CUBE ) && preview->GetWorldBounds( bounds ) && ( bounds.max.z - bounds.min.z ) > 90.0f );

                    // the file of the VFS in a group of its own, then nothing
                    preview->Clear();
                    ASSERT_FALSE( preview->GetModelView().IsLoaded() || preview->GetWorldBounds( bounds ) );
                    ASSERT_TRUE( preview->ShowFile( ResourceTestMount + "/materials/preview.material.json", STAGEPRIMITIVE_SPHERE ) && preview->GetModelView().IsLoaded() );
                    ASSERT_FALSE( preview->ShowFile( "preview.material.json", STAGEPRIMITIVE_SPHERE ) );
                    preview->Clear();
                    ASSERT_FALSE( preview->GetModelView().IsLoaded() );
                    stage->DestroyObject( preview );
                }
                backend->DestroyStage( stage );
            }
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestScenesOfSceneFormat( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage scenes: a SceneFormat file of a resource group is loaded with its meshes from the v2 folder next to it, with the node tree, objects, statistics, bounds and highlights of the nodes, one scene is open at a time in the process, a second scene replaces the first, and unloading takes the nodes and the group of the importer away" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteSceneTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            const CORE::CString& importerGroup = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::ImporterGroupName;
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( SceneTestGroup, ResourceTestMount + "/scene", false ) );
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( SecondSceneTestGroup, ResourceTestMount + "/second", false ) );
            ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) && MakeUnlitColour( ModelTestGreen, "0 1 0 1" ) );

            CIWorkbenchStage* stage = backend->CreateStage( "SceneTest" );
            CIWorkbenchStage* otherStage = backend->CreateStage( "SceneTestOther" );
            ASSERT_TRUE( GUCEF_NULL != stage && GUCEF_NULL != otherStage );
            if ( GUCEF_NULL != stage && GUCEF_NULL != otherStage )
            {
                ASSERT_TRUE( stage->Initialize( 64, 64 ) && otherStage->Initialize( 64, 64 ) );
                CIStageScene* scene = stage->CreateScene();
                ASSERT_TRUE( GUCEF_NULL != scene );
                if ( GUCEF_NULL != scene )
                {
                    CStageSceneTree tree;
                    ASSERT_FALSE( scene->IsLoaded() || scene->GetTree( tree ) );
                    CORE::CString problem;
                    ASSERT_FALSE( scene->Load( SceneTestGroup, "missing.json", problem ) );
                    ASSERT_FALSE( problem.IsNULLOrEmpty() || scene->IsLoaded() );
                    ASSERT_TRUE( 0 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() && !backend->GetResourceLocations().GroupExists( importerGroup ) );

                    // the scene: three nodes, an item with the mesh of the v2 folder and a light
                    ASSERT_TRUE( scene->Load( SceneTestGroup, "scene.json", problem ) );
                    ASSERT_TRUE( scene->IsLoaded() && backend->GetResourceLocations().GroupExists( importerGroup ) );
                    ASSERT_TRUE( 1 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() );
                    ASSERT_TRUE( scene->GetTree( tree ) && 3 == tree.GetNodeCount() && 2 == tree.GetObjectCount() );
                    const CStageSceneNodeInfo* root = tree.FindNode( 0 );
                    const CStageSceneNodeInfo* crate = tree.FindNode( 1 );
                    const CStageSceneNodeInfo* lamp = tree.FindNode( 2 );
                    ASSERT_TRUE( GUCEF_NULL != root && GUCEF_NULL != crate && GUCEF_NULL != lamp );
                    if ( GUCEF_NULL != root && GUCEF_NULL != crate && GUCEF_NULL != lamp )
                    {
                        ASSERT_TRUE( CStageSceneNodeInfo::NoNodeId == root->GetParentId() && "scene.json" == root->GetName() && root->GetObjects().empty() );
                        ASSERT_TRUE( 0 == crate->GetParentId() && "Crate" == crate->GetName() && 1 == crate->GetObjects().size() );
                        ASSERT_TRUE( Near( crate->GetLocalTransform().position.x, 3.0f, 0.0001f ) && Near( crate->GetLocalTransform().scale.y, 2.0f, 0.0001f ) );
                        ASSERT_TRUE( 1 == lamp->GetParentId() && "Lamp" == lamp->GetName() && 1 == lamp->GetObjects().size() );
                        ASSERT_TRUE( CStageSceneObjectInfo::KIND_ITEM == crate->GetObjects()[ 0 ].GetKind() && "CrateItem" == crate->GetObjects()[ 0 ].GetName() &&
                                     "two.mesh" == crate->GetObjects()[ 0 ].GetMeshName() && 2 == crate->GetObjects()[ 0 ].GetMaterialNames().size() );
                        ASSERT_TRUE( CStageSceneObjectInfo::KIND_LIGHT == lamp->GetObjects()[ 0 ].GetKind() && "LampLight" == lamp->GetObjects()[ 0 ].GetName() );
                    }
                    ASSERT_TRUE( tree.GetNodeCount() > 0 && 3 == tree.GetNodeCount() );

                    // what the items show: the totals of the meshes, and the box of the crate at x 3 at twice the size
                    SMeshStatistics statistics;
                    scene->GetStatistics( statistics );
                    ASSERT_TRUE( 2 == statistics.subMeshCount && 7 == statistics.vertexCount && 3 == statistics.triangleCount );
                    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
                    ASSERT_TRUE( scene->GetNodeBounds( 1, bounds ) && !bounds.IsEmpty() );
                    ASSERT_TRUE( bounds.min.x > 0.5f && bounds.min.x < 1.01f && bounds.max.x > 7.99f && bounds.max.x < 9.5f && bounds.min.y < -1.99f && bounds.max.y > 1.99f );
                    ASSERT_TRUE( scene->GetNodeBounds( 2, bounds ) && bounds.IsEmpty() );
                    ASSERT_FALSE( scene->GetNodeBounds( 50, bounds ) );
                    ASSERT_TRUE( scene->GetNodeBounds( 0, bounds ) && !bounds.IsEmpty() && bounds.max.x > 7.99f );
                    ASSERT_TRUE( scene->GetFramingBounds( bounds ) && !bounds.IsEmpty() && bounds.max.x > 7.99f );
                    ASSERT_TRUE( scene->GetWorldBounds( bounds ) && !bounds.IsEmpty() );
                    GEOMETRY::CTAxisAlignedBox3D< Float32 > contentBounds;
                    stage->GetContentBounds( contentBounds );
                    ASSERT_TRUE( !contentBounds.IsEmpty() && contentBounds.max.x > 7.99f );

                    // the selection of nodes and objects
                    scene->SetHighlightedNode( 1 );
                    ASSERT_TRUE( scene->SetHighlightedObject( 1, 0 ) && scene->SetHighlightedObject( 2, 0 ) );
                    ASSERT_FALSE( scene->SetHighlightedObject( 1, 3 ) || scene->SetHighlightedObject( 50, 0 ) );
                    scene->SetHighlightedNode( CStageSceneNodeInfo::NoNodeId );

                    // the inspector of a node and of its objects
                    CORE::CDataNode nodeData( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    scene->WriteInspectorData( 1, -1, nodeData );
                    ASSERT_TRUE( "Crate" == AttributeOf( nodeData, "Node", "Name" ) && "3, 0, 0" == AttributeOf( nodeData, "Node", "Position" ) && "2, 2, 2" == AttributeOf( nodeData, "Node", "Scale" ) );
                    ASSERT_TRUE( "1" == AttributeOf( nodeData, "Node", "Children" ) && "item" == AttributeOf( nodeData, "Attached", "CrateItem" ) );
                    CORE::CDataNode itemData( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    scene->WriteInspectorData( 1, 0, itemData );
                    ASSERT_TRUE( "item" == AttributeOf( itemData, "Object", "Kind" ) && "two.mesh" == AttributeOf( itemData, "Object", "Mesh" ) && "2" == AttributeOf( itemData, "Object", "Submeshes" ) );
                    CORE::CDataNode lightData( CORE::CString::Empty, GUCEF_DATATYPE_OBJECT );
                    scene->WriteInspectorData( 2, 0, lightData );
                    ASSERT_TRUE( "light" == AttributeOf( lightData, "Object", "Kind" ) && "point" == AttributeOf( lightData, "Object", "LightType" ) && "10" == AttributeOf( lightData, "Object", "Range" ) );
                    CORE::CString skinned;
                    ASSERT_FALSE( scene->GetSingleSkinnedMesh( skinned ) );
                    ASSERT_TRUE( 0 == scene->GetTerrainCount() && 0 == scene->GetReferencedSceneCount() && scene->GetTerrainProblems().empty() && scene->GetReferenceProblems().empty() );
                    scene->Update( 0.1f );

                    // other scenes with files of the same names are open beside it, on this stage and on another one
                    CIStageScene* sameStageScene = stage->CreateScene();
                    CIStageScene* otherStageScene = otherStage->CreateScene();
                    ASSERT_TRUE( GUCEF_NULL != sameStageScene && GUCEF_NULL != otherStageScene );
                    if ( GUCEF_NULL != sameStageScene && GUCEF_NULL != otherStageScene )
                    {
                        ASSERT_TRUE( otherStageScene->Load( SecondSceneTestGroup, "other.json", problem ) && otherStageScene->IsLoaded() );
                        ASSERT_TRUE( sameStageScene->Load( SecondSceneTestGroup, "other.json", problem ) && sameStageScene->IsLoaded() );
                        ASSERT_TRUE( 3 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() );
                        const CORE::CString otherGroup = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::From( otherStageScene )->GetImporterGroup();
                        ASSERT_TRUE( importerGroup == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::From( scene )->GetImporterGroup() && importerGroup != otherGroup );
                        ASSERT_TRUE( otherGroup != ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::From( sameStageScene )->GetImporterGroup() );
                        Ogre::MeshPtr firstMesh = Ogre::MeshManager::getSingleton().getByName( "two.mesh", importerGroup.STL_String() );
                        Ogre::MeshPtr otherMesh = Ogre::MeshManager::getSingleton().getByName( "two.mesh", otherGroup.STL_String() );
                        ASSERT_TRUE( firstMesh && otherMesh && firstMesh != otherMesh );
                        firstMesh.reset();
                        otherMesh.reset();
                        ASSERT_TRUE( scene->IsLoaded() && scene->GetTree( tree ) && 3 == tree.GetNodeCount() );
                        ASSERT_TRUE( otherStageScene->GetTree( tree ) && 2 == tree.GetNodeCount() );

                        // one that goes takes nothing of the others with it
                        otherStageScene->Unload();
                        sameStageScene->Unload();
                        ASSERT_TRUE( 1 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() && !backend->GetResourceLocations().GroupExists( otherGroup ) );
                        scene->GetStatistics( statistics );
                        ASSERT_TRUE( scene->IsLoaded() && 2 == statistics.subMeshCount && 7 == statistics.vertexCount );

                        // a second scene of the same object replaces the first
                        ASSERT_TRUE( scene->Load( SecondSceneTestGroup, "other.json", problem ) );
                        ASSERT_TRUE( scene->GetTree( tree ) && 2 == tree.GetNodeCount() && 1 == tree.GetObjectCount() );
                        ASSERT_TRUE( GUCEF_NULL != tree.FindNode( 1 ) && "Box" == tree.FindNode( 1 )->GetName() && "BoxItem" == tree.FindNode( 1 )->GetObjects()[ 0 ].GetName() );
                        ASSERT_TRUE( GUCEF_NULL == tree.FindNode( 2 ) );
                        scene->GetStatistics( statistics );
                        ASSERT_TRUE( 2 == statistics.subMeshCount && 7 == statistics.vertexCount );
                        ASSERT_TRUE( scene->GetNodeBounds( 0, bounds ) && !bounds.IsEmpty() && bounds.max.x < 3.5f && bounds.min.x > -1.5f );

                        // the scene goes with its group, and the next stage may open one
                        scene->Unload();
                        ASSERT_FALSE( scene->IsLoaded() || scene->GetTree( tree ) );
                        ASSERT_TRUE( 0 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() && !backend->GetResourceLocations().GroupExists( importerGroup ) );
                        stage->GetContentBounds( contentBounds );
                        ASSERT_TRUE( contentBounds.IsEmpty() );
                        ASSERT_TRUE( otherStageScene->Load( SecondSceneTestGroup, "other.json", problem ) && otherStageScene->IsLoaded() );
                        ASSERT_TRUE( 1 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() );
                        otherStage->DestroyObject( otherStageScene );
                        ASSERT_TRUE( 0 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() );
                        stage->DestroyObject( sameStageScene );
                    }

                    // a scene that the stage still holds when it goes is taken out of it
                    ASSERT_TRUE( scene->Load( SceneTestGroup, "scene.json", problem ) );
                    backend->DestroyStage( stage );
                    stage = GUCEF_NULL;
                    ASSERT_TRUE( 0 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::GetOpenSceneCount() && !backend->GetResourceLocations().GroupExists( importerGroup ) );
                }
                backend->DestroyStage( otherStage );
                if ( GUCEF_NULL != stage )
                    backend->DestroyStage( stage );
            }
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static void
TestSceneAndMaterialSwitches( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage backend: the scenes, the material preview and the shadows are on by default and the environment variables GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES, GUCEF_ASSETWORKBENCH_OGRENEXT_MATERIALS and GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS set to 0, false or off turn the capabilities off one by one" )
    try
    {
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES", "0" );
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_MATERIALS", "false" );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
            ASSERT_TRUE( 10 == backend->GetCapabilities().GetCount() && !backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_SCENEFILES ) && !backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_MATERIALPREVIEW ) );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();

        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES", "1" );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
            ASSERT_TRUE( 11 == backend->GetCapabilities().GetCount() && backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_SCENEFILES ) && !backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_MATERIALPREVIEW ) );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();

        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES", "" );
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_MATERIALS", "" );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
            ASSERT_TRUE( 12 == backend->GetCapabilities().GetCount() && backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_SHADOWS ) );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();

        // the shadows are switched off on their own
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS", "off" );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
            ASSERT_TRUE( 11 == backend->GetCapabilities().GetCount() && !backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_SHADOWS ) && backend->GetCapabilities().Has( CStageCapabilities::CAPABILITY_SCENEFILES ) );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS", "" );
    }
    catch ( ... )
    {
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS", "" );
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SCENES", "" );
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_MATERIALS", "" );
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/** Draws the capture target of the stage in the frame the backend runs for it and reads its tile back */
class CCaptureTargetRenderCallback : public CIStageFrameCallback
{
    public:

    CCaptureTargetRenderCallback( CIWorkbenchStage& stage ) : CIStageFrameCallback(), m_stage( stage ), m_rendered( false ) {}

    virtual void OnStageFrameStarted( Float32 secondsSinceLastFrame ) GUCEF_VIRTUAL_OVERRIDE { m_rendered = m_stage.RenderCaptureTarget(); }

    bool Capture( CIWorkbenchStageBackend& backend, const GUI::TWindowContextPtr& window, IMAGE::TPixelMapPtr& pixels )
    {GUCEF_TRACE;

        m_rendered = false;
        return backend.DrawFrame( window, *this ) && m_rendered && m_stage.ReadCaptureTarget( pixels );
    }

    private:

    CIWorkbenchStage& m_stage;
    bool m_rendered;
};

/** Whether the pixel of a picture of RGBA Float32 is the colour, within the tolerance */
static bool
FloatPixelIs( const IMAGE::TPixelMapPtr& pixels, Int32 x, Int32 y, Float32 r, Float32 g, Float32 b, Float32 tolerance )
{GUCEF_TRACE;

    if ( pixels.IsNULL() || x < 0 || y < 0 || x >= (Int32) pixels->GetWidthInPixels() || y >= (Int32) pixels->GetHeightInPixels() )
        return false;
    const Float32* data = static_cast< const Float32* >( pixels->GetDataPtr() ) + ( (size_t) y * pixels->GetWidthInPixels() + x ) * 4;
    const bool same = fabsf( data[ 0 ] - r ) <= tolerance && fabsf( data[ 1 ] - g ) <= tolerance && fabsf( data[ 2 ] - b ) <= tolerance;
    if ( !same )
    {
        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "FloatPixelIs: pixel " << x << "," << y << " is " << data[ 0 ] << "," << data[ 1 ] << "," << data[ 2 ] << ", expected " << r << "," << g << "," << b );
    }
    return same;
}

/*-------------------------------------------------------------------------*/

/** A scene and a material preview on a real window: the items of the scene draw with their datablocks and the preview shape draws with the datablock of the script, which an edit changes */
static void
TestScenesAndMaterialsOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage scenes and material previews on a " ) + rendererName + " window: the item of a scene is drawn in the colours of its datablocks, the sphere of a material preview is drawn in the diffuse colour of its datablock and an edit of the colour is seen in the next picture";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteSceneTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CRenderSystems systems;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, skipReason ) )
                skipped = true;
            GUI::TWindowContextPtr window;
            if ( !skipped )
            {
                window = MakeRenderWindow( rendererName, mode );
                if ( window.IsNULL() )
                {
                    skipped = true;
                    skipReason = "the window cannot be made on this system";
                }
            }
            if ( !skipped )
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                ASSERT_TRUE( backend->GetResourceLocations().AddLocation( SecondSceneTestGroup, ResourceTestMount + "/second", false ) );
                ASSERT_TRUE( backend->GetResourceLocations().AddLocation( PreviewTestGroup, ResourceTestMount + "/materials", false ) );
                ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) && MakeUnlitColour( ModelTestGreen, "0 1 0 1" ) );
                {
                    CIWorkbenchStage* madeStage = backend->CreateStage( "SceneMaterialTest" );
                    ASSERT_TRUE( GUCEF_NULL != madeStage );
                    CIWorkbenchStage& stage = *madeStage;
                    CStageRenderCallback capture( stage );
                    ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                    stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                    stage.SetGridVisible( false );
                    stage.SetAxesVisible( false );
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                    ASSERT_TRUE( GUCEF_NULL != ogreStage->GetCamera() );
                    ogreStage->GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                    // one light that comes from the camera and no ambient light
                    CStageLightRig rig;
                    rig.name = "Headlight";
                    rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = 0.0f;
                    SStageLight light;
                    light.name = "Head";
                    light.type = SStageLight::LIGHTTYPE_DIRECTIONAL;
                    light.space = SStageLight::LIGHTSPACE_CAMERA;
                    light.azimuthDegrees = 0.0f;
                    light.elevationDegrees = 0.0f;
                    light.specularFactor = 0.0f;
                    light.castShadows = false;
                    ASSERT_TRUE( rig.AddLight( light ) );
                    stage.SetLightRig( rig );

                    // the scene: the quad of the mesh is red in the middle, the triangle green at the lower right of it
                    ogreStage->GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
                    CIStageScene* scene = stage.CreateScene();
                    ASSERT_TRUE( GUCEF_NULL != scene );
                    CORE::CString problem;
                    ASSERT_TRUE( scene->Load( SecondSceneTestGroup, "other.json", problem ) );
                    IMAGE::TPixelMapPtr pixels;
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 255, 0, 0, 3 ) && PixelIs( pixels, 86, 75, 0, 255, 0, 3 ) && PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );
                    scene->SetVisible( false );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) );
                    scene->SetVisible( true );

                    // the static part of a scene follows the transform of the content, also one that was set before the scene was loaded
                    const char* const placedScenes[ 2 ] = { "other.json", "static.json" };
                    const Float32 noRotation[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    const Float32 noOffset[ 3 ] = { 0.0f, 0.0f, 0.0f };
                    const Float32 aside[ 3 ] = { 3.0f, 0.0f, 0.0f };
                    for ( UInt32 s=0; s<2; ++s )
                    {
                        stage.ResetContentTransform();
                        ASSERT_TRUE( scene->Load( SecondSceneTestGroup, placedScenes[ s ], problem ) );
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 64, 64, 255, 0, 0, 3 ) );
                        stage.SetContentTransform( noRotation, aside, 1.0f, noOffset );
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) && PixelIs( pixels, 110, 64, 255, 0, 0, 3 ) );
                        GEOMETRY::CTAxisAlignedBox3D< Float32 > placedBounds;
                        ASSERT_TRUE( scene->GetWorldBounds( placedBounds ) && placedBounds.min.x > 1.9f );
                        scene->Unload();
                        ASSERT_TRUE( scene->Load( SecondSceneTestGroup, placedScenes[ s ], problem ) );
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) && PixelIs( pixels, 110, 64, 255, 0, 0, 3 ) );
                        stage.ResetContentTransform();
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 64, 64, 255, 0, 0, 3 ) );

                        // wireframe is of everything that the stage draws, in its views and in a photo: the inside of a face is the background
                        stage.SetWireframe( true );
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 72, 69, 51, 102, 153, 3 ) );
                        CIStageCaptureTarget* photo = stage.GetCaptureTarget( 128, 128 );
                        ASSERT_TRUE( GUCEF_NULL != photo && photo->SetTileRect( 128, 128 ) );
                        photo->CopyMainCamera( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
                        photo->SetVisibilityMask( CStageVisibilityMask::GetCaptureMask( false ) );
                        photo->SetClearColour( 0.0f, 0.0f, 0.0f );
                        CCaptureTargetRenderCallback photoCapture( stage );
                        IMAGE::TPixelMapPtr photoPixels;
                        ASSERT_TRUE( photoCapture.Capture( *backend, window, photoPixels ) );
                        ASSERT_TRUE( FloatPixelIs( photoPixels, 72, 69, 0.0f, 0.0f, 0.0f, 0.02f ) );
                        stage.SetWireframe( false );
                        ASSERT_TRUE( photoCapture.Capture( *backend, window, photoPixels ) );
                        ASSERT_TRUE( FloatPixelIs( photoPixels, 72, 69, 1.0f, 0.0f, 0.0f, 0.02f ) );
                        ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                        ASSERT_TRUE( PixelIs( pixels, 72, 69, 255, 0, 0, 3 ) );
                        scene->Unload();
                    }
                    stage.DestroyObject( scene );

                    // the material preview: a sphere of 100 units at a distance that has it fill the middle of the picture
                    ogreStage->GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 400.0f );
                    CIStageMaterialPreview* preview = stage.CreateMaterialPreview();
                    ASSERT_TRUE( GUCEF_NULL != preview );
                    CORE::CString::StringVector names;
                    ASSERT_TRUE( preview->ShowScript( PreviewTestGroup, "preview.material.json", STAGEPRIMITIVE_SPHERE, names ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    UInt8 rgb[ 3 ] = { 0, 0, 0 };
                    ASSERT_TRUE( ReadRgb( pixels, 64, 64, rgb ) && PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );
                    ASSERT_TRUE( rgb[ 0 ] > rgb[ 1 ] + 20 && rgb[ 0 ] > rgb[ 2 ] + 20 );
                    ASSERT_TRUE( preview->ApplyProperty( "Pbs@Diffuse", "0,255,0,255" ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( ReadRgb( pixels, 64, 64, rgb ) );
                    ASSERT_TRUE( rgb[ 1 ] > rgb[ 0 ] + 20 && rgb[ 1 ] > rgb[ 2 ] + 20 );
                    preview->Clear();
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) );
                    stage.DestroyObject( preview );
                    backend->DestroyStage( madeStage );
                }
            }
            if ( !window.IsNULL() )
                DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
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
TestCaptureTargetNeedsAnInitialisedStage( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext capture target: a stage that is not initialised has no capture target and draws and reads nothing, and the freeze of a capture is counted without a Root" )
    try
    {
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        CIWorkbenchStage* stage = backend->CreateStage( "NoCapture" );
        ASSERT_TRUE( GUCEF_NULL != stage );
        ASSERT_TRUE( GUCEF_NULL == stage->GetCaptureTarget( 64, 64 ) );
        ASSERT_TRUE( GUCEF_NULL == stage->GetExistingCaptureTarget() );
        ASSERT_FALSE( stage->RenderCaptureTarget() );
        IMAGE::TPixelMapPtr pixels( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, 1, 1, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        ASSERT_FALSE( stage->ReadCaptureTarget( pixels ) );
        ASSERT_TRUE( pixels.IsNULL() );
        ASSERT_FALSE( stage->IsCaptureFrozen() );
        {
            CStageCaptureScope outer( *stage );
            ASSERT_TRUE( stage->IsCaptureFrozen() );
            {
                CStageCaptureScope inner( *stage );
                ASSERT_TRUE( stage->IsCaptureFrozen() );
            }
            ASSERT_TRUE( stage->IsCaptureFrozen() );
        }
        ASSERT_FALSE( stage->IsCaptureFrozen() );
        backend->DestroyStage( stage );
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

/**
 *  The capture target on a real window of one render system: the texture grows and keeps its camera, the clear colour of every render
 *  is the one that was set (black and white around a red quad give the pictures a difference matte needs), the tile is the top left
 *  corner of the texture, two tiles with the frustum extents of their halves show the same pixels as one picture, the visibility
 *  mask hides what it names, the freeze stops the controllers and asks for the most detailed level, and the probe finds a tile size.
 */
static void
TestCaptureTargetOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext capture target on a " ) + rendererName + " window: the texture grows, the clear colour of each render is read back around a red quad, a tile is the top left corner, two tiles with frustum extents equal one picture, the visibility mask hides what it names, the freeze stops the controllers and raises the level of detail of the camera, and the probe finds a tile size";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        {
            CRenderSystems systems;
            CORE::CString reason;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, reason ) )
                GUCEF_TESTFW_SKIP( reason.C_String() );
            GUI::TWindowContextPtr window = MakeRenderWindow( rendererName, mode );
            if ( window.IsNULL() )
                GUCEF_TESTFW_SKIP( "the window cannot be made on this system" );
            {
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                CIWorkbenchStage* madeStage = backend->CreateStage( "CaptureTest" );
                ASSERT_TRUE( GUCEF_NULL != madeStage );
                CIWorkbenchStage& stage = *madeStage;
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                Ogre::ManualObject* quad = GUCEF_NULL;
                ASSERT_TRUE( AddUpperHalfQuad( *ogreStage, &quad ) );

                // the texture: made on first use, the same target and camera when it grows
                ASSERT_TRUE( GUCEF_NULL == stage.GetExistingCaptureTarget() );
                CIStageCaptureTarget* madeTarget = stage.GetCaptureTarget( 128, 128 );
                ASSERT_TRUE( GUCEF_NULL != madeTarget && madeTarget == stage.GetExistingCaptureTarget() && madeTarget->IsValid() );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageCaptureTarget* target = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageCaptureTarget* >( madeTarget );
                Ogre::TextureGpu* firstTexture = target->GetTexture();
                Ogre::Camera* camera = target->GetCamera();
                ASSERT_TRUE( GUCEF_NULL != firstTexture && GUCEF_NULL != camera && 128 == target->GetTextureWidth() && 128 == target->GetTextureHeight() );
                ASSERT_TRUE( target == stage.GetCaptureTarget( 100, 64 ) && firstTexture == target->GetTexture() );
                ASSERT_TRUE( target == stage.GetCaptureTarget( 160, 128 ) && 160 == target->GetTextureWidth() && camera == target->GetCamera() );
                ASSERT_TRUE( target == stage.GetCaptureTarget( 128, 128 ) && 160 == target->GetTextureWidth() );

                // outside of a frame nothing is drawn
                ASSERT_FALSE( stage.RenderCaptureTarget() );

                target->CopyMainCamera( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
                target->SetVisibilityMask( CStageVisibilityMask::GetCaptureMask( false ) );
                CStageCameraState state;
                target->GetCameraState( state );
                ASSERT_TRUE( Near( 10.0f, state.GetPosition().z, 1e-4f ) && CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == state.GetProjection() );
                ASSERT_TRUE( Near( 0.1f, state.GetNearClip(), 1e-4f ) && state.GetFarClip() > 100.0f );

                // the clear colour of each render: black and white around the red quad, with one workspace for both
                CCaptureTargetRenderCallback capture( stage );
                IMAGE::TPixelMapPtr overBlack, overWhite;
                ASSERT_TRUE( target->SetTileRect( 128, 128 ) );
                target->SetClearColour( 0.0f, 0.0f, 0.0f );
                ASSERT_TRUE( capture.Capture( *backend, window, overBlack ) && 128 == overBlack->GetWidthInPixels() && 128 == overBlack->GetHeightInPixels() );
                Ogre::CompositorWorkspace* workspace = target->GetWorkspace();
                ASSERT_TRUE( GUCEF_NULL != workspace );
                target->SetClearColour( 1.0f, 1.0f, 1.0f );
                ASSERT_TRUE( capture.Capture( *backend, window, overWhite ) );
                ASSERT_TRUE( workspace == target->GetWorkspace() );
                ASSERT_TRUE( FloatPixelIs( overBlack, 64, 32, 1.0f, 0.0f, 0.0f, 0.01f ) && FloatPixelIs( overWhite, 64, 32, 1.0f, 0.0f, 0.0f, 0.01f ) );
                ASSERT_TRUE( FloatPixelIs( overBlack, 64, 96, 0.0f, 0.0f, 0.0f, 0.01f ) && FloatPixelIs( overWhite, 64, 96, 1.0f, 1.0f, 1.0f, 0.01f ) );
                ASSERT_TRUE( FloatPixelIs( overBlack, 2, 126, 0.0f, 0.0f, 0.0f, 0.01f ) && FloatPixelIs( overWhite, 126, 2, 1.0f, 1.0f, 1.0f, 0.01f ) );

                // a smaller tile is the top left corner of the texture: the same view in fewer pixels
                IMAGE::TPixelMapPtr small;
                ASSERT_FALSE( target->SetTileRect( 161, 128 ) || target->SetTileRect( 0, 10 ) );
                ASSERT_TRUE( target->SetTileRect( 64, 64 ) && 64 == target->GetTileWidth() && 64 == target->GetTileHeight() );
                target->SetClearColour( 0.0f, 0.0f, 0.0f );
                ASSERT_TRUE( capture.Capture( *backend, window, small ) && 64 == small->GetWidthInPixels() && 64 == small->GetHeightInPixels() );
                ASSERT_TRUE( FloatPixelIs( small, 32, 16, 1.0f, 0.0f, 0.0f, 0.01f ) && FloatPixelIs( small, 32, 48, 0.0f, 0.0f, 0.0f, 0.01f ) );
                ASSERT_TRUE( FloatPixelIs( small, 62, 62, 0.0f, 0.0f, 0.0f, 0.01f ) );

                // two tiles with the extents of their halves show what the one picture shows
                const Float32 top = state.GetNearClip() * tanf( 0.5f * state.GetFieldOfViewDegrees() * 0.017453292519943295f );
                IMAGE::TPixelMapPtr leftHalf, rightHalf;
                ASSERT_TRUE( target->SetTileRect( 64, 128 ) );
                target->SetFrustumExtents( -top, 0.0f, top, -top );
                ASSERT_TRUE( capture.Capture( *backend, window, leftHalf ) && 64 == leftHalf->GetWidthInPixels() && 128 == leftHalf->GetHeightInPixels() );
                target->SetFrustumExtents( 0.0f, top, top, -top );
                ASSERT_TRUE( capture.Capture( *backend, window, rightHalf ) );
                target->ResetFrustumExtents();
                UInt32 different = 0;
                for ( UInt32 y=0; y<128; ++y )
                {
                    for ( UInt32 x=0; x<128; ++x )
                    {
                        const IMAGE::TPixelMapPtr& half = x < 64 ? leftHalf : rightHalf;
                        const Float32* a = static_cast< const Float32* >( half->GetDataPtr() ) + ( (size_t) y * 64 + ( x % 64 ) ) * 4;
                        const Float32* b = static_cast< const Float32* >( overBlack->GetDataPtr() ) + ( (size_t) y * 128 + x ) * 4;
                        if ( fabsf( a[ 0 ] - b[ 0 ] ) > 0.02f || fabsf( a[ 1 ] - b[ 1 ] ) > 0.02f || fabsf( a[ 2 ] - b[ 2 ] ) > 0.02f )
                            ++different;
                    }
                }
                // the edge of the quad can differ by a pixel row or column: the seam must not
                ASSERT_TRUE( different <= 8 );
                ASSERT_TRUE( FloatPixelIs( leftHalf, 63, 32, 1.0f, 0.0f, 0.0f, 0.01f ) && FloatPixelIs( rightHalf, 0, 32, 1.0f, 0.0f, 0.0f, 0.01f ) );

                // the visibility mask: a quad of the kind the capture mask leaves out is not drawn, with the kind it is
                ASSERT_TRUE( target->SetTileRect( 128, 128 ) );
                const UInt32 captureMask = CStageVisibilityMask::GetCaptureMask( false );
                quad->setVisibilityFlags( (Ogre::uint32) STAGEVISIBILITY_GRID );
                IMAGE::TPixelMapPtr hidden, shown;
                target->SetVisibilityMask( captureMask );
                ASSERT_TRUE( capture.Capture( *backend, window, hidden ) );
                ASSERT_TRUE( FloatPixelIs( hidden, 64, 32, 0.0f, 0.0f, 0.0f, 0.01f ) );
                target->SetVisibilityMask( captureMask | (UInt32) STAGEVISIBILITY_GRID );
                ASSERT_TRUE( capture.Capture( *backend, window, shown ) );
                ASSERT_TRUE( FloatPixelIs( shown, 64, 32, 1.0f, 0.0f, 0.0f, 0.01f ) );
                ASSERT_TRUE( target->GetVisibilityMask() == ( captureMask | (UInt32) STAGEVISIBILITY_GRID ) );

                // the freeze: the controllers stand still, the camera asks for the most detailed level, and both are given back
                const Ogre::Real timeFactor = Ogre::ControllerManager::getSingleton().getTimeFactor();
                ASSERT_TRUE( capture.Capture( *backend, window, shown ) );
                ASSERT_TRUE( Near( 1.0f, camera->getLodBias(), 1e-6f ) );
                {
                    CStageCaptureScope scope( stage );
                    ASSERT_TRUE( stage.IsCaptureFrozen() && Near( 0.0f, Ogre::ControllerManager::getSingleton().getTimeFactor(), 1e-6f ) );
                    ASSERT_TRUE( capture.Capture( *backend, window, shown ) );
                    ASSERT_TRUE( Near( ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageCaptureTarget::FrozenLodBias, camera->getLodBias(), 1e-3f ) );
                    {
                        CStageCaptureScope second( stage );
                        ASSERT_TRUE( Near( 0.0f, Ogre::ControllerManager::getSingleton().getTimeFactor(), 1e-6f ) );
                    }
                    ASSERT_TRUE( stage.IsCaptureFrozen() && Near( 0.0f, Ogre::ControllerManager::getSingleton().getTimeFactor(), 1e-6f ) );
                }
                ASSERT_TRUE( !stage.IsCaptureFrozen() && Near( timeFactor, Ogre::ControllerManager::getSingleton().getTimeFactor(), 1e-6f ) );
                ASSERT_TRUE( capture.Capture( *backend, window, shown ) );
                ASSERT_TRUE( Near( 1.0f, camera->getLodBias(), 1e-6f ) );

                // a frozen stage that goes gives the time of the process back
                CIWorkbenchStage* frozenStage = backend->CreateStage( "FrozenGone" );
                ASSERT_TRUE( GUCEF_NULL != frozenStage );
                frozenStage->BeginCaptureFreeze();
                ASSERT_TRUE( Near( 0.0f, Ogre::ControllerManager::getSingleton().getTimeFactor(), 1e-6f ) );
                backend->DestroyStage( frozenStage );
                ASSERT_TRUE( Near( timeFactor, Ogre::ControllerManager::getSingleton().getTimeFactor(), 1e-6f ) );

                // the probe: a size between the floor and what was asked for, the same answer twice, a size below the floor as it is
                const UInt32 probed = backend->ProbeMaxRenderTile( 2048 );
                ASSERT_TRUE( probed >= ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageCaptureTarget::MinRenderTile && probed <= 2048 );
                ASSERT_TRUE( probed == backend->ProbeMaxRenderTile( 2048 ) );
                ASSERT_TRUE( 100 == backend->ProbeMaxRenderTile( 100 ) );

                // the target goes with the stage, and a stage that was shut down makes a new one
                stage.Shutdown();
                ASSERT_TRUE( GUCEF_NULL == stage.GetExistingCaptureTarget() );
                ASSERT_TRUE( stage.Initialize( 64, 64 ) );
                CIStageCaptureTarget* again = stage.GetCaptureTarget( 64, 64 );
                ASSERT_TRUE( GUCEF_NULL != again && again->IsValid() );
                backend->DestroyStage( madeStage );
            }
            DestroyRenderWindow( window );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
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
TestShadowLayoutRules( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage shadows: the lights that cast are the enabled directional and spot lights that ask for it when the rig has shadows on, the map size is held between 256 and 8192, and the shadow far distance is the reach of the content from the camera" )
    try
    {
        CStageLightRig rig;
        rig.shadows = true;
        rig.shadowMapSize = 2048;
        SStageLight light;
        light.castShadows = true;
        light.type = SStageLight::LIGHTTYPE_DIRECTIONAL;
        light.name = "A";
        ASSERT_TRUE( rig.AddLight( light ) );
        light.name = "B";
        light.type = SStageLight::LIGHTTYPE_SPOT;
        ASSERT_TRUE( rig.AddLight( light ) );
        light.name = "C";
        light.type = SStageLight::LIGHTTYPE_POINT;
        ASSERT_TRUE( rig.AddLight( light ) );
        light.name = "D";
        light.type = SStageLight::LIGHTTYPE_DIRECTIONAL;
        light.enabled = false;
        ASSERT_TRUE( rig.AddLight( light ) );
        light.name = "E";
        light.enabled = true;
        light.castShadows = false;
        ASSERT_TRUE( rig.AddLight( light ) );
        ASSERT_TRUE( 2 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::CountShadowCasters( rig ) );
        rig.shadows = false;
        ASSERT_TRUE( 0 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::CountShadowCasters( rig ) );

        rig.shadowMapSize = 16;
        ASSERT_TRUE( 256 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::GetShadowMapSize( rig ) );
        rig.shadowMapSize = 100000;
        ASSERT_TRUE( 8192 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::GetShadowMapSize( rig ) );
        rig.shadowMapSize = 4096;
        ASSERT_TRUE( 4096 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::GetShadowMapSize( rig ) );

        const Float32 camera[ 3 ] = { 0.0f, 0.0f, 10.0f };
        const Float32 centre[ 3 ] = { 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE( Near( 12.0f, ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::FarDistanceFor( camera, centre, 2.0f ), 1e-4f ) );
        ASSERT_TRUE( Near( 1.0f, ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::FarDistanceFor( centre, centre, 0.0f ), 1e-4f ) );

        // without a Root a layout makes no node and takes none away
        ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows shadows;
        rig.shadows = true;
        ASSERT_TRUE( shadows.NeedsUpdate( rig, true ) && !shadows.NeedsUpdate( rig, false ) );
        shadows.Update( rig, true );
        ASSERT_TRUE( shadows.GetNodeName().IsNULLOrEmpty() && 0 == shadows.GetShadowMapCount() );
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

namespace {

const CORE::CString ShadowTestGroup = "ogrenextstageshadows";

/** The height of the ground, the one of the caster, and the centre and half size of the caster */
const Float32 ShadowGroundY = -1.0f;
const Float32 ShadowCasterY = 2.5f;
const Float32 ShadowCameraY = 12.0f;
const Float32 ShadowGroundHalf = 5.0f;
const Float32 ShadowCasterHalf = 1.0f;

/** A horizontal quad, facing up, as a v2 mesh file: its centre is (centreX, y, centreZ) and its half edge 'half' */
bool
WriteHorizontalQuadMesh( const CORE::CString& path, const char* meshName, Float32 centreX, Float32 y, Float32 centreZ, Float32 half )
{GUCEF_TRACE;

    bool written = false;
    try
    {
        Ogre::v1::MeshPtr source = Ogre::v1::MeshManager::getSingleton().createManual( CORE::CString( meshName ) + "V1", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME );
        const Float32 quad[ 32 ] = {
            centreX - half, y, centreZ - half,   0.0f, 1.0f, 0.0f,   0.0f, 0.0f,
            centreX - half, y, centreZ + half,   0.0f, 1.0f, 0.0f,   0.0f, 1.0f,
            centreX + half, y, centreZ + half,   0.0f, 1.0f, 0.0f,   1.0f, 1.0f,
            centreX + half, y, centreZ - half,   0.0f, 1.0f, 0.0f,   1.0f, 0.0f };
        const UInt16 indices[ 6 ] = { 0, 1, 2, 0, 2, 3 };
        AddV1TestSubMesh( *source, "quad", "StageShadowTestMaterial", quad, 4, indices, 6 );
        source->_setBounds( Ogre::AxisAlignedBox( centreX - half, y, centreZ - half, centreX + half, y, centreZ + half ), true );
        source->_setBoundingSphereRadius( half * 1.5f );

        Ogre::MeshPtr imported = Ogre::MeshManager::getSingleton().createByImportingV1( CORE::CString( meshName ) + "V2", Ogre::ResourceGroupManager::DEFAULT_RESOURCE_GROUP_NAME,
                                                                                         source.get(), false, false, false );
        imported->setVertexBufferPolicy( Ogre::BT_DEFAULT, true );
        imported->setIndexBufferPolicy( Ogre::BT_DEFAULT, true );
        imported->load();
        Ogre::MeshSerializer serializer( Ogre::Root::getSingleton().getRenderSystem()->getVaoManager() );
        serializer.exportMesh( imported.get(), path.STL_String() );
        imported.reset();
        Ogre::MeshManager::getSingleton().remove( CORE::CString( meshName ) + "V2" );
        source.reset();
        Ogre::v1::MeshManager::getSingleton().remove( CORE::CString( meshName ) + "V1" );
        written = true;
    }
    catch ( const std::exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteHorizontalQuadMesh: " << e.what() );
    }
    return written;
}

/** The ground (x and z from -5 to 5 at ShadowGroundY) and a caster (2 by 2 at ShadowCasterY over the origin) as mesh files */
bool
WriteShadowTestFiles( const CORE::CString& dir )
{GUCEF_TRACE;

    if ( !CORE::CreatePathDirectories( dir + "/" ) || !StartEngine() )
        return false;
    const bool written = WriteHorizontalQuadMesh( dir + "/ground.mesh", "ShadowTestGround", 0.0f, ShadowGroundY, 0.0f, ShadowGroundHalf ) &&
                         WriteHorizontalQuadMesh( dir + "/caster.mesh", "ShadowTestCaster", 0.0f, ShadowCasterY, 0.0f, ShadowCasterHalf );
    StopEngine();
    return written && CORE::FileExists( dir + "/ground.mesh" ) && CORE::FileExists( dir + "/caster.mesh" );
}

/** One directional light from the +x side at 45 degrees elevation, in the world, no specular and some ambient, that casts shadows or not */
CStageLightRig
MakeShadowTestRig( bool shadows )
{GUCEF_TRACE;

    CStageLightRig rig;
    rig.name = "ShadowSun";
    rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = 0.15f;
    rig.shadows = shadows;
    rig.shadowMapSize = 2048;
    SStageLight keyLight;
    keyLight.name = "KeyLight";
    keyLight.type = SStageLight::LIGHTTYPE_DIRECTIONAL;
    keyLight.space = SStageLight::LIGHTSPACE_WORLD;
    keyLight.azimuthDegrees = 90.0f;
    keyLight.elevationDegrees = 45.0f;
    keyLight.intensity = 0.85f;
    keyLight.specularFactor = 0.0f;
    keyLight.castShadows = true;
    rig.AddLight( keyLight );
    return rig;
}

/** Looks straight down at the origin from ShadowCameraY: the image right is +x and the image up is -z */
void
PlaceCameraAbove( Ogre::Camera* camera )
{GUCEF_TRACE;

    Ogre::SceneNode* node = camera->getParentSceneNode();
    node->setPosition( 0.0f, ShadowCameraY, 0.0f );
    node->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
}

/** The pixel of a point of the ground seen from PlaceCameraAbove() in a view of the size in pixels, whose left edge is at 'left' */
void
GroundPixelOf( const Ogre::Camera* camera, Float32 x, Float32 z, Float32 left, Float32 width, Float32 height, Int32& px, Int32& py )
{GUCEF_TRACE;

    const Float32 depth = ShadowCameraY - ShadowGroundY;
    const Float32 tanHalf = tanf( 0.5f * camera->getFOVy().valueRadians() );
    const Float32 aspect = width / height;
    px = (Int32) ( left + 0.5f * width * ( 1.0f + ( x / depth ) / ( tanHalf * aspect ) ) + 0.5f );
    py = (Int32) ( 0.5f * height * ( 1.0f + ( z / depth ) / tanHalf ) + 0.5f );
}

/**
 *  The shadow of the caster falls on the ground in -x: the quad of the caster (x and z within 1 of the origin) at ShadowCasterY travels
 *  (ShadowCasterY - ShadowGroundY) in x down to the ground, so it covers x from -4.5 to -2.5 and z from -1 to 1. The points are inside of it
 *  by 0.3 and clear of what the caster covers in the picture
 */
const Float32 ShadowedPoints[ 5 ][ 2 ] = { { -3.5f, 0.0f }, { -4.2f, -0.7f }, { -4.2f, 0.7f }, { -2.8f, -0.7f }, { -2.8f, 0.7f } };
/** The points of the shadow that a view of half the width of the surface shows: its horizontal reach at the ground is 3.6 */
const Float32 ShadowedPointsNarrow[ 4 ][ 2 ] = { { -3.3f, 0.0f }, { -3.0f, 0.0f }, { -2.8f, -0.7f }, { -2.8f, 0.7f } };
/** Points of the ground that the keyLight reaches */
const Float32 LitPoints[ 3 ][ 2 ] = { { 3.0f, 0.0f }, { 0.0f, 3.5f }, { 1.5f, -3.5f } };

/**
 *  A keyLight that casts a shadow of a caster over a ground: the picture with shadows is as bright as the one without where the keyLight reaches
 *  the ground, and darker in the whole shadow of the caster, also where the shadow is at the edge of the content. The same in two views
 *  and in the picture of the capture target, and without the capability the shadows are not drawn.
 */
static void
TestShadowsOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage shadows on a " ) + rendererName + " window: the shadow of a caster darkens the ground where the geometry says, up to the edge of the content, and leaves the lit ground as it is; in two views, in the capture target, with a rig that turns them off and with the capability off the ground is lit alike";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteShadowTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CViewTestWindow window( rendererName, renderSystemPlugin );
            if ( !window.Open( 192, 144, skipReason ) )
                skipped = true;
            else
            {
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage = window.GetStage();
                ASSERT_TRUE( window.GetBackend().GetCapabilities().Has( CStageCapabilities::CAPABILITY_SHADOWS ) );
                ASSERT_TRUE( window.GetBackend().GetResourceLocations().AddLocation( ShadowTestGroup, ResourceTestMount, true ) );
                stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                CIStageModel* ground = stage.CreateModel();
                CIStageModel* caster = stage.CreateModel();
                ASSERT_TRUE( GUCEF_NULL != ground && GUCEF_NULL != caster );
                CORE::CString problem;
                ASSERT_TRUE( ground->Load( ShadowTestGroup, "ground.mesh", GUCEF_NULL, problem ) );
                ASSERT_TRUE( caster->Load( ShadowTestGroup, "caster.mesh", GUCEF_NULL, problem ) );
                PlaceCameraAbove( stage.GetCamera() );

                // no shadows: the ground has the one brightness everywhere the keyLight reaches it
                stage.SetLightRig( MakeShadowTestRig( false ) );
                ASSERT_TRUE( !stage.AreShadowsActive() && 0 == stage.GetShadowCasterCount() );
                IMAGE::TPixelMapPtr off, on;
                ASSERT_TRUE( window.Capture( off ) );
                Int32 px = 0, py = 0;
                GroundPixelOf( stage.GetCamera(), LitPoints[ 0 ][ 0 ], LitPoints[ 0 ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                const Int32 litBrightness = BrightnessOf( off, px, py );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext shadows: the ground without shadows is " << litBrightness << " at " << px << "," << py );
                ASSERT_TRUE( litBrightness > 60 );
                for ( UInt32 i=0; i<5; ++i )
                {
                    GroundPixelOf( stage.GetCamera(), ShadowedPoints[ i ][ 0 ], ShadowedPoints[ i ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                    ASSERT_TRUE( abs( BrightnessOf( off, px, py ) - litBrightness ) <= 4 );
                }

                // shadows: the ground in the shadow is dark, the rest of it is as it was
                stage.SetLightRig( MakeShadowTestRig( true ) );
                ASSERT_TRUE( stage.AreShadowsActive() && 1 == stage.GetShadowCasterCount() && !stage.GetShadowNodeName().IsNULLOrEmpty() );
                ASSERT_TRUE( window.Capture( on ) );
                for ( UInt32 i=0; i<5; ++i )
                {
                    GroundPixelOf( stage.GetCamera(), ShadowedPoints[ i ][ 0 ], ShadowedPoints[ i ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext shadows: shadow point " << i << " at " << px << "," << py << " is " << BrightnessOf( on, px, py ) << ", " << BrightnessOf( off, px, py ) << " without shadows" );
                    ASSERT_TRUE( BrightnessOf( on, px, py ) + 50 < BrightnessOf( off, px, py ) );
                }
                for ( UInt32 i=0; i<3; ++i )
                {
                    GroundPixelOf( stage.GetCamera(), LitPoints[ i ][ 0 ], LitPoints[ i ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext shadows: lit point " << i << " at " << px << "," << py << " is " << BrightnessOf( on, px, py ) << ", " << BrightnessOf( off, px, py ) << " without shadows" );
                    ASSERT_TRUE( abs( BrightnessOf( on, px, py ) - BrightnessOf( off, px, py ) ) <= 6 );
                }

                // the shadow is as dark as the ambient light leaves it: the keyLight does not reach it at all
                GroundPixelOf( stage.GetCamera(), ShadowedPoints[ 0 ][ 0 ], ShadowedPoints[ 0 ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                const Int32 ambientBrightness = (Int32) ( MATH::LinearToSrgb( MakeShadowTestRig( true ).ambient[ 0 ] ) * 255.0f + 0.5f );
                ASSERT_TRUE( abs( BrightnessOf( on, px, py ) - ambientBrightness ) <= 4 );

                // the format and the bias of the maps count from the next rig on, and the shadow stays where it is
                const CORE::CString nodeName = stage.GetShadowNodeName();
                window.GetBackend().SetShadowTextureFormat( STAGESHADOWFORMAT_DEPTH16 );
                window.GetBackend().SetShadowCasterDepthBias( -1.5f, -5.0f );
                ASSERT_TRUE( 16 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::GetDepthBits() );
                stage.SetLightRig( MakeShadowTestRig( true ) );
                ASSERT_TRUE( stage.AreShadowsActive() && nodeName != stage.GetShadowNodeName() );
                IMAGE::TPixelMapPtr coarse;
                ASSERT_TRUE( window.Capture( coarse ) );
                window.GetBackend().SetShadowTextureFormat( STAGESHADOWFORMAT_DEPTH32F );
                window.GetBackend().SetShadowCasterDepthBias( -1.0f, -4.0f );
                ASSERT_TRUE( 32 == ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageShadows::GetDepthBits() );
                stage.SetLightRig( MakeShadowTestRig( true ) );
                for ( UInt32 i=0; i<5; ++i )
                {
                    GroundPixelOf( stage.GetCamera(), ShadowedPoints[ i ][ 0 ], ShadowedPoints[ i ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                    ASSERT_TRUE( abs( BrightnessOf( coarse, px, py ) - BrightnessOf( on, px, py ) ) <= 12 );
                }
                GroundPixelOf( stage.GetCamera(), LitPoints[ 0 ][ 0 ], LitPoints[ 0 ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                ASSERT_TRUE( abs( BrightnessOf( coarse, px, py ) - litBrightness ) <= 6 );

                // two views of the same camera: the shadow is in both
                CWorkbenchViewLayout two;
                CWorkbenchViewLayout::SCell cell;
                cell.left = 0.0f; cell.top = 0.0f; cell.width = 0.5f; cell.height = 1.0f;
                two.AddCell( cell );
                cell.left = 0.5f;
                two.AddCell( cell );
                ASSERT_TRUE( stage.SetViewLayout( two ) );
                PlaceCameraAbove( stage.GetViewCamera( 0 ) );
                PlaceCameraAbove( stage.GetViewCamera( 1 ) );
                ASSERT_TRUE( window.Capture( on ) );
                for ( UInt32 view=0; view<2; ++view )
                {
                    GroundPixelOf( stage.GetCamera(), LitPoints[ 0 ][ 0 ], LitPoints[ 0 ][ 1 ], view * 96.0f, 96.0f, 144.0f, px, py );
                    const Int32 litInView = BrightnessOf( on, px, py );
                    ASSERT_TRUE( abs( litInView - litBrightness ) <= 8 );
                    for ( UInt32 i=0; i<4; ++i )
                    {
                        GroundPixelOf( stage.GetCamera(), ShadowedPointsNarrow[ i ][ 0 ], ShadowedPointsNarrow[ i ][ 1 ], view * 96.0f, 96.0f, 144.0f, px, py );
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext shadows: view " << view << " shadow point " << i << " at " << px << "," << py << " is " << BrightnessOf( on, px, py ) << ", lit " << litInView );
                        ASSERT_TRUE( BrightnessOf( on, px, py ) + 50 < litInView );
                    }
                }
                ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeSingle() ) );
                PlaceCameraAbove( stage.GetCamera() );

                // a rig without shadows draws the picture without them again, and a rig with shadows draws them again
                stage.SetLightRig( MakeShadowTestRig( false ) );
                ASSERT_TRUE( !stage.AreShadowsActive() && stage.GetShadowNodeName().IsNULLOrEmpty() );
                ASSERT_TRUE( window.Capture( on ) );
                GroundPixelOf( stage.GetCamera(), ShadowedPoints[ 0 ][ 0 ], ShadowedPoints[ 0 ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                ASSERT_TRUE( abs( BrightnessOf( on, px, py ) - litBrightness ) <= 4 );
                stage.SetLightRig( MakeShadowTestRig( true ) );
                ASSERT_TRUE( stage.AreShadowsActive() );
                ASSERT_TRUE( window.Capture( on ) );
                ASSERT_TRUE( BrightnessOf( on, px, py ) + 50 < litBrightness );

                // the capture target draws them too, from the camera of the stage
                CIStageCaptureTarget* target = stage.GetCaptureTarget( 192, 144 );
                ASSERT_TRUE( GUCEF_NULL != target );
                target->CopyMainCamera( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
                target->SetVisibilityMask( CStageVisibilityMask::GetCaptureMask( false ) );
                ASSERT_TRUE( target->SetTileRect( 192, 144 ) );
                target->SetClearColour( 0.0f, 0.0f, 0.0f );
                CCaptureTargetRenderCallback capture( stage );
                IMAGE::TPixelMapPtr photo;
                ASSERT_TRUE( capture.Capture( window.GetBackend(), window.GetWindow(), photo ) );
                GroundPixelOf( stage.GetCamera(), LitPoints[ 0 ][ 0 ], LitPoints[ 0 ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                const Float32 photoLit = static_cast< const Float32* >( photo->GetDataPtr() )[ ( (size_t) py * 192 + px ) * 4 + 1 ];
                for ( UInt32 i=0; i<5; ++i )
                {
                    GroundPixelOf( stage.GetCamera(), ShadowedPoints[ i ][ 0 ], ShadowedPoints[ i ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                    const Float32 photoShadowed = static_cast< const Float32* >( photo->GetDataPtr() )[ ( (size_t) py * 192 + px ) * 4 + 1 ];
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext shadows: capture target shadow point " << i << " is " << photoShadowed << ", lit " << photoLit );
                    ASSERT_TRUE( photoShadowed < photoLit * 0.7f );
                }

                // a picture in tiles has the shadow of the untiled one, up to the seam: the maps are fitted to the whole picture for every tile
                {
                    CStageCameraState lens;
                    target->GetCameraState( lens );
                    const Float32 top = lens.GetNearClip() * tanf( 0.5f * lens.GetFieldOfViewDegrees() * 0.017453292519943295f );
                    const Float32 right = top * 192.0f / 144.0f;
                    target->SetFrustumExtents( -right, right, top, -top );
                    IMAGE::TPixelMapPtr whole;
                    ASSERT_TRUE( capture.Capture( window.GetBackend(), window.GetWindow(), whole ) );
                    // the rows of the shadow (z from -1 to 1) are on both sides of the horizontal cut
                    ASSERT_TRUE( target->SetTileRect( 96, 72 ) );
                    UInt32 differences[ 2 ] = { 0, 0 };
                    for ( UInt32 run=0; run<2; ++run )
                    {
                        for ( UInt32 t=0; t<4; ++t )
                        {
                            const UInt32 column = t % 2;
                            const UInt32 row = t / 2;
                            target->ResetFrustumExtents();
                            if ( 0 == run )
                                target->SetPictureExtents( -right, right, top, -top );
                            target->SetFrustumExtents( -right + right * (Float32) column, right * (Float32) column, top - top * (Float32) row, -top * (Float32) row );
                            IMAGE::TPixelMapPtr tile;
                            ASSERT_TRUE( capture.Capture( window.GetBackend(), window.GetWindow(), tile ) && 96 == tile->GetWidthInPixels() && 72 == tile->GetHeightInPixels() );
                            for ( UInt32 y=0; y<72; ++y )
                                for ( UInt32 x=0; x<96; ++x )
                                {
                                    const Float32* a = static_cast< const Float32* >( tile->GetDataPtr() ) + ( (size_t) y * 96 + x ) * 4;
                                    const Float32* b = static_cast< const Float32* >( whole->GetDataPtr() ) + ( (size_t) ( y + 72 * row ) * 192 + x + 96 * column ) * 4;
                                    if ( fabsf( a[ 0 ] - b[ 0 ] ) > 0.02f || fabsf( a[ 1 ] - b[ 1 ] ) > 0.02f || fabsf( a[ 2 ] - b[ 2 ] ) > 0.02f )
                                        ++differences[ run ];
                                }
                        }
                    }
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext shadows: four tiles differ from the untiled picture in " << differences[ 0 ] << " pixels, in " << differences[ 1 ] << " with the maps fitted per tile" );
                    ASSERT_TRUE( differences[ 0 ] <= 8 );
                    target->ResetFrustumExtents();
                    ASSERT_TRUE( target->SetTileRect( 192, 144 ) );
                }

                // a second light that casts: a spot light takes a second map, a point light none
                CStageLightRig spotRig = MakeShadowTestRig( true );
                SStageLight spot;
                spot.name = "Spot";
                spot.type = SStageLight::LIGHTTYPE_SPOT;
                spot.space = SStageLight::LIGHTSPACE_WORLD;
                spot.azimuthDegrees = 0.0f;
                spot.elevationDegrees = 80.0f;
                spot.distance = 2.0f;
                spot.intensity = 0.3f;
                spot.castShadows = true;
                ASSERT_TRUE( spotRig.AddLight( spot ) );
                spot.name = "Point";
                spot.type = SStageLight::LIGHTTYPE_POINT;
                ASSERT_TRUE( spotRig.AddLight( spot ) );
                stage.SetLightRig( spotRig );
                ASSERT_TRUE( stage.AreShadowsActive() && 2 == stage.GetShadowCasterCount() );
                ASSERT_TRUE( window.Capture( on ) );
                ASSERT_TRUE( capture.Capture( window.GetBackend(), window.GetWindow(), photo ) );
                stage.SetLightRig( MakeShadowTestRig( true ) );
                ASSERT_TRUE( 1 == stage.GetShadowCasterCount() );
                ASSERT_TRUE( window.Capture( on ) );

                stage.DestroyObject( ground );
                stage.DestroyObject( caster );
            }
        }
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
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

/**
 *  With the capability off the stage draws no shadows whatever the rig says: the ground is lit alike.
 */
static void
TestShadowsSwitchedOffOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage shadows on a " ) + rendererName + " window with GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS off: the backend has no capability shadows and the ground is lit alike under a rig that asks for shadows";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteShadowTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        bool skipped = false;
        CORE::CString skipReason;
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS", "0" );
        try
        {
            CViewTestWindow window( rendererName, renderSystemPlugin );
            if ( !window.Open( 192, 144, skipReason ) )
                skipped = true;
            else
            {
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage = window.GetStage();
                ASSERT_TRUE( !window.GetBackend().GetCapabilities().Has( CStageCapabilities::CAPABILITY_SHADOWS ) );
                ASSERT_TRUE( window.GetBackend().GetResourceLocations().AddLocation( ShadowTestGroup, ResourceTestMount, true ) );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                CIStageModel* ground = stage.CreateModel();
                CIStageModel* caster = stage.CreateModel();
                ASSERT_TRUE( GUCEF_NULL != ground && GUCEF_NULL != caster );
                CORE::CString problem;
                ASSERT_TRUE( ground->Load( ShadowTestGroup, "ground.mesh", GUCEF_NULL, problem ) );
                ASSERT_TRUE( caster->Load( ShadowTestGroup, "caster.mesh", GUCEF_NULL, problem ) );
                PlaceCameraAbove( stage.GetCamera() );
                stage.SetLightRig( MakeShadowTestRig( true ) );
                ASSERT_TRUE( !stage.AreShadowsActive() && 0 == stage.GetShadowCasterCount() && stage.GetShadowNodeName().IsNULLOrEmpty() );
                IMAGE::TPixelMapPtr pixels;
                ASSERT_TRUE( window.Capture( pixels ) );
                Int32 px = 0, py = 0;
                GroundPixelOf( stage.GetCamera(), LitPoints[ 0 ][ 0 ], LitPoints[ 0 ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                const Int32 litBrightness = BrightnessOf( pixels, px, py );
                for ( UInt32 i=0; i<5; ++i )
                {
                    GroundPixelOf( stage.GetCamera(), ShadowedPoints[ i ][ 0 ], ShadowedPoints[ i ][ 1 ], 0.0f, 192.0f, 144.0f, px, py );
                    ASSERT_TRUE( abs( BrightnessOf( pixels, px, py ) - litBrightness ) <= 4 );
                }
                stage.DestroyObject( ground );
                stage.DestroyObject( caster );
            }
        }
        catch ( ... )
        {
            CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS", "" );
            vfs.UnmountArchiveByName( ResourceTestArchive );
            RemoveResourceTestDir();
            throw;
        }
        CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_SHADOWS", "" );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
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

}

/*-------------------------------------------------------------------------*/

namespace {

const CORE::CString BuiltTestGroup = "ogrenextstagebuilt";

/** The number of meshes of the v2 mesh manager, without the ones that OgreNext made for itself before */
size_t
CountV2Meshes( void )
{GUCEF_TRACE;

    size_t count = 0;
    Ogre::ResourceManager::ResourceMapIterator meshes = Ogre::MeshManager::getSingleton().getResourceIterator();
    while ( meshes.hasMoreElements() )
    {
        meshes.getNext();
        ++count;
    }
    return count;
}

}

/*-------------------------------------------------------------------------*/

/**
 *  A source model on the backend, which does not load source formats itself: read by the importer of the converter and built in memory by
 *  the cooker
 */
static void
TestModelsBuiltInMemory( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage models: a source model is refused with what to do while the cooker is not loaded, and is built in memory by the cooker otherwise, with its geometry, material and description, held while the next one loads, and gone from the mesh manager after it is unloaded" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteResourceTestText( dir + "/pair.gltf", BuiltTestGltf ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        const CORE::CString source = ResourceTestMount + "/pair.gltf";

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            ASSERT_TRUE( CSourceModelReader::IsNeeded( *backend, source ) );
            ASSERT_FALSE( CSourceModelReader::IsNeeded( *backend, ResourceTestMount + "/pair.mesh" ) );
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( BuiltTestGroup, ResourceTestMount, true ) );
            CIWorkbenchStage* stage = backend->CreateStage( "BuiltTest" );
            ASSERT_TRUE( GUCEF_NULL != stage && stage->Initialize( 64, 64 ) );
            if ( GUCEF_NULL != stage )
            {
                CModelView* view = GUCEF_NEW CModelView( *stage );
                CORE::CString problem;

                // without the cooker
                ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-gltf", "assetpluginGLTF", "GucefGenericPlugin" ) );
                {
                    ASSETCONVERTER::CAssetScene scene;
                    ASSERT_FALSE( CSourceModelReader::Read( source, "ogrenext", GUCEF_NULL, scene, problem ) );
                    ASSERT_TRUE( problem.HasSubstr( "Convert for OgreNext to view" ) >= 0 );
                    problem.Clear();
                    ASSERT_FALSE( view->LoadBuilt( scene, "pair.gltf", problem ) || view->IsLoaded() );
                    ASSERT_FALSE( problem.IsNULLOrEmpty() );
                    ASSERT_FALSE( CAssetCapture::LoadModelSource( *view, *backend, source, BuiltTestGroup, "pair.gltf", problem ) );
                }

                ASSERT_TRUE( LoadPlugin( "ogrenextstagetest-cooker", "assetcookerOGRENEXT", "GucefGenericPlugin" ) );
                const size_t meshCount = CountV2Meshes();
                {
                    ASSETCONVERTER::CAssetScene scene;
                    ASSERT_TRUE( CSourceModelReader::Read( source, "ogrenext", GUCEF_NULL, scene, problem ) );
                    ASSERT_TRUE( 1 == scene.meshes.size() && 1 == scene.meshes[ 0 ].subMeshes.size() );
                    ASSERT_TRUE( view->LoadBuilt( scene, "pair.gltf", problem ) );
                    // a scene without geometry
                    ASSETCONVERTER::CAssetScene empty;
                    CIStageModel* other = stage->CreateModel();
                    CORE::CDataNode options;
                    options.SetAttribute( "name", "empty" );
                    CORE::CString reason;
                    ASSERT_FALSE( other->LoadBuilt( empty, options, reason ) || other->IsLoaded() );
                    ASSERT_FALSE( reason.IsNULLOrEmpty() );
                    stage->DestroyObject( other );
                }
                ASSERT_TRUE( view->IsLoaded() && CountV2Meshes() == meshCount + 1 );
                const SMeshStatistics& statistics = view->GetStatistics();
                ASSERT_TRUE( 1 == statistics.subMeshCount && 6 == statistics.vertexCount && 2 == statistics.triangleCount && !statistics.hasSkeleton );
                ASSERT_TRUE( Near( statistics.boundsMin[ 0 ], 0.0f, 0.001f ) && Near( statistics.boundsMax[ 0 ], 4.0f, 0.001f ) && Near( statistics.boundsMax[ 1 ], 2.0f, 0.001f ) );
                ASSERT_TRUE( view->GetStageModel().GetSourceDescription() == CSourceModelReader::GetSourceDescription( "ogrenext" ) );
                ASSERT_TRUE( view->GetStageModel().GetSourceDescription().HasSubstr( "built in memory by the OgreNext cooker" ) >= 0 );
                ASSERT_FALSE( view->GetStageModel().IsMadeByApplication() );

                // the model that is shown is held until the next one is there
                view->GetStageModel().HoldOnUnload();
                ASSERT_TRUE( CAssetCapture::LoadModelSource( *view, *backend, source, BuiltTestGroup, "pair.gltf", problem ) );
                ASSERT_TRUE( view->IsLoaded() && view->GetStageModel().HasHeld() && CountV2Meshes() == meshCount + 2 );
                view->GetStageModel().ReleaseHeld();
                ASSERT_TRUE( view->IsLoaded() && !view->GetStageModel().HasHeld() && CountV2Meshes() == meshCount + 1 );
                view->Unload();
                ASSERT_TRUE( !view->IsLoaded() && CountV2Meshes() == meshCount );
                GUCEF_DELETE view;
                backend->DestroyStage( stage );
            }
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        UnloadPlugin( "ogrenextstagetest-cooker" );
        UnloadPlugin( "ogrenextstagetest-gltf" );
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------*/

static UInt32
CountObjectsOfName( const CStageSceneTree& tree, const CORE::CString& name )
{GUCEF_TRACE;

    UInt32 count = 0;
    for ( UInt32 n=0; n<tree.GetNodeCount(); ++n )
    {
        const CStageSceneNodeInfo* node = tree.GetNodeByIndex( n );
        for ( UInt32 o=0; GUCEF_NULL != node && o<(UInt32) node->GetObjects().size(); ++o )
            count += node->GetObjects()[ o ].GetName() == name ? 1 : 0;
    }
    return count;
}

/*-------------------------------------------------------------------------*/

/** A cooked scene: the meshes are named from the folder above the pack, and the document of the cooker beside the scene names a prefab */
/** A picture of 8 x 8 texels of one colour, as a DDS file without compression */
bool
WriteTerrainTestPicture( const CORE::CString& path, UInt8 r, UInt8 g, UInt8 b, UInt8 a )
{GUCEF_TRACE;

    const UInt32 header[ 32 ] = { 0x20534444, 124, 0x100F, 8, 8, 32, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 32, 0x41, 0, 32, 0x000000FF, 0x0000FF00, 0x00FF0000, 0xFF000000, 0x1000, 0, 0, 0, 0 };
    GUCEF::vector< UInt8 > bytes;
    for ( UInt32 h=0; h<32; ++h )
        for ( UInt32 i=0; i<4; ++i )
            bytes.push_back( (UInt8) ( header[ h ] >> ( 8 * i ) ) );
    for ( UInt32 t=0; t<64; ++t )
    {
        bytes.push_back( r );
        bytes.push_back( g );
        bytes.push_back( b );
        bytes.push_back( a );
    }
    return WriteResourceTestFile( path, &bytes[ 0 ], (UInt32) bytes.size() );
}

/** A scene whose node at (10, 5, 20) names a level red terrain of 16 x 16 metres that begins at x = -6 */
bool
WriteTerrainTestFiles( const CORE::CString& dir )
{GUCEF_TRACE;

    GUCEF::vector< UInt8 > heights( 9 * 9 * 2, 0 );
    return WriteResourceTestFile( dir + "/land/land.r16", &heights[ 0 ], (UInt32) heights.size() ) &&
           WriteTerrainTestPicture( dir + "/land/red.dds", 255, 0, 0, 0 ) && WriteTerrainTestPicture( dir + "/land/normal.dds", 128, 128, 255, 128 ) &&
           WriteResourceTestText( dir + "/land/land.gupterrain.json",
                                  "{ \"format\": \"gupterrain\", \"version\": 1, \"name\": \"Land\", \"spacing\": 2.0, \"pageQuads\": 8, \"pagesX\": 1, \"pagesZ\": 1,\n"
                                  "  \"heights\": { \"file\": \"land/land.r16\", \"columns\": 9, \"rows\": 9, \"scale\": 0.01, \"bias\": 0.0 },\n"
                                  "  \"layers\": [ { \"name\": \"Red\", \"albedoSpecular\": \"land/red.dds\", \"normalHeight\": \"land/normal.dds\", \"repeat\": 4.0 } ],\n"
                                  "  \"pages\": [ { \"x\": 0, \"z\": 0, \"layers\": [ 0 ], \"blend\": [] } ] }\n" ) &&
           WriteResourceTestText( dir + "/land/land.scene.json",
                                  "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
                                  "  \"scene_nodes\" : [\n"
                                  "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"LandRoot\", \"parent_id\" : 0 } },\n"
                                  "    { \"node\" : { \"name\" : \"Ground\", \"parent_id\" : 0, \"position\" : [ 10.0, 5.0, 20.0 ] } } ] }\n" ) &&
           WriteResourceTestText( dir + "/land/land.scene.gucef.json",
                                  "{ \"version\" : 1, \"nodes\" : { \"Ground\" : { \"userData\" : { \"terrain\" : \"land/land.gupterrain.json\", \"terrainOffsetX\" : -16 } } } }" );
}

/*-------------------------------------------------------------------------*/

static void
TestTerrainOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage scenes on a " ) + rendererName + " window: the terrain that a node names is drawn, is in the bounds of the scene, and its switch leaves it out";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const ERenderWindowMode mode = GetRenderWindowMode();
        if ( RENDERWINDOWMODE_NONE == mode )
            GUCEF_TESTFW_SKIP( "no window mode: GUCEF_TEST_RENDER_GPU=0 or no GUCEF_TEST_X11_WINDOWS=1 on a display" );

        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( WriteTerrainTestFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CRenderSystems systems;
            if ( !systems.SetUp( rendererName, renderSystemPlugin, mode, skipReason ) )
                skipped = true;
            GUI::TWindowContextPtr window;
            if ( !skipped )
            {
                window = MakeRenderWindow( rendererName, mode );
                if ( window.IsNULL() )
                {
                    skipped = true;
                    skipReason = "the window cannot be made on this system";
                }
            }
            if ( !skipped )
            {
                ASSERT_TRUE( AddModulePlugin( "ogrenextstagetest-json", "dstorepluginJSONPARSER" ) );
                CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
                ASSERT_TRUE( GUCEF_NULL != backend );
                ASSERT_TRUE( backend->GetResourceLocations().AddLocation( SceneTestGroup, ResourceTestMount, true ) );
                CIWorkbenchStage* madeStage = backend->CreateStage( "TerrainTest" );
                ASSERT_TRUE( GUCEF_NULL != madeStage );
                {
                    CIWorkbenchStage& stage = *madeStage;
                    CStageRenderCallback capture( stage );
                    ASSERT_TRUE( stage.Initialize( 128, 128 ) );
                    stage.SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                    stage.SetGridVisible( false );
                    stage.SetAxesVisible( false );
                    ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* ogreStage = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( &stage );
                    CStageLightRig rig;
                    rig.name = "Headlight";
                    rig.ambient[ 0 ] = rig.ambient[ 1 ] = rig.ambient[ 2 ] = 0.0f;
                    SStageLight light;
                    light.name = "Head";
                    light.type = SStageLight::LIGHTTYPE_DIRECTIONAL;
                    light.space = SStageLight::LIGHTSPACE_CAMERA;
                    light.azimuthDegrees = 0.0f;
                    light.elevationDegrees = 0.0f;
                    light.specularFactor = 0.0f;
                    light.castShadows = false;
                    ASSERT_TRUE( rig.AddLight( light ) );
                    stage.SetLightRig( rig );

                    // the camera looks down on the middle of the terrain
                    Ogre::SceneNode* const eye = ogreStage->GetCamera()->getParentSceneNode();
                    eye->setPosition( 2.0f, 30.0f, 28.0f );
                    eye->setOrientation( Ogre::Quaternion( Ogre::Degree( -90.0f ), Ogre::Vector3::UNIT_X ) );
                    CIStageScene* scene = stage.CreateScene();
                    ASSERT_TRUE( GUCEF_NULL != scene );
                    CORE::CString problem;
                    ASSERT_TRUE( scene->Load( SceneTestGroup, "land/land.scene.json", problem ) );
                    const CORE::CString::StringVector& problems = scene->GetTerrainProblems();
                    for ( size_t p=0; p<problems.size(); ++p )
                        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "Terrain problem: " << problems[ p ] );
                    ASSERT_TRUE( 1 == scene->GetTerrainCount() && problems.empty() );
                    GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
                    ASSERT_TRUE( scene->GetWorldBounds( bounds ) );
                    ASSERT_TRUE( bounds.min.x > -6.1f && bounds.min.x < -5.9f && bounds.max.x > 9.9f && bounds.max.x < 10.1f && bounds.min.z > 19.9f && bounds.max.z < 36.1f );
                    scene->Update( 0.1f );
                    IMAGE::TPixelMapPtr pixels;
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    const UInt8* const texels = static_cast< const UInt8* >( pixels->GetDataPtr() );
                    const UInt8* const middle = texels + ( 64 * pixels->GetWidthInPixels() + 64 ) * pixels->GetNumberOfChannelsPerPixel();
                    GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "The middle of the terrain is " << (UInt32) middle[ 0 ] << " " << (UInt32) middle[ 1 ] << " " << (UInt32) middle[ 2 ] );
                    ASSERT_TRUE( middle[ 0 ] > 100 && middle[ 1 ] < 60 && middle[ 2 ] < 60 );
                    ASSERT_TRUE( PixelIs( pixels, 3, 3, 51, 102, 153, 3 ) );
                    scene->Unload();
                    ASSERT_TRUE( 0 == scene->GetTerrainCount() );

                    CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_TERRAINS", "off" );
                    ASSERT_TRUE( scene->Load( SceneTestGroup, "land/land.scene.json", problem ) && 0 == scene->GetTerrainCount() && scene->GetTerrainProblems().empty() );
                    CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_TERRAINS", "" );
                    ASSERT_TRUE( capture.Capture( *backend, window, pixels ) );
                    ASSERT_TRUE( PixelIs( pixels, 64, 64, 51, 102, 153, 3 ) );
                }
                backend->DestroyStage( madeStage );
                UnloadPlugin( "ogrenextstagetest-json" );
            }
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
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
TestSceneWithTheDocumentOfTheCooker( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_TESTCASE( "OgreNext stage scenes: a cooked scene shows the prefabs that its document next to it names and its decals, counts the prefabs, reports one that is missing, keeps the ambient light of the stage, and leaves nothing behind" )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        const char* const yard =
            "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
            "  \"scene_nodes\" : [\n"
            "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"YardRoot\", \"parent_id\" : 0 } },\n"
            "    { \"node\" : { \"name\" : \"Gate\", \"parent_id\" : 0, \"position\" : [ 10.0, 0.0, 0.0 ] } },\n"
            "    { \"node\" : { \"name\" : \"Ruin\", \"parent_id\" : 0 } } ],\n"
            "  \"decals\" : [ { \"diffuse_raw\" : [ \"yard.decalcolours.oitd\", 1 ], \"movable_object\" : { \"name\" : \"Stain\", \"parent_node_id\" : 1 } } ],\n"
            "  \"scene\" : { \"ambient\" : [ [ 0.5, 0.25, 0.125, 1.0 ], [ 0.5, 0.25, 0.125, 1.0 ], [ 0.0, 1.0, 0.0 ], 1.0 ], \"decals_diffuse_raw\" : \"yard.decalcolours.oitd\" } }\n";
        const char* const post =
            "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
            "  \"scene_nodes\" : [\n"
            "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"PostRoot\", \"parent_id\" : 0 } },\n"
            "    { \"node\" : { \"name\" : \"Post\", \"parent_id\" : 0 } } ],\n"
            "  \"items\" : [ { \"mesh\" : \"pack/v2/two.mesh\", \"movable_object\" : { \"name\" : \"PostItem\", \"parent_node_id\" : 1 } } ] }\n";
        ASSERT_TRUE( WriteModelTestFiles( dir + "/pack/v2" ) && WriteResourceTestText( dir + "/pack/yard.scene.json", yard ) && WriteResourceTestText( dir + "/pack/post.scene.json", post ) );
        ASSERT_TRUE( WriteResourceTestText( dir + "/pack/yard.scene.gucef.json",
                                            "{ \"version\" : 1, \"nodes\" : { \"Gate\" : { \"prefabScene\" : \"pack/post.scene.json\" }, \"Ruin\" : { \"prefabScene\" : \"pack/gone.scene.json\", \"userData\" : { \"wind\" : \"2 1 0 0 0 0\" } } } }" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );

        ASSERT_TRUE( StartEngine() );
        ASSERT_TRUE( AddModulePlugin( "ogrenextstagetest-json", "dstorepluginJSONPARSER" ) );
        ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
        CIWorkbenchStageBackend* backend = Registry().TryGet( "ogrenext" );
        ASSERT_TRUE( GUCEF_NULL != backend );
        if ( GUCEF_NULL != backend )
        {
            ASSERT_TRUE( backend->GetResourceLocations().AddLocation( SceneTestGroup, ResourceTestMount, true ) );
            ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) && MakeUnlitColour( ModelTestGreen, "0 1 0 1" ) );
            CIWorkbenchStage* stage = backend->CreateStage( "CookedSceneTest" );
            ASSERT_TRUE( GUCEF_NULL != stage && stage->Initialize( 64, 64 ) );
            CIStageScene* scene = GUCEF_NULL == stage ? GUCEF_NULL : stage->CreateScene();
            ASSERT_TRUE( GUCEF_NULL != scene );
            if ( GUCEF_NULL != scene )
            {
                // an array of two slices for the decals
                Ogre::Image2 slices;
                slices.createEmptyImage( 4, 4, 2, Ogre::TextureTypes::Type2DArray, Ogre::PFG_RGBA8_UNORM_SRGB );
                slices.save( ( dir + "/pack/yard.decalcolours.oitd" ).STL_String(), 0, 1 );
                Ogre::SceneManager* sceneManager = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( stage )->GetSceneManager();
                const Ogre::ColourValue ambient = sceneManager->getAmbientLightUpperHemisphere();
                ASSERT_TRUE( GUCEF_NULL == sceneManager->getForwardPlus() );
                CORE::CString problem;
                ASSERT_TRUE( scene->Load( SceneTestGroup, "pack/yard.scene.json", problem ) );
                ASSERT_TRUE( GUCEF_NULL != sceneManager->getDecalsDiffuse() && GUCEF_NULL == sceneManager->getDecalsNormals() );
                ASSERT_TRUE( GUCEF_NULL != sceneManager->getForwardPlus() && sceneManager->getForwardPlus()->getDecalsEnabled() );
                ASSERT_TRUE( ambient == sceneManager->getAmbientLightUpperHemisphere() );
                CStageSceneTree tree;
                ASSERT_TRUE( scene->GetTree( tree ) && CountObjectsOfName( tree, "Stain" ) == 1 );
                ASSERT_TRUE( scene->IsLoaded() && 1 == scene->GetReferencedSceneCount() && 1 == scene->GetReferenceProblems().size() );
                ASSERT_TRUE( 1 == scene->GetReferenceProblems().size() && scene->GetReferenceProblems()[ 0 ].HasSubstr( "gone.scene.json" ) >= 0 );
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene* sceneOfLine = ASSETWORKBENCHSTAGEOGRENEXT::COgreNextStageScene::From( scene );
                ASSERT_TRUE( GUCEF_NULL != sceneOfLine && "Ruin" == sceneOfLine->GetBinder().GetWindNode() );
                SMeshStatistics statistics;
                scene->GetStatistics( statistics );
                ASSERT_TRUE( 2 == statistics.subMeshCount && 7 == statistics.vertexCount );
                GEOMETRY::CTAxisAlignedBox3D< Float32 > bounds;
                ASSERT_TRUE( scene->GetWorldBounds( bounds ) && bounds.min.x > 8.0f && bounds.max.x > 12.4f );
                scene->Update( 0.1f );

                // the same scene on another stage has decal textures of its own, which go with it and leave those of the first
                CIWorkbenchStage* besideStage = backend->CreateStage( "CookedSceneBeside" );
                ASSERT_TRUE( GUCEF_NULL != besideStage && besideStage->Initialize( 64, 64 ) );
                CIStageScene* beside = besideStage->CreateScene();
                ASSERT_TRUE( GUCEF_NULL != beside && beside->Load( SceneTestGroup, "pack/yard.scene.json", problem ) );
                Ogre::SceneManager* besideManager = static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( besideStage )->GetSceneManager();
                ASSERT_TRUE( GUCEF_NULL != besideManager->getDecalsDiffuse() && besideManager->getDecalsDiffuse() != sceneManager->getDecalsDiffuse() );
                ASSERT_TRUE( 1 == beside->GetReferencedSceneCount() && beside->GetTree( tree ) && 1 == CountObjectsOfName( tree, "Stain" ) );
                backend->DestroyStage( besideStage );
                ASSERT_TRUE( scene->IsLoaded() && sceneManager->getDecalsDiffuse() == Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->findTextureNoThrow( "yard.decalcolours.oitd" ) );
                scene->Unload();
                ASSERT_TRUE( !scene->IsLoaded() && 0 == scene->GetReferencedSceneCount() && scene->GetReferenceProblems().empty() );
                ASSERT_TRUE( GUCEF_NULL == sceneManager->getDecalsDiffuse() && GUCEF_NULL == Ogre::Root::getSingleton().getRenderSystem()->getTextureGpuManager()->findTextureNoThrow( "yard.decalcolours.oitd" ) );
                stage->GetContentBounds( bounds );
                ASSERT_TRUE( bounds.IsEmpty() );
                CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_WIND", "off" );
                ASSERT_TRUE( scene->Load( SceneTestGroup, "pack/yard.scene.json", problem ) && 1 == scene->GetReferencedSceneCount() );
                ASSERT_TRUE( GUCEF_NULL != sceneOfLine && sceneOfLine->GetBinder().GetWindNode().IsNULLOrEmpty() );
                CORE::SetEnvOverride( "GUCEF_ASSETWORKBENCH_OGRENEXT_WIND", "" );
            }
            if ( GUCEF_NULL != stage )
                backend->DestroyStage( stage );
        }
        ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
        UnloadPlugin( "ogrenextstagetest-json" );
        StopEngine();
        ASSERT_TRUE( GUCEF_NULL == Ogre::Root::getSingletonPtr() );
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

namespace {

const CORE::CString EffectTestGroup = "ogrenextstageeffects";

/** Two templates: a fountain that rises from the origin, and a large slow ball that stands in the middle */
const char* const EffectTestParticles =
    "particle_system fx/Fountain\n{\n    quota 200\n    material fx/Glow\n    particle_width 0.4\n    particle_height 0.4\n    renderer billboard\n\n"
    "    emitter Point\n    {\n        direction 0 1 0\n        angle 20\n        emission_rate 60\n        velocity_min 1\n        velocity_max 2\n        time_to_live_min 1\n        time_to_live_max 2\n    }\n}\n\n"
    "particle_system fx/Ball\n{\n    quota 40\n    material fx/Glow\n    particle_width 2\n    particle_height 2\n    renderer billboard\n\n"
    "    emitter Point\n    {\n        direction 0 1 0\n        angle 0\n        emission_rate 20\n        velocity_min 0\n        velocity_max 0\n        time_to_live_min 5\n        time_to_live_max 5\n    }\n}\n";

const char* const EffectTestMaterial =
    "{ \"unlit\" : { \"fx/Glow\" : { \"macroblock\" : \"Macroblock_fxglow\", \"blendblock\" : \"Blendblock_fxglow\", \"diffuse\" : [ 1, 0.5, 0, 1 ] } },\n"
    "  \"macroblocks\" : { \"Macroblock_fxglow\" : { \"depth_write\" : false, \"cull_mode\" : \"none\" } },\n"
    "  \"blendblocks\" : { \"Blendblock_fxglow\" : { \"src_blend_factor\" : \"one\", \"dst_blend_factor\" : \"one\" } } }\n";

SFX::CEffectDefinition
MakeStageEffect( void )
{GUCEF_TRACE;

    SFX::CEffectDefinition definition;
    definition.m_id = "test.fountain";
    definition.m_duration = 2.0f;
    SFX::SEffectLayer sparks;
    sparks.name = "sparks";
    sparks.kind = SFX::EFFECTLAYERKIND_PARTICLE;
    sparks.particleTemplate = "fx/Fountain";
    definition.m_layers.push_back( sparks );
    return definition;
}

}

/*-------------------------------------------------------------------------*/

/** The effects and particles of the stage, the bloom over them and the freeze of a capture, on a real window */
static void
TestEffectsOnRealWindow( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext stage effects on a " ) + rendererName + " window: the templates of a particle script are listed, shown and stepped by the feature, an effect file plays, scrubs to the same particles and is in a capture, a frozen stage keeps its particles, and the bloom lights what is around a bright spot and takes the exposure";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        CORE::CString effectText;
        ASSERT_TRUE( AddModulePlugin( "ogrenextstagetest-json", "dstorepluginJSONPARSER" ) );
        ASSERT_TRUE( SFX::CEffectLibrary::WriteDefinitionToJson( MakeStageEffect(), effectText ) );
        ASSERT_TRUE( WriteResourceTestText( dir + "/fx/glow.particle", EffectTestParticles ) && WriteResourceTestText( dir + "/fx/glow.material.json", EffectTestMaterial ) &&
                     WriteResourceTestText( dir + "/fx/fountain.gupvfx", effectText ) );
        ASSERT_TRUE( WriteResourceTestText( dir + "/fx/yard.scene.json",
                                            "{ \"version\" : 1, \"use_binary_floating_point\" : false,\n"
                                            "  \"scene_nodes\" : [\n"
                                            "    { \"is_root_node\" : true, \"node\" : { \"name\" : \"YardRoot\", \"parent_id\" : 0 } },\n"
                                            "    { \"node\" : { \"name\" : \"Fire\", \"parent_id\" : 0 } } ] }\n" ) &&
                     WriteResourceTestText( dir + "/fx/yard.scene.gucef.json", "{ \"version\" : 1, \"nodes\" : { \"Fire\" : { \"particleSystem\" : { \"template\" : \"fx/Fountain\" } } } }" ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CViewTestWindow window( rendererName, renderSystemPlugin );
            if ( !window.Open( 128, 128, skipReason ) )
                skipped = true;
            else
            {
                ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage& stage = window.GetStage();
                CIWorkbenchStageBackend& backend = window.GetBackend();
                ASSERT_TRUE( backend.GetResourceLocations().AddLocation( EffectTestGroup, ResourceTestMount, true ) );
                stage.SetBackgroundColour( 0.0f, 0.0f, 0.0f, 1.0f );
                stage.SetGridVisible( false );
                stage.SetAxesVisible( false );
                stage.GetCamera()->getParentSceneNode()->setPosition( 0.0f, 1.0f, 10.0f );
                stage.GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                CIStageEffectsFeature* feature = backend.GetEffectsFeature();
                ASSERT_TRUE( GUCEF_NULL != feature );
                CIStageParticlePreview* particles = feature->CreateParticlePreview( stage );
                ASSERT_TRUE( GUCEF_NULL != particles );
                CORE::CString::StringVector templates;
                ASSERT_TRUE( particles->ReadParticleScript( EffectTestGroup, "fx/glow.particle", templates ) );
                ASSERT_TRUE( 2 == templates.size() );
                ASSERT_TRUE( feature->Initialize( stage, GUCEF_NULL ) );
                templates.clear();
                feature->GetParticleTemplates( EffectTestGroup, templates );
                ASSERT_TRUE( 2 == templates.size() );

                // a template of the script, stepped by the feature
                IMAGE::TPixelMapPtr pixels, empty;
                Float32 row = 0.0f;
                ASSERT_TRUE( window.Capture( empty ) );
                ASSERT_TRUE( PixelIs( empty, 64, 60, 0, 0, 0, 2 ) );
                ASSERT_FALSE( feature->ShowParticleTemplate( "fx/None" ) );
                ASSERT_TRUE( feature->ShowParticleTemplate( "fx/Fountain" ) );
                for ( UInt32 i=0; i<8; ++i )
                    feature->Step( 0.25f );
                CORE::CDataNode statistics;
                feature->GetStatistics( statistics );
                const CORE::CDataNode* counts = statistics.FindChild( "Particles" );
                ASSERT_TRUE( GUCEF_NULL != counts && counts->GetAttributeValue( "Particles" ).AsUInt32() > 0 );
                ASSERT_TRUE( window.Capture( pixels ) );
                UInt32 lit = 0;
                for ( Int32 y=0; y<128; ++y )
                    for ( Int32 x=0; x<128; ++x )
                        lit += static_cast< const UInt8* >( pixels->GetDataPtr() )[ ( y * 128 + x ) * 4 ] > 60 ? 1 : 0;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext effects: " << lit << " pixels of the fountain" );
                ASSERT_TRUE( lit > 40 && lit < 8000 );
                // a name that is no template leaves nothing on the stage
                ASSERT_FALSE( feature->ShowParticleTemplate( "fx/None" ) );

                // a particle system of a cooked scene is named as one in the tree and in the inspector
                CIStageScene* scene = stage.CreateScene();
                ASSERT_TRUE( GUCEF_NULL != scene );
                if ( GUCEF_NULL != scene )
                {
                    CORE::CString problem;
                    CStageSceneTree tree;
                    ASSERT_TRUE( scene->Load( EffectTestGroup, "fx/yard.scene.json", problem ) && scene->GetTree( tree ) );
                    UInt32 systems = 0;
                    for ( UInt32 n=0; n<tree.GetNodeCount(); ++n )
                    {
                        const CStageSceneNodeInfo* node = tree.GetNodeByIndex( n );
                        for ( size_t o=0; GUCEF_NULL != node && o<node->GetObjects().size(); ++o )
                        {
                            if ( CStageSceneObjectInfo::KIND_PARTICLESYSTEM != node->GetObjects()[ o ].GetKind() )
                                continue;
                            ++systems;
                            CORE::CDataNode sceneInspector;
                            scene->WriteInspectorData( node->GetId(), (Int32) o, sceneInspector );
                            const CORE::CDataNode* properties = sceneInspector.FindChild( "Object" );
                            ASSERT_TRUE( GUCEF_NULL != properties && "particles" == properties->GetAttributeValue( "Kind" ).AsString() && 200 == properties->GetAttributeValue( "Quota" ).AsUInt32() );
                        }
                    }
                    ASSERT_TRUE( 1 == systems );
                    scene->Unload();
                    stage.DestroyObject( scene );
                }

                // the preview scrubs to the same particles, and the system stands still while the stage is frozen
                ASSERT_TRUE( 1 == particles->CreateFromTemplates( CORE::CString::StringVector( 1, CORE::CString( "fx/Fountain" ) ) ) );
                particles->SetTime( 1.0f );
                const UInt32 atOne = particles->GetParticleCount();
                COrbitController::SVector3 low, high, lowAgain, highAgain;
                ASSERT_TRUE( atOne > 0 && particles->GetBoundingBox( low, high, 0.0f ) );
                particles->SetTime( 1.7f );
                particles->SetTime( 1.0f );
                ASSERT_TRUE( atOne == particles->GetParticleCount() );
                CORE::CDataNode inspector;
                particles->WriteInspectorData( inspector );
                ASSERT_TRUE( inspector.HasChildren() );
                particles->Clear();
                ASSERT_TRUE( 0 == particles->GetSystemCount() );

                // the effect file
                CIStageEffectPreview* effects = feature->CreateEffectPreview();
                ASSERT_TRUE( GUCEF_NULL != effects && effects->Initialize( stage, GUCEF_NULL ) );
                CORE::CString id;
                ASSERT_TRUE( effects->LoadFile( ResourceTestMount + "/fx/fountain.gupvfx", id ) && "test.fountain" == id );
                ASSERT_TRUE( effects->SetEffect( id ) );
                effects->SetTime( 1.0f );
                ASSERT_TRUE( effects->IsPlaying() && effects->GetEffectLengthInMs() >= 2000 );
                ASSERT_TRUE( window.Capture( pixels ) );
                lit = 0;
                for ( Int32 y=0; y<128; ++y )
                    for ( Int32 x=0; x<128; ++x )
                        lit += static_cast< const UInt8* >( pixels->GetDataPtr() )[ ( y * 128 + x ) * 4 ] > 60 ? 1 : 0;
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext effects: " << lit << " pixels of the effect" );
                ASSERT_TRUE( lit > 40 && lit < 8000 );
                effects->ClearEffect();
                effects->Shutdown();
                feature->DestroyEffectPreview( effects );

                // what a capture runs
                CIStageCaptureEffects* captureEffects = backend.CreateCaptureEffects( stage );
                ASSERT_TRUE( GUCEF_NULL != captureEffects );
                COrbitController controller;
                ASSERT_TRUE( captureEffects->ShowEffect( EffectTestGroup, "fx/fountain.gupvfx", ResourceTestMount + "/fx/fountain.gupvfx", false, controller ) );
                backend.DestroyCaptureEffects( captureEffects );
                captureEffects = backend.CreateCaptureEffects( stage );
                ASSERT_TRUE( captureEffects->ShowParticleScript( EffectTestGroup, "fx/glow.particle", controller ) );
                stage.ApplyController( controller );
                ASSERT_TRUE( window.Capture( pixels ) );
                ASSERT_TRUE( CountShownPixels( pixels, row ) > 0 );
                backend.DestroyCaptureEffects( captureEffects );
                stage.GetCamera()->getParentSceneNode()->setPosition( 0.0f, 1.0f, 10.0f );
                stage.GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );

                // the freeze of a capture
                Ogre::ParticleSystem* running = stage.GetSceneManager()->createParticleSystem( "fx/Fountain" );
                running->setRenderQueueGroup( 230 );
                running->setSpeedFactor( 1.5f );
                stage.GetContentNode()->attachObject( running );
                stage.BeginCaptureFreeze();
                ASSERT_TRUE( 0.0f == running->getSpeedFactor() );
                stage.BeginCaptureFreeze();
                stage.EndCaptureFreeze();
                ASSERT_TRUE( 0.0f == running->getSpeedFactor() );
                stage.EndCaptureFreeze();
                ASSERT_TRUE( Near( running->getSpeedFactor(), 1.5f, 0.0001f ) );
                stage.GetContentNode()->detachObject( running );
                stage.GetSceneManager()->destroyParticleSystem( running );

                // the bloom: additive particles on one another are brighter than white, and light the dark around them
                ASSERT_TRUE( 1 == particles->CreateFromTemplates( CORE::CString::StringVector( 1, CORE::CString( "fx/Ball" ) ) ) );
                particles->SetTime( 1.5f );
                stage.GetCamera()->getParentSceneNode()->setPosition( 0.0f, 0.0f, 10.0f );
                ASSERT_FALSE( stage.IsBloomEnabled() );
                ASSERT_TRUE( window.Capture( empty ) );
                Int32 edge = 64;
                while ( edge < 127 && static_cast< const UInt8* >( empty->GetDataPtr() )[ ( 64 * 128 + edge ) * 4 ] > 8 )
                    ++edge;
                ASSERT_TRUE( edge > 66 && edge < 120 );
                stage.SetBloomEnabled( true );
                ASSERT_TRUE( stage.IsBloomEnabled() );
                ASSERT_TRUE( window.Capture( pixels ) );
                const UInt8 around = static_cast< const UInt8* >( pixels->GetDataPtr() )[ ( 64 * 128 + edge + 3 ) * 4 ];
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext bloom: the edge of the ball is at " << edge << ", 3 pixels further the red is " << (UInt32) around );
                ASSERT_TRUE( around > 12 );
                ASSERT_TRUE( PixelIs( pixels, 64, 64, 255, 255, 0, 60 ) );

                // the photo has it too
                CIStageCaptureTarget* target = stage.GetCaptureTarget( 128, 128 );
                ASSERT_TRUE( GUCEF_NULL != target );
                target->CopyMainCamera( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
                target->SetVisibilityMask( CStageVisibilityMask::GetCaptureMask( false ) );
                ASSERT_TRUE( target->SetTileRect( 128, 128 ) );
                target->SetClearColour( 0.0f, 0.0f, 0.0f );
                CCaptureTargetRenderCallback capture( stage );
                IMAGE::TPixelMapPtr photo;
                ASSERT_TRUE( capture.Capture( backend, window.GetWindow(), photo ) );
                const size_t beside = ( (size_t) 64 * 128 + edge + 3 ) * 4;
                const Float32 withBloom = static_cast< const Float32* >( photo->GetDataPtr() )[ beside ];

                // a scene that is not brighter than white has no bloom: the picture is the exposed one
                stage.SetBloomEnabled( false );
                ASSERT_TRUE( capture.Capture( backend, window.GetWindow(), photo ) );
                GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext bloom: beside the ball the photo is " << withBloom << ", " << static_cast< const Float32* >( photo->GetDataPtr() )[ beside ] << " without bloom" );
                ASSERT_TRUE( withBloom > 0.03f && static_cast< const Float32* >( photo->GetDataPtr() )[ beside ] < 0.01f );
                particles->Clear();
                stage.SetBackgroundColour( 0.1f, 0.2f, 0.3f, 1.0f );
                stage.GetBloom().SetExposureEv( 1.0f );
                stage.SetBloomEnabled( true );
                ASSERT_TRUE( window.Capture( pixels ) );
                // the exposure doubles the light, not the stored value
                UInt8 exposed[ 3 ];
                for ( UInt32 c=0; c<3; ++c )
                    exposed[ c ] = (UInt8) ( MATH::LinearToSrgb( 2.0f * MATH::SrgbToLinear( 0.1f * (Float32) ( c + 1 ) ) ) * 255.0f + 0.5f );
                ASSERT_TRUE( PixelIs( pixels, 30, 30, exposed[ 0 ], exposed[ 1 ], exposed[ 2 ], 3 ) && PixelIs( pixels, 100, 90, exposed[ 0 ], exposed[ 1 ], exposed[ 2 ], 3 ) );
                ASSERT_TRUE( stage.SetViewLayout( CWorkbenchViewLayout::MakeFourViews() ) );
                ASSERT_TRUE( window.Capture( pixels ) );
                ASSERT_TRUE( PixelIs( pixels, 30, 30, exposed[ 0 ], exposed[ 1 ], exposed[ 2 ], 3 ) );
                ASSERT_TRUE( stage.Resize( 100, 60 ) && window.Capture( pixels ) );

                // the defaults of the process are those of the stages made after them
                backend.SetBloomDefaults( true, 2.0f );
                CIWorkbenchStage* second = backend.CreateStage( "BloomDefaults" );
                backend.SetBloomDefaults( false, 0.0f );
                ASSERT_TRUE( second->IsBloomEnabled() );
                ASSERT_TRUE( Near( static_cast< ASSETWORKBENCHSTAGEOGRENEXT::COgreNextWorkbenchStage* >( second )->GetBloom().GetExposureEv(), 2.0f, 0.0001f ) );
                backend.DestroyStage( second );

                feature->DestroyParticlePreview( particles );
            }
        }
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        UnloadPlugin( "ogrenextstagetest-json" );
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestEffectsOnRealWindow: " << e.getFullDescription() );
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

/** The tree as a JSON file; the JSON codec must be loaded */
bool
WriteTreeAsJson( const CORE::CString& path, const CORE::CDataNode& tree )
{GUCEF_TRACE;

    CORE::CDynamicBuffer bytes( true );
    return ASSETCONVERTER::CDataFileCodec::ToBuffer( tree, path, bytes ) && WriteResourceTestFile( path, bytes.GetConstBufferPtr(), bytes.GetDataSize() );
}

/**
 *  The documents that a cooked model has beside "rigged.mesh" (see WriteRiggedTestFiles()): a cloth of the one triangle, held at the vertex of
 *  the root and free at the two of the arm; a groom of three strands of three points on the arm, one of them a guide; a rig logic whose one
 *  control "lift" moves the arm up by twice its value. A second cloth names another mesh, so it is not one of this model
 */
bool
WriteRigFeatureFiles( const CORE::CString& dir )
{GUCEF_TRACE;

    ANIMATION::CClothDefinition::SContent cloth;
    cloth.name = "flag";
    cloth.renderMesh = "Rigged";
    cloth.renderSubMeshes.push_back( 0 );
    cloth.boneNames.push_back( "Root" );
    cloth.boneNames.push_back( "Arm" );
    cloth.influences = 1;
    const Float32 positions[ 9 ] = { 0.0f, 0.0f, 0.0f,   2.0f, 0.0f, 0.0f,   2.0f, 1.0f, 0.0f };
    ANIMATION::CClothDefinition::SWeightMap pin;
    pin.name = "pin";
    for ( UInt32 v=0; v<3; ++v )
    {
        cloth.simPositions.insert( cloth.simPositions.end(), positions + v * 3, positions + v * 3 + 3 );
        cloth.simNormals.push_back( 0.0f ); cloth.simNormals.push_back( 0.0f ); cloth.simNormals.push_back( 1.0f );
        cloth.simBones.push_back( v > 0 ? 1 : 0 );
        cloth.simWeights.push_back( 1.0f );
        cloth.simTriangles.push_back( v );
        cloth.renderToSim.push_back( v );
        pin.values.push_back( v > 0 ? 1.0f : 0.0f );
    }
    cloth.weightMaps.push_back( pin );
    ANIMATION::CClothDefinition::SParameter maxDistance;
    maxDistance.name = "maxDistance";
    maxDistance.low = 0.0f;
    maxDistance.high = 100.0f;
    maxDistance.weightMap = "pin";
    cloth.parameters.push_back( maxDistance );
    ANIMATION::CClothDefinition clothDefinition;
    clothDefinition.SetContent( cloth );
    CORE::CString problem;
    CORE::CDataNode clothTree, otherTree, hairTree, rigTree;
    if ( !clothDefinition.IsValid( problem ) || !clothDefinition.Serialize( clothTree ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteRigFeatureFiles: cloth: " << problem );
        return false;
    }
    cloth.renderMesh = "SomethingElse";
    clothDefinition.SetContent( cloth );
    clothDefinition.Serialize( otherTree );

    ANIMATION::CHairStrandsDefinition::SContent hair;
    hair.name = "tuft";
    hair.bindMesh = "rigged.mesh";
    hair.bindSubMesh = 0;
    hair.boneNames.push_back( "Arm" );
    ANIMATION::CHairStrandsDefinition::SGroup group;
    group.name = "all";
    group.width = 0.01f;
    group.bindInfluences = 1;
    for ( UInt32 strand=0; strand<3; ++strand )
    {
        group.strandFirstPoint.push_back( strand * 3 );
        group.strandPointCount.push_back( 3 );
        group.guide.push_back( 2 == strand ? 1 : 0 );
        group.bindTriangles.push_back( 0 );
        group.bindBarycentrics.push_back( 1.0f ); group.bindBarycentrics.push_back( 0.0f ); group.bindBarycentrics.push_back( 0.0f );
        group.bindJoints.push_back( 0 );
        group.bindWeights.push_back( 1.0f );
        for ( UInt32 i=0; i<3; ++i )
        {
            group.points.push_back( 0.5f + 0.5f * strand ); group.points.push_back( 1.5f + 0.5f * i ); group.points.push_back( 0.0f );
            group.colours.push_back( 0.0f ); group.colours.push_back( 1.0f ); group.colours.push_back( 0.0f );
        }
    }
    hair.groups.push_back( group );
    ANIMATION::CHairStrandsDefinition::SLod lod;
    lod.screenSize = 1.0f;
    lod.curveDecimation = 1.0f;
    lod.vertexDecimation = 1.0f;
    lod.thicknessScale = 1.0f;
    lod.visible = true;
    lod.sourceLod = 0;
    hair.lods.push_back( lod );
    ANIMATION::CHairStrandsDefinition hairDefinition;
    hairDefinition.SetContent( hair );
    if ( !hairDefinition.IsValid( problem ) || !hairDefinition.Serialize( hairTree ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteRigFeatureFiles: hair: " << problem );
        return false;
    }

    ANIMATION::CRigLogicDefinition::SContent rig;
    rig.name = "LiftRig";
    rig.lodCount = 1;
    rig.rawControls.push_back( "lift" );
    rig.jointNames.push_back( "Root" );
    rig.jointNames.push_back( "Arm" );
    rig.neutralTranslations.assign( 6, 0.0f );
    rig.neutralTranslations[ 3 ] = 2.0f;
    rig.neutralRotations.assign( 6, 0.0f );
    rig.jointRows = 18;
    rig.jointColumns = 1;
    ANIMATION::CRigLogicDefinition::SJointGroup joints;
    joints.lods.push_back( 1 );
    joints.inputs.push_back( 0 );
    joints.outputs.push_back( ANIMATION::CRigLogicDefinition::OutputsPerJoint + 1 );
    joints.values.push_back( 2.0f );
    joints.joints.push_back( 1 );
    rig.jointGroups.push_back( joints );
    ANIMATION::CRigLogicDefinition rigDefinition;
    rigDefinition.SetContent( rig );
    if ( !rigDefinition.IsValid( problem ) || !rigDefinition.Serialize( rigTree ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "WriteRigFeatureFiles: rig logic: " << problem );
        return false;
    }
    return WriteTreeAsJson( dir + "/rigged_flag.gupcloth.json", clothTree ) && WriteTreeAsJson( dir + "/other.gupcloth.json", otherTree ) &&
           WriteTreeAsJson( dir + "/rigged_tuft.guphair.json", hairTree ) && WriteTreeAsJson( dir + "/rigged.guprig.json", rigTree );
}

}

/*-------------------------------------------------------------------------*/

/** The cloth, hair and rig logic of a cooked model in the model view, on the NULL render system (no renderer name) or on a real window with pictures */
static void
TestRigFeatures( const char* rendererName, const char* renderSystemPlugin )
{GUCEF_TRACE;

    const CORE::CString name = CORE::CString( "OgreNext rig features " ) + ( GUCEF_NULL == rendererName ? CORE::CString( "without a window" ) : CORE::CString( "on a " ) + rendererName + " window" ) +
        ": the documents beside a cooked mesh are found, the cloth falls and takes the place of its sub mesh, the hair follows its joint, a control of the rig logic moves the joint, and each goes with its switch";
    GUCEF_TESTFW_TESTCASE( name.C_String() )
    try
    {
        const bool pictures = GUCEF_NULL != rendererName;
        const CORE::CString dir = GetResourceTestDir();
        RemoveResourceTestDir();
        ASSERT_TRUE( AddModulePlugin( "ogrenextstagetest-json", "dstorepluginJSONPARSER" ) );
        ASSERT_TRUE( WriteRiggedTestFiles( dir ) );
        ASSERT_TRUE( WriteRigFeatureFiles( dir ) );
        VFS::CVFS& vfs = VFS::CVfsGlobal::Instance()->GetVfs();
        ASSERT_TRUE( vfs.AddRoot( dir, ResourceTestArchive, false, false, ResourceTestMount ) );
        bool skipped = false;
        CORE::CString skipReason;
        {
            CViewTestWindow window( rendererName, renderSystemPlugin );
            CIWorkbenchStageBackend* backend = GUCEF_NULL;
            CIWorkbenchStage* stage = GUCEF_NULL;
            if ( !pictures )
            {
                ASSERT_TRUE( StartEngine() );
                ASSERT_TRUE( ASSETWORKBENCHSTAGEOGRENEXT::RegisterOgreNextStageBackend() );
                backend = Registry().TryGet( "ogrenext" );
                stage = backend->CreateStage( "RigFeatures" );
                ASSERT_TRUE( stage->Initialize( 128, 128 ) );
            }
            else
            if ( window.Open( 128, 128, skipReason ) )
            {
                backend = &window.GetBackend();
                stage = &window.GetStage();
            }
            else
                skipped = true;
            if ( !skipped )
            {
                ASSERT_TRUE( backend->GetResourceLocations().AddLocation( ModelTestGroup, ResourceTestMount, true ) );
                ASSERT_TRUE( MakeUnlitColour( ModelTestRed, "1 0 0 1" ) );
                const CORE::CString::StringVector noNames;
                const CModelRigFeatures::TFloat32Vector noValues;
                CORE::CString problem;
                IMAGE::TPixelMapPtr pixels;
                stage->SetBackgroundColour( 0.2f, 0.4f, 0.6f, 1.0f );
                stage->SetGridVisible( false );
                stage->SetAxesVisible( false );
                if ( pictures )
                {
                    window.GetStage().GetCamera()->getParentSceneNode()->setPosition( 1.0f, 0.5f, 10.0f );
                    window.GetStage().GetCamera()->getParentSceneNode()->setOrientation( Ogre::Quaternion::IDENTITY );
                }

                // the features on a model of the stage: the cloth falls with the time it is given
                {
                    CIStageModel* model = stage->CreateModel();
                    ASSERT_TRUE( model->Load( ModelTestGroup, "rigged.mesh", GUCEF_NULL, problem ) && model->BindPose( problem ) );
                    ASSERT_TRUE( model->SetSubMeshMaterial( 0, ModelTestRed, ModelTestGroup ) );
                    CModelRigFeatures features( *stage );
                    features.Attach( *model, "rigged.mesh" );
                    ASSERT_TRUE( features.GetProblems().empty() );
                    ASSERT_TRUE( features.Has( CModelRigFeatures::FEATURE_CLOTH ) && features.Has( CModelRigFeatures::FEATURE_HAIR ) && features.Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) );
                    ASSERT_TRUE( "flag" == features.Describe( CModelRigFeatures::FEATURE_CLOTH ) && "tuft" == features.Describe( CModelRigFeatures::FEATURE_HAIR ) );
                    ASSERT_TRUE( 0 == features.GetHairPointCount() );
                    features.OnPose( 0.0f, true, GUCEF_NULL, noNames, noValues );
                    ASSERT_TRUE( 6 == features.GetHairPointCount() );
                    features.SetEnabled( CModelRigFeatures::FEATURE_HAIR, false );
                    ASSERT_TRUE( 0 == features.GetHairPointCount() );
                    features.OnPose( 0.0f, true, GUCEF_NULL, noNames, noValues );
                    ASSERT_TRUE( 9 == features.GetClothPositions().size() );
                    ASSERT_TRUE( Near( features.GetClothPositions()[ 6 ], 2.0f, 0.001f ) && Near( features.GetClothPositions()[ 7 ], 1.0f, 0.001f ) );
                    ASSERT_TRUE( model->GetDeformedSurface().IsAttached() && 3 == model->GetDeformedSurface().GetVertexCount() );
                    Float32 startRow = 0.0f, row = 0.0f;
                    if ( pictures )
                    {
                        ASSERT_TRUE( window.Capture( pixels ) );
                        ASSERT_TRUE( CountShownPixels( pixels, startRow ) > 50 );
                    }
                    for ( UInt32 i=0; i<30; ++i )
                        features.OnPose( 0.02f, false, GUCEF_NULL, noNames, noValues );
                    const CModelRigFeatures::TFloat32Vector& cloth = features.GetClothPositions();
                    ASSERT_TRUE( Near( cloth[ 0 ], 0.0f, 0.01f ) && Near( cloth[ 1 ], 0.0f, 0.01f ) );
                    ASSERT_TRUE( cloth[ 4 ] < -0.3f && cloth[ 7 ] < 0.7f );
                    CIStageDeformedSurface::TFloat32Vector written, normals;
                    ASSERT_TRUE( model->GetDeformedSurface().Read( written, normals ) && written.size() == cloth.size() );
                    for ( size_t i=0; i<written.size() && i<cloth.size(); ++i )
                        ASSERT_TRUE( Near( written[ i ], cloth[ i ], 0.0001f ) );
                    if ( pictures )
                    {
                        // the red triangle hangs lower, and the one of the mesh is not drawn where it was
                        ASSERT_TRUE( window.Capture( pixels ) );
                        ASSERT_TRUE( CountShownPixels( pixels, row ) > 20 && row > startRow + 3.0f );
                        ASSERT_TRUE( CountPixels( pixels, 255, 0, 0, 8 ) > 20 );
                        features.SetEnabled( CModelRigFeatures::FEATURE_CLOTH, false );
                        ASSERT_TRUE( window.Capture( pixels ) );
                        ASSERT_TRUE( CountShownPixels( pixels, row ) > 50 && Near( row, startRow, 1.0f ) );
                    }
                    features.SetEnabled( CModelRigFeatures::FEATURE_CLOTH, false );
                    ASSERT_FALSE( model->GetDeformedSurface().IsAttached() );
                    features.Detach();
                    ASSERT_FALSE( features.Has( CModelRigFeatures::FEATURE_CLOTH ) );
                    stage->DestroyObject( model );
                }

                // the model view: all on by default, the switches and the controls
                {
                    CModelView view( *stage );
                    ASSERT_TRUE( view.LoadMesh( ModelTestGroup, "rigged.mesh" ) );
                    const CModelRigFeatures& features = view.GetRigFeatures();
                    ASSERT_TRUE( features.Has( CModelRigFeatures::FEATURE_CLOTH ) && features.Has( CModelRigFeatures::FEATURE_HAIR ) && features.Has( CModelRigFeatures::FEATURE_RIG_LOGIC ) );
                    ASSERT_TRUE( features.IsEnabled( CModelRigFeatures::FEATURE_CLOTH ) && features.IsEnabled( CModelRigFeatures::FEATURE_HAIR ) && features.IsEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC ) );
                    CIStageModel& model = view.GetStageModel();
                    ASSERT_TRUE( model.GetDeformedSurface().IsAttached() );
                    UInt32 green = 0;
                    if ( pictures )
                    {
                        ASSERT_TRUE( window.Capture( pixels ) );
                        green = CountPixels( pixels, 0, 255, 0, 40 );
                        GUCEF_LOG( CORE::LOGLEVEL_NORMAL, "OgreNext rig features: " << green << " pixels of the hair" );
                        ASSERT_TRUE( green > 5 );
                    }
                    ASSERT_FALSE( view.SetRigControl( "nothing", 1.0f ) );
                    ASSERT_TRUE( view.SetRigControl( "lift", 0.5f ) );
                    MATH::CTTransform3D< Float32 > joint;
                    ASSERT_TRUE( model.GetJointTransform( 1, STAGEJOINTSPACE_POSED_MODEL, joint ) );
                    ASSERT_TRUE( Near( joint.position.x, 2.0f, 0.001f ) && Near( joint.position.y, 1.0f, 0.001f ) );
                    view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC, false );
                    ASSERT_TRUE( model.GetJointTransform( 1, STAGEJOINTSPACE_POSED_MODEL, joint ) && Near( joint.position.y, 0.0f, 0.001f ) );
                    view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_RIG_LOGIC, true );
                    ASSERT_TRUE( model.GetJointTransform( 1, STAGEJOINTSPACE_POSED_MODEL, joint ) && Near( joint.position.y, 1.0f, 0.001f ) );
                    view.ResetRigControls();
                    ASSERT_TRUE( model.GetJointTransform( 1, STAGEJOINTSPACE_POSED_MODEL, joint ) && Near( joint.position.y, 0.0f, 0.001f ) );

                    view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_HAIR, false );
                    view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_CLOTH, false );
                    ASSERT_FALSE( model.GetDeformedSurface().IsAttached() );
                    if ( pictures )
                    {
                        ASSERT_TRUE( window.Capture( pixels ) );
                        ASSERT_TRUE( 0 == CountPixels( pixels, 0, 255, 0, 40 ) );
                        Float32 shownRow = 0.0f;
                        ASSERT_TRUE( CountShownPixels( pixels, shownRow ) > 50 );
                    }
                    view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_HAIR, true );
                    view.SetRigFeatureEnabled( CModelRigFeatures::FEATURE_CLOTH, true );
                    ASSERT_TRUE( model.GetDeformedSurface().IsAttached() );
                    view.Unload();
                    ASSERT_FALSE( view.GetRigFeatures().Has( CModelRigFeatures::FEATURE_CLOTH ) );
                    if ( pictures )
                    {
                        Float32 row = 0.0f;
                        ASSERT_TRUE( window.Capture( pixels ) );
                        ASSERT_TRUE( 0 == CountShownPixels( pixels, row ) );
                    }
                    ASSERT_TRUE( view.LoadMesh( ModelTestGroup, "rigged.mesh" ) );
                }
            }
            if ( !pictures )
            {
                backend->DestroyStage( stage );
                ASSETWORKBENCHSTAGEOGRENEXT::UnregisterOgreNextStageBackend();
                StopEngine();
            }
        }
        vfs.UnmountArchiveByName( ResourceTestArchive );
        RemoveResourceTestDir();
        UnloadPlugin( "ogrenextstagetest-json" );
        if ( skipped )
            GUCEF_TESTFW_SKIP( skipReason.C_String() );
    }
    catch ( const ::GUCEF::TESTFW::STestSkipRequest& )
    {
        throw;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "TestRigFeatures: " << e.getFullDescription() );
        ERRORHERE;
    }
    catch ( ... )
    {
        ERRORHERE;
    }
    GUCEF_TESTFW_TESTCASE_END
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                    //
//                                                                         //
//-------------------------------------------------------------------------*/

void
PerformAssetWorkbenchStageOgreNextTests( void )
{GUCEF_TRACE;

    GUCEF_TESTFW_SUITE_SCOPE( "AssetWorkbenchStageOGRENEXT.Backend" );

    TestBackendRegistersWithItsNames();
    TestPluginEntryRegisters();
    TestUsabilityNamesWhatIsMissing();
    TestNothingIsMadeYet();
    TestResourceLocationsOverTheVfs();
    TestImageDecoderReadsPictures();
    TestImageDecoderReadsCookedTextures();
    TestGateWithTheRealBackend();
    TestRealWindowRendering( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestRealWindowRendering( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestInteractiveViewportOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestInteractiveViewportOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestModelsOfMeshFiles();
    TestModelsBuiltInMemory();
    TestSkinnedModel();
    TestSkinnedModelOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestSkinnedModelOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestModelsOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestModelsOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestLineSetsNeedAnInitialisedStage();
    TestLineSetsOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestLineSetsOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestDebugOverlaysOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestDebugOverlaysOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestMaterialScriptNames();
    TestMaterialPreviewOfDatablocks();
    TestScenesOfSceneFormat();
    TestSceneWithTheDocumentOfTheCooker();
    TestTerrainOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestTerrainOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestSceneAndMaterialSwitches();
    TestScenesAndMaterialsOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestScenesAndMaterialsOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestViewsNeedAnInitialisedStage();
    TestViewsOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestViewsOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestLightsPerViewOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestLightsPerViewOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestBackgroundOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestBackgroundOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestCaptureTargetNeedsAnInitialisedStage();
    TestCaptureTargetOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestCaptureTargetOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestEffectsOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestEffectsOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestRigFeatures( GUCEF_NULL, GUCEF_NULL );
    TestRigFeatures( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestRigFeatures( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestShadowLayoutRules();
    TestShadowsOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestShadowsOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
    TestShadowsSwitchedOffOnRealWindow( "OpenGL", "OgreNextRenderSystem_GL3Plus" );
    TestShadowsSwitchedOffOnRealWindow( "Vulkan", "OgreNextRenderSystem_Vulkan" );
}

/*-------------------------------------------------------------------------*/
