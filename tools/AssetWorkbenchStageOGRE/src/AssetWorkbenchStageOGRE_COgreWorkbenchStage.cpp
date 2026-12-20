/*
 *  AssetWorkbenchStageOGRE: a scene, a camera and a render texture that an asset is shown in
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

#include <Ogre.h>
#include <OgreShaderGenerator.h>

#ifndef GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#include "pluginglueOGRE_CHardwareSkinningSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_CHARDWARESKINNINGSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#include "pluginglueOGRE_COgreGlobal.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREGLOBAL_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#include "pluginglueOGRE_COgreRootSetup.h"
#define GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGREROOTSETUP_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H
#include "pluginglueOGRE_COgreShaderGeneratorSceneTracker.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRESHADERGENERATORSCENETRACKER_H ? */

#ifndef GUCEF_CORE_LOGGING_H
#include "gucefCORE_Logging.h"
#define GUCEF_CORE_LOGGING_H
#endif /* GUCEF_CORE_LOGGING_H ? */

#ifndef GUCEF_CORE_DVCPPSTRINGUTILS_H
#include "dvcppstringutils.h"
#define GUCEF_CORE_DVCPPSTRINGUTILS_H
#endif /* GUCEF_CORE_DVCPPSTRINGUTILS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHMATERIALS_H
#include "AssetWorkbenchStageOGRE_COgreWorkbenchMaterials.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHMATERIALS_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREWORKBENCHMATERIALS_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMATERIALPREVIEW_H
#include "AssetWorkbenchStageOGRE_COgreStageMaterialPreview.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMATERIALPREVIEW_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMATERIALPREVIEW_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#include "AssetWorkbenchStageOGRE_COgreStageModel.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEMODEL_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#include "AssetWorkbenchStageOGRE_COgreStageScene.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGESCENE_H ? */

#include <OgreRenderTargetListener.h>

#ifndef ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#include "AssetWorkbenchLib_CWorkbenchImageReader.h"
#define ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H
#endif /* ASSETWORKBENCHLIB_CWORKBENCHIMAGEREADER_H ? */

#ifndef GUCEF_GEOMETRY_CTRAY3D_H
#include "gucefGEOMETRY_CTRay3D.h"
#define GUCEF_GEOMETRY_CTRAY3D_H
#endif /* GUCEF_GEOMETRY_CTRAY3D_H ? */

#include "AssetWorkbenchStageOGRE_COgreWorkbenchStage.h"

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#include "AssetWorkbenchStageOGRE_COgreStageCaptureTarget.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGECAPTURETARGET_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREBOUNDSSHADOWCAMERASETUP_H
#include "AssetWorkbenchStageOGRE_COgreBoundsShadowCameraSetup.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREBOUNDSSHADOWCAMERASETUP_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREBOUNDSSHADOWCAMERASETUP_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGREMESHINSPECTOR_H
#include "AssetWorkbenchStageOGRE_COgreMeshInspector.h"
#define ASSETWORKBENCHSTAGEOGRE_COGREMESHINSPECTOR_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGREMESHINSPECTOR_H ? */

#ifndef ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#include "AssetWorkbenchLib_CStageVisibilityMask.h"
#define ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H
#endif /* ASSETWORKBENCHLIB_CSTAGEVISIBILITYMASK_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGELINESET_H
#include "AssetWorkbenchStageOGRE_COgreStageLineSet.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGELINESET_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGELINESET_H ? */

#ifndef ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEBUGOVERLAY_H
#include "AssetWorkbenchStageOGRE_COgreStageDebugOverlay.h"
#define ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEBUGOVERLAY_H
#endif /* ASSETWORKBENCHSTAGEOGRE_COGRESTAGEDEBUGOVERLAY_H ? */

#ifndef GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#include "pluginglueOGRE_COgreRenderContextScope.h"
#define GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H
#endif /* GUCEF_PLUGINGLUE_OGRE_COGRERENDERCONTEXTSCOPE_H ? */

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace GUCEF {
namespace ASSETWORKBENCHSTAGEOGRE {

using namespace ASSETWORKBENCH;

/*-------------------------------------------------------------------------//
//                                                                         //
//      CLASSES                                                            //
//                                                                         //
//-------------------------------------------------------------------------*/

/** Turns the lights to the camera of the view that is about to be drawn */
class CStageViewportListener : public Ogre::RenderTargetListener
{
    public:

    explicit CStageViewportListener( COgreWorkbenchStage& stage ) : m_stage( stage ) {}

    virtual void preViewportUpdate( const Ogre::RenderTargetViewportEvent& evt ) GUCEF_VIRTUAL_OVERRIDE
    {
        m_stage.OnViewportUpdate( evt.source );
    }

    private:

    COgreWorkbenchStage& m_stage;
};

/*-------------------------------------------------------------------------//
//                                                                         //
//      UTILITIES                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

namespace {

const UInt32 GridHalfCells = 8;

// the format of the shadow textures of every stage: depth, compared in the sampler (the shader generator's standard path)
Ogre::PixelFormat g_shadowTextureFormat = Ogre::PF_DEPTH16;
// the stages of the process that are frozen for a capture, and the time factor of the controllers before the first of them was
UInt32 g_timeFreezes = 0;
Ogre::Real g_frozenTimeFactor = 1.0f;
// the depth bias of the shadow casters
Float32 g_shadowCasterConstantBias = -1.0f;
Float32 g_shadowCasterSlopeBias = -4.0f;

// the visibility flags of what a view can leave out; everything else has all flags
const UInt32 VisibilityGrid = COgreWorkbenchStage::VISIBILITY_GRID;
const UInt32 VisibilityAxes = COgreWorkbenchStage::VISIBILITY_AXES;
const UInt32 VisibilityBounds = COgreWorkbenchStage::VISIBILITY_BOUNDS;
const UInt32 VisibilityOverlay = COgreWorkbenchStage::VISIBILITY_OVERLAY;
const UInt32 VisibilityBackgroundImage = COgreWorkbenchStage::VISIBILITY_BACKGROUNDIMAGE;

const Float32 DegreesToRadians = 3.14159265358979f / 180.0f;

// the attenuation range of a new light of Ogre: what a point or spot light without a range of its own gets
const Float32 UnlimitedLightRange = 100000.0f;

void
AddLine( COgreWorkbenchStage::TLineVertexVector& lines, Float32 x1, Float32 y1, Float32 z1, Float32 x2, Float32 y2, Float32 z2, Float32 r, Float32 g, Float32 b )
{
    COgreWorkbenchStage::SLineVertex a = { x1, y1, z1, r, g, b };
    COgreWorkbenchStage::SLineVertex c = { x2, y2, z2, r, g, b };
    lines.push_back( a );
    lines.push_back( c );
}

/** The depth bias of the stage for the shadow casters of the meshes that the GPU skins, which have a material of their own */
void
ApplySkinnedShadowCasterDepthBias( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::CHardwareSkinningSetup* skinning = PLUGINGLUE::OGRE::COgreGlobal::Instance()->GetRootSetup().GetHardwareSkinningSetup();
    if ( GUCEF_NULL != skinning )
        skinning->SetShadowCasterDepthBias( g_shadowCasterConstantBias, g_shadowCasterSlopeBias );
}

}

/*-------------------------------------------------------------------------//
//                                                                         //
//      IMPLEMENTATION                                                     //
//                                                                         //
//-------------------------------------------------------------------------*/

const UInt32 COgreWorkbenchStage::CheckerSquarePixels;
const CORE::CString COgreWorkbenchStage::ShadowCasterMaterialName = "AssetWorkbench/ShadowCaster";
const UInt32 COgreWorkbenchStage::MaxPreviewSide;

/*-------------------------------------------------------------------------*/

COgreWorkbenchStage::COgreWorkbenchStage( const CORE::CString& name )
    : CIWorkbenchStage()
    , m_name( name )
    , m_sceneManager( GUCEF_NULL )
    , m_camera( GUCEF_NULL )
    , m_cameraNode( GUCEF_NULL )
    , m_transformNode( GUCEF_NULL )
    , m_contentNode( GUCEF_NULL )
    , m_grid( GUCEF_NULL )
    , m_axes( GUCEF_NULL )
    , m_lineObjects()
    , m_lineSets()
    , m_debugOverlays()
    , m_materialPreviews()
    , m_models()
    , m_scenes()
    , m_texture()
    , m_renderTarget( GUCEF_NULL )
    , m_viewport( GUCEF_NULL )
    , m_cameraLightRig( GUCEF_NULL )
    , m_worldLightRig( GUCEF_NULL )
    , m_slots()
    , m_layout( CWorkbenchViewLayout::MakeSingle() )
    , m_backdrop( GUCEF_NULL )
    , m_listener( GUCEF_NULL )
    , m_background( 0.17f, 0.18f, 0.21f, 1.0f )
    , m_width( 0 )
    , m_height( 0 )
    , m_rig()
    , m_lightSlots()
    , m_lightTarget( Ogre::Vector3::ZERO )
    , m_lightCentre( Ogre::Vector3::ZERO )
    , m_lightRadius( 1.0f )
    , m_shadowCasters( 0 )
    , m_shadowScheme()
    , m_shadowCameraSetup()
    , m_boundsShadowCamera( GUCEF_NULL )
    , m_shadowTextureSize( 0 )
    , m_shadowTextureCount( 0 )
    , m_shadowTextureFormat( Ogre::PF_UNKNOWN )
    , m_gridUnit( 0.2f )
    , m_gridVisible( true )
    , m_axesVisible( true )
    , m_wireframe( false )
    , m_dirty( true )
    , m_textureCounter( 0 )
    , m_mainProjection( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE )
    , m_mainOrthoHeight( 0.0f )
    , m_controllerOrthoHeight( 1.0f )
    , m_frameAspect( 0.0f )
    , m_captureTarget( GUCEF_NULL )
    , m_captureScopes( 0 )
    , m_frozenParticles()
    , m_frozenEntities()
    , m_backdropNode( GUCEF_NULL )
    , m_checkerRectangle( GUCEF_NULL )
    , m_imageRectangle( GUCEF_NULL )
    , m_backgroundTexture()
    , m_backgroundMaterial()
    , m_backgroundImageWidth( 0 )
    , m_backgroundImageHeight( 0 )
    , m_backgroundImageHasAlpha( false )
    , m_backgroundFit( CPhotoBackgroundCompositor::IMAGEFIT_FILL )
    , m_backgroundOutputWidth( 0 )
    , m_backgroundOutputHeight( 0 )
    , m_backgroundCounter( 0 )
    , m_lightPowerScale( 1.0f )
    , m_shadingSignature( 0 )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_backgroundCorners[ 0 ] = m_backgroundCorners[ 3 ] = -1.0f;
    m_backgroundCorners[ 1 ] = m_backgroundCorners[ 2 ] = 1.0f;
    CStageLightRig::MakeSeeded( (UInt32) LIGHTPRESET_STUDIO, m_rig );
}

/*-------------------------------------------------------------------------*/

COgreWorkbenchStage::~COgreWorkbenchStage()
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    // a freeze that nobody ended does not hold the time of the other stages
    while ( m_captureScopes > 0 )
        EndCaptureFreeze();
    ReleaseMaterialPreviews();
    ReleaseModels();
    ReleaseScenes();
    Shutdown();
    ReleaseLineSets();
    ReleaseDebugOverlays( false );
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::Initialize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( IsInitialized() )
        return true;
    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() || !COgreWorkbenchMaterials::Ensure() )
        return false;

    try
    {
        Ogre::Root& root = Ogre::Root::getSingleton();
        m_sceneManager = root.createSceneManager( "DefaultSceneManager", m_name.STL_String() );

        // the shader generator knows a scene manager once it is tracked, which the tracker does at the next frame of the Root:
        // a stage that is drawn before that frame (a render texture update) would draw without an active scene manager there
        PLUGINGLUE::OGRE::COgreGlobal* ogreGlobal = PLUGINGLUE::OGRE::COgreGlobal::Instance();
        PLUGINGLUE::OGRE::COgreShaderGeneratorSceneTracker* tracker = GUCEF_NULL == ogreGlobal ? GUCEF_NULL : ogreGlobal->GetRootSetup().GetShaderGeneratorSceneTracker();
        if ( GUCEF_NULL != tracker )
            tracker->AddNewSceneManagers();
        m_camera = m_sceneManager->createCamera( "Camera" );
        m_cameraNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        m_cameraNode->attachObject( m_camera );
        // the camera does not roll: the vertical axis of the world stays vertical on the picture
        m_cameraNode->setFixedYawAxis( true, Ogre::Vector3::UNIT_Y );
        m_transformNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        m_contentNode = m_transformNode->createChildSceneNode();

        // the lights hang on a rig that turns with the camera of the view that is drawn, or on one that stays with the content
        m_cameraLightRig = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        m_cameraLightRig->setPosition( m_lightTarget );
        m_worldLightRig = m_sceneManager->getRootSceneNode()->createChildSceneNode();
        m_worldLightRig->setPosition( m_lightCentre );

        m_grid = m_sceneManager->createManualObject( "Grid" );
        m_grid->setDynamic( true );
        m_axes = m_sceneManager->createManualObject( "Axes" );
        m_axes->setDynamic( true );
        m_grid->setVisibilityFlags( VisibilityGrid );
        m_axes->setVisibilityFlags( VisibilityAxes );
        m_grid->setCastShadows( false );
        m_axes->setCastShadows( false );
        // before the model, so that the model wins where its edges lie on a line. Among passes with equal keys Ogre draws in the order of their addresses
        m_grid->setRenderQueueGroupAndPriority( Ogre::RENDER_QUEUE_MAIN, OGRE_RENDERABLE_DEFAULT_PRIORITY - 2 );
        m_axes->setRenderQueueGroupAndPriority( Ogre::RENDER_QUEUE_MAIN, OGRE_RENDERABLE_DEFAULT_PRIORITY - 1 );
        m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( m_grid );
        m_sceneManager->getRootSceneNode()->createChildSceneNode()->attachObject( m_axes );
        RebuildGrid();

        m_slots.clear();
        SViewSlot first;
        first.camera = m_camera;
        first.node = m_cameraNode;
        m_slots.push_back( first );
        if ( !MakeRenderTexture( width, height ) )
        {
            Shutdown();
            return false;
        }
        ApplyLightRig();
        SetBackgroundColour( 0.17f, 0.18f, 0.21f );
        m_dirty = true;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The stage " << m_name << " cannot be made: " << e.getFullDescription() );
        Shutdown();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::Shutdown( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    // what the overlays and the line sets drew goes with the scene manager: they are told before it is destroyed
    ReleaseDebugOverlays( true );
    for ( TLineSetMap::iterator set = m_lineSets.begin(); set != m_lineSets.end(); ++set )
        set->second->Detach();
    m_frozenParticles.clear();
    m_frozenEntities.clear();
    ReleaseCaptureTarget();
    ReleaseBackdrop();
    ReleaseRenderTexture();
    if ( GUCEF_NULL != m_sceneManager && GUCEF_NULL != Ogre::Root::getSingletonPtr() )
    {
        try
        {
            Ogre::Root::getSingleton().destroySceneManager( m_sceneManager );
        }
        catch ( const Ogre::Exception& e )
        {
            GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The scene manager of " << m_name << " cannot be destroyed: " << e.getFullDescription() );
        }
    }
    m_sceneManager = GUCEF_NULL;
    m_camera = GUCEF_NULL;
    m_cameraNode = GUCEF_NULL;
    m_cameraLightRig = GUCEF_NULL;
    m_worldLightRig = GUCEF_NULL;
    m_lightSlots.clear();
    m_shadowCasters = 0;
    m_shadowScheme.Clear();
    m_shadowTextureSize = 0;
    m_shadowTextureCount = 0;
    m_shadowTextureFormat = Ogre::PF_UNKNOWN;
    m_slots.clear();
    m_layout = CWorkbenchViewLayout::MakeSingle();
    m_contentNode = GUCEF_NULL;
    m_transformNode = GUCEF_NULL;
    m_grid = GUCEF_NULL;
    m_axes = GUCEF_NULL;
    m_lineObjects.clear();
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsInitialized( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_sceneManager && GUCEF_NULL != m_renderTarget;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::MakeRenderTexture( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    if ( width < 1 )
        width = 1;
    if ( height < 1 )
        height = 1;

    // a new name for every texture: the old one may still be known to the render system for a frame
    const CORE::CString textureName = "AssetWorkbench/Stage/" + m_name + "/" + CORE::UInt32ToString( ++m_textureCounter );
    m_texture = Ogre::TextureManager::getSingleton().createManual( textureName.STL_String(), Ogre::RGN_INTERNAL, Ogre::TEX_TYPE_2D,
                                                                  width, height, 0, Ogre::PF_BYTE_RGBA, Ogre::TU_RENDERTARGET );
    if ( !m_texture )
        return false;
    m_renderTarget = m_texture->getBuffer()->getRenderTarget();
    if ( GUCEF_NULL == m_renderTarget )
        return false;
    m_renderTarget->setAutoUpdated( false );
    // a depth buffer of its own: the one of an earlier texture of another size is not shared with this one
    static Ogre::uint16 depthPools = 100;
    m_renderTarget->setDepthBufferPool( ++depthPools );
    m_width = width;
    m_height = height;
    RebuildViewports();
    m_camera->setAspectRatio( (Float32) width / (Float32) height );
    m_dirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseRenderTexture( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_renderTarget && GUCEF_NULL != m_listener )
        m_renderTarget->removeListener( m_listener );
    GUCEF_DELETE m_listener;
    m_listener = GUCEF_NULL;
    for ( size_t i=0; i<m_slots.size(); ++i )
        m_slots[ i ].viewport = GUCEF_NULL;
    m_backdrop = GUCEF_NULL;
    ReleaseRenderTexture( m_texture, m_renderTarget );
    m_bloom.Release();
    m_viewport = GUCEF_NULL;
    m_renderTarget = GUCEF_NULL;
    m_texture.reset();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseRenderTexture( Ogre::TexturePtr& texture, Ogre::RenderTarget* renderTarget )
{GUCEF_TRACE;

    if ( GUCEF_NULL != renderTarget )
        renderTarget->removeAllViewports();
    if ( texture && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
        Ogre::TextureManager::getSingleton().remove( texture );
    texture.reset();
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::Resize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return false;
    if ( width == m_width && height == m_height )
        return true;

    // the new texture and its viewport are made before the old ones go, so a failure leaves the stage as it was
    Ogre::TexturePtr oldTexture = m_texture;
    Ogre::RenderTarget* oldTarget = m_renderTarget;
    try
    {
        if ( !MakeRenderTexture( width, height ) )
        {
            m_texture = oldTexture;
            m_renderTarget = oldTarget;
            return false;
        }
        ReleaseRenderTexture( oldTexture, oldTarget );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The texture of " << m_name << " cannot be resized: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetWidth( void ) const
{GUCEF_TRACE;

    return m_width;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetHeight( void ) const
{GUCEF_TRACE;

    return m_height;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneManager*
COgreWorkbenchStage::GetSceneManager( void ) const
{GUCEF_TRACE;

    return m_sceneManager;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreWorkbenchStage::GetCamera( void ) const
{GUCEF_TRACE;

    return m_camera;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreWorkbenchStage::GetContentNode( void ) const
{GUCEF_TRACE;

    return m_contentNode;
}

/*-------------------------------------------------------------------------*/

Ogre::TexturePtr
COgreWorkbenchStage::GetRenderTexture( void ) const
{GUCEF_TRACE;

    return m_texture;
}

/*-------------------------------------------------------------------------*/

const CORE::CString&
COgreWorkbenchStage::GetName( void ) const
{GUCEF_TRACE;

    return m_name;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetContentTransform( const Float32 rotationDegrees[ 3 ], const Float32 offset[ 3 ], Float32 scale, const Float32 pivot[ 3 ] )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_transformNode || !( scale > 0.0f ) )
        return;
    const Ogre::Quaternion orientation = Ogre::Quaternion( Ogre::Degree( rotationDegrees[ 2 ] ), Ogre::Vector3::UNIT_Z ) *
                                         Ogre::Quaternion( Ogre::Degree( rotationDegrees[ 1 ] ), Ogre::Vector3::UNIT_Y ) *
                                         Ogre::Quaternion( Ogre::Degree( rotationDegrees[ 0 ] ), Ogre::Vector3::UNIT_X );
    const Ogre::Vector3 about( pivot[ 0 ], pivot[ 1 ], pivot[ 2 ] );
    m_transformNode->setOrientation( orientation );
    m_transformNode->setScale( scale, scale, scale );
    m_transformNode->setPosition( about + Ogre::Vector3( offset[ 0 ], offset[ 1 ], offset[ 2 ] ) - orientation * ( about * scale ) );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ResetContentTransform( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( GUCEF_NULL == m_transformNode )
        return;
    m_transformNode->setOrientation( Ogre::Quaternion::IDENTITY );
    m_transformNode->setScale( Ogre::Vector3::UNIT_SCALE );
    m_transformNode->setPosition( Ogre::Vector3::ZERO );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

Ogre::SceneNode*
COgreWorkbenchStage::GetContentTransformNode( void ) const
{GUCEF_TRACE;

    return m_transformNode;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::GetContentToWorld( MATH::CTTransform3D< Float32 >& transform ) const
{GUCEF_TRACE;

    transform = MATH::CTTransform3D< Float32 >();
    if ( GUCEF_NULL == m_contentNode )
        return;
    UpdateNodeTransforms();
    const Ogre::Vector3 position = m_contentNode->_getDerivedPosition();
    const Ogre::Quaternion orientation = m_contentNode->_getDerivedOrientation();
    const Ogre::Vector3 scale = m_contentNode->_getDerivedScale();
    transform.position = MATH::CTVector3D< Float32 >( position.x, position.y, position.z );
    transform.rotation = MATH::CTQuaternion< Float32 >::FromXYZW( orientation.x, orientation.y, orientation.z, orientation.w );
    transform.scale = MATH::CTVector3D< Float32 >( scale.x, scale.y, scale.z );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::GetContentBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >& worldBounds ) const
{GUCEF_TRACE;

    worldBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >();
    UpdateNodeTransforms();
    Ogre::AxisAlignedBox bounds;
    MergeEntityBounds( m_contentNode, bounds );
    if ( !bounds.isFinite() )
        return;
    worldBounds = GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( bounds.getMinimum().x, bounds.getMinimum().y, bounds.getMinimum().z ),
                                                           MATH::CTPoint3D< Float32 >( bounds.getMaximum().x, bounds.getMaximum().y, bounds.getMaximum().z ) );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::CollectContentInfo( CStageContentInfo& info ) const
{GUCEF_TRACE;

    UpdateNodeTransforms();
    CollectEntityInfo( m_contentNode, info );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::UpdateNodeTransforms( void ) const
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_sceneManager )
        m_sceneManager->getRootSceneNode()->_update( true, false );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::MergeEntityBounds( Ogre::SceneNode* root, Ogre::AxisAlignedBox& bounds )
{GUCEF_TRACE;

    if ( GUCEF_NULL == root )
        return;
    GUCEF::vector< Ogre::SceneNode* > nodes;
    nodes.push_back( root );
    while ( !nodes.empty() )
    {
        Ogre::SceneNode* node = nodes.back();
        nodes.pop_back();
        for ( size_t i=0; i<node->numAttachedObjects(); ++i )
        {
            Ogre::MovableObject* object = node->getAttachedObject( i );
            if ( "Entity" != object->getMovableType() )
                continue;
            const Ogre::AxisAlignedBox& objectBox = object->getWorldBoundingBox( true );
            if ( objectBox.isFinite() )
                bounds.merge( objectBox );
        }
        Ogre::Node::ChildNodeMap::const_iterator child = node->getChildren().begin();
        while ( child != node->getChildren().end() )
        {
            nodes.push_back( static_cast< Ogre::SceneNode* >( *child ) );
            ++child;
        }
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::CollectEntityInfo( Ogre::SceneNode* root, CStageContentInfo& info )
{GUCEF_TRACE;

    if ( GUCEF_NULL == root )
        return;
    Ogre::AxisAlignedBox bounds;
    MergeEntityBounds( root, bounds );

    SMeshStatistics sum = info.GetStatistics();
    UInt32 meshCount = info.GetMeshCount();
    GUCEF::set< CORE::CString > counted;
    GUCEF::vector< Ogre::SceneNode* > nodes;
    nodes.push_back( root );
    while ( !nodes.empty() )
    {
        Ogre::SceneNode* node = nodes.back();
        nodes.pop_back();
        for ( size_t i=0; i<node->numAttachedObjects(); ++i )
        {
            Ogre::MovableObject* object = node->getAttachedObject( i );
            if ( "Entity" != object->getMovableType() )
                continue;
            const Ogre::MeshPtr& mesh = static_cast< Ogre::Entity* >( object )->getMesh();
            if ( !mesh || !counted.insert( CORE::CString( mesh->getName() ) ).second )
                continue;
            SMeshStatistics one;
            COgreMeshInspector::GetStatistics( mesh, one );
            const bool first = 0 == meshCount;
            ++meshCount;
            sum.subMeshCount += one.subMeshCount;
            sum.vertexCount += one.vertexCount;
            sum.triangleCount += one.triangleCount;
            sum.boneCount += one.boneCount;
            sum.animationCount += one.animationCount;
            sum.materialCount += one.materialCount;
            sum.textureCount += one.textureCount;
            sum.textureMemory += one.textureMemory;
            if ( one.lodLevelCount > sum.lodLevelCount )
                sum.lodLevelCount = one.lodLevelCount;
            if ( one.uvSetCount > sum.uvSetCount )
                sum.uvSetCount = one.uvSetCount;
            sum.hasNormals = first ? one.hasNormals : sum.hasNormals && one.hasNormals;
            sum.hasTangents = first ? one.hasTangents : sum.hasTangents && one.hasTangents;
            sum.hasVertexColours = sum.hasVertexColours || one.hasVertexColours;
            sum.hasSkeleton = sum.hasSkeleton || one.hasSkeleton;
            if ( one.boundingRadius > sum.boundingRadius )
                sum.boundingRadius = one.boundingRadius;
        }
        Ogre::Node::ChildNodeMap::const_iterator child = node->getChildren().begin();
        while ( child != node->getChildren().end() )
        {
            nodes.push_back( static_cast< Ogre::SceneNode* >( *child ) );
            ++child;
        }
    }
    info.SetStatistics( sum );
    info.SetMeshCount( meshCount );
    if ( bounds.isFinite() )
    {
        info.SetHasBounds( true );
        info.SetBounds( GEOMETRY::CTAxisAlignedBox3D< Float32 >( MATH::CTPoint3D< Float32 >( bounds.getMinimum().x, bounds.getMinimum().y, bounds.getMinimum().z ),
                                                                 MATH::CTPoint3D< Float32 >( bounds.getMaximum().x, bounds.getMaximum().y, bounds.getMaximum().z ) ) );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ApplyController( const COrbitController& controller )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return;
    const COrbitController::SVector3 eye = controller.GetEye();
    const COrbitController::SVector3& target = controller.GetTarget();
    m_cameraNode->setPosition( eye.x, eye.y, eye.z );
    m_cameraNode->lookAt( Ogre::Vector3( target.x, target.y, target.z ), Ogre::Node::TS_WORLD );
    m_camera->setFOVy( Ogre::Degree( controller.GetFieldOfView() ) );
    m_camera->setNearClipDistance( controller.GetNearClipDistance() );
    m_camera->setFarClipDistance( controller.GetFarClipDistance() );
    m_camera->setAspectRatio( m_slots.empty() || 0 == m_slots[ 0 ].height ? (Float32) m_width / (Float32) ( m_height > 0 ? m_height : 1 ) : (Float32) m_slots[ 0 ].width / (Float32) m_slots[ 0 ].height );
    m_controllerOrthoHeight = 2.0f * controller.GetDistance() * tanf( 0.5f * controller.GetFieldOfView() * DegreesToRadians );
    ApplyMainProjection();
    m_cameraLightRig->setOrientation( m_cameraNode->getOrientation() );
    // while a photo is rendered (CStageCaptureScope) the lights stay where they are: its tiles see one scene
    if ( 0 == m_captureScopes )
    {
        m_lightTarget = Ogre::Vector3( target.x, target.y, target.z );
        m_cameraLightRig->setPosition( m_lightTarget );
        const COrbitController::SVector3& centre = controller.GetBoundsCenter();
        m_lightCentre = Ogre::Vector3( centre.x, centre.y, centre.z );
        m_worldLightRig->setPosition( m_lightCentre );
        if ( controller.GetBoundsRadius() != m_lightRadius )
        {
            // point and spot lights are placed and fade in units of the radius of the content
            m_lightRadius = controller.GetBoundsRadius();
            for ( UInt32 i=0; i<(UInt32) m_lightSlots.size(); ++i )
                PlaceLight( i );
        }
    }

    // the other views: perspective ones follow the camera, orthographic ones look at the same point from their side
    for ( UInt32 i=1; i<(UInt32) m_slots.size() && i<m_layout.GetCellCount(); ++i )
    {
        if ( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == m_layout.GetCell( i ).projection )
        {
            Ogre::Camera* camera = m_slots[ i ].camera;
            m_slots[ i ].node->setPosition( eye.x, eye.y, eye.z );
            m_slots[ i ].node->lookAt( Ogre::Vector3( target.x, target.y, target.z ), Ogre::Node::TS_WORLD );
            camera->setFOVy( Ogre::Degree( controller.GetFieldOfView() ) );
            camera->setNearClipDistance( controller.GetNearClipDistance() );
            camera->setFarClipDistance( controller.GetFarClipDistance() );
            camera->setAspectRatio( 0 == m_slots[ i ].height ? 1.0f : (Float32) m_slots[ i ].width / (Float32) m_slots[ i ].height );
        }
        else
            PositionOrthographic( i, controller );
    }
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::PositionOrthographic( UInt32 viewIndex, const COrbitController& controller )
{GUCEF_TRACE;

    SViewSlot& slot = m_slots[ viewIndex ];
    // a box is looked at from its middle: the target of the perspective camera is moved to centre what the box covers in that view
    const COrbitController::SVector3& target = controller.IsBoxCentredOnCovered() ? controller.GetBoundsCenter() : controller.GetTarget();
    const Float32 radius = controller.GetBoundsRadius();

    // the axes the camera looks along, to its right and up; a picture from the front looks down -z with +x to the right, from the
    // side down -x with -z to the right, from the top down -y with +x to the right and -z up
    Ogre::Vector3 forward( 0.0f, 0.0f, -1.0f ), right( 1.0f, 0.0f, 0.0f ), up( 0.0f, 1.0f, 0.0f );
    switch ( m_layout.GetCell( viewIndex ).direction )
    {
        case CWorkbenchViewLayout::DIRECTION_SIDE:  { forward = Ogre::Vector3( -1.0f, 0.0f, 0.0f ); right = Ogre::Vector3( 0.0f, 0.0f, -1.0f ); break; }
        case CWorkbenchViewLayout::DIRECTION_TOP:   { forward = Ogre::Vector3( 0.0f, -1.0f, 0.0f ); up = Ogre::Vector3( 0.0f, 0.0f, -1.0f ); break; }
        default:                                    { break; }
    }
    const Ogre::Vector3 center( target.x, target.y, target.z );
    const Ogre::Vector3 eye = center - forward * ( 4.0f * radius );
    slot.node->setFixedYawAxis( false );
    slot.node->setPosition( eye );
    slot.node->setOrientation( Ogre::Quaternion( right, up, -forward ) );

    // the extent holds the whole sphere of the bounds, whatever the shape of the view is, and does not follow the zoom of the perspective view
    const Float32 aspect = 0 == slot.height ? 1.0f : (Float32) slot.width / (Float32) slot.height;
    Float32 extent = 2.0f * radius * 1.12f;
    if ( aspect < 1.0f )
        extent /= aspect;
    if ( controller.HasBoundsBox() )
    {
        // a box: the sides that this view shows decide, and the box fills the part of the view that the controller asks for
        const COrbitController::SVector3& low = controller.GetBoundsMinimum();
        const COrbitController::SVector3& high = controller.GetBoundsMaximum();
        const Float32 size[ 3 ] = { high.x - low.x, high.y - low.y, high.z - low.z };
        const Float32 width = fabsf( right.x ) * size[ 0 ] + fabsf( right.y ) * size[ 1 ] + fabsf( right.z ) * size[ 2 ];
        const Float32 height = fabsf( up.x ) * size[ 0 ] + fabsf( up.y ) * size[ 1 ] + fabsf( up.z ) * size[ 2 ];
        const Float32 fill = controller.GetFillFraction();
        const Float32 fromHeight = height / fill;
        const Float32 fromWidth = width / ( fill * aspect );
        extent = fromHeight > fromWidth ? fromHeight : fromWidth;
        if ( extent < 1e-5f )
            extent = 1e-5f;
    }
    slot.camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
    slot.camera->setOrthoWindowHeight( extent );
    slot.camera->setAspectRatio( aspect );
    slot.camera->setNearClipDistance( 0.5f * radius );
    slot.camera->setFarClipDistance( 8.0f * radius );
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetCaptureMask( bool includeOverlays )
{GUCEF_TRACE;

    return CStageVisibilityMask::GetCaptureMask( includeOverlays );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetBackgroundColour( Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    SetBackgroundColour( red, green, blue, 1.0f );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetBackgroundColour( Float32 red, Float32 green, Float32 blue, Float32 alpha )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_background = Ogre::ColourValue( red, green, blue, alpha < 0.0f ? 0.0f : ( alpha > 1.0f ? 1.0f : alpha ) );
    // the views clear with alpha 1: the alpha of the render texture is not what a photo uses
    const Ogre::ColourValue clear( red, green, blue, 1.0f );
    for ( size_t i=0; i<m_slots.size(); ++i )
        if ( GUCEF_NULL != m_slots[ i ].viewport )
            m_slots[ i ].viewport->setBackgroundColour( clear );
    UpdateBackdrop();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::GetBackgroundColour( Float32& red, Float32& green, Float32& blue, Float32& alpha ) const
{GUCEF_TRACE;

    red = m_background.r;
    green = m_background.g;
    blue = m_background.b;
    alpha = m_background.a;
}

/*-------------------------------------------------------------------------*/

Ogre::Rectangle2D*
COgreWorkbenchStage::MakeBackdropRectangle( Ogre::uint8 renderQueue )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_backdropNode )
        m_backdropNode = m_sceneManager->getRootSceneNode()->createChildSceneNode();
    Ogre::Rectangle2D* rectangle = OGRE_NEW Ogre::Rectangle2D( true );
    rectangle->setRenderQueueGroup( renderQueue );
    rectangle->setVisibilityFlags( VisibilityBackgroundImage );
    rectangle->setQueryFlags( 0 );
    rectangle->setCastShadows( false );
    rectangle->setBoundingBox( Ogre::AxisAlignedBox::BOX_INFINITE );
    m_backdropNode->attachObject( rectangle );
    return rectangle;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::UpdateBackdrop( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager || m_slots.empty() || 0 == m_slots[ 0 ].width || 0 == m_slots[ 0 ].height )
        return;
    const bool image = !!m_backgroundMaterial;
    const bool checker = image ? m_backgroundImageHasAlpha : m_background.a < 1.0f;
    try
    {
        Float32 corners[ 4 ] = { -1.0f, 1.0f, 1.0f, -1.0f };
        if ( image )
        {
            const UInt32 width = m_backgroundOutputWidth > 0 ? m_backgroundOutputWidth : m_slots[ 0 ].width;
            const UInt32 height = m_backgroundOutputHeight > 0 ? m_backgroundOutputHeight : m_slots[ 0 ].height;
            CPhotoBackgroundCompositor::SPlacement placement;
            if ( !CPhotoBackgroundCompositor::ComputePlacement( m_backgroundImageWidth, m_backgroundImageHeight, width, height, m_backgroundFit, placement ) )
                return;
            corners[ 0 ] = (Float32) ( -1.0 + 2.0 * (Float64) placement.left / (Float64) width );
            corners[ 1 ] = (Float32) ( 1.0 - 2.0 * (Float64) placement.top / (Float64) height );
            corners[ 2 ] = (Float32) ( -1.0 + 2.0 * ( (Float64) placement.left + (Float64) placement.width ) / (Float64) width );
            corners[ 3 ] = (Float32) ( 1.0 - 2.0 * ( (Float64) placement.top + (Float64) placement.height ) / (Float64) height );
            for ( UInt32 i=0; i<4; ++i )
                m_backgroundCorners[ i ] = corners[ i ];
            if ( GUCEF_NULL == m_imageRectangle )
                m_imageRectangle = MakeBackdropRectangle( Ogre::RENDER_QUEUE_BACKGROUND + 1 );
            m_imageRectangle->setMaterial( m_backgroundMaterial );
            m_imageRectangle->setCorners( corners[ 0 ], corners[ 1 ], corners[ 2 ], corners[ 3 ] );
        }
        if ( GUCEF_NULL != m_imageRectangle )
            m_imageRectangle->setVisible( image );

        if ( checker )
        {
            if ( GUCEF_NULL == m_checkerRectangle )
            {
                m_checkerRectangle = MakeBackdropRectangle( Ogre::RENDER_QUEUE_BACKGROUND );
                m_checkerRectangle->setMaterial( Ogre::MaterialManager::getSingleton().getByName( COgreWorkbenchMaterials::TransparencyCheckerMaterialName.STL_String(), Ogre::RGN_INTERNAL ) );
            }
            // behind the picture only the part of it inside the view
            const Float32 left = corners[ 0 ] > -1.0f ? corners[ 0 ] : -1.0f;
            const Float32 top = corners[ 1 ] < 1.0f ? corners[ 1 ] : 1.0f;
            const Float32 right = corners[ 2 ] < 1.0f ? corners[ 2 ] : 1.0f;
            const Float32 bottom = corners[ 3 ] > -1.0f ? corners[ 3 ] : -1.0f;
            m_checkerRectangle->setCorners( left, top, right, bottom );
            // a repeat of the texture is two squares
            const Float32 perX = 0.5f * (Float32) m_slots[ 0 ].width / (Float32) ( 2 * CheckerSquarePixels );
            const Float32 perY = 0.5f * (Float32) m_slots[ 0 ].height / (Float32) ( 2 * CheckerSquarePixels );
            const Float32 u0 = ( left + 1.0f ) * perX;
            const Float32 u1 = ( right + 1.0f ) * perX;
            const Float32 v0 = ( 1.0f - top ) * perY;
            const Float32 v1 = ( 1.0f - bottom ) * perY;
            m_checkerRectangle->setUVs( Ogre::Vector2( u0, v0 ), Ogre::Vector2( u0, v1 ), Ogre::Vector2( u1, v0 ), Ogre::Vector2( u1, v1 ) );
        }
        if ( GUCEF_NULL != m_checkerRectangle )
            m_checkerRectangle->setVisible( checker );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The backdrop of " << m_name << " cannot be made: " << e.getFullDescription() );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseBackgroundTexture( void )
{GUCEF_TRACE;

    try
    {
        if ( GUCEF_NULL != m_imageRectangle )
        {
            m_imageRectangle->setVisible( false );
            m_imageRectangle->setMaterial( Ogre::MaterialManager::getSingleton().getByName( COgreWorkbenchMaterials::TransparencyCheckerMaterialName.STL_String(), Ogre::RGN_INTERNAL ) );
        }
        if ( m_backgroundMaterial && GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() )
        {
            Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
            if ( GUCEF_NULL != generator )
                generator->removeAllShaderBasedTechniques( *m_backgroundMaterial );
            Ogre::MaterialManager::getSingleton().remove( m_backgroundMaterial );
        }
        if ( m_backgroundTexture && GUCEF_NULL != Ogre::TextureManager::getSingletonPtr() )
            Ogre::TextureManager::getSingleton().remove( m_backgroundTexture );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The background picture of " << m_name << " cannot be released: " << e.getFullDescription() );
    }
    m_backgroundMaterial.reset();
    m_backgroundTexture.reset();
    m_backgroundImageWidth = 0;
    m_backgroundImageHeight = 0;
    m_backgroundImageHasAlpha = false;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseBackdrop( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == Ogre::Root::getSingletonPtr() )
    {
        // the objects went with the Root
        m_imageRectangle = GUCEF_NULL;
        m_checkerRectangle = GUCEF_NULL;
        m_backdropNode = GUCEF_NULL;
        m_backgroundMaterial.reset();
        m_backgroundTexture.reset();
        return;
    }
    ReleaseBackgroundTexture();
    if ( GUCEF_NULL != m_backdropNode )
        m_backdropNode->detachAllObjects();
    OGRE_DELETE m_imageRectangle;
    OGRE_DELETE m_checkerRectangle;
    m_imageRectangle = GUCEF_NULL;
    m_checkerRectangle = GUCEF_NULL;
    if ( GUCEF_NULL != m_backdropNode && GUCEF_NULL != m_sceneManager )
        m_sceneManager->destroySceneNode( m_backdropNode );
    m_backdropNode = GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::SetBackgroundImage( const IMAGE::TPixelMapPtr& image, CPhotoBackgroundCompositor::EImageFit fit )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return false;
    ReleaseBackgroundTexture();
    m_backgroundFit = fit;
    m_dirty = true;
    if ( image.IsNULL() )
    {
        UpdateBackdrop();
        return true;
    }

    CORE::CString problem;
    IMAGE::TPixelMapPtr rgba;
    bool ok = CWorkbenchImageReader::ConvertToRgba8( *image, rgba, problem );
    const UInt32 width = image->GetWidthInPixels();
    const UInt32 height = image->GetHeightInPixels();
    const UInt32 longest = width > height ? width : height;
    if ( ok && longest > MaxPreviewSide )
    {
        CPhotoBackgroundCompositor::SPlacement whole;
        whole.width = (UInt32) ( (UInt64) width * MaxPreviewSide / longest );
        whole.height = (UInt32) ( (UInt64) height * MaxPreviewSide / longest );
        whole.width = whole.width < 1 ? 1 : whole.width;
        whole.height = whole.height < 1 ? 1 : whole.height;
        IMAGE::TPixelMapPtr smaller( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, whole.width, whole.height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        ok = CPhotoBackgroundCompositor::DrawImage( *rgba, whole, *smaller );
        rgba = smaller;
    }
    if ( ok )
    {
        try
        {
            const UInt8* data = static_cast< const UInt8* >( rgba->GetDataPtr() );
            const size_t pixels = (size_t) rgba->GetWidthInPixels() * rgba->GetHeightInPixels();
            bool alpha = false;
            for ( size_t i=0; !alpha && i<pixels; ++i )
                alpha = 255 != data[ i * 4 + 3 ];

            // a new name for every picture: the shader generator may remember the one before
            const CORE::CString name = "AssetWorkbench/Background/" + m_name + "/" + CORE::UInt32ToString( ++m_backgroundCounter );
            Ogre::Image wrapper;
            wrapper.loadDynamicImage( static_cast< Ogre::uchar* >( rgba->GetDataPtr() ), rgba->GetWidthInPixels(), rgba->GetHeightInPixels(), 1, Ogre::PF_BYTE_RGBA );
            m_backgroundTexture = Ogre::TextureManager::getSingleton().loadImage( name.STL_String(), Ogre::RGN_INTERNAL, wrapper );
            m_backgroundMaterial = Ogre::MaterialManager::getSingleton().create( name.STL_String(), Ogre::RGN_INTERNAL );
            Ogre::Pass* pass = m_backgroundMaterial->getTechnique( 0 )->getPass( 0 );
            pass->setLightingEnabled( false );
            pass->setDepthCheckEnabled( false );
            pass->setDepthWriteEnabled( false );
            pass->setCullingMode( Ogre::CULL_NONE );
            pass->setPolygonModeOverrideable( false );
            if ( alpha )
                pass->setSceneBlending( Ogre::SBT_TRANSPARENT_ALPHA );
            Ogre::TextureUnitState* unit = pass->createTextureUnitState( name.STL_String() );
            unit->setTextureAddressingMode( Ogre::TextureUnitState::TAM_CLAMP );
            // the picture is parallel to the screen: anisotropy adds nothing, and the software rasteriser of Mesa blurs with it
            unit->setTextureFiltering( Ogre::TFO_TRILINEAR );
            unit->setTextureAnisotropy( 1 );
            m_backgroundImageWidth = width;
            m_backgroundImageHeight = height;
            m_backgroundImageHasAlpha = alpha;
        }
        catch ( const Ogre::Exception& e )
        {
            problem = e.getFullDescription();
            ok = false;
        }
    }
    if ( !ok )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The background picture of " << m_name << " cannot be made: " << problem );
        ReleaseBackgroundTexture();
    }
    UpdateBackdrop();
    return ok;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::HasBackgroundImage( void ) const
{GUCEF_TRACE;

    return !!m_backgroundMaterial;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetBackgroundOutputSize( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_backgroundOutputWidth = width;
    m_backgroundOutputHeight = height;
    UpdateBackdrop();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::GetBackgroundImageCorners( Float32& left, Float32& top, Float32& right, Float32& bottom ) const
{GUCEF_TRACE;

    if ( !m_backgroundMaterial )
        return false;
    left = m_backgroundCorners[ 0 ];
    top = m_backgroundCorners[ 1 ];
    right = m_backgroundCorners[ 2 ];
    bottom = m_backgroundCorners[ 3 ];
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsTransparencyBackdropVisible( void ) const
{GUCEF_TRACE;

    return GUCEF_NULL != m_checkerRectangle && m_checkerRectangle->getVisible();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetMainProjection( CWorkbenchViewLayout::EProjection projection, Float32 orthoHeight )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_mainProjection = projection;
    m_mainOrthoHeight = orthoHeight;
    ApplyMainProjection();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

CWorkbenchViewLayout::EProjection
COgreWorkbenchStage::GetMainProjection( void ) const
{GUCEF_TRACE;

    return m_mainProjection;
}

/*-------------------------------------------------------------------------*/

Float32
COgreWorkbenchStage::GetMainOrthoHeight( void ) const
{GUCEF_TRACE;

    const Float32 height = m_mainOrthoHeight > 0.0f ? m_mainOrthoHeight : m_controllerOrthoHeight;
    return height > 1e-6f ? height : 1e-6f;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ApplyMainProjection( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_camera )
        return;
    if ( CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC == m_mainProjection )
    {
        m_camera->setProjectionType( Ogre::PT_ORTHOGRAPHIC );
        m_camera->setOrthoWindowHeight( GetMainOrthoHeight() );
    }
    else
        m_camera->setProjectionType( Ogre::PT_PERSPECTIVE );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetViewFrameAspect( Float32 aspect )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( aspect < 0.0f )
        aspect = 0.0f;
    if ( aspect == m_frameAspect )
        return;
    m_frameAspect = aspect;
    RebuildViewports();
    if ( GUCEF_NULL != m_camera && !m_slots.empty() && m_slots[ 0 ].height > 0 )
        m_camera->setAspectRatio( (Float32) m_slots[ 0 ].width / (Float32) m_slots[ 0 ].height );
    ApplyMainProjection();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

Float32
COgreWorkbenchStage::GetViewFrameAspect( void ) const
{GUCEF_TRACE;

    return m_frameAspect;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetLightRig( const CStageLightRig& rig )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_rig = rig;
    if ( m_rig.lights.size() > (size_t) CStageLightRig::MaxLights )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_IMPORTANT, "COgreWorkbenchStage: The rig " << m_rig.name << " has more than " << CStageLightRig::MaxLights << " lights, the others are left out" );
        m_rig.lights.erase( m_rig.lights.begin() + CStageLightRig::MaxLights, m_rig.lights.end() );
    }
    ApplyLightRig();
}

/*-------------------------------------------------------------------------*/

const CStageLightRig&
COgreWorkbenchStage::GetLightRig( void ) const
{GUCEF_TRACE;

    return m_rig;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetLightCount( void ) const
{GUCEF_TRACE;

    return (UInt32) m_lightSlots.size();
}

/*-------------------------------------------------------------------------*/

Ogre::Light*
COgreWorkbenchStage::GetLight( UInt32 index ) const
{GUCEF_TRACE;

    return index < (UInt32) m_lightSlots.size() ? m_lightSlots[ index ].light : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ApplyLightRig( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager || GUCEF_NULL == m_cameraLightRig )
        return;
    try
    {
        const UInt32 count = (UInt32) m_rig.lights.size();
        while ( (UInt32) m_lightSlots.size() < count )
        {
            const CORE::CString name = "Light/" + CORE::UInt32ToString( (UInt32) m_lightSlots.size() );
            SLightSlot slot;
            slot.light = m_sceneManager->createLight( name.STL_String(), Ogre::Light::LT_DIRECTIONAL );
            slot.node = m_cameraLightRig->createChildSceneNode();
            slot.node->attachObject( slot.light );
            m_lightSlots.push_back( slot );
        }
        while ( (UInt32) m_lightSlots.size() > count )
        {
            SLightSlot& slot = m_lightSlots.back();
            slot.node->detachObject( slot.light );
            m_sceneManager->destroyLight( slot.light );
            m_sceneManager->destroySceneNode( slot.node );
            m_lightSlots.pop_back();
        }
        for ( UInt32 i=0; i<count; ++i )
            PlaceLight( i );
        m_sceneManager->setAmbientLight( Ogre::ColourValue( m_rig.ambient[ 0 ], m_rig.ambient[ 1 ], m_rig.ambient[ 2 ], 1.0f ) );
        ApplyShadows();
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The lights of the rig " << m_rig.name << " cannot be made in " << m_name << ": " << e.getFullDescription() );
    }
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ApplyShadows( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;

    UInt32 casters = 0;
    if ( m_rig.shadows )
    {
        for ( UInt32 i=0; i<(UInt32) m_rig.lights.size() && i<(UInt32) m_lightSlots.size(); ++i )
        {
            const SStageLight& light = m_rig.lights[ i ];
            if ( light.enabled && light.castShadows && SStageLight::LIGHTTYPE_POINT != light.type )
                ++casters;
        }
    }
    if ( casters > 0 && !EnsureShadowScheme( casters ) )
    {
        GUCEF_WARNING_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The rig " << m_rig.name << " asks for shadows but " << m_name
                           << " cannot draw them without the shader generator: it is drawn without shadows" );
        casters = 0;
    }

    if ( 0 == casters )
    {
        if ( Ogre::SHADOWTYPE_NONE != m_sceneManager->getShadowTechnique() )
            m_sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_NONE );
        m_shadowCasters = 0;
        m_shadowScheme.Clear();
        m_shadowTextureSize = 0;
        m_shadowTextureCount = 0;
        m_shadowTextureFormat = Ogre::PF_UNKNOWN;
        ApplyShadowScheme();
        return;
    }

    UInt32 size = m_rig.shadowMapSize;
    size = size < 256 ? 256 : ( size > 8192 ? 8192 : size );
    if ( !m_shadowCameraSetup )
    {
        // owned by Ogre's shared pointer, which deletes it with plain delete
        m_boundsShadowCamera = new COgreBoundsShadowCameraSetup();
        m_shadowCameraSetup = Ogre::ShadowCameraSetupPtr( m_boundsShadowCamera );
    }
    if ( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED != m_sceneManager->getShadowTechnique() )
    {
        // texture shadows that the generated shaders apply in the lighting of every light that casts (no extra passes)
        m_sceneManager->setShadowTechnique( Ogre::SHADOWTYPE_TEXTURE_ADDITIVE_INTEGRATED );
        m_sceneManager->setShadowTextureCountPerLightType( Ogre::Light::LT_DIRECTIONAL, 1 );
        m_sceneManager->setShadowTextureCountPerLightType( Ogre::Light::LT_SPOTLIGHT, 1 );
        m_sceneManager->setShadowTextureCountPerLightType( Ogre::Light::LT_POINT, 1 );
        m_sceneManager->setShadowTextureSelfShadow( true );
        m_sceneManager->setShadowCameraSetup( m_shadowCameraSetup );
        m_sceneManager->setShadowTextureCasterMaterial( EnsureShadowCasterMaterial() );
    }
    if ( size != m_shadowTextureSize || casters != m_shadowTextureCount || g_shadowTextureFormat != m_shadowTextureFormat )
    {
        m_sceneManager->setShadowTextureSettings( (unsigned short) size, casters, g_shadowTextureFormat );
        m_shadowTextureSize = size;
        m_shadowTextureCount = casters;
        m_shadowTextureFormat = g_shadowTextureFormat;
    }
    m_shadowCasters = casters;
    m_shadowScheme = GetShadowSchemeName( casters );
    ApplyShadowScheme();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ApplyShadowScheme( void )
{GUCEF_TRACE;

    Ogre::RenderSystem* renderSystem = GUCEF_NULL == Ogre::Root::getSingletonPtr() ? GUCEF_NULL : Ogre::Root::getSingleton().getRenderSystem();
    if ( GUCEF_NULL == m_renderTarget || GUCEF_NULL == renderSystem )
        return;
    // without shadows the views draw with the scheme every new viewport gets
    const Ogre::String scheme = m_shadowScheme.IsNULLOrEmpty() ? renderSystem->_getDefaultViewportMaterialScheme() : Ogre::String( m_shadowScheme.C_String() );
    for ( unsigned short i=0; i<m_renderTarget->getNumViewports(); ++i )
        m_renderTarget->getViewport( i )->setMaterialScheme( scheme );
    if ( GUCEF_NULL != m_captureTarget && GUCEF_NULL != m_captureTarget->GetViewport() )
        m_captureTarget->GetViewport()->setMaterialScheme( scheme );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::UpdateShadowBounds( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_boundsShadowCamera || GUCEF_NULL == m_transformNode )
        return;

    // the world bounds of what casts a shadow below the content, without the overlays: the same for every view and every tile
    m_transformNode->_update( true, false );
    const UInt32 overlays = VisibilityGrid | VisibilityAxes | VisibilityBounds | VisibilityOverlay | VisibilityBackgroundImage;
    Ogre::AxisAlignedBox box;
    GUCEF::vector< Ogre::SceneNode* > nodes;
    nodes.push_back( m_transformNode );
    while ( !nodes.empty() )
    {
        Ogre::SceneNode* node = nodes.back();
        nodes.pop_back();
        const Ogre::SceneNode::ObjectMap& objects = node->getAttachedObjects();
        for ( size_t i=0; i<objects.size(); ++i )
        {
            const Ogre::MovableObject* object = objects[ i ];
            if ( !object->isVisible() || !object->getCastShadows() || 0 != ( object->getVisibilityFlags() & overlays ) )
                continue;
            const Ogre::AxisAlignedBox& objectBox = object->getWorldBoundingBox( true );
            if ( objectBox.isFinite() )
                box.merge( objectBox );
        }
        const Ogre::Node::ChildNodeMap& children = node->getChildren();
        for ( size_t i=0; i<children.size(); ++i )
            nodes.push_back( static_cast< Ogre::SceneNode* >( children[ i ] ) );
    }
    if ( box.isFinite() )
        m_boundsShadowCamera->SetBounds( box.getCenter(), 0.5f * box.getSize().length() );
    else
        m_boundsShadowCamera->SetBounds( m_lightCentre, m_lightRadius );
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::EnsureShadowScheme( UInt32 shadowCasterCount )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator || 0 == shadowCasterCount )
        return false;
    const CORE::CString scheme = GetShadowSchemeName( shadowCasterCount );
    if ( generator->hasRenderState( scheme.STL_String() ) )
        return true;
    try
    {
        // the scheme of the shader generator with the built-in sub render states and shadow mapping for this many lights; the
        // technique resolver of the Ogre glue makes the techniques of a material for it from the default scheme, with the
        // material's own render state (normal maps, metal roughness) of the default scheme
        generator->createScheme( scheme.STL_String() );
        Ogre::RTShader::RenderState* renderState = generator->getRenderState( scheme.STL_String() );
        Ogre::RTShader::SubRenderState* shadowMapping = generator->createSubRenderState( Ogre::RTShader::SRS_SHADOW_MAPPING );
        shadowMapping->setParameter( "light_count", CORE::UInt32ToString( shadowCasterCount ).STL_String() );
        renderState->addTemplateSubRenderState( shadowMapping );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The shadow scheme " << scheme << " cannot be made: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::AreShadowsActive( void ) const
{GUCEF_TRACE;

    return m_shadowCasters > 0;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetShadowCasterCount( void ) const
{GUCEF_TRACE;

    return m_shadowCasters;
}

/*-------------------------------------------------------------------------*/

CORE::CString
COgreWorkbenchStage::GetShadowSchemeName( UInt32 shadowCasterCount )
{GUCEF_TRACE;

    return "AssetWorkbench/Shadows/" + CORE::UInt32ToString( shadowCasterCount );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetShadowTextureFormat( Ogre::PixelFormat format )
{GUCEF_TRACE;

    if ( format == g_shadowTextureFormat )
        return;
    g_shadowTextureFormat = format;
    // whether the sampler compares depth is part of the generated shaders
    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( GUCEF_NULL == generator )
        return;
    for ( UInt32 i=1; i<=CStageLightRig::MaxLights; ++i )
    {
        const CORE::CString scheme = GetShadowSchemeName( i );
        if ( generator->hasRenderState( scheme.STL_String() ) )
            generator->invalidateScheme( scheme.STL_String() );
    }
}

/*-------------------------------------------------------------------------*/

Ogre::PixelFormat
COgreWorkbenchStage::GetShadowTextureFormat( void )
{GUCEF_TRACE;

    return g_shadowTextureFormat;
}

/*-------------------------------------------------------------------------*/

Ogre::MaterialPtr
COgreWorkbenchStage::EnsureShadowCasterMaterial( void )
{GUCEF_TRACE;

    Ogre::MaterialManager& materials = Ogre::MaterialManager::getSingleton();
    Ogre::MaterialPtr caster = materials.getByName( ShadowCasterMaterialName.STL_String(), Ogre::RGN_INTERNAL );
    if ( !caster )
    {
        // Ogre's caster (black, no fog) with a depth bias of the workbench
        Ogre::MaterialPtr ogreCaster = materials.getByName( "Ogre/TextureShadowCaster", Ogre::RGN_INTERNAL );
        if ( !ogreCaster )
            ogreCaster = materials.getByName( "Ogre/TextureShadowCaster" );
        if ( !ogreCaster )
            return Ogre::MaterialPtr();
        caster = ogreCaster->clone( ShadowCasterMaterialName.STL_String(), Ogre::RGN_INTERNAL );
    }
    caster->getTechnique( 0 )->getPass( 0 )->setDepthBias( g_shadowCasterConstantBias, g_shadowCasterSlopeBias );
    ApplySkinnedShadowCasterDepthBias();
    return caster;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetShadowCasterDepthBias( Float32 constantBias, Float32 slopeScaleBias )
{GUCEF_TRACE;

    g_shadowCasterConstantBias = constantBias;
    g_shadowCasterSlopeBias = slopeScaleBias;
    if ( GUCEF_NULL != Ogre::MaterialManager::getSingletonPtr() )
    {
        Ogre::MaterialPtr caster = Ogre::MaterialManager::getSingleton().getByName( ShadowCasterMaterialName.STL_String(), Ogre::RGN_INTERNAL );
        if ( caster )
        {
            const Ogre::Material::Techniques& techniques = caster->getTechniques();
            for ( size_t t=0; t<techniques.size(); ++t )
                for ( unsigned short p=0; p<techniques[ t ]->getNumPasses(); ++p )
                    techniques[ t ]->getPass( p )->setDepthBias( constantBias, slopeScaleBias );
        }
        ApplySkinnedShadowCasterDepthBias();
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::GetShadowCasterDepthBias( Float32& constantBias, Float32& slopeScaleBias )
{GUCEF_TRACE;

    constantBias = g_shadowCasterConstantBias;
    slopeScaleBias = g_shadowCasterSlopeBias;
}

/*-------------------------------------------------------------------------*/

const COgreBoundsShadowCameraSetup*
COgreWorkbenchStage::GetShadowCameraSetup( void ) const
{GUCEF_TRACE;

    return m_boundsShadowCamera;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::PlaceLight( UInt32 index )
{GUCEF_TRACE;

    if ( index >= (UInt32) m_lightSlots.size() || index >= (UInt32) m_rig.lights.size() )
        return;
    const SStageLight& setting = m_rig.lights[ index ];
    Ogre::Light* light = m_lightSlots[ index ].light;
    Ogre::SceneNode* node = m_lightSlots[ index ].node;

    Ogre::SceneNode* parent = SStageLight::LIGHTSPACE_WORLD == setting.space ? m_worldLightRig : m_cameraLightRig;
    if ( node->getParentSceneNode() != parent )
    {
        node->getParentSceneNode()->removeChild( node );
        parent->addChild( node );
    }

    const bool directional = SStageLight::LIGHTTYPE_DIRECTIONAL == setting.type;
    light->setType( directional ? Ogre::Light::LT_DIRECTIONAL : ( SStageLight::LIGHTTYPE_SPOT == setting.type ? Ogre::Light::LT_SPOTLIGHT : Ogre::Light::LT_POINT ) );

    Ogre::Vector3 from( 0.0f, 0.0f, 1.0f );
    setting.GetFromVector( from.x, from.y, from.z );
    node->setPosition( directional ? Ogre::Vector3::ZERO : from.normalisedCopy() * ( setting.distance * m_lightRadius ) );
    // the light shines along -z of its node: a directional light travels away from where it comes from, a spot aims at the origin
    // of the rig. The orientation is that in the space of the rig, whichever way the rig is turned just now
    node->setOrientation( Ogre::Vector3::NEGATIVE_UNIT_Z.getRotationTo( ( -from ).normalisedCopy() ) );

    const Ogre::ColourValue colour( setting.colour[ 0 ], setting.colour[ 1 ], setting.colour[ 2 ] );
    light->setPowerScale( m_lightPowerScale );
    light->setDiffuseColour( colour * setting.intensity );
    light->setSpecularColour( colour * ( setting.specularFactor * setting.intensity ) );
    if ( !directional )
        light->setAttenuation( setting.range > 0.0f ? setting.range * m_lightRadius : UnlimitedLightRange, 1.0f, 0.0f, 0.0f );
    if ( SStageLight::LIGHTTYPE_SPOT == setting.type )
        light->setSpotlightRange( Ogre::Degree( setting.spotInnerDegrees ), Ogre::Degree( setting.spotOuterDegrees ), 1.0f );
    // point lights cast no shadows: one shadow texture of the shader generator's path cannot hold all directions
    light->setCastShadows( setting.castShadows && SStageLight::LIGHTTYPE_POINT != setting.type );
    light->setVisible( setting.enabled );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetLightPreset( ELightPreset preset )
{GUCEF_TRACE;

    CStageLightRig rig;
    if ( (Int32) preset < 0 || !CStageLightRig::MakeSeeded( (UInt32) preset, rig ) )
        return;
    SetLightRig( rig );
}

/*-------------------------------------------------------------------------*/

COgreWorkbenchStage::ELightPreset
COgreWorkbenchStage::GetLightPreset( void ) const
{GUCEF_TRACE;

    const Int32 index = CStageLightRig::FindSeededRig( m_rig.name );
    return index < 0 ? LIGHTPRESET_COUNT : static_cast< ELightPreset >( index );
}

/*-------------------------------------------------------------------------*/

const char*
COgreWorkbenchStage::GetLightPresetName( ELightPreset preset )
{GUCEF_TRACE;

    UInt32 index = (UInt32) preset;
    if ( index >= (UInt32) LIGHTPRESET_COUNT )
        index = (UInt32) LIGHTPRESET_DIM;
    return CStageLightRig::GetSeededRigName( index ).C_String();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetGridVisible( bool visible )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_gridVisible = visible;
    if ( GUCEF_NULL != m_grid )
        m_grid->setVisible( visible );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsGridVisible( void ) const
{GUCEF_TRACE;

    return m_gridVisible;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetAxesVisible( bool visible )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_axesVisible = visible;
    if ( GUCEF_NULL != m_axes )
        m_axes->setVisible( visible );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsAxesVisible( void ) const
{GUCEF_TRACE;

    return m_axesVisible;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetGridUnit( Float32 unit )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( unit <= 0.0f )
        return;
    m_gridUnit = unit;
    RebuildGrid();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

Float32
COgreWorkbenchStage::GetGridUnit( void ) const
{GUCEF_TRACE;

    return m_gridUnit;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::RebuildGrid( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_grid || GUCEF_NULL == m_axes )
        return;

    TLineVertexVector gridLines;
    const Float32 extent = m_gridUnit * (Float32) GridHalfCells;
    for ( Int32 i=-(Int32) GridHalfCells; i<=(Int32) GridHalfCells; ++i )
    {
        if ( 0 == i )
            continue;   // the axes take the middle lines
        const Float32 at = m_gridUnit * (Float32) i;
        const Float32 grey = 0 == ( i % 5 ) ? 0.48f : 0.30f;
        AddLine( gridLines, -extent, 0.0f, at, extent, 0.0f, at, grey, grey, grey );
        AddLine( gridLines, at, 0.0f, -extent, at, 0.0f, extent, grey, grey, grey );
    }
    FillLineObject( *m_grid, gridLines );

    TLineVertexVector axisLines;
    AddLine( axisLines, -extent, 0.0f, 0.0f, extent, 0.0f, 0.0f, 0.75f, 0.2f, 0.2f );
    AddLine( axisLines, 0.0f, 0.0f, -extent, 0.0f, 0.0f, extent, 0.2f, 0.35f, 0.8f );
    AddLine( axisLines, 0.0f, 0.0f, 0.0f, 0.0f, extent * 0.5f, 0.0f, 0.25f, 0.8f, 0.25f );
    FillLineObject( *m_axes, axisLines );
    m_grid->setVisible( m_gridVisible );
    m_axes->setVisible( m_axesVisible );
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetWireframe( bool wireframe )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    m_wireframe = wireframe;
    for ( size_t i=0; i<m_slots.size(); ++i )
        if ( GUCEF_NULL != m_slots[ i ].camera )
            m_slots[ i ].camera->setPolygonMode( wireframe ? Ogre::PM_WIREFRAME : Ogre::PM_SOLID );
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsWireframe( void ) const
{GUCEF_TRACE;

    return m_wireframe;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetViewMask( const CWorkbenchViewLayout::SCell& cell ) const
{GUCEF_TRACE;

    UInt32 mask = 0xFFFFFFFFu;
    if ( !cell.showGrid )
        mask &= ~VisibilityGrid;
    if ( !cell.showAxes )
        mask &= ~VisibilityAxes;
    if ( !cell.showBounds )
        mask &= ~VisibilityBounds;
    // the backdrop of a photo belongs to the single view: several views are no preview of one picture
    if ( m_layout.GetCellCount() > 1 )
        mask &= ~VisibilityBackgroundImage;
    return mask;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::EnsureViewCameras( UInt32 count )
{GUCEF_TRACE;

    try
    {
        while ( (UInt32) m_slots.size() < count )
        {
            const CORE::CString name = "View" + CORE::UInt32ToString( (UInt32) m_slots.size() );
            SViewSlot slot;
            slot.camera = m_sceneManager->createCamera( name.STL_String() );
            slot.node = m_sceneManager->getRootSceneNode()->createChildSceneNode();
            slot.node->attachObject( slot.camera );
            slot.camera->setPolygonMode( m_wireframe ? Ogre::PM_WIREFRAME : Ogre::PM_SOLID );
            m_slots.push_back( slot );
        }
        while ( (UInt32) m_slots.size() > count && m_slots.size() > 1 )
        {
            SViewSlot& slot = m_slots.back();
            slot.node->detachObject( slot.camera );
            m_sceneManager->destroyCamera( slot.camera );
            m_sceneManager->destroySceneNode( slot.node );
            m_slots.pop_back();
        }
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The cameras of the views of " << m_name << " cannot be made: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

COgreStageBloom&
COgreWorkbenchStage::GetBloom( void )
{GUCEF_TRACE;

    return m_bloom;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsBloomEnabled( void ) const
{GUCEF_TRACE;

    return m_bloom.IsEnabled();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::SetBloomEnabled( bool enabled )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( m_bloom.IsEnabled() == enabled )
        return;
    m_bloom.SetEnabled( enabled );
    RebuildViewports();
    MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::RebuildViewports( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_renderTarget || m_width < 1 || m_height < 1 )
        return;

    const UInt32 cells = m_layout.GetCellCount();
    const bool several = cells > 1;
    // the photo frame: the single view is the largest rectangle of the aspect of the photo, in the middle
    const bool framed = !several && m_frameAspect > 0.0f;
    m_renderTarget->removeAllViewports();
    m_bloom.Release();
    m_backdrop = GUCEF_NULL;
    m_viewport = GUCEF_NULL;
    if ( GUCEF_NULL == m_listener )
        m_listener = GUCEF_NEW CStageViewportListener( *this );
    m_renderTarget->addListener( m_listener );

    if ( several || framed )
    {
        // the gaps between the views are the colour of the viewport that covers the whole texture and draws nothing
        m_backdrop = m_renderTarget->addViewport( m_camera, 0 );
        m_backdrop->setClearEveryFrame( true );
        m_backdrop->setOverlaysEnabled( false );
        m_backdrop->setVisibilityMask( 0 );
        m_backdrop->setBackgroundColour( Ogre::ColourValue( 0.07f, 0.075f, 0.09f, 1.0f ) );
    }
    for ( UInt32 i=0; i<cells; ++i )
    {
        const CWorkbenchViewLayout::SCell& cell = m_layout.GetCell( i );
        SViewSlot& slot = m_slots[ i ];

        // the pixels of the view: the edges between two views are given back half the gap each
        const Float32 right = cell.left + cell.width;
        const Float32 bottom = cell.top + cell.height;
        UInt32 left = (UInt32) ( cell.left * (Float32) m_width + 0.5f );
        UInt32 top = (UInt32) ( cell.top * (Float32) m_height + 0.5f );
        UInt32 rightPixel = (UInt32) ( right * (Float32) m_width + 0.5f );
        UInt32 bottomPixel = (UInt32) ( bottom * (Float32) m_height + 0.5f );
        if ( several )
        {
            if ( cell.left > 0.001f ) left += VIEW_GAP / 2;
            if ( cell.top > 0.001f ) top += VIEW_GAP / 2;
            if ( right < 0.999f ) rightPixel -= VIEW_GAP / 2;
            if ( bottom < 0.999f ) bottomPixel -= VIEW_GAP / 2;
        }
        if ( framed )
        {
            const Float32 textureAspect = (Float32) m_width / (Float32) m_height;
            UInt32 frameWidth = m_width, frameHeight = m_height;
            if ( m_frameAspect > textureAspect )
                frameHeight = (UInt32) ( (Float32) m_width / m_frameAspect + 0.5f );
            else
                frameWidth = (UInt32) ( (Float32) m_height * m_frameAspect + 0.5f );
            frameWidth = frameWidth < 1 ? 1 : frameWidth;
            frameHeight = frameHeight < 1 ? 1 : frameHeight;
            left = ( m_width - frameWidth ) / 2;
            top = ( m_height - frameHeight ) / 2;
            rightPixel = left + frameWidth;
            bottomPixel = top + frameHeight;
        }
        if ( rightPixel > m_width ) rightPixel = m_width;
        if ( bottomPixel > m_height ) bottomPixel = m_height;
        if ( rightPixel <= left ) rightPixel = left + 1;
        if ( bottomPixel <= top ) bottomPixel = top + 1;
        slot.left = left;
        slot.top = top;
        slot.width = rightPixel - left;
        slot.height = bottomPixel - top;

        // a little over the pixel so that the viewport does not round to the pixel before
        const Float32 fw = (Float32) m_width;
        const Float32 fh = (Float32) m_height;
        slot.viewport = m_renderTarget->addViewport( slot.camera, (int) i + 1, ( (Float32) left + 0.01f ) / fw, ( (Float32) top + 0.01f ) / fh,
                                                     ( (Float32) slot.width + 0.01f ) / fw, ( (Float32) slot.height + 0.01f ) / fh );
        slot.viewport->setClearEveryFrame( true );
        slot.viewport->setOverlaysEnabled( false );
        slot.viewport->setBackgroundColour( Ogre::ColourValue( m_background.r, m_background.g, m_background.b, 1.0f ) );
        slot.viewport->setVisibilityMask( GetViewMask( cell ) );
        slot.width = (UInt32) slot.viewport->getActualWidth();
        slot.height = (UInt32) slot.viewport->getActualHeight();
        slot.left = (UInt32) slot.viewport->getActualLeft();
        slot.top = (UInt32) slot.viewport->getActualTop();
        if ( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE == cell.projection )
        {
            slot.camera->setProjectionType( Ogre::PT_PERSPECTIVE );
            slot.camera->setAspectRatio( (Float32) slot.width / (Float32) ( slot.height > 0 ? slot.height : 1 ) );
        }
    }
    for ( UInt32 i=0; i<cells; ++i )
        m_bloom.Attach( m_slots[ i ].viewport );
    m_viewport = m_slots[ 0 ].viewport;
    if ( GUCEF_NULL != m_backdrop )
        m_backdrop->setShadowsEnabled( false );
    ApplyShadowScheme();
    UpdateBackdrop();
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::SetViewLayout( const CWorkbenchViewLayout& layout )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() || 0 == layout.GetCellCount() || CWorkbenchViewLayout::PROJECTION_PERSPECTIVE != layout.GetCell( 0 ).projection )
        return false;
    if ( layout == m_layout )
        return true;
    try
    {
        if ( !EnsureViewCameras( layout.GetCellCount() ) )
            return false;
        m_layout = layout;
        RebuildViewports();
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The views of " << m_name << " cannot be made: " << e.getFullDescription() );
        return false;
    }
}

/*-------------------------------------------------------------------------*/

const CWorkbenchViewLayout&
COgreWorkbenchStage::GetViewLayout( void ) const
{GUCEF_TRACE;

    return m_layout;
}

/*-------------------------------------------------------------------------*/

UInt32
COgreWorkbenchStage::GetViewCount( void ) const
{GUCEF_TRACE;

    return m_layout.GetCellCount();
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::SetViewDisplay( UInt32 viewIndex, bool showGrid, bool showAxes, bool showBounds )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( viewIndex >= m_layout.GetCellCount() || !m_layout.SetCellDisplay( viewIndex, showGrid, showAxes, showBounds ) )
        return false;
    if ( viewIndex < (UInt32) m_slots.size() && GUCEF_NULL != m_slots[ viewIndex ].viewport )
        m_slots[ viewIndex ].viewport->setVisibilityMask( GetViewMask( m_layout.GetCell( viewIndex ) ) );
    m_dirty = true;
    return true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::GetPickRay( const COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                             GEOMETRY::CTRay3D< Float32 >& ray ) const
{GUCEF_TRACE;

    return GetPickRay( controller, surfaceX, surfaceY, surfaceWidth, surfaceHeight, ray, GUCEF_NULL );
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::GetPickRay( const COrbitController& controller, Int32 surfaceX, Int32 surfaceY, UInt32 surfaceWidth, UInt32 surfaceHeight,
                             GEOMETRY::CTRay3D< Float32 >& ray, UInt32* viewIndex ) const
{GUCEF_TRACE;

    if ( 0 == surfaceWidth || 0 == surfaceHeight || 0 == GetWidth() || 0 == GetHeight() )
        return false;
    // the middle of the pixel, in the pixels of the picture of the stage
    const Float32 x = ( (Float32) surfaceX + 0.5f ) * (Float32) GetWidth() / (Float32) surfaceWidth;
    const Float32 y = ( (Float32) surfaceY + 0.5f ) * (Float32) GetHeight() / (Float32) surfaceHeight;
    for ( UInt32 i=0; i<GetViewCount(); ++i )
    {
        UInt32 left = 0, top = 0, width = 0, height = 0;
        if ( CWorkbenchViewLayout::PROJECTION_PERSPECTIVE != GetViewLayout().GetCell( i ).projection || !GetViewRect( i, left, top, width, height ) )
            continue;
        if ( x < (Float32) left || x >= (Float32) ( left + width ) || y < (Float32) top || y >= (Float32) ( top + height ) )
            continue;
        if ( !controller.GetPickRay( x - (Float32) left, y - (Float32) top, width, height, ray ) )
            return false;
        if ( GUCEF_NULL != viewIndex )
            *viewIndex = i;
        return true;
    }
    return false;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::GetViewRect( UInt32 viewIndex, UInt32& left, UInt32& top, UInt32& width, UInt32& height ) const
{GUCEF_TRACE;

    if ( viewIndex >= m_layout.GetCellCount() || viewIndex >= (UInt32) m_slots.size() )
        return false;
    left = m_slots[ viewIndex ].left;
    top = m_slots[ viewIndex ].top;
    width = m_slots[ viewIndex ].width;
    height = m_slots[ viewIndex ].height;
    return true;
}

/*-------------------------------------------------------------------------*/

Ogre::Camera*
COgreWorkbenchStage::GetViewCamera( UInt32 viewIndex ) const
{GUCEF_TRACE;

    return viewIndex < m_layout.GetCellCount() && viewIndex < (UInt32) m_slots.size() ? m_slots[ viewIndex ].camera : GUCEF_NULL;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::GetViewCamera( UInt32 viewIndex, CStageCameraState& camera ) const
{GUCEF_TRACE;

    const Ogre::Camera* source = GetViewCamera( viewIndex );
    if ( GUCEF_NULL == source )
        return false;
    const Ogre::Vector3& position = source->getDerivedPosition();
    const Ogre::Quaternion& orientation = source->getDerivedOrientation();
    camera.SetPosition( MATH::CTVector3D< Float32 >( position.x, position.y, position.z ) );
    camera.SetOrientation( MATH::CTQuaternion< Float32 >::FromXYZW( orientation.x, orientation.y, orientation.z, orientation.w ) );
    camera.SetProjection( Ogre::PT_ORTHOGRAPHIC == source->getProjectionType() ? CWorkbenchViewLayout::PROJECTION_ORTHOGRAPHIC : CWorkbenchViewLayout::PROJECTION_PERSPECTIVE );
    camera.SetFieldOfViewDegrees( source->getFOVy().valueDegrees() );
    camera.SetOrthoHeight( source->getOrthoWindowHeight() );
    camera.SetNearClip( source->getNearClipDistance() );
    camera.SetFarClip( source->getFarClipDistance() );
    return true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::OnViewportUpdate( Ogre::Viewport* viewport )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_cameraLightRig )
        return;
    UpdateLightPowerScale();
    if ( m_shadowCasters > 0 && viewport->getShadowsEnabled() )
        UpdateShadowBounds();
    if ( GUCEF_NULL != m_captureTarget && viewport == m_captureTarget->GetViewport() )
    {
        m_cameraLightRig->setOrientation( m_captureTarget->GetCameraNode()->getOrientation() );
        return;
    }
    for ( size_t i=0; i<m_slots.size(); ++i )
    {
        if ( m_slots[ i ].viewport == viewport && GUCEF_NULL != m_slots[ i ].node )
        {
            m_cameraLightRig->setOrientation( m_slots[ i ].node->getOrientation() );
            return;
        }
    }
}

/*-------------------------------------------------------------------------*/

Float32
COgreWorkbenchStage::GetLightPowerScale( void ) const
{GUCEF_TRACE;

    return m_lightPowerScale;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::UpdateLightPowerScale( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return;

    // which materials are shown, without an allocation: only a change of them is looked into
    UInt32 signature = 2166136261u;
    const Ogre::SceneManager::MovableObjectMap& entities = m_sceneManager->getMovableObjects( Ogre::MOT_ENTITY );
    Ogre::SceneManager::MovableObjectMap::const_iterator e;
    for ( e = entities.begin(); e != entities.end(); ++e )
    {
        const Ogre::Entity* entity = static_cast< const Ogre::Entity* >( (*e).second );
        if ( !entity->isInScene() || !entity->getVisible() )
            continue;
        for ( unsigned int s=0; s<entity->getNumSubEntities(); ++s )
        {
            const Ogre::SubEntity* part = entity->getSubEntity( s );
            const Ogre::Material* material = part->getMaterial().get();
            if ( GUCEF_NULL == material || !part->isVisible() )
                continue;
            signature = ( signature ^ (UInt32) material->getHandle() ) * 16777619u;
            signature = ( signature ^ (UInt32) material->getStateCount() ) * 16777619u;
        }
    }
    if ( signature == m_shadingSignature )
        return;
    m_shadingSignature = signature;

    bool physicallyBased = false;
    bool otherLit = false;
    for ( e = entities.begin(); e != entities.end() && !otherLit; ++e )
    {
        const Ogre::Entity* entity = static_cast< const Ogre::Entity* >( (*e).second );
        if ( !entity->isInScene() || !entity->getVisible() )
            continue;
        for ( unsigned int s=0; s<entity->getNumSubEntities() && !otherLit; ++s )
        {
            const Ogre::SubEntity* part = entity->getSubEntity( s );
            const Ogre::MaterialPtr& material = part->getMaterial();
            if ( !material || !part->isVisible() || 0 == material->getNumTechniques() || 0 == material->getTechnique( 0 )->getNumPasses() ||
                 !material->getTechnique( 0 )->getPass( 0 )->getLightingEnabled() )
                continue;
            if ( IsPhysicallyBased( material ) )
                physicallyBased = true;
            else
                otherLit = true;
        }
    }

    const Float32 scale = physicallyBased && !otherLit ? (Float32) Ogre::Math::PI : 1.0f;
    if ( scale == m_lightPowerScale )
        return;
    m_lightPowerScale = scale;
    for ( size_t i=0; i<m_lightSlots.size(); ++i )
        m_lightSlots[ i ].light->setPowerScale( m_lightPowerScale );
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsPhysicallyBased( const Ogre::MaterialPtr& material )
{GUCEF_TRACE;

    Ogre::RTShader::ShaderGenerator* generator = Ogre::RTShader::ShaderGenerator::getSingletonPtr();
    if ( !material || GUCEF_NULL == generator || !generator->hasRenderState( Ogre::MSN_SHADERGEN ) )
        return false;
    Ogre::RTShader::RenderState* state = generator->getRenderState( Ogre::MSN_SHADERGEN, *material, 0 );
    return GUCEF_NULL != state && GUCEF_NULL != state->getSubRenderState( Ogre::RTShader::SRS_COOK_TORRANCE_LIGHTING );
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::Render( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return false;
    try
    {
        // a mesh Ogre unloaded under an entity (its resource group was dropped while it was shown) has no sub meshes left to draw: the
        // entity is not drawn until the view that made it shows something else
        const Ogre::SceneManager::MovableObjectMap& entities = m_sceneManager->getMovableObjects( Ogre::MOT_ENTITY );
        for ( Ogre::SceneManager::MovableObjectMap::const_iterator e = entities.begin(); e != entities.end(); ++e )
        {
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( (*e).second );
            const Ogre::MeshPtr& mesh = entity->getMesh();
            if ( entity->getVisible() && mesh && !mesh->isLoaded() )
                entity->setVisible( false );
        }
        m_renderTarget->update();
        m_dirty = false;
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The stage " << m_name << " cannot be drawn: " << e.getFullDescription() );
        return false;
    }
    catch ( const std::exception& e )
    {
        // the shader generator reports a material it cannot build with an exception of the standard library: that is not the end of the program
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The stage " << m_name << " cannot be drawn: " << e.what() );
        m_dirty = false;
        return false;
    }
}

/*-------------------------------------------------------------------------*/

COgreStageCaptureTarget*
COgreWorkbenchStage::GetCaptureTarget( UInt32 width, UInt32 height )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return GUCEF_NULL;
    if ( GUCEF_NULL == m_captureTarget )
    {
        m_captureTarget = GUCEF_NEW COgreStageCaptureTarget( *this );
        if ( GUCEF_NULL == m_listener )
            m_listener = GUCEF_NEW CStageViewportListener( *this );
    }
    if ( !m_captureTarget->Ensure( width, height, m_listener ) )
        return GUCEF_NULL;
    return m_captureTarget;
}

/*-------------------------------------------------------------------------*/

COgreStageCaptureTarget*
COgreWorkbenchStage::GetExistingCaptureTarget( void ) const
{GUCEF_TRACE;

    return m_captureTarget;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseCaptureTarget( void )
{GUCEF_TRACE;

    if ( GUCEF_NULL != m_captureTarget )
    {
        m_captureTarget->Release();
        GUCEF_DELETE m_captureTarget;
        m_captureTarget = GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::RenderCaptureTarget( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return GUCEF_NULL != m_captureTarget && m_captureTarget->Render();
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::ReadCaptureTarget( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    return GUCEF_NULL != m_captureTarget && m_captureTarget->Read( pixels );
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsCaptureFrozen( void ) const
{GUCEF_TRACE;

    return m_captureScopes > 0;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::IsDirty( void ) const
{GUCEF_TRACE;

    return m_dirty;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::MarkDirty( void )
{GUCEF_TRACE;

    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

bool
COgreWorkbenchStage::ReadPixels( IMAGE::TPixelMapPtr& pixels )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return false;
    try
    {
        pixels = IMAGE::TPixelMapPtr( GUCEF_NEW IMAGE::CPixelMap( GUCEF_NULL, m_width, m_height, IMAGE::PSF_RGBA, GUCEF::DATATYPE_UINT8 ) );
        Ogre::PixelBox box( m_width, m_height, 1, Ogre::PF_BYTE_RGBA, pixels->GetDataPtr() );
        m_renderTarget->copyContentsToMemory( Ogre::Box( 0, 0, m_width, m_height ), box );
        return true;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The picture of " << m_name << " cannot be read back: " << e.getFullDescription() );
        pixels.Unlink();
        return false;
    }
}

/*-------------------------------------------------------------------------*/

Ogre::ManualObject*
COgreWorkbenchStage::GetLineObject( const CORE::CString& name )
{GUCEF_TRACE;

    if ( GUCEF_NULL == m_sceneManager )
        return GUCEF_NULL;
    GUCEF::map< CORE::CString, Ogre::ManualObject* >::iterator i = m_lineObjects.find( name );
    if ( i != m_lineObjects.end() )
        return i->second;
    try
    {
        Ogre::ManualObject* object = m_sceneManager->createManualObject( ( "Lines/" + name ).STL_String() );
        object->setDynamic( true );
        // the bounds are a display of the views; every other line object is an overlay that a photo leaves out
        object->setVisibilityFlags( name == "Bounds" ? VisibilityBounds : VisibilityOverlay );
        object->setCastShadows( false );
        m_contentNode->createChildSceneNode()->attachObject( object );
        m_lineObjects[ name ] = object;
        return object;
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The line object " << name << " cannot be made: " << e.getFullDescription() );
        return GUCEF_NULL;
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ClearLineObjects( void )
{GUCEF_TRACE;

    GUCEF::map< CORE::CString, Ogre::ManualObject* >::iterator i = m_lineObjects.begin();
    while ( i != m_lineObjects.end() )
    {
        i->second->clear();
        ++i;
    }
    m_dirty = true;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::FillLineObject( Ogre::ManualObject& object, const TLineVertexVector& vertices )
{GUCEF_TRACE;

    object.clear();
    if ( vertices.empty() )
        return;
    object.begin( COgreWorkbenchMaterials::LinesMaterialName.STL_String(), Ogre::RenderOperation::OT_LINE_LIST );
    for ( size_t i=0; i<vertices.size(); ++i )
    {
        object.position( vertices[ i ].x, vertices[ i ].y, vertices[ i ].z );
        object.colour( vertices[ i ].r, vertices[ i ].g, vertices[ i ].b, 1.0f );
    }
    object.end();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::AddBoxLines( TLineVertexVector& lines, const Ogre::AxisAlignedBox& box, Float32 red, Float32 green, Float32 blue )
{GUCEF_TRACE;

    if ( !box.isFinite() )
        return;
    const Ogre::Vector3& lo = box.getMinimum();
    const Ogre::Vector3& hi = box.getMaximum();
    const Float32 x[ 2 ] = { lo.x, hi.x };
    const Float32 y[ 2 ] = { lo.y, hi.y };
    const Float32 z[ 2 ] = { lo.z, hi.z };
    for ( UInt32 a=0; a<2; ++a )
    {
        for ( UInt32 b=0; b<2; ++b )
        {
            AddLine( lines, x[ 0 ], y[ a ], z[ b ], x[ 1 ], y[ a ], z[ b ], red, green, blue );
            AddLine( lines, x[ a ], y[ 0 ], z[ b ], x[ a ], y[ 1 ], z[ b ], red, green, blue );
            AddLine( lines, x[ a ], y[ b ], z[ 0 ], x[ a ], y[ b ], z[ 1 ], red, green, blue );
        }
    }
}

/*-------------------------------------------------------------------------*/

CIStageModel*
COgreWorkbenchStage::CreateModel( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    COgreStageModel* model = GUCEF_NEW COgreStageModel( *this );
    m_models.push_back( model );
    return model;
}

/*-------------------------------------------------------------------------*/

CIStageScene*
COgreWorkbenchStage::CreateScene( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    COgreStageScene* scene = GUCEF_NEW COgreStageScene( *this );
    m_scenes.push_back( scene );
    return scene;
}

/*-------------------------------------------------------------------------*/

CIStageMaterialPreview*
COgreWorkbenchStage::CreateMaterialPreview( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    COgreStageMaterialPreview* preview = GUCEF_NEW COgreStageMaterialPreview( *this );
    m_materialPreviews.push_back( preview );
    return preview;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::DestroyObject( CIStageObject* object )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    for ( TMaterialPreviewVector::iterator i = m_materialPreviews.begin(); i != m_materialPreviews.end(); ++i )
    {
        if ( static_cast< CIStageObject* >( *i ) == object )
        {
            GUCEF_DELETE *i;
            m_materialPreviews.erase( i );
            MarkDirty();
            return;
        }
    }
    for ( TModelVector::iterator i = m_models.begin(); i != m_models.end(); ++i )
    {
        if ( static_cast< CIStageObject* >( *i ) == object )
        {
            GUCEF_DELETE *i;
            m_models.erase( i );
            MarkDirty();
            return;
        }
    }
    for ( TSceneVector::iterator i = m_scenes.begin(); i != m_scenes.end(); ++i )
    {
        if ( static_cast< CIStageObject* >( *i ) == object )
        {
            GUCEF_DELETE *i;
            m_scenes.erase( i );
            MarkDirty();
            return;
        }
    }
    if ( GUCEF_NULL != object )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The stage " << m_name << " did not make this object and does not destroy it" );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseMaterialPreviews( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_materialPreviews.size(); ++i )
        GUCEF_DELETE m_materialPreviews[ i ];
    m_materialPreviews.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseScenes( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_scenes.size(); ++i )
        GUCEF_DELETE m_scenes[ i ];
    m_scenes.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseModels( void )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_models.size(); ++i )
        GUCEF_DELETE m_models[ i ];
    m_models.clear();
}

/*-------------------------------------------------------------------------*/

CIStageLineSet*
COgreWorkbenchStage::GetLineSet( const CORE::CString& name )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    Ogre::ManualObject* object = GetLineObject( name );
    if ( GUCEF_NULL == object )
        return GUCEF_NULL;
    TLineSetMap::iterator i = m_lineSets.find( name );
    if ( i != m_lineSets.end() )
    {
        i->second->Attach( object );
        return i->second;
    }
    COgreStageLineSet* set = GUCEF_NEW COgreStageLineSet( *this, object );
    m_lineSets[ name ] = set;
    return set;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ClearLineSets( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    ClearLineObjects();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseLineSets( void )
{GUCEF_TRACE;

    TLineSetMap::iterator i = m_lineSets.begin();
    while ( i != m_lineSets.end() )
    {
        GUCEF_DELETE i->second;
        ++i;
    }
    m_lineSets.clear();
}

/*-------------------------------------------------------------------------*/

CIStageDebugOverlay*
COgreWorkbenchStage::CreateDebugOverlay( const CORE::CString& name, bool inContentSpace )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( !IsInitialized() )
        return GUCEF_NULL;
    COgreStageDebugOverlay* overlay = GUCEF_NEW COgreStageDebugOverlay( *this );
    if ( !overlay->Initialize( m_sceneManager, inContentSpace ? m_contentNode : GUCEF_NULL ) )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The debug overlay " << name << " of the stage " << m_name << " cannot be made" );
        GUCEF_DELETE overlay;
        return GUCEF_NULL;
    }
    m_debugOverlays.push_back( overlay );
    return overlay;
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::DestroyDebugOverlay( CIStageDebugOverlay* overlay )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    for ( TDebugOverlayVector::iterator i = m_debugOverlays.begin(); i != m_debugOverlays.end(); ++i )
    {
        if ( static_cast< CIStageDebugOverlay* >( *i ) == overlay )
        {
            GUCEF_DELETE *i;
            m_debugOverlays.erase( i );
            MarkDirty();
            return;
        }
    }
    if ( GUCEF_NULL != overlay )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The stage " << m_name << " did not make this debug overlay and does not destroy it" );
    }
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::ReleaseDebugOverlays( bool shutdownOnly )
{GUCEF_TRACE;

    for ( size_t i=0; i<m_debugOverlays.size(); ++i )
    {
        if ( shutdownOnly )
        {
            m_debugOverlays[ i ]->Shutdown();
        }
        else
        {
            GUCEF_DELETE m_debugOverlays[ i ];
        }
    }
    if ( !shutdownOnly )
        m_debugOverlays.clear();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::BeginCaptureFreeze( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    ++m_captureScopes;
    if ( m_captureScopes > 1 )
        return;
    try
    {
        // the controllers are those of the process: the first stage that freezes stops them, the last one that ends its freeze starts them
        ++g_timeFreezes;
        if ( 1 == g_timeFreezes && GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() )
        {
            g_frozenTimeFactor = Ogre::ControllerManager::getSingleton().getTimeFactor();
            Ogre::ControllerManager::getSingleton().setTimeFactor( 0.0f );
        }
        CollectFrozen( m_contentNode );
        for ( size_t i=0; i<m_frozenParticles.size(); ++i )
            m_frozenParticles[ i ].GetSystem()->setSpeedFactor( 0.0f );
        // the most detailed level: level 0 is both the most and the least detailed level allowed
        for ( size_t i=0; i<m_frozenEntities.size(); ++i )
            m_frozenEntities[ i ].GetEntity()->setMeshLodBias( 1.0f, 0, 0 );
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The scene of " << m_name << " cannot be frozen fully: " << e.getFullDescription() );
    }
    MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::EndCaptureFreeze( void )
{GUCEF_TRACE;

    PLUGINGLUE::OGRE::COgreRenderContextScope contextScope;

    if ( 0 == m_captureScopes )
        return;
    --m_captureScopes;
    if ( m_captureScopes > 0 )
        return;
    try
    {
        if ( g_timeFreezes > 0 )
            --g_timeFreezes;
        if ( 0 == g_timeFreezes && GUCEF_NULL != Ogre::ControllerManager::getSingletonPtr() )
            Ogre::ControllerManager::getSingleton().setTimeFactor( g_frozenTimeFactor );
        for ( size_t i=0; i<m_frozenParticles.size(); ++i )
            m_frozenParticles[ i ].GetSystem()->setSpeedFactor( m_frozenParticles[ i ].GetSpeedFactor() );
        for ( size_t i=0; i<m_frozenEntities.size(); ++i )
        {
            const COgreStageLodBias::SMeshLodBias& bias = m_frozenEntities[ i ].GetBias();
            m_frozenEntities[ i ].GetEntity()->setMeshLodBias( bias.factor, bias.maxDetailIndex, bias.minDetailIndex );
        }
    }
    catch ( const Ogre::Exception& e )
    {
        GUCEF_ERROR_LOG( CORE::LOGLEVEL_NORMAL, "COgreWorkbenchStage: The scene of " << m_name << " cannot be restored fully: " << e.getFullDescription() );
    }
    m_frozenParticles.clear();
    m_frozenEntities.clear();
    MarkDirty();
}

/*-------------------------------------------------------------------------*/

void
COgreWorkbenchStage::CollectFrozen( Ogre::SceneNode* node )
{GUCEF_TRACE;

    if ( GUCEF_NULL == node )
        return;
    const Ogre::SceneNode::ObjectMap& objects = node->getAttachedObjects();
    for ( size_t i=0; i<objects.size(); ++i )
    {
        Ogre::MovableObject* object = objects[ i ];
        const Ogre::String& type = object->getMovableType();
        if ( type == Ogre::MOT_PARTICLE_SYSTEM )
        {
            Ogre::ParticleSystem* system = static_cast< Ogre::ParticleSystem* >( object );
            m_frozenParticles.push_back( CFrozenParticle( system, system->getSpeedFactor() ) );
        }
        else
        if ( type == Ogre::MOT_ENTITY )
        {
            Ogre::Entity* entity = static_cast< Ogre::Entity* >( object );
            m_frozenEntities.push_back( CFrozenEntity( entity, COgreStageLodBias::GetMeshLodBias( *entity ) ) );
        }
    }
    const Ogre::SceneNode::ChildNodeMap& children = node->getChildren();
    for ( size_t i=0; i<children.size(); ++i )
        CollectFrozen( static_cast< Ogre::SceneNode* >( children[ i ] ) );
}

/*-------------------------------------------------------------------------//
//                                                                         //
//      NAMESPACE                                                          //
//                                                                         //
//-------------------------------------------------------------------------*/

}; /* namespace ASSETWORKBENCHSTAGEOGRE */
}; /* namespace GUCEF */

/*-------------------------------------------------------------------------*/
